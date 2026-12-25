// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BB7948.c */
/* netdnas: looks a name up in the object name table, following up to ten aliases unless the caller asks for the alias
   entry itself (bit 0x8000 of type). RCOM 1.1.0, the crypto library under the overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7948.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - bit: one binary digit, 0 or 1; 8 bits make a byte.
   - look-up table (hash table): a table that finds an entry fast through a number worked out from the entry (its
     look-up number).
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006E6368 func_006D5AA0
#define func_006E7678 func_006D6DB0
#define D_00756690 f2_D_00742490
#endif

#include "http/object_names.h"

extern LHASH *D_00756690;                           /* the name table */
extern char *func_006E6368(LHASH *lh, char *data);  /* likely lh_retrieve */
extern int func_006E7678();                         /* likely OBJ_NAME_init */

/* Looks a name up in the library's table of names (method names and their other names). An entry can be a second
   name for another one; the search follows such entries to the real one, giving up after 10 steps. A caller that sets
   the 0x8000 mark in `type` wants the second-name entry itself, not followed. Out: the entry's data, or 0 when there is
   none.
   Likely library name: OBJ_NAME_get (SSLeay's o_names.c function, with the same 0x8000 mark and 10-step limit).
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB7948.c func_00BB7948
char *func_006E7938(char *name, int type) {
    OBJ_NAME on;
    OBJ_NAME *ret;
    int num = 0;
    int alias;
    if (name == 0) {
        return 0;
    }
    if ((D_00756690 == 0) && (!func_006E7678())) {
        return 0;
    }
    alias = type & 0x8000;
    type &= ~0x8000;
    on.name = name;
    on.type = type;
    for (;;) {
        ret = (OBJ_NAME *)func_006E6368(D_00756690, (char *)(&on));
        if (ret == 0) {
            return 0;
        }
        if (ret->alias && (!alias)) {
            if ((++num) > 10) {
                return 0;
            }
            on.name = ret->data;
        } else {
            return ret->data;
        }
    }
}
