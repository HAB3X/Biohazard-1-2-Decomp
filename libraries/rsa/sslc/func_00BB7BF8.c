// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB7BF8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   names_lh_free: removes an entry during OBJ_NAME_cleanup when its type is the one being cleared (or all are).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7BF8.c.
   Words: object number (NID): SSL-C's own number for one standard name, such as an algorithm or a certificate field.
   Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/object_names.h"

extern int free_type;

extern int OBJ_NAME_remove(const char *, int);

/* Removes one entry while the table of named methods is being emptied, when it is of the kind being emptied.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Nothing calls it by name; it sits in a table
   of functions (in func_00BB7C28.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB7BF8.c func_00BB7BF8
void names_lh_free(OBJ_NAME *entry) {
    if (free_type < 0 || free_type == entry->type) {
        OBJ_NAME_remove(entry->name, entry->type);
    }
}
