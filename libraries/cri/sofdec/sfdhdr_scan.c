// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdhdr_scan.c */
/* CRI Sofdec headers (SFHDS): the copy in the seek record.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdhdr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Gives the copy of the movie's header kept for jumping about in the movie; 0 when there is no such record, or once
   play has moved on to a file joined on after the first. sfhds_SetHdrSeek and SFHDS_ReprocessHdr call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in sfdhdr_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdhdr.c sfhds_GetHd
SfdHdrInf *sfhds_GetHd(SfdPly *hn) {
    if (hn->see.rec == 0) {
        return 0;
    }
    if (SFMPS_GetConcatCnt(hn) > 0) {
        return 0;
    }
    return &hn->see.rec->hdrInf;
}
