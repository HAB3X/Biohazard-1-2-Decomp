// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > bn_frommont2.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_frommont2.c). BN_from_montgomery. RCOM uses a
   single BN_CTX temporary, takes the word count from mont->nwords and adds the carry of each reduction step in two
   steps instead of rippling it.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "nethttp/sslc-2.1.0/crypto/bn/bn_lcl.h"
/* match: RCOM calls bn_fix_top */
#undef bn_fix_top

void bn_fix_top(BIGNUM *a);

/* Takes a big number out of Montgomery form, the speed-up form used inside the power sum. Out: 1, or 0 when memory
   runs out.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. The power sums call it at
   their end, while the game sets up a secure connection to the online servers.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bn_frommont2.c BN_from_montgomery
int BN_from_montgomery(ret, a, mont, ctx)
BIGNUM *ret;
BIGNUM *a;
BN_MONT_CTX *mont;
BN_CTX *ctx;
{
    BIGNUM *n, *t1;
    BN_ULONG *ap, *np, *rp, n0, v;
    BN_ULONG c;
    BN_ULONG *bp;
    int al, nl, max, i;
    int retn = 0;

    t1 = &(ctx->bn[ctx->tos]);
    if (!BN_copy(t1, a)) {
        goto err;
    }
    n = &(mont->N);

    ap = a->d;
    al = mont->nwords;

    nl = n->top;
    if ((al == 0) || (nl == 0)) {
        t1->top = 0;
        return (1);
    }

    max = (nl + al + 1);
    if (bn_wexpand(t1, max) == NULL) {
        goto err;
    }
    if (bn_wexpand(ret, max) == NULL) {
        goto err;
    }

    t1->neg = a->neg ^ n->neg;
    np = n->d;
    rp = t1->d;
    bp = &(t1->d[nl]);

    for (i = t1->top; i < max; i++) {
        t1->d[i] = 0;
    }

    t1->top = max;
    n0 = mont->n0;

    c = 0;
    for (i = 0; i < nl; i++) {
        v = bn_mul_add_words(rp, np, nl, (rp[0] * n0));
        v += c;
        c = (v < c);
        if ((*bp += v) < v) {
            c++;
        }
        bp++;
        rp++;
    }
    *bp = c;

    bn_fix_top(t1);

    BN_rshift(ret, t1, mont->nwords * BN_BITS2);

    if (BN_ucmp(ret, &(mont->N)) >= 0) {
        BN_usub(ret, ret, &(mont->N));
    }
    retn = 1;
err:
    return (retn);
}
