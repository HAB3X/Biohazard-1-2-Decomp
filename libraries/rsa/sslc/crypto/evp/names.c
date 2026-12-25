// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > evp > names.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (names.c).
   The cipher and digest name tables: adding, finding and removing entries and aliases, and clearing them.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - fingerprint (digest: MD5, SHA-1): a short sum worked out from data; any change to the data changes the sum.
   - scrambling method (cipher: DES, triple DES, RC2, RC4): a way of scrambling data with a key so only a key holder can
     read it.
   - block chaining (CBC): each block is mixed with the scrambled block before it.
   - RSA, DSA: the two kinds of key pair the library signs and scrambles with.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* crypto/evp/names.c */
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
#include "ssl/crypto/evp/evp_2.h"
#include "ssl/crypto/objects/objects_2.h"

/* Adds a scrambling method to the library's table of names (the table that finds a method from its name, such as
   "DES-CBC"), under both its short and its long name. Out: 1, or 0 on failure.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/evp/names.c EVP_OBJ_add_cipher
int EVP_OBJ_add_cipher(c)
EVP_CIPHER *c;
{
    int ret;
    int nid;

    nid = EVP_CIPHER_nid(c);
    ret = OBJ_NAME_add(OBJ_nid2sn(nid), OBJ_NAME_TYPE_CIPHER_METH, (char *)c);
    if (!ret) {
        return (0);
    }
    ret = OBJ_NAME_add(OBJ_nid2ln(nid), OBJ_NAME_TYPE_CIPHER_METH, (char *)c);
    return (ret);
}

/* Adds a fingerprint method to the library's table of names, under its short and its long name. When the method also
   has a signing name of its own (the name of the fingerprint-plus-key method, such as "RSA-MD5" for MD5), that name's
   short and long forms go in too, as second names that lead to the first. Out: 1, or 0 on failure.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/evp/names.c EVP_OBJ_add_digest
int EVP_OBJ_add_digest(md)
EVP_MD *md;
{
    int ret;
    char *sn;
    int type;
    int pkey_type;

    type = EVP_MD_type(md);
    sn = OBJ_nid2sn(type);
    ret = OBJ_NAME_add(sn, OBJ_NAME_TYPE_MD_METH, (char *)md);
    if (!ret) {
        return (0);
    }
    ret = OBJ_NAME_add(OBJ_nid2ln(type), OBJ_NAME_TYPE_MD_METH, (char *)md);
    if (!ret) {
        return (0);
    }
    pkey_type = EVP_MD_pkey_type(md);
    if ((type != pkey_type) && (pkey_type != 0)) {
        ret = OBJ_NAME_add(OBJ_nid2sn(pkey_type), OBJ_NAME_ALIAS | OBJ_NAME_TYPE_MD_METH, sn);
        if (!ret) {
            return (0);
        }
        ret = OBJ_NAME_add(OBJ_nid2ln(pkey_type), OBJ_NAME_ALIAS | OBJ_NAME_TYPE_MD_METH, sn);
    }
    return (ret);
}

/* Finds a scrambling method by its name (such as "DES-CBC") in the library's table of names. Out: the method, or
   nothing.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/evp/names.c EVP_OBJ_get_cipherbyname
EVP_CIPHER *EVP_OBJ_get_cipherbyname(name)
char *name;
{
    EVP_CIPHER *ret;

    ret = (EVP_CIPHER *)OBJ_NAME_get(name, OBJ_NAME_TYPE_CIPHER_METH);
    return (ret);
}

/* Finds a fingerprint method by its name (such as "MD5") in the library's table of names. Out: the method, or nothing.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/evp/names.c EVP_OBJ_get_digestbyname
EVP_MD *EVP_OBJ_get_digestbyname(name)
char *name;
{
    EVP_MD *ret;

    ret = (EVP_MD *)OBJ_NAME_get(name, OBJ_NAME_TYPE_MD_METH);
    return (ret);
}

/* Empties the library's table of names of its scrambling and fingerprint methods.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/evp/names.c EVP_OBJ_cleanup
void EVP_OBJ_cleanup() {
    OBJ_NAME_cleanup(OBJ_NAME_TYPE_CIPHER_METH);
    OBJ_NAME_cleanup(OBJ_NAME_TYPE_MD_METH);
    return;
}

/* Adds a second name (`from`) for a scrambling method already in the table under the name `to`. Out: 1, or 0 on
   failure.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/evp/names.c EVP_OBJ_add_cipher_alias
int EVP_OBJ_add_cipher_alias(to, from)
char *to;
char *from;
{
    int ret;

    ret = OBJ_NAME_add(from, OBJ_NAME_ALIAS | OBJ_NAME_TYPE_CIPHER_METH, to);
    return (ret);
}

/* Adds a second name (`from`) for a fingerprint method already in the table under the name `to`. Out: 1, or 0 on
   failure.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/evp/names.c EVP_OBJ_add_digest_alias
int EVP_OBJ_add_digest_alias(to, from)
char *to;
char *from;
{
    int ret;

    ret = OBJ_NAME_add(from, OBJ_NAME_ALIAS | OBJ_NAME_TYPE_MD_METH, to);
    return (ret);
}

/* Removes a second name of a scrambling method from the table. Out: 1 when it was there, else 0.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/evp/names.c EVP_OBJ_delete_cipher_alias
int EVP_OBJ_delete_cipher_alias(name)
char *name;
{
    int ret;

    ret = OBJ_NAME_remove(name, OBJ_NAME_ALIAS | OBJ_NAME_TYPE_CIPHER_METH);
    return (ret);
}

/* Removes a second name of a fingerprint method from the table. Out: 1 when it was there, else 0.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/evp/names.c EVP_OBJ_delete_digest_alias
int EVP_OBJ_delete_digest_alias(name)
char *name;
{
    int ret;

    ret = OBJ_NAME_remove(name, OBJ_NAME_ALIAS | OBJ_NAME_TYPE_MD_METH);
    return (ret);
}
