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

/* Sets how wide the length field of packet headers is taken to be for a stream splitter (see mpsdec_DecPketHd). A
   record that is not a valid splitter is reported as error 0xFF020302.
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
