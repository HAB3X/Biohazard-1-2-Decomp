// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCF6A8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BABE90 SSLCERT_free
#define func_00BABFF8 SSLCERT_reference_inc
#define func_00BAC160 SSLCERT_get_pubkey
#define func_00BACD48 SSLCERT_check_private_key
#define func_00BACE68 SSLCERT_PKEY_free
#define func_00BB3380 ERR_put_error
#define func_00BB3538 ERR_clear_error
#define func_00BC7068 RSA_flags
#define func_00BCAF18 ssl_cert_type
#define func_00BCF6A8 ssl_set_cert
#define func_00BD9740 SSL_EVP_PKEY_copy_parameters

typedef struct rsa_st RSA;
extern int func_00BC7068(RSA *r);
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
extern void func_00BACE68(EVP_PKEY *pkey);
extern int func_00BD9740(EVP_PKEY *to, EVP_PKEY *from);
typedef struct x509_st X509;
extern void func_00BABE90(X509 *a);
extern EVP_PKEY *func_00BAC160(X509 *x);
extern int func_00BACD48(X509 *x509, EVP_PKEY *pkey);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
extern void func_00BB3538(void);
typedef struct cert_pkey_st {
    X509 *x509;
    EVP_PKEY *privatekey;
} CERT_PKEY;
typedef struct cert_st {
    unsigned char reserved_00[4];
    CERT_PKEY *key;
    int valid;
    unsigned char reserved_0c[52];
    CERT_PKEY pkeys[5];
    unsigned char reserved_68[8];
} CERT;
extern int func_00BCAF18(X509 *x, EVP_PKEY *pkey);
extern void func_00BABFF8(X509 *);


// src: PES6 src/overlays/https/func_00BCF6A8.c func_00BCF6A8
int func_00BCF6A8(CERT *c, X509 *x) {
    EVP_PKEY *pkey;
    int i;
    int ok = 0;
    int bad = 0;
    pkey = func_00BAC160(x);
    if (pkey == ((void *)0)) {
        func_00BB3380(20, 191, 268, (void *)0, 0);
        return 0;
    }
    i = func_00BCAF18(x, pkey);
    if (i < 0) {
        func_00BB3380(20, 191, 247, (void *)0, 0);
        return 0;
    }
    if (c->pkeys[i].privatekey != ((void *)0)) {
        func_00BD9740(pkey, c->pkeys[i].privatekey);
        func_00BB3538();
        if ((c->pkeys[i].privatekey->type == 6) &&
            (func_00BC7068(c->pkeys[i].privatekey->pkey.rsa) & 0x01))
            ok = 1;
        else {
            if (!func_00BACD48(x, c->pkeys[i].privatekey)) {
                if ((i == 3) || (i == 4)) {
                    i = (i == 3) ? (4) : (3);
                    if (c->pkeys[i].privatekey == ((void *)0))
                        ok = 1;
                    else {
                        if (!func_00BACD48(x, c->pkeys[i].privatekey))
                            bad = 1;
                        else
                            ok = 1;
                    }
                } else
                    bad = 1;
            } else
                ok = 1;
        }
    } else
        ok = 1;
    if (bad) {
        func_00BACE68(c->pkeys[i].privatekey);
        c->pkeys[i].privatekey = (void *)0;
    }
    if (c->pkeys[i].x509 != ((void *)0))
        func_00BABE90(c->pkeys[i].x509);
    func_00BABFF8(x);
    c->pkeys[i].x509 = x;
    c->key = &c->pkeys[i];
    c->valid = 0;
    return 1;
}
