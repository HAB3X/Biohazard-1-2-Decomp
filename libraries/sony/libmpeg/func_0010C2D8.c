// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > func_0010C2D8.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libmpeg/func_0010C2D8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* The uncached form of an address (top bits 0x2): writes through it go straight to memory, not into the processor's
   cache. */
#define UNCACHED(p) (((unsigned int)(p) & 0x0fffffff) | 0x20000000)


/* Divides the decoder's picture memory among the pictures it keeps while decoding, each with a brightness part and two
   colour parts. The first two pictures share the start of the memory; the third starts further in. In: `p0` to `p8`,
   where to store the nine addresses (p0-p2 the first picture's brightness and two colour parts, p3-p5 the second's,
   p6-p8 the third's); `y`, `cb`, `cr`, the memory for each part; `w`, `h`, the picture's size in dots.
   _initSeq calls it when a film starts, once its picture size is known.
   Name: Sony's, from Monster Hunter's symbol list.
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
    /* The third starts half a picture in: w * h / 256 is the number of 16-by-16 blocks, so / 512 is half of them; each
       block takes 384 bytes. */
    n = w * h / 512;
    a = n * 384; a += (int)y;
    b = n * 384; b += (int)cb;
    c = n * 384; c += (int)cr;
    *p6 = UNCACHED(a);
    *p7 = UNCACHED(b);
    *p8 = UNCACHED(c);
}
