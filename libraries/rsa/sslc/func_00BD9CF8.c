// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD9CF8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   sk_find: the index of an item: by identity without a comparison, else by binary search of the sorted stack.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9CF8.c.
   Words: stack (sk_): SSL-C's growable list of pointers. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern void *Libc_Bsearch(const void *__key, const void *__base, size_t __nmemb, size_t __size,
                          int (*_compar)(const void *, const void *));
extern void qsort(void *__base, size_t __nmemb, size_t __size, int (*_compar)(const void *, const void *));

/* Finds an entry in a list: by plain search when the list has no comparing function, otherwise by sorting the list
   and halving the range, then stepping back to the first of equal entries. Out: its place, or -1.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by find_by_nid.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD9CF8.c func_00BD9CF8
int sk_find(STACK *st, char *data) {
    char **r;
    int i;
    int (*comp_func)();
    /* A list with no compare function is searched one by one for the same pointer. */
    if (st->comp == 0) {
        for (i = 0; i < st->num; i++) {
            if (st->data[i] == data) {
                return i;
            }
        }

        return -1;
    }
    /* Otherwise sort it once (it stays marked sorted until changed) and search by halving. */
    comp_func = (int (*)())st->comp;
    if (!st->sorted) {
        qsort((char *)st->data, st->num, sizeof(char *), (int (*)(const void *, const void *))comp_func);
        st->sorted = 1;
    }
    if (data == 0) {
        return -1;
    }
    r = (char **)Libc_Bsearch(&data, (char *)st->data, st->num, sizeof(char *),
                              (int (*)(const void *, const void *))comp_func);
    if (r == 0) {
        return -1;
    }
    /* Several entries may compare equal: step back to the first of them. */
    i = (int)(r - st->data);
    for (; i > 0; i--) {
        if ((*st->comp)(&st->data[i - 1], &data) < 0) {
            break;
        }
    }

    return i;
}
