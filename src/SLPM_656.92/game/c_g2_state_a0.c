#include "common.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

s32 Char_TakeMotionChange(Thing *t);
void Char_SaveStart(Thing *t);
s32 is_locally_controlled_actor_candidate(Thing *t);
void request_class_zero_actor_sound_from_identity_bank_candidate(Thing *t, s32 a);
extern u8 D_00491347[];

void func_005A3010(Thing *t);
void func_005A3100(Thing *t);
void f2_func_005A32B0(Thing *t);

void func_005A3010(Thing *t) {
    FIELD(t, u16, 0x546) |= 0x1F;
    t->unk32 = 0xFF;
    if (Char_TakeMotionChange(t)) {
        t->act[2] = 0;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, 1) = 0;
        FIELD(t, u8, 0x54B) = 0xA0;
        FIELD(t, s32, 0xBB8) |= 0x400140;
        FIELD(t, u8, 0xD14) = 1;
        FIELD(t, s16, 0x540) = 0;
        Char_SaveStart(t);
        FIELD(t, s32, 0x4E4) = 0;
        FIELD(t, s32, 0x4E8) = 0;
        FIELD(t, s32, 0x4EC) = 0;
        if (FIELD(t, u8, 2) == 0) {
            request_room_owner_by_session_mode_candidate(FIELD(t, u8, 3));
        }
        if (is_locally_controlled_actor_candidate(t) == 1) {
            D_00491347[0] = 1;
            request_class_zero_actor_sound_from_identity_bank_candidate(t, 0);
        }
        break;
    case 1:
        break;
    }
}

void func_005A3100(Thing *t) {
    FIELD(t, u16, 0x546) |= 0x1F;
    t->unk32 = 0xFF;
    if (Char_TakeMotionChange(t)) {
        t->act[2] = 0;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, 1) = 0;
        FIELD(t, u8, 0x54B) = 0xA0;
        FIELD(t, s32, 0xBB8) |= 0x400140;
        FIELD(t, u8, 0xD14) = 1;
        FIELD(t, s16, 0x540) = 0;
        Char_SaveStart(t);
        FIELD(t, s32, 0x4E4) = 0;
        FIELD(t, s32, 0x4E8) = 0;
        FIELD(t, s32, 0x4EC) = 0;
        if (FIELD(t, u8, 2) == 0) {
            request_room_owner_by_session_mode_candidate(FIELD(t, u8, 3));
        }
        if (is_locally_controlled_actor_candidate(t) == 1) {
            D_00491347[0] = 1;
            request_class_zero_actor_sound_from_identity_bank_candidate(t, 0);
        }
        break;
    case 1:
        break;
    }
}

void f2_func_005A32B0(Thing *t) {
    FIELD(t, u16, 0x546) |= 0x1F;
    t->unk32 = 0xFF;
    if (Char_TakeMotionChange(t)) {
        t->act[2] = 0;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, 1) = 0;
        FIELD(t, u8, 0x54B) = 0xA0;
        FIELD(t, s32, 0xBB8) |= 0x400140;
        FIELD(t, u8, 0xD14) = 1;
        FIELD(t, s16, 0x540) = 0;
        Char_SaveStart(t);
        FIELD(t, s32, 0x4E4) = 0;
        FIELD(t, s32, 0x4E8) = 0;
        FIELD(t, s32, 0x4EC) = 0;
        if (FIELD(t, u8, 2) == 0) {
            request_room_owner_by_session_mode_candidate(FIELD(t, u8, 3));
        }
        if (is_locally_controlled_actor_candidate(t) == 1) {
            D_00491347[0] = 1;
            request_class_zero_actor_sound_from_identity_bank_candidate(t, 0);
        }
        break;
    case 1:
        break;
    }
}
