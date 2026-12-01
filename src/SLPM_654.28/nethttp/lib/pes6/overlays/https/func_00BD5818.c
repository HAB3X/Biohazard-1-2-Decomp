// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD5818.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9F690 ASN1_STRING_free
#define func_00BA00F8 d2i_ASN1_OCTET_STRING
#define func_00BB3380 ERR_put_error
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free
#define func_00BC68D0 RSA_size
#define func_00BC6CF8 RSA_public_decrypt
#define func_00BD5818 rsa_verify_ASN1_OCTET_STRING_cb

typedef unsigned int size_t;
int func_001C4698__as_memcmp(const void *, const void *, size_t) __asm__("memcmp");
extern void func_00BC0A88(void *);
extern void *func_00BC0A38(size_t __size);
extern int func_001C4698__as_memcmp(const void *, const void *, size_t);
extern void *memset(void *, int, size_t);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct rsa_st RSA;
extern int func_00BC68D0(RSA *);
extern int func_00BC6CF8(int flen, unsigned char *from, unsigned char *to, RSA *rsa, int padding);
typedef struct asn1_string_st {
    int length;
    unsigned char reserved_04[4];
    unsigned char *data;
    unsigned char reserved_0c[12];
} ASN1_STRING;
extern void func_00B9F690(ASN1_STRING *a);
extern ASN1_STRING *func_00BA00F8(ASN1_STRING **a, unsigned char **pp, long length);


// src: PES6 src/overlays/https/func_00BD5818.c func_00BD5818
int func_00BD5818(int dtype, unsigned char *m, unsigned int m_len, unsigned char *sigbuf,
                  unsigned int siglen, RSA *rsa) {
    int i;
    int ret = 0;
    unsigned char *p;
    unsigned char *s;
    ASN1_STRING *sig = (void *)0;
    if (siglen != ((unsigned int)func_00BC68D0(rsa))) {
        func_00BB3380(4, 129, 117, (void *)0, 0);
        return 0;
    }
    s = (unsigned char *)func_00BC0A38((unsigned int)siglen);
    if (s == ((void *)0)) {
        func_00BB3380(4, 129, 1 | 32, (void *)0, 0);
        goto err;
    }
    i = func_00BC6CF8((int)siglen, sigbuf, s, rsa, 1);
    if (i <= 0)
        goto err;
    p = s;
    sig = func_00BA00F8((void *)0, &p, (long)i);
    if (sig == ((void *)0))
        goto err;
    if ((((unsigned int)sig->length) != m_len) || (func_001C4698__as_memcmp(m, sig->data, m_len) != 0)) {
        func_00BB3380(4, 129, 103, (void *)0, 0);
    } else
        ret = 1;
err:
    if (sig != ((void *)0))
        func_00B9F690((ASN1_STRING *)sig);

    memset(s, 0, (unsigned int)siglen);
    func_00BC0A88((char *)s);
    return ret;
}
