// cc: ee-gcc2.9-991111+as210 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > ssl > s3_lib_cipher.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s3_lib.c).
   SSL 3 method functions: pending data, the certificate types a server may request, and shutdown.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* ssl/s3_lib.c */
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
#include "nethttp/sslc-2.1.0/crypto/objects/objects.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"
#ifndef NOPROTO
#else
#endif

/* SSL 3: says how many unscrambled bytes of the last record (one block of data from the server) are waiting to be
   read. Out: the count, or 0 while a record is still being read in.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); the library reaches it through a
   table of functions.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/s3_lib.c ssl3_pending
int ssl3_pending(s)
SSL *s;
{
    if (s->rstate == SSL_ST_READ_BODY) {
        return (0);
    } else {
        return (s->s3->rrec.length);
    }
}

/* SSL 3: writes the list of certificate kinds a server would accept from a client (RSA, and DSA and Diffie-Hellman
   kinds when those parts are switched on). Out: how many were written.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
#line 467 /* the line number is part of the binary */
#line 683 /* the line number is part of the binary */
#line 729 /* the line number is part of the binary */

// src: OPENBN ref/sslc-2.1.0/ssl/s3_lib.c ssl3_get_req_cert_type
int ssl3_get_req_cert_type(s, p)
SSL *s;
unsigned char *p;
{
    int ret = 0;
    unsigned long alg;

    alg = s->s3->tmp.new_cipher->algorithms;

    /* Diffie-Hellman kinds only when that part is switched on (feature 1), DSA only with feature 2 (SSL-C tests
       these while running, where OpenSSL leaves the parts out when building). */
    if (SSL_feature_test(1)) {
        if (alg & (SSL_kDHr | SSL_kEDH)) {
            p[ret++] = SSL3_CT_RSA_FIXED_DH;
            p[ret++] = SSL3_CT_DSS_FIXED_DH;
        }
        if ((s->version == SSL3_VERSION) && (alg & (SSL_kEDH | SSL_kDHd | SSL_kDHr))) {
            p[ret++] = SSL3_CT_RSA_EPHEMERAL_DH;
            p[ret++] = SSL3_CT_DSS_EPHEMERAL_DH;
        }
    }
    p[ret++] = SSL3_CT_RSA_SIGN;
    if (SSL_feature_test(2)) {
        p[ret++] = SSL3_CT_DSS_SIGN;
    }
    return (ret);
}

/* SSL 3: closes a connection politely: sends this side's closing alert, then waits for the other side's. Out: 1 when
   both have gone; 0 when only ours has; a value below 0 on an error.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); the library reaches it through a
   table of functions.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/s3_lib.c ssl3_shutdown
int ssl3_shutdown(s)
SSL *s;
{
    int ret;

    /* Two of SSL-C's own option bits (not in ssl.h) skip the polite close and mark it done: 0x20000 always,
     * 0x40000 when the opening exchange never started. */
    if ((SSL_ctrl(s, SSL_CTRL_OPTIONS, 0, NULL) & 0x00020000L) ||
        ((s->state == SSL_ST_BEFORE) && (SSL_ctrl(s, SSL_CTRL_OPTIONS, 0, NULL) & 0x00040000L))) {
        s->shutdown = (SSL_SENT_SHUTDOWN | SSL_RECEIVED_SHUTDOWN);
        return (1);
    }

    /* Send our "close notify" warning alert once; if it could not all go last time, send the rest now. */
    if (!(s->shutdown & SSL_SENT_SHUTDOWN)) {
        s->shutdown |= SSL_SENT_SHUTDOWN;
        ret = ssl3_send_alert(s, SSL3_AL_WARNING, SSL_AD_CLOSE_NOTIFY);
        if (ret <= 0) {
            return (ret);
        }
        /* Sent, or waiting to go: alert_dispatch stays set while part of it is still to be written. */
    } else if (s->s3->alert_dispatch) {
        ret = ssl3_dispatch_alert(s);
        if (ret <= 0) {
            return (ret);
        }
    }

    /* With option 0x40000, ours being sent is enough: do not wait for the other side's. */
    if ((s->shutdown & SSL_SENT_SHUTDOWN) && (SSL_ctrl(s, SSL_CTRL_OPTIONS, 0, NULL) & 0x00040000L)) {
        return (1);
    }

    if (!(s->shutdown & SSL_RECEIVED_SHUTDOWN)) {
        /* Wait for the other side's close alert: reading stops when it comes. */
        ret = ssl3_read_bytes(s, 0, NULL, 0);
        if (ret <= 0) {
            return (ret);
        }
    }

    /* 1 once both alerts have gone and ours is fully written; else 0 (call again later). */
    if ((s->shutdown == (SSL_SENT_SHUTDOWN | SSL_RECEIVED_SHUTDOWN)) && !s->s3->alert_dispatch) {
        return (1);
    } else {
        return (0);
    }
}
