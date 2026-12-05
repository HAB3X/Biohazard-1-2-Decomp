// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: PEM_read_bio_PrivateKey.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBAB90.c. */

typedef struct __sFILE FILE;

typedef struct x509_st X509;

extern X509 *d2i_PrivateKey(X509 **a, unsigned char **pp, long length);

extern char D_0071D298[];

// src: PES6 src/overlays/https/func_00BBAB90.c func_00BBAB90
X509 *PEM_read_bio_PrivateKey(FILE *fp, X509 **x, int (*cb)()) {
    return (X509 *)PEM_ASN1_read_bio((char *(*)())d2i_PrivateKey, D_0071D298 /* "CERTIFICATE" */, fp, (char **)x, cb);
}
