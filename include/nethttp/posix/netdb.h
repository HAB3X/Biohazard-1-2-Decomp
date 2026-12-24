/* Declarations for the web and secure-connection code in the game's network programs: the names, record layouts and
   function lists that its files share.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games (no C file includes it by name; kept for reference). Versions: Japanese. */
/* NETHTTP.BIN: the resolver calls libhttp's C names. Declarations written for this decomp, only what the library C
   uses. Type sizes are stand-ins unless a matched function's layout depends on them. */
#ifndef NETHTTP_POSIX_NETDB_H
#define NETHTTP_POSIX_NETDB_H
#include <netinet/in.h>
struct hostent { char *h_name; char **h_aliases; int h_addrtype; int h_length; char **h_addr_list; };
int gethostbyname_r(const char *name, struct hostent *res, char *buf, unsigned int len, struct hostent **out, int *err);
#endif
