// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB78D0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   obj_name_hash: hashes a name with its type's hash function.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB78D0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/object_names.h"

extern unsigned long lh_strhash(char *c);

extern STACK *names_hash;

/* Works out the look-up number of an entry of the table of named methods, from its name and kind.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB78D0.c func_00BB78D0
unsigned long obj_name_hash(OBJ_NAME *a) {
    unsigned long ret;
    unsigned long (*hash)();
    if ((names_hash != 0) && (names_hash->num > a->type)) {
        hash = (unsigned long (*)())names_hash->data[a->type];
        ret = hash(a->name);
    } else {
        ret = lh_strhash(a->name);
    }
    ret ^= a->type;
    return ret;
}
