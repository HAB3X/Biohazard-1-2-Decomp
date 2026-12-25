// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > bn_me_ctx.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_me_ctx.c).
   BN_ME_CTX_free: destroys a modular exponentiation context through its method.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/bn/bn_2.h"
#include "rcom/bn_me.h"

/* Frees a power-sum working record, through its method's own function.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. The key clean-up functions
   (pk_rsa_sslc_cleanup, pk_dh_sslc_cleanup) call it when the online code is done with a key.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bn_me_ctx.c BN_ME_CTX_free
void BN_ME_CTX_free(BN_ME_CTX *ctxArg) {
    (*ctxArg->meth->destroyFn)(ctxArg);
}
