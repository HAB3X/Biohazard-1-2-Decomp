/* Declarations for the web and secure-connection code in the game's network programs: the names, record layouts and
   function lists that its files share.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games (no C file includes it by name; kept for reference). Versions: Japanese. */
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
