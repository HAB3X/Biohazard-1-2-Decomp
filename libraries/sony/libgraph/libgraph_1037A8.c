// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libgraph > libgraph_1037A8.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgraph/libgraph_1037A8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Alloc_Lock is the donor's name; the #define makes it the system call DisableIntc (switch a hardware signal off). */
#define Alloc_Lock DisableIntc
#define F_(b, o, T) (*(T*)((char*)(b) + (o)))
#pragma mpwc_relax on

int Alloc_Lock(int);

int EnableIntc(int);

int sceGsGetGParam();

int AddIntcHandler(int, int, int);

int RemoveIntcHandler(int, int);

/* Sets the function to run each time the TV finishes a picture, or removes it when given 0. The game's frame timing
   can hang on this. In: `arg0`, the function. Out: the function that was set before.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgraph/libgraph_1037A8.c sceGsSyncVCallback
int sceGsSyncVCallback(int arg0)  {
    int temp_s2;
    int temp_s0;

    /* The library's settings record (sceGsGetGParam) keeps the function now set (at 0x8) and its handler number
       from the system (at 0xC). Signal 2 is the start of each picture on the screen (vertical blank). */
    temp_s0 = sceGsGetGParam();
    temp_s2 = F_(temp_s0, 0x8, int);
    /* Removing: stop the signal (DisableIntc), take the old function out, and forget it. */
    if (arg0 == 0) {
        Alloc_Lock(2);
        RemoveIntcHandler(2, F_(temp_s0, 0xC, int));
        F_(temp_s0, 0xC, int) = 0;
        F_(temp_s0, 0x8, int) = 0;
    } else {
        /* Setting: take any old function out first, then register the new one and allow the signal. */
        if (temp_s2 != 0) {
            Alloc_Lock(2);
            RemoveIntcHandler(2, F_(temp_s0, 0xC, int));
        }
        F_(temp_s0, 0x8, int) = arg0;
        F_(temp_s0, 0xC, int) = AddIntcHandler(2, arg0, -1);
        EnableIntc(2);
    }
    return temp_s2;
}

#if 0 /* merge_units */
#endif /* merge_units */
#undef sceDmaPause /* merge_units */
