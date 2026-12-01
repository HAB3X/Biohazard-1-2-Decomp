// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9EBE8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9D240 d2i_ASN1_bytes
#define func_00B9EBE8 d2i_ASN1_UTCTIME
#define func_00B9EC90 ASN1_UTCTIME_check
#define func_00B9F690 ASN1_STRING_free
#define func_00BB3380 ERR_put_error

extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
    long flags;
} ASN1_STRING;
extern void func_00B9F690(ASN1_STRING *a);
extern ASN1_STRING *func_00B9D240(ASN1_STRING **a, unsigned char **pp, long length, int Ptag,
                                  int Pclass);
extern int func_00B9EC90(ASN1_STRING *d);


// src: PES6 src/overlays/https/func_00B9EBE8.c func_00B9EBE8
ASN1_STRING *func_00B9EBE8(ASN1_STRING **a, unsigned char **pp, long length) {
    ASN1_STRING *ret = (void *)0;
    ret = (ASN1_STRING *)func_00B9D240((ASN1_STRING **)a, pp, length, 23, 0x00);
    if (ret == ((void *)0)) {
        func_00BB3380(13, 135, 4, (void *)0, 0);
        return (void *)0;
    }
    if (!func_00B9EC90(ret)) {
        func_00BB3380(13, 135, 123, (void *)0, 0);
        goto err;
    }
    return ret;
err:
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret)))
        func_00B9F690((ASN1_STRING *)ret);

    return (void *)0;
}
