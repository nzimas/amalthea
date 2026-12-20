#include "i2c_guard.hpp"
#if defined(AMALTHEA_BRICK) && defined(__linux__)
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <filesystem>
#include <sys/syscall.h>
#include <unistd.h>
#endif
namespace amalthea {
void loadI2cGuard() {
#if defined(AMALTHEA_BRICK) && defined(__linux__)
  std::error_code e;
  if (std::filesystem::exists("/sys/module/i2c_guard", e)) return;   // (the app was restarted, not the system)
  const auto module = std::filesystem::read_symlink("/proc/self/exe", e).parent_path() / "i2c_guard.ko";
  const int fd = open(module.c_str(), O_RDONLY | O_CLOEXEC);
  if (fd < 0) return;
  const long loaded = syscall(SYS_finit_module, fd, "", 0);
  const int error = errno;
  close(fd);
  if (loaded == 0) fprintf(stderr, "I2C guard: on\n");
  else if (error != EEXIST) fprintf(stderr, "I2C guard: not loaded: %s\n", strerror(error));
#endif
}
}
