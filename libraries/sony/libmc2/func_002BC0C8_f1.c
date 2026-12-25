// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BC0C8_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BC0C8.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

typedef struct { int x8; int xC; int x10; int x14; } Sub;

typedef struct { int used; int sock; Sub s; int x18; } SBBBB0;

typedef struct { int x0, x4, x8, xC, x10, x14, x18, x1C, x20, x24; } PBBBB0;

typedef struct { int gen; int x4; int x8; } E2BB520;

extern SBBBB0 D_0026DDC8[];

extern PBBBB0 D_0026DE00;

extern char D_0026FE80[];

extern int D_002122A4;

extern int sceDbcGetConnection(int);

extern void *memset(void *, int, unsigned int);

extern int sceDbcSendData3(int, int, void *, void *, void *);

extern void sceMc2SifCallback(void);

extern void *memcpy(void *, const void *, unsigned int);

extern char D_0026FF00[];

extern int scePrintf(const char *, ...);

extern E2BB520 *SyncDmaForRead(int);

extern char D_002234B8[];

extern void SyncDCache(void *, void *);

/* Reads pages from a memory card. A page is the card's smallest unit, 512 bytes on a standard card. Every load from a
   card ends up here.
   In: `i`, the card connection; `buf`, where to put the data; `sec`, the first page; `n`, how many; `x`, an option
   passed to the driver. Out: `n` when read, 0 on failure.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BC0C8.c _sceMcCoreReadPage2
int _sceMcCoreReadPage2(int i, char *buf, int sec, int n, int x)  {
    struct { int a; char *b; } l;
    char *src;
    int k;
    l.b = buf;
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
    D_0026DE00.x24 = x;
    /* Step 3. Send card command 1, trying until it is taken, and wait for the pages to arrive. */
    l.a = 0x2080;
    memset(D_0026FE80, 0, 0x100);
    D_002122A4 = 1;
    while (sceDbcSendData3(D_0026DDC8[i].sock, D_002122A4, &l, &D_0026DE00, sceMc2SifCallback) != 1)
        scePrintf(D_002234B8 /* "SendDataHoge\n" */);
    if (SyncDmaForRead(D_0026DDC8[i].sock)->x8 == 0) return 0;
    /* Step 4. Copy the pages from the arrival area to the caller, one page at a time, refreshing the processor's fast
       copy of each first. */
    src = D_0026FF00;
    buf = l.b;
    for (k = 0; k < n; k++) {
        SyncDCache(src, src + D_0026DE00.x8);
        memcpy(buf, src, D_0026DE00.x8);
        src += D_0026DE00.x8;
        buf += D_0026DE00.x8;
    }
    return n;
}
