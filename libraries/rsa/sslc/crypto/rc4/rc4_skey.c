// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > rc4 > rc4_skey.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (rc4_skey.c).
   RC4_set_key and RC4_options: the key schedule and the build's options string.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - scrambling method (cipher: DES, triple DES, RC2, RC4): a way of scrambling data with a key so only a key holder can
     read it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* crypto/rc4/rc4_skey.c */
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
#include "ssl/crypto/rc4/rc4.h"
#include "ssl/crypto/rc4/rc4_locl.h"

/* Prepares an RC4 key: fills its table with the numbers 0 to 255 in order, then shuffles them, swapping each place
   with one picked from the key bytes (`len` bytes, used over and over).
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/rc4/rc4_skey.c RC4_set_key
void RC4_set_key(key, len, data) RC4_KEY *key;
int len;
unsigned char *data;
{
    RC4_INT *d;
    int id1, id2;
    int i;
    RC4_INT tmp;

    key->x = 0;
    key->y = 0;
    d = &(key->data[0]);
    for (i = 0; i < 256; i++) {
        d[i] = i;
    }
    id1 = id2 = 0;

#define SK_LOOP(n) { \
        tmp=d[(n)]; \
        id2 = (data[id1] + tmp + id2) & 0xff; \
        if (++id1 == len) id1=0; \
        d[(n)]=d[id2]; \
        d[id2]=tmp; }

    for (i = 0; i < 256; i++) {
        SK_LOOP(i);
    }
}

/* SSL-C: a fixed options string. */
extern char D_0071D798[];

/* Gives a short text that says how this RC4 was built: "rc4(i f)", SSLeay's shorthand for its build choices (the
   letters are not spelled out in the code). Out: the text.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/rc4/rc4_skey.c RC4_options
char *RC4_options() {
    return (D_0071D798 /* "rc4(i f)" */);
}
