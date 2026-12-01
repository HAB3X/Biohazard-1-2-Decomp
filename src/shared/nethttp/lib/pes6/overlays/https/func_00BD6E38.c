// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD6E38.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3380 ERR_put_error
#define func_00BB8168 OBJ_nid2obj
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free
#define func_00BC68D0 RSA_size
#define func_00BC6C60 RSA_private_encrypt
#define func_00BD6E38 rsa_sign_cb
#define func_00BE2828 i2d_X509_SIG

typedef unsigned int size_t;
extern void func_00BC0A88(void *);
extern void *func_00BC0A38(size_t __size);
extern void *memset(void *, int, size_t);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct rsa_st RSA;
extern int func_00BC68D0(RSA *);
extern int func_00BC6C60(int flen, unsigned char *from, unsigned char *to, RSA *rsa, int padding);
typedef struct asn1_object_st {
    unsigned char reserved_00[12];
    int length;
    unsigned char reserved_10[8];
} ASN1_OBJECT;
typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
    long flags;
} ASN1_STRING;
typedef struct asn1_type_st {
    int type;
    union {
        char *ptr;
        ASN1_STRING *asn1_string;
        ASN1_OBJECT *object;
        ASN1_STRING *integer;
        ASN1_STRING *bit_string;
        ASN1_STRING *octet_string;
        ASN1_STRING *printablestring;
        ASN1_STRING *t61string;
        ASN1_STRING *ia5string;
        ASN1_STRING *generalstring;
        ASN1_STRING *bmpstring;
        ASN1_STRING *universalstring;
        ASN1_STRING *utctime;
        ASN1_STRING *generalizedtime;
        ASN1_STRING *set;
        ASN1_STRING *sequence;
    } value;
} ASN1_TYPE;
extern ASN1_OBJECT *func_00BB8168(int n);
typedef struct X509_algor_st {
    ASN1_OBJECT *algorithm;
    ASN1_TYPE *parameter;
} X509_ALGOR;
typedef struct X509_sig_st {
    X509_ALGOR *algor;
    ASN1_STRING *digest;
} X509_SIG;
extern int func_00BE2828(X509_SIG *a, unsigned char **pp);


// src: PES6 src/overlays/https/func_00BD6E38.c func_00BD6E38
int func_00BD6E38(int type, unsigned char *m, unsigned int m_len, unsigned char *sigret,
                  unsigned int *siglen, RSA *rsa) {
    X509_SIG sig;
    ASN1_TYPE parameter;
    int i;
    int j;
    int ret = 1;
    unsigned char *p;
    unsigned char *s;
    X509_ALGOR algor;
    ASN1_STRING digest;
    sig.algor = &algor;
    sig.algor->algorithm = func_00BB8168(type);
    if (sig.algor->algorithm == ((void *)0)) {
        func_00BB3380(4, 126, 120, (void *)0, 0);
        return 0;
    }
    if (sig.algor->algorithm->length == 0) {
        func_00BB3380(4, 126, 119, (void *)0, 0);
        return 0;
    }
    parameter.type = 5;
    parameter.value.ptr = (void *)0;
    sig.algor->parameter = &parameter;
    sig.digest = &digest;
    sig.digest->data = m;
    sig.digest->length = m_len;
    i = func_00BE2828(&sig, (void *)0);
    j = func_00BC68D0(rsa);
    if ((i - 1) > j) {
        func_00BB3380(4, 126, 111, (void *)0, 0);
        return 0;
    }
    s = (unsigned char *)func_00BC0A38(((unsigned int)j) + 1);
    if (s == ((void *)0)) {
        func_00BB3380(4, 126, 1 | 32, (void *)0, 0);
        return 0;
    }
    p = s;
    func_00BE2828(&sig, &p);
    i = func_00BC6C60(i, s, sigret, rsa, 1);
    if (i <= 0)
        ret = 0;
    else
        *siglen = i;
    memset(s, 0, ((unsigned int)j) + 1);
    func_00BC0A88((char *)s);
    return ret;
}
