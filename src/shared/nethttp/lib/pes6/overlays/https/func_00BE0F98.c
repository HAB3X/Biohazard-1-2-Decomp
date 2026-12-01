// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE0F98.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_001C6158 qsort
#define func_00B9DB88 i2d_ASN1_INTEGER
#define func_00B9DF70 ASN1_INTEGER_get
#define func_00B9EBC8 i2d_ASN1_UTCTIME
#define func_00B9F1A0 ASN1_put_object
#define func_00B9F348 ASN1_object_size
#define func_00B9FA40 i2d_X509_NAME
#define func_00BA0140 i2d_ASN1_SET
#define func_00BDFF50 i2d_X509_ALGOR
#define func_00BE0C60 i2d_X509_REVOKED
#define func_00BE0F98 i2d_X509_CRL_INFO
#define func_00BE1D00 X509_REVOKED_seq_cmp
#define func_00BE1D18 i2d_X509_EXTENSION

#include "pes6/https/ssleay_091b_types.h"

extern void func_001C6158(void *__base, size_t __nmemb, size_t __size,
                          int (*_compar)(const void *, const void *));
extern int func_00B9DB88(ASN1_STRING *a, unsigned char **pp);
extern int func_00B9EBC8(ASN1_STRING *a, unsigned char **pp);
extern int func_00BA0140(STACK *a, unsigned char **pp, int (*func)(), int ex_tag, int ex_class);
extern long func_00B9DF70(ASN1_STRING *a);
extern void func_00B9F1A0(unsigned char **pp, int constructed, int length, int tag, int xclass);
extern int func_00B9F348(int constructed, int length, int tag);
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
extern int func_00BDFF50(X509_ALGOR *a, unsigned char **pp);
extern int func_00BE1D18(X509_EXTENSION *a, unsigned char **pp);
extern int func_00B9FA40(X509_NAME *a, unsigned char **pp);
extern int func_00BE0C60(X509_REVOKED *a, unsigned char **pp);
extern int func_00BE1D00(X509_REVOKED **a, X509_REVOKED **b);


// src: PES6 src/overlays/https/func_00BE0F98.c func_00BE0F98
int func_00BE0F98(X509_CRL_INFO *a, unsigned char **pp) {
    int v1 = 0;
    long l = 0;
    int r = 0;
    int ret = 0;
    unsigned char *p;
    if (a == 0)
        return 0;
    if (a->revoked->num != 0)
        func_001C6158((char *)a->revoked->data, a->revoked->num, sizeof(X509_REVOKED *),
                      (int (*)(const void *, const void *))func_00BE1D00);
    if ((a->version != 0) && ((l = func_00B9DF70(a->version)) != 0)) {
        ret += func_00B9DB88(a->version, (void *)0);
    }
    ret += func_00BDFF50(a->sig_alg, (void *)0);
    ret += func_00B9FA40(a->issuer, (void *)0);
    ret += func_00B9EBC8(a->lastUpdate, (void *)0);
    if (a->nextUpdate != 0) {
        ret += func_00B9EBC8(a->nextUpdate, (void *)0);
    }
    if ((a->revoked != 0) && (a->revoked->num != 0))
        ret += func_00BA0140(a->revoked, (void *)0, func_00BE0C60, 16, 0x00);
    if ((a->extensions != 0) && (a->extensions->num != 0)) {
        v1 = func_00BA0140(a->extensions, (void *)0, func_00BE1D18, 16, 0x00);
        ret += func_00B9F348(1, v1, 0);
    };
    r = func_00B9F348(1, ret, 16);
    if (pp == 0)
        return r;
    p = *pp;
    func_00B9F1A0(&p, 1, ret, 16, 0x00);
    if ((a->version != 0) && (l != 0)) {
        func_00B9DB88(a->version, &p);
    }
    func_00BDFF50(a->sig_alg, &p);
    func_00B9FA40(a->issuer, &p);
    func_00B9EBC8(a->lastUpdate, &p);
    if (a->nextUpdate != 0) {
        func_00B9EBC8(a->nextUpdate, &p);
    }
    if ((a->revoked != 0) && (a->revoked->num != 0))
        func_00BA0140(a->revoked, &p, func_00BE0C60, 16, 0x00);
    if ((a->extensions != 0) && (a->extensions->num != 0)) {
        func_00B9F1A0(&p, 1, v1, 0, 0x80);
        func_00BA0140(a->extensions, &p, func_00BE1D18, 16, 0x00);
    };
    *pp = p;
    return r;
}
