// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > bn_mont_word.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_mont_word.c). BN_MONT_CTX_set_word: BN_MONT_CTX_set
   for the word method. The inverse is BN_mod_inverse_word on the low word, ri is 1, nwords is the word count of the
   modulus, RR is 2^(nwords * 128) mod N, and RR is padded with zero words up to nwords without changing its top.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "nethttp/sslc-2.1.0/crypto/bn/bn_lcl.h"

void bn_zexpand(BIGNUM *a, int words);

/* Prepares the Montgomery speed-up for one modulus: keeps the modulus, and works out the two helper values every
   later sum needs. Out: 1, or 0 for a modulus of 0. R is 2 to the power 64 (one piece); RR is 2 to the power
   (128 times the number of pieces), remainder taken by the modulus, used to bring numbers into Montgomery form.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. bn_mont_ctx_set_word calls it
   when a key's modulus is set, while the game sets up a secure connection to the online servers.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bn_mont_word.c BN_MONT_CTX_set_word
int BN_MONT_CTX_set_word(mont, mod, ctx)
BN_MONT_CTX *mont;
BIGNUM *mod;
BN_CTX *ctx;
{
    BIGNUM tmp;
    BIGNUM *R;
    BN_ULONG buf0;
    BN_ULONG ninv;
    int i;

    if (mod->top == 0) {
        return (0);
    }

    BN_init(&tmp);

    /* Step 1. Keep the modulus, and count its 64-bit pieces. RR is used as a working place for R first. */
    R = &(mont->RR);
    BN_copy(&(mont->N), mod);

    mont->ri = 1;
    mont->nwords = (BN_num_bits(mod) + 63) / 64;

    BN_set_word(R, 0);
    BN_set_bit(R, 64);

    /* Step 2. Ri, the inverse of R taken by the modulus's lowest piece; then R times Ri, less 1. */
    buf0 = mod->d[0];

    ninv = BN_mod_inverse_word(buf0);
    BN_set_word(&tmp, ninv);
    BN_lshift(&tmp, &tmp, 64);

    if (tmp.top != 0 && !(tmp.top == 1 && tmp.d[0] == 0)) {
        BN_sub_word(&tmp, 1);
    } else {
        BN_set_word(&tmp, (BN_ULONG)-1);
    }

    /* Step 3. n0, the helper every Montgomery step uses: (R times Ri, less 1) divided by the lowest piece. */
    mont->n0 = bn_div_words((tmp.top < 2) ? 0 : tmp.d[1], (tmp.top <= 0) ? 0 : tmp.d[0], buf0);
    BN_free(&tmp);

    /* Step 4. RR, for bringing numbers into Montgomery form: 2 to the power (128 times the pieces), less the
       modulus as often as it goes. */
    BN_set_word(&(mont->RR), 0);
    BN_set_bit(&(mont->RR), mont->nwords * 128);
    BN_mod(&(mont->RR), &(mont->RR), &(mont->N), ctx);

    /* match: Outbreak calls bn_zexpand */
    bn_zexpand(&(mont->RR), mont->nwords);

    return (1);
}
