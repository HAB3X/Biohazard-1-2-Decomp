// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2CE8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB2CE8 EVP_EncodeBlock

extern unsigned char D_00716938[65];

// src: PES6 src/overlays/https/func_00BB2CE8.c func_00BB2CE8
int func_00BB2CE8(unsigned char *t, unsigned char *f, int dlen) {
    int i;
    int ret = 0;
    unsigned long l;
    for (i = dlen; i > 0; i -= 3) {
        if (i >= 3) {
            l = ((((unsigned long)f[0]) << 16L) | (((unsigned long)f[1]) << 8L)) | f[2];
            *(t++) = D_00716938[(l >> 18L) & 0x3f];
            *(t++) = D_00716938[(l >> 12L) & 0x3f];
            *(t++) = D_00716938[(l >> 6L) & 0x3f];
            *(t++) = D_00716938[l & 0x3f];
        } else {
            l = ((unsigned long)f[0]) << 16L;
            if (i == 2)
                l |= ((unsigned long)f[1]) << 8L;
            *(t++) = D_00716938[(l >> 18L) & 0x3f];
            *(t++) = D_00716938[(l >> 12L) & 0x3f];
            *(t++) = (i == 1) ? ('=') : (D_00716938[(l >> 6L) & 0x3f]);
            *(t++) = '=';
        }
        ret += 4;
        f += 3;
    }

    *t = '\0';
    return ret;
}
