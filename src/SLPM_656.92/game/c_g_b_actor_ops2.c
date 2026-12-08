#include "common.h"
#include "object.h"
typedef struct {
    s8 active;
    u8 unk1;
    u8 id;
    u8 unk3[0x1D];
    s32 flags;
    u8 unk24[0x1C];
} ExtraSlot;
extern ExtraSlot D_00395720[16];

s32 f2_func_00670410(u32 *args);
s32 func_006705C0(u32 *args);

/* Script command: clears flag 0x10 on the active room object with the given id; returns 0. */
s32 f2_func_00670410(u32 *args) {
    s16 i;
    ExtraSlot *s;
    s32 id = (u8)args[0];

    if (id < 0 || id >= 0x10) {
        return 0;
    }
    for (i = 0, s = D_00395720; i < 0x10; i++, s++) {
        if (s->active != 0 && s->id == id) {
            s->flags &= ~0x10;
            break;
        }
    }
    return 0;
}

/* Script command: clears flag 0x40 on the active room object with the given id; returns 0. */
s32 func_006705C0(u32 *args) {
    s16 i;
    ExtraSlot *s;
    s32 id = (u8)args[0];

    if (id < 0 || id >= 0x10) {
        return 0;
    }
    for (i = 0, s = D_00395720; i < 0x10; i++, s++) {
        if (s->active != 0 && s->id == id) {
            s->flags &= ~0x40;
            break;
        }
    }
    return 0;
}
