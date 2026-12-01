// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA280.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA4268 BN_num_bits
#define func_00BBA280 EVP_PKEY_bits
#define func_00BC68D0 RSA_size

typedef struct bignum_st BIGNUM;
extern int func_00BA4268(BIGNUM *a);
typedef struct rsa_st RSA;
typedef struct dsa_st {
    unsigned char reserved_00[12];
    BIGNUM *p;
    unsigned char reserved_10[28];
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
extern int func_00BC68D0(RSA *);


// src: PES6 src/overlays/https/func_00BBA280.c func_00BBA280
int func_00BBA280(EVP_PKEY *pkey) {
    if (pkey->type == 6)
        return func_00BC68D0(pkey->pkey.rsa) * 8;
    else if (pkey->type == 116)
        return func_00BA4268(pkey->pkey.dsa->p);
    return 0;
}
