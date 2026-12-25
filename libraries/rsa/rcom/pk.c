// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > pk.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk.c). The PK layer of RCOM: a public key context
   (PK_CTX) driven through a table of methods (PK_METH). The operations share opFn with an opcode: 1 private encrypt, 3
   public encrypt, 4 public decrypt, 6 phase 2, 10 sign.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/pk_int.h"
#include "rcom/r_eitem.h"
#include "rcom/r_eitems.h"

/* First half of a key exchange through a PK record: makes this side's secret and public values. (A PK record holds one
   public-key method, RSA or Diffie-Hellman, behind a small table of its routines.) The secure connection's
   Diffie-Hellman key exchange calls it. Out: the method's answer (0 when it worked).
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/pk.c PK_phase1
int PK_phase1(PK_CTX *ctxArg, void *flags) {
    return (*ctxArg->methods->phase1Fn)(ctxArg, 5, 0, flags);
}

/* Second half of a key exchange through a PK record: combines this side's secret with the other side's public value to
   give the shared secret. Out: the method's answer (0 when it worked).
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/pk.c PK_phase2
int PK_phase2(PK_CTX *ctxArg, unsigned char *out, int *outLen, unsigned int outMax, unsigned char *in,
              unsigned int inLen, void *unused) {
    return (*ctxArg->methods->opFn)(ctxArg, 6, out, outLen, outMax, in, inLen, unused);
}
