// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD56E8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA00D8 i2d_ASN1_OCTET_STRING
#define func_00BB3380 ERR_put_error
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free
#define func_00BC68D0 RSA_size
#define func_00BC6C60 RSA_private_encrypt
#define func_00BD56E8 rsa_sign_ASN1_OCTET_STRING_cb

typedef unsigned int size_t;
extern void func_00BC0A88(void *);
extern void *func_00BC0A38(size_t __size);
extern void *memset(void *, int, size_t);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct rsa_st RSA;
extern int func_00BC68D0(RSA *);
extern int func_00BC6C60(int flen, unsigned char *from, unsigned char *to, RSA *rsa, int padding);
typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
    long flags;
} ASN1_STRING;
extern int func_00BA00D8(ASN1_STRING *a, unsigned char **pp);


// src: PES6 src/overlays/https/func_00BD56E8.c func_00BD56E8
int func_00BD56E8(int type, unsigned char *m, unsigned int m_len, unsigned char *sigret,
                  unsigned int *siglen, RSA *rsa) {
    ASN1_STRING sig;
    int i;
    int j;
    int ret = 0;
    unsigned char *p;
    unsigned char *s;
    sig.type = 4;
    sig.length = m_len;
    sig.data = m;
    i = func_00BA00D8(&sig, 0);
    j = func_00BC68D0(rsa);
    if ((i - 1) > j) {
        func_00BB3380(4, 128, 111, 0, 0);
        return 0;
    }
    s = (unsigned char *)func_00BC0A38(((unsigned int)j) + 1);
    if (s == 0) {
        func_00BB3380(4, 128, 1 | 32, 0, 0);
        return 0;
    }
    p = s;
    func_00BA00D8(&sig, &p);
    i = func_00BC6C60(i, s, sigret, rsa, 1);
    if (i > 0) {
        *siglen = i;
        ret = 1;
    }
    memset(s, 0, ((unsigned int)j) + 1);
    func_00BC0A88((char *)s);
    return ret;
}
