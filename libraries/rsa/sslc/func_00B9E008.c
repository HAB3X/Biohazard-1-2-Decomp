// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9E008.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: i2d_ASN1_OBJECT.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9E008.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

extern void *memcpy(void *, const void *, size_t);

/* Writes a name record (the numbered identifier the rules give every kind of thing) as a packed item (kind 6). Out:
   with no output given, the whole packed length; after writing, only the identifier's own length (without its head),
   as SSLeay does.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9E008.c func_00B9E008
int i2d_ASN1_OBJECT(ASN1_OBJECT *a, unsigned char **pp) {
    unsigned char *p;
    if ((a == ((void *)0)) || (a->data == ((void *)0))) {
        return 0;
    }
    if (pp == ((void *)0)) {
        return ASN1_object_size(0, a->length, 6);
    }
    p = *pp;
    ASN1_put_object(&p, 0, a->length, 6, 0x00);
    memcpy(p, a->data, a->length);
    p += a->length;
    *pp = p;
    return a->length;
}
