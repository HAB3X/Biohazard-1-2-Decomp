// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB89A0_1.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   cmp_by_name: compares the second string of two records, as ln_cmp does.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/ln_cmp.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct {
    const char *sn, *ln;
} ASN1_OBJECT;

extern int strcmp(const char *, const char *);

/* Compares two method names by long name.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/ln_cmp.c ln_cmp
int cmp_by_name(ASN1_OBJECT **ap, ASN1_OBJECT **bp) {
    return strcmp((*ap)->ln, (*bp)->ln);
}
