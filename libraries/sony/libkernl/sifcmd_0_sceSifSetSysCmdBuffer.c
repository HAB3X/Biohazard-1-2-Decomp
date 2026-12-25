// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifcmd_0_sceSifSetSysCmdBuffer.c */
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

/* Gives the message link a table to hold the functions for Sony's kinds of message. In: `table`; `count`, how many it
   holds. Out: the table used before.
   No code in either game calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifcmd.c sceSifSetSysCmdBuffer
sceSifCmdData *sceSifSetSysCmdBuffer(sceSifCmdData *table, int count)  {
    sceSifCmdData *old = _data_table.sysTable;
    _data_table.sysTable = table;
    _data_table.sysCount = count;
    return old;
}
