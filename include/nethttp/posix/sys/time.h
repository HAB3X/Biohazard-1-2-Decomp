/* Declarations for the web and secure-connection code in the game's network programs: the names, record layouts and
   function lists that its files share.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games (no C file includes it by name; kept for reference). Versions: Japanese. */
/* NETHTTP.BIN: the time of day libhttp's C names. Declarations written for this decomp, only what the library C
   uses. Type sizes are stand-ins unless a matched function's layout depends on them. */
#ifndef NETHTTP_POSIX_SYS_TIME_H
#define NETHTTP_POSIX_SYS_TIME_H
#include <time.h>
struct timeval { long tv_sec; long tv_usec; };
int gettimeofday(struct timeval *tv, void *tz);
#endif
