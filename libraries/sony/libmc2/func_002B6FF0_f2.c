// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002B6FF0_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6FF0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define _sceMcFatGetFreeClustSize func_00182E98
#define _sceMcFatReadFatData func_00182A70
typedef struct { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x88]; int f890; int f894; } MC2Cache;
typedef struct { char pad[0x170]; int f170; char pad2[0x10]; } MC2Super;
extern MC2Cache D_002772C8[];
extern MC2Super D_00216018[];
int __attribute__((weak, section(".dtors_drop"))) _sceMcFatReadFatData(int idx, int n, int *err);

/* Counts how many blocks (clusters, 1,024 bytes each) are free on a memory card. The save screens show this as the
   room left. In: `idx`, the card; `err`, where to put an error code. Out: the count.
   Looking at a card, creating a file and writing a file call it.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6FF0.c _sceMcFatGetFreeClustSize
int _sceMcFatGetFreeClustSize(int idx, int *err) {
    MC2Super *sb = &D_00216018[idx];
    int i;
    int cnt = 0;
    *err = 0;
    /* Go through the "which block follows which" table from the lowest block that might be free. An entry without the
       "in use" mark (0x80000000 added to it) is a free block. */
    for (i = D_002772C8[idx].f890; i < sb->f170; i++) {
        int v = _sceMcFatReadFatData(idx, i, err);
        if (*err) return 0;
        if (!(v & 0x80000000)) cnt++;
    }
    return cnt;
}
