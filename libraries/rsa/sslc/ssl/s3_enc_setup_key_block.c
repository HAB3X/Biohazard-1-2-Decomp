// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > ssl > s3_enc_setup_key_block.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s3_enc.c).
   ssl3_setup_key_block: sizes and generates the key block for the chosen cipher suite.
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

void ssl3_generate_key_block();

/* SSL 3: finds the scrambling and fingerprint methods of the agreed cipher, works out how much key material they
   need, and makes it. Out: 1, or 0 with an error noted.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); the library reaches it through a
   table of functions.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
#line 145 /* the line number is part of the binary */

// src: OPENBN ref/sslc-2.1.0/ssl/s3_enc.c ssl3_setup_key_block
#line 280

int ssl3_setup_key_block(s)
SSL *s;
{
    unsigned char *p;
    EVP_CIPHER *c;
    EVP_MD *hash;
    int num, exp;
    /* Already made: nothing to do. */
    if (s->s3->tmp.key_block_length != 0) {
        return (1);
    }
    /* Find the agreed cipher's scrambling and checksum methods and keep them for the switch to the new keys. */
    if (!ssl_cipher_get_evp(s->session->cipher, &c, &hash)) {
        /* error note: ssl3_setup_key_block, "cipher or hash unavailable" */
        SSLerr(158, SSL_R_CIPHER_OR_HASH_UNAVAILABLE);
        return (0);
    }

    s->s3->tmp.new_sym_enc = c;
    s->s3->tmp.new_hash = hash;

    exp = (s->session->cipher->algorithms & SSL_EXPORT) ? 1 : 0;
    /* Bytes needed: scrambling key, check key and starting value, once per side, plus 1 spare byte. */
    num = EVP_CIPHER_key_length(c) + EVP_MD_size(hash) + EVP_CIPHER_iv_length(c);
    num *= 2;
    num++;
    /* Free any old block and make room for the new one. */
    ssl3_cleanup_key_block(s);

    if ((p = (unsigned char *)Malloc(num)) == NULL) {
        goto err;
    }

    /* Keep it and fill it from the master secret. */
    s->s3->tmp.key_block_length = num;
    s->s3->tmp.key_block = p;

    ssl3_generate_key_block(s, p, num);
    return (1);
err:
    SSLerr(158, ERR_R_MALLOC_FAILURE); /* error note: ssl3_setup_key_block, "out of memory" */
    return (0);
}
