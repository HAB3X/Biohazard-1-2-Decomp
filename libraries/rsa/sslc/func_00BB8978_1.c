// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB8978_1.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_REVOKED_cmp: orders revoked certificates by serial number.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/sn_cmp.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct {
    const char *serialNumber, *revocationDate;
} X509_REVOKED;

extern int ASN1_STRING_cmp(const char *, const char *);

/* Compares two withdrawn-certificate entries by serial number, for sorting.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/sn_cmp.c sn_cmp
int X509_REVOKED_cmp(X509_REVOKED **ap, X509_REVOKED **bp) {
    return ASN1_STRING_cmp((*ap)->serialNumber, (*bp)->serialNumber);
}
