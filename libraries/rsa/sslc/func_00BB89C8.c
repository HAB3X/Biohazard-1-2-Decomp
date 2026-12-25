// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB89C8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   OBJ_dup: a heap copy of a dynamic object with its names and encoding; a static object is returned as it is.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB89C8.c.
   Words: object number (NID): SSL-C's own number for one standard name, such as an algorithm or a certificate field;
   error report a/b/c: a note kept in a list for a developer (no player sees it); a is the library part, b the function,
   c the fault, and a fault of 2048 or more is one passed up from another part (2048 plus that part's number). Other
   words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
size_t strlen_call(const char *) __asm__("strlen");

extern void *memcpy(void *, const void *, size_t);

extern size_t strlen_call(const char *);

extern ASN1_OBJECT *ASN1_OBJECT_new(void);

/* Makes a full copy of a method-name record; a built-in one is given back as it is. Out: the copy, or nothing with
   an error noted.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by ASN1_OBJECT_create, OBJ_add_object
   and 1 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB89C8.c func_00BB89C8
ASN1_OBJECT *OBJ_dup(ASN1_OBJECT *o) {
    ASN1_OBJECT *r;
    int i;
    if (o == ((void *)0)) {
        return (void *)0;
    }
    /* A record not made in memory (flag 0x01 clear) is a built-in one: it is given back as it is. */
    if (!(o->flags & 0x01)) {
        return o;
    }
    /* Make a new record and copy in the packed form, the number and both names. */
    r = (ASN1_OBJECT *)ASN1_OBJECT_new();
    if (r == ((void *)0)) {
        /* Error report 8/101/2061 (object names): the packed data (ASN.1) code it called failed. */
        ERR_put_error(8, 101, 2061, (void *)0, 0);
        return (void *)0;
    }
    r->data = (unsigned char *)R_malloc(o->length);
    if (r->data == ((void *)0)) {
        goto err;
    }
    memcpy(r->data, o->data, o->length);
    r->length = o->length;
    r->nid = o->nid;
    r->ln = (r->sn = (void *)0);
    if (o->ln != ((void *)0)) {
        i = strlen_call(o->ln) + 1;
        r->ln = (char *)R_malloc(i);
        if (r->ln == ((void *)0)) {
            goto err;
        }
        memcpy(r->ln, o->ln, i);
    }
    if (o->sn != ((void *)0)) {
        i = strlen_call(o->sn) + 1;
        r->sn = (char *)R_malloc(i);
        if (r->sn == ((void *)0)) {
            goto err;
        }
        memcpy(r->sn, o->sn, i);
    }
    /* Mark the copy and its texts as made in memory (0x01, 0x04, 0x08), so freeing it frees them too. */
    r->flags = o->flags | ((0x01 | 0x04) | 0x08);
    return r;
/* Out of memory: free what was got (the short name is not freed here). */
err:
    /* Error report 8/101/33 (object names): out of memory. */
    ERR_put_error(8, 101, 1 | 32, (void *)0, 0);

    if (r != ((void *)0)) {
        if (r->ln != ((void *)0)) {
            R_free((char *)r->ln);
        }
        if (r->data != ((void *)0)) {
            R_free((char *)r->data);
        }
        R_free((char *)r);
    }
    return (void *)0;
}
