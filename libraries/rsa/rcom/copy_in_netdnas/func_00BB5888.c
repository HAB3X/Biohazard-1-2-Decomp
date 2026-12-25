// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BB5888.c */
/* netdnas: starts a keyed fingerprint with its key. The words these comments use are explained in libraries/README.md.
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

/* the shared donor headers' names for what this file uses; a comment gives the likely name */
#define func_001C4730 memcpy
#define func_001C48E8 memset
#define func_00BB1E68 func_006E2330 /* EVP_DigestInit */
#define func_00BB1F80 func_006E2448 /* EVP_DigestFinal */
#define func_00BB4640 func_006E4B08 /* EVP_MD_block_size */
#define func_00BB4918 func_006E4DE0 /* EVP_MD_CTX_copy */

#include "http/hmac_state.h"

/* Starts a keyed fingerprint (HMAC) with a key and a fingerprint method, either of which may be left out to keep the
   one already set. A key longer than the method's block (64 bytes for SHA-1) is first boiled down by the method itself;
   a shorter one is padded to 64 bytes with zeros. The key is then mixed by "exclusive or" with two fixed patterns (each
   byte with 0x36 for the inner sum, with 0x5C for the outer), and each sum is started with its mixed key, as the HMAC
   standard says. Out: 1, or 0 on failure. Probably SSL-C's HMAC_Init (SSL-C is RSA's secure-connection library): its
   instructions are the same as the routine of that name in NETHTTP.BIN, the game's secure web program. It keeps its
   address name because the game's symbol list already gives that name to the NETHTTP.BIN copy.
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB5888.c func_00BB5888
s32 func_006E5878(HmacContext *ctx, const u8 *key, s32 keyLength, const EVP_MD *method) {
    s32 changed = 0;
    s32 i;
    u8 pad[64];
    if (method) {
        changed = 1;
        ctx->method = method;
    } else {
        method = ctx->method;
    }
    if (key) {
        changed = 1;
        if (keyLength > func_006E4B08(method)) {
            if (!func_006E2330(ctx->working, method)) {
                return 0;
            }
            func_006E2418(ctx->working, key, keyLength);
            func_006E2448(ctx->working, ctx->key, &ctx->keyLength);
        } else {
            memcpy(ctx->key, key, keyLength);
            memset(ctx->key + keyLength, 0, 64 - keyLength);
            ctx->keyLength = keyLength;
        }
    }
    if (changed) {
        for (i = 0; i < 64; ++i) {
            pad[i] = ctx->key[i] ^ 0x36;
        }
        if (!func_006E2330(ctx->inner, method)) {
            return 0;
        }
        func_006E2418(ctx->inner, pad, func_006E4B08(method));
        for (i = 0; i < 64; ++i) {
            pad[i] = ctx->key[i] ^ 0x5c;
        }
        func_006E2330(ctx->outer, method);
        func_006E2418(ctx->outer, pad, func_006E4B08(method));
    }
    return func_006E4DE0(ctx->working, ctx->inner) != 0;
}
