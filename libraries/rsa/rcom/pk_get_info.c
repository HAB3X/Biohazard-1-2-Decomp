// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > pk_get_info.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_get_info.c).
   PK_get_info: asks the PK method for a property.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/pk_int.h"

/* Asks a PK record for a detail, by number. Out: the method's answer (0 when it worked).
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/pk_get_info.c PK_get_info
int PK_get_info(PK_CTX *ctxArg, int type, void *which, void *out) {
    return (*ctxArg->methods->getInfoFn)(ctxArg, type, which, out);
}
