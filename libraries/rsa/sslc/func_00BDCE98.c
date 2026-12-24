// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDCE98.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_get_notBefore_str.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDCE98.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* an ASN.1 string, as far as this reaches it */
typedef struct {
    /* 0x00 */ s32 length;
    /* 0x04 */ s32 type;
    /* 0x08 */ s32 data;
} Asn1Str;

extern void *X509_get_notBefore(void *);

/* Gives the text of the date a certificate starts to be valid.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDCE98.c func_00BDCE98
s32 X509_get_notBefore_str(void *cert) {
    return ((Asn1Str *)X509_get_notBefore(cert))->data;
}
