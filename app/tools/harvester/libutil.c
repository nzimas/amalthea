/* A replacement libutil.so.1 for yt-dlp on the Brick (docs/HARVESTER.md). The Brick's glibc 2.33
   ships without libutil, and libpython links it for three pty calls. Built on public glibc calls
   only, so it cannot depend on one glibc build's private symbols. yt-dlp never opens a pty. */
#define _GNU_SOURCE
#include <fcntl.h>
#include <pty.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>
int login_tty(int fd) {
  setsid();
  if (ioctl(fd, TIOCSCTTY, 0) < 0) return -1;
  dup2(fd, 0); dup2(fd, 1); dup2(fd, 2);
  if (fd > 2) close(fd);
  return 0;
}
int openpty(int *amaster, int *aslave, char *name, const struct termios *termp, const struct winsize *winp) {
  int m = posix_openpt(O_RDWR | O_NOCTTY);
  if (m < 0) return -1;
  if (grantpt(m) || unlockpt(m)) { close(m); return -1; }
  char buf[128];
  if (ptsname_r(m, buf, sizeof buf)) { close(m); return -1; }
  int s = open(buf, O_RDWR | O_NOCTTY);
  if (s < 0) { close(m); return -1; }
  if (termp) tcsetattr(s, TCSAFLUSH, termp);
  if (winp) ioctl(s, TIOCSWINSZ, winp);
  if (name) strcpy(name, buf);
  *amaster = m; *aslave = s;
  return 0;
}
pid_t forkpty(int *amaster, char *name, const struct termios *termp, const struct winsize *winp) {
  int m, s;
  if (openpty(&m, &s, name, termp, winp)) return -1;
  pid_t pid = fork();
  if (pid < 0) { close(m); close(s); return -1; }
  if (!pid) { close(m); if (login_tty(s)) _exit(1); return 0; }
  close(s);
  *amaster = m;
  return pid;
}
