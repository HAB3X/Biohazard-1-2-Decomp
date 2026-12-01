// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA00F8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9D240 d2i_ASN1_bytes
#define func_00BA00F8 d2i_ASN1_OCTET_STRING
#define func_00BB3380 ERR_put_error

extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
    long flags;
} ASN1_STRING;
extern ASN1_STRING *func_00B9D240(ASN1_STRING **a, unsigned char **pp, long length, int Ptag,
                                  int Pclass);


// src: PES6 src/overlays/https/func_00BA00F8.c func_00BA00F8
ASN1_STRING *func_00BA00F8(ASN1_STRING **a, unsigned char **pp, long length) {
    ASN1_STRING *ret = (void *)0;
    ret = (ASN1_STRING *)func_00B9D240((ASN1_STRING **)a, pp, length, 4, 0x00);
    if (ret == ((void *)0)) {
        func_00BB3380(13, 130, 4, (void *)0, 0);
        return (void *)0;
    }
    return ret;
}
