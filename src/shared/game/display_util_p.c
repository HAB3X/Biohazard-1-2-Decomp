// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/display_util.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Display_SetOffset flAdjustScreen

#include "mh2/common.h"
#include "mh2/hw_regs.h"
#include "mh2/cri_setup.h"
#include "mh2/sound.h"
#include "mh2/display_util.h"

extern s32 gSysDispAdjX;
extern s32 gSysDispAdjY;
extern s32 gSysFlipPending;
extern s32 gFlipCountdown;
extern s32 gSysField;
extern s32 gSysFlipAt;
extern s32 gSysVblanks;

s32 func_00162040(void);
void MWSFD_SetMaxAlpha(void);


// src: MH2 0x00186D10
// src: MH1 0x00179DB0
void Display_SetOffset(s32 x, s32 y) {
    gSysDispAdjX = x;
    gSysDispAdjY = y;
}

void Display_AdxVint(void);

void Sys_FlipTick(void);

void Sys_WaitFlip(void);
