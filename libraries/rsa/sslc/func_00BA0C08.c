// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA0C08.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_verify; code derived from SSLeay / OpenSSL.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - public key, private key: the two halves of a key pair: anyone can scramble or check with the public one; only the
     private one's holder can unscramble or sign.
   - signature: a fingerprint scrambled with a private key; anyone with the public key can check it.
   - fingerprint (digest: MD5, SHA-1): a short sum worked out from data; any change to the data changes the sum.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   - function table, method: a record listing the functions that do one kind of job, so the library can swap one kind
     for another.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* PAL ASN1_verify, adapted from SSLeay 0.9.1b, crypto/asn1/a_verify.c.
 * See THIRD_PARTY.md. */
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
#define func_001C48E8 memset
#define func_00BB1E68 EVP_DigestInit
#define func_00BB3380 ERR_put_error
#define func_00BB4858 EVP_MD_CTX_new
#define func_00BB48D0 EVP_MD_CTX_free
#define func_00BB4C10 EVP_OBJ_get_digestbyobj
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free
#include "http/algorithm_lookup.h"
#include "http/hmac_state.h"

extern int EVP_VerifyFinal(RcomEvpDigest *ctx, unsigned char *signature, unsigned int size, EVP_PKEY *key);

/* Checks the signature on a record such as a certificate: finds the fingerprint method the signature's method record
   names, packs the record with `encode`, fingerprints the bytes, wipes them, and checks the signature against the
   fingerprint with the signer's public key. Out: 1 when good; 0 when the signature does not fit; -1 when the method
   is unknown or memory runs out (an error noted).
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA0C08.c func_00BA0C08
int ASN1_verify(int (*encode)(char *, unsigned char **), X509_ALGOR *algorithm, ASN1_STRING *signature, char *data,
                EVP_PKEY *key) {
    RcomEvpDigest *ctx = 0;
    const EVP_MD *method;
    unsigned char *cursor, *encoded = 0;
    int ret = -1, length;

    method = func_00BB4C10(algorithm->algorithm);
    if (!method) {
        func_00BB3380(13, 121, 141, 0, 0);
        goto done;
    }
    ctx = func_00BB4858();
    if (!ctx) {
        goto done;
    }
    length = encode(data, 0);
    encoded = func_00BC0A38(length);
    if (!encoded) {
        func_00BB3380(13, 121, 33, 0, 0);
        goto done;
    }
    cursor = encoded;
    encode(data, &cursor);
    if (!func_00BB1E68(ctx, method)) {
        goto done;
    }
    EVP_DigestUpdate(ctx, encoded, length);
    func_001C48E8(encoded, 0, length);
    if (EVP_VerifyFinal(ctx, signature->data, signature->length, key) <= 0) {
        func_00BB3380(13, 121, 0x806, 0, 0);
        ret = 0;
        goto done;
    }
    ret = 1;

done:
    if (encoded) {
        func_00BC0A88(encoded);
    }
    if (ctx) {
        func_00BB48D0(ctx);
    }
    return ret;
}
