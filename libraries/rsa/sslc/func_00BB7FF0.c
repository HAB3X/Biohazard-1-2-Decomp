// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB7FF0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7FF0.c.
   Words: LHASH: SSL-C's hash table, which grows and shrinks as entries come and go; object number (NID): SSL-C's own
   number for one standard name, such as an algorithm or a certificate field. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

typedef struct lhash_st LHASH;

extern char *lh_insert(LHASH *lh, char *data);

extern ASN1_OBJECT *OBJ_dup(ASN1_OBJECT *o);

typedef struct added_obj_st {
    int type;
    ASN1_OBJECT *obj;
} ADDED_OBJ;

extern LHASH *added;

extern int init_added();

/* Adds a new method name to the library's table of names, so it can be found by number, by short name, by long name
   and by its packed form. Out: the name's number, or 0 on failure.
   @bug: when OBJ_dup fails, the error path frees the four entries of ao before any has been set (as SSLeay's
   obj_dat.c does).
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by OBJ_create.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB7FF0.c func_00BB7FF0
int OBJ_add_object(ASN1_OBJECT *obj) {
    ASN1_OBJECT *o;
    ADDED_OBJ *ao[4];
    ADDED_OBJ *aop;
    int i;
    /* Make the table of added names on first use. */
    if (added == ((void *)0)) {
        if (!init_added()) {
            return 0;
        }
    }
    /* Keep a copy of the name record of our own. */
    if ((o = OBJ_dup(obj)) == ((void *)0)) {
        goto err;
    }
    /* One table entry per way of finding it: by its packed form (0, when it has one), by short name (1), by long name
       (2) and by number (3, always). */
    ao[0] = (void *)0;
    ao[1] = (void *)0;
    ao[2] = (void *)0;
    ao[3] = (void *)0;
    ao[3] = (ADDED_OBJ *)R_malloc(sizeof(ADDED_OBJ));
    if ((o->length != 0) && (obj->data != ((void *)0))) {
        ao[0] = (ADDED_OBJ *)R_malloc(sizeof(ADDED_OBJ));
    }
    if (o->sn != ((void *)0)) {
        ao[1] = (ADDED_OBJ *)R_malloc(sizeof(ADDED_OBJ));
    }
    if (o->ln != ((void *)0)) {
        ao[2] = (ADDED_OBJ *)R_malloc(sizeof(ADDED_OBJ));
    }
    /* File each entry; one that replaces an older entry frees the old one. */
    for (i = 0; i <= 3; i++) {
        if (ao[i] != ((void *)0)) {
            ao[i]->type = i;
            ao[i]->obj = o;
            aop = (ADDED_OBJ *)lh_insert(added, (char *)ao[i]);
            if (aop != ((void *)0)) {
                R_free((char *)aop);
            }
        }
    }

    /* Clear the three "made in memory" flags so the record and its texts are never freed, and give its number. */
    o->flags &= ~((0x01 | 0x04) | 0x08);
    return o->nid;
/* On a failure, free whatever was got. */
err:
    for (i = 0; i <= 3; i++) {
        if (ao[i] != ((void *)0)) {
            R_free((char *)ao[i]);
        }
    }

    if (o != ((void *)0)) {
        R_free((char *)o);
    }
    return 0;
}
