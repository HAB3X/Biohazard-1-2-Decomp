// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9EFB0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9EFB0 ASN1_get_object
#define func_00B9F0E0 asn1_get_length
#define func_00BB3380 ERR_put_error

extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
extern int func_00B9F0E0(unsigned char **pp, int *inf, long *rl, int max);


// src: PES6 src/overlays/https/func_00B9EFB0.c func_00B9EFB0
int func_00B9EFB0(unsigned char **pp, long *plength, int *ptag, int *pclass, long omax) {
    int i;
    int ret;
    long l;
    unsigned char *p = *pp;
    int tag;
    int xclass;
    int inf;
    long max = omax;
    if (!max)
        goto err;
    ret = (*p) & 0x20;
    xclass = (*p) & 0xc0;
    i = (*p) & 0x1f;
    if (i == 0x1f) {
        p++;
        if ((--max) == 0)
            goto err;
        l = 0;
        while ((*p) & 0x80) {
            l <<= 7L;
            l |= (*(p++)) & 0x7f;
            if ((--max) == 0)
                goto err;
        }

        l <<= 7L;
        l |= (*(p++)) & 0x7f;
        tag = (int)l;
    } else {
        tag = i;
        p++;
        if ((--max) == 0)
            goto err;
    }
    *ptag = tag;
    *pclass = xclass;
    if (!func_00B9F0E0(&p, &inf, plength, (int)max))
        goto err;
    *pp = p;
    return ret | inf;
err:
    func_00BB3380(13, 107, 120, (void *)0, 0);

    return 0x80;
}
