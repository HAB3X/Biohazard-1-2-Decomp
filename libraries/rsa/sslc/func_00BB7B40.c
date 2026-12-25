// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB7B40.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   OBJ_NAME_remove: removes a name and runs its type's free function on it.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7B40.c.
   Words: stack (sk_): SSL-C's growable list of pointers; LHASH: SSL-C's hash table, which grows and shrinks as entries
   come and go; object number (NID): SSL-C's own number for one standard name, such as an algorithm or a certificate
   field. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"
#include "http/object_names.h"

extern char *lh_delete(LHASH *lh, char *data);

extern LHASH *D_00716FC0;

extern STACK *D_00716FD0;

/* Takes a name out of the table of named methods and frees it. Out: 1, or 0 when it was not there.
   @bug: a type registered without a free function has a null slot, which is called. SSLeay does the same.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by names_lh_free and EVP_OBJ_cleanup.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB7B40.c func_00BB7B40
int OBJ_NAME_remove(char *name, int type) {
    OBJ_NAME on;
    OBJ_NAME *ret;
    void (*f)();
    if (D_00716FC0 == 0) {
        return 0;
    }
    type &= ~0x8000;
    on.name = name;
    on.type = type;
    ret = (OBJ_NAME *)lh_delete(D_00716FC0, (char *)(&on));
    if (ret != 0) {
        if ((D_00716FD0 != 0) && (D_00716FD0->num > type)) {
            f = (void (*)())D_00716FD0->data[type];
            f(ret->name, ret->type, ret->data);
        }
        R_free((char *)((char *)ret));
        return 1;
    } else {
        return 0;
    }
}
