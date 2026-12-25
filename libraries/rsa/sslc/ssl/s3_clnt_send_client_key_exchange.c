// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > ssl > s3_clnt_send_client_key_exchange.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s3_clnt.c).
   ssl3_send_client_key_exchange: sends the premaster secret under the server's RSA key, or the client's
   Diffie-Hellman value, and derives the master secret.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* ssl/s3_clnt.c */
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
#include "ssl/crypto/buffer/buffer.h"
#include "ssl/crypto/rand/rand_2.h"
#include "nethttp/sslc-2.1.0/crypto/objects/objects.h"
#include "nethttp/sslc-2.1.0/crypto/evp/evp.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"
#include "rcom/r_rand.h"
#ifndef NOPROTO

int ssl3_send_client_key_exchange(SSL *s);

#else

int ssl3_send_client_key_exchange();

#endif
/* SSL 3: sends the client's key message. With RSA it makes 48 secret bytes, scrambles them with the server's public
   key and sends them; with Diffie-Hellman it sends its public number. Both sides then work the session's master
   secret out from the shared secret.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by ssl3_connect.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
#line 672 /* the line number is part of the binary */
#line 820 /* the line number is part of the binary */

// src: OPENBN ref/sslc-2.1.0/ssl/s3_clnt.c ssl3_send_client_key_exchange
#line 1346

int ssl3_send_client_key_exchange(s)
SSL *s;
{
    unsigned char *p, *q, *d;
    int n, max;
    unsigned long l;
    unsigned long alg2;
    EVP_PKEY *pkey = NULL;
    unsigned char *pub;
    int pub_len;
    DH *dh_srvr = NULL, *dh_clnt = NULL;

    /* First time in: build the message (after room for the 4-byte head). Later calls only finish sending it. */
    if (s->state == SSL3_ST_CW_KEY_EXCH_A) {
        d = (unsigned char *)s->init_buf->data;
        max = s->init_buf->max;
        p = &(d[4]);
        /* `l`: the agreed cipher's kind bits (which key exchange, export or not); `alg2`: its second word. */
        l = s->s3->tmp.new_cipher->algorithms;
        alg2 = s->s3->tmp.new_cipher->algorithm2;

#ifndef NO_RSA
        if (l & SSL_kRSA) {
            RSA *rsa;
            unsigned char tmp_buf[48];

            /* RSA: pick the key to scramble with. Export ciphers (weak ones once allowed out of the USA) use a
               temporary key the server sent: rsa_tmp_c when the cipher's key limit (second word, 0xFF00 part) is
               1,024 bits (0x400, SSL-C's own), else rsa_tmp_b; other ciphers use rsa_tmp if set; else the key in
               the server's certificate. */
            if ((l & SSL_EXP) && ((int)(alg2 & 0xff00) == 0x400) && (s->session->cert->rsa_tmp_c != NULL)) {
                rsa = s->session->cert->rsa_tmp_c;
            } else if ((l & SSL_EXP) && (s->session->cert->rsa_tmp_b != NULL)) {
                rsa = s->session->cert->rsa_tmp_b;
            } else if (!(l & SSL_EXP) && (s->session->cert->rsa_tmp != NULL)) {
                rsa = s->session->cert->rsa_tmp;
            } else {
                pkey = SSLCERT_get_pubkey(s->session->cert->pkeys[SSL_PKEY_RSA_ENC].x509);
                if ((pkey == NULL) || (pkey->type != EVP_PKEY_RSA) || (pkey->pkey.rsa == NULL)) {
#line 1390 /* the line number is part of the binary */
                    SSLerr(153, 157); /* error note: ssl3_send_client_key_exchange, "internal error" */
                    goto err;
                }
                rsa = pkey->pkey.rsa;
            }

            /* The 48-byte secret: our version (2 bytes), then 46 random bytes. */
            tmp_buf[0] = s->client_version >> 8;
            tmp_buf[1] = s->client_version & 0xff;
            R_rand_bytes(R_rand_get_default(), &(tmp_buf[2]), SSL_MAX_MASTER_KEY_LENGTH - 2);

            s->session->master_key_length = SSL_MAX_MASTER_KEY_LENGTH;

            /* Scramble it with the server's public key. TLS puts a 2-byte length in front (room kept here). */
            q = p;
            if (s->version > SSL3_VERSION) {
                p += 2;
            }
            n = RSA_public_encrypt(SSL_MAX_MASTER_KEY_LENGTH, tmp_buf, p, rsa, RSA_PKCS1_PADDING);
            /* Test switches that spoil the message on purpose: 0x08000000, 0x10000000 (OpenSSL's PKCS1_CHECK). */
            if (s->options & 0x08000000L) {
                p[1]++;
            }
            if (s->options & 0x10000000L) {
                tmp_buf[0] = 0x70;
            }
            if (n <= 0) {
#line 1415 /* the line number is part of the binary */
                SSLerr(153, SSL_R_BAD_RSA_ENCRYPT); /* error note: ssl3_send_client_key_exchange, "bad rsa encrypt" */
                goto err;
            }

            /* TLS: write the length in front. */
            if (s->version > SSL3_VERSION) {
                s2n(n, q);
                n += 2;
            }

            /* Work the master secret out from the 48 bytes, then wipe them. */
            if ((s->session->master_key_length =
                     s->method->ssl3_enc->generate_master_secret(s, s->session->master_key, tmp_buf, 48)) == 0) {
                goto err;
            }
            memset(tmp_buf, 0, 48);
        } else
#endif
#ifndef NO_DH
            if (l & (SSL_kEDH | SSL_kDHr | SSL_kDHd)) {
            /* Diffie-Hellman (both sides make the same secret from each other's public numbers): take the
               server's numbers it sent; with none the exchange fails. */
            if ((l & SSL_EXP) && (s->session->cert->dh_tmp_b != NULL)) {
                dh_srvr = s->session->cert->dh_tmp_b;
            } else if (!(l & SSL_EXP) && (s->session->cert->dh_tmp != NULL)) {
                dh_srvr = s->session->cert->dh_tmp;
            } else {
                /* (Reading them from the certificate is not supported.) */
                ssl3_send_alert(s, SSL3_AL_FATAL, SSL_AD_HANDSHAKE_FAILURE);
#line 1448 /* the line number is part of the binary */
                SSLerr(153, 238); /* error note: ssl3_send_client_key_exchange, "unable to find dh parameters" */
                goto err;
            }

            /* Make our own random key on the server's numbers. */
            if ((dh_clnt = DH_params_dup(dh_srvr)) == NULL) {
                SSLerr(153, 2053); /* error note: ssl3_send_client_key_exchange, reason 2053 (not in ssl.h) */
                goto err;
            }
            if (!DH_generate_key(dh_clnt)) {
                SSLerr(153, 2053); /* error note: ssl3_send_client_key_exchange, reason 2053 (not in ssl.h) */
                goto err;
            }

            /* Work the shared secret out from the server's public number and our key, into the message area
             * (wiped afterwards). */

            DH_get(dh_srvr, 3, &pub, &pub_len);
            if (DH_compute_key(p, &n, max - (p - d), pub, pub_len, dh_clnt) <= 0) {
#line 1471 /* the line number is part of the binary */
                SSLerr(153, 2053); /* error note: ssl3_send_client_key_exchange, reason 2053 (not in ssl.h) */
                goto err;
            }

            /* Work the master secret out from the shared secret. */
            if ((s->session->master_key_length =
                     s->method->ssl3_enc->generate_master_secret(s, s->session->master_key, p, n)) == 0) {
                goto err;
            }
            memset(p, 0, n);

            /* The message carries our public number, 2-byte length first. */
            DH_get(dh_clnt, 3, &pub, &n);
            s2n(n, p);
            memcpy(p, pub, n);
            n += 2;

            DH_free(dh_clnt);
            dh_clnt = NULL;
        } else
#endif
        { /* any other kind of key exchange */
            ssl3_send_alert(s, SSL3_AL_FATAL, SSL_AD_HANDSHAKE_FAILURE);
#line 1499 /* the line number is part of the binary */
            SSLerr(153, 157); /* error note: ssl3_send_client_key_exchange, "internal error" */
            goto err;
        }

        /* Fill in the head: kind "client key exchange" and the length. Mark it as waiting to be sent. */
        *(d++) = SSL3_MT_CLIENT_KEY_EXCHANGE;
        l2n3(n, d);

        s->state = SSL3_ST_CW_KEY_EXCH_B;
        /* number of bytes to write */
        s->init_num = n + 4;
        s->init_off = 0;
    }

    /* Send what is left of the message. */
    return (ssl3_do_write(s, SSL3_RT_HANDSHAKE));
err:
    if (dh_clnt != NULL) {
        DH_free(dh_clnt);
    }
    return (-1);
}
