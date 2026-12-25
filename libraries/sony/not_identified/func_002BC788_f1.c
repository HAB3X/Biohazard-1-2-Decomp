// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BC788_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/test_libmc2_dbc_connection_ready.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { int v; int pad[6]; } EC788;
extern EC788 D_0026DDCC[];
extern int sceDbcGetConnection(int h);

/* Says whether a memory card is still plugged in. In: `i`, the card connection. Out: 1 when something is plugged in, 0
   when not.
   Called by _sceMcFatGetInfo, _sceMcFatUnFormat, func_00183D48, _sceMcFatGetDir and _sceMcFatRename before each
   memory card job.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/test_libmc2_dbc_connection_ready.c test_libmc2_dbc_connection_ready
int test_libmc2_dbc_connection_ready(int i) {
    return sceDbcGetConnection(D_0026DDCC[i].v) != 3;
}
