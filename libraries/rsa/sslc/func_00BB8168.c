// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB8168.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   OBJ_nid2obj: the object for a numeric identifier, from the built-in table or the added ones.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB8168.c.
   Words: LHASH: SSL-C's hash table, which grows and shrinks as entries come and go; object number (NID): SSL-C's own
   number for one standard name, such as an algorithm or a certificate field; error report a/b/c: a note kept in a list
   for a developer (no player sees it); a is the library part, b the function, c the fault, and a fault of 2048 or more
   is one passed up from another part (2048 plus that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/asn1.h"

typedef struct lhash_st LHASH;

extern char *lh_retrieve(LHASH *lh, char *data);

extern ASN1_OBJECT D_00717258[140];

typedef struct added_obj_st {
    int type;
    ASN1_OBJECT *obj;
} ADDED_OBJ;

extern LHASH *added;

/* Finds a method-name record by its number: in the built-in table first, then among the added names. Out: the
   record, or 0 with an error noted.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by rsa_sign_cb, X509v3_get_ext_by_NID
   and 7 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB8168.c func_00BB8168
ASN1_OBJECT *OBJ_nid2obj(int n) {
    ADDED_OBJ ad;
    ADDED_OBJ *adp;
    ASN1_OBJECT ob;
    /* Numbers 0 to 139 are in the built-in table (D_00717258). A place other than 0 that holds number 0 is a hole: no
       name has that number. */
    if ((n >= 0) && (n < 140)) {
        if ((n != 0) && (D_00717258[n].nid == 0)) {
            /* Error report 8/103/101 (object names): no name has that number. */
            ERR_put_error(8, 103, 101, 0, 0);
            return 0;
        }
        return (ASN1_OBJECT *)(&D_00717258[n]);
    } else if (added == 0) {
        /* Higher numbers are names added later: look the number up in the added names (entry kind 3 is "by number"). */
        return 0;
    } else {
        ad.type = 3;
        ad.obj = &ob;
        ob.nid = n;
        adp = (ADDED_OBJ *)lh_retrieve(added, (char *)(&ad));
        if (adp != 0) {
            return adp->obj;
        } else {
            /* Error report 8/103/101 (object names): no name has that number. */
            ERR_put_error(8, 103, 101, 0, 0);
            return 0;
        }
    }
}
