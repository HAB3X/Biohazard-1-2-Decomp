// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > m2verr_1.c */
/* CRI MPV movie decoder: clearing its error function and error record. DW4's M2V decoder has the same code.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2verr.c.
   Words used here: the picture decoder (MPV) unpacks a movie's pictures.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/m2v.h"

void MPVERR_InitErrInf(M2vErrInf *inf);
extern M2vErrInf mpverrinf;

// src: DW4 src/cri/m2verr.c M2VERR_Init

/* Clears the picture decoder library's shared error record. Only code not yet turned into C calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void MPVERR_Init(void) {
    MPVERR_InitErrInf(&mpverrinf);
}

/* Empties an error record: no error function, no error number. MPVERR_Init calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2verr.c M2VERR_InitErrInf (the same bytes as this function, under the donor's name)
void MPVERR_InitErrInf(M2vErrInf *inf) {
    inf->func = 0;
    inf->obj = 0;
    inf->code = 0;
    inf->reserved[0] = 0;
    inf->reserved[1] = 0;
}
