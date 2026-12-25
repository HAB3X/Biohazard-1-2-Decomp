// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB8570.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   OBJ_bsearch: binary search with the caller's comparison.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB8570.c.
   Words: object number (NID): SSL-C's own number for one standard name, such as an algorithm or a certificate field.
   Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* Finds an entry in a sorted table by halving the range each time, with the caller's comparing function. Out: the
   entry, or nothing.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by OBJ_obj2nid, OBJ_ln2nid and 1
   more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB8570.c func_00BB8570
char *OBJ_bsearch(char *key, char *base, int num, int size, int (*cmp)()) {
    int l;
    int h;
    int i;
    int c;
    char *p;
    if (num == 0) {
        return (void *)0;
    }
    /* Keep the range still to search (l up to h). Look at the middle entry: when the key comes before it, keep the
       lower half; after it, the upper half; equal, it is found. */
    l = 0;
    h = num;
    while (l < h) {
        i = (l + h) / 2;
        p = &base[i * size];
        c = (*cmp)(key, p);
        if (c < 0) {
            h = i;
        } else if (c > 0) {
            l = i + 1;
        } else {
            return p;
        }
    }

    /* The range is empty: not found. */
    return (void *)0;
}
