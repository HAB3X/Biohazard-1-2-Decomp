// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB76D0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   OBJ_NAME_new_index: registers a new name type with its hash, compare and free functions.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB76D0.c.
   Words: stack (sk_): SSL-C's growable list of pointers; LHASH: SSL-C's hash table, which grows and shrinks as entries
   come and go; object number (NID): SSL-C's own number for one standard name, such as an algorithm or a certificate
   field. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/object_names.h"

extern int strcmp(const char *, const char *);
extern unsigned long lh_strhash(char *c);
extern STACK *sk_new(int (*cmp)());
extern int sk_push(STACK *st, char *data);
extern int D_00716FC4;
extern STACK *names_cmp;
extern STACK *names_hash;
extern STACK *D_00716FD0;

/* Registers a new kind of name for the table of named methods, with its own look-up, comparing and freeing
   functions. Out: the kind's number, or 0 on failure.
   @bug: the defaults are pushed the wrong way round, strcmp as the hash and lh_strhash as the compare. SSLeay does
   the same.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Nothing in the game calls it; it came with
   the library.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB76D0.c func_00BB76D0
int OBJ_NAME_new_index(unsigned long (*hash_func)(), int (*cmp_func)(), void (*free_func)()) {
    int ret;
    int i;
    /* First call: make the three lists, one entry per kind of name: its hash function (names_hash), its compare
       function (names_cmp) and its free function (D_00716FD0). Without them, fail. */
    if (D_00716FD0 == ((void *)0)) {
        names_hash = sk_new((void *)0);
        names_cmp = sk_new((void *)0);
        D_00716FD0 = sk_new((void *)0);
    }
    if (((D_00716FD0 == ((void *)0)) || (names_hash == ((void *)0))) || (names_cmp == ((void *)0))) {
        return 0;
    }
    /* The new kind takes the next free number (D_00716FC4 counts the kinds). */
    ret = D_00716FC4;
    D_00716FC4++;
    /* Give every kind not yet in the lists the stock functions (the wrong way round: see the bug in the opening) and no
       free function. */
    for (i = D_00716FD0->num; i < D_00716FC4; i++) {
        sk_push(names_hash, (char *)strcmp);
        sk_push(names_cmp, (char *)lh_strhash);
        sk_push(D_00716FD0, (void *)0);
    }

    /* Put in the caller's own functions where given. */
    if (hash_func != ((void *)0)) {
        names_hash->data[ret] = (char *)hash_func;
    }
    if (cmp_func != ((void *)0)) {
        names_cmp->data[ret] = (char *)cmp_func;
    }
    if (free_func != ((void *)0)) {
        D_00716FD0->data[ret] = (char *)free_func;
    }
    return ret;
}
