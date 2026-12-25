// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002B8070_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B8070.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */


typedef struct { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x84]; int f88C; int f890; int f894; } MC2Cache;

extern MC2Cache D_00268048[];

extern const char D_00223448[];

extern int test_libmc2_dbc_connection_ready(int);

extern int func_001865E0(int, int *);

extern int _sceMcCoreBlockErase(int, int);

/* Wipes a memory card completely, formatting and all. In: `idx`, the card. Out: 0 when wiped. 0x81010013 when nothing
   answers. 0x8101006F when the card cannot be read or erased.
   The card worker (basic_thread) runs it for the "wipe the formatting" job; no game screen asks for that job.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B8070.c _sceMcFatUnFormat
int _sceMcFatUnFormat(int idx)  {
    int info[4];
    int i, n;
    /* Step 1. Check something is plugged in and read the card's basic numbers. */
    if (!test_libmc2_dbc_connection_ready(idx)) return 0x81010013;
    if (!func_001865E0(idx, info)) return 0x8101006F;
    /* Step 2. Forget everything remembered about the card. */
    D_00268048[idx].f894 = 0;
    D_00268048[idx].f800 = -1;
    D_00268048[idx].f804 = -1;
    D_00268048[idx].f890 = 0;
    D_00268048[idx].f88C = 0;
    __builtin_memcpy(D_00268048[idx].cwd, D_00223448, 2);
    /* Step 3. Erase every erase-block of the card in turn (the card can only be wiped a group of pages at a time;
       that group is an erase-block). */
    n = info[2] / info[1];
    for (i = 0; i < n; i++) {
        if (!_sceMcCoreBlockErase(idx, i)) return 0x8101006F;
    }
    return 0;
}
