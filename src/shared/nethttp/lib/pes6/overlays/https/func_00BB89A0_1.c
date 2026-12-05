// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: library code: cmp_by_name.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/ln_cmp.c. */

typedef struct {
    const char *sn, *ln;
} ASN1_OBJECT;

extern int strcmp(const char *, const char *);

// src: PES6 src/overlays/https/ln_cmp.c ln_cmp
int cmp_by_name(ASN1_OBJECT **ap, ASN1_OBJECT **bp) {
    return strcmp((*ap)->ln, (*bp)->ln);
}
