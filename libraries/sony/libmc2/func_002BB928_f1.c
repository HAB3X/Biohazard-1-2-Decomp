// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BB928_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BB928.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { int used; int id; char pad[0x14]; } SBB928;
extern SBB928 D_0026DDC8[];

/* Finds which of the memory card library's two connection records belongs to a controller-port connection. In: `id`,
   the controller-port connection's number. Out: 0 or 1, or -1 when neither matches.
   Name: Sony's, from Viewtiful Joe's symbol list. sceMc2SearchSocket calls it.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BB928.c _sceMcCoreChangeSocketTypeDbc2Mc
int _sceMcCoreChangeSocketTypeDbc2Mc(int id) {
    int i;
    for (i = 0; i < 2; i++)
        if (D_0026DDC8[i].used && D_0026DDC8[i].id == id) return i;
    return -1;
}
