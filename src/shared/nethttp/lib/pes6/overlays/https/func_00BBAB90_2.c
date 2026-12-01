// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBAB90.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00BE2FA8 d2i_PrivateKey
#define func_00BBAB90 func_006EBAB0
#define func_00BBAD28 PEM_ASN1_read_bio

typedef struct __sFILE FILE;
typedef struct x509_st X509;
extern X509 *D_00BE2FA8(X509 **a, unsigned char **pp, long length);
extern char *func_00BBAD28(char *(*d2i)(), char *name, FILE *fp, char **x, int (*cb)());


extern char D_0071D298[];
// src: PES6 src/overlays/https/func_00BBAB90.c func_00BBAB90
X509 *func_00BBAB90(FILE *fp, X509 **x, int (*cb)()) {
    return (X509 *)func_00BBAD28((char *(*)())D_00BE2FA8, D_0071D298 /* "CERTIFICATE" */, fp, (char **)x, cb);
}
