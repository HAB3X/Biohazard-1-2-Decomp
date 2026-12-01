// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F0E0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9F0E0 asn1_get_length


// src: PES6 src/overlays/https/func_00B9F0E0.c func_00B9F0E0
int func_00B9F0E0(unsigned char **pp, int *inf, long *rl, int max) {
    unsigned char *p = *pp;
    long ret = 0;
    int i;
    if ((max--) < 1)
        return 0;
    if ((*p) == 0x80) {
        *inf = 1;
        ret = 0;
        p++;
    } else {
        *inf = 0;
        i = (*p) & 0x7f;
        if ((*(p++)) & 0x80) {
            if (i > sizeof(*rl))
                return 0;
            if ((max--) == 0)
                return 0;
            while ((i--) > 0) {
                ret <<= 8L;
                ret |= *(p++);
                if ((max--) == 0)
                    return 0;
            }

        } else
            ret = i;
    }
    if (ret < 0)
        return 0;
    *pp = p;
    *rl = ret;
    return 1;
}
