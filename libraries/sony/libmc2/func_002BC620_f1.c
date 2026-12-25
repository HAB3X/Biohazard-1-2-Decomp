// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BC620_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BC620.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

typedef struct { int x8; int xC; int x10; int x14; } Sub;

typedef struct { int used; int sock; Sub s; int x18; } SBBBB0;

typedef struct { int x0, x4, x8, xC, x10, x14, x18, x1C, x20, x24; char data[0x2000]; } PBBBB0;

typedef struct { int gen; int x4; int x8; } E2BB520;

extern SBBBB0 D_0026DDC8[];

extern PBBBB0 D_0026DE00;

extern char D_0026FE80[];

extern int D_002122A4;

extern int sceDbcGetConnection(int);

extern void *memset(void *, int, unsigned int);

extern int sceDbcSendData3(int, int, void *, void *, void *);

extern void sceMc2SifCallback(void);

extern E2BB520 *SyncDma(int);

extern void SyncDCache(void *, void *);

/* Erases one erase-block of a memory card (card command 9). A card's memory must be erased, a block at a time, before
   it can be written again. In: `i`, the card connection; `a`, which block. Out: 1 when erased, 0 on failure.
   Name: Sony's, from Viewtiful Joe's symbol list. Wiping a card's formatting calls it.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BC620.c _sceMcCoreBlockErase
int _sceMcCoreBlockErase(int i, int a)  {
    int l;
    /* Step 1. Nothing plugged in: give up. */
    if (sceDbcGetConnection(D_0026DDC8[i].sock) == 3) return 0;
    /* Step 2. Fill in the request: the card's measurements and the block's number. */
    D_0026DE00.x0 = 0;
    D_0026DE00.x4 = 1;
    D_0026DE00.x8 = D_0026DDC8[i].s.x8;
    D_0026DE00.xC = D_0026DDC8[i].s.xC;
    D_0026DE00.x10 = D_0026DDC8[i].s.x10;
    D_0026DE00.x1C = 0;
    D_0026DE00.x20 = a;
    /* Step 3. Send it, trying until it is taken, and wait for the driver to say it worked. */
    l = 0x2080;
    memset(D_0026FE80, 0, 0x100);
    SyncDCache(D_0026FE80, D_0026FE80 + 0xFF);
    D_002122A4 = 9;
    while (sceDbcSendData3(D_0026DDC8[i].sock, D_002122A4, &l, &D_0026DE00, sceMc2SifCallback) != 1);
    return SyncDma(D_0026DDC8[i].sock)->x8 != 0;
}
