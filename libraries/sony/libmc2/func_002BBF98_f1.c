// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BBF98_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BBF98.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { int a; int h; int b, c, d, e, f; } E2BBF98;
typedef struct { int a, b; } O2BBF98;
typedef struct { int a, b, n; O2BBF98 v; } R2BBF98;
extern E2BBF98 D_0026DDC8[];
extern char D_0026FE80[], D_0026DE00[];
extern int D_002122A4;
extern int sceDbcGetConnection(int);
extern void *memset(void *, int, unsigned int);
extern int sceDbcSendData3(int, int, void *, void *, void *);
extern void sceMc2SifCallback();
extern R2BBF98 *SyncDma(int);

/* Reads the console's clock through the memory card driver (card command 10). Saves are stamped with it. In: `idx`,
   the card connection; `out`, where to put the date and time. Out: non-zero when read, 0 when not.
   Name: Sony's, from Viewtiful Joe's symbol list. Creating a file, writing a file and formatting call it.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BBF98.c _sceMcCoreReadClock
int _sceMcCoreReadClock(int idx, O2BBF98 *out) {
    int cmd[4];
    R2BBF98 *r;
    /* Step 1. Nothing plugged in: give up. */
    if (sceDbcGetConnection(D_0026DDC8[idx].h) == 3) return 0;
    /* Step 2. Send card command 10, trying until the controller-port layer takes it. */
    cmd[0] = 0x2080;
    memset(D_0026FE80, 0, 0x100);
    D_002122A4 = 10;
    while (sceDbcSendData3(D_0026DDC8[idx].h, D_002122A4, cmd, D_0026DE00, sceMc2SifCallback) != 1);
    /* Step 3. Wait for the answer. None: give up. Otherwise copy out the date and time. */
    r = SyncDma(D_0026DDC8[idx].h);
    if (r->n == 0) return 0;
    *out = r->v;
    return r->n;
}
