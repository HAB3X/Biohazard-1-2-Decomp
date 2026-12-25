// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > libkernl_1158F8.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libkernl/libkernl_1158F8.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */


int SetVTLBRefillHandler(int, int *);

extern unsigned int _kTLBRefillHandler[2];

extern int func_0011D040;

/* Sets the routine that runs when the program touches an address the memory map (the processor's table of which
   addresses lead to real memory) does not cover. In: `arg0`, the routine. Out: `arg0`. No code in either game calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libkernl/libkernl_1158F8.c SetTLBHandler
int SetTLBHandler(int arg0)  {
    /* Store it, and point all three kinds of memory-map fault at the library's own entry routine, which calls it. */
    (*(int*)_kTLBRefillHandler) = arg0;
    SetVTLBRefillHandler(1, &func_0011D040);
    SetVTLBRefillHandler(2, &func_0011D040);
    SetVTLBRefillHandler(3, &func_0011D040);
    return arg0;
}

#if 0 /* merge_units */

extern int SetVTLBRefillHandler(int, void *);

#endif /* merge_units */
#define SetVTLBRefillHandler(a0, a1) (SetVTLBRefillHandler((a0), (int *)(a1))) /* merge_units */
#undef SetVTLBRefillHandler /* merge_units */
