// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB8570.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   OBJ_bsearch: binary search with the caller's comparison.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB8570.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* Finds an entry in a sorted table by halving the range each time, with the caller's comparing function. Out: the
   entry, or nothing.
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

    return (void *)0;
}
