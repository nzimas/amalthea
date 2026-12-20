# i2c_guard (Brick Pro, Linux 4.9.191 #913)

Keeps a fault of the vendor's I2C driver (`sunxi_i2c`) from stopping the whole system.

On 20 December 2026 the Pro froze and rebooted in use. The kernel's record (`/sys/fs/pstore`, after
`mount -t pstore pstore /sys/fs/pstore`):

    twi_start()485 - [i2c6] START can't sendout!
    Unable to handle kernel NULL pointer dereference at virtual address 00000ff0
    PC is at sunxi_i2c_handler+0x5a4/0x924
    Kernel panic - not syncing: Fatal exception in interrupt

i2c-6 is the bus of the power chip (AXP2202) and the CPU's regulator. The driver ends a failed transfer with `msg = NULL`,
`msg_idx = 255`. A START interrupt that comes after it reads `msg[255]` (255 * 16 = 0xff0). The same failed START is in the
logs of 12 earlier system starts, without the late interrupt. The kernel's own battery monitor makes most of the traffic.

The module puts its own handler before the driver's, in the interrupt's `irqaction`. With no message and the interrupt flag up
it does what the driver does after a failed transfer: STOP, flag cleared, interrupt off. The next transfer turns it on again.
`/sys/module/i2c_guard/parameters/caught` counts them, and the first 20 are in the kernel log. `rmmod i2c_guard` gives the driver its handler back.

Offsets, read in the disassembled `sunxi_i2c_handler` and `sunxi_i2c_xfer`: lock 0x3e0, msg 0x420, registers 0x458,
engine mode 0x468. `irq_desc.action` (104) and `irqaction` as upstream, read in `__handle_irq_event_percpu`.
Before it touches the driver it tries its logic on a device made of plain memory, and it refuses any other kernel.
Never use `current` or anything that reads `task_struct` (`utsname()` does): the vendor changed it, and the first
version crashed on that while loading.

The standard Brick's kernel (#804) has the same driver, instruction by instruction, and so the same fault. The guard has not been
tried there and does not load there.

`build.sh` builds it, after `tools/uac2_gadget/build.sh`. `deploy_brick.py` installs it next to the app, which loads it at start
(`src/i2c_guard.cpp`).
