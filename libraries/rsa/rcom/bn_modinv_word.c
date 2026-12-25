// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > bn_modinv_word.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_modinv_word.c). BN_mod_inverse_word: the inverse
   of the word base 2^64 modulo n (Ri, which BN_MONT_CTX_set_word uses) with the extended Euclidean algorithm on
   registers, starting from q = floor(2^64 / n) and r = 2^64 mod n computed from -n. The sign is tracked apart. Returns
   0 when n is not invertible.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/bn/bn_lcl_2.h"

/* Finds the number below `n` that, multiplied by 2 to the power 64, leaves a remainder of 1 when divided by `n` (the
   inverse of 2 to the power 64, taken by `n`). The Montgomery speed-up needs it once for each modulus. Out: that
   number, or 0 when there is none (`n` and 2 to the power 64 share a factor, as when `n` is even).
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. BN_MONT_CTX_set_word calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bn_modinv_word.c BN_mod_inverse_word
BN_ULONG BN_mod_inverse_word(n)
BN_ULONG n;
{
    BN_ULONG a, b, k1, k0, r, q, ret, t;
    int sign;

    k1 = 0;
    k0 = 1;
    a = 0;
    b = n;
    sign = 1;

    /* Step 1. The first step of Euclid's method by hand, because 2 to the power 64 does not fit in a 64-bit piece:
       -n is 2 to the power 64 minus n, so its quotient plus 1 and its remainder are those of 2 to the power 64. */
    t = -b;
    q = t / b + 1;
    r = t % b;

    t = a;
    a = b;
    b = r;

    t = k0;
    r = k0;
    k0 = k1;
    k1 = t;

    sign = -sign;

    /* Step 2. Euclid's method: divide again and again, keeping the running multipliers (k0, k1) and their sign. */
    while (b != 0) {
        q = a / b;
        r = a % b;
        t = q * k1 + k0;
        k0 = k1;
        k1 = t;
        a = b;
        b = r;
        sign = -sign;
    }

    /* Step 3. Put the sign right; when the two numbers share no factor (the last remainder is 1) the multiplier is
       the answer. */
    if (sign < 0) {
        k0 = n - k0;
    }

    if (a == 1) {
        ret = k0 % n;
    } else {
        ret = 0;
    }

    return (ret);
}
