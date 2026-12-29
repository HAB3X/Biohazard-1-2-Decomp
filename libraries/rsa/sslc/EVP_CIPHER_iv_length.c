// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > EVP_CIPHER_iv_length.c */
/* NETHTTP.BIN: SSL-C's EVP_CIPHER_iv_length.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md. */

#include "ssl/crypto/evp/evp_2.h"

/* Gives how long a starting value (the block mixed into the first block of data) a scrambling method wants, in bytes.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check. */
// src: DW4 src/cri/adxt.c ADXT_GetRna
int EVP_CIPHER_iv_length(EVP_CIPHER *cipher) {
    return cipher->iv_len;
}
