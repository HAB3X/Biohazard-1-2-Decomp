// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F2A8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9F2A8 asn1_put_length


// src: PES6 src/overlays/https/func_00B9F2A8.c func_00B9F2A8
void func_00B9F2A8(unsigned char **pp, int length) {
    unsigned char *p = *pp;
    int i;
    int l;
    if (length <= 127)
        *(p++) = (unsigned char)length;
    else {
        l = length;
        for (i = 0; l > 0; i++)
            l >>= 8;

        *(p++) = i | 0x80;
        l = i;
        while ((i--) > 0) {
            p[i] = length & 0xff;
            length >>= 8;
        }

        p += l;
    }
    *pp = p;
}
