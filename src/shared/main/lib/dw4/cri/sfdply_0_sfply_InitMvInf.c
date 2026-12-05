// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/sfdply.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/mcp.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"

void sfply_InitMvInf(SfdMvInf *rec);

// src: DW4 src/cri/sfdply.c sfply_InitMvInf
void sfply_InitMvInf(SfdMvInf *rec)  {
    UTY_MemsetDword(rec, 0, 16);
    rec->width = 0;
    rec->height = 0;
    rec->mbWidth = 0;
    rec->mbHeight = 0;
    rec->bitRate = 0;
    rec->frameRate = 0;
    rec->muxRate = 0;
    rec->vbvSize = 0;
    rec->fixedFlag = 1;
    rec->audioBound = -1;
    rec->videoBound = -1;
    rec->privateBound = -1;
}

void sfply_InitPlyInf(int *inf) {
    UTY_MemsetDword(inf, 0, 0x10);
    inf[0] = 0;
    inf[1] = 0;
    inf[2] = 0;
    inf[3] = 0;
    inf[4] = 0;
    inf[5] = 0;
    inf[6] = 0;
    inf[7] = 0;
    inf[8] = 0;
    inf[9] = 0;
    inf[10] = 0;
}
