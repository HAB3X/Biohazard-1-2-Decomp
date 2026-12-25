// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifcmd_0_sceSifRemoveCmdHandler.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifcmd.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define _data_table D_0023D498
#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

extern sceSifCmdState _data_table;

/* Removes the function registered for one kind of message from the second processor. In: `cid`, the kind.
   The disc library calls it when it shuts down (cdvd_exit).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifcmd.c sceSifRemoveCmdHandler
void sceSifRemoveCmdHandler(unsigned int cid)  {
    /* Sony's kinds (numbered 0x80000000 and up, below zero when read as a signed number) and the game's kinds are kept
       in separate tables. */
    if ((int)cid < 0) {
        _data_table.sysTable[cid & ~SIF_CMD_SYSTEM].func = 0;
        return;
    }
    _data_table.userTable[cid].func = 0;
}
