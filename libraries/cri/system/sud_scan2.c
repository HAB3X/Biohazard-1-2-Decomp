// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > system > sud_scan2.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sud.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define utytmr_unit D_00211F00
#ifdef VERSION_F2   /* File 2's names for these */
#define D_00211F00 utytmr_unit
#endif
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
   Name: from Digimon World 4's decomp. SUD_SearchSudDat and SUD_AnalyTypeInterlace call it for each picture while a
   movie plays.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sud.c sud_GetSudDatSize
int sud_GetSudDatSize(char *header)  {
    return header ? 0x15 : 0; /* Outbreak's SUD data size */
}

/* Turns a count of CRI's clock into whole seconds.
   Name: CRI's, from Monster Hunter's symbol list. Nothing in the game calls it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sud.c UTY_TmrToSec
long long UTY_TmrToSec(long long ticks)  {
    return ticks / utytmr_unit;
}
