// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mps_1.c */
/* CRI stream splitter (MPS): clearing a packet header record.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mps.c.
   Words used here: a header is the short description in front of each part of a movie (the whole movie, a group of
   pictures, one picture).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mps.h"

/* Marks every value of a splitter's packet header record (the header in front of each small packet of a movie) as
   not read yet (-1). Runs each time a splitter record is set up for a movie (mpslib_InitHn runs it on the record's
   packet header). The code writes the eight values through the system-header layout (MpsSysHd), because it came from
   Digimon World 4's decomp, whose function with these same bytes is mpslib_InitSys; either way it is eight four-byte
   values set to -1. In: `sysHd`, the record.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
