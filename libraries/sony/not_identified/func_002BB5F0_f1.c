// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BB5F0_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BB5F0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define func_002BC808 wait_libmc2_shared_work_dispatch_semaphore_second_entry
extern char D_0026FE80[];
extern void func_002BC808(void);
extern void SyncDCache(char *, char *);
extern int sceDbcGetConnection(int);

/* Waits for the card driver's answer to a read, and gives the answer area. In: `a`, the card's connection. Out: the
   answer area; its success mark is cleared when no answer came.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BB5F0.c SyncDmaForRead
char *SyncDmaForRead(int a) {
    char *p = D_0026FE80;
    /* Sleep until the "data has arrived" callback wakes us, then refresh the processor's fast copy of the answer. */
    func_002BC808();
    SyncDCache(p, p + 0x7F);
    if (*(int *)p > 0) return p;
    if (sceDbcGetConnection(a) == 3) {
        ((int *)p)[2] = 0;
        return p;
    }
    ((int *)p)[2] = 0;
    return p;
}
