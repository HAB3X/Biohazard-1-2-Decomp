// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BB7FF0.c */
/* netdnas: registers a copy of an ASN.1 object in the added-object table, once under each key it can be looked up by
   (data, short name, long name, number). Returns its number, or 0. RCOM 1.1.0, the crypto library under the overlay's
   SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7FF0.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - look-up table (hash table): a table that finds an entry fast through a number worked out from the entry (its
     look-up number).
   - @bug: a mistake in the original code, kept because the game has it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define D_00757B70 f2_D_00743970
#define func_006E61C0 func_006D58F8
#define func_006E7EA0 func_006D75D8
#define func_006F09F0 func_006E0128
#define func_006F0A40 func_006E0178
#define func_006E89B8 func_006D80F0
#endif

#include "ssl/netdnas_sslc.h"

typedef struct added_obj_st {
    int type;         /* 0x00: which key: 0 data, 1 short name, 2 long name, 3 number */
    ASN1_OBJECT *obj; /* 0x04 */
} ADDED_OBJ;          /* 0x08 */

extern LHASH *D_00757B70;                          /* the added-object table */
extern int func_006E7EA0();                        /* likely init_added */
extern ASN1_OBJECT *func_006E89B8(ASN1_OBJECT *o); /* likely OBJ_dup */

/* @bug: when copying the name record fails (func_006E89B8, the copy function), the error path frees the four table
   entries before any of them has been set, so it may free whatever happens to be in that memory. */
/* Adds a new name (an identifier such as "sha1", with its number and packed form) to the library's table of added
   names, so it can be found four ways: by number, by short name, by long name and by its packed form. It copies the
   name record, makes one table entry for each way that has a value, and replaces any older entry. The copy's marks
   (0x01, 0x04, 0x08: parts the library made and must free later) are cleared, so the table keeps them for good.
   Out: the name's number, or 0 on failure.
   Likely library name: OBJ_add_object (SSLeay's obj_dat.c function, the same error path included).
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB7FF0.c func_00BB7FF0
int func_006E7FE0(ASN1_OBJECT *obj) {
    ASN1_OBJECT *o;
    ADDED_OBJ *ao[4];
    ADDED_OBJ *aop;
    int i;
    if (D_00757B70 == NULL) {
        if (!func_006E7EA0()) {
            return 0;
        }
    }
    if ((o = func_006E89B8(obj)) == NULL) {
        goto err;
    }
    ao[0] = NULL;
    ao[1] = NULL;
    ao[2] = NULL;
    ao[3] = NULL;
    ao[3] = (ADDED_OBJ *)func_006F09F0(sizeof(ADDED_OBJ));
    if ((o->length != 0) && (obj->data != NULL)) {
        ao[0] = (ADDED_OBJ *)func_006F09F0(sizeof(ADDED_OBJ));
    }
    if (o->sn != NULL) {
        ao[1] = (ADDED_OBJ *)func_006F09F0(sizeof(ADDED_OBJ));
    }
    if (o->ln != NULL) {
        ao[2] = (ADDED_OBJ *)func_006F09F0(sizeof(ADDED_OBJ));
    }
    for (i = 0; i <= 3; i++) {
        if (ao[i] != NULL) {
            ao[i]->type = i;
            ao[i]->obj = o;
            aop = (ADDED_OBJ *)func_006E61C0(D_00757B70, (char *)ao[i]);
            if (aop != NULL) {
                func_006F0A40(aop);
            }
        }
    }

    o->flags &= ~((0x01 | 0x04) | 0x08);
    return o->nid;
err:
    for (i = 0; i <= 3; i++) {
        if (ao[i] != NULL) {
            func_006F0A40((char *)ao[i]);
        }
    }

    if (o != NULL) {
        func_006F0A40(o);
    }
    return 0;
}
