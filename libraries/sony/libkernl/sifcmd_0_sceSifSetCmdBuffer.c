// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifcmd_0_sceSifSetCmdBuffer.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifcmd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define _data_table D_0023D498
#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

extern sceSifCmdState _data_table;

/* Gives the message link a table to hold the game's own message functions. In: `table`, the table; `count`, how many
   it holds. Out: the table used before.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifcmd.c sceSifSetCmdBuffer
sceSifCmdData *sceSifSetCmdBuffer(sceSifCmdData *table, int count)  {
    sceSifCmdData *old = _data_table.userTable;
    _data_table.userTable = table;
    _data_table.userCount = count;
    return old;
}
