// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BAB88_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BAB88.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { int w[0x61]; } S2BAB88;
extern S2BAB88 D_00211F98[];
extern char D_0026D5C0[];
extern void *memset(void *, int, unsigned int);
extern int _sceMcCoreWritePage(int, char *, int, int);

/* Writes a memory card's header back to its first page. In: `idx`, the card. Out: 1 when written, 0 on a card error.
   Name: Sony's, from Viewtiful Joe's symbol list. Formatting a card calls it.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BAB88.c _sceMcpWriteSysInfo
int _sceMcpWriteSysInfo(int idx) {
    memset(D_0026D5C0, 0xFF, 0x800);
    *(S2BAB88 *)D_0026D5C0 = D_00211F98[idx];
    return _sceMcCoreWritePage(idx, D_0026D5C0, 0, 1) != 0;
}
