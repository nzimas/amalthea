// SPDX-License-Identifier: GPL-2.0
// i2c_guard: keeps the vendor I2C driver (sunxi_i2c, Linux 4.9.191) from crashing the machine.
//
// When a START fails, the driver forgets its message (msg = NULL, msg_idx = 255). If the START goes out after all, its
// interrupt reads msg[255]: a NULL pointer, in an interrupt, so the whole system stops. The power chip is on such a bus.
// The guard stands before the driver's interrupt handler. An interrupt with no message is dismissed, the way the driver
// ends a failed transfer (STOP, flag cleared, interrupt off until the next transfer turns it on). All else goes through.
//
// Nothing here may use a structure of the kernel whose layout was not checked: the vendor has changed some.
// The offsets were read in the kernel's own code (README.md). It loads on the kernels named below, and nowhere else.
#include <linux/interrupt.h>
#include <linux/io.h>
#include <linux/irq.h>
#include <linux/irqdesc.h>
#include <linux/kallsyms.h>
#include <linux/module.h>
#include <linux/spinlock.h>
#include <linux/utsname.h>

enum { I2cLock = 0x3e0, I2cMsg = 0x420, I2cBase = 0x458, I2cEngine = 0x468, I2cSize = 0x600 };   // struct sunxi_i2c
enum { Ctl = 0x0c, Stat = 0x10, Flag = 0x08, Stop = 0x10, Start = 0x20, IntEn = 0x80 };           // the registers

static unsigned int caught;                     // interrupts dismissed since it was loaded
module_param(caught, uint, 0444);

static irq_handler_t driver;
static struct irqaction *held[8];
static int holding;

#define AT(type, p, o) (*(type *)((char *)(p) + (o)))

static irqreturn_t guard_with(irq_handler_t next, int irq, void *dev)
{
	raw_spinlock_t *lock = &AT(raw_spinlock_t, dev, I2cLock);
	unsigned long flags;

	if (READ_ONCE(AT(u32, dev, I2cEngine)))       // the other way of working, with its own handling
		return next(irq, dev);
	raw_spin_lock_irqsave(lock, flags);           // (the driver sets and clears msg under it)
	if (!AT(void *, dev, I2cMsg)) {
		void __iomem *base = AT(void __iomem *, dev, I2cBase);
		u32 ctl = readl(base + Ctl);

		if (ctl & Flag) {
			u32 stat = readl(base + Stat) & 0xff;

			writel((ctl & ~Flag) | Stop, base + Ctl);
			ctl = readl(base + Ctl);
			writel((ctl & ~(Stop | Start | IntEn)) | Flag, base + Ctl);
			readl(base + Ctl);
			caught++;
			raw_spin_unlock_irqrestore(lock, flags);
			if (irq && caught <= 20)   // (0: the rehearsal)
				pr_warn("i2c_guard: irq %d, state %02x, no message: dismissed (%u)\n", irq, stat, caught);
			return IRQ_HANDLED;
		}
	}
	raw_spin_unlock_irqrestore(lock, flags);
	return next(irq, dev);
}

static irqreturn_t guard(int irq, void *dev) { return guard_with(driver, irq, dev); }

// The logic on a device made of plain memory, before any real one sees it.
static int passed;
static irqreturn_t pass(int irq, void *dev) { passed++; return IRQ_NONE; }
static u64 __initdata dummy[I2cSize / 8], dummy_regs[0x100 / 8];
static int __init rehearse(void)
{
	char *dev = (char *)dummy, *regs = (char *)dummy_regs;
	int bad;

	raw_spin_lock_init(&AT(raw_spinlock_t, dev, I2cLock));
	AT(void *, dev, I2cBase) = regs;
	bad = 1;                                      // no message, flag up: dismissed
	AT(u32, regs, Ctl) = IntEn | Start | Flag | 0x44;
	AT(u32, regs, Stat) = 0x08;
	if (guard_with(pass, 0, dev) != IRQ_HANDLED || passed || AT(u32, regs, Ctl) != (Flag | 0x44) || caught != 1)
		goto out;
	bad = 2;                                      // a message: the driver's
	AT(u32, regs, Ctl) = IntEn | Flag;
	AT(void *, dev, I2cMsg) = dev;
	if (guard_with(pass, 0, dev) != IRQ_NONE || passed != 1 || AT(u32, regs, Ctl) != (IntEn | Flag))
		goto out;
	bad = 3;                                      // no message and no flag: the driver's
	AT(void *, dev, I2cMsg) = NULL;
	AT(u32, regs, Ctl) = IntEn;
	if (guard_with(pass, 0, dev) != IRQ_NONE || passed != 2 || AT(u32, regs, Ctl) != IntEn)
		goto out;
	bad = 4;                                      // the other way of working: the driver's
	AT(u32, regs, Ctl) = Flag;
	AT(u32, dev, I2cEngine) = 1;
	if (guard_with(pass, 0, dev) != IRQ_NONE || passed != 3 || AT(u32, regs, Ctl) != Flag || caught != 1)
		goto out;
	bad = 0;
out:
	caught = 0;
	return bad;
}

static int __init i2c_guard_init(void)
{
	int irq, bad;

	BUILD_BUG_ON(offsetof(struct irq_desc, action) != 104);
	BUILD_BUG_ON(offsetof(struct irqaction, handler) != 0);
	BUILD_BUG_ON(offsetof(struct irqaction, dev_id) != 8);
	BUILD_BUG_ON(offsetof(struct irqaction, next) != 24);
	// #913: Brick Pro
	// (not utsname(): that goes through task_struct, which the vendor has changed)
	if (strcmp(init_uts_ns.name.release, "4.9.191") || strncmp(init_uts_ns.name.version, "#913 ", 5))
		return -ENODEV;
	driver = (irq_handler_t)kallsyms_lookup_name("sunxi_i2c_handler");
	if (!driver)
		return -ENOENT;
	bad = rehearse();
	if (bad) {
		pr_err("i2c_guard: rehearsal %d failed, not used\n", bad);
		return -EINVAL;
	}
	for (irq = 0; irq < nr_irqs && holding < ARRAY_SIZE(held); ++irq) {
		struct irq_desc *desc = irq_to_desc(irq);
		struct irqaction *a = desc ? READ_ONCE(desc->action) : NULL;

		if (!a || a->next || READ_ONCE(a->handler) != driver)
			continue;
		WRITE_ONCE(a->handler, guard);
		held[holding++] = a;
		pr_info("i2c_guard: on irq %d (%s)\n", irq, a->name);
	}
	return holding ? 0 : -ENODEV;
}

static void __exit i2c_guard_exit(void)
{
	while (holding) {
		struct irqaction *a = held[--holding];

		WRITE_ONCE(a->handler, driver);
		synchronize_irq(a->irq);
	}
}

module_init(i2c_guard_init);
module_exit(i2c_guard_exit);
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Dismisses sunxi_i2c interrupts that have no message");
