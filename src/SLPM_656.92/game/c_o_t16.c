#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

s32 Char_TakeMotionChange(Thing *t);
void Char_SaveStart(Thing *t);
void request_room_owner_by_session_mode(u8 kind);

/* Sets up an actor whose health is gone: hides it, flags it and requests its room owner. */
void func_005A31F0(Thing *t) {
    t->unk54A |= 0x1F;
    t->unk32 = 0xFF;
    if (Char_TakeMotionChange(t)) {
        t->act[2] = 0;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        FIELD(t, u8, 0x54B) = 0xA0;
        FIELD(t, u32, 0xBB8) |= 0x400140;
        FIELD(t, u8, 0xD14) = 1;
        t->hp = 0;
        Char_SaveStart(t);
        FIELD(t, u32, 0x4E4) = 0;
        FIELD(t, u32, 0x4E8) = 0;
        FIELD(t, u32, 0x4EC) = 0;
        if (t->type == 0) {
            request_room_owner_by_session_mode(t->kind);
        }
        break;
    case 1:
        break;
    }
}
