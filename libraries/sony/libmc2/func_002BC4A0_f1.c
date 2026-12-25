// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BC4A0_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BC4A0.c.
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

/* Writes the data of the last write again, to other pages of the card (card command 11). Used when the same contents
   go to many pages, as in formatting. In: `i`, the card connection; `sec`, the first page; `n`, how many. Out: `n`
   when written, 0 on failure.
   Name: from Syphon Filter's decomp. No code in the game calls it directly; it comes with the library.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BC4A0.c _sceMcCoreWriteSameData
int _sceMcCoreWriteSameData(int i, int sec, int n)  {
    int l;
    /* Step 1. Nothing plugged in: give up. */
    if (sceDbcGetConnection(D_0026DDC8[i].sock) == 3) return 0;
    /* Step 2. Fill in the request: which pages, and the card's measurements. */
    D_0026DE00.x0 = sec;
    D_0026DE00.x4 = n;
    D_0026DE00.x8 = D_0026DDC8[i].s.x8;
    D_0026DE00.xC = D_0026DDC8[i].s.xC;
    D_0026DE00.x10 = D_0026DDC8[i].s.x10;
    D_0026DE00.x14 = D_0026DDC8[i].s.x10 / D_0026DDC8[i].s.xC - 1;
    D_0026DE00.x18 = D_0026DDC8[i].s.x10 / D_0026DDC8[i].s.xC - 2;
    D_0026DE00.x1C = 0;
    D_0026DE00.x20 = 0;
    D_0026DE00.x24 = D_0026DDC8[i].s.x14;
    /* Step 3. Send it, trying until it is taken, and wait for the driver to say it worked. */
    l = 0x2080;
    memset(D_0026FE80, 0, 0x100);
    D_002122A4 = 0xB;
    while (sceDbcSendData3(D_0026DDC8[i].sock, D_002122A4, &l, &D_0026DE00, sceMc2SifCallback) != 1);
    if (SyncDma(D_0026DDC8[i].sock)->x8 == 0) return 0;
    return n;
}
