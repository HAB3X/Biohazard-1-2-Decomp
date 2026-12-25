// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > ssl > t1_enc.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (t1_enc.c).
   The TLS 1 pseudo-random function (P_MD5 xor P_SHA-1) and the handshake digest for a certificate signature.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* ssl/t1_enc.c */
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
#include <stdio.h>
#include "ssl/crypto/evp/evp_2.h"
#include "ssl/crypto/hmac/hmac_2.h"
#include "ssl/ssl/ssl_locl_2.h"

/* TLS: stretches a secret into any number of bytes with one fingerprint method: a chain of keyed fingerprints over
   the seed, each round giving one fingerprint's worth of output. Out: 1, or 0 on failure.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by tls1_PRF.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/t1_enc.c tls1_P_hash
int tls1_P_hash(md, sec, sec_len, seed, seed_len, out, olen)
EVP_MD *md;
unsigned char *sec;
int sec_len;
unsigned char *seed;
int seed_len;
unsigned char *out;
int olen;
{
    int chunk, n;
    int ret = 0;
    unsigned int j;
    HMAC_CTX *ctx = NULL;
    HMAC_CTX *ctx_tmp = NULL;
    unsigned char A1[HMAC_MAX_MD_CBLOCK];
    unsigned int A1_len;

    /* `chunk`: one fingerprint's size (MD5 16 bytes, SHA-1 20). Make two keyed-fingerprint records (HMAC: a
       checksum mixed with a secret key, here `sec`). */
    chunk = EVP_MD_size(md);

    ctx = HMAC_new();
    ctx_tmp = HMAC_new();
    if ((ctx == NULL) || (ctx_tmp == NULL)) {
        goto err;
    }

    /* A1: the keyed fingerprint of the seed. */
    if (!HMAC_Init(ctx, sec, sec_len, md)) {
        goto err;
    }
    HMAC_Update(ctx, seed, seed_len);
    if (!HMAC_Final(ctx, A1, &A1_len)) {
        goto err;
    }

    /* Each round: output the keyed fingerprint of A and the seed, and make the next A as the keyed fingerprint of
       the last one, until `olen` bytes are written (the last round keeps only what is still needed). */
    n = 0;
    for (;;) {
        if (!HMAC_Init(ctx, NULL, 0, NULL)) {
            goto err; /* re-init */
        }
        HMAC_Update(ctx, A1, A1_len);
        if (!HMAC_copy(ctx_tmp, ctx)) {
            goto err; /* Copy for A2 */
        }
        HMAC_Update(ctx, seed, seed_len);

        if (olen > chunk) {
            if (!HMAC_Final(ctx, out, &j)) {
                goto err;
            }
            out += j;
            olen -= j;
            if (!HMAC_Final(ctx_tmp, A1, &A1_len)) {
                goto err; /* calc the next A1 value */
            }
        } else    /* last one */
        {
            if (!HMAC_Final(ctx, A1, &A1_len)) {
                goto err;
            }
            memcpy(out, A1, olen);
            break;
        }
    }
    ret = 1;
err:
    /* Free the records and wipe the working value. */
    if (ctx != NULL) {
        HMAC_free(ctx);
    }
    if (ctx_tmp != NULL) {
        HMAC_free(ctx_tmp);
    }
    memset(A1, 0, sizeof(A1));
    return (ret);
}

/* The key-stretching sum of TLS 1.0: splits the secret in two halves, stretches one with MD5 and one with SHA-1 over
   the same label and seed, and mixes the two results. All the keys of a connection come from it. Out: 1, or 0 on
   failure.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by
   tls1_change_cipher_state, tls1_final_finish_mac, tls1_generate_key_block and tls1_generate_master_secret.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/t1_enc.c tls1_PRF
int tls1_PRF(md5, sha1, label, label_len, sec, slen, out1, out2, olen)
EVP_MD *md5;
EVP_MD *sha1;
unsigned char *label;
int label_len;
unsigned char *sec;
int slen;
unsigned char *out1;
unsigned char *out2;
int olen;
{
    int len, i;
    unsigned char *S1, *S2;

    /* Split the secret in two halves (overlapping by one byte when its length is odd). */
    len = slen / 2;
    S1 = sec;
    S2 = &(sec[len]);
    len += (slen & 1); /* add for odd, make longer */

    /* Stretch the first half with MD5 into `out1` and the second with SHA-1 into `out2`, over the label and seed
       (`label` holds both). */
    if (!tls1_P_hash(md5, S1, len, label, label_len, out1, olen) ||
        !tls1_P_hash(sha1, S2, len, label, label_len, out2, olen)) {
        return (0);
    }

    /* Mix them byte by byte (exclusive or); the answer is in `out1`. */
    for (i = 0; i < olen; i++) {
        out1[i] ^= out2[i];
    }
    return (1);
}

/* TLS: finishes a copy of one running fingerprint of the exchange, for the client's proof-of-key message. Out: the
   fingerprint's length, or 0 on failure.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); the library reaches it through a
   table of functions.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/t1_enc.c tls1_cert_verify_mac
int tls1_cert_verify_mac(s, in_ctx, out)
SSL *s;
EVP_MD_CTX *in_ctx;
unsigned char *out;
{
    unsigned int ret;

    /* Finish a copy, so the running fingerprint goes on. */
    if (!EVP_MD_CTX_copy(s->md_ctx, in_ctx)) {
        return (0);
    }
    EVP_DigestFinal(s->md_ctx, out, &ret);
    return ((int)ret);
}
