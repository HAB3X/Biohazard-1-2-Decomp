// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpsdmx.c */
/* CRI stream splitter (MPS): the packet switch.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpsdmx.c.
   Words used here: a header is the short description in front of each part of a movie (the whole movie, a group of
   pictures, one picture); the stream splitter (MPS) sorts the picture and sound packets of a movie file apart; error
   numbers starting 0xFF are CRI's (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mps.h"

/* Sets how many bytes each packet uses to state its length, for a stream splitter: 2 (the start value) or 4 (see
   mpsdec_DecPketHd). Nothing in the game calls it. A record that is not a valid splitter is reported as error
   0xFF020302.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpsdmx.c MPS_SetPketLenField
int MPS_SetPketLenField(MpsHn *mps, int sw) {
    if (MPSLIB_CheckHn(mps) != 0) {
        MPSLIB_SetErr(0, 0xFF020302);
        return;
    }
    mps->pesSw = sw;
}
