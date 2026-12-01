// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F1A0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9F1A0 ASN1_put_object
#define func_00B9F2A8 asn1_put_length

extern void func_00B9F2A8(unsigned char **pp, int length);


// src: PES6 src/overlays/https/func_00B9F1A0.c func_00B9F1A0
void func_00B9F1A0(unsigned char **pp, int constructed, int length, int tag, int xclass) {
    unsigned char *p = *pp;
    int i;
    i = (constructed) ? (0x20) : (0);
    i |= xclass & 0xc0;
    if (tag < 31)
        *(p++) = i | (tag & 0x1f);
    else {
        *(p++) = i | 0x1f;
        while (tag > 0x7f) {
            *(p++) = (tag & 0x7f) | 0x80;
            tag >>= 7;
        }

        *(p++) = tag & 0x7f;
    }
    if ((constructed == 2) && (length == 0))
        *(p++) = 0x80;
    else
        func_00B9F2A8(&p, length);
    *pp = p;
}
