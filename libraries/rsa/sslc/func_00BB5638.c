// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB5638.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   File 2's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   HMAC_new: an HMAC context with its three digest contexts. Derived from SSLeay / OpenSSL (notice below).
   Words: HMAC: a fingerprint mixed with a secret key, so only the key holder can make or check it; digest: a
   fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways); cipher: one way of scrambling
   data with a key (DES, RC2 and RC4 are three); error report a/b/c: a note kept in a list for a developer (no player
   sees it); a is the library part, b the function, c the fault, and a fault of 2048 or more is one passed up from
   another part (2048 plus that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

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

/* the shared headers below still use these donor placeholders */
#define func_001C48E8 memset
#define func_00BB3380 ERR_put_error
#define func_00BB4858 EVP_MD_CTX_new
#define func_00BB48D0 EVP_MD_CTX_free
#define func_00BC0A38 R_malloc
#include "http/hmac_state.h"

/* Makes an empty keyed-fingerprint record with its three working parts. Out: the record, or 0 when memory runs out (an
   error is noted only when a working part could not be made).
   @bug: when a working part cannot be made, the record itself is never freed.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called by crypto_sslc_digest_ctx_init.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB5638.c func_00BB5638
HmacContext *HMAC_new(void) {
    HmacContext *ctx = R_malloc(sizeof(*ctx));
    if (ctx) {
        memset(ctx, 0, sizeof(*ctx));
        if ((ctx->working = EVP_MD_CTX_new()) && (ctx->inner = EVP_MD_CTX_new()) && (ctx->outer = EVP_MD_CTX_new())) {
            return ctx;
        }
        if (ctx->working) {
            EVP_MD_CTX_free(ctx->working);
        }
        if (ctx->inner) {
            EVP_MD_CTX_free(ctx->inner);
        }
        if (ctx->outer) {
            EVP_MD_CTX_free(ctx->outer);
        }
        /* Error report 24/100/33 (HMAC): out of memory. */
        ERR_put_error(24, 100, 33, 0, 0);
    }
    return 0;
}
