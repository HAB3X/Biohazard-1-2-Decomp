/* NETHTTP.BIN: the address conversions libhttp's C names. Declarations written for this decomp, only what the
   library C uses. Type sizes are stand-ins unless a matched function's layout depends on them. */
#ifndef NETHTTP_POSIX_INET_H
#define NETHTTP_POSIX_INET_H
#include <netinet/in.h>
unsigned int inet_addr(const char *s);
int inet_aton(const char *s, struct in_addr *a);
#endif
