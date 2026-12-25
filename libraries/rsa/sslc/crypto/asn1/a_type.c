// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > asn1 > a_type.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (a_type.c).
   ASN1_TYPE_get: the type of a value that holds one, else 0.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - any-kind holder: a record that holds one packed value of any kind, with its kind number.
   - #line lines: they set the source line number the error notes carry; the game's code holds those numbers, so they
     must stay.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* crypto/asn1/a_type.c */
/* Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com)
 * All rights reserved.
 * See crypto/README for full SSLeay licensing terms.
 */
#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/asn1/asn1_mac_2.h"
#line 11 /* the line number is part of the binary */
#ifndef NOPROTO
#else
#endif

/* Says what kind of value an any-kind holder holds (its kind number, such as 2 for a whole number). Out: the kind, or
   0 when it holds nothing.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/asn1/a_type.c ASN1_TYPE_get
int ASN1_TYPE_get(a)
ASN1_TYPE *a;
{
    if (a->value.ptr != NULL) {
        return (a->type);
    } else {
        return (0);
    }
}
