/* GAME.BIN: the files screen background's palette tint, which follows the local player's virus level. */

#include "common.h"
#include "ver.h"
#include "thing.h"

/* The files screen's background (the same block as FileBg in mapdata.c). */
typedef struct {
    u8 pad0[0x1C];
    u32 *clut;          /* 0x1C: the palettes after the image */
    u8 pad20[0x84 - 0x20];
    s32 sparkFrame;     /* 0x84 */
    u8 pad88[0x58C - 0x88];
    s32 tintSteps;      /* 0x58C: how many steps the tint takes, from the virus level */
    s32 virusLevel;     /* 0x590 */
} FileBgTint;

extern FileBgTint *D_0023BFD4;
extern u8 D_0048BF7D[];
extern u32 D_006FFC00[];    /* the tint colour per virus level */

s32 Player_GetVirusLevel(s32 player);

/* Sets the background's tint steps and colour for the local player's virus level and restarts the sparks' count. */
void func_006AA980(void) {
    FileBgTint *bg;
    s32 level;
    s32 i;
    u32 *clut;
    u32 *tint;

    bg = D_0023BFD4;
    bg->sparkFrame = 0;
    level = Player_GetVirusLevel(D_0048BF7D[0]);
    switch (level) {
    case 3:
        bg->tintSteps = 0x20;
        break;
    case 2:
        bg->tintSteps = 0x18;
        break;
    case 1:
        bg->tintSteps = 0x10;
        break;
    case 0:
        bg->tintSteps = 4;
        break;
    }
    bg->virusLevel = level;
    tint = &D_006FFC00[level];
    clut = bg->clut;
    clut += 0x21;
    for (i = 1; i < 16; i++) {
        *clut = (*clut & 0xFF000000) | (*tint & 0xFFFFFF);
        clut++;
    }
}

/* Sets the tint for the local player's virus level and recolours the palette only when the tint steps changed. */
void func_006AA8A0(void) {
    FileBgTint *bg;
    s32 before;
    s32 level;
    u32 *clut;
    u32 *tint;
    s32 i;

    bg = D_0023BFD4;
    before = bg->tintSteps;
    level = Player_GetVirusLevel(D_0048BF7D[0]);
    switch (level) {
    case 3:
        bg->tintSteps = 0x20;
        break;
    case 2:
        bg->tintSteps = 0x18;
        break;
    case 1:
        bg->tintSteps = 0x10;
        break;
    case 0:
        bg->tintSteps = 4;
        break;
    }
    bg->virusLevel = level;
    tint = &D_006FFC00[level];
    if (bg->tintSteps != before) {
        clut = bg->clut;
        clut += 0x21;
        for (i = 1; i < 16; i++) {
            *clut = (*clut & 0xFF000000) | (*tint & 0xFFFFFF);
            clut++;
        }
    }
}
