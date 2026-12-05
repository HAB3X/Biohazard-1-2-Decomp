// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_me_ctx.c). */
/*
 * BN_ME_CTX_new, BN_ME_CTX_free and BN_ME_CTX_set: a context of a modular exponentiation method,
 * built and driven through the BN_ME_METH of the method.
 */
/* Builds a context with the constructFn of the method (the default one when methods is 0). */

#include <stdio.h>
#include "openbn/sslc-2.1.0/crypto/bn/bn.h"
#include "openbn/rcom-1.1.0/bn_me.h"

// src: OPENBN ref/rcom-1.1.0/bn_me_ctx.c BN_ME_CTX_free
void BN_ME_CTX_free(BN_ME_CTX *ctxArg) {
    (*ctxArg->meth->destroyFn)(ctxArg);
}
