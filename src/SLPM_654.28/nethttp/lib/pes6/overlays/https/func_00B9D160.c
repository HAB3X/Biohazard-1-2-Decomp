// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9D160.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9CB28 i2d_ASN1_BIT_STRING
#define func_00B9D160 i2d_ASN1_bytes
#define func_00B9F1A0 ASN1_put_object
#define func_00B9F348 ASN1_object_size

typedef unsigned int size_t;
extern void *memcpy(void *, const void *, size_t);
typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
} ASN1_STRING;
extern int func_00B9CB28(ASN1_STRING *a, unsigned char **pp);
extern void func_00B9F1A0(unsigned char **pp, int constructed, int length, int tag, int xclass);
extern int func_00B9F348(int constructed, int length, int tag);


// src: PES6 src/overlays/https/func_00B9D160.c func_00B9D160
int func_00B9D160(ASN1_STRING *a, unsigned char **pp, int tag, int xclass) {
    int ret;
    int r;
    int constructed;
    unsigned char *p;
    if (a == ((void *)0))
        return 0;
    if (tag == 3)
        return func_00B9CB28(a, pp);
    ret = a->length;
    r = func_00B9F348(0, ret, tag);
    if (pp == ((void *)0))
        return r;
    p = *pp;
    if ((tag == 16) || (tag == 17))
        constructed = 1;
    else
        constructed = 0;
    func_00B9F1A0(&p, constructed, ret, tag, xclass);
    memcpy(p, a->data, a->length);
    p += a->length;
    *pp = p;
    return r;
}
