#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

s32 Char_FindItemSlot(DrawObjFull *o, u16 id);
void route_resource_operation_state_message_candidate(u16 a, u8 b, u8 c);
s32 func_00588F90(DrawObjFull *o, u16 slot);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void func_005F0DD0(Thing *t);
void func_005BA390(void);
void func_005BEBF0(void);
void func_00692AA0(void);
void func_0065FDB0(void);
extern u8 D_24AF3C[3];
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(Thing *t, s32 m);
void activate_actor_animation_track_banks(Thing *t);

void consume_or_transform_matching_primary_inventory_content_candidate(DrawObjFull *o, u16 id) {
    u8 v;
    u16 slot;

    if (o != NULL) {
        v = Char_FindItemSlot(o, id);
        if (v != 0) {
            slot = v;
            if ((s8)func_00588F90(o, slot)) {
                route_resource_operation_state_message_candidate(slot, ((u8 *)o)[3], 1);
            }
        }
    }
}

void set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(Thing *t) {
    FIELD(t, u8, 0xBFC) = t->act[0];
    FIELD(t, u8, 0xBFD) = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (!test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t)) {
        t->act[0] = 1;
        t->act[1] = 0;
        func_005F0DD0(t);
    } else {
        t->act[0] = 1;
        t->act[1] = 3;
        func_005F0DD0(t);
        FIELD(t, u8, 0xC54) = 1;
    }
}

void reset_pools_initialize_roster_and_session_actor_flags_candidate(void) {
    s32 i;

    func_005BA390();
    func_005BEBF0();
    func_00692AA0();
    for (i = 2; i >= 0; i--) {
        D_24AF3C[i] = 0;
    }
    (*(u8 *)0x4912D6) = 1;
    (*(u8 *)0x490104) = 0xFF;
    func_0065FDB0();
    (*(u16 *)0x3137BA) = (*(u8 *)0x308073);
}

void map_signed_response_kind_to_motion8_9_or_zero_and_activate(Thing *t, s8 k) {
    switch (k) {
    case 2:
    case 6:
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 8);
        break;
    case 7:
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 9);
        break;
    default:
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0);
        break;
    }
    activate_actor_animation_track_banks(t);
}
