// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc2 > func_002B4FA8.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B4FA8.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
extern int D_00211F90;
extern int D_0025BA04;
extern int _sceMcCoreDeleteSocket(int);

/* Closes a memory card connection. In: `a`, its number. Out: 0 when closed. 0x81018001 library not started. 0x81010010
   a card job is running. 0x81018002 no such connection.
   Name: Sony's, from Viewtiful Joe's symbol list. The game calls it when it closes its card connections.
   Games: Both games; File 2 also has its own copy in run6_lib_mc2_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B4FA8.c sceMc2DeleteSocket
int sceMc2DeleteSocket(int a) {
    if (D_00211F90 == 0) return 0x81018001;
    if (D_0025BA04) return 0x81010010;
    return _sceMcCoreDeleteSocket(a) ? 0 : 0x81018002;
}
