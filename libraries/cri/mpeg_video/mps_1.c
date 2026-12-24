// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mps_1.c */
/* CRI stream splitter (MPS): clearing a packet header record.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mps.c.
   Words used here: a header is the short description in front of each part of a movie (the whole movie, a group of
   pictures, one picture).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mps.h"

/* Marks every value of a stream-splitter header record as not read yet (-1), before a movie's headers are read. The
   code takes the record as DW4's system-header type (MpsSysHd: data-rate and stream limits and four yes-or-no
   marks); MH1's symbol list names this place mpslib_InitPket (the packet-header reset), and DW4's function with the
   same bytes is mpslib_InitSys. In: `sysHd`, the record.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mps.c mpslib_InitSys (the same bytes as this function, under the donor's name)
void mpslib_InitPket(MpsSysHd *sysHd) {
    sysHd->headerLength = -1;
    sysHd->rateBound = -1;
    sysHd->audioBound = -1;
    sysHd->videoBound = -1;
    sysHd->fixedFlag = -1;
    sysHd->cspsFlag = -1;
    sysHd->audioLockFlag = -1;
    sysHd->videoLockFlag = -1;
}
