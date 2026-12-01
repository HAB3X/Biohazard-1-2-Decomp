// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9E008.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9E008 i2d_ASN1_OBJECT
#define func_00B9F1A0 ASN1_put_object
#define func_00B9F348 ASN1_object_size

typedef unsigned int size_t;
extern void *memcpy(void *, const void *, size_t);
typedef struct asn1_object_st {
    char *sn;
    char *ln;
    int nid;
    int length;
    unsigned char *data;
    int flags;
} ASN1_OBJECT;
extern void func_00B9F1A0(unsigned char **pp, int constructed, int length, int tag, int xclass);
extern int func_00B9F348(int constructed, int length, int tag);


// src: PES6 src/overlays/https/func_00B9E008.c func_00B9E008
int func_00B9E008(ASN1_OBJECT *a, unsigned char **pp) {
    unsigned char *p;
    if ((a == ((void *)0)) || (a->data == ((void *)0)))
        return 0;
    if (pp == ((void *)0))
        return func_00B9F348(0, a->length, 6);
    p = *pp;
    func_00B9F1A0(&p, 0, a->length, 6, 0x00);
    memcpy(p, a->data, a->length);
    p += a->length;
    *pp = p;
    return a->length;
}
