// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002B5070_1_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B5070.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define ChangeThreadPriority iChangeThreadPriority
#define sceMc2ChangeThreadPriority set_libmc2_worker_thread_priority_from_interrupt_context
extern int Mc2ThreadInfo;
extern void ChangeThreadPriority(int h, int n);

/* Changes how urgent the memory card library's worker job is compared with the game's other jobs. In: `n`, the new
   priority, above 0. Out: 0, or 0x81010016 for a bad priority.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B5070.c sceMc2ChangeThreadPriority
int sceMc2ChangeThreadPriority(int n) {
    if (n <= 0)
        return 0x81010016;
    ChangeThreadPriority(Mc2ThreadInfo, n);
    return 0;
}
