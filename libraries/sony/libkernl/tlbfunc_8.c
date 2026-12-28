// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > tlbfunc_8.c */
/* Sony's kernel library: filling in the processor's memory map (the TLB) at start-up.
   From Guilty Gear X's decomp (devin-thomas/guilty-gear-x, CC0): libs/sony-sdk/src/libkernl/tlbfunc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl/eekernel_2.h"
#include "sdk/libkernl/libkernl_internal.h"

#define TLB_ENTRY_COUNT 48        /* the entries the processor's map holds */
#define TLB_UNUSED_ADDR 0xE0000000 /* where the empty entries' addresses start; the game uses none of them */
#define TLB_ENTRY_SPAN 0x2000     /* one entry covers two pages of 4 KB; no two entries may share an address */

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

/* Writes the processor's whole memory map for an ordinary console with 32 MB of memory. The map has 48 entries and
   says which addresses lead to real memory. Runs at start-up and again before the game hands over to another program.
   Out: how many entries are in use.
   InitTLB calls it once at start-up.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: GGX libs/sony-sdk/src/libkernl/tlbfunc.c InitTLB32MB
int InitTLB32MB(void)  {
    /* match: i is pinned to register t9 ($25), where the original keeps it across the calls. A called function may
       overwrite t9, so the compiler never picks it: a plain `int i` takes s2, saves one register more and comes out as
       126 instructions for 125. */
    register int i __asm__("$25");
    TLBEntry *e;
    int n;
    int j;

    /* Step 1. Print the plan for developers, and unlock every entry so all can be rewritten. */
    kprintf(D_0021A850 /* "# TLB spad=0 kernel=1:%d default=%d:%d extended=%d:%d\n" */, TLBInfo.nkernel - 1,
            TLBInfo.nkernel, TLBInfo.nkernel + TLBInfo.ndefault - 1, TLBInfo.nkernel + TLBInfo.ndefault,
            TLBInfo.nkernel + TLBInfo.ndefault + TLBInfo.nextended - 1);
    __asm__ __volatile__("mtc0 $0, $6\n\tsync.p");
    /* Step 2. Write the built-in program's own entries first. More than 48 cannot fit: print a message and stop the
       program. */
    n = TLBInfo.nkernel;
    i = 0;
    if (n > TLB_ENTRY_COUNT) {
        kprintf(D_0021A888 /* "# TLB over flow (1)" */);
        Exit(1);
    }
    for (e = TLBInfo.kernel; i < n; i++, e++) {
        _SetTLBEntry(i, e->pagemask, e->hi, e->lo0, e->lo1);
    }
    /* Step 3. Write the standard entries for a game. */
    n = i + TLBInfo.ndefault;
    if (n > TLB_ENTRY_COUNT) {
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
        if (n > TLB_ENTRY_COUNT) {
            kprintf(D_0021A8B8 /* "# TLB over flow (3)" */);
            Exit(1);
        }
        for (e = TLBInfo.extended; i < n; i++, e++) {
            _SetTLBEntry(i, e->pagemask, e->hi, e->lo0, e->lo1);
        }
    }
    /* Step 6. Fill the rest of the 48 with empty entries that point nowhere. */
    for (j = i; j < TLB_ENTRY_COUNT; j++) {
        _SetTLBEntry(j, 0, TLB_UNUSED_ADDR + j * TLB_ENTRY_SPAN, 0, 0);
    }
    return i;
}
