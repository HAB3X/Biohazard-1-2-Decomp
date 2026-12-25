// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB7A20.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7A20.c.
   Words: stack (sk_): SSL-C's growable list of pointers; LHASH: SSL-C's hash table, which grows and shrinks as entries
   come and go; object number (NID): SSL-C's own number for one standard name, such as an algorithm or a certificate
   field. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"
#include "http/object_names.h"

extern char *lh_insert(LHASH *lh, char *data);

extern LHASH *D_00716FC0;

extern STACK *D_00716FD0;

extern int OBJ_NAME_init();

/* Adds a name to the table of named methods, replacing an older entry of the same name and kind. Out: 1, or 0 on
   failure.
   @bug: when lh_insert fails, the new entry is not freed.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by EVP_OBJ_cleanup.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB7A20.c func_00BB7A20
int OBJ_NAME_add(char *name, int type, char *data) {
    void (*f)();
    OBJ_NAME *onp;
    OBJ_NAME *ret;
    int alias;
    /* Make the table of names on first use (D_00716FC0); without it, fail. */
    if ((D_00716FC0 == 0) && (!OBJ_NAME_init())) {
        return 0;
    }
    /* Bit 0x8000 of the kind marks the entry as a nickname (its data is the real name); the other bits are the kind. */
    alias = type & 0x8000;
    type &= ~0x8000;
    /* Make the new entry and put it in the table. */
    onp = (OBJ_NAME *)R_malloc(sizeof(OBJ_NAME));
    if (onp == 0) {
        return 0;
    }
    onp->name = name;
    onp->alias = alias;
    onp->type = type;
    onp->data = data;
    ret = (OBJ_NAME *)lh_insert(D_00716FC0, (char *)onp);
    /* It replaced an older entry of the same name and kind: let that kind's free function deal with the old entry's
       data, then free the old entry. When nothing was replaced, a table error (no memory) is a failure. */
    if (ret != 0) {
        if ((D_00716FD0 != 0) && (D_00716FD0->num > ret->type)) {
            f = (void (*)())D_00716FD0->data[ret->type];
            f(ret->name, ret->type, ret->data);
        }
        R_free((char *)((char *)ret));
    } else {
        if (D_00716FC0->error) {
            return 0;
        }
    }
    return 1;
}
