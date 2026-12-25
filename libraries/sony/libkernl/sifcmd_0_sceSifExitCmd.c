// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifcmd_0_sceSifExitCmd.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifcmd.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"
#define DMAC_SIF0 5

extern int _cmd_init_check;

extern int sif0_handleid;

/* Shuts down the message link from the second processor. Runs when the game hands the console to another program.
   sceSifExitRpc calls it, and so does the network settings' restart code (yn_scecom_reboot).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifcmd.c sceSifExitCmd
void sceSifExitCmd(void)  {
    /* Stop the "message arrived" signal, remove its handler, and mark the link as not started. */
    DisableDmac(DMAC_SIF0);
    RemoveDmacHandler(DMAC_SIF0, sif0_handleid);
    _cmd_init_check = 0;
}
