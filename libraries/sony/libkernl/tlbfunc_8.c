// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > tlbfunc_8.c */
/* From Guilty Gear X's decomp (devin-thomas/guilty-gear-x, CC0): libs/sony-sdk/src/libkernl/tlbfunc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl/eekernel_2.h"
#include "sdk/libkernl/libkernl_internal.h"

int _SetTLBEntry(unsigned int index, unsigned int pagemask, unsigned int hi, unsigned int lo0, unsigned int lo1);

typedef struct {
    unsigned int pagemask;
    unsigned int hi;
    unsigned int lo0;
    unsigned int lo1;
} TLBEntry;

typedef struct {
    int nkernel;
    int ndefault;
    int nextended;
    int wired;
    TLBEntry *kernel;
    TLBEntry *def;
    TLBEntry *extended;
} TLBInfoRec;

extern TLBInfoRec TLBInfo;

extern char D_0021A850[];

extern char D_0021A8A0[];

extern char D_0021A8B8[];

extern char D_0021A888[];

#ifdef NON_MATCHING /* InitTLB32MB: hand-written assembly in the original (counted as assembly: HAND_WRITTEN in
   tools/functions.py): the entry counter stays in t9, a caller-saved register, across three calls to _SetTLBEntry,
   which no compiler does for an unpinned variable. It matched only with the counter pinned to register 25; unpinned
   it is 126 instructions for 125. This C is kept as a description. The mtc0 lines are real (C cannot write mtc0) */
/* Writes the processor's whole memory map for a normal console with 32 MB of memory: the kernel's entries first,
   then the program's, then clears the rest. Out: 0.
   Games: Both games.
   Versions: Japanese. */
/* Writes the processor's whole memory map for an ordinary console with 32 MB of memory. The map has 48 entries and
   says which addresses lead to real memory. Runs at start-up and again before the game hands over to another program.
   Out: how many entries are in use.
   Games: Both games.
   Versions: Japanese. */
// src: GGX libs/sony-sdk/src/libkernl/tlbfunc.c InitTLB32MB
int InitTLB32MB(void)  {
    int i;
    TLBEntry *e;
    int n;
    int j;

    /* Step 1. Print the plan for developers, and unlock every entry so all can be rewritten. */
    kprintf(D_0021A850 /* "# TLB spad=0 kernel=1:%d default=%d:%d extended=%d:%d\n" */, TLBInfo.nkernel - 1, TLBInfo.nkernel,
            TLBInfo.nkernel + TLBInfo.ndefault - 1, TLBInfo.nkernel + TLBInfo.ndefault,
            TLBInfo.nkernel + TLBInfo.ndefault + TLBInfo.nextended - 1);
    __asm__ __volatile__("mtc0 $0, $6\n\tsync.p");
    /* Step 2. Write the built-in program's own entries first. More than 48 cannot fit: print a message and stop the
       program. */
    n = TLBInfo.nkernel;
    i = 0;
    if (n > 48) {
        kprintf(D_0021A888 /* "# TLB over flow (1)" */);
        Exit(1);
    }
    for (e = TLBInfo.kernel; i < n; i++, e++) {
        _SetTLBEntry(i, e->pagemask, e->hi, e->lo0, e->lo1);
    }
    /* Step 3. Write the standard entries for a game. */
    n = i + TLBInfo.ndefault;
    if (n > 48) {
        kprintf(D_0021A8A0 /* "# TLB over flow (2)" */);
        Exit(1);
    }
    for (e = TLBInfo.def; i < n; i++, e++) {
        _SetTLBEntry(i, e->pagemask, e->hi, e->lo0, e->lo1);
    }
    /* Step 4. Lock the entries written so far, so the console never reuses them. */
    TLBInfo.wired = i;
    __asm__ __volatile__("mtc0 %0, $6\n\tsync.p" : : "r"(i));
    /* Step 5. Write any extra entries a game has asked for. */
    if (TLBInfo.nextended > 0) {
        n = i + TLBInfo.nextended;
        if (n > 48) {
            kprintf(D_0021A8B8 /* "# TLB over flow (3)" */);
            Exit(1);
        }
        for (e = TLBInfo.extended; i < n; i++, e++) {
            _SetTLBEntry(i, e->pagemask, e->hi, e->lo0, e->lo1);
        }
    }
    /* Step 6. Fill the rest of the 48 with empty entries that point nowhere. */
    for (j = i; j < 48; j++) {
        _SetTLBEntry(j, 0, 0xE0000000 + j * 0x2000, 0, 0);
    }
    return i;
}
#endif
