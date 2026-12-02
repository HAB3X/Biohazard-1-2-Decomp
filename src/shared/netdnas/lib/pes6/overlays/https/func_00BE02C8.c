// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE02C8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define func_00B9CB28 func_006CD698
#define func_00B9DB88 func_006CE6F8
#define func_00B9F1A0 func_006CFB38
#define func_00B9F348 func_006CFCE0
#define func_00B9FA40 func_006D03D8
#define func_00BA0140 func_006D0AD8
#define func_00BDFF50 func_0070EE08
#define func_00BE1D18 D_00710BD0
#define func_00BE2158 func_00711010
#define func_00BE2B70 func_00711A28

#include "pes6/https/ssleay_091b_types.h"

extern int func_00B9CB28(ASN1_STRING *a, unsigned char **pp);
extern int func_00B9DB88(ASN1_STRING *a, unsigned char **pp);
extern int func_00BA0140(STACK *a, unsigned char **pp, int (*func)(), int ex_tag, int ex_class);
extern void func_00B9F1A0(unsigned char **pp, int constructed, int length, int tag, int xclass);
extern int func_00B9F348(int constructed, int length, int tag);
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
extern int func_00BDFF50(X509_ALGOR *a, unsigned char **pp);
extern int func_00BE2B70(X509_VAL *a, unsigned char **pp);
extern int func_00BE2158(X509_PUBKEY *a, unsigned char **pp);
extern int func_00BE1D18(X509_EXTENSION *a, unsigned char **pp);
extern int func_00B9FA40(X509_NAME *a, unsigned char **pp);


// src: PES6 src/overlays/https/func_00BE02C8.c func_00BE02C8
int func_0070F180(X509_CINF *a, unsigned char **pp) {
    int v1 = 0;
    int v2 = 0;
    int r = 0;
    int ret = 0;
    unsigned char *p;
    if (a == 0)
        return 0;
    if (a->version != 0) {
        v1 = func_00B9DB88(a->version, (void *)0);
        ret += func_00B9F348(1, v1, 0);
    };
    ret += func_00B9DB88(a->serialNumber, (void *)0);
    ret += func_00BDFF50(a->signature, (void *)0);
    ret += func_00B9FA40(a->issuer, (void *)0);
    ret += func_00BE2B70(a->validity, (void *)0);
    ret += func_00B9FA40(a->subject, (void *)0);
    ret += func_00BE2158(a->key, (void *)0);
    if (a->issuerUID != 0)
        ret += func_00B9CB28(a->issuerUID, (void *)0);
    if (a->subjectUID != 0)
        ret += func_00B9CB28(a->subjectUID, (void *)0);
    if ((a->extensions != 0) && (a->extensions->num != 0)) {
        v2 = func_00BA0140(a->extensions, (void *)0, func_00BE1D18, 16, 0x00);
        ret += func_00B9F348(1, v2, 3);
    };
    r = func_00B9F348(1, ret, 16);
    if (pp == 0)
        return r;
    p = *pp;
    func_00B9F1A0(&p, 1, ret, 16, 0x00);
    if (a->version != 0) {
        func_00B9F1A0(&p, 1, v1, 0, 0x80);
        func_00B9DB88(a->version, &p);
    };
    func_00B9DB88(a->serialNumber, &p);
    func_00BDFF50(a->signature, &p);
    func_00B9FA40(a->issuer, &p);
    func_00BE2B70(a->validity, &p);
    func_00B9FA40(a->subject, &p);
    func_00BE2158(a->key, &p);
    if (a->issuerUID != 0) {
        unsigned char *q = p;
        func_00B9CB28(a->issuerUID, &p);
        *q = (0x80 | 1) | ((*q) & 0x20);
    };
    if (a->subjectUID != 0) {
        unsigned char *q = p;
        func_00B9CB28(a->subjectUID, &p);
        *q = (0x80 | 2) | ((*q) & 0x20);
    };
    if ((a->extensions != 0) && (a->extensions->num != 0)) {
        func_00B9F1A0(&p, 1, v2, 3, 0x80);
        func_00BA0140(a->extensions, &p, func_00BE1D18, 16, 0x00);
    };
    *pp = p;
    return r;
}
