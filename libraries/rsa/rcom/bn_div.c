// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > bn_div.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_div.c). BN_div: SSLeay's long division of
   bignums, with RCOM's changes: the BN_CTX temporaries taken by address, BN_usub and bn_div_words. With 64-bit
   words the file is built without BN_LLONG, so the quotient estimate uses SSLeay's mul64, not a double-word
   product.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "nethttp/sslc-2.1.0/crypto/bn/bn.h"
/* match: built without BN_LLONG (the original multiplies with mul64, four __muldi3 calls) */
#undef BN_LLONG
#include "nethttp/sslc-2.1.0/crypto/bn/bn_lcl.h"
/* match: RCOM calls bn_fix_top */
#undef bn_fix_top

void bn_fix_top(BIGNUM *a);

/* Divides one big number by another, giving the quotient and the remainder (either may be left out). (The security
   library's sums are done on "big numbers": whole numbers hundreds of digits long, held as arrays of 64-bit pieces.)
   It is long division, one 64-bit piece of the answer at a time: guess the piece from the top pieces, correct the
   guess, subtract. Out: 1; 0 when the divisor is zero or memory runs out.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. The security code's remainder
   sums (BN_mod) use it while the game sets up a secure connection to the online servers.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bn_div.c BN_div, with the non-BN_LLONG quotient test of ref/sslc-2.1.0/crypto/bn/bn_div.c
int BN_div(dv, rm, num, divisor, ctx)
BIGNUM *dv;
BIGNUM *rm;
BIGNUM *num;
BIGNUM *divisor;
BN_CTX *ctx;
{
    int norm_shift, i, j, loop;
    BIGNUM *tmp, wnum, *snum, *sdiv, *res;
    BN_ULONG *resp, *wnump;
    BN_ULONG d0, d1;
    int num_n, div_n;

    /* Step 1. Dividing by zero fails. A number smaller than the divisor gives 0, with the number itself left over. */
    if ((divisor->top == 0) || (divisor->top == 1 && divisor->d[0] == 0)) {
        return (0);
    }

    if (BN_ucmp(num, divisor) < 0) {
        if (rm != NULL) {
            if (BN_copy(rm, num) == NULL) {
                return (0);
            }
        }
        if (dv != NULL) {
            BN_zero(dv);
        }
        return (1);
    }

    /* Step 2. Take working numbers from the record `ctx`. */
    tmp = &(ctx->bn[ctx->tos]);
    tmp->neg = 0;
    snum = &(ctx->bn[ctx->tos + 1]);
    sdiv = &(ctx->bn[ctx->tos + 2]);
    if (dv == NULL) {
        res = &(ctx->bn[ctx->tos + 3]);
    } else {
        res = dv;
    }

    /* Step 3. Shift both numbers up (multiply by a power of two) until the divisor's top piece has its top bit set,
       which keeps each guess close to right. The number gets one piece more of shift. */
    norm_shift = BN_BITS2 - ((BN_num_bits(divisor)) % BN_BITS2);
    BN_lshift(sdiv, divisor, norm_shift);
    sdiv->neg = 0;
    norm_shift += BN_BITS2;
    BN_lshift(snum, num, norm_shift);
    snum->neg = 0;
    div_n = sdiv->top;
    num_n = snum->top;
    loop = num_n - div_n;

    /* Step 4. `wnum` looks at the top part of the number, as many pieces as the divisor has: the part being divided
       now. Its room is set one piece bigger than it really is; it never grows into it. */
    BN_init(&wnum);
    wnum.d = &(snum->d[loop]);
    wnum.top = div_n;
    wnum.max = snum->max + 1;

    /* The divisor's top two pieces, for the guesses. */
    d0 = sdiv->d[div_n - 1];
    d1 = (div_n == 1) ? 0 : sdiv->d[div_n - 2];

    /* Where the number's top piece is. */
    wnump = &(snum->d[num_n - 1]);

    /* Step 5. Room for the answer: one piece per step; its sign is minus when exactly one input was negative. */
    if (!bn_wexpand(res, (loop + 1))) {
        goto err;
    }
    res->neg = (num->neg ^ divisor->neg);
    res->top = loop;
    resp = &(res->d[loop - 1]);

    /* Room for the divisor times one guess. */
    if (!bn_wexpand(tmp, (div_n + 1))) {
        goto err;
    }

    /* The answer's top piece is 1 when the top part is at least the divisor, else there is no such piece. */
    if (BN_ucmp(&wnum, sdiv) >= 0) {
        if (!BN_usub(&wnum, &wnum, sdiv)) {
            goto err;
        }
        *resp = 1;
        res->d[res->top - 1] = 1;
    } else {
        res->top--;
    }
    resp--;

    /* Step 6. One piece of the answer per pass, from the top: */
    for (i = 0; i < loop - 1; i++) {
        BN_ULONG q, n0, n1;
        BN_ULONG l0;

        /* take in the next piece of the number, and guess the answer's piece from the top two pieces; */
        wnum.d--;
        wnum.top++;
        n0 = wnump[0];
        n1 = wnump[-1];
        if (n0 == d0) {
            q = BN_MASK2;
        } else {
            q = bn_div_words(n0, n1, d0);
        }
        {
            BN_ULONG t1l, t1h, t2l, t2h, t3l, t3h, ql, qh, t3t;

            /* lower the guess while it times the divisor's top two pieces is more than the top three pieces of the
               number (BN_LLONG, a 16-byte number type, is not used: mul64 does it in halves); */
            t1h = n0;
            t1l = n1;
            for (;;) {
                t2l = LBITS(d1);
                t2h = HBITS(d1);
                ql = LBITS(q);
                qh = HBITS(q);
                mul64(t2l, t2h, ql, qh);

                t3t = LBITS(d0);
                t3h = HBITS(d0);
                mul64(t3t, t3h, ql, qh);
                t3l = (t1l - t3t) & BN_MASK2;
                if (t3l > t1l) {
                    t3h++;
                }
                t3h = (t1h - t3h) & BN_MASK2;

                if (t3h) {
                    break;
                }
                if (t2h < t3l) {
                    break;
                }
                if ((t2h == t3l) && (t2l <= wnump[-2])) {
                    break;
                }

                q--;
            }
        }
        /* take the guess times the divisor off; if that went below zero, the guess was 1 too big: add the divisor
           back and lower it; */
        l0 = bn_mul_words(tmp->d, sdiv->d, div_n, q);
        tmp->d[div_n] = l0;
        for (j = div_n + 1; j > 0; j--) {
            if (tmp->d[j - 1]) {
                break;
            }
        }
        tmp->top = j;

        j = wnum.top;
        BN_sub(&wnum, &wnum, tmp);

        snum->top = snum->top + wnum.top - j;

        if (wnum.neg) {
            q--;
            j = wnum.top;
            BN_add(&wnum, &wnum, sdiv);
            snum->top += wnum.top - j;
        }
        /* store the piece and move down one. */
        *(resp--) = q;
        wnump--;
    }
    /* Step 7. What is left is the remainder: shift it back down and give it the number's sign. */
    bn_fix_top(snum);
    if (rm != NULL) {
        i = num->neg;
        BN_rshift(rm, snum, norm_shift);
        rm->neg = i;
    }
    return (1);
err:
    return (0);
}
