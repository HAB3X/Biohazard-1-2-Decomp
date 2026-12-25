// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > bn_modmulmont.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_modmulmont.c). BN_mod_mul_montgomery of RCOM: calls
   the word kernels directly (bn_sqr_normal to square, bn_mul_normal to multiply; Outbreak's copy has no comba
   kernels), zeroes the product up to 2 * nl words and reduces it with bn_from_montgomery_words.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "nethttp/sslc-2.1.0/crypto/bn/bn_lcl.h"
/* match: RCOM calls bn_fix_top */
#undef bn_fix_top

void bn_fix_top(BIGNUM *a);

/* Multiplies two big numbers held in Montgomery form and reduces the result, in one go. Out: 1, or 0 on failure.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. The power sums call it at each
   step, while the game sets up a secure connection to the online servers.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bn_modmulmont.c BN_mod_mul_montgomery
int BN_mod_mul_montgomery(r, a, b, mont, ctx)
BIGNUM *r, *a, *b;
BN_MONT_CTX *mont;
BN_CTX *ctx;
{
    BIGNUM *tmp, *tmp2;
    int retn = 0;
    int nl;
    int i;

    nl = mont->nwords;

    tmp = &(ctx->bn[ctx->tos++]);
    tmp2 = &(ctx->bn[ctx->tos++]);

    if (bn_wexpand(tmp, nl + nl) == NULL) {
        goto err;
    }
    if (bn_wexpand(r, nl + nl) == NULL) {
        goto err;
    }

    if (a == b) {
        if (bn_wexpand(tmp2, nl + nl) == NULL) {
            goto err;
        }
        bn_sqr_normal(tmp->d, a->d, a->top, tmp2->d);
    } else {
        /* match: Outbreak has no comba kernels here */
        bn_mul_normal(tmp->d, a->d, a->top, b->d, b->top);
    }

    i = a->top + b->top;
    while (i < nl + nl) {
        tmp->d[i] = 0;
        i++;
    }
    tmp->top = nl + nl;
    tmp->neg = 0;

    retn = 1;
    bn_from_montgomery_words(r->d, tmp->d, mont->N.d, nl, mont->n0);
    r->top = nl;
    r->neg = 0;
    bn_fix_top(r);
err:
    ctx->tos -= 2;
    return (retn);
}
