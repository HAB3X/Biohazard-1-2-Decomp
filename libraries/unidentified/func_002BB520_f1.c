// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > unidentified > func_002BB520_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BB520.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
/* One answer area from the card driver, 128 bytes: `gen` its running number, `x8` the result (0: no answer). */
typedef struct { int gen; int x4; int x8; char pad[0x74]; } E2BB520;
extern E2BB520 D_0026FE80[];
extern int D_002122A0;          /* the last running number taken from an answer area */
extern void mc2_WaitForJobSignal(void);
extern void SyncDCache(void *, void *);
extern int sceDbcGetConnection(int);

/* Waits for the memory card driver's answer to a request and picks it up. The driver (the card's own small program)
   writes answers into two 128-byte areas in turn, each with a running number; the area with the higher number is the
   newer answer. In: `a`, the card connection. Out: the answer area; when neither number is above 0, the first area
   with its result set to 0 (no answer).
   Name: Sony's, from Viewtiful Joe's symbol list.
   The game reaches it during every save or load, while the card worker waits for the card.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BB520.c SyncDma
E2BB520 *SyncDma(int a) {
    E2BB520 *p = D_0026FE80;
    E2BB520 *q;
    int g0;
    /* Step 1. Clear the "last number seen" (D_002122A0), so step 2 only asks "above 0 and the higher of the two". Then
       sleep until the driver signals, and make sure the processor reads the fresh answer areas from memory, not an
       old copy in its cache (its fast store of recent memory). */
    D_002122A0 = 0;
    mc2_WaitForJobSignal();
    SyncDCache(p, (char *)p + 0xFF);
    g0 = p->gen;
    q = p + 1;
    /* Step 2. Take the area whose running number is above 0 and higher than the other's. */
    if (g0 > D_002122A0 && g0 > q->gen) {
        D_002122A0 = g0;
        return p;
    }
    if (q->gen > D_002122A0 && q->gen > g0) {
        D_002122A0 = q->gen;
        return &D_0026FE80[1];
    }
    /* Step 3. Neither area holds an answer: mark the first one "no answer" (result 0) and give it back. Both branches
       do the same; the test of connection state 3 changes nothing (the library's code is like that). */
    if (sceDbcGetConnection(a) == 3) {
        p->x8 = 0;
        return p;
    }
    p->x8 = 0;
    return p;
}
