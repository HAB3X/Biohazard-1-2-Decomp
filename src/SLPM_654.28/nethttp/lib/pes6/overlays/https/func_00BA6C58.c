// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA6C58.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA6C58 bn_sub_words


// src: PES6 src/overlays/https/func_00BA6C58.c func_00BA6C58
unsigned long func_00BA6C58(unsigned long *r, unsigned long *a, unsigned long *b, int n) {
    unsigned long t1;
    unsigned long t2;
    int c = 0;

    if (n <= 0)
        return (unsigned long)0;
    for (;;) {
        t1 = a[0];
        t2 = b[0];
        r[0] = (t1 - t2) - c;
        if (t1 != t2)
            c = t1 < t2;
        if ((--n) <= 0)
            break;
        t1 = a[1];
        t2 = b[1];
        r[1] = (t1 - t2) - c;
        if (t1 != t2)
            c = t1 < t2;
        if ((--n) <= 0)
            break;
        t1 = a[2];
        t2 = b[2];
        r[2] = (t1 - t2) - c;
        if (t1 != t2)
            c = t1 < t2;
        if ((--n) <= 0)
            break;
        t1 = a[3];
        t2 = b[3];
        r[3] = (t1 - t2) - c;
        if (t1 != t2)
            c = t1 < t2;
        if ((--n) <= 0)
            break;
        a += 4;
        b += 4;
        r += 4;
    }

    return c;
}
