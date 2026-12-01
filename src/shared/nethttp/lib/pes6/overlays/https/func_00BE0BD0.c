// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE0BD0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9F690 ASN1_STRING_free
#define func_00B9FFD8 X509_NAME_free
#define func_00BC0A88 R_free
#define func_00BDA010 sk_pop_free
#define func_00BE0280 X509_ALGOR_free
#define func_00BE0BD0 X509_CINF_free
#define func_00BE20F0 X509_EXTENSION_free
#define func_00BE2470 X509_PUBKEY_free
#define func_00BE2E70 X509_VAL_free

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
typedef struct x509_cinf_st {
    ASN1_STRING *version;
    ASN1_STRING *serialNumber;
    X509_ALGOR *signature;
    X509_NAME *issuer;
    X509_VAL *validity;
    X509_NAME *subject;
    X509_PUBKEY *key;
    ASN1_STRING *issuerUID;
    ASN1_STRING *subjectUID;
    STACK *extensions;
} X509_CINF;
extern void func_00BE0280(X509_ALGOR *a);
extern void func_00BE2E70(X509_VAL *a);
extern void func_00BE2470(X509_PUBKEY *a);
extern void func_00BE20F0(X509_EXTENSION *a);
extern void func_00B9FFD8(X509_NAME *a);


// src: PES6 src/overlays/https/func_00BE0BD0.c func_00BE0BD0
void func_00BE0BD0(X509_CINF *a) {
    if (a == 0)
        return;
    func_00B9F690((ASN1_STRING *)a->version);
    func_00B9F690((ASN1_STRING *)a->serialNumber);
    func_00BE0280(a->signature);
    func_00B9FFD8(a->issuer);
    func_00BE2E70(a->validity);
    func_00B9FFD8(a->subject);
    func_00BE2470(a->key);
    func_00B9F690((ASN1_STRING *)a->issuerUID);
    func_00B9F690((ASN1_STRING *)a->subjectUID);
    func_00BDA010(a->extensions, func_00BE20F0);
    func_00BC0A88((char *)((char *)a));
}
