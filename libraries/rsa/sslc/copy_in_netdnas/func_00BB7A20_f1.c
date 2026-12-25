// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US ONLY | libraries > rsa > sslc > copy in netdnas > func_00BB7A20_f1.c */
/* netdnas (File 1): adds a name and its data to the object name table, calling the type's release routine on an entry
   it replaces. Returns 1, or 0 when it cannot. RCOM 1.1.0, the crypto library under the overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7A20.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - bit: one binary digit, 0 or 1; 8 bits make a byte.
   - look-up table (hash table): a table that finds an entry fast through a number worked out from the entry (its
     look-up number).
   - @bug: a mistake in the original code, kept because the game has it.
   Longer explanations: libraries/README.md.
   Games: File 1 only. Versions: Japanese; the USA release also has it. */
#include "ssl/netdnas_sslc.h"
#include "http/object_names.h"

extern LHASH *D_00756690; /* the name table */
extern STACK *D_007566A0; /* each type's release routine, by type */
extern int func_006E7678(); /* likely OBJ_NAME_init */

/* @bug: when the table cannot take the new entry (no memory), the entry is never freed: a small memory leak. */
/* Adds a name to the library's table of names (method names and their second names; the 0x8000 mark in `type` makes
   it a second name). An older entry of the same name and kind is replaced: the release function the library keeps for
   that kind (if any) is called on the old entry's data, then the old entry is freed. Out: 1, or 0 on failure.
   Likely library name: OBJ_NAME_add (SSLeay's o_names.c function, step for step).
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: File 1 only.
   Versions: Japanese; the USA release also has it. */
// src: PES6 src/overlays/https/func_00BB7A20.c func_00BB7A20
int func_006E7A10(char *name, int type, char *data) {
    void (*f)();
    OBJ_NAME *onp;
    OBJ_NAME *ret;
    int alias;
    if ((D_00756690 == 0) && (!func_006E7678())) {
        return 0;
    }
    alias = type & 0x8000;
    type &= ~0x8000;
    onp = (OBJ_NAME *)func_006F09F0(sizeof(OBJ_NAME));
    if (onp == 0) {
        return 0;
    }
    onp->name = name;
    onp->alias = alias;
    onp->type = type;
    onp->data = data;
    ret = (OBJ_NAME *)func_006E61C0(D_00756690, (char *)onp);
    if (ret != 0) {
        if ((D_007566A0 != 0) && (D_007566A0->num > ret->type)) {
            f = (void (*)())D_007566A0->data[ret->type];
            f(ret->name, ret->type, ret->data);
        }
        func_006F0A40(ret);
    } else {
        if (D_00756690->error) {
            return 0;
        }
    }
    return 1;
}
