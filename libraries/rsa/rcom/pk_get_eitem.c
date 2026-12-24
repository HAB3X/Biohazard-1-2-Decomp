// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > pk_get_eitem.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_get_eitem.c). PK_get_eitem: getInfoFn with type 257
   (an R_EITEM), the arguments swapped.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */

#include "rcom/pk_int.h"

// src: OPENBN ref/rcom-1.1.0/pk_get_eitem.c PK_get_eitem
int PK_get_eitem(PK_CTX *ctxArg, void *idx, void *buf, void *unused) {
    return (*ctxArg->methods->getInfoFn)(ctxArg, 257, buf, idx);
}
