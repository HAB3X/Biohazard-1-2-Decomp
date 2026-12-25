// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > ssl > s3_both_output_cert_chain.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s3_both.c).
   ssl3_output_cert_chain: builds the CERTIFICATE message from a certificate and its chain, found in the store or
   given as extra certificates.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* ssl/s3_both.c */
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
#include "nethttp/sslc-2.1.0/crypto/x509/x509.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"

#define l2n3c(l, c)  ((c)[0]=(((l)>>16)&0xff), \
             (c)[1]=(((l)>> 8)&0xff), \
             (c)[2]=(((l)    )&0xff), \
             (c)+=3)

/* SSL 3: builds the certificate message: this side's certificate, then each certificate above it found in the store,
   then any extra ones set, each with a 3-byte length before it. Out: the message's length, or 0 on failure.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by
   ssl3_send_client_certificate.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
#line 80 /* the line number is part of the binary */
#line 163 /* the line number is part of the binary */

// src: OPENBN ref/sslc-2.1.0/ssl/s3_both.c ssl3_output_cert_chain
#line 163

unsigned long ssl3_output_cert_chain(s, x)
SSL *s;
X509 *x;
{
    char *p;
    int n, i;
    unsigned long l = 7;
    BUF_MEM *buf;
    X509_STORE_CTX *xs_ctx = NULL;
    X509_OBJECT obj;
    /* Make the message area 2,048 bytes to start. The list starts 7 bytes in (`l`), after room for the head. With
       no certificate the list stays empty (TLS sends an empty list rather than an alert). */
    buf = s->init_buf;
    if (!BUF_MEM_grow(buf, (int)(2048))) {
        SSLerr(148, ERR_R_BUF_LIB); /* error note: ssl3_output_cert_chain, "the memory-block part failed" */
        return (0);
    }
    if (x != NULL) {
        if (s->ctx->cert_store != NULL) { /* a store of trusted certificates to look issuers up in */
            xs_ctx = SSLCERT_STORE_CTX_new();
            if (xs_ctx == NULL) {
                return (0);
            }
            SSLCERT_STORE_CTX_init(xs_ctx, s->ctx->cert_store, NULL, NULL);
        }
        /* Add the certificate, then the one that signed it (its issuer) from the store, and so on up. */
        for (;;) /* match: a loop, entered at its body */
        {
            n = SSLCERT_to_binary(x, NULL);
            if (!BUF_MEM_grow(buf, (int)(n + l + 3))) {
                SSLerr(148, ERR_R_BUF_LIB); /* error note: ssl3_output_cert_chain, "the memory-block part failed" */
                return (0);
            }
            p = (char *)&(buf->data[l]); /* add it: a 3-byte length, then its bytes */
            l2n3c(n, p);
            SSLCERT_to_binary(x, (unsigned char **)&p);
            l += 3 + n;
            /* Stop at a certificate that signed itself (the top), with no store, or when extras are set. */
            if (SSLCERT_NAME_cmp(SSLCERT_get_subject_name(x), SSLCERT_get_issuer_name(x)) == 0) {
                break;
            }
            if (s->ctx->cert_store == NULL) {
                break;
            }
            if (s->extra_certs != NULL) {
                break;
            }
            i = SSLCERT_STORE_get_by_subject(xs_ctx, X509_LU_X509, SSLCERT_get_issuer_name(x), &obj);
            if (i <= 0) {
                break;
            }
            x = obj.data.x509;
            /* The store lookup added a hold on the certificate; let that go (the store still keeps it).
             * (Original note: "Count is one too high".) */
            SSLCERT_free(x);
        }
        if (s->ctx->cert_store != NULL) {
            SSLCERT_STORE_CTX_cleanup(xs_ctx);
            SSLCERT_STORE_CTX_free(xs_ctx);
        }
    }

    /* Then add the extra certificates set on this connection,
       then those set on the shared setup (SSL-C puts the connection's first). */
    if (s->extra_certs != NULL) {
        for (i = 0; i < sk_num(s->extra_certs); i++) {
            x = (X509 *)s->extra_certs->data[i];
            n = SSLCERT_to_binary(x, NULL);
            if (!BUF_MEM_grow(buf, (int)(n + l + 3))) {
                SSLerr(148, ERR_R_BUF_LIB); /* error note: ssl3_output_cert_chain, "the memory-block part failed" */
                return (0);
            }
            p = (char *)&(buf->data[l]);
            l2n3c(n, p);
            SSLCERT_to_binary(x, (unsigned char **)&p);
            l += 3 + n;
        }
    }

    /* Then the shared setup's extra certificates
       (the original writers added these for Thawte, a certificate seller). */
    if (s->ctx->extra_certs != NULL) {
        for (i = 0; i < sk_num(s->ctx->extra_certs); i++) {
            x = (X509 *)s->ctx->extra_certs->data[i];
            n = SSLCERT_to_binary(x, NULL);
            if (!BUF_MEM_grow(buf, (int)(n + l + 3))) {
                SSLerr(148, ERR_R_BUF_LIB); /* error note: ssl3_output_cert_chain, "the memory-block part failed" */
                return (0);
            }
            p = (char *)&(buf->data[l]);
            l2n3c(n, p);
            SSLCERT_to_binary(x, (unsigned char **)&p);
            l += 3 + n;
        }
    }

    /* Fill in the head: kind "certificate" and the message length, then the list's own length. Out: the whole
       message's size. */
    l -= 7;
    p = (char *)&(buf->data[4]);
    l2n3c(l, p);
    l += 3;
    p = (char *)&(buf->data[0]);
    *(p++) = SSL3_MT_CERTIFICATE;
    l2n3c(l, p);
    l += 4;
    return (l);
}

#line 289 /* the line number is part of the binary */
