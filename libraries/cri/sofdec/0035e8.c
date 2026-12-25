// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > 0035e8.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/0035e8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/include_asm_3.h"
#include "cri/sfxlib.h"
#include "cri/globals_2.h"

extern void *getElemInfPtr(int a0, int a1);

typedef struct Elem {
    char pad0[0x20];
    unsigned char codec;
} Elem;

extern int isEnableVidFtr(int a0, Elem *a1);

/* Reads the effect type of one picture track from a movie file's header: a number (what each number stands for is not
   known yet). Nothing in the game calls it. In: the header reader's record; the track's number; where to put the
   answer. Out: 1 when read; 0 when the header has no such track or the track carries no such details, or the file was
   made by a tool older than version 2.10 (stored as 210).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 2 also has its own copy in SFH_AnlyFtrFxType_f2.c.
   Versions: Japanese. */
// src: GODHAND src/cod/0035e8.c SFH_AnlyFtrFxType
int SFH_AnlyFtrFxType(int a0, int a1, int *a2)  {
    void *s1;
    int s0;
    s0 = a1 & 0xFF;
    /* The answer place is written only once the value is found; on a 0 answer it is left alone. */
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (isEnableVidFtr(s0, s1) == 0) {
        return 0;
    }
    /* The number 12 bytes into the header reader's record is the version of the tool that made the file; 0xD2 is 210:
       files made by tools older than version 2.10 do not hold this value. */
    if (*(int *)((char *)a0 + 0xC) < 0xD2) {
        return 0;
    }
    *a2 = *(unsigned char *)((char *)s1 + 0x27); /* byte 39 of the track's entry in the header */
    return 1;
}

__attribute__((section(".text.isEnableVidFtr")))
int isEnableVidFtr(int id, Elem *e);
