// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BB5F0_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BB5F0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
extern char D_0026FE80[];         /* the card driver's answer areas */
extern void mc2_WaitForJobSignal(void);
extern void SyncDCache(char *, char *);
extern int sceDbcGetConnection(int);

/* Waits for the card driver's answer to a read and gives the answer area (128 bytes). In: `a`, the card's connection.
   Out: the answer area; its result word (the third) is set to 0 when no answer came (its first word, the running
   number, is not above 0).
   Name: Sony's, from Viewtiful Joe's symbol list.
   The game reaches it while a load reads data from the card.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BB5F0.c SyncDmaForRead
char *SyncDmaForRead(int a) {
    char *p = D_0026FE80;
    /* Sleep until the driver signals, then make sure the processor reads the fresh answer from memory, not an old copy
       in its cache (its fast store of recent memory). */
    mc2_WaitForJobSignal();
    SyncDCache(p, p + 0x7F);
    /* An answer came when its running number is above 0. Otherwise mark "no answer"; both branches do the same (the
       library's code is like that). */
    if (*(int *)p > 0) return p;
    if (sceDbcGetConnection(a) == 3) {
        ((int *)p)[2] = 0;
        return p;
    }
    ((int *)p)[2] = 0;
    return p;
}
