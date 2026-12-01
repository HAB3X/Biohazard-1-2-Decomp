// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDDC0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00BE02C8 i2d_X509_CINF
#define func_00BA0C08 ASN1_verify
#define func_00BDDDC0 X509_verify

typedef struct asn1_string_st ASN1_STRING;
typedef struct evp_pkey_st EVP_PKEY;
typedef struct X509_algor_st X509_ALGOR;
typedef struct x509_cinf_st X509_CINF;
typedef struct x509_st {
    unsigned char reserved_00[4];
    X509_CINF *cert_info;
    X509_ALGOR *sig_alg;
    ASN1_STRING *signature;
    unsigned char reserved_10[8];
} X509;
extern int D_00BE02C8(X509_CINF *a, unsigned char **pp);
extern int func_00BA0C08(int (*i2d)(), X509_ALGOR *algor1, ASN1_STRING *signature, char *data,
                         EVP_PKEY *pkey);


// src: PES6 src/overlays/https/func_00BDDDC0.c func_00BDDDC0
int func_00BDDDC0(X509 *a, EVP_PKEY *r) {
    return func_00BA0C08((int (*)())D_00BE02C8, a->sig_alg, a->signature, (char *)a->cert_info, r);
}
