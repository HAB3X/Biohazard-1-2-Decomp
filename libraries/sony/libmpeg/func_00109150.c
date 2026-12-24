// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > func_00109150.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/libmpeg/func_00109150.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define __muldi3 __muldi3
#define F(p, o, T) (*(T *)((char *)(p) + (o)))
extern long __muldi3(long, long);

// src: SYPHON src/lib/libmpeg/func_00109150.c _getPtsDtsFlags
void _getPtsDtsFlags(void *m, void *pic, long *pts, long *dts, long *flags) __asm__("_pictureTimeStamp");

/* Works out a decoded picture's time stamps: when it should be shown (`pts`) and when it was decoded (`dts`). The game
   uses them to keep picture and sound together. In: `m`, the decoder; `pic`, the picture; `pts`, `dts`, `flags`, where
   to put the stamps and the picture's details.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libmpeg/func_00109150.c _getPtsDtsFlags
void _getPtsDtsFlags(void *m, void *pic, long *pts, long *dts, long *flags) {
    int base, n, f, odd;

    /* Step 1. The show time. When the movie did not stamp this picture, work it out from the last known stamp, the
       time one picture lasts, and how many have passed. Otherwise use the picture's own. */
    if (F(m, 0x8C, int)) {
        if (F(pic, 0x18, long) < 0 && (base = F(m, 0x98, int)) >= 0) {
            n = F(m, 0xA0, long);
            f = F(m, 0xA8, int);
            odd = (n & 1) & ((f & 1) & (F(m, 0x90, long) & 1));
            *pts = base + ((int)(__muldi3(F(m, 0x90, long), n) >> 1) + odd);
            if ((n & 1) & F(m, 0x90, long))
                F(m, 0xA8, int) = f + 1;
        } else {
            *pts = F(pic, 0x18, long);
        }
    } else {
        *pts = F(pic, 0x18, long);
    }
    /* Step 2. A time the game supplied by hand takes over, once. */
    if (F(m, 0x110, int) == 2 && F(m, 0x108, long) >= 0) {
        *pts = F(m, 0x108, long);
        F(m, 0x110, int) = 0;
        F(m, 0x108, long) = -1;
    }
    /* Step 3. The decode time is the picture's own. */
    *dts = F(pic, 0x20, long);
    /* Step 4. Pack the picture's kind, field order and other details into one number. */
    *flags = (((long)F(pic, 0x34, int) << 8 | (long)F(pic, 0x40, int) << 5)
              | ((long)F(pic, 0x30, int) << 3 | (long)F(pic, 0x38, int) << 7))
             | ((long)F(pic, 0x2C, int) | (long)F(pic, 0x3C, int) << 6);
}

