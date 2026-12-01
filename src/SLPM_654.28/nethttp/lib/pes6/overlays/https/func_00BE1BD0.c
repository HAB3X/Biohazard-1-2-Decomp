// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE1BD0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9F690 ASN1_STRING_free
#define func_00B9FFD8 X509_NAME_free
#define func_00BC0A88 R_free
#define func_00BDA010 sk_pop_free
#define func_00BE0280 X509_ALGOR_free
#define func_00BE1B78 X509_REVOKED_free
#define func_00BE1BD0 X509_CRL_INFO_free
#define func_00BE20F0 X509_EXTENSION_free

#include "pes6/https/ssleay_091b_types.h"

extern void func_00BC0A88(void *);
extern void func_00BDA010(STACK *st, void (*func)());
extern void func_00B9F690(ASN1_STRING *a);
typedef struct X509_name_st {
    STACK *entries;
    int modified;
    BUF_MEM *bytes;
    unsigned long hash;
} X509_NAME;
typedef struct X509_crl_info_st {
    ASN1_STRING *version;
    X509_ALGOR *sig_alg;
    X509_NAME *issuer;
    ASN1_STRING *lastUpdate;
    ASN1_STRING *nextUpdate;
    STACK *revoked;
    STACK *extensions;
} X509_CRL_INFO;
extern void func_00BE0280(X509_ALGOR *a);
extern void func_00BE20F0(X509_EXTENSION *a);
extern void func_00B9FFD8(X509_NAME *a);
extern void func_00BE1B78(X509_REVOKED *a);


// src: PES6 src/overlays/https/func_00BE1BD0.c func_00BE1BD0
void func_00BE1BD0(X509_CRL_INFO *a) {
    if (a == 0)
        return;
    func_00B9F690((ASN1_STRING *)a->version);
    func_00BE0280(a->sig_alg);
    func_00B9FFD8(a->issuer);
    func_00B9F690((ASN1_STRING *)a->lastUpdate);
    if (a->nextUpdate)
        func_00B9F690((ASN1_STRING *)a->nextUpdate);
    func_00BDA010(a->revoked, func_00BE1B78);
    func_00BDA010(a->extensions, func_00BE20F0);
    func_00BC0A88((char *)((char *)a));
}
