// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA5F08.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_add_word: adds one unsigned word to a signed number, in place. Derived from SSLeay / OpenSSL (notice below).
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - big number (BIGNUM): a number too large for one machine word, kept as a row of pieces of 64 bits each, lowest piece
     first.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* Adapted from SSLeay 0.9.1b, crypto/bn/bn_word.c (BN_add_word).
 * licence: ssleay (see THIRD_PARTY.md) */
/* Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com)
 * All rights reserved.
 *
 * This package is an SSL implementation written
 * by Eric Young (eay@cryptsoft.com).
 * The implementation was written so as to conform with Netscapes SSL.
 *
 * This library is free for commercial and non-commercial use as long as
 * the following conditions are aheared to.  The following conditions
 * apply to all code found in this distribution, be it the RC4, RSA,
 * lhash, DES, etc., code; not just the SSL code.  The SSL documentation
 * included with this distribution is covered by the same copyright terms
 * except that the holder is Tim Hudson (tjh@cryptsoft.com).
 *
 * Copyright remains Eric Young's, and as such any Copyright notices in
 * the code are not to be removed.
 * If this package is used in a product, Eric Young should be given attribution
 * as the author of the parts of the library used.
 * This can be in the form of a textual message at program startup or
 * in documentation (online or textual) provided with the package.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *    "This product includes cryptographic software written by
 *     Eric Young (eay@cryptsoft.com)"
 *    The word 'cryptographic' can be left out if the rouines from the library
 *    being used are not cryptographic related :-).
 * 4. If you include any Windows specific code (or a derivative thereof) from
 *    the apps directory (application code) you must include an acknowledgement:
 *    "This product includes software written by Tim Hudson (tjh@cryptsoft.com)"
 *
 * THIS SOFTWARE IS PROVIDED BY ERIC YOUNG ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 *
 * The licence and distribution terms for any publically available version or
 * derivative of this code cannot be changed.  i.e. this code cannot simply be
 * copied and put under another distribution licence
 * [including the GNU Public Licence.]
 */

/* The shared headers below still use the address names (func_...) of the decomp the code came from; these lines
   turn them into the library's own names. */
#define func_00BA45C8 bn_expand2
#define func_00BA6058 BN_sub_word
#include "http/bignum.h"

/* Adds one ordinary number to a big number, carrying upwards. A negative big number has the number taken from its
   size instead (it may cross zero and turn positive). Out: 1, or 0 when memory runs out.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA5F08.c func_00BA5F08
int BN_add_word(BIGNUM *number, unsigned long word) {
    unsigned long sum;
    int i;
    if (!word) {
        return 1;
    }
    if (number->neg) {
        if (number->top > 1) {
            number->neg = 0;
            i = BN_sub_word(number, word);
            number->neg = 1;
            return i;
        }
        sum = number->d[0];
        if (sum > word) {
            number->d[0] = sum - word;
        } else if (sum < word) {
            number->neg = 0;
            number->d[0] = word - sum;
        } else {
            number->neg = 0;
            number->top = 0;
        }
        return 1;
    }
    if (!bn_wexpand(number, number->top + 1)) {
        return 0;
    }
    number->d[number->top] = 0;
    i = 0;
    for (;;) {
        sum = number->d[i] + word;
        number->d[i] = sum;
        if (word > sum) {
            word = 1;
        } else {
            break;
        }
        i++;
    }
    if (i >= number->top) {
        number->top++;
    }
    return 1;
}
