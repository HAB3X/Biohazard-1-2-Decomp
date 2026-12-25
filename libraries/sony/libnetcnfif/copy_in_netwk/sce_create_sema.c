// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sce_create_sema.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027D2F8.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
typedef struct { int currentCount; int maxCount; int initCount; int numWaitThreads; unsigned int attr; unsigned int option; } SemaParamD2F8;
extern int CreateSema(SemaParamD2F8 *);
/* match: volatile, as sce_sync.c declares it: both functions read the id from memory again after each use.
   In plain words: the lock's number is read fresh from memory every time, as in the game. */
extern volatile int g_sema_callrpc;


/* Makes the lock (a "semaphore": a gate a job waits at) that a request to the network settings driver waits on. It
   starts shut (count 0) and lets at most one job through (most 1): sce_cbfunc opens it when the answer is in.
   Out: the lock's number, or -1 when one exists already or it could not be made.
   Called by sce_call_rpc.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/func_0027D2F8.c sce_create_sema
int sce_create_sema(void) {
    SemaParamD2F8 p;
    if (g_sema_callrpc >= 0) return -1;
    p.initCount = 0;
    p.maxCount = 1;
    g_sema_callrpc = CreateSema(&p);
    if (g_sema_callrpc < 0) return -1;
    return g_sema_callrpc;
}
