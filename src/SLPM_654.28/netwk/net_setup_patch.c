/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_setup_patch.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define LoginPad_StartHeldLong start_cancel_check

#include "mh2/common.h"
#include "mh2/lobby_globals.h"
#include "mh2/net_save.h"
#include "mh2/card.h"
#include "mh2/syssettings.h"
#include "mh2/net_mode.h"
#include "mh2/lobby_vobj.h"
#include "mh2/ram_areas.h"
#include "mh2/pad.h"
#include "mh2/overlay.h"
#include "mh2/sound.h"
#include "mh2/text.h"
#include "mh2/dnas_check.h"
#include "mh2/net_file_save.h"
#include "mh2/game_util.h"

extern u8 gLobbySaveBuf[];
void *memcpy(void *dst, const void *src, u32 n);
char *strncpy(char *dst, const char *src, u32 n);
extern s32 gPatchCardSlot;
void *memset(void *dst, s32 c, u32 n);
u8 NetMenu_Update(void);

void NetMode_PlayBgm(void);

s32 NetOverlay_Request(s32 kind);

s32 NetOverlay_Ready(s32 unused);

s32 NetSetup_DeleteAccount(s32 mode);


/* Counts in *sel2 the frames Start is held on pad 0 (0 once it is let
 * go). Returns 1 from the 30th frame (1 s), else 0: the DNAS steps then
 * cancel the check. */
// src: MH2 0x007D5150
// src: MHG 0x002128D0
s32 LoginPad_StartHeldLong(s16 *heldFrames) {
    s32 ret;

    ret = 0;
    if (LoginPad_Held(0) & PAD_START) {
        *heldFrames += 1;
        if (*heldFrames >= 30) {
            ret = 1;
        }
    } else {
        *heldFrames = 0;
    }
    return ret;
}

s32 NetSetup_Dnas(void);

s32 NetSetup_SaveNetFile(void);

void LobbyPatch_ResetInstall(void);

s32 LobbyPatch_Install(void);
