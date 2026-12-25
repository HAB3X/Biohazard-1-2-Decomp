// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002BB928_f2.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/func_002BB928.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. Its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define _sceMcCoreChangeSocketTypeDbc2Mc func_00188758
typedef struct { int used; int id; char pad[0x1C]; } SBB928;  /* Outbreak's socket entry is 0x24 bytes (the donor's 0x1C) */
extern SBB928 D_0027D048[];

/* Finds which of the memory card library's two connection records belongs to a controller-port connection. In: `id`,
   the controller-port connection's number. Out: 0 or 1, or -1 when neither matches.
   sceMc2SearchSocket calls it.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BB928.c _sceMcCoreChangeSocketTypeDbc2Mc (with Outbreak's socket entry size)
int _sceMcCoreChangeSocketTypeDbc2Mc(int id) {
    int i;
    for (i = 0; i < 2; i++)
        if (D_0027D048[i].used && D_0027D048[i].id == id) return i;
    return -1;
}
