// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > bn_lib_free.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_lib_free.c).
   BN_init: clears a number that lives on the stack or inside another structure.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/bn/bn_lcl_2.h"

/* Clears a big number that lives inside another record or in a function's own short-lived working memory.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. BN_MONT_CTX_set_word and other
   key sums call it for their working numbers.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bn_lib_free.c BN_init
void BN_init(a) BIGNUM *a;
{
    memset(a, 0, sizeof(BIGNUM));
}
