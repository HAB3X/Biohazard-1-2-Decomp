// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE16D0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9CB28 i2d_ASN1_BIT_STRING
#define func_00B9F1A0 ASN1_put_object
#define func_00B9F348 ASN1_object_size
#define func_00BDFF50 i2d_X509_ALGOR
#define func_00BE0F98 i2d_X509_CRL_INFO
#define func_00BE16D0 i2d_X509_CRL

typedef struct asn1_object_st {
    char *sn;
    char *ln;
    int nid;
    int length;
    unsigned char *data;
    int flags;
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
extern int func_00BE0F98(ASN1_STRING *a, unsigned char **pp);
extern int func_00B9CB28(ASN1_STRING *a, unsigned char **pp);
extern void func_00B9F1A0(unsigned char **pp, int constructed, int length, int tag, int xclass);
extern int func_00B9F348(int constructed, int length, int tag);
typedef struct X509_algor_st {
    ASN1_OBJECT *algorithm;
    ASN1_TYPE *parameter;
} X509_ALGOR;
extern int func_00BDFF50(X509_ALGOR *a, unsigned char **pp);
typedef struct netscape_pkey_st {
    ASN1_STRING *version;
    X509_ALGOR *algor;
    ASN1_STRING *private_key;
} NETSCAPE_PKEY;


// src: PES6 src/overlays/https/func_00BE16D0.c func_00BE16D0
int func_00BE16D0(NETSCAPE_PKEY *a, unsigned char **pp) {
    int r = 0;
    int ret = 0;
    unsigned char *p;
    if (a == ((void *)0))
        return 0;
    ret += func_00BE0F98(a->version, (void *)0);
    ret += func_00BDFF50(a->algor, (void *)0);
    ret += func_00B9CB28(a->private_key, (void *)0);
    r = func_00B9F348(1, ret, 16);
    if (pp == ((void *)0))
        return r;
    p = *pp;
    func_00B9F1A0(&p, 1, ret, 16, 0x00);
    func_00BE0F98(a->version, &p);
    func_00BDFF50(a->algor, &p);
    func_00B9CB28(a->private_key, &p);
    *pp = p;
    return r;
    ;
}
