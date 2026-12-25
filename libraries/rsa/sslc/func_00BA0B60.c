// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA0B60.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_TYPE_component_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA0B60.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - any-kind holder: a record that holds one packed value of any kind, with its kind number.
   - string record: a record holding a run of bytes, its length and its kind.
   - bit: one binary digit, 0 or 1; 8 bits make a byte.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern void ASN1_OBJECT_free(ASN1_OBJECT *a);

extern void ASN1_STRING_free(ASN1_STRING *a);

/* Frees the value inside an any-kind holder, with the release function for its kind: an identifier (6) as a name
   record; whole numbers, bit and byte strings, sequences, sets, text kinds and dates (2, 0x102, 3, 4, 16 to 23 and
   so on) as string records.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA0B60.c func_00BA0B60
void ASN1_TYPE_component_free(ASN1_TYPE *a) {
    if (a == 0) {
        return;
    }
    if (a->value.ptr != 0) {
        switch (a->type) {
        case 6:
            ASN1_OBJECT_free(a->value.object);
            break;

        case 2:

        case 2 + 0x100:

        case 3:

        case 4:

        case 16:

        case 17:

        case 18:

        case 19:

        case 20:

        case 21:

        case 22:

        case 23:

        case 24:

        case 25:

        case 26:

        case 27:

        case 28:

        case 30:
            ASN1_STRING_free((ASN1_STRING *)a->value.ptr);
            break;

        default:
            break;
        }

        a->type = 0;
        a->value.ptr = (void *)0;
    }
}
