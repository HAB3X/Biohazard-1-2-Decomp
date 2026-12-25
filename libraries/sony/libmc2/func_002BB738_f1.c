// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BB738_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BB738.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
extern int D_0026DDC0[];
extern void DeleteSema(int);

/* Shuts down the lowest layer of the memory card library by deleting its two locks. Out: 1.
   Name: Sony's, from Viewtiful Joe's symbol list. sceMc2End calls it.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BB738.c _sceMcCoreEnd
int _sceMcCoreEnd(void) {
    if (D_0026DDC0[0] >= 0) DeleteSema(D_0026DDC0[0]);
    if (D_0026DDC0[1] >= 0) DeleteSema(D_0026DDC0[1]);
    return 1;
}
