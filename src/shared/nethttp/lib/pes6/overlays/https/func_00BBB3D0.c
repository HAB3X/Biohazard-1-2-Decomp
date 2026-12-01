// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBB3D0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3380 ERR_put_error
#define func_00BBB3D0 load_iv

extern void func_00BB3380(int lib, int func, int reason, char *file, int line);


// src: PES6 src/overlays/https/func_00BBB3D0.c func_00BBB3D0
int func_00BBB3D0(unsigned char **fromp, unsigned char *to, int num) {
    int v;
    int i;
    unsigned char *from;
    from = *fromp;
    for (i = 0; i < num; i++)
        to[i] = 0;

    num *= 2;
    for (i = 0; i < num; i++) {
        if (((*from) >= '0') && ((*from) <= '9'))
            v = (*from) - '0';
        else if (((*from) >= 'A') && ((*from) <= 'F'))
            v = ((*from) - 'A') + 10;
        else if (((*from) >= 'a') && ((*from) <= 'f'))
            v = ((*from) - 'a') + 10;
        else {
            func_00BB3380(9, 101, 103, (void *)0, 0);
            return 0;
        }
        from++;
        to[i / 2] |= v << ((long)((!(i & 1)) * 4));
    }

    *fromp = from;
    return 1;
}
