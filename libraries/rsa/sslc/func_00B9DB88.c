// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9DB88.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: i2d_ASN1_INTEGER.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9DB88.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - bit: one binary digit, 0 or 1; 8 bits make a byte.
   - @bug: a mistake in the original code, kept because the game has it.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern void *memcpy(void *, const void *, size_t);

extern void ASN1_put_object(unsigned char **pp, int constructed, int length, int tag, int xclass);

extern int ASN1_object_size(int constructed, int length, int tag);

/* Writes a whole number as a packed item. Packed numbers are signed: a first byte with its top bit (the bit worth
   128) set reads as negative. So a positive number whose first byte is over 127 gets an extra 0 byte in front, and a
   negative one whose first byte is over 128 gets an extra 255 byte. With no output given it only works out the length.
   Out: the length in bytes.
   @bug: a negative number is turned into its packed form byte by byte, adding one to every byte instead of carrying
   once, so negative numbers of more than one byte come out wrong (SSLeay 0.9.1b does the same).
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9DB88.c func_00B9DB88
int i2d_ASN1_INTEGER(ASN1_STRING *a, unsigned char **pp) {
    int pad = 0;
    int ret;
    int r;
    int i;
    int t;
    unsigned char *p;
    unsigned char *pt;
    unsigned char *n;
    unsigned char pb = 0;
    if ((a == 0) || (a->data == 0)) {
        return 0;
    }
    t = a->type;
    if (a->length == 0) {
        ret = 1;
    } else {
        ret = a->length;
        i = a->data[0];
        if ((t == 2) && (i > 127)) {
            pad = 1;
            pb = 0;
        } else if ((t == (2 + 0x100)) && (i > 128)) {
            pad = 1;
            pb = 0xFF;
        }
        ret += pad;
    }
    r = ASN1_object_size(0, ret, 2);
    if (pp == 0) {
        return r;
    }
    p = *pp;
    ASN1_put_object(&p, 0, ret, 2, 0x00);
    if (pad) {
        *(p++) = pb;
    }
    if (a->length == 0) {
        *(p++) = 0;
    } else if (t == 2) {
        memcpy(p, a->data, (unsigned int)a->length);
        p += a->length;
    } else {
        n = a->data;
        pt = p;
        for (i = a->length; i > 0; i--) {
            *(p++) = ((*(n++)) ^ 0xFF) + 1;
        }

        if (!pad) {
            *pt |= 0x80;
        }
    }
    *pp = p;
    return r;
}
