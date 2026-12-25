// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA3490.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_usub: subtracts b's magnitude from a's into result and trims it; returns 0 without writing when b has more
   words than a. Derived from SSLeay / OpenSSL (notice below).
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - big number (BIGNUM): a number too large for one machine word, kept as a row of pieces of 64 bits each, lowest piece
     first.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* Adapted from OpenSSL 0.9.4, crypto/bn/bn_add.c (BN_usub).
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
#define func_00BA4428 bn_fix_top
#define func_00BA45C8 bn_expand2
#include "http/bignum.h"

/* Subtracts the size of `b` from the size of `a` (as if both were positive) into `result`; `a` must not be the
   smaller. Piece by piece from the bottom, a piece that goes below 0 borrows 1 from the next. Out: 1, or 0 when `a`
   has fewer pieces than `b` or memory runs out.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA3490.c func_00BA3490
int BN_usub(BIGNUM *result, const BIGNUM *a, const BIGNUM *b) {
    int max, min, i, borrow;
    const unsigned long *ap, *bp;
    unsigned long x, y, *rp;
    if (a->top < b->top) {
        return 0;
    }
    max = a->top;
    min = b->top;
    if (!bn_wexpand(result, max)) {
        return 0;
    }
    ap = a->d;
    bp = b->d;
    rp = result->d;
    borrow = 0;
    for (i = 0; i < min; i++) {
        x = *ap++;
        y = *bp++;
        if (borrow) {
            borrow = x <= y;
            x = x - y - 1;
        } else {
            borrow = x < y;
            x -= y;
        }
        *rp++ = x;
    }
    if (borrow) {
        while (i < max) {
            i++;
            x = *ap++;
            y = x - 1;
            *rp++ = y;
            if (x > y) {
                break;
            }
        }
    }
    if (rp != ap) {
        for (;;) {
            if (i++ >= max) {
                break;
            }
            rp[0] = ap[0];
            if (i++ >= max) {
                break;
            }
            rp[1] = ap[1];
            if (i++ >= max) {
                break;
            }
            rp[2] = ap[2];
            if (i++ >= max) {
                break;
            }
            rp[3] = ap[3];
            rp += 4;
            ap += 4;
        }
    }
    result->top = max;
    bn_fix_top(result);
    return 1;
}
