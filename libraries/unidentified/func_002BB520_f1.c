// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > unidentified > func_002BB520_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BB520.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define func_002BC808 wait_libmc2_shared_work_dispatch_semaphore_second_entry
typedef struct { int gen; int x4; int x8; char pad[0x74]; } E2BB520;
extern E2BB520 D_0026FE80[];
extern int D_002122A0;
extern void func_002BC808(void);
extern void SyncDCache(void *, void *);
extern int sceDbcGetConnection(int);

/* Waits for the memory card driver's answer to a request and picks it up. The driver has two answer areas and uses
   them in turn; the newer one is the answer. In: `a`, the card connection. Out: the answer; when neither area is new,
   the first area with its result set to 0.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BB520.c SyncDma
E2BB520 *SyncDma(int a) {    E2BB520 *p = D_0026FE80;
    E2BB520 *q;
    int g0;
    /* Step 1. Wait for the request to finish, and make sure the processor sees the fresh contents of the answer areas. */
    D_002122A0 = 0;
    func_002BC808();
    SyncDCache(p, (char *)p + 0xFF);
    g0 = p->gen;
    q = p + 1;
    /* Step 2. Each area carries a running number; take the area whose number is the higher and newer than the last one
       seen. */
    if (g0 > D_002122A0 && g0 > q->gen) {
        D_002122A0 = g0;
        return p;
    }
    if (q->gen > D_002122A0 && q->gen > g0) {
        D_002122A0 = q->gen;
        return &D_0026FE80[1];
    /* Step 3. Neither is new: report failure in the first area. */
    }    if (sceDbcGetConnection(a) == 3) {
        p->x8 = 0;
        return p;
    }
    p->x8 = 0;
    return p;
}
