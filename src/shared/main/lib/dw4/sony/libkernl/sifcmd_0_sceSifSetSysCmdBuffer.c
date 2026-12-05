// cc: ee-gcc2.9-991111 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifcmd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define _data_table D_0023D498
#include "dw4/sony/sif.h"
#include "dw4/support/eekernel.h"
#include "dw4/support/eekernel_gp.h"
#include "dw4/sony/libkernl.h"

extern sceSifCmdState _data_table;

// src: DW4 src/sony/libkernl/sifcmd.c sceSifSetSysCmdBuffer
sceSifCmdData *sceSifSetSysCmdBuffer(sceSifCmdData *table, int count)  {
    sceSifCmdData *old = _data_table.sysTable;
    _data_table.sysTable = table;
    _data_table.sysCount = count;
    return old;
}
