// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifcmd_0__change_addr.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifcmd.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

/* Runs when the second processor says its message arrival area has moved. Remembers the new address so later messages
   go to the right place.
   In: `packet`, the message; `state`, the link's record.
   sceSifInitCmd registers it; the link calls it when that message arrives.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifcmd.c _change_addr
void _change_addr(sceSifCmdChangeAddr *packet, sceSifCmdState *state)  {
    state->iopbuf = packet->iopbuf;
}
