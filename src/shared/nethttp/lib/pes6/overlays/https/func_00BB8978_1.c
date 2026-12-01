// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_006E9828.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_006E9828 X509_REVOKED_cmp
#define strcmp ASN1_STRING_cmp

typedef struct {
    const char *sn, *ln;
} ASN1_OBJECT;
extern int strcmp(const char *, const char *);

// src: PES6 src/overlays/https/func_006E9828.c func_006E9828
int func_006E9828(ASN1_OBJECT **ap, ASN1_OBJECT **bp) { return strcmp((*ap)->sn, (*bp)->sn); }
