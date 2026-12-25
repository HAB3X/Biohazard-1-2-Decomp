// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > loadfile > func_0010EDE8.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/loadfile/func_0010EDE8.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern int _SetTLBEntry(int);


/* Sets one entry of the processor's memory map (its "TLB", translation lookaside buffer: the table that tells the
   processor where each part of the program's memory really is). Only entries 13 to 47 may be set: any other number
   gives -1. In: `x`, the entry's number. Out: _SetTLBEntry's answer, or -1.
   No C file in the tree calls it.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/sdk/loadfile/SetTLBEntry.c SetTLBEntry
int SetTLBEntry(int x) {
    /* x - 13 below 35: 13 to 47. */
    if ((unsigned int)(x - 0xD) >= 0x23)
        return -1;
    return _SetTLBEntry(x);
}
