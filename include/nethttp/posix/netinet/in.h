/* NETHTTP.BIN: the internet address types libhttp's C names. Declarations written for this decomp, only what the
   library C uses. Type sizes are stand-ins unless a matched function's layout depends on them. */
#ifndef NETHTTP_POSIX_IN_H
#define NETHTTP_POSIX_IN_H
#include <sys/socket.h>
struct in_addr { unsigned int s_addr; };
struct sockaddr_in { unsigned char sin_len; unsigned char sin_family; unsigned short sin_port; struct in_addr sin_addr; char sin_zero[8]; };
unsigned short htons(unsigned short x);
#endif
