#include "common.h"
#include "ver.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "job.h"
#include "zone.h"
#include "item.h"
#include "model.h"
#include "effect.h"
#include "gamedecl.h"

extern DrawObjFull D_00476DD0[];
extern u8 D_00713FC0[][0x800];
extern char D_0070BEE0[];
void *memset(void *p, s32 c, u32 n);
void func_00682750(s32 kind, s32 w);

void func_00682750(s32 kind, s32 w) {
    char name[0x100];
    u8 *buf = D_00713FC0[kind];

    memset(buf, 0, 0x800);
    if (D_00476DD0[kind].unkC7C != 0) {
        sprintf(name, D_0070BEE0, w);
        gfx_decode_image_dispatch(name, buf, 1, 0);
    }
}
