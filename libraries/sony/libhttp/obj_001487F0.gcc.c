// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > obj_001487F0.gcc.c */
/* NETHTTP.BIN: libhttp's memory: the last caller of its allocator, and freeing a block.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001487F0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern void *last_mfunc_ra;

void xfree();

/* Gives the address of the code that last called the web library's memory functions (cooked_malloc writes it down). A
   developers' aid for finding who asked for memory. No code in the game calls it; it comes with the library.
   Name: Sony's, from Monster Hunter's symbol list. The C is from Devil May Cry 3's decomp, whose file of CRI sound code
   holds a function of the same shape (the src line).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/adx/obj_001487F0.gcc.c func_00148808
void *sceHTTPLibGetMemoryFunctionRA(void) {
    return last_mfunc_ra;
}

/* Frees a block of memory that the web library handed to the game. No code in the game calls it; it comes with the
   library.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/adx/obj_001487F0.gcc.c func_00148940
void sceHTTPFreeMemory() {
    /* The block to free goes straight on to xfree. match: (for programmers) left unnamed, it stays where it came in. */
    xfree();
}
