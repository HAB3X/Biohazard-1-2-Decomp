// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BBAD28.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   PEM_ASN1_read_bio: reads PEM blocks until one with the wanted label (or an accepted older label), decrypts it if
   needed and decodes it. Derived from SSLeay / OpenSSL (notice below).
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   PEM: a certificate or key written as plain text, between '-----BEGIN' and '-----END' lines; BIO: SSL-C's stand-in for
   a file or a network line, so code reads and writes without caring which; callback: a function handed over to be run
   later, when something happens; cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three); RSA, DSA,
   DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two sides agree a shared
   key over an open line; error report a/b/c: a note kept in a list for a developer (no player sees it); a is the
   library part, b the function, c the fault, and a fault of 2048 or more is one passed up from another part (2048 plus
   that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* PAL PEM_ASN1_read_bio, adapted from SSLeay 0.9.1b, crypto/pem/pem_lib.c.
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

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#define func_00BC0A88 R_free
#include "http/ssleay_091b_types.h"
#include "http/evp_cipher_state.h"

typedef int (*PasswordCallback)(char *buffer, int size, int writing);

typedef char *(*PemDecoder)();

extern int PEM_read_bio(BIO *input, char **name, char **header, unsigned char **data, long *length);

extern CipherState *EVP_CIPHER_CTX_new(void);

extern void EVP_CIPHER_CTX_free(void *cipher);

extern int PEM_get_EVP_CIPHER_CTX(char *header, CipherState *cipher);

extern int PEM_do_header(CipherState *cipher, unsigned char *data, long *length, PasswordCallback password);

extern int strcmp(const char *first, const char *second);

extern char D_0071D2F8[];

extern char D_0071D308[];

extern char D_0071D318[];

extern char D_0071D328[];

extern char D_0071D340[];

extern char D_0071D350[];

extern char D_0071D368[];

/* Reads text-armoured blocks from a data channel until one with the wanted label comes, unscrambles it when its
   headings say it is scrambled (asking for the password), and unpacks it with the given function. Out: the record,
   or 0 with an error noted.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by PEM_read_bio_X509,
   PEM_read_bio_X509_CRL and 3 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBAD28.c func_00BBAD28
char *PEM_ASN1_read_bio(PemDecoder decode, char *label, BIO *input, char **out, PasswordCallback password) {
    CipherState *cipher;
    char *name = 0, *header = 0;
    unsigned char *cursor = 0, *data = 0;
    long length;
    char *result = 0;

    /* Read PEM blocks until one has the wanted label. A general label also takes the exact kinds under it: "PRIVATE
       KEY" takes an RSA or DSA private key, "CERTIFICATE" an "X509 CERTIFICATE", "CERTIFICATE REQUEST" a "NEW
       CERTIFICATE REQUEST". Other blocks are freed and passed over; the end of the data gives 0. */
    for (;;) {
        if (!PEM_read_bio(input, &name, &header, &data, &length)) {
            return 0;
        }
        if (!strcmp(name, label) ||
            (!strcmp(name, D_0071D2F8 /* "RSA PRIVATE KEY" */) && !strcmp(label, D_0071D308 /* "PRIVATE KEY" */)) ||
            (!strcmp(name, D_0071D318 /* "DSA PRIVATE KEY" */) && !strcmp(label, D_0071D308 /* "PRIVATE KEY" */)) ||
            (!strcmp(name, D_0071D328 /* "X509 CERTIFICATE" */) && !strcmp(label, D_0071D340 /* "CERTIFICATE" */)) ||
            (!strcmp(name, D_0071D350 /* "NEW CERTIFICATE REQUEST" */) &&
             !strcmp(label, D_0071D368 /* "CERTIFICATE REQUEST" */))) {
            break;
        }
        R_free(name);
        R_free(header);
        R_free(data);
    }

    /* Read the block's headings for a scrambling method and starting value, and unscramble the block with the password
       when they ask for it. */
    cipher = EVP_CIPHER_CTX_new();
    if (!cipher) {
        goto done;
    }
    if (!PEM_get_EVP_CIPHER_CTX(header, cipher)) {
        goto done;
    }
    if (!PEM_do_header(cipher, data, &length, password)) {
        goto done;
    }
    /* Unpack the bytes: a private key is unpacked by its kind (6 RSA, 116 DSA), anything else plainly. A failed unpack
       is reported (fault 0x80d, 2061: the packed-data code failed). */
    cursor = data;
    if (!strcmp(label, D_0071D308 /* "PRIVATE KEY" */)) {
        if (!strcmp(name, D_0071D2F8 /* "RSA PRIVATE KEY" */)) {
            result = decode(6, out, &cursor, length);
        } else if (!strcmp(name, D_0071D318 /* "DSA PRIVATE KEY" */)) {
            result = decode(116, out, &cursor, length);
        }
    } else {
        result = decode(out, &cursor, length);
    }
    if (!result) {
        /* Error report 9/103/2061 (PEM text): the packed data (ASN.1) code it called failed. */
        ERR_put_error(9, 103, 0x80d, 0, 0);
    }

/* Free the label, the headings, the bytes and the scrambling record. */
done:
    R_free(name);
    R_free(header);
    R_free(data);
    if (cipher) {
        EVP_CIPHER_CTX_free(cipher);
    }
    return result;
}
