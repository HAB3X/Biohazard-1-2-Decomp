// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F628.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9F628 ASN1_STRING_type_new
#define func_00BB3380 ERR_put_error
#define func_00BC0A38 R_malloc

typedef unsigned int size_t;
extern void *func_00BC0A38(size_t __size);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
    long flags;
} ASN1_STRING;


// src: PES6 src/overlays/https/func_00B9F628.c func_00B9F628
ASN1_STRING *func_00B9F628(int type) {
    ASN1_STRING *ret;
    ret = (ASN1_STRING *)func_00BC0A38(sizeof(ASN1_STRING));
    if (ret == ((void *)0)) {
        func_00BB3380(13, 116, 1 | 32, (void *)0, 0);
        return (void *)0;
    }
    ret->length = 0;
    ret->type = type;
    ret->data = (void *)0;
    ret->flags = 0;
    return ret;
}
