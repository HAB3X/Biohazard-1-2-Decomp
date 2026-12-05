/* NETHTTP.BIN: the time of day libhttp's C names. Declarations written for this decomp, only what the library C
   uses. Type sizes are stand-ins unless a matched function's layout depends on them. */
#ifndef NETHTTP_POSIX_SYS_TIME_H
#define NETHTTP_POSIX_SYS_TIME_H
#include <time.h>
struct timeval { long tv_sec; long tv_usec; };
int gettimeofday(struct timeval *tv, void *tz);
#endif
