// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB8978.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   sn_cmp: orders objects by short name, for the built-in table.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/sn_cmp.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct {
    const char *sn, *ln;
} ASN1_OBJECT;

extern int strcmp(const char *, const char *);

/* Compares two method names by short name, for searching.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/sn_cmp.c sn_cmp
int sn_cmp(ASN1_OBJECT **ap, ASN1_OBJECT **bp) {
    return strcmp((*ap)->sn, (*bp)->sn);
}
