// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BB9C8_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BB9C8.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

typedef struct { int x8; int xC; int x10; int x14; } Sub;

typedef struct { int used; int sock; Sub s; int x18; } SBBBB0;

typedef struct { int x0, x4, x8, xC, x10, x14, x18, x1C, x20, x24; } PBBBB0;

typedef struct { int gen; int x4; int x8; unsigned char b[0x74]; } E2BB520;

extern SBBBB0 D_0026DDC8[];

extern PBBBB0 D_0026DE00;

extern char D_0026FE80[];

extern int D_002122A4;

extern int sceDbcGetConnection(int);

extern void *memset(void *, int, unsigned int);

extern void SyncDCache(void *, void *);

extern int sceDbcSendData3(int, int, void *, void *, void *);

extern void sceMc2SifCallback(void);

extern E2BB520 *SyncDma(int);

/* Asks a memory card for its measurements: how big a page is, how many pages make an erase-block, and how many pages
   it has. Everything else the library does with the card is worked out from these.
   In: `i`, the card connection; `dst`, where to put the measurements. Out: 1 when read, 0 when no card answers.
   Name: Sony's, from Viewtiful Joe's symbol list. Its only caller is func_001865E0, the card code that reads a
   card's measurements when it looks at a card.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BB9C8.c _sceMcCoreGetCardSpec
int _sceMcCoreGetCardSpec(int i, Sub *dst)  {
    int l;
    E2BB520 *r;
    /* Step 1. Nothing plugged in: give up. */
    if (sceDbcGetConnection(D_0026DDC8[i].sock) == 3) return 0;
    /* Step 2. Build an empty request and clear the answer area. */
    l = 0x2080;
    D_0026DE00.x8 = 0;
    D_0026DE00.xC = 0;
    D_0026DE00.x10 = 0;
    D_0026DE00.x14 = 0;
    D_0026DE00.x18 = 0;
    D_0026DE00.x1C = 0;
    D_0026DE00.x20 = 0;
    D_0026DE00.x24 = 0;
    memset(D_0026FE80, 0, 0x100);
    SyncDCache(D_0026FE80, D_0026FE80 + 0xFF);
    /* Step 3. Send card command 3, trying until the controller-port layer takes it, and wait for the answer. */
    D_002122A4 = 3;
    while (sceDbcSendData3(D_0026DDC8[i].sock, D_002122A4, &l, &D_0026DE00, sceMc2SifCallback) != 1);
    r = SyncDma(D_0026DDC8[i].sock);
    /* Step 4. Read the three measurements out of the answer's bytes, keep them in the connection's record, and hand a
       copy back. */
    if (r->x8 == 0) return 0;
    D_0026DDC8[i].s.x8 = r->b[0] + (r->b[1] << 8);
    D_0026DDC8[i].s.xC = r->b[2] + (r->b[3] << 8);
    D_0026DDC8[i].s.x10 = r->b[4] + (r->b[5] << 8) + (r->b[6] << 16) + (r->b[7] << 24);
    D_0026DDC8[i].s.x14 = 1;
    *dst = D_0026DDC8[i].s;
    return 1;
}
