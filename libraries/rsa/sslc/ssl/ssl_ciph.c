// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > ssl > ssl_ciph.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (ssl_ciph.c).
   Cipher queries: ordering by identifier, name, validity and effective key bits.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* ssl/ssl_ciph.c */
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
#include "ssl/crypto/objects/objects_2.h"
#include "ssl/ssl/ssl_locl_2.h"
#undef ERR_file_name

/* Compares two cipher choices by the low part (the last 24 bits) of each one's identity number, for sorting. Out: 0
   when equal, 1 when the first is larger, -1 when smaller.
   Name: worked out from what it does. Used by the game's secure (HTTPS) online link and the DNAS check (Sony's
   online disc check); ssl_create_cipher_list passes it on to be called.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/ssl_ciph.c cmp_by_id
int cmp_by_num(a, b)
SSL_CIPHER **a, **b;
{
    unsigned long l, r;

    /* Keep only the low 24 bits (the top byte marks the protocol version), then compare. */
    l = (*a)->id;
    r = (*b)->id;
    l &= 0xffffffL;
    r &= 0xffffffL;
    if (l == r) {
        return (0);
    } else {
        return ((l > r) ? 1 : -1);
    }
}

/* the text "(NONE)" */
extern char D_0071F540[];

/* Gives a cipher choice's name, such as "RC4-MD5"; "(NONE)" for no choice.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/ssl_ciph.c SSL_CIPHER_get_name
char *SSL_CIPHER_get_name(c)
SSL_CIPHER *c;
{
    if (c != NULL) {
        return (c->name);
    }
    return (D_0071F540 /* "(NONE)" */);
}

/* Says whether a cipher choice may be used.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/ssl_ciph.c SSL_CIPHER_get_valid
int SSL_CIPHER_get_valid(c)
SSL_CIPHER *c;
{
    return (c->valid);
}

/* Gives the real strength of a cipher choice's scrambling key in bits, and through `alg_bits` the key's nominal
   length. Out: the bits; 0 for no choice.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/ssl_ciph.c SSL_CIPHER_get_bits
int SSL_CIPHER_get_bits(c, alg_bits)
SSL_CIPHER *c;
int *alg_bits;
{
    int ret = 0, a = 0;
    EVP_CIPHER *enc;
    EVP_MD *md;

    if (c != NULL) {
        if (!ssl_cipher_get_evp(c, &enc, &md)) {
            return (0);
        }

        /* Nominal length: the method's key length in bits. DES and 3DES keys spend 1 bit of every byte on a check
         * (parity), so only 7 of every 8 bits count. The real strength is the table's key bytes when set (export
         * ciphers), else the same. */
        a = EVP_CIPHER_key_length(enc) * 8;
        if (c->algorithms & (SSL_DES | SSL_3DES)) {
            a = a * 7 / 8;
        }

        ret = (int)(c->algorithm2 & 0xff) * 8;
        if (ret == 0) {
            ret = a;
        }
    }

    if (alg_bits != NULL) {
        *alg_bits = a;
    }

    return (ret);
}
