// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F7B8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9E008 i2d_ASN1_OBJECT
#define func_00B9EA40 i2d_ASN1_PRINTABLE
#define func_00B9F1A0 ASN1_put_object
#define func_00B9F348 ASN1_object_size
#define func_00B9F7B8 i2d_X509_NAME_ENTRY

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
extern int func_00B9E008(ASN1_OBJECT *a, unsigned char **pp);
extern int func_00B9EA40(ASN1_STRING *a, unsigned char **pp);
extern void func_00B9F1A0(unsigned char **pp, int constructed, int length, int tag, int xclass);
extern int func_00B9F348(int constructed, int length, int tag);
typedef struct X509_name_entry_st {
    unsigned char reserved_0000[4];
    ASN1_OBJECT *object;
    ASN1_STRING *value;
    unsigned char reserved_000c[4];
} X509_NAME_ENTRY;


// src: PES6 src/overlays/https/func_00B9F7B8.c func_00B9F7B8
int func_00B9F7B8(X509_NAME_ENTRY *a, unsigned char **pp) {
    int r = 0;
    int ret = 0;
    unsigned char *p;
    if (a == ((void *)0))
        return 0;
    ret += func_00B9E008(a->object, (void *)0);
    ret += func_00B9EA40(a->value, (void *)0);
    r = func_00B9F348(1, ret, 16);
    if (pp == ((void *)0))
        return r;
    p = *pp;
    func_00B9F1A0(&p, 1, ret, 16, 0x00);
    func_00B9E008(a->object, &p);
    func_00B9EA40(a->value, &p);
    *pp = p;
    return r;
    ;
}
