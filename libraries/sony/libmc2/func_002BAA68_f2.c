// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002BAA68_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BAA68.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define _sceMcCoreReadPage2 func_00187F80
#define _sceMcpReadSysInfo func_00186B90
typedef struct { int w[0x61]; } S2BAA68;
extern S2BAA68 D_00216018[];
extern char D_0027C840[];
extern int _sceMcCoreReadPage2(int, char *, int, int, int);

/* Reads a memory card's header (its first page), which holds the format's name and version and where everything is on
   the card. In: `idx`, the card. Out: 1 when read, 0 on a card error.
   Looking at a card and formatting call it.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BAA68.c _sceMcpReadSysInfo
int _sceMcpReadSysInfo(int idx) {
    if (!_sceMcCoreReadPage2(idx, D_0027C840, 0, 1, 0)) return 0;
    D_00216018[idx] = *(S2BAA68 *)D_0027C840;
    return 1;
}
