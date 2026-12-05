// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_REVOKED_cmp.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/sn_cmp.c. */

typedef struct {
    const char *sn, *ln;
} ASN1_OBJECT;

extern int ASN1_STRING_cmp(const char *, const char *);

// src: PES6 src/overlays/https/sn_cmp.c sn_cmp
int X509_REVOKED_cmp(ASN1_OBJECT **ap, ASN1_OBJECT **bp) {
    return ASN1_STRING_cmp((*ap)->sn, (*bp)->sn);
}
