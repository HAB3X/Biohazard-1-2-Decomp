// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > pk_scan.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk.c).
   PK_CTX_set: sets a PK context's method and runs its init function.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/pk_int.h"
#include "rcom/r_eitem.h"
#include "rcom/r_eitems.h"

/* Gives a PK record its method and starts it with a list of named values. Out: the method's start-up answer (0 when it
   worked).
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/pk.c PK_CTX_set
int PK_CTX_set(PK_CTX *ctxArg, PK_METH *methods, void *eitems, void *unused4, void *unused5) {
    ctxArg->methods = methods;
    return (*methods->initFn)(ctxArg, eitems, unused4, unused5);
}
