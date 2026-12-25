// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > pk_pub_enc.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_pub_enc.c).
   PK_pub_enc: public key encryption through the PK method.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/pk_int.h"

/* Scrambles with the public key through a PK record. Out: the method's answer (0 when it worked).
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/pk_pub_enc.c PK_pub_enc
int PK_pub_enc(PK_CTX *ctxArg, void *outBuf, void *outLenPtr, void *bufCap, void *in, void *inLen, void *padFlags) {
    return (*ctxArg->methods->opFn)(ctxArg, 3, outBuf, outLenPtr, bufCap, in, inLen, padFlags);
}
