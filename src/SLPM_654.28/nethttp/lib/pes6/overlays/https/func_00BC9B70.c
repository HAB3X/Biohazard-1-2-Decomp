// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC9B70.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAC160 SSLCERT_get_pubkey
#define func_00BB3380 ERR_put_error
#define func_00BC6BC8 RSA_public_encrypt
#define func_00BC9B70 ssl_rsa_public_encrypt

typedef struct rsa_st RSA;
extern int func_00BC6BC8(int flen, unsigned char *from, unsigned char *to, RSA *rsa, int padding);
typedef struct evp_pkey_st {
    int type;
    unsigned char reserved_04[8];
    union {
        char *ptr;
        struct rsa_st *rsa;
        struct dsa_st *dsa;
        struct dh_st *dh;
    } pkey;
    unsigned char reserved_10[8];
} EVP_PKEY;
typedef struct x509_st X509;
extern EVP_PKEY *func_00BAC160(X509 *x);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct cert_pkey_st {
    X509 *x509;
    unsigned char reserved_04[4];
} CERT_PKEY;
typedef struct cert_st {
    unsigned char reserved_00[4];
    CERT_PKEY *key;
    unsigned char reserved_08[88];
} CERT;


// src: PES6 src/overlays/https/func_00BC9B70.c func_00BC9B70
int func_00BC9B70(CERT *c, int len, unsigned char *from, unsigned char *to, int padding) {
    EVP_PKEY *pkey = (void *)0;
    int i = -1;
    if (((c == ((void *)0)) || (c->key->x509 == ((void *)0))) ||
        ((pkey = func_00BAC160(c->key->x509)) == ((void *)0))) {
        func_00BB3380(20, 188, 192, (void *)0, 0);
        return -1;
    }
    if (pkey->type != 6) {
        func_00BB3380(20, 188, 209, (void *)0, 0);
        goto end;
    }
    i = func_00BC6BC8(len, from, to, pkey->pkey.rsa, padding);
    if (i < 0)
        func_00BB3380(20, 188, 2052, (void *)0, 0);
end:
    return i;
}
