// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > r_rand_def.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_rand_def.c).
   R_rand_get_default: the default generator, built from the SHA-1 method on first use.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the donor headers' and sources' names for these */
#define g_rrandDefault D_00718698
#define g_rrandDefaultNeedsInit D_007186AC
#include "rcom/r_rand.h"
#include <string.h>

extern RRandMeth g_rrandDefault;

extern int g_rrandDefaultNeedsInit;

/* Gives the library's usual source of random bytes. On first use it builds it from the SHA-1 method: SHA-1 is a
   standard fingerprint method, and stirring data through it gives bytes no one can guess. The RSA and Diffie-Hellman
   set-ups use it.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_rand_def.c R_rand_get_default
RRandMeth *R_rand_get_default(void) {
    if (g_rrandDefaultNeedsInit != 0) {
        memcpy(&g_rrandDefault, R_rand_meth_sha1(0), 20);
        g_rrandDefaultNeedsInit = 0;
    }
    return &g_rrandDefault;
}
