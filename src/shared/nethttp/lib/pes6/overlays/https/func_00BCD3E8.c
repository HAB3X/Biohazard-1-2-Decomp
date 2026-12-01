// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD3E8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BABE90 SSLCERT_free
#define func_00BACE68 SSLCERT_PKEY_free
#define func_00BB1A28 DH_free
#define func_00BC0778 R_locked_add
#define func_00BC0A88 R_free
#define func_00BC6730 RSA_free
#define func_00BCD3E8 ssl_cert_free
#define func_00BDA010 sk_pop_free

extern char D_0071DF38[];
typedef struct stack_st STACK;
extern void func_00BDA010(STACK *st, void (*func)());
typedef struct rsa_st RSA;
extern void func_00BC6730(RSA *r);
typedef struct dh_st DH;
extern void func_00BB1A28(DH *dh);
typedef struct evp_pkey_st EVP_PKEY;
extern void func_00BACE68(EVP_PKEY *pkey);
typedef struct x509_st X509;
extern void func_00BABE90(X509 *a);
extern void func_00BC0A88(void *);
extern int func_00BC0778(int *pointer, int amount, int type, char *file, int line);
typedef struct cert_pkey_st {
    X509 *x509;
    EVP_PKEY *privatekey;
} CERT_PKEY;
typedef struct cert_st {
    unsigned char reserved_00[32];
    RSA *rsa_tmp;
    RSA *rsa_tmp2;
    RSA *rsa_tmp3;
    DH *dh_tmp;
    DH *dh_tmp2;
    unsigned char reserved_34[12];
    CERT_PKEY pkeys[5];
    STACK *cert_chain;
    int references;
} CERT;


// src: PES6 src/overlays/https/func_00BCD3E8.c func_00BCD3E8
void func_00BCD3E8(CERT *c) {
    int i;
    i = func_00BC0778(&c->references, -1, 13, D_0071DF38, 79);
    if (i > 0)
        return;
    if (c->rsa_tmp)
        func_00BC6730(c->rsa_tmp);
    if (c->rsa_tmp2)
        func_00BC6730(c->rsa_tmp2);
    if (c->rsa_tmp3)
        func_00BC6730(c->rsa_tmp3);
    if (c->dh_tmp)
        func_00BB1A28(c->dh_tmp);
    if (c->dh_tmp2)
        func_00BB1A28(c->dh_tmp2);
    for (i = 0; i < 5; i++) {
        if (c->pkeys[i].x509 != ((void *)0))
            func_00BABE90(c->pkeys[i].x509);
        if (c->pkeys[i].privatekey != ((void *)0))
            func_00BACE68(c->pkeys[i].privatekey);
    }

    if (c->cert_chain != ((void *)0))
        func_00BDA010(c->cert_chain, func_00BABE90);
    func_00BC0A88((char *)c);
}
