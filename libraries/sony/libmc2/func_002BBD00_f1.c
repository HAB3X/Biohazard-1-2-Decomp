// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BBD00_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BBD00.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { int x0, x4, x8, xC, x10, x14, x18; } E2BBD00;
extern E2BBD00 D_0026DDC8[];
extern char D_0026FE80[];
extern char D_0026DE00[];
extern int D_002122A4;
extern int sceDbcGetConnection(int);
extern void *memset(void *, int, unsigned int);
extern void SyncDCache(char *, char *);
extern int sceDbcSendData3(int, int, int *, char *, void (*)(void));
extern void sceMc2SifCallback(void);
extern char *SyncDma(int);

/* Asks whether the card in a slot has been changed since the last time this was asked. In: `i`, the card connection.
   Out: non-zero when it is a new card; 0 when it is the same one or nothing answers.
   Name: Sony's, from Viewtiful Joe's symbol list. delegate_libmc2_card_device_status_query calls it.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BBD00.c _sceMcCoreCheckNewCard
int _sceMcCoreCheckNewCard(int i) {
    int hdr[4];
    /* Step 1. Nothing plugged in: give up. */
    if (sceDbcGetConnection(D_0026DDC8[i].x4) == 3) return 0;
    /* Step 2. Send card command 12, trying until the controller-port layer takes it. */
    hdr[0] = 0x2080;
    memset(D_0026FE80, 0, 0x100);
    SyncDCache(D_0026FE80, D_0026FE80 + 0xFF);
    D_002122A4 = 0xC;
    while (sceDbcSendData3(D_0026DDC8[i].x4, D_002122A4, hdr, D_0026DE00, sceMc2SifCallback) != 1)
        ;
    /* Step 3. Wait for the answer and read its yes-or-no. */
    return *(int *)(SyncDma(D_0026DDC8[i].x4) + 8) != 0;
}
