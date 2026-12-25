// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BB690_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BB690.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { int count, max_count, init_count, wait_threads, attr, option; } P2BB690;
typedef struct { int x0, x4, x8, xC, x10, x14, x18; } E2BB690;
extern int D_002122A0;
extern int D_0026DDC0[];
extern E2BB690 D_0026DDC8[];
extern int CreateSema(P2BB690 *);

/* Starts the lowest layer of the memory card library: makes its two locks and gives both card slots the standard card
   measurements (512-byte pages, 16 pages to an erase-block, 16,384 pages). Out: 1.
   Name: Sony's, from Viewtiful Joe's symbol list. sceMc2Init calls it.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BB690.c _sceMcCoreInit
int _sceMcCoreInit(void) {
    P2BB690 p;
    int i;
    D_002122A0 = 0;
    p.init_count = 0;
    p.max_count = 0x7F;
    p.option = 0;
    D_0026DDC0[0] = CreateSema(&p);
    p.max_count = 0x7F;
    p.init_count = 0;
    p.option = 0;
    D_0026DDC0[1] = CreateSema(&p);
    for (i = 0; i < 2; i++) {
        D_0026DDC8[i].x0 = 0;
        D_0026DDC8[i].x8 = 0x200;
        D_0026DDC8[i].xC = 0x10;
        D_0026DDC8[i].x10 = 0x4000;
    }
    return 1;
}
