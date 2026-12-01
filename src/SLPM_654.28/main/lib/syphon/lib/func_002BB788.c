// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00187348.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { int used; char pad[0x18]; } SBB788;
extern SBB788 D_0026DDC8[];

// src: SYPHON src/lib/func_00187348.c func_00187348
int func_00187348(void) {
    int i;
    for (i = 0; i < 2; i++)
        if (D_0026DDC8[i].used == 0) return i;
    return -1;
}
