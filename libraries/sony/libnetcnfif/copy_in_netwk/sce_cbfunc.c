// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sce_cbfunc.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027D2D0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code. Everything else of
   the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
extern void iSignalSema(void);

/* Runs when the network settings driver has answered a request. Frees the lock (a "semaphore": a gate the asking job
   waits at) so the asker can go on. It runs inside an interruption (a hardware signal that breaks into
   whatever the processor was doing; here, the driver's answer arriving), with other interruptions held off.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/func_0027D2D0.c sce_cbfunc
void sce_cbfunc(void) {
    iSignalSema();
    /* Let every memory write finish ("sync"), then let interruptions in again ("ei", enable interruptions). */
    __asm__ __volatile__("sync");
    __asm__ __volatile__("ei");
}
