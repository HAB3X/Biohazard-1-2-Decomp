// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027D2D0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define iSignalSema func_00114390
extern void iSignalSema(void);

// src: SYPHON src/lib/func_0027D2D0.c sce_cbfunc
void sce_cbfunc(void) {
    iSignalSema();
    __asm__ __volatile__("sync");
    __asm__ __volatile__("ei");
}
