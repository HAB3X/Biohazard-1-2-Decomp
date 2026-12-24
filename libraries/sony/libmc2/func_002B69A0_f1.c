// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002B69A0_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B69A0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { int buf[0x200]; int f800; int f804; char cwd[0x80]; int f888; int f88C; int f890; int f894; } MC2Cache69A0;
extern MC2Cache69A0 D_00268048[];
extern void* memcpy(void*, const void*, unsigned int);
extern char D_00223448[2];

/* Resets what the library remembers about both memory cards: nothing held in memory, the card still to be looked at,
   and the current folder back at the top ("/"). Runs when the library starts. Out: 1.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B69A0.c _sceMcFatInit
int _sceMcFatInit(void) {
    int i;
    for (i = 0; i < 2; i++) {
        D_00268048[i].f800 = -1;
        D_00268048[i].f804 = -1;
        D_00268048[i].f894 = 0;
        D_00268048[i].f888 = 1;
        D_00268048[i].f88C = 0;
        D_00268048[i].f890 = 0;
        /* Reuse the shared root-directory string, including its terminator. */
        memcpy(D_00268048[i].cwd, D_00223448, 2);
    }
    return 1;
}
