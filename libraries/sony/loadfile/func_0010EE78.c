// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > loadfile > func_0010EE78.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/loadfile/func_0010EE78.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern int GetMemorySize(void);
extern int _InitTLB(void);
extern long long InitTLB32MB(void);

/* Sets up the processor's memory map at start-up. An ordinary console has 32 MB of memory and gets the map made for
   it; any other size gets the general one. The symbol lists know it by Sony's name, InitTLB. Out: the set-up routine's
   result.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/sdk/loadfile/InitTLB.c InitTLB
long long InitTLB(void) {
    if (GetMemorySize() == 0x02000000) {
        return InitTLB32MB();
    } else {
        return _InitTLB();
    }
}
