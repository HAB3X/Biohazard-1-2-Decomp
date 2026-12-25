/* Declarations for the web and secure-connection code in the game's network programs: the names, record layouts and
   function lists that its files share.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games (no C file includes it by name; kept for reference). Versions: Japanese. */
/* NETHTTP.BIN: the device control call RCOM's C names. Declarations written for this decomp. */
#ifndef NETHTTP_POSIX_IOCTL_H
#define NETHTTP_POSIX_IOCTL_H
int ioctl(int fd, int request, ...);
#endif
