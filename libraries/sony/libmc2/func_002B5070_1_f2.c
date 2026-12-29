// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002B5070_1_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B5070.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md. */
extern int D_0026B1A0;
extern void iChangeThreadPriority(int h, int n);

/* Changes how urgent the memory card library's worker job is compared with the game's other jobs. This is the form for
   use inside an interruption handler; sceMc2ChangeThreadPriority is the ordinary one. In: `n`, the new priority, above
   0. Out: 0, or 0x81010016 for a bad priority. No code in the game calls it; it comes with the library.
   Name: worked out from what it does (a fan's label). */
// src: SYPHON src/lib/func_002B5070.c sceMc2ChangeThreadPriority (the donor's function of the same shape)
int set_libmc2_worker_thread_priority_from_interrupt_context(int n) {
    if (n <= 0)
        return 0x81010016;
    iChangeThreadPriority(D_0026B1A0, n);
    return 0;
}
