// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/mwply.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"
#define SFD_COND_VIDEO_SW 5

int SFD_SetCond__as_SFD_SetMpvCond(void *sfd, int index, int value) __asm__("SFD_SetMpvCond");

// src: DW4 src/cri/mwplyprm.c mwPlySetVideoSw
void mwPlySetVideoSw(MwsfdPly *ply, int sw) __asm__("mwPlySetAdjustY16");

void mwPlySetVideoSw(MwsfdPly *ply, int sw)  {
    SFD_SetCond__as_SFD_SetMpvCond(ply->sfd, SFD_COND_VIDEO_SW, sw);
}

void mwPlySetAdjustY16(MwsfdPly *ply, int value);
