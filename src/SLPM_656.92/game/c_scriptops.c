// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"

typedef struct {
    u8 unk0;
    s8 count;           /* 0x01 */
    u8 unk2;
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05 */
    s16 unk6;           /* 0x06 */
    u8 unk8[0x1C - 0x8];
    s32 unk1C;          /* 0x1C: (message actions) */
    s32 unk20;          /* 0x20 */
    u8 unk24;           /* 0x24: the character kind we play */
    u8 unk25;           /* 0x25 */
    u8 unk26[0x30 - 0x26];
    s8 unk30;           /* 0x30 */
    u8 unk31[0x198 - 0x31];
} Unk3AEF50;
extern Unk3AEF50 D_003AEF50[];

s32 Scr_AllCamerasOn(u32 *args);
s32 Scr_CameraOff(u32 *args);
s32 Scr_CameraOn(u32 *args);

/* Script command: switches on every camera in the table; returns 0. */
s32 Scr_AllCamerasOn(u32 *args) {
    Unk3AEF50 *p = D_003AEF50;
    s32 i;

    for (i = 0; i < p->count; i++) {
        p[i].unk30 = 1;
    }
    return 0;
}

/* Script command: turns a camera off. */
s32 Scr_CameraOff(u32 *args) {
    D_003AEF50[args[0]].unk30 = 0;
    return 0;
}

/* Script command: turns a camera on. */
s32 Scr_CameraOn(u32 *args) {
    D_003AEF50[args[0]].unk30 = 1;
    return 0;
}

