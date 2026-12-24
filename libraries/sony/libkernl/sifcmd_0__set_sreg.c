// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifcmd_0__set_sreg.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifcmd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

/* Runs when the second processor changes one of the small status numbers the two processors share. Stores the new
   value.
   In: `packet`, which number and its value; `state`, the link's record.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifcmd.c _set_sreg
void _set_sreg(sceSifCmdSRegData *packet, sceSifCmdState *state)  {
    state->sregs[packet->index] = packet->value;
}
