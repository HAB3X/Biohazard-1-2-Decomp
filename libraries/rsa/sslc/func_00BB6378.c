// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB6378.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   lh_retrieve: the stored item equal to data, or null.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB6378.c.
   Words: LHASH: SSL-C's hash table, which grows and shrinks as entries come and go. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern LHASH_NODE **getrn(LHASH *lh, char *data, unsigned long *rhash);

/* Finds an entry in a look-up table. Out: the entry, or nothing.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by ERR_get_state, OBJ_NAME_get and 7
   more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB6378.c func_00BB6378
char *lh_retrieve(LHASH *lh, char *data) {
    unsigned long hash;
    LHASH_NODE **rn;
    char *ret;
    lh->error = 0;
    rn = getrn(lh, data, &hash);
    if ((*rn) == 0) {
        lh->num_retrieve_miss++;
        return (void *)0;
    } else {
        ret = (*rn)->data;
        lh->num_retrieve++;
    }
    return ret;
}
