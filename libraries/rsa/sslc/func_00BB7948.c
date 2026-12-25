// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB7948.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   OBJ_NAME_get: looks a name up, following up to ten aliases.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7948.c.
   Words: LHASH: SSL-C's hash table, which grows and shrinks as entries come and go; object number (NID): SSL-C's own
   number for one standard name, such as an algorithm or a certificate field. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/object_names.h"

extern char *lh_retrieve(LHASH *lh, char *data);

extern LHASH *D_00716FC0;

extern int OBJ_NAME_init();

/* Looks a name up in the table of named methods, following nicknames to the real entry (up to 10 steps). Out: the
   entry's data, or nothing.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB7948.c func_00BB7948
char *OBJ_NAME_get(char *name, int type) {
    OBJ_NAME on;
    OBJ_NAME *ret;
    int num = 0;
    int alias;
    if (name == 0) {
        return (void *)0;
    }
    /* Make the table of names on first use (D_00716FC0); without it, nothing is found. */
    if ((D_00716FC0 == 0) && (!OBJ_NAME_init())) {
        return (void *)0;
    }
    /* Bit 0x8000 of the kind asks for a nickname's own entry instead of following it; the other bits are the kind. */
    alias = type & 0x8000;
    type &= ~0x8000;
    on.name = name;
    on.type = type;
    /* Look the name up; a nickname holds the real name, so look that up next. More than 10 steps gives nothing, so a
       loop of nicknames cannot hang. */
    for (;;) {
        ret = (OBJ_NAME *)lh_retrieve(D_00716FC0, (char *)(&on));
        if (ret == 0) {
            return (void *)0;
        }
        if (ret->alias && (!alias)) {
            if ((++num) > 10) {
                return (void *)0;
            }
            on.name = ret->data;
        } else {
            return ret->data;
        }
    }
}
