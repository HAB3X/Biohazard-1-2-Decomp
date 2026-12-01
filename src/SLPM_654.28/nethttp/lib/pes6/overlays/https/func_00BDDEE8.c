// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDEE8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00BE2EC8 i2d_X509
#define func_00B9D9A0 ASN1_digest
#define func_00BDDEE8 X509_digest

typedef struct stack_st {
    int num;
    char **data;
    int sorted;
    int num_alloc;
    int (*comp)();
} STACK;
typedef struct buf_mem_st {
    int length;
    char *data;
    int max;
} BUF_MEM;
typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
    long flags;
} ASN1_STRING;
typedef struct env_md_st {
    int type;
    int pkey_type;
    int md_size;
    void (*init)();
    void (*update)();
    void (*final)();
    int (*sign)();
    int (*verify)();
    int required_pkey_type[5];
    int block_size;
    int ctx_size;
} EVP_MD;
typedef struct X509_name_st {
    STACK *entries;
    int modified;
    BUF_MEM *bytes;
    unsigned long hash;
} X509_NAME;
typedef struct pkcs7_issuer_and_serial_st {
    X509_NAME *issuer;
    ASN1_STRING *serial;
} PKCS7_ISSUER_AND_SERIAL;
extern int D_00BE2EC8(PKCS7_ISSUER_AND_SERIAL *a, unsigned char **pp);
extern int func_00B9D9A0(int (*i2d)(), EVP_MD *type, char *data, unsigned char *md,
                         unsigned int *len);


// src: PES6 src/overlays/https/func_00BDDEE8.c func_00BDDEE8
int func_00BDDEE8(PKCS7_ISSUER_AND_SERIAL *data, EVP_MD *type, unsigned char *md,
                  unsigned int *len) {
    return func_00B9D9A0((int (*)())D_00BE2EC8, type, (char *)data, md, len);
}
