// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > ssl > t1_enc_enc.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (t1_enc.c).
   tls1_enc: encrypts or decrypts one TLS record, adding or checking its padding.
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
#include "nethttp/sslc-2.1.0/crypto/evp/evp.h"
#include "nethttp/sslc-2.1.0/crypto/hmac/hmac.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"

/* TLS: scrambles a record about to be sent (adding filling whose every byte gives the filling's length) or
   unscrambles one just received (checking and removing the filling). Out: 1, or 0 for bad filling (an alert is
   sent).
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); the library reaches it through a
   table of functions.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/t1_enc.c tls1_enc
#line 393

int tls1_enc(s, send)
SSL *s;
int send;
{
    SSL3_RECORD *rec;
    EVP_CIPHER_CTX *ds;
    unsigned long l;
    int bs, i, ii, j, k, n = 0;
    EVP_CIPHER *enc;
    struct ssl_rw_st *rw;

    /* Pick the writing or reading direction's record; `n` is its check fingerprint's size (unused here). */
    if (send) {
        rw = (struct ssl_rw_st *)&(s->write_hash_size);
        rec = &(s->s3->wrec);
    } else {
        rw = (struct ssl_rw_st *)&(s->read_hash_size);
        rec = &(s->s3->rrec);
    }

    if (rw->hash != NULL) {
        n = rw->mac_size;
    }
    ds = rw->enc_ctx;
    if (rw->enc_ctx == NULL) {
        enc = NULL;
    } else {
        enc = EVP_CIPHER_CTX_cipher(rw->enc_ctx);
    }

    /* No scrambling set yet: copy the record across unchanged. */
    if ((s->session == NULL) || (ds == NULL) || (enc == NULL)) {
        memcpy(rec->data, rec->input, rec->length);
        rec->input = rec->data;
    } else {
        l = rec->length;
        bs = EVP_CIPHER_CTX_block_size(ds);

        if ((bs != 1) && send) {
            i = bs - ((int)l % bs);

            /* Sending with a block cipher (bs bytes a block): fill to a whole number of blocks with `i` bytes,
               each holding i - 1. With the old-server fix-up option set, and a server found to expect it, each
               holds i instead. */
            j = i - 1;
            if (s->options & SSL_OP_TLS_BLOCK_PADDING_BUG) {
                if (s->s3->flags & TLS1_FLAGS_TLS_PADDING_BUG) {
                    j++;
                }
            }
            for (k = (int)l; k < (int)(l + i); k++) {
                rec->input[k] = j;
            }
            l += i;
            rec->length += i;
        }

        /* Scramble or unscramble the record. match: (kept this way to rebuild the original exactly) the result is
           unused and the length goes as an int. */
        ((void (*)())EVP_Cipher)(ds, rec->data, rec->input, (int)l);

        /* Receiving with a block cipher: the last byte gives the filling's length. With the fix-up option, a first
           record whose filling count is even marks the server as one with the old filling fault. */
        if ((bs != 1) && !send) {
            ii = i = rec->data[l - 1];
            i++;
            if (s->options & SSL_OP_TLS_BLOCK_PADDING_BUG) {
                if ((memcmp(s->s3->read_sequence, "\0\0\0\0\0\0\0\0", 8) == 0) && !(ii & 1)) {
                    s->s3->flags |= TLS1_FLAGS_TLS_PADDING_BUG;
                }
                if (s->s3->flags & TLS1_FLAGS_TLS_PADDING_BUG) {
                    i--;
                }
            }
            if (i > (int)rec->length) {
#line 470 /* the line number is part of the binary */
                SSLerr(211, 129); /* error note: tls1_enc, "block cipher pad is wrong" */
                ssl3_send_alert(s, SSL3_AL_FATAL, SSL_AD_DECRYPTION_FAILED);
                return (0);
            }
            for (j = (int)(l - i); j < (int)l; j++) { /* every filling byte must hold the same count */
                if (rec->data[j] != ii) {
                    SSLerr(211, 147); /* error note: tls1_enc, "decryption failed" */
                    ssl3_send_alert(s, SSL3_AL_FATAL, SSL_AD_DECRYPTION_FAILED);
                    return (0);
                }
            }
            rec->length -= i; /* cut the filling off */
        }
    }
    return (1);
}
