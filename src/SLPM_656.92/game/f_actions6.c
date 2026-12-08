#include "common.h"
#include "ver.h"
#include "actorf2.h"
#include "gamedecl.h"

/* An entry of a wait record: a flag at 0x24, a value at 0x25 and a timer at 0x26. */
typedef struct {
    u8 pad0[0x24];
    u8 active; /* 0x24 */
    u8 value; /* 0x25 */
    s8 timer; /* 0x26 */
} WaitRec;

/* A 0x40 byte record of the room object table at D_00395720. */
typedef struct {
    s8 used; /* 0x00 */
    u8 room; /* 0x01 */
    u8 pad2[0x19];
    s8 unk1B; /* 0x1B */
    s8 unk1C; /* 0x1C */
    u8 pad1D[3];
    u32 flags; /* 0x20 */
    u8 pad24[3];
    s8 unk27; /* 0x27 */
    s8 unk28; /* 0x28 */
    u8 pad29[0x40 - 0x29];
} RoomObjRec;

extern u8 D_24B1D0;
extern RoomObjRec D_00395720[];
extern u32 D_24AFCC;
extern u8 D_00476DD0[];
extern f32 D_249310;
u16 func_001ADEF0(s32 n);
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(ActorF2 *a);
void f2_func_00687AD0(ActorF2 *a);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(ActorF2 *a);

/* Picks one of four values from a table at random for a wait record, marks the record active with a timer of 2 over D_24B1D0, and clears it again when the value is 0xFF. */
void func_0069FA90(u8 *values, WaitRec *rec) {
    rec->value = values[(func_001ADEF0(1) & 3) * 2];
    rec->active = 1;
    rec->timer = 2 / D_24B1D0;
    if (rec->value == 0xFF) {
        rec->active = 0;
    }
}

/* Clears the flags and counters of every room object record whose room no actor is in. */
void func_0068C5B0(void) {
    s32 i;
    u32 j;
    RoomObjRec *r = D_00395720;

    for (i = 0; i < 0x10; i++, r++) {
        if (r->used != 0) {
            for (j = 0; j < D_24AFCC; j++) {
                if (r->room == ((ActorF2 *)(D_00476DD0 + j * 0x1100))->unk1E2) {
                    break;
                }
            }
            if (j == D_24AFCC) {
                r->flags &= ~0x82;
                r->unk1B = 0;
                r->unk1C = 0;
                r->unk27 = 0;
                r->unk28 = 0;
            }
        }
    }
}

/* Slows the actor's animation speed by D_249310 a frame down to 1.0 and saves the actor state and routes its authority once the animation ends and the timer runs out. */
void func_00676100(ActorF2 *a) {
    f32 speed;
    s16 left;

    speed = a->unkC5C - D_249310;
    a->unkC5C = speed;
    if (speed <= 1.0f) {
        a->unkC5C = 1.0f;
    }
    if ((s8)tick_actor_animation_tracks_candidate(a, a->unkC5C) == 2) {
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(a);
        }
    }
}

/* Counts two timers down; when the second runs out routes the actor's authority, and when the animation ends with the first at zero calls f2_func_00687AD0. */
void func_00676230(ActorF2 *a) {
    s16 left;

    left = a->unkC - 1;
    a->unkC = left;
    if (left <= 0) {
        a->unkC = 0;
    }
    left = a->unkE - 1;
    a->unkE = left;
    if (left < 0) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        return;
    }
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 2 && a->unkC <= 0) {
        f2_func_00687AD0(a);
    }
}

/* Same as func_00676230 but routes when the second timer reaches zero instead of passing it. */
void func_00678430(ActorF2 *a) {
    s16 left;

    left = a->unkC - 1;
    a->unkC = left;
    if (left <= 0) {
        a->unkC = 0;
    }
    left = a->unkE - 1;
    a->unkE = left;
    if (left <= 0) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        return;
    }
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 2 && a->unkC <= 0) {
        f2_func_00687AD0(a);
    }
}

/* Returns 1 while motion 0x82 is between frame 0 and 28 or motion 0xD3 is between frame 150 and 168, otherwise 0. */
s32 func_006FF560(ActorF2 *a) {
    f32 frame;

    switch (a->unk1F2) {
    case 0x82:
        frame = a->unk1E4;
        if (!(frame < 0.0f) && frame <= 28.0f) {
            return 1;
        }
        break;
    case 0xD3:
        frame = a->unk1E4;
        if (!(frame < 150.0f) && frame <= 168.0f) {
            return 1;
        }
        break;
    }
    return 0;
}
