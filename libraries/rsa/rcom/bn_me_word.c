// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > bn_me_word.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_me_word.c).
   BN_ME_METH_word: the word-level Montgomery method.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the donor headers' and sources' names for these */
#define g_bn_me_meth_word D_0071B4D0
#include <stdio.h>
#include "ssl/crypto/bn/bn_2.h"
#include "rcom/bn_me.h"
#include "rcom/r_com.h"
#include <string.h>

extern BN_ME_METH g_bn_me_meth_word;

/* Gives the built-in power-sum method that works on 64-bit pieces.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bn_me_word.c BN_ME_METH_word
BN_ME_METH *BN_ME_METH_word(void) {
    return &g_bn_me_meth_word;
}
