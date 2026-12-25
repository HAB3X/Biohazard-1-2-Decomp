// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BDD620.c */
/* netdnas: takes another reference to a store object's certificate.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "ssl/netdnas_sslc.h"

extern void func_00712118(X509 *x); /* likely X509_up_ref */

/* Counts one more user of the certificate inside a store entry.
   likely: X509_OBJECT_up_ref_count (high; byte-identical siblings in nethttp, told apart by their order and spacing,
   which are the same here; name held: already a symbol of the game)
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDD620.c func_00BDD620
void func_0070CD30(X509_OBJECT *object) {
    if (object->type == 1) {
        func_00712118(object->data.x509);
    }
}
