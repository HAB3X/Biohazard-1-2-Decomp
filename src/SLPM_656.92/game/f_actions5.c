#include "common.h"
#include "ver.h"
#include "actorf2.h"
#include "gamedecl.h"

/* One halfword of a 0x60 byte row of the player table. */
typedef struct {
    s16 val; /* 0x00 */
    u8 pad2[0x5E];
} HalfRow;

/* A 0x40 byte record of the room object table at D_00395720. */
typedef struct {
    s8 used; /* 0x00 */
    u8 pad1[0x18];
    u8 hasValue; /* 0x19 */
    u8 pad1A[4];
    s8 value; /* 0x1E */
    u8 pad1F[1];
    u32 flags; /* 0x20 */
    u8 pad24[3];
    u8 unk27; /* 0x27 */
    u8 pad28[0x40 - 0x28];
} RoomObjRec;

typedef struct {
    u8 pad0[3];
    u8 bit; /* 0x03 */
} BitMsg;

extern HalfRow D_0071A06E[];
extern RoomObjRec D_00395720[];
extern s16 D_00726CF0[];
extern u8 D_24B1D0;
s32 func_00708350(ActorF2 *a);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(ActorF2 *a, s32 restart, s8 group);
void turn_actor_toward_world_position_with_bounded_step_candidate(ActorF2 *a, f32 *pos, s16 step);
void func_00678E60(ActorF2 *a, s32 motion, s8 mode);
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void activate_actor_animation_track_banks(ActorF2 *a);
void route_actor_authority_to_alternate_control_bank_or_local_default_candidate(ActorF2 *a);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(ActorF2 *a, u8 first);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(ActorF2 *a);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(ActorF2 *a);
s32 func_0057E600(ActorF2 *a);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(ActorF2 *a, s32 state, s32 x);
void request_spatial_actor_sound_in_bank_twelve_candidate(ActorF2 *a, s32 sound, s32 x);
void func_00688950(RoomObjRec *r);

/* Counts frames while func_00708350 holds and, after 30 of them, sets byte 0xC54 to 0x47 and restarts the count. */
void func_00708F90(ActorF2 *a) {
    if (func_00708350(a) != 0) {
        a->unkD66++;
        if (a->unkD66 >= 0x1E) {
            a->unkC54 = 0x47;
            a->unkD66 = 0;
        }
    }
}

/* Returns half of the value stored in the actor's room object record when the record is in use and has a value, otherwise 0. */
s8 func_0068AED0(ActorF2 *a) {
    s32 id = ((ActorAltF2 *)a)->unkCC0;
    RoomObjRec *r;

    if (id < 0) {
        return 0;
    }
    r = &D_00395720[id & 0x1F];
    if (r->used == 0 || r->hasValue == 0) {
        return 0;
    }
    return r->value / 2;
}

/* Returns 1 when the actor's step selects 0 or 1 and the count at 0x140 is larger than that number, in action 3 only. */
s32 func_00687D20(ActorF2 *a) {
    u8 n;

    if (a->act[0] != 3) {
        return 0;
    }
    switch (a->act[1]) {
    case 0:
        n = 0;
        break;
    case 1:
        n = 1;
        break;
    default:
        return 0;
    }
    if (a->unk140 > n) {
        return 1;
    }
    return 0;
}

/* Action handler: steers the actor toward the point at 0xC60 and, when the animation passes its end, starts the motion stored at 0xD7A. */
void func_00676530(ActorF2 *a) {
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(a, 1, a->unkBB5);
    turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6);
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
        a->act[2]++;
        func_00678E60(a, a->unkD7A, 0);
        activate_actor_animation_track_banks(a);
    }
}

/* Action handler like func_00676530 that hands over to the authority router when flag 0x800 is set and otherwise moves to step 2. */
void func_00676660(ActorF2 *a) {
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(a, 1, a->unkBB5);
    turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6);
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
        if (a->unkCB0 & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(a);
            return;
        }
        a->act[2] = 2;
    }
}

/* Action handler: starts motion 3 with a timer taken from table D_00726CF0 by the player row's value. */
void func_00683BF0(ActorF2 *a) {
    a->act[2]++;
    a->unk54F = 1;
    a->unkD92 = 1;
    a->unkE = D_00726CF0[D_0071A06E[a->unkBB0].val];
    func_00678E60(a, 3, 0);
    activate_actor_animation_track_banks(a);
}

/* Action handler: starts motion 3 with a timer of 0x78 over D_24B1D0 and then picks the scene program for the actor's resource. */
void func_00682D90(ActorF2 *a) {
    a->unk546 = 0xF;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    a->act[2]++;
    a->unkD92 = 1;
    a->unkE = 0x78 / D_24B1D0;
    func_00678E60(a, 3, 0);
    activate_actor_animation_track_banks(a);
    choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(a, a->unkAD0);
}

/* Action handler: steers toward the point at 0xC60, counts the timer at 0xE down to zero and moves to the next step when flag 0x800 is set. */
void func_006765C0(ActorF2 *a) {
    s16 left;

    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(a, 1, a->unkBB5);
    turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6);
    tick_actor_animation_tracks_candidate(a, 1.0f);
    left = a->unkE - 1;
    a->unkE = left;
    if (left <= 0) {
        save_actor_prior_state_then_route_initial_authority_bank_candidate(a);
        return;
    }
    if (a->unkCB0 & 0x800) {
        a->act[2]++;
    }
}

/* Action handler: routes to the category handler when the animation ends, or enters state 2 and plays sound 0xE when the actor is ready. */
void func_0067ACD0(ActorF2 *a) {
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        return;
    }
    if (a->unkB36 == 1 && func_0057E600(a) != 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 2, 2);
        a->unkCB0 |= 0x2000;
        request_spatial_actor_sound_in_bank_twelve_candidate(a, 0xE, 0);
    }
}

/* Clears a request bit in the room object record for the id and releases the record once its flags or request bits run out. */
void func_0068BB30(u8 id, BitMsg *msg) {
    RoomObjRec *r = &D_00395720[id & 0x1F];

    if (r == NULL || r->used == 0) {
        return;
    }
    r->unk27 &= ~(1 << msg->bit);
    if ((r->flags & 2) || r->unk27 == 0) {
        r->flags &= ~2;
        func_00688950(r);
    }
}
