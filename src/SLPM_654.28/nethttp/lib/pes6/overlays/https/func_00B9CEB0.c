// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9CEB0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9CEB0 d2i_ASN1_BOOLEAN
#define func_00B9EFB0 ASN1_get_object
#define func_00BB3380 ERR_put_error

extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
extern int func_00B9EFB0(unsigned char **pp, long *plength, int *ptag, int *pclass, long omax);


// src: PES6 src/overlays/https/func_00B9CEB0.c func_00B9CEB0
int func_00B9CEB0(int *a, unsigned char **pp, long length) {
    int ret = -1;
    unsigned char *p;
    long len;
    int inf;
    int tag;
    int xclass;
    int i = 0;
    p = *pp;
    inf = func_00B9EFB0(&p, &len, &tag, &xclass, length);
    if (inf & 0x80) {
        i = 101;
        goto err;
    }
    if (tag != 1) {
        i = 117;
        goto err;
    }
    if (len != 1) {
        i = 108;
        goto err;
    }
    ret = (int)(*(p++));
    if (a != ((void *)0))
        *a = ret;
    *pp = p;
    return ret;
err:
    func_00BB3380(13, 125, i, (void *)0, 0);

    return ret;
}
