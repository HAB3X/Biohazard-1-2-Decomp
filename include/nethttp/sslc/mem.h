/* NETHTTP.BIN: RCOM's allocator, as SSL-C's code calls it. */
#ifndef NETHTTP_SSLC_MEM_H
#define NETHTTP_SSLC_MEM_H

extern void *R_malloc(unsigned int size);
extern void R_free(void *p);

#endif
