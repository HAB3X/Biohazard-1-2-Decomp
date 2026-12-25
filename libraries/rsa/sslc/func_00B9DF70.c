// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9DF70.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_INTEGER_get.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9DF70.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - bit: one binary digit, 0 or 1; 8 bits make a byte.
   - string record: a record holding a run of bytes, its length and its kind.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"
#define V_ASN1_INTEGER 2
#define V_ASN1_NEG_INTEGER 0x102

/* Gives a packed whole number (held in a string record) as an ordinary number. Out: the number; 0 for no record or a
   record of another kind; 0xFFFFFFFF (every bit of 32 set) when it has more bytes than an ordinary number holds.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9DF70.c func_00B9DF70
long ASN1_INTEGER_get(const ASN1_STRING *value) {
    int negative = 0;
    unsigned int i;
    long result = 0;
    if (!value) {
        return 0;
    }
    i = value->type;
    if (i == V_ASN1_NEG_INTEGER) {
        negative = 1;
    } else if (i != V_ASN1_INTEGER) {
        return 0;
    }
    if (value->length > sizeof(long)) {
        return 0xffffffffL;
    }
    if (!value->data) {
        return 0;
    }
    for (i = 0; i < value->length; i++) {
        result <<= 8;
        result |= (unsigned char)value->data[i];
    }
    if (negative) {
        result = -result;
    }
    return result;
}
