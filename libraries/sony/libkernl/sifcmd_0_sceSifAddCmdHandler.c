// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifcmd_0_sceSifAddCmdHandler.c */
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

/* Registers the function to call when one kind of message arrives from the second processor. Each Sony library does
   this at start-up for the answers it expects.
   In: `cid`, the kind of message; `func`, the function; `data`, a value handed to it.
   sceSifInitRpc, the file library (sceFsInit) and the disc library's power-off code (PowerOffCB) call it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifcmd.c sceSifAddCmdHandler
void sceSifAddCmdHandler(unsigned int cid, sceSifCmdHandler func, void *data)  {
    /* Kinds numbered 0x80000000 and up go in the table for Sony's libraries, the rest in the game's table. Either way
       the caller's data place (the value its part of the program needs to find its own data) is saved with the
       function, so the function can find its data when it is called. */
    if ((int)cid < 0) {
        _data_table.sysTable[cid & ~SIF_CMD_SYSTEM].func = func;
        _data_table.sysTable[cid & ~SIF_CMD_SYSTEM].data = data;
        _data_table.sysTable[cid & ~SIF_CMD_SYSTEM].gp = GetGp();
    } else {
        _data_table.userTable[cid].func = func;
        _data_table.userTable[cid].data = data;
        _data_table.userTable[cid].gp = GetGp();
    }
}
