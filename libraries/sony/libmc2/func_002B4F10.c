// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc2 > func_002B4F10.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B4F10.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
typedef struct { int a, b, c, d, e; char f; char pad[0x17]; } M2B4F10;
extern int D_00211F90;
extern int _sceMcCoreCreateSocket(M2B4F10 *, int);

/* Opens a connection to a memory card slot. The game needs one before it can look at or use the card there.
   In: `req`, the port and slot wanted; `x`, memory for the card's data. Out: the connection's number. 0x81018001
   library not started. 0x81010016 bad port or slot. 0x81010017 the connection could not be opened.
   Games: Both games; File 2 also has its own copy in run6_lib_mc2_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B4F10.c sceMc2CreateSocket
int sceMc2CreateSocket(int *req, int x) {
    M2B4F10 m;
    int r;
    /* Step 1. The library must be started; the port must be 2 or 3 and the slot 0. */
    if (D_00211F90 == 0) return 0x81018001;
    if ((unsigned int)(req[1] - 2) >= 2) return 0x81010016;
    if (req[2]) return 0x81010016;
    /* Step 2. Describe the connection to the layer below and open it. */
    m.c = req[1];
    m.e = req[3];
    m.d = 0;
    m.a = req[0] | 1;
    m.b = 2;
    m.f = 0;
    r = _sceMcCoreCreateSocket(&m, x);
    return r < 0 ? 0x81010017 : r;
}
