// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > stream joint > sjx_0_SJX_Reset.c */
/* CRI joint exchange between the EE and the IOP (SJX): starting a link anew.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sj.h"

struct SjxObj {
    signed char used;
    unsigned short cnt;
    SfdSj *sj;
    void *sjrmt;
    int line;
    int iopsjx;
};

/* Starts a pipe link afresh: stretches sent from now on carry the next sequence number, so older ones still on their
   way can be told apart.
   Name: CRI's, from Monster Hunter's symbol list. No code calls it by name.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjx.c SJX_Reset
void SJX_Reset(SjxObj *sjx) {
    sjx->cnt = sjx->cnt + 1;
}
