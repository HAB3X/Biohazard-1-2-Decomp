// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE2EC8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9CB28 i2d_ASN1_BIT_STRING
#define func_00B9F1A0 ASN1_put_object
#define func_00B9F348 ASN1_object_size
#define func_00BDFF50 i2d_X509_ALGOR
#define func_00BE02C8 i2d_X509_CINF
#define func_00BE2EC8 i2d_X509

typedef struct x509_cinf_st X509_CINF;
typedef struct X509_algor_st X509_ALGOR;
typedef struct asn1_string_st ASN1_BIT_STRING;
typedef struct {
    int reserved00;
    X509_CINF *cert_info;
    X509_ALGOR *sig_alg;
    ASN1_BIT_STRING *signature;
} X509;
extern int func_00BE02C8(X509_CINF *, unsigned char **);
extern int func_00BDFF50(X509_ALGOR *, unsigned char **);
extern int func_00B9CB28(ASN1_BIT_STRING *, unsigned char **);
extern int func_00B9F348(int, int, int);
extern void func_00B9F1A0(unsigned char **, int, int, int, int);

// src: PES6 src/overlays/https/func_00BE2EC8.c func_00BE2EC8
int func_00BE2EC8(X509 *a, unsigned char **pp) {
    int r = 0;
    int ret = 0;
    unsigned char *p;
    if (a == ((void *)0))
        return 0;
    ret += func_00BE02C8(a->cert_info, (void *)0);
    ret += func_00BDFF50(a->sig_alg, (void *)0);
    ret += func_00B9CB28(a->signature, (void *)0);
    r = func_00B9F348(1, ret, 16);
    if (pp == ((void *)0))
        return r;
    p = *pp;
    func_00B9F1A0(&p, 1, ret, 16, 0x00);
    func_00BE02C8(a->cert_info, &p);
    func_00BDFF50(a->sig_alg, &p);
    func_00B9CB28(a->signature, &p);
    *pp = p;
    return r;
    ;
}
