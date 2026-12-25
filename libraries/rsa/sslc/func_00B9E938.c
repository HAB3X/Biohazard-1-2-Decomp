// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9E938.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_OBJECT_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9E938.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

/* Frees a name record and the parts of it the library made, as its marks say: 0x04, its short and long names; 0x08,
   its packed bytes; 0x01, the record itself. Parts without a mark belong to someone else and are left alone.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9E938.c func_00B9E938
void ASN1_OBJECT_free(ASN1_OBJECT *a) {
    if (a == 0) {
        return;
    }
    if (a->flags & 0x04) {
        if (a->sn != 0) {
            R_free((char *)a->sn);
        }
        if (a->ln != 0) {
            R_free((char *)a->ln);
        }
        a->sn = (a->ln = (void *)0);
    }
    if (a->flags & 0x08) {
        if (a->data != 0) {
            R_free((char *)a->data);
        }
        a->data = (void *)0;
        a->length = 0;
    }
    if (a->flags & 0x01) {
        R_free((char *)((char *)a));
    }
}
