// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002B69A0_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B69A0.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { int buf[0x200]; int f800; int f804; char cwd[0x80]; int f888; int f88C; int f890; int f894; } MC2Cache69A0;
extern MC2Cache69A0 D_00268048[];
extern void* memcpy(void*, const void*, unsigned int);
extern char D_00223448[2];

/* Resets what the library remembers about both memory cards: nothing held in memory, the card still to be looked at,
   and the current folder back at the top ("/"). Runs when the library starts. Out: 1.
   Name: Sony's, from Viewtiful Joe's symbol list. sceMc2Init calls it.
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
        /* Copy the shared text "/" (the top folder) with its end mark: 2 bytes. */
        memcpy(D_00268048[i].cwd, D_00223448, 2);
    }
    return 1;
}
