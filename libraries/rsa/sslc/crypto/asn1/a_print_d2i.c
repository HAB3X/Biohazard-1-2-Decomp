// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > asn1 > a_print_d2i.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (a_print_d2i.c).
   d2i_ASN1_PRINTABLE: decodes any of the printable string types.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/asn1/asn1_2.h"

/* Reads a packed text value of any of the plain text kinds. Out: the string record, or nothing.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/asn1/a_print_d2i.c d2i_ASN1_PRINTABLE
ASN1_STRING *d2i_ASN1_PRINTABLE(a, pp, l)
ASN1_STRING **a;
unsigned char **pp;
long l;
{
    return (M_d2i_ASN1_PRINTABLE(a, pp, l));
}
