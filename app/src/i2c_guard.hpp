#pragma once
namespace amalthea {
// Brick Pro: loads i2c_guard.ko from the app's folder (tools/i2c_guard), which keeps a fault of the vendor's I2C driver
// from stopping the whole system. Once per system start; no file, or another kernel: nothing happens.
void loadI2cGuard();
}
