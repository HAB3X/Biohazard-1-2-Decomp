// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: library code: do_DSAparams_dup.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/X509_NAME_ENTRY_dup.c. */

typedef struct pkcs7_st PKCS7;

extern int i2d_DSAparams(PKCS7 *a, unsigned char **pp);

extern PKCS7 *d2i_DSAparams(PKCS7 **a, unsigned char **pp, long length);

// src: PES6 src/overlays/https/X509_NAME_ENTRY_dup.c X509_NAME_ENTRY_dup
PKCS7 *do_DSAparams_dup(PKCS7 *p7) {
    return (PKCS7 *)ASN1_dup((int (*)())i2d_DSAparams, (char *(*)())d2i_DSAparams, (char *)p7);
}
