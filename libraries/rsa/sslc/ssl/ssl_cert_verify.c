// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > ssl > ssl_cert_verify.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (ssl_cert_verify.c).
   ssl_verify_cert_chain: verifies a peer's chain through the certificate provider, with the application's callback
   when it set one.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* ssl/ssl_cert.c */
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
#include "ssl/crypto/bio/bio.h"
#include "nethttp/sslc-2.1.0/crypto/pem/pem.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"
#line 129 /* the line number is part of the binary */

/* Checks the chain of certificates the other side sent against the trusted store, through the certificate function
   table. Out: 1 when it holds; 0 or less when not (the reason is kept on the connection).
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by ssl2_set_certificate
   and ssl3_get_server_certificate.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/ssl_cert_verify.c ssl_verify_cert_chain
#line 72
int ssl_verify_cert_chain(s, sk)
SSL *s;
STACK *sk;
{
    int i = 0;
    /* No certificates: nothing holds. */
    if ((sk == NULL) || (sk_num(sk) == 0)) {
        return (0);
    }
    /* Check with the program's own checking function when it set one, else with the standard check against the
       trusted store; either way the reason goes into verify_result. */
    if (s->ctx->app_verify_callback != NULL) {
        i = SSLCERT_do_application_cb(s, sk, s->ctx->app_verify_callback, s->ctx->app_verify_arg, &s->verify_result);
    } else {
        i = SSLCERT_do_verify_cb(s, sk, s->ctx->cert_store, s->ctx->verify_cb, s->ctx->verify_cb_arg,
                                 &s->verify_result);
    }
    /* Reason 50: the check needed a function that was not set ("no verify callback"). */
    if (s->verify_result == 50) {
        SSLerr(208, 194); /* error note: ssl_verify_cert_chain, "no verify callback" */
    }
    /* The chain holds: clear errors noted on the way. */
    if (i) {
        ERR_clear_error();
    }
    return (i);
}
