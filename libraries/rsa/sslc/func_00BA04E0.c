// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA04E0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: i2d_ASN1_TYPE.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA04E0.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - any-kind holder: a record that holds one packed value of any kind, with its kind number.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - bit: one binary digit, 0 or 1; 8 bits make a byte.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern void *memcpy(void *, const void *, size_t);

extern int i2d_ASN1_OBJECT(ASN1_OBJECT *a, unsigned char **pp);

extern int i2d_ASN1_BIT_STRING(ASN1_STRING *a, unsigned char **pp);

extern int i2d_ASN1_INTEGER(ASN1_STRING *a, unsigned char **pp);

extern int i2d_ASN1_OCTET_STRING(ASN1_STRING *a, unsigned char **pp);

extern int i2d_ASN1_UTCTIME(ASN1_STRING *a, unsigned char **pp);

extern int i2d_ASN1_bytes(ASN1_STRING *a, unsigned char **pp, int tag, int xclass);

extern void ASN1_put_object(unsigned char **pp, int constructed, int length, int tag, int xclass);

/* Writes an any-kind holder's value as a packed item, with the writer for the kind it holds: 5 nothing (a "null"
   item of 2 bytes), 2 and 0x102 a whole number (positive, negative), 3 a string of bits, 4 a string of bytes, 6 an
   identifier, the text kinds by their numbers, 16 and 17 a sequence or set kept as bytes. With no output given it
   only works out the length. Out: the length in bytes.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA04E0.c func_00BA04E0
int i2d_ASN1_TYPE(ASN1_TYPE *a, unsigned char **pp) {
    int r = 0;
    if (a == 0) {
        return 0;
    }
    switch (a->type) {
    case 5:
        if (pp != 0) {
            ASN1_put_object(pp, 0, 0, 5, 0x00);
        }
        r = 2;
        break;

    case 2:

    case 2 + 0x100:
        r = i2d_ASN1_INTEGER(a->value.integer, pp);
        break;

    case 3:
        r = i2d_ASN1_BIT_STRING(a->value.bit_string, pp);
        break;

    case 4:
        r = i2d_ASN1_OCTET_STRING(a->value.octet_string, pp);
        break;

    case 6:
        r = i2d_ASN1_OBJECT(a->value.object, pp);
        break;

    case 19:
        r = i2d_ASN1_bytes((ASN1_STRING *)a->value.printablestring, pp, 19, 0x00);
        break;

    case 20:
        r = i2d_ASN1_bytes((ASN1_STRING *)a->value.t61string, pp, 20, 0x00);
        break;

    case 22:
        r = i2d_ASN1_bytes((ASN1_STRING *)a->value.ia5string, pp, 22, 0x00);
        break;

    case 27:
        r = i2d_ASN1_bytes((ASN1_STRING *)a->value.generalstring, pp, 27, 0x00);
        break;

    case 28:
        r = i2d_ASN1_bytes((ASN1_STRING *)a->value.universalstring, pp, 28, 0x00);
        break;

    case 30:
        r = i2d_ASN1_bytes((ASN1_STRING *)a->value.bmpstring, pp, 30, 0x00);
        break;

    case 23:
        r = i2d_ASN1_UTCTIME(a->value.utctime, pp);
        break;

    case 17:

    case 16:
        if (a->value.set == 0) {
            r = 0;
        } else {
            r = a->value.set->length;
            if (pp != 0) {
                memcpy(*pp, a->value.set->data, r);
                *pp += r;
            }
        }
        break;
    }

    return r;
}
