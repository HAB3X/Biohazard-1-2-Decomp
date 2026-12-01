// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB8570.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB8570 OBJ_bsearch


// src: PES6 src/overlays/https/func_00BB8570.c func_00BB8570
char *func_00BB8570(char *key, char *base, int num, int size, int (*cmp)()) {
    int l;
    int h;
    int i;
    int c;
    char *p;
    if (num == 0)
        return (void *)0;
    l = 0;
    h = num;
    while (l < h) {
        i = (l + h) / 2;
        p = &base[i * size];
        c = (*cmp)(key, p);
        if (c < 0)
            h = i;
        else if (c > 0)
            l = i + 1;
        else
            return p;
    }

    return (void *)0;
}
