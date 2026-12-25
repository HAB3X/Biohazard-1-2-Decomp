// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > dsa > dsa_internal.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (dsa_internal.c). DSA_new_internal and DSA_free_internal: the
   default constructor and destructor of the DSA method table. SSL-C adds flags (1 at creation), method_mont_p (a
   Montgomery context, freed with BN_MONT_CTX_free) and moves references after them.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - big number (BIGNUM): a number too large for one machine word, kept as a row of pieces of 64 bits each, lowest piece
     first.
   - RSA, DSA: the two kinds of key pair the library signs and scrambles with.
   - @bug: a mistake in the original code, kept because the game has it.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "rcom/r_com.h"
#include "ssl/crypto/bn/bn_2.h"
#include "ssl/crypto/dsa/dsa_2.h"

#line 15

/* Makes an empty DSA key record (52 bytes; DSA is a way of signing) with no numbers yet, one user, and the
   speed-up mark set (mark 1: dsa_sign_setup_cb keeps a ready-made sum table for the key's prime).
   @bug: it never checks that the memory was given; with none, the game would crash here.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/dsa/dsa_internal.c DSA_new_internal
DSA *DSA_new_internal(void) {
    DSA *ret;

    ret = (DSA *)R_malloc(52);
    ret->pad = 0;
    ret->version = 0;
    ret->write_params = 1;
    ret->p = 0;
    ret->q = 0;
    ret->g = 0;
    ret->pub_key = 0;
    ret->priv_key = 0;
    ret->kinv = 0;
    ret->r = 0;
    ret->method_mont_p = 0;
    ret->flags = 1;
    ret->references = 1;
    return ret;
}
