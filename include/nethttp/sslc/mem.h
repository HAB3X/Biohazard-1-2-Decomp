/* Declarations for the web and secure-connection code in the game's network programs: the names, record layouts and
   function lists that its files share.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* NETHTTP.BIN: RCOM's allocator, as SSL-C's code calls it. */
#ifndef NETHTTP_SSLC_MEM_H
#define NETHTTP_SSLC_MEM_H

extern void *R_malloc(unsigned int size);
extern void R_free(void *p);

#endif
