// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00188348.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { int v; int pad[6]; } EC788;
extern EC788 D_0026DDCC[];
extern int sceDbcGetConnection(int h);

// src: SYPHON src/lib/func_00188348.c func_00188348
int func_00188348(int i) {
    return sceDbcGetConnection(D_0026DDCC[i].v) != 3;
}
