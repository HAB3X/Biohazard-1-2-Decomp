/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/packet_mode.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gPacketMode D_0023C228

#include "mh2/common.h"
#include "mh2/packet_mode.h"
#include "netwk_yn.h"

extern s32 gPacketMode;
extern s32 gSysNextFlipAt;

/* gPacketMode is 0, 1 or 2; Packet_Reset treats them alike, and
 * Gs_ResetState sets 0 while it builds the render state, then 2. */
// src: MH2 0x00182010
void Packet_SetMode0(void) {
    gPacketMode = 0;
}

void Packet_SetMode2(void);

void Sys_SetNextFlipAt(s32 vblank);

void func_005CD350(s32 v) {
    D_0023C224->state = v;
}
