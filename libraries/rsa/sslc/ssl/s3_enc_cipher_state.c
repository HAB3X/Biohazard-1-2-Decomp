// cc: ee-gcc2.9-991111+as210 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > ssl > s3_enc_cipher_state.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s3_enc.c).
   ssl3_change_cipher_state: takes the new keys, MAC secret and IV for one direction from the key block (deriving the
   export versions with MD5) and starts that cipher.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* ssl/s3_enc.c */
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
#include "nethttp/sslc-2.1.0/crypto/evp/evp.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"
#ifndef NO_PROTO
#else
#endif
/* SSL 3: switches one direction (reading or writing) to the new keys: cuts the check key, the scrambling key and the
   starting value for it out of the key block, with the extra shortening step for export ciphers. Out: 1, or 0 with
   an error noted.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); the library reaches it through a
   table of functions.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
#line 145 /* the line number is part of the binary */

// src: OPENBN ref/sslc-2.1.0/ssl/s3_enc.c ssl3_change_cipher_state
#line 146
int ssl3_change_cipher_state(s, which)
SSL *s;
int which;
{
    struct ssl_rw_st *rw;
    unsigned char *p, *key_block, *mac_secret;
    unsigned char exp_key[RCOM_MAX_KEY_LENGTH];
    unsigned char exp_iv[RCOM_MAX_KEY_LENGTH];
    unsigned char *ms, *key, *iv, *er1, *er2;
    EVP_CIPHER_CTX *dd;
    EVP_CIPHER *c;
    EVP_MD *m;
    int exp, n, i, j, k;
    EVP_MD_CTX *md;
    /* The agreed cipher: export or not, its scrambling method, its checksum method, and the key block made earlier. */
    exp = (s->s3->tmp.new_cipher->algorithms & SSL_EXPORT) ? 1 : 0;
    c = s->s3->tmp.new_sym_enc;
    m = s->s3->tmp.new_hash;
    key_block = s->s3->tmp.key_block;
    /* Pick the direction's record, start its record counter again at 0, and pick where its check key goes. */
    if (which & SSL3_CC_READ) {
        rw = (struct ssl_rw_st *)&(s->read_hash_size);
        memset(&(s->s3->read_sequence[0]), 0, 8);
        mac_secret = &(s->s3->read_mac_secret[0]);
    } else {
        rw = (struct ssl_rw_st *)&(s->write_hash_size);
        memset(&(s->s3->write_sequence[0]), 0, 8);
        mac_secret = &(s->s3->write_mac_secret[0]);
    }
    /* Make the direction's scrambling and checksum records (first time) and set them to the new methods. */
    if ((rw->enc_ctx == NULL) && ((rw->enc_ctx = EVP_CIPHER_CTX_new()) == NULL)) {
        goto err;
    }
    if ((rw->hash == NULL) && ((rw->hash = (EVP_MD *)EVP_MD_CTX_new()) == NULL)) {
        goto err;
    }
    s->hash_free = EVP_MD_CTX_free;
    if (!EVP_DigestInit((EVP_MD_CTX *)rw->hash, m)) {
        goto err;
    }
    rw->mac_size = EVP_MD_size(m);
    dd = rw->enc_ctx;
    if (!EVP_CIPHER_CTX_init(dd)) {
        goto err;
    }
    /* Sizes: `i` check key, `j` scrambling key (an export cipher's comes from its table), `k` starting value. */
    p = s->s3->tmp.key_block;
    i = EVP_MD_size(m);
    if (exp) {
        j = s->s3->tmp.new_cipher->algorithm2 & 0xff;
    } else {
        j = EVP_CIPHER_key_length(c);
    }
    k = EVP_CIPHER_iv_length(c);
    /* Key block order: check keys, scrambling keys, starting values, each the client's then the server's. Client
       writing (server reading) takes the client's pieces, the other way the server's; `n`: the bytes needed. */
    if ((which == SSL3_CHANGE_CIPHER_CLIENT_WRITE) || (which == SSL3_CHANGE_CIPHER_SERVER_READ)) {
        ms = &(p[0]);
        n = i + i;
        key = &(p[n]);
        n += j + j;
        iv = &(p[n]);
        n += k + k;
        er1 = &(s->s3->client_random[0]);
        er2 = &(s->s3->server_random[0]);
    } else {
        n = i;
        ms = &(p[n]);
        n += i + j;
        key = &(p[n]);
        n += j + k;
        iv = &(p[n]);
        n += k;
        er1 = &(s->s3->server_random[0]);
        er2 = &(s->s3->client_random[0]);
    }
    if (n > s->s3->tmp.key_block_length) { /* the key block is too short */
        SSLerr(SSL_F_SSL3_CHANGE_CIPHER_STATE, 157); /* error note: ssl3_change_cipher_state, "internal error" */
        goto err2;
    }

    /* Keep the check key. */
    memcpy(mac_secret, ms, i);
    if (exp) {
        /* Export ciphers: the real scrambling key is the MD5 checksum of the short key and both sides' random
         * bytes (this side's first); the starting value is the MD5 of the random bytes alone.
         * (SSL-C: the second start passes NULL to keep MD5.)
         * The original writers noted this would give both directions the same values; only the right one is
         * used. */
        md = EVP_MD_CTX_new();
        EVP_DigestInit(md, EVP_md5_digest());
        EVP_DigestUpdate(md, key, j);
        EVP_DigestUpdate(md, er1, SSL3_RANDOM_SIZE);
        EVP_DigestUpdate(md, er2, SSL3_RANDOM_SIZE);
        EVP_DigestFinal(md, &(exp_key[0]), NULL);
        key = &(exp_key[0]);

        if (k > 0) {
            EVP_DigestInit(md, NULL);
            EVP_DigestUpdate(md, er1, SSL3_RANDOM_SIZE);
            EVP_DigestUpdate(md, er2, SSL3_RANDOM_SIZE);
            EVP_DigestFinal(md, &(exp_iv[0]), NULL);
            iv = &(exp_iv[0]);
        }
        EVP_MD_CTX_free(md);
    }

    /* Set the scrambler up with the key and starting value, for writing or reading. */
    s->session->key_arg_length = 0;
    if (!EVP_CipherInit(dd, c, key, iv, (which & SSL3_CC_WRITE))) {
        goto err2;
    }
    /* Wipe the export copies and report success. */
    memset(&(exp_key[0]), 0, sizeof(exp_key));
    memset(&(exp_iv[0]), 0, sizeof(exp_iv));
    return (1);
err:
    /* error note: ssl3_change_cipher_state, "out of memory" */
    SSLerr(SSL_F_SSL3_CHANGE_CIPHER_STATE, ERR_R_MALLOC_FAILURE);
err2:
    return (0);
}
