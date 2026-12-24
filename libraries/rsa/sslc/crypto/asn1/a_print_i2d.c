// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > asn1 > a_print_i2d.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (a_print_i2d.c).
   i2d_ASN1_PRINTABLE: encodes a printable string under its own type.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/asn1/asn1_2.h"

/* Packs a text value under the kind the record itself carries. Out: the length.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/asn1/a_print_i2d.c i2d_ASN1_PRINTABLE
int i2d_ASN1_PRINTABLE(a, pp)
ASN1_STRING *a;
unsigned char **pp;
{
    return (M_i2d_ASN1_PRINTABLE(a, pp));
}
