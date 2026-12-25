// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB1E68.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   File 2's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   EVP_DigestInit: selects the digest (null keeps the current one), gets memory for its state when there is none or too
   little (new memory is cleared, old memory is kept as it is), runs RCOM's optional parameter step, then the digest's
   init. Derived from SSLeay / OpenSSL (notice below).
   Words: digest: a fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways); cipher: one
   way of scrambling data with a key (DES, RC2 and RC4 are three); error report a/b/c: a note kept in a list for a
   developer (no player sees it); a is the library part, b the function, c the fault, and a fault of 2048 or more is one
   passed up from another part (2048 plus that part's number). Other words: libraries/README.md.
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
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free
#include "http/hmac_state.h"

typedef struct {
    EVP_MD digest;
    void (*prepare)(void *state, const void *parameter);
    const void *parameter;
} RcomDigestMethod;

/* Starts a fingerprint sum with a given method (or the record's own when none is given), getting memory for it when
   needed. Out: 1, or 0 with an error noted.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called by crypto_sslc_digest_init,
   ssl3_init_finished_mac and 2 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB1E68.c func_00BB1E68
s32 EVP_DigestInit(RcomEvpDigest *ctx, const EVP_MD *method) {
    const RcomDigestMethod *extended;
    /* Use the given method and keep it, or fall back to the one the record has. */
    if (!method) {
        method = ctx->method;
    } else {
        ctx->method = method;
    }
    if (!method) {
        /* Error report 6/113/117 (EVP): no fingerprint method was given. */
        ERR_put_error(6, 113, 117, 0, 0);
        return 0;
    }
    /* The method's working state needs ctx_size bytes: when the record has no state, or too small a one, get new memory
       and clear it. An old state that is big enough is kept as it is, not cleared. */
    if (!ctx->state || (s32)ctx->stateSize < method->ctx_size) {
        if (ctx->state) {
            R_free(ctx->state);
        }
        ctx->state = R_malloc(method->ctx_size);
        if (!ctx->state) {
            /* Error report 6/113/33 (EVP): out of memory. */
            ERR_put_error(6, 113, 33, 0, 0);
            return 0;
        }
        memset(ctx->state, 0, method->ctx_size);
    }
    /* Note the size, run the method's own setting-up step when it has one, and start the sum. */
    ctx->stateSize = method->ctx_size;
    extended = (const RcomDigestMethod *)method;
    if (extended->prepare) {
        extended->prepare(ctx->state, extended->parameter);
    }
    method->init(ctx->state);
    return 1;
}
