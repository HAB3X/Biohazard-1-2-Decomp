// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB8220.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   OBJ_nid2sn: the short name for a numeric identifier.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB8220.c.
   The words these comments use are explained in libraries/README.md.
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

/* Finds a method's short name by its number. Out: the name, or 0 with an error noted.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB8220.c func_00BB8220
char *OBJ_nid2sn(int n) {
    ADDED_OBJ ad;
    ADDED_OBJ *adp;
    ASN1_OBJECT ob;
    if ((n >= 0) && (n < 140)) {
        if ((n != 0) && (D_00717258[n].nid == 0)) {
            ERR_put_error(8, 104, 101, 0, 0);
            return 0;
        }
        return D_00717258[n].sn;
    } else if (added == 0) {
        return 0;
    } else {
        ad.type = 3;
        ad.obj = &ob;
        ob.nid = n;
        adp = (ADDED_OBJ *)lh_retrieve(added, (char *)(&ad));
        if (adp != 0) {
            return adp->obj->sn;
        } else {
            ERR_put_error(8, 104, 101, 0, 0);
            return 0;
        }
    }
}
