// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002BAB88_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BAB88.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define _sceMcCoreWritePage func_00188138
#define _sceMcpWriteSysInfo func_00186CA8
typedef struct { int w[0x61]; } S2BAB88;
extern S2BAB88 D_00216018[];
extern char D_0027C840[];
extern void *memset(void *, int, unsigned int);
extern int _sceMcCoreWritePage(int, char *, int, int);

/* Writes a memory card's header back to its first page. In: `idx`, the card. Out: 1 when written, 0 on a card error.
   Formatting calls it.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BAB88.c _sceMcpWriteSysInfo
int _sceMcpWriteSysInfo(int idx) {
    memset(D_0027C840, 0xFF, 0x800);
    *(S2BAB88 *)D_0027C840 = D_00216018[idx];
    return _sceMcCoreWritePage(idx, D_0027C840, 0, 1) != 0;
}
