// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > pem > pem_lib.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (pem_lib.c).
   PEM decryption: parsing the Proc-Type and DEK-Info header lines into a cipher and IV, and decrypting the data with
   a key derived from the passphrase.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - scrambling method (cipher: DES, triple DES, RC2, RC4): a way of scrambling data with a key so only a key holder can
     read it.
   - starting value (IV): extra bytes mixed into the first block, so the same message scrambles differently each time.
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - holding area (buffer): memory that gathers data before it is passed on; a holding channel is a channel that keeps
     one.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   - text-armoured file (PEM), base-64: a key or certificate written as plain letters between BEGIN and END lines;
     base-64 writes any 3 bytes as 4 letters or digits.
   - fingerprint (digest: MD5, SHA-1): a short sum worked out from data; any change to the data changes the sum.
   - watcher function (callback): a function handed in by the caller for the library to call at certain steps.
   - #line lines: they set the source line number the error notes carry; the game's code holds those numbers, so they
     must stay.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* crypto/pem/pem_lib.c */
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
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/buffer/buffer.h"
#include "nethttp/sslc-2.1.0/crypto/objects/objects.h"
#include "nethttp/sslc-2.1.0/crypto/evp/evp.h"
#include "ssl/crypto/rand/rand_2.h"
#include "nethttp/sslc-2.1.0/crypto/x509/x509.h"
#include "nethttp/sslc-2.1.0/crypto/pem/pem.h"
#ifndef NO_DES
#include "ssl/crypto/des/des.h"
#endif
#define PEM_BUFSIZE 1024
#ifndef NOPROTO

int load_iv(unsigned char **fromp, unsigned char *to, int num);

#else

int load_iv();

#endif

/* Of SSLeay's pem_lib.c, the game keeps only PEM_do_header, PEM_get_EVP_CIPHER_CTX and load_iv here; PEM_read_bio is
   in pem_lib_readbio.c, and the file's other functions are not in the game. */

/* Unscrambles the body of a text-armoured file that was scrambled with a password. `cipher` is a scrambling working
   record already set up with the method and the starting value from the file's heading lines (see
   PEM_get_EVP_CIPHER_CTX); when it has no method, the body is not scrambled and nothing is done. It asks for the
   password (through `callback`, or the library's default asker), stretches it into a key of up to 32 bytes with MD5
   (EVP_BytesToKey, with the starting value as the salt), unscrambles `data` in place, and wipes the password and key
   from memory. `plen` goes in as the scrambled length and comes out as the plain length. Out: 1, or 0 with an error
   noted (no password, or the unscrambling failed, which a wrong password causes).
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/pem/pem_lib.c PEM_do_header
#line 91

int PEM_do_header(cipher, data, plen, callback)
EVP_CIPHER_CTX *cipher;
unsigned char *data;
long *plen;
int (*callback)();

{
    int i, j, o, klen;
    long len;
    unsigned char key[32];
    char buf[PEM_BUFSIZE];

    len = *plen;

    if (EVP_CIPHER_CTX_cipher(cipher) == NULL) {
        return (1);
    }
    if (callback == NULL) {
        klen = pem_pwd_def_cb(buf, PEM_BUFSIZE, 0);
    } else {
        klen = callback(buf, PEM_BUFSIZE, 0);
    }
    if (klen <= 0) {
#line 388 /* the line number is part of the binary */
        PEMerr(PEM_F_PEM_DO_HEADER, PEM_R_BAD_PASSWORD_READ);
        return (0);
    }
    if (!EVP_BytesToKey(EVP_CIPHER_CTX_cipher(cipher), EVP_md5_digest(), EVP_CIPHER_CTX_iv(cipher),
                        (unsigned char *)buf, klen, 1, key, NULL)) {
        return (0);
    }

    j = (int)len;
    if (!EVP_DecryptInit(cipher, NULL, key, NULL)) {
        return (0);
    }
    EVP_DecryptUpdate(cipher, data, &i, data, j);
    o = EVP_DecryptFinal(cipher, &(data[i]), &j);
    EVP_CIPHER_CTX_cleanup(cipher);
    memset((char *)buf, 0, sizeof(buf));
    memset((char *)key, 0, sizeof(key));
    j += i;
    if (!o) {
#line 407 /* the line number is part of the binary */
        PEMerr(PEM_F_PEM_DO_HEADER, PEM_R_BAD_DECRYPT);
        return (0);
    }
    *plen = j;
    return (1);
}

/* SSL-C's change below: the caller makes the scrambling working record (`cipher`) and this sets it up; the starting
   value is read into a local area as long as the method's starting value. */
extern char D_0071D380[];

extern char D_0071D390[];

extern char D_0071D3A0[];

/* Reads the heading lines of a text-armoured file that say its contents are scrambled ("Proc-Type: 4,ENCRYPTED" and
   then "DEK-Info: " with the method's name and the starting value in hex), and sets a scrambling working record up
   from them for unscrambling. Out: 1, also when there are no heading lines (not scrambled); 0 when the lines are
   wrong, mostly with an error noted, though a version other than "4" or a missing comma after it give 0 with no error.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/pem/pem_lib.c PEM_get_EVP_CIPHER_CTX
#line 140

int PEM_get_EVP_CIPHER_CTX(header, cipher)
char *header;
EVP_CIPHER_CTX *cipher;
{
    EVP_CIPHER *enc = NULL;
    char *p, c;
    unsigned char iv[EVP_MAX_IV_LENGTH];

    EVP_CIPHER_CTX_cleanup(cipher);
    if ((header == NULL) || (*header == '\0') || (*header == '\n')) {
        return (1);
    }
    if (strncmp(header, D_0071D380 /* "Proc-Type: " */, 11) != 0)
#line 432 /* the line number is part of the binary */
    {
        PEMerr(PEM_F_PEM_GET_EVP_CIPHER_CTX, PEM_R_NOT_PROC_TYPE);
        return (0);
    }
    header += 11;
    if (*header != '4') {
        return (0);
    }
    header++;
    if (*header != ',') {
        return (0);
    }
    header++;
    if (strncmp(header, D_0071D390 /* "ENCRYPTED" */, 9) != 0) {
        PEMerr(PEM_F_PEM_GET_EVP_CIPHER_CTX, PEM_R_NOT_ENCRYPTED);
        return (0);
    }
    for (; (*header != '\n') && (*header != '\0'); header++)
        ;
    if (*header == '\0') {
        PEMerr(PEM_F_PEM_GET_EVP_CIPHER_CTX, PEM_R_SHORT_HEADER);
        return (0);
    }
    header++;
    if (strncmp(header, D_0071D3A0 /* "DEK-Info: " */, 10) != 0) {
        PEMerr(PEM_F_PEM_GET_EVP_CIPHER_CTX, PEM_R_NOT_DEK_INFO);
        return (0);
    }
    header += 10;

    p = header;
    for (;;) {
        c = *header;
        if (!(((c >= 'A') && (c <= 'Z')) || (c == '-') || ((c >= '0') && (c <= '9')))) {
            break;
        }
        header++;
    }
    *header = '\0';
    enc = EVP_OBJ_get_cipherbyname(p);
    *header = c;
    header++;

    if (enc == NULL) {
        PEMerr(PEM_F_PEM_GET_EVP_CIPHER_CTX, PEM_R_UNSUPPORTED_ENCRYPTION);
        return (0);
    }
    if (!load_iv((unsigned char **)&header, iv, EVP_CIPHER_iv_length(enc))) {
        return (0);
    }

    return (EVP_DecryptInit(cipher, enc, NULL, iv));
}

int load_iv();
