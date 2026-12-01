// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_0070D3D8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00BAE4B8 d2i_X509_EXTENSION
#define D_00BB5BF8 i2d_X509_EXTENSION
#define func_00B9DAC0 ASN1_dup
#define func_0070D3D8 X509_EXTENSION_dup

extern char *func_00B9DAC0(int (*i2d)(), char *(*d2i)(), char *x);
typedef struct pkcs7_st PKCS7;
extern int D_00BB5BF8(PKCS7 *a, unsigned char **pp);
extern PKCS7 *D_00BAE4B8(PKCS7 **a, unsigned char **pp, long length);


// src: PES6 src/overlays/https/func_0070D3D8.c func_0070D3D8
PKCS7 *func_0070D3D8(PKCS7 *p7) {
    return (PKCS7 *)func_00B9DAC0((int (*)())D_00BB5BF8, (char *(*)())D_00BAE4B8, (char *)p7);
}
