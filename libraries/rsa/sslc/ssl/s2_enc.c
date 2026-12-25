// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > ssl > s2_enc.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s2_enc.c).
   ssl2_enc_init: sets up the SSL 2 digests and read and write cipher contexts from fresh key material.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* ssl/s2_enc.c */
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
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"

/* SSL 2: sets the two scrambling records (reading and writing) up with keys cut from the session's key material.
   Out: 1, or 0 with an error noted.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by ssl2_connect.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/s2_enc.c ssl2_enc_init
#line 63

int ssl2_enc_init(s, client)
SSL *s;
int client;
{
    EVP_CIPHER_CTX *rs, *ws;
    EVP_CIPHER *c;
    EVP_MD *md;
    struct ssl_rw_st *p[2];
    int num, i;

    /* Find the scrambling method (`c`) and checksum method (`md`) of the agreed cipher. */
    if (!ssl_cipher_get_evp(s->session->cipher, &c, &md)) {
        ssl2_return_error(s, SSL2_PE_NO_CIPHER);
#line 45 /* the line number is part of the binary */
        SSLerr(124, 206); /* error note: ssl2_enc_init, "problems mapping cipher functions" */
        return (0);
    }

    /* For both directions ([0] reading, [1] writing) make a checksum record and a scrambling record. */
    p[0] = (struct ssl_rw_st *)&(s->read_hash_size);
    p[1] = (struct ssl_rw_st *)&(s->write_hash_size);

    for (i = 0; i < 2; i++) {
        if ((p[i]->hash == NULL) && ((p[i]->hash = (EVP_MD *)EVP_MD_CTX_new()) == NULL)) {
            goto err;
        }
        if (!EVP_DigestInit((EVP_MD_CTX *)p[i]->hash, md)) {
            goto err;
        }
        p[i]->mac_size = EVP_MD_size(md);
        if ((p[i]->enc_ctx == NULL) && ((p[i]->enc_ctx = EVP_CIPHER_CTX_new()) == NULL)) {
            goto err;
        }
        if (!EVP_CIPHER_CTX_init(p[i]->enc_ctx)) {
            goto err;
        }
    }
    s->hash_free = EVP_MD_CTX_free;
    rs = s->enc_read_ctx;
    ws = s->enc_write_ctx;
    /* Make the key material: two keys back to back (generated from the master key). */
    num = EVP_CIPHER_key_length(c);
    s->s2->key_material_length = num * 2;
    ssl2_generate_key_material(s);
    /* The client writes with the second key and reads with the first; the server the other way round. */
    if (!EVP_EncryptInit(ws, c, &(s->s2->key_material[(client) ? num : 0]), s->session->key_arg)) {
        goto err;
    }
    if (!EVP_DecryptInit(rs, c, &(s->s2->key_material[(client) ? 0 : num]), s->session->key_arg)) {
        goto err;
    }
    s->s2->read_key = &(s->s2->key_material[(client) ? 0 : num]);
    s->s2->write_key = &(s->s2->key_material[(client) ? num : 0]);
    return (1);
err:
    /* Any failure above: a record could not be made. */
    SSLerr(124, 33); /* error note: ssl2_enc_init, "out of memory" */
    return (0);
}
