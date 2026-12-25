// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > evp > p_lib.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (p_lib.c).
   Key accessors that are macros in SSLeay: adding a reference, the key's base type, the size of its first RSA value
   and its saved type.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - lock: a mark that stops two jobs changing the same record at once.
   - Diffie-Hellman (DH): a way for two sides to agree a shared secret number over an open line.
   - RSA, DSA: the two kinds of key pair the library signs and scrambles with.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   - match: note, Code: note: notes for programmers on why a line is spelled as it is: only that spelling rebuilds the
     game's exact code.
   - public key, private key: the two halves of a key pair: anyone can scramble or check with the public one; only the
     private one's holder can unscramble or sign.
   - #line lines: they set the source line number the error notes carry; the game's code holds those numbers, so they
     must stay.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* crypto/evp/p_lib.c */
/* Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com)
 * All rights reserved.
 *
 * This package is an SSL implementation written
 * by Eric Young (eay@cryptsoft.com).
 * The implementation was written so as to conform with Netscapes SSL.
 *
 * The licence and distribution terms for any publically available version or
 * derivative of this code cannot be changed.  i.e. this code cannot simply be
 * copied and put under another distribution licence
 * [including the GNU Public Licence.]
 */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/objects/objects_2.h"
#include "ssl/crypto/evp/evp_2.h"
#include "ssl/crypto/asn1/asn1_mac_2.h"
#include "ssl/crypto/x509/x509_2.h"

#ifndef NOPROTO
void EVP_PKEY_free_it(EVP_PKEY *x);
#else
void EVP_PKEY_free_it();
#endif

/* Small functions SSL-C adds to give one part of a key record, in the style of evp_lib.c. */
extern char D_0071D260[];
/* match: the lock call passes the source file's name (__FILE__), for error notes; the game's own copy of that text
   is used, so the bytes match. */
#undef __FILE__
#define __FILE__ D_0071D260
/* Counts one more user of a key record (a public or private key), holding the key records' lock so no other job
   changes the count at the same time. A key record is freed only when its last user lets go of it.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/evp/p_lib.c EVP_PKEY_reference_inc
void EVP_PKEY_reference_inc(pkey) EVP_PKEY *pkey;
{
#line 174 /* the line number is part of the binary */
    CRYPTO_add(&pkey->references, 1, CRYPTO_LOCK_EVP_PKEY);
}

/* Gives the basic kind of key a key record holds (RSA, DSA or Diffie-Hellman), as the library's number for it.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/evp/p_lib.c EVP_PKEY_key_type
int EVP_PKEY_key_type(pkey)
EVP_PKEY *pkey;
{
    return (EVP_PKEY_type(pkey->type));
}

/* Gives how many primes (numbers with no whole divisors but 1 and themselves) an RSA key is built from, from the key's
   list of named values; 0 for a key that is not RSA.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/evp/p_lib.c EVP_PKEY_get_num_primes
int EVP_PKEY_get_num_primes(pkey)
EVP_PKEY *pkey;
{
    int num;

    if (EVP_PKEY_type(pkey->type) != EVP_PKEY_RSA) {
        return (0);
    }
    RSA_get(pkey->pkey.rsa, 1, NULL, &num);
    return (num);
}

/* Gives the kind number a key record was read in as (its save kind), which can be more exact than its basic kind.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/evp/p_lib.c EVP_PKEY_save_type
int EVP_PKEY_save_type(pkey)
EVP_PKEY *pkey;
{
    return (pkey->save_type);
}

void EVP_PKEY_free_it();
