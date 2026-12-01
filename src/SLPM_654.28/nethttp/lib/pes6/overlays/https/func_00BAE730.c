// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE730.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAE730 d2i_PrivateKey
#define func_00BAE9C0 d2i_DSAPrivateKey
#define func_00BB3380 ERR_put_error
#define func_00BBA580 EVP_PKEY_new
#define func_00BBA6E0 EVP_PKEY_type
#define func_00BBA788 EVP_PKEY_free
#define func_00BC6E60 d2i_RSAPrivateKey

extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct rsa_st RSA;
extern RSA *func_00BC6E60(RSA **a, unsigned char **pp, long length);
typedef struct dsa_st DSA;
extern DSA *func_00BAE9C0(DSA **a, unsigned char **pp, long length);
typedef struct evp_pkey_st {
    int type;
    int save_type;
    unsigned char reserved_08[4];
    union {
        char *ptr;
        struct rsa_st *rsa;
        struct dsa_st *dsa;
        struct dh_st *dh;
    } pkey;
    unsigned char reserved_10[8];
} EVP_PKEY;
extern int func_00BBA6E0(int type);
extern EVP_PKEY *func_00BBA580(void);
extern void func_00BBA788(EVP_PKEY *pkey);


// src: PES6 src/overlays/https/func_00BAE730.c func_00BAE730
EVP_PKEY *func_00BAE730(int type, EVP_PKEY **a, unsigned char **pp, long length) {
    EVP_PKEY *ret;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = func_00BBA580()) == ((void *)0)) {
            func_00BB3380(13, 155, 2054, (void *)0, 0);
            return (void *)0;
        }
    } else
        ret = *a;
    ret->save_type = type;
    ret->type = func_00BBA6E0(type);
    switch (ret->type) {
    case 6:
        if ((ret->pkey.rsa = func_00BC6E60((void *)0, pp, length)) == ((void *)0)) {
            func_00BB3380(13, 155, 2061, (void *)0, 0);
            goto err;
        }
        break;

    case 116:
        if ((ret->pkey.dsa = func_00BAE9C0((void *)0, pp, length)) == ((void *)0)) {
            func_00BB3380(13, 155, 2061, (void *)0, 0);
            goto err;
        }
        break;

    default:
        func_00BB3380(13, 155, 143, (void *)0, 0);
        goto err;
    }

    if (a != ((void *)0))
        *a = ret;
    return ret;
err:
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret)))
        func_00BBA788(ret);

    return (void *)0;
}
