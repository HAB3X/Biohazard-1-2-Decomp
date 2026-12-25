// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > stream joint > sjx_0_SJX_ExecServer.c */
/* CRI joint exchange between the EE and the IOP (SJX): its server.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/dtx.h"

/* Does one round of carrying data across for all pipe links: one pass that sends what is waiting and takes in what has
   arrived.
   Name: CRI's, from Monster Hunter's symbol list. The sound output's regular work calls it (PS2RNA_ExecServer), many
   times a second while the game runs.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjx.c SJX_ExecServer
void SJX_ExecServer(void) {
    DTX_ExecServer();
}
