// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_NAME_get_text_by_NID.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDF6B8.c. */

#include "pes6/https/ssleay_091b_types.h"

extern ASN1_OBJECT *OBJ_nid2obj(int n);

typedef struct X509_name_st {
    STACK *entries;
    int modified;
    BUF_MEM *bytes;
    unsigned long hash;
} X509_NAME;

extern int X509_NAME_get_text_by_OBJ(X509_NAME *name, ASN1_OBJECT *obj, char *buf, int len);

// src: PES6 src/overlays/https/func_00BDF6B8.c func_00BDF6B8
int X509_NAME_get_text_by_NID(X509_NAME *name, int nid, char *buf, int len) {
    ASN1_OBJECT *obj;
    obj = OBJ_nid2obj(nid);
    if (obj == 0) {
        return -1;
    }
    return X509_NAME_get_text_by_OBJ(name, obj, buf, len);
}
