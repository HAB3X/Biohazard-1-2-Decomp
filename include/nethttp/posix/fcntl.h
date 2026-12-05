/* NETHTTP.BIN: the file calls RCOM's random seeding names. Declarations written for this decomp, only what the
   library C uses. */
#ifndef NETHTTP_POSIX_FCNTL_H
#define NETHTTP_POSIX_FCNTL_H
#define O_RDONLY 0
#define O_WRONLY 1
#define O_RDWR 2
int open(const char *path, int flags, ...);
int fcntl(int fd, int cmd, ...);
#endif
