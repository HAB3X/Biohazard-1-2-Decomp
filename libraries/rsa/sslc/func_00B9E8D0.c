// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9E8D0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_OBJECT_new.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9E8D0.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/asn1.h"

extern void ERR_put_error(s32, s32, s32, s32, s32);

void *R_malloc(M2C_UNK);

/* Makes an empty name record (24 bytes: an identifier with its number, short name, long name and packed bytes), marked
   as made by the library (mark 0x01) so freeing it frees the record too. Out: the record, or nothing with an error
   noted.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9E8D0.c func_00B9E8D0
void *ASN1_OBJECT_new(void) {
    ASN1_OBJECT *object;

    object = (ASN1_OBJECT *)R_malloc(0x18);
    if (object == NULL) {
        ERR_put_error(0xD, 0x71, 0x21, 0, 0);
        return NULL;
    }
    object->length = 0;
    object->flags = 1;
    object->data = 0;
    object->nid = 0;
    object->sn = 0;
    object->ln = 0;
    return object;
}
