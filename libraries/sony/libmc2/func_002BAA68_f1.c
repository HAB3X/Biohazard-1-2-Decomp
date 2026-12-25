// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BAA68_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BAA68.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { int w[0x61]; } S2BAA68;
extern S2BAA68 D_00211F98[];
extern char D_0026D5C0[];
extern int _sceMcCoreReadPage2(int, char *, int, int, int);

/* Reads a memory card's header (its first page), which holds the format's name and version and where everything is on
   the card. In: `idx`, the card. Out: 1 when read, 0 on a card error.
   Name: Sony's, from Viewtiful Joe's symbol list. Reading a card's details and formatting a card call it.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BAA68.c _sceMcpReadSysInfo
int _sceMcpReadSysInfo(int idx) {
    if (!_sceMcCoreReadPage2(idx, D_0026D5C0, 0, 1, 0)) return 0;
    D_00211F98[idx] = *(S2BAA68 *)D_0026D5C0;
    return 1;
}
