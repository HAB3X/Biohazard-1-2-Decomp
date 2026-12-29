// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sud_scan.c */
/* CRI SUD: building a picture's block of marks, and starting the timer.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sud.c.
   The words these comments use are explained in libraries/README.md. */

#include "cri/stdio_2.h"
#include "cri/stdlib_2.h"
#include "cri/string_2.h"
#include "cri/uty.h"
#include "cri/sud.h"
#include "cri/cricfg.h"

void SUD_SetFmtTypeToBuf(char *dst, int *flags);

extern char D_00223180[];

extern char D_00223190[];

extern char D_00223198[];

extern char D_002231A0[];

/* Builds this library's extra-data block for a picture: the opening tag, the version number, the format number "02",
   the three one-letter marks, and a line end.
   Name: CRI's, from Monster Hunter's symbol list. Nothing in the game calls it. */
// src: DW4 src/cri/sud.c SUD_MakePicUsrDat
void SUD_MakePicUsrDat(char *out, int unused, int *flags)  {
    char number[16];
    char *field;
    strncpy(out, D_00223180 /* "<SUDPS_>" */, 8);
    sprintf(number, D_00223190 /* "<%06X>" */, 5); /* Outbreak's SUD version */
    field = out + 16;
    strcat(out, number);
    strncpy(field, D_00223198 /* "02" */, 2);
    SUD_SetFmtTypeToBuf(field, flags);
    strcat(field, D_002231A0 /* "\n" */);
}

void SUD_SetFmtTypeToBuf(char *dst, int *flags);

/* A hardware timer's last count and the time before it. */
typedef struct UtyTmr {
    long long base;
    short last;
} UtyTmr;
extern int D_00211F08;
extern int D_00258658;
extern long long utytmr_unit;
extern volatile unsigned int *D_00223200[];
extern volatile unsigned int *D_00223210[];
extern volatile UtyTmr D_00258660;
extern volatile UtyTmr D_00258670;
extern UtyTmr *volatile utytmr_main;
extern volatile int D_00258684;

/* Starts the library's timer on one of the console's four hardware counters (chips that count up on their own at a
   fixed speed; -1 for none). If the counter is not already set so, it sets it to count up at the bus clock divided by
   256, 576,000 ticks a second (0x8CA00, the timer's unit). It notes the starting reading. Calling it again for the same
   counter does nothing.
   Code note: the timer's words are `volatile` (written to memory every time), which keeps the last two stores after the
   copy of the starting record, as in the original program.
   Name: CRI's, from Monster Hunter's symbol list. Runs when a movie's sound part is set up (sfadxt_InitInf). */
void UTY_InitTmr(int channel) {
    if (D_00211F08 != 0 && D_00258658 == channel) {
        return;
    }
    D_00211F08 = 1;
    D_00258658 = channel;
    if (channel == -1) {
        utytmr_unit = 1;
        return;
    }
    utytmr_unit = 0x8CA00;
    if ((*D_00223200[channel] & 0xC7) != 0x82) {
        *D_00223210[channel] = 0;
        *D_00223200[channel] = 0x82;
    }
    D_00258660.last = *D_00223210[channel];
    D_00258660.base = 0;
    D_00258670 = D_00258660;
    utytmr_main = &D_00258660;
    D_00258684 = 0;
}
