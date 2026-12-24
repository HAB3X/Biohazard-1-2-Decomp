// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sce_create_sema.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027D2F8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_0048B378 g_sema_callrpc
typedef struct { int currentCount; int maxCount; int initCount; int numWaitThreads; unsigned int attr; unsigned int option; } SemaParamD2F8;
extern int CreateSema(SemaParamD2F8 *);
/* match: volatile, as sce_sync.c declares it: both functions read the id from memory again after each use. */
extern volatile int D_0048B378;


/* Makes the semaphore the configuration calls wait on and returns its id; -1 when it exists already or cannot be
   made.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
// src: SYPHON src/lib/func_0027D2F8.c sce_create_sema
int sce_create_sema(void) {
    SemaParamD2F8 p;
    if (D_0048B378 >= 0) return -1;
    p.initCount = 0;
    p.maxCount = 1;
    D_0048B378 = CreateSema(&p);
    if (D_0048B378 < 0) return -1;
    return D_0048B378;
}
