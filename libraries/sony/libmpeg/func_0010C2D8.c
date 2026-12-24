// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > func_0010C2D8.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libmpeg/func_0010C2D8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define UNCACHED(p) (((unsigned int)(p) & 0x0fffffff) | 0x20000000)


/* Divides the decoder's picture memory among the pictures it keeps while decoding, each with a brightness part and two
   colour parts. The first two pictures share the start of the memory; the third starts further in. In: nine places to
   store the addresses; `y`, `cb`, `cr`, the memory for each part; `w`, `h`, the picture's size.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libmpeg/func_0010C2D8.c _initRefImages
void _initRefImages(int *p0, int *p1, int *p2, int *p3, int *p4, int *p5,
                    int *p6, int *p7, int *p8, char *y, char *cb, char *cr,
                    int w, int h) {
    int n;
    int a, b, c;
    *p0 = UNCACHED(y);
    *p1 = UNCACHED(cb);
    *p2 = UNCACHED(cr);
    *p3 = UNCACHED(y);
    *p4 = UNCACHED(cb);
    *p5 = UNCACHED(cr);
    n = w * h / 512;
    a = n * 384; a += (int)y;
    b = n * 384; b += (int)cb;
    c = n * 384; c += (int)cr;
    *p6 = UNCACHED(a);
    *p7 = UNCACHED(b);
    *p8 = UNCACHED(c);
}
