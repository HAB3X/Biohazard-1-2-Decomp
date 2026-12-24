// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > loadfile > func_0010EDE8.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/loadfile/func_0010EDE8.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern int _SetTLBEntry(int);


/* Passes a number on to _SetTLBEntry only when it lies from 13 to 47; any other number gives -1. What the number
   stands for is not known. In: `x`. Out: _SetTLBEntry's answer, or -1.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/sdk/loadfile/SetTLBEntry.c SetTLBEntry
int SetTLBEntry(int x) {
    if ((unsigned int)(x - 0xD) >= 0x23)
        return -1;
    return _SetTLBEntry(x);
}
