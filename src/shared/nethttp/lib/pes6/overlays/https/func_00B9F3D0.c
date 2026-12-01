// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F3D0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9EF68 ASN1_check_infinite_end
#define func_00B9F3D0 asn1_Finish

typedef struct asn1_ctx_st {
    unsigned char *p;
    int eos;
    int error;
    int inf;
    int tag;
    int xclass;
    long slen;
    unsigned char *max;
    unsigned char *q;
    unsigned char **pp;
    int line;
} ASN1_CTX;
extern int func_00B9EF68(unsigned char **p, long len);


// src: PES6 src/overlays/https/func_00B9F3D0.c func_00B9F3D0
int func_00B9F3D0(ASN1_CTX *c) {
    if ((c->inf == (1 | 0x20)) && (!c->eos)) {
        if (!func_00B9EF68(&c->p, c->slen)) {
            c->error = 9;
            return 0;
        }
    }
    if (((c->slen != 0) && (!(c->inf & 1))) || ((c->slen < 0) && (c->inf & 1))) {
        c->error = 8;
        return 0;
    }
    return 1;
}
