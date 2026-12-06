// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
#include "common.h"
#include "options.h"
#include "item.h"
#include "object.h"
#include "gamedecl.h"
typedef struct {
    s8 active;
    u8 unk1;
    u8 id;
    u8 unk3[0x1D];
    s32 flags;
    u8 unk24[0x1C];
} RoomExtraSlot;
extern RoomExtraSlot D_00395720[16];

s32 func_00670380(u8 *args);
s32 func_006704A0(u8 *args);
s32 func_00670530(u8 *args);

s32 func_00670380(u8 *args) {
    u8 id = args[0];
    s16 i;
    RoomExtraSlot *s;

    if (id < 0 || id >= 0x10) {
        return 0;
    }
    for (i = 0, s = D_00395720; i < 16; i++, s++) {
        if (s->active != 0 && s->id == id) {
            s->flags |= 0x10;
            break;
        }
    }
    return 0;
}

s32 func_006704A0(u8 *args) {
    u8 id = args[0];
    s16 i;
    RoomExtraSlot *s;

    if (id < 0 || id >= 0x10) {
        return 0;
    }
    for (i = 0, s = D_00395720; i < 16; i++, s++) {
        if (s->active != 0 && s->id == id) {
            s->flags |= 0x20;
            break;
        }
    }
    return 0;
}

s32 func_00670530(u8 *args) {
    u8 id = args[0];
    s16 i;
    RoomExtraSlot *s;

    if (id < 0 || id >= 0x10) {
        return 0;
    }
    for (i = 0, s = D_00395720; i < 16; i++, s++) {
        if (s->active != 0 && s->id == id) {
            s->flags |= 0x40;
            break;
        }
    }
    return 0;
}
