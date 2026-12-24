/* Declarations for the web and secure-connection code in the game's network programs: the names, record layouts and
   function lists that its files share.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games (no C file includes it by name; kept for reference). Versions: Japanese. */
/* NETHTTP.BIN: the socket calls libhttp's C names. Declarations written for this decomp, only what the library C
   uses. Type sizes are stand-ins unless a matched function's layout depends on them. */
#ifndef NETHTTP_POSIX_SOCKET_H
#define NETHTTP_POSIX_SOCKET_H
#include <sys/types.h>
typedef unsigned int socklen_t;
struct sockaddr { unsigned char sa_len; unsigned char sa_family; char sa_data[14]; };
#define AF_INET 2
#define SOCK_STREAM 1
int socket(int domain, int type, int protocol);
int connect(int s, const struct sockaddr *a, socklen_t len);
int send(int s, const void *buf, unsigned int len, int flags);
int recv(int s, void *buf, unsigned int len, int flags);
int shutdown(int s, int how);
int setsockopt(int s, int level, int name, const void *val, socklen_t len);
#endif
