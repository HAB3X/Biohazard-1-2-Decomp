// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdana_scan.c */
/* CRI Sofdec stream analysis: the mux rate of a pack header.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdana.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mps_ob.h" /* Outbreak's layout */

/* Reads a movie file's stated data rate (in steps of 50 bytes a second) from a pack's header, using a splitter (MPS) to
   read it. sfcre_AnalyPackSiz calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdana.c sfcre_AnalyMuxRate
void sfcre_AnalyMuxRate(unsigned char *pack, int size, int *muxRate) {
    MpsPackHd hd;
    int consumed;
    MpsScKind flags;
    MpsHn *mps;

    mps = MPS_Create();
    if (mps != 0) {
        /* @bug: the parser is freed only when a pack header was read. */
        MPS_DecHd(mps, pack, size, &consumed, &flags);
        if (flags & MPS_SC_PACK) {
            MPS_GetPackHd(mps, &hd);
            MPS_Destroy(mps);
            *muxRate = hd.muxRate;
        }
    }
}
