// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlyGetNumIbufRoom.c */
/* CRI Sofdec player: free room in the input buffer.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

/* Gives how many bytes are free in a movie player's input area. The area is used round and round (after its end,
   writing goes on from its start), so the free room can be two pieces: up to the end and back at the start. It adds
   them up. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetNumIbufRoom
int mwPlyGetNumIbufRoom(MwsfdPly *ply) {
    SfdBufStat stat;

    SFD_GetWritePtr(ply->sfd, &stat);
    return stat.ck0.len + stat.ck1.len;
}
