/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_file_save.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define LobbyCard_CloseMsgBox dialog_close_set
#define LobbyCard_FixNetValues check_sum_set_cn_file
#define NetMode_CardMsgError mc_bs_chg

#include "mh2/common.h"
#include "mh2/net_save.h"
#include "mh2/sprite.h"
#include "mh2/syssettings.h"
#include "mh2/net_mode.h"
#include "mh2/render_state.h"
#include "mh2/item.h"
#include "mh2/scene.h"
#include "mh2/em.h"
#include "mh2/player.h"
#include "mh2/save.h"
#include "mh2/pad.h"
#include "mh2/lobby_globals.h"
#include "mh2/card.h"
#include "mh2/net_menu.h"
#include "mh2/browser.h"
#include "mh2/texture.h"
#include "mh2/net_file_save.h"
#include "mh2/file_load.h"
#include "mh2/font.h"
#include "mh2/libc.h"

extern u8 *gLoadBuf;
s32 Str_Length(char *s);
void Font_Printf(char *fmt, ...);
extern char **D_0081B4F4;

s32 LobbyCard_LoadFiles(s32 mode);

s32 LobbyCard_SaveNetFile(void);

void LobbyCard_OpenMsgBox(s8 step, s8 msg);


/* Has LobbyCard_RunNetSave close the message box, then go on to step
 * `step`. */
// src: MH2 0x007D2890
// src: MH1 0x0028A150
void LobbyCard_CloseMsgBox(s8 step) {
    gNetMode.saveNext = step;
    gNetMode.saveStep = 110;
}

void LobbyMsg_DrawCountdown(u8 mode);

void LobbyCard_ResetNetSave(void);

s32 LobbyCard_RunNetSave(void);


/* The web browser's error kind (Browser_SetErrorState) for message box
 * message msg: 29, 49, 50, 44, 35 and 114 have one (the box then shows its
 * own message for kinds 40 and 41, page 5's part 4, 5 or 6 for -10, -21
 * and -23, and part 1 for 20); any other message, the save's own 1-6
 * among them, gives 0. */
// src: MH2 0x007D3370
// src: MH1 0x0028B210
s32 NetMode_CardMsgError(s8 msg) {
    s32 kind;

    kind = 0;
    switch (msg) {
    case 29:
        kind = 20;
        break;
    case 49:
        kind = 40;
        break;
    case 50:
        kind = 41;
        break;
    case 44:
        kind = -10;
        break;
    case 35:
        kind = -21;
        break;
    case 114:
        kind = -23;
        break;
    }
    return kind;
}

s32 LobbyCard_CheckNetValues(u8 *buf);


/* sets to 0 each of the 16 settings at byte 3197 of a copy of the network
 * data (as gNetSaveData) that is not 0, 1 or 2 (the online set-up's
 * result, setupResult, is the eighth) */
// src: MH2 0x007D3440
// src: MH1 0x0028B2E0
void LobbyCard_FixNetValues(u8 *data) {
    s32 i;

    i = 0;
    do {
        if (((s8 *)(data + i))[3197] < 0 || ((s8 *)(data + i))[3197] > 2) {
            ((s8 *)(data + i))[3197] = 0;
        }
        i++;
    } while (i < 16);
}

s32 LobbyCard_CheckNetFile(s32 unused);

s32 LobbyCard_DecodeNetFile(u16 *words);

#pragma rodata on
extern char gFullWidthDigits_0[32];
#pragma rodata off
