// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > system > sud_scan2.c */
/* CRI SUD: the size of a picture's block of marks, and timer ticks in seconds.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sud.c.
   The words these comments use are explained in libraries/README.md. */

#include "cri/stdio_2.h"
#include "cri/stdlib_2.h"
#include "cri/string_2.h"
#include "cri/uty.h"
#include "cri/sud.h"
#include "cri/cricfg.h"

extern long long utytmr_unit;

int sud_GetSudDatSize(char *header);

/* Gives the size of a small block of user data in a movie's header: 21 bytes when there is a header, 0 when there is
   none.
   Name: from Digimon World 4's decomp. SUD_SearchSudDat calls it for each picture while a movie plays. */
// src: DW4 src/cri/sud.c sud_GetSudDatSize
int sud_GetSudDatSize(char *header)  {
    return header ? 0x15 : 0; /* Outbreak's SUD data size */
}

/* Turns a count of CRI's clock into whole seconds.
   Name: CRI's, from Monster Hunter's symbol list. Nothing in the game calls it. */
// src: DW4 src/cri/sud.c UTY_TmrToSec
long long UTY_TmrToSec(long long ticks)  {
    return ticks / utytmr_unit;
}
