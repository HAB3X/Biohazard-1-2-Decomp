// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > pk_get_eitem.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_get_eitem.c). PK_get_eitem: getInfoFn with type 257
   (an R_EITEM), the arguments swapped.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/pk_int.h"

/* Asks a PK record for one of its named values (detail 257). DH_get uses it. Out: the method's answer (0 when it
   worked).
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/pk_get_eitem.c PK_get_eitem
int PK_get_eitem(PK_CTX *ctxArg, void *idx, void *buf, void *unused) {
    return (*ctxArg->methods->getInfoFn)(ctxArg, 257, buf, idx);
}
