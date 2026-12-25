// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BBBB0_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BBBB0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { int x8; int xC; int x10; int x14; } Sub;
typedef struct { int used; int sock; Sub s; int x18; } SBBBB0;
typedef struct { int x0, x4, x8, xC, x10, x14, x18, x1C, x20, x24; } PBBBB0;
typedef struct { int a; void *b; } LBBBB0;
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

/* Sends the memory card driver (on the second processor) its command 4 with the card's measurements, and gives the
   answer's result. The card library uses it when it sets up a card. What the driver does with command 4 is not shown
   here. Its own name is still its place in memory (Sony's name is not known). In: `i`, the card connection. Out: the
   result, or 0 when nothing is plugged in.
   Called by delegate_libmc2_card_geometry_probe.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_00187770.c func_00187770
int func_00187770(int i) {
    LBBBB0 l;
    int n;
    /* Step 1. Nothing plugged in (connection state 3): give up. */
    if (sceDbcGetConnection(D_0026DDC8[i].sock) == 3) return 0;
    /* Step 2. Fill in the request from the connection's record: three of the card's sizes, then the third divided by
       the second (how many of the larger pieces the card has) less 1 and less 2: the numbers of its last two such
       pieces. */
    D_0026DE00.x8 = D_0026DDC8[i].s.x8;
    D_0026DE00.xC = D_0026DDC8[i].s.xC;
    D_0026DE00.x10 = D_0026DDC8[i].s.x10;
    D_0026DE00.x14 = D_0026DDC8[i].s.x10 / D_0026DDC8[i].s.xC - 1;
    D_0026DE00.x18 = D_0026DDC8[i].s.x10 / D_0026DDC8[i].s.xC - 2;
    /* Step 3. Send it, trying until it is taken, and wait for the answer. The send carries a fixed command word,
       0x2080 (what its parts stand for is not known yet); the command number 4 is stored where the answer step reads
       it. */
    l.a = 0x2080;
    memset(D_0026FE80, 0, 0x100);
    D_002122A4 = 4;
    while (sceDbcSendData3(D_0026DDC8[i].sock, D_002122A4, &l, &D_0026DE00, sceMc2SifCallback) != 1);
    return SyncDma(D_0026DDC8[i].sock)->x8;
}
