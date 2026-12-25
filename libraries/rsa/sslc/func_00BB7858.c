// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB7858.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   obj_name_cmp: orders two names by type, then by the type's compare function.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7858.c.
   Words: stack (sk_): SSL-C's growable list of pointers; object number (NID): SSL-C's own number for one standard name,
   such as an algorithm or a certificate field. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/object_names.h"

extern int strcmp(const char *, const char *);

extern STACK *names_cmp;

/* Compares two entries of the table of named methods: by kind, then by name with the kind's comparing function.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Nothing calls it by name; it sits in a table
   of functions (in func_00BB7688.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB7858.c func_00BB7858
int obj_name_cmp(OBJ_NAME *a, OBJ_NAME *b) {
    int ret;
    int (*cmp)();
    ret = a->type - b->type;
    if (ret == 0) {
        if ((names_cmp != 0) && (names_cmp->num > a->type)) {
            cmp = (int (*)())names_cmp->data[a->type];
            ret = cmp(a->name, b->name);
        } else {
            ret = strcmp(a->name, b->name);
        }
    }
    return ret;
}
