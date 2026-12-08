#include "common.h"
#include "actorf2.h"
#include "gamedecl.h"

typedef struct {
    s32 (*fn[3])(ActorF2 *a, ActorF2 *held);
} HeldTable;

extern u8 D_0048BF7D[];
extern u8 D_24B1D0;
extern ActorF2 *D_24B1F4;
extern u8 D_007267C8[];
extern NpcRecord D_003614F0[];
extern s16 D_24B200;
extern u8 D_24B1F8;
extern u8 D_0073C8D0[][4];
extern u8 D_0073C893[];
extern s16 D_249FC8[4];
extern HeldTable D_00720258;
extern void (*D_006F74F0[])(ActorF2 *a, s32 id, s32 angle);
extern f32 D_007201F8[];
extern u8 D_0073C890[][4];
extern u16 D_007268C0[];
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void activate_actor_animation_track_banks(ActorF2 *a);
s32 func_00346C50(const f32 *a, const f32 *b);
f32 flAbs(f32 x);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(ActorF2 *a, s32 restart, s8 group);
s32 get_first_room_owner(u16 room);
u16 func_001ADEF0(s32 n);
s32 f2_func_00687AD0(ActorF2 *a);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(ActorF2 *a);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(ActorF2 *a, Vec3 *off, s16 ang, Vec3 *hit, Vec3 *normal);
void func_006782F0(ActorF2 *a);
void publish_actor_category_dependent_c36_event_selector_candidate(ActorF2 *a, s32 n);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(ActorF2 *a, s32 act, s32 step);
void func_00678E60(ActorF2 *a, s32 motion, s32 mode);
void or_primary_animation_track_flags_82(ActorF2 *a);
void func_00615DB0(ActorF2 *a, f32 x, f32 *pos, void *table);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(ActorF2 *a, s32 act, s32 step);
s32 Char_TakeMotionChange(ActorF2 *a);
void Char_SaveStart(ActorF2 *a);
void Char_StartMotion(ActorF2 *a, s32 id, f32 start, f32 blend);
ActorF2 *Thing_GetHeldObject(ActorF2 *a);
void clear_class_zero_actor_d2c_word_candidate(ActorF2 *o);
f32 flAbs(f32 x);
s32 func_00615C30(f32 *a, f32 *b, f32 dist);
s32 f2_func_00687AD0(ActorF2 *a);
s8 func_0065AB10(ActorF2 *a, f32 *out);
s32 func_0069F590(ActorF2 *a);
s32 func_00611900(ActorF2 *a, ActorF2 *p, s32 mask, s32 id, f32 range);
s32 func_0069F620(ActorF2 *a);
s8 func_0065AC00(ActorF2 *a);

static inline s32 IdS32(s32 v) {
    return v;
}

/* Action handler: starts motion 0x205F (blending 6 frames unless the second motion is 0x205C) and then plays the animation at the speed stored at 0xBC0. */
void func_006481F0(ActorF2 *a) {
    a->unk546 |= 0xF;
    a->unk54F = 0;
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk54B = 0x1A;
        a->unkD14 = 1;
        Char_SaveStart(a);
    case 1:
        a->act[2]++;
        a->unkBC0 = 1.0f;
        or_primary_animation_track_flags_82(a);
        Char_StartMotion(a, 0x205F, 0.0f, a->unk520 == 0x205C ? 0.0f : 6.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, a->unkBC0);
        break;
    }
}

/* Finds which of the three values in D_007201F8 is nearest the actor's z position, within 1000; when one is found and a vector is given, fills it with (11488, -2700, that value); returns its index, or -1. */
s8 func_0065AB10(ActorF2 *a, f32 *out) {
    s8 best;
    f32 bestDist;
    f32 dist;
    s32 i;

    best = -1;
    bestDist = 1000.0f;
    for (i = 0; i < 3; i++) {
        dist = flAbs(a->pos[2] - D_007201F8[i]);
        if (dist < bestDist) {
            bestDist = dist;
            best = i;
        }
    }
    if (best >= 0 && out != NULL) {
        out[0] = 0x2CE0;
        out[1] = -0xA8C;
        out[2] = D_007201F8[best];
    }
    return best;
}

/* Action handler: picks the motion for the actor from the table at D_007268C0 by its timer and the byte at 0xBC5 (or keeps the stored one when its previous state was 1 step 0xA), starting it at once for motion 2 and on the next step otherwise, then refreshes the heading to the route goal. */
void func_00676430(ActorF2 *a) {
    s16 motion;

    if (a->unkBFC == 1 && a->unkBFD == 0xA) {
        a->act[2] = 2;
        func_00678E60(a, a->unkD7A, 0);
        activate_actor_animation_track_banks(a);
    } else {
        motion = D_007268C0[a->unkC + a->unkBC5 * 8];
        a->unkD7A = motion;
        if (motion == 2) {
            a->act[2] = 2;
            func_00678E60(a, a->unkD7A, 0);
            activate_actor_animation_track_banks(a);
            a->unkC55 = 0;
        } else {
            a->act[2]++;
            func_00678E60(a, 3, 0);
            activate_actor_animation_track_banks(a);
            a->unkC55 = 1;
        }
    }
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(a, 0, a->unkBB5);
}

/* Resets an actor that stands for a character record: sets flags 9 on the record, clears the actor's steps and state, puts it in state 0 and sets its value at 0x1168 from the kind at 0x105C (40 for 9, 20 for 6, otherwise 0). */
void func_006A08C0(ActorF2 *a) {
    NpcRecord *npc;

    npc = &D_003614F0[a->unkFD1];
    npc->flags |= 9;
    a->unkFEF = 0;
    a->unkFEE = 0;
    a->unkFED = 0;
    a->unkFEC = 0;
    a->act[0] = 0;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
    a->unkFD4 = 0;
    a->unkFD3 = 0;
    a->unkFEB = 1;
    ActorF2_EnterState(a, 0);
    switch (a->unk105C) {
    case 3:
    default:
        a->unk1168 = 0;
        break;
    case 6:
        a->unk1168 = 20;
        break;
    case 9:
        a->unk1168 = 40;
        break;
    }
}

/* Takes hold of the actor's held object: remembers it, hands a pending 1 at 0xB36 over to it as 6, works out which side of the actor it lies on, runs the handler the byte at 0x141 selects and returns what the handler of its byte at 5 returns. */
u8 func_006594C0(ActorF2 *a) {
    HeldTable table;
    ActorF2 *held;
    s32 angle;

    table = D_00720258;
    held = Thing_GetHeldObject(a);
    a->unk11C = (s32)held;
    if (a->unkB36 == 1) {
        a->unkB36 = 0;
        held->unkB36 = 6;
    }
    angle = (s16)func_00346C50(a->pos, held->pos);
    a->unkB37 = (u32)(u16)((u16)(angle - a->rot[1]) + 0x4000) >> 15;
    D_006F74F0[a->unk141](a, 0x12, angle);
    if (a->unk138 > 0) {
        clear_class_zero_actor_d2c_word_candidate(held);
    }
    return table.fn[a->unk5](a, held);
}

/* Hands the actor's state over to its next move: saves the current state and clears the steps; with a low value in the table at 0xC00 it enters state 1 step 0x19, otherwise (unless f2_func_00687AD0 takes over) it picks step 0x1C when the target is within 150, else 0x1B, and starts it. */
void func_00685810(ActorF2 *a) {
    ActorF2 *target;

    target = a->target;
    if (target != NULL) {
        a->unkBFC = a->act[0];
        a->unkBFD = a->act[1];
        a->act[2] = 0;
        a->act[3] = 0;
        /* match: integer sum with an identity inline, for the original's operand order */
        if (*(s16 *)(a->unkC43 * 2 + (a->unkC42 * 0x14 + IdS32((s32)a)) + 0xC00) < 0xFA0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 1, 0x19);
            return;
        }
        if (f2_func_00687AD0(a) == 0) {
            if (func_00615C30(target->pos, a->pos, 150.0f) != 0) {
                a->act[0] = 1;
                a->act[1] = 0x1C;
            } else {
                a->act[0] = 1;
                a->act[1] = 0x1B;
            }
            func_006782F0(a);
            publish_actor_category_dependent_c36_event_selector_candidate(a, 0);
        }
    }
}

/* Action handler: follows its target while that has flag 0x800 and the probe at (0, 110, 120) from the actor's heading finds a wall, otherwise it starts motion 0x34 on the next step; routes the actor's authority when the target is gone or lacks the flag. */
void func_00678720(ActorF2 *a) {
    Vec3 hit;
    Vec3 normal;
    Vec3 off;
    ActorF2 *target;

    target = a->target;
    a->unkC9E = 1;
    tick_actor_animation_tracks_candidate(a, 1.0f);
    if (target == NULL) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        return;
    }
    if (!(target->unkBB8 & 0x800)) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        return;
    }
    off.x = 0.0f;
    off.y = 110.0f;
    off.z = 120.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(a, &off, a->rot[1], &hit, &normal) != 2) {
        a->act[2]++;
        a->unk115 |= 1;
        func_00678E60(a, 0x34, 0);
        return;
    }
    func_00615DB0(a, 10.0f, a->unkC60, D_007267C8);
}

/* When the local player is in the actor's room and the actor's value at 0xD28 is spent, picks which of the three heights it is nearest and chooses its next step from that (steps 0xB or 0xC with a variant byte); returns 1 when it chose, otherwise 0. */
s8 func_0065AC00(ActorF2 *a) {
    ActorAltF2 *alt = (ActorAltF2 *)a;

    if (D_0048BF7D[0] == get_first_room_owner(a->unk1E2)) {
        if (alt->unkD28 <= 0) {
            alt->unkBBB = func_0065AB10(a, NULL);
            a->act[0] = 1;
            switch (alt->unkBBB) {
            case 0:
                a->act[1] = 0xC;
                a->act[3] = 1;
                break;
            case 1:
                if (func_001ADEF0(1) & 1) {
                    a->act[1] = 0xB;
                    a->act[3] = 0;
                } else {
                    a->act[1] = 0xC;
                    a->act[3] = 2;
                }
                break;
            case 2:
                a->act[1] = 0xB;
                a->act[3] = 1;
                break;
            }
            return 1;
        }
    }
    return 0;
}

/* Returns a value by the actor's motion (0x78 or 0x79) and how far its animation has got: three frame limits (32, 54, 122) pick one of four values for each motion; 0 for any other motion. */
s32 func_0069F850(ActorF2 *a) {
    f32 frame;

    switch (a->unk1F2) {
    case 0x78:
        frame = a->unk1E4;
        if (frame <= 32.0f) {
            return 0x64;
        }
        if (frame <= 54.0f) {
            return 0x76;
        }
        if (frame <= 122.0f) {
            return 0x4E;
        }
        return 0x64;
    case 0x79:
        frame = a->unk1E4;
        if (frame <= 32.0f) {
            return 0x16;
        }
        if (frame <= 54.0f) {
            return 0x28;
        }
        if (frame <= 122.0f) {
            return 0xAA;
        }
        return 0x16;
    default:
        return 0;
    }
}

/* Action handler: probes the point (0, 110, 120) from the actor's heading; when the probe hits it enters state 1 step 0x12, otherwise it picks 0 or 0x20 (when the byte at 0xBB2 is set) or 0 or 1 at random as the step and starts it. */
void func_00685070(ActorF2 *a) {
    Vec3 hit;
    Vec3 normal;
    Vec3 off;

    off.y = 110.0f;
    off.x = 0.0f;
    off.z = 120.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(a, &off, a->rot[1], &hit, &normal) == 1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 1, 0x12);
        return;
    }
    if (a->unkBB2 != 0) {
        if (func_001ADEF0(1) & 1) {
            ((ActorAltF2 *)a)->unkBB8 = 0;
        } else {
            ((ActorAltF2 *)a)->unkBB8 = 0x20;
        }
    } else if (func_001ADEF0(1) & 1) {
        ((ActorAltF2 *)a)->unkBB8 = 1;
    } else {
        ((ActorAltF2 *)a)->unkBB8 = 0;
    }
    a->act[0] = 1;
    a->act[1] = *(u8 *)((s32)a + 0xBB8); /* match: read back through an integer address */
    func_006782F0(a);
    publish_actor_category_dependent_c36_event_selector_candidate(a, 0);
}

/* When func_0069F620 accepts and the distance at 0xBEC is within 200, picks a random number (0 to 15) and, on 11 or more, enters state 2 step 0xFF with step byte 7 or 8 by a roll of func_00611900; returns 1 when it did, otherwise 0. */
s32 func_0069ED00(ActorF2 *a) {
    if (!(func_0069F620(a) & 0xFF)) {
        return 0;
    }
    if (!(a->unkBEC <= 200.0f)) {
        return 0;
    }
    if (a->unkD7C != 0) {
        D_24B1F8 = func_001ADEF0(1) & 0xF;
        if (D_24B1F8 > 0xA) {
            a->act[0] = 2;
            a->act[2] = 0xFF;
            a->act[3] = 0;
            if ((u16)func_00611900(a, D_24B1F4, 0x10000, 0x16, 200.0f) & 1) {
                a->act[1] = 7;
            } else {
                a->act[1] = 8;
            }
            return 1;
        }
        return 0;
    }
    return 0;
}

/* Unless func_0069F590 refuses, picks one of sixteen move sets at random, copies its three steps into the actor's state bytes and sets its timer from a random entry of D_249FC8 (scaled by D_24B1D0), starting the actor's step 0xFF. */
void func_0069EEE0(ActorF2 *a) {
    s32 i;
    u8 flag;

    if (func_0069F590(a) == 0) {
        D_24B1F8 = func_001ADEF0(1) & 0xF;
        D_24B200 = 0;
        while ((i = D_24B200) < 3) {
            a->act[i] = D_0073C890[D_24B1F8][i];
            D_24B200++;
        }
        a->act[2] = 0xFF;
        a->act[3] = 0;
        flag = D_0073C893[D_24B1F8 * 4];
        a->unkD83 = flag;
        if (flag != 0) {
            ((ActorAltF2 *)a)->unkD6E = 0x1E;
        }
        a->unkE = D_249FC8[func_001ADEF0(1) & 3];
        a->unkE = a->unkE / D_24B1D0;
    }
}

/* Picks one of sixteen move sets at random, copies its three steps into the actor's state bytes and sets its timer from a random entry of D_249FC8 (scaled by D_24B1D0), starting the actor's step 0xFF; returns 1. */
s32 func_0069EFE0(ActorF2 *a) {
    s32 i;
    u8 flag;

    D_24B1F8 = func_001ADEF0(1) & 0xF;
    D_24B200 = 0;
    while ((i = D_24B200) < 3) {
        a->act[i] = D_0073C8D0[D_24B1F8][i];
        D_24B200++;
    }
    a->act[2] = 0xFF;
    a->act[3] = 0;
    flag = D_0073C893[D_24B1F8 * 4];
    a->unkD83 = flag;
    if (flag != 0) {
        ((ActorAltF2 *)a)->unkD6E = 0x1E;
    }
    a->unkE = D_249FC8[func_001ADEF0(1) & 3];
    a->unkE = a->unkE / D_24B1D0;
    return 1;
}
