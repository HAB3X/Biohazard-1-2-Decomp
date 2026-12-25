// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB78D0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   obj_name_hash: hashes a name with its type's hash function.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB78D0.c.
   Words: stack (sk_): SSL-C's growable list of pointers; LHASH: SSL-C's hash table, which grows and shrinks as entries
   come and go; object number (NID): SSL-C's own number for one standard name, such as an algorithm or a certificate
   field. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/object_names.h"

extern unsigned long lh_strhash(char *c);

extern STACK *names_hash;

/* Works out the look-up number of an entry of the table of named methods, from its name and kind.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Nothing calls it by name; it sits in a table
   of functions (in func_00BB7688.c) and runs from there.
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
