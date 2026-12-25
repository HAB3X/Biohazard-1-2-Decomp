// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc2 > func_002BB660.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/func_002BB660.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. Its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
extern void iSignalSema(int a);
extern int D_0026DDC4;

/* Runs when the second processor has finished sending or fetching memory card data. Wakes the card library's worker,
   which was waiting for that.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BB660.c sceMc2SifCallback
void sceMc2SifCallback(void) {
    iSignalSema(D_0026DDC4);
    __asm__ __volatile__("sync");
    __asm__ __volatile__("ei");
}
