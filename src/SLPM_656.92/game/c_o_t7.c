#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

void func_00713670(Thing *t) {
    if (!(FIELD(t, u32, 0xBB8) & 0x8000000)) {
        if (FIELD(t, u8, 0xFD3) != 0) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            FIELD(t, u8, 0xFD4) = 0;
        }
        (*(u8 *)((s32)t + 0xFD3)) = 0;
        t->visible = 1;
    }
}

void func_00703A00(Thing *t) {
    FIELD(t, u32, 0xBB8) |= 0x4000;
    if (!(FIELD(t, u32, 0xBB8) & 0x8000000)) {
        if (FIELD(t, u8, 0xFD3) != 0) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            FIELD(t, u8, 0xFD4) = 0;
        }
        (*(u8 *)((s32)t + 0xFD3)) = 0;
        t->visible = 1;
    }
}

s32 func_005E9660(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (FIELD(t, u8, 0x140)) {
    case 0:
        t->act[1] = 0;
        break;
    case 1:
    case 2:
        t->act[1] = 1;
        break;
    }
    return 0;
}

void func_0063E070(Thing *t, s32 a) {
    if ((*(u16 *)0x3137BA) == 0x14) {
        switch (a) {
        case 0:
            FIELD(t, u32, 0xBB8) |= 0x10000000;
            FIELD(t, s16, 0xC72) = (*(u8 *)0x3137AC) ? 0x2A30 : 0x5460;
            break;
        }
    }
}
