// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > evp > e_cbc_3d.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (e_cbc_3d.c).
   The two-key and three-key triple DES CBC ciphers: the method, key set-up and block processing.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - scrambling method (cipher: DES, triple DES, RC2, RC4): a way of scrambling data with a key so only a key holder can
     read it.
   - block: the fixed-size piece of data a method works on at a time (8 bytes for DES and RC2, 64 for MD5 and SHA-1).
   - starting value (IV): extra bytes mixed into the first block, so the same message scrambles differently each time.
   - block chaining (CBC): each block is mixed with the scrambled block before it.
   - function table, method: a record listing the functions that do one kind of job, so the library can swap one kind
     for another.
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* crypto/evp/e_cbc_3d.c */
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

/* The code keeps the address names (func_...) of the decomp it came from; each line below turns one into the
   library's own name. */
#define d_cbc_ede_cipher2 D_00716788
#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/evp/evp_2.h"
#include "ssl/crypto/objects/objects_2.h"
#ifndef NOPROTO

void des_cbc_ede_init_key(EVP_CIPHER_CTX *ctx, unsigned char *key, unsigned char *iv, int enc);

void des_cbc_ede3_init_key(EVP_CIPHER_CTX *ctx, unsigned char *key, unsigned char *iv, int enc);

void des_cbc_ede_cipher(EVP_CIPHER_CTX *ctx, unsigned char *out, unsigned char *in, unsigned int inl);

#else

void des_cbc_ede_init_key();

void des_cbc_ede3_init_key();

void des_cbc_ede_cipher();

#endif

typedef struct {
    des_key_schedule ks1;
    des_key_schedule ks2;
    des_key_schedule ks3;
} DES_EDE_EX_KEY;

extern EVP_CIPHER d_cbc_ede_cipher2;

/* Gives the method record (the function table and sizes of one scrambling method) for two-key triple DES with block
   chaining. Triple DES runs DES three times with different keys; the two-key kind uses the first key again as the
   third. Out: the record.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/evp/e_cbc_3d.c EVP_des_ede_cbc
EVP_CIPHER *EVP_des_ede_cbc() {
    return (&d_cbc_ede_cipher2);
}

/* Sets two-key triple DES up: keeps the 8-byte starting value when one is given and makes the working copy of it,
   then prepares the first two 8-byte keys from the 16-byte key and copies the first as the third.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/evp/e_cbc_3d.c des_cbc_ede_init_key
void des_cbc_ede_init_key(ctx, key, iv, enc) EVP_CIPHER_CTX *ctx;
unsigned char *key;
unsigned char *iv;
int enc;
{
    DES_EDE_EX_KEY *k = (DES_EDE_EX_KEY *)ctx->cipher_data;

    if (iv != NULL) {
        memcpy(&(ctx->oiv[0]), iv, 8);
    }
    memcpy(&(ctx->iv[0]), &(ctx->oiv[0]), 8);

    if (key != NULL) {
        des_set_key((des_cblock *)key, k->ks1);
        des_set_key((des_cblock *)&(key[8]), k->ks2);
        memcpy((char *)k->ks3, (char *)k->ks1, sizeof(k->ks1));
    }
}

/* Sets three-key triple DES up: keeps the 8-byte starting value when one is given and makes the working copy of it,
   then prepares the three 8-byte keys from the 24-byte key.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/evp/e_cbc_3d.c des_cbc_ede3_init_key
void des_cbc_ede3_init_key(ctx, key, iv, enc) EVP_CIPHER_CTX *ctx;
unsigned char *key;
unsigned char *iv;
int enc;
{
    DES_EDE_EX_KEY *k = (DES_EDE_EX_KEY *)ctx->cipher_data;

    if (iv != NULL) {
        memcpy(&(ctx->oiv[0]), iv, 8);
    }
    memcpy(&(ctx->iv[0]), &(ctx->oiv[0]), 8);

    if (key != NULL) {
        des_set_key((des_cblock *)key, k->ks1);
        des_set_key((des_cblock *)&(key[8]), k->ks2);
        des_set_key((des_cblock *)&(key[16]), k->ks3);
    }
}

/* Scrambles or unscrambles `inl` bytes with triple DES (DES three times, with the three keys), each 8-byte block
   chained to the one before. The working record says which way.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/evp/e_cbc_3d.c des_cbc_ede_cipher
void des_cbc_ede_cipher(ctx, out, in, inl) EVP_CIPHER_CTX *ctx;
unsigned char *out;
unsigned char *in;
unsigned int inl;
{
    DES_EDE_EX_KEY *k = (DES_EDE_EX_KEY *)ctx->cipher_data;

    des_ede3_cbc_encrypt((des_cblock *)in, (des_cblock *)out, (long)inl, k->ks1, k->ks2, k->ks3,
                         (des_cblock *)&(ctx->iv[0]), ctx->encrypt);
}
