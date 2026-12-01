// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA358.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA4338 BN_free
#define func_00BA4690 BN_dup
#define func_00BB3380 ERR_put_error
#define func_00BBA358 EVP_PKEY_copy_parameters
#define func_00BBA490 EVP_PKEY_missing_parameters

extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct bignum_st BIGNUM;
extern void func_00BA4338(BIGNUM *a);
extern BIGNUM *func_00BA4690(BIGNUM *a);
typedef struct dsa_st {
    unsigned char reserved_00[12];
    BIGNUM *p;
    BIGNUM *q;
    BIGNUM *g;
    unsigned char reserved_18[28];
} DSA;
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
extern int func_00BBA490(EVP_PKEY *pkey);


// src: PES6 src/overlays/https/func_00BBA358.c func_00BBA358
int func_00BBA358(EVP_PKEY *to, EVP_PKEY *from) {
    if (to->type != from->type) {
        func_00BB3380(6, 104, 102, (void *)0, 0);
        goto err;
    }
    if (func_00BBA490(from)) {
        func_00BB3380(6, 104, 115, (void *)0, 0);
        goto err;
    }
    if (to->type == 116) {
        BIGNUM *a;
        if ((a = func_00BA4690(from->pkey.dsa->p)) == ((void *)0))
            goto err;
        if (to->pkey.dsa->p != ((void *)0))
            func_00BA4338(to->pkey.dsa->p);
        to->pkey.dsa->p = a;
        if ((a = func_00BA4690(from->pkey.dsa->q)) == ((void *)0))
            goto err;
        if (to->pkey.dsa->q != ((void *)0))
            func_00BA4338(to->pkey.dsa->q);
        to->pkey.dsa->q = a;
        if ((a = func_00BA4690(from->pkey.dsa->g)) == ((void *)0))
            goto err;
        if (to->pkey.dsa->g != ((void *)0))
            func_00BA4338(to->pkey.dsa->g);
        to->pkey.dsa->g = a;
    }
    return 1;
err:
    return 0;
}
