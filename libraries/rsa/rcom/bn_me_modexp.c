// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > bn_me_modexp.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_me_modexp.c).
   BN_ME_CTX_mod_exp: r = a^p on the context's modulus, with the trivial cases handled first.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "nethttp/sslc-2.1.0/crypto/bn/bn_lcl.h"
#include "rcom/bn_me.h"

void bn_zexpand(BIGNUM *a, int words);

/* Does the "raise to a power and take the remainder" sum that RSA scrambling is built on, through a working record's
   method: `r` becomes `a` to the power `p`, remainder taken by the record's modulus. Out: 0 when done (in this
   library 0 is success); otherwise what the method's own power sum gives. The easy cases are answered here first, each
   with 0: `a` is 0 (the answer is 0), the power is 0 (the answer is 1), the power is 1 (the answer is `a`).
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. The key sums call it while the
   game sets up a secure connection to the online servers.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bn_me_modexp.c BN_ME_CTX_mod_exp
int BN_ME_CTX_mod_exp(mectx, r, a, p, unused5, ctx)
BN_ME_CTX *mectx;
BIGNUM *r;
BIGNUM *a;
BIGNUM *p;
void *unused5;
BN_CTX *ctx;
{
    if (a->top == 0 || (a->top == 1 && a->d[0] == 0)) {
        BN_set_word(r, 0);
        return (0);
    }
    if (p != 0) {
        if (p->top == 0 || (p->top == 1 && p->d[0] == 0)) {
            BN_set_word(r, 1);
            return (0);
        } else if (p->top == 1 && p->d[0] == 1) {
            BN_copy(r, a);
            return (0);
        }
    }
    /* match: Outbreak calls bn_zexpand */
    /* Pad `a` with zero pieces to the method's size, then hand the sum to the method. */
    bn_zexpand(a, mectx->meth->nwords);

    return ((*mectx->meth->opFn)(mectx, r, a, p, ctx));
}
