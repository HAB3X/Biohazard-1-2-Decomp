// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002B6D60_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6D60.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define _sceMcFatFlushFatCache func_001829E0
#define _sceMcFatWriteFatData func_00182C38

typedef struct { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x8C]; int f894; } MC2Cache;

extern MC2Cache D_002772C8[];

extern int func_001828C0(int, int, int *);

extern int _sceMcFatFlushFatCache(int idx);

extern int func_00186DC8(int, void *, int, int);

/* Changes one entry of the card's "which block follows which" table. The change is made in the piece held in memory
   and written to the card later.
   In: `idx`, the card; `n`, the entry; `val`, its new value; `err`, where to put an error code. Out: 1 when changed, 0
   on a card error.
   The card code calls it when it gives a file a new block, frees a file's blocks (deleting) or lays out a new card
   (formatting).
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6D60.c _sceMcFatWriteFatData
int _sceMcFatWriteFatData(int idx, int n, int val, int *err)  {
    /* Step 1. Which piece of the table holds this entry, and where in the piece. */
    int lo = n % 256;
    int sec = func_001828C0(idx, n, err);
    if (*err) return 0;
    /* Step 2. If a different piece is in memory, write that one back and read the right one. */
    if (D_002772C8[idx].f800 != sec) {
        if (!_sceMcFatFlushFatCache(idx)) { *err = 0x8101006F; return 0; }
        if (!func_00186DC8(idx, D_002772C8[idx].buf2, sec, 1)) { *err = 0x8101006F; return 0; }
        D_002772C8[idx].f800 = sec;
    }
    /* Step 3. Change the entry and mark the piece as changed. */
    D_002772C8[idx].buf2[lo] = val;
    D_002772C8[idx].f894 = 1;
    *err = 0;
    return 1;
}
