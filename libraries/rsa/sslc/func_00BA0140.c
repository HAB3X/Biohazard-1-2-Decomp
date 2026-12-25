// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA0140.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: i2d_ASN1_SET.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA0140.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern void ASN1_put_object(unsigned char **pp, int constructed, int length, int tag, int xclass);

extern int ASN1_object_size(int constructed, int length, int tag);

/* Writes a list of records as one packed item holding them all (a set, or the kind `ex_tag` names), each written by
   the given function `func`. With no output given it only works out the length. Out: the length in bytes.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA0140.c func_00BA0140
int i2d_ASN1_SET(STACK *a, unsigned char **pp, int (*func)(), int ex_tag, int ex_class) {
    int ret = 0;
    int r;
    int i;
    unsigned char *p;
    if (a == 0) {
        return 0;
    }
    for (i = a->num - 1; i >= 0; i--) {
        ret += func(a->data[i], (void *)0);
    }

    r = ASN1_object_size(1, ret, ex_tag);
    if (pp == 0) {
        return r;
    }
    p = *pp;
    ASN1_put_object(&p, 1, ret, ex_tag, ex_class);
    for (i = 0; i < a->num; i++) {
        func(a->data[i], &p);
    }

    *pp = p;
    return r;
}
