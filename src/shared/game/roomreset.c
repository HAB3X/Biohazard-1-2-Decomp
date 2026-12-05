#include "common.h"
#include "game.h"
#include "object.h"

/* Small resets and hooks of the room setup. */

void *memset(void *p, s32 c, u32 n);
extern u8 D_00386650[0x100];
extern u8 D_00386610[0x40];

extern s16 D_0023BD94;

void func_005A9CA0(void) {
    D_0023BD94 = 0;
    memset(D_00386650, 0, sizeof(D_00386650));
}

void func_006BE5A0(void) {
    memset(D_00386610, 0, sizeof(D_00386610));
}

void func_005A9C70(void) {
    func_005A9CA0();
    func_006BE5A0();
}

extern DrawObjFull D_00476DD0[];
void func_00551590(u8 a, s32 b, DrawObjFull *player);

void func_00550220(u8 a);
void func_005508A0(s32 b, DrawObjFull *player);
void func_00550CF0(s32 b, DrawObjFull *player);

/* The room reset request a (1 and 5 func_00550220, 2 func_005508A0, 4 func_00550CF0). */
void func_00551590(u8 a, s32 b, DrawObjFull *player) {
    switch (a) {
    case 0:
    case 3:
        break;
    case 1:
    case 5:
        func_00550220(a);
        break;
    case 2:
        func_005508A0(b, player);
        break;
    case 4:
        func_00550CF0(b, player);
        break;
    }
}

void func_005510C0(u8 a);
void func_00551450(u8 a);

/* Room reset step a: 0-0xF func_005510C0, from 0x10 func_00551450. */
void func_00551550(u8 a);
void func_00551550(u8 a) {
    if (a >= 0x10) {
        func_00551450(a - 0x10);
    } else {
        func_005510C0(a);
    }
}

void func_005BAED0(void);
void func_005BAED0(void) {
    DrawObjFull *p;

    if (D_0048BF60.unk2B != 0 && D_0048BF60.state != 4) {
        p = &D_00476DD0[D_0048BF60.unk1D];
        if (D_0048BF60.unk64 != 0) {
            D_0048BF60.unk35 = 0;
            D_0048BF60.unk37 = 1;
        }
        func_00551590(D_0048BF60.unk37, D_0048BF60.unk35, p);
        D_0048BF60.unk37 = 0;
    }
}

#include "options.h"

/* Where v is in the 16 bytes that the room script's pointer at 0x8000 gives; 0xFF when it is
   not there. */
u8 func_00551600(u8 v) {
    u32 i;
    u8 *list = FIELD(D_00306590.script, u8 *, 0x8000);

    for (i = 0; i < 0x10; i++) {
        if (v == list[i]) {
            return i;
        }
    }
    return 0xFF;
}
