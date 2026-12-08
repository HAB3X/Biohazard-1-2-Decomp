#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

void func_005FFA60(Thing *t);
void func_006ABD90(Thing *t);
void func_006B1770(Thing *t);
void func_00630E60(Thing *t);
void func_00703860(Thing *t);
void func_007038F0(Thing *t);
void func_007039B0(Thing *t);
void func_00703A00(Thing *t);

/* Tells whether the current room is none of six listed rooms. */
s32 func_006B6A80(void) {
    u16 s = (*(u16 *)0x3137BA);

    if (s == 0) {
        return 0;
    }
    if (s == 0x28) {
        return 0;
    }
    if (s == 6) {
        return 0;
    }
    if (s == 0xF) {
        return 0;
    }
    if (s == 0xA) {
        return 0;
    }
    if (s == 0x1A) {
        return 0;
    }
    return s != 0x14;
}

void func_0057C900(Thing *t) {
    switch (t->kind) {
    case 0:
        func_005FFA60(t);
        break;
    case 6:
        func_006ABD90(t);
        break;
    case 7:
        func_006B1770(t);
        break;
    case 0x24:
        func_00630E60(t);
        break;
    }
}

void func_007037C0(Thing *t) {
    switch (FIELD(t, s32, 0x1168)) {
    case 0:
        func_00703860(t);
        break;
    case 1:
        func_007038F0(t);
        break;
    case 2:
        func_007039B0(t);
        break;
    case 3:
        func_00703A00(t);
        break;
    }
}
