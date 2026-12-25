// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD9B10.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   sk_insert: inserts a pointer at a position (outside the stack: at the end), doubling the array when full.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9B10.c.
   Words: stack (sk_): SSL-C's growable list of pointers. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/stack.h"

typedef unsigned int size_t;

extern void *R_realloc(void *__r, size_t __size, size_t oldBytes);

/* Puts an entry into a list at a given place, doubling the list's room when it is full. Out: the list's new length,
   or 0 when memory runs out.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by X509v3_add_ext and
   X509_NAME_add_entry.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD9B10.c func_00BD9B10
int sk_insert(STACK *st, char *data, int loc) {
    char **s;
    /* Full: double the room (no memory: 0). */
    if (st->num_alloc <= (st->num + 1)) {
        s = (char **)R_realloc(st->data, sizeof(*s) * st->num_alloc * 2, sizeof(*s) * st->num_alloc);
        if (s == ((void *)0)) {
            return 0;
        }
        st->data = s;
        st->num_alloc *= 2;
    }
    /* A place past the end (or below 0) adds at the end; otherwise move the entries from that place on up one and put
       it there. */
    if ((loc >= ((int)st->num)) || (loc < 0)) {
        st->data[st->num] = data;
    } else {
        int i;
        char **f;
        char **t;
        f = st->data - 1;
        t = st->data;
        for (i = st->num; i > loc; i--) {
            t[i] = f[i];
        }

        st->data[loc] = data;
    }
    /* One more entry; the list is no longer sorted. The answer is the new count. */
    st->num++;
    st->sorted = 0;
    return st->num;
}
