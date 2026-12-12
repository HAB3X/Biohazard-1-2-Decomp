/* GAME.BIN (File 1): guarded drafts, second set. Each sits under NON_MATCHING with one line on what differs; the
   original assembly still builds. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "thing.h"

/* An enemy as the hit-reaction code sees it. */
typedef struct HitThing {
    s8 active;              /* 0x000 */
    s8 visible;             /* 0x001 */
    u8 type;                /* 0x002 */
    u8 pad3;
    u8 unk4;                /* 0x004: 6 and 9 are the two kinds with their own reaction */
    u8 pad5[3];
    u8 act[4];              /* 0x008: action, its step and sub-steps */
    u8 pad0C[0x38 - 0xC];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x092 */
    u8 pad94[0x115 - 0x94];
    u8 flags115;            /* 0x115 */
    u8 pad116[0x11C - 0x116];
    void *held;             /* 0x11C: the object it is holding or held by */
    u8 pad120[0x138 - 0x120];
    s32 unk138;             /* 0x138 */
    u8 pad13C[4];
    u8 unk140;              /* 0x140: how it was hit: 1 or 2 count as a hard hit */
    u8 handler;             /* 0x141: its entry in D_006F74F0 */
    u8 pad142;
    u8 unk143;              /* 0x143: bit 4 raises the alarm */
    u8 pad144[0x544 - 0x144];
    s16 hp;                 /* 0x544 */
    u8 pad546[0xB1E - 0x546];
    u8 unkB1E;              /* 0xB1E: 1 hit by the held object, 6 hit */
    u8 behind;              /* 0xB1F: the held object is behind it */
    u8 padB20[0xB24 - 0xB20];
    struct HitThing *unkB24;    /* 0xB24: the one that hit it */
    u8 padB28[0xB98 - 0xB28];
    u8 set;                 /* 0xB98: its entry in D_0071A030 */
    u8 padB99[2];
    u8 unkB9B;              /* 0xB9B */
    u8 padB9C[2];
    u8 unkB9E;              /* 0xB9E */
    u8 padB9F[0xBA3 - 0xB9F];
    u8 unkBA3;              /* 0xBA3 */
    u8 padBA4[0xBE8 - 0xBA4];
    u8 lastAct[2];          /* 0xBE8: action and step before this update */
    u8 padBEA[0xCEF - 0xBEA];
    u8 unkCEF;              /* 0xCEF */
    u8 padCF0[0xD1C - 0xCF0];
    u8 slots[0x10];         /* 0xD1C */
} HitThing;

extern void (*D_006F74F0[])(HitThing *t, u8 a);
extern u8 D_0071A075[];
extern u8 D_0023AD28;
void *Thing_GetHeldObject(HitThing *t);
s32 func_00346C50(f32 *from, f32 *to);
void clear_class_zero_actor_d2c_word_candidate(void *o);
s32 apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(HitThing *t, void *held, s16 lim);
s32 test_actor_state_outside_specific_primary_three_four_actions_candidate(HitThing *t);
void func_00554600(HitThing *t, s32 n);
void Net_ReportHit(HitThing *t);
void enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(HitThing *t);
s8 enter_hit_response_state(HitThing *t);
void enter_actor_primary_four_response(HitThing *t);
s32 test_actor_primary_three_substates_two_three_four_six_eight_candidate(HitThing *t);
s32 test_hit_response_below_limit(HitThing *t);
s32 test_actor_primary_four_substates_zero(HitThing *t);
s32 test_actor_primary_four_motion_frame_transition_windows_candidate(HitThing *t);
s32 test_actor_nonpositive_health_and_roster_status_one_candidate(HitThing *t);
void refresh_actor_control_and_store_explicit_substate_candidate(HitThing *t, u8 motion);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(void *t, s8 n);
void initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(u8 *args, u8 *slots);

/* Marks the one that hit `t` (if any) as having hit, so the hit is reported once. */
#define REPORT_HIT(t) \
    do { \
        if ((t)->unkB24 != NULL) { \
            (t)->unkB24->unkB1E = 6; \
            (t)->unkB1E = 6; \
        } \
        Net_ReportHit(t); \
    } while (0)

/* Reacts to a hit on an enemy that is in a hit-reaction action: reports the hit, takes its damage and picks its next
   reaction from its action and step. Always returns 1. */
s32 func_00678750(HitThing *t) {
    HitThing *held;
    void (*handler)(HitThing *, u8);
    u8 result;
    s32 hardHit = 0;
    s8 finished = 0;
    u8 motion;

    held = Thing_GetHeldObject(t);
    t->held = held;
    if (t->unkB1E == 1) {
        t->unkB1E = 0;
        if (held != NULL && (held->type == 0 || held->type == 1)) {
            held->unkB1E = 6;
        }
    }
    if (held != NULL) {
        t->behind = (u32)(u16)((u16)((s16)func_00346C50(t->pos, held->pos) - t->yaw) + 0x4000) >> 15;
    } else {
        t->behind = 0;
    }
    handler = D_006F74F0[t->handler];
    if (t->unkB9B & 1) {
        handler(t, 0x11);
    } else {
        handler(t, 1);
    }
    if (t->unk138 > 0) {
        clear_class_zero_actor_d2c_word_candidate(held);
    }
    result = apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(t, held, 1000);
    if ((t->unk4 == 6 || t->unk4 == 9) && result == 2) {
        result = 0;
    }
    if (test_actor_state_outside_specific_primary_three_four_actions_candidate(t) != 0 && (t->unk143 & 0x10)) {
        if (!(D_0071A075[t->set * 0x60] & 8)) {
            func_00554600(t, 3);
        }
        D_0071A075[t->set * 0x60] |= 8;
    }
    t->lastAct[0] = t->act[0];
    t->lastAct[1] = t->act[1];

    if (t->act[0] == 2) {
        t->flags115 |= 1;
        switch (t->act[1]) {
        case 0:
        case 1:
            if (t->act[2] < 6) {
                REPORT_HIT(t);
                if (result) {
                    enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
                } else {
                    hardHit = enter_hit_response_state(t);
                }
            } else if (result) {
                enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
            } else if ((t->unkCEF != 0 && t->unk140 == 1) || t->unk140 == 2) {
                hardHit = enter_hit_response_state(t);
            } else {
                t->unkCEF = 1;
                initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
            }
            break;
        case 2:
            if (t->act[2] < 4) {
                REPORT_HIT(t);
                if (result) {
                    enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
                } else {
                    hardHit = enter_hit_response_state(t);
                }
            } else if (result) {
                enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
            } else {
                initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
            }
            break;
        case 8:
            if (t->act[2] < 5) {
                REPORT_HIT(t);
                t->hp = 0;
                result = 1;
                enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
            } else {
                initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
                return 1;
            }
            break;
        default:
            if (result) {
                enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
            } else {
                hardHit = enter_hit_response_state(t);
            }
            break;
        }
    } else if (t->act[0] == 3) {
        if (test_actor_primary_three_substates_two_three_four_six_eight_candidate(t) != 0) {
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
        } else if (result) {
            enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
        } else if (test_hit_response_below_limit(t) != 0) {
            hardHit = enter_hit_response_state(t);
        } else {
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
        }
    } else if (t->act[0] == 4) {
        if (test_actor_primary_four_substates_zero(t) != 0) {
            if (result == 1) {
                enter_actor_primary_four_response(t);
            } else {
                initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
            }
        } else if (test_actor_primary_four_motion_frame_transition_windows_candidate(t) != 0) {
            if (result) {
                enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
            } else if (t->unk140 == 1 || t->unk140 == 2) {
                hardHit = enter_hit_response_state(t);
            } else {
                initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
            }
        } else if (result) {
            enter_actor_primary_four_response(t);
            finished = 1;
        } else if (t->unk140 == 2) {
            enter_actor_primary_four_response(t);
            hardHit = 1;
            finished = 1;
        } else {
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
        }
    } else {
        if (result) {
            enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
        } else {
            hardHit = enter_hit_response_state(t);
            if (t->unk4 == 6 || t->unk4 == 9) {
                initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
            }
        }
    }

    if (result == 1) {
        if (t->unk4 == 6) {
            motion = 8;
        } else if (t->unk4 == 9) {
            motion = 9;
        } else if (test_actor_nonpositive_health_and_roster_status_one_candidate(t) != 0) {
            if (t->unkBA3 == 1) {
                motion = 0xB;
            } else {
                motion = 0xA;
            }
        } else if (t->unkBA3 == 1) {
            motion = 2;
        } else {
            motion = 0;
        }
        refresh_actor_control_and_store_explicit_substate_candidate(t, motion);
        D_0071A075[t->set * 0x60] = 1;
    } else if (result == 2 || hardHit != 0) {
        if (t->unk4 == 6) {
            t->act[0] = 3;
            t->act[1] = 6;
        } else {
            D_0071A075[t->set * 0x60] = 2;
            t->unkB9E = t->unkBA3 == 1 ? 2 : 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 9);
        }
    }
    if (t->act[0] == 4) {
        t->act[3] = finished;
    }
    return 1;
}

/* A door's trigger zone as the door-approach code reads it (an entry of the zone list, kind 0). */
typedef struct DoorTrigger {
    u8 pad0[0x28];
    struct DoorTrigger *next;   /* 0x28 */
    u8 pad2C[4];
    u8 kind;                    /* 0x30: 0 for a door */
    u8 pad31[0x40 - 0x31];
    s32 id;                     /* 0x40: the door's switch */
    s32 room2;                  /* 0x44: the room on the other side */
    s32 id2;                    /* 0x48: its switch there */
    s32 model;                  /* 0x4C: whose matrix (D_00470090) */
    s32 shape;                  /* 0x50: its entry in D_0023A8F0, D_006D7600 */
    s32 type;                   /* 0x54 */
    s32 yaw;                    /* 0x58 */
    u8 pad5C[4];
    s32 state;                  /* 0x60: 0-3 */
} DoorTrigger;

/* A character or enemy as the door-approach code sees it. */
typedef struct {
    u8 pad0[2];
    u8 type;                    /* 0x02: 0 walking through, 1 waiting, 2 other kinds that open doors */
    u8 character;               /* 0x03 */
    u8 pad4[0x38 - 4];
    f32 pos[3];                 /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                    /* 0x092 */
    u8 pad94[0xAB8 - 0x94];
    u8 atDoor;                  /* 0xAB8 */
    u8 motion;                  /* 0xAB9 */
    u8 padABA;
    s8 doorModel;               /* 0xABB */
    f32 startPos[3];            /* 0xABC: where it was when it reached the door */
    s32 doorYaw;                /* 0xAC8 */
    f32 reach;                  /* 0xACC */
} DoorActor;

extern DoorTrigger *D_0023BD90;
extern s16 D_0023BD88;
extern u8 D_0023A8F0[];         /* per door shape: its first motion */
extern u8 D_00470090[];
extern u8 D_0048BFC4[];
extern u8 D_004747C1[];
extern u16 D_0048AFB2[][6];
extern u16 D_0048AFB4[][6];
extern f32 D_006D7600[][3];
extern f32 D_006D7630[][3];
extern f32 D_006D76C0[][3];
extern u16 D_003065AA[];
void FlagWord_ClearTold(s32 row, s32 bit, s32 col);
void flmatGetTrans(f32 *out, const f32 *m);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
void func_00590B40(s32 a);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);

#define DOOR_MATRIX(d) ((f32 *)(D_00470090 + ((d)->model << 6) + 0xB20))
#define DOOR_REACH 168.0f

/* Starts `a` walking through the door whose switch is `doorId`: picks its motion and the offset it starts from by
   the door's state and shape, and remembers where it began. `opener` 5 is a player opening the door. */
#ifdef NON_MATCHING /* OTHER, 331 words off, confidence high, second reader checked every branch, constant and call against the assembly: the original repeats each vector-offset block where this shares one, and leaves the offset unset for other actor types (zeroed here, which only differs for types above 2); next: write the offset blocks out per case */
void func_00550220(u8 opener, s32 doorId, DoorActor *a) {
    DoorTrigger *z;
    DoorTrigger *door;
    f32 offset[3] = { 0.0f, 0.0f, 0.0f };

    if (D_0023BD88 == 0x80) {
        return;
    }
    door = NULL;
    for (z = D_0023BD90; z != NULL; z = z->next) {
        if (z->kind == 0 && z->id == (doorId & 0xFF)) {
            door = z;
        }
    }
    if (door == NULL) {
        return;
    }
    flmatGetTrans(a->pos, DOOR_MATRIX(door));

    switch (a->type) {
    case 0:
        if (D_0048BFC4[0] != 0) {
            flvecApplyMat33(offset, D_006D7600[door->type], DOOR_MATRIX(door));
            break;
        }
        a->doorModel = door->model;
        if (a->character == D_0048BF60.unk1D) {
            D_0048AFB2[D_003065AA[1]][0] |= (u16)(1 << door->id);
        }
        switch (door->state) {
        case 0:
            FlagWord_ClearTold(D_003065AA[1], door->id, 3);
            FlagWord_ClearTold(door->room2, door->id2, 3);
            if (D_0048AFB4[D_003065AA[1]][0] & (1 << door->id)) {
                a->reach = DOOR_REACH;
                a->motion = D_0023A8F0[door->shape] + 0x1F;
            } else if (opener == 5 && a->character == D_0048BF60.unk1D) {
                a->reach = DOOR_REACH;
                a->motion = D_0023A8F0[door->shape] + 0x1F;
            } else {
                a->motion = D_0023A8F0[door->shape] + 1;
                func_00590B40(2);
            }
            break;
        case 1:
            if (opener == 5 && a->character == D_0048BF60.unk1D) {
                a->reach = DOOR_REACH;
                a->motion = 0x2F;
            } else {
                a->reach = DOOR_REACH;
                a->motion = 0x1A;
                func_00590B40(2);
            }
            break;
        case 3:
            if (opener == 5 && a->character == D_0048BF60.unk1D) {
                a->reach = DOOR_REACH;
                a->motion = 0x30;
            } else {
                a->reach = DOOR_REACH;
                a->motion = 0x29;
                func_00590B40(2);
            }
            break;
        }
        if (a->motion == 0x1A || a->motion == 0x29) {
            flvecApplyMat33(offset, D_006D7630[door->shape], DOOR_MATRIX(door));
        } else {
            flvecApplyMat33(offset, D_006D7600[door->shape], DOOR_MATRIX(door));
        }
        break;
    case 1:
        a->doorModel = door->model;
        a->motion = D_0023A8F0[door->shape] + 1;
        flvecApplyMat33(offset, D_006D7600[door->shape], DOOR_MATRIX(door));
        break;
    case 2:
        if (a->character != 1 && a->character != 0x29 && a->character != 0x16 && a->character != 0x2B) {
            return;
        }
        a->doorModel = door->model;
        switch (door->state) {
        case 0:
            if (D_004747C1[door->id * 0x60] == 0
                && !(opener == 5 || (D_0048AFB4[D_003065AA[1]][0] & (1 << door->id)))) {
                a->motion = D_0023A8F0[door->shape] + 1;
            } else {
                a->motion = 7;
                a->reach = DOOR_REACH;
            }
            break;
        case 1:
            a->reach = DOOR_REACH;
            a->motion = 0x1A;
            break;
        case 3:
            a->reach = DOOR_REACH;
            a->motion = 0x29;
            break;
        }
        if (a->character == 0x2B && (a->motion == 0x1A || a->motion == 0x29)) {
            flvecApplyMat33(offset, D_006D7630[door->shape], DOOR_MATRIX(door));
        } else {
            flvecApplyMat33(offset, D_006D76C0[door->shape], DOOR_MATRIX(door));
        }
        break;
    }
    func_003404F0(a->pos, a->pos, offset);
    a->doorYaw = door->yaw;
    a->yaw = door->yaw;
    a->startPos[0] = a->pos[0];
    a->startPos[1] = a->pos[1];
    a->startPos[2] = a->pos[2];
    a->atDoor = 1;
}
#endif

/* An enemy as the wait-time code sees it. */
typedef struct {
    u8 pad0[4];
    u8 unk4;                /* 0x04 */
    u8 pad5[3];
    u8 act[4];              /* 0x08: action, its step and sub-steps */
    s16 unkC;               /* 0x0C: a second countdown */
    s16 timer;              /* 0x0E: frames to wait */
    u8 pad10[0x9A - 0x10];
    s16 unk9A;              /* 0x09A */
    u8 pad9C[0x544 - 0x9C];
    s16 hp;                 /* 0x544 */
    u8 pad546[0xB9B - 0x546];
    u8 unkB9B;              /* 0xB9B */
    u8 padB9C[0xC2A - 0xB9C];
    u8 unkC2A;              /* 0xC2A */
} WaitThing;

extern u8 D_0023BF7C;           /* frames per game frame */
u16 func_001ADEF0(s32 n);
s16 func_00603480(void);
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(WaitThing *t, u8 kind);
void randomize_actor_primary_one_substate_d_counter_when_related_and_phase_zero_candidate(WaitThing *t);

/* Sets an enemy's wait before its next move from its action and step: a fixed, random or difficulty-scaled number of
   frames (-1 when a downed fighter should not wait at all). */
#ifdef NON_MATCHING /* REG-ONLY, 95 words off, confidence high: asm read in full; the divisions by the frame-rate byte and the signed remainders compile to different shift and compare sequences; next: try the remainders on s32 temporaries */
void func_006782F0(WaitThing *t) {
    u8 step;

    t->timer = 0;
    t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0x19:
        case 0:
            t->timer = func_00603480();
            break;
        case 0x1A:
        case 1:
            t->timer = (func_001ADEF0(1) % 600 + 300) / D_0023BF7C;
            break;
        case 8:
        case 7:
        case 3:
        case 2:
            t->timer = (func_001ADEF0(1) & 1) + 2;
            break;
        case 0xD:
            t->timer = (func_001ADEF0(1) & 1) + 2;
            t->timer |= (s16)((func_001ADEF0(1) & 7) << 8);
            break;
        case 6:
            t->unkC = 60 / D_0023BF7C;
            t->timer = func_001ADEF0(1) % 4 * 30 + 60;
            break;
        case 0x1C:
            t->unkC = 180 / D_0023BF7C;
            t->timer = func_001ADEF0(1) % 5 * 30 + 120;
            break;
        case 4:
            t->unkC = func_001ADEF0(1) & 7;
            t->timer = (func_001ADEF0(1) & 1) + 2;
            break;
        case 0xA:
            t->unkC = func_001ADEF0(1) & 7;
            t->timer = func_001ADEF0(1) % 4 * 30 + 90;
            break;
        case 0x18:
            t->timer = 30;
            break;
        case 0x1D:
            t->unkC = t->unk9A;
            break;
        case 0x1F:
            t->unkC = 120 / D_0023BF7C;
            t->timer = ((func_001ADEF0(1) & 3) * 60 + 60) / D_0023BF7C;
            break;
        case 0x24:
            t->timer = 120 / D_0023BF7C;
            break;
        }
        break;
    case 2:
        if (t->act[1] == 0 || t->act[1] == 1) {
            t->unkC = (func_001ADEF0(1) & 3) + 4;
        }
        break;
    case 4:
        if (t->unk4 == 6) {
            t->timer = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, t->unkC2A);
            break;
        }
        step = t->act[1];
        if ((t->unkB9B & 1) && t->hp < 0 && (step == 0 || step == 2)) {
            t->act[2] = step >> 1;
            t->act[1] = 7;
        } else if ((step < 4 && (step & 1) == 0) || step == 9) {
            if (t->hp > 0) {
                t->timer = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, t->unkC2A);
            } else {
                t->timer = -1;
            }
        }
        break;
    }
    randomize_actor_primary_one_substate_d_counter_when_related_and_phase_zero_candidate(t);
}
#endif

/* One row of the in-game item menu's lists (0x98 bytes); bit 7 of its first byte makes it a double-width entry. */
typedef struct {
    u8 flags;
    u8 pad1[0x97];
} ItemMenuRow;

/* The item menu's state as the cursor placement reads it: twelve rows for each of four players, then two more rows. */
typedef struct {
    u8 pad0[0x20];
    ItemMenuRow rows[51];   /* 0x20 */
    u8 pad1E68[0x3109 - 0x1E68];
    u8 itemCursor[4];       /* 0x3109: per player, the item cursor */
} ItemMenu;

extern u32 D_0023BE14;          /* how many players */
extern s16 D_006FFC80[][2];     /* where each player's item list starts (x, y) */
extern u8 D_00720B80[];
extern u16 D_003065AA[];
extern DrawObjFull D_00476DD0[];
s32 test_any_room_owner_by_session_mode(s32 player);

#define LIST_X(n) ((s16)(D_006FFC80[n][0] - 2))
#define LIST_Y(n) ((s16)(D_006FFC80[n][1] + 0x30))
#define ROW_STEP 0x34

/* Works out where the item menu's cursor sits on screen for list entry `entry` of player `player` and stores it, with
   the entry's double-width flag, in one of the menu's two cursor records (`second` picks which); `which` picks the
   list the entry belongs to. The player's list starts lower the more other players in the room come before it. */
#ifdef NON_MATCHING /* REG-ONLY, 221 words off, confidence high: asm read in full; the three list cases repeat the same counting loop, which the original writes out each time with its own s16 truncations; next: write the loops out and keep x and y as s16 locals */
void func_006AEA40(s32 entry, u8 *outEntry, u8 player, s32 which, s32 second) {
    ItemMenu *menu;
    ItemMenuRow *row;
    s16 before = 0;
    s16 x;
    s16 y;
    s32 firstX;
    s32 count;
    s32 col;
    s32 i;
    u32 p;

    if (player != D_0048BF60.unk1D) {
        for (p = 0; p < D_0023BE14; p++) {
            if (p == D_0048BF60.unk1D) {
                continue;
            }
            if (test_any_room_owner_by_session_mode(p) == 1 && D_003065AA[1] == D_00476DD0[p].unk1E2) {
                before++;
            }
            if (p == player) {
                break;
            }
        }
    }

    menu = (ItemMenu *)D_0023BFBC;
    count = (u8)entry;
    if (which == 0) {
        row = &menu->rows[player * 12];
        x = LIST_X(before);
        y = LIST_Y(before);
        firstX = x;
        if (count >= 4) {
            row = &menu->rows[player * 12];
            x = LIST_X(0) + ROW_STEP;
            y = LIST_Y(0) + (s16)((menu->itemCursor[player] >> 1) * ROW_STEP + 4);
        } else {
            col = 0;
            for (i = 0; i < count; i++) {
                if (row->flags & 0x80) {
                    x = firstX;
                    y += ROW_STEP;
                    col += 2;
                } else {
                    if ((col & 1) == 0) {
                        x += ROW_STEP;
                    } else {
                        x = firstX;
                        y += ROW_STEP;
                    }
                    col++;
                }
                row++;
            }
        }
    } else if (which == 1) {
        row = &menu->rows[49];
        x = LIST_X(0) + ROW_STEP;
        y = LIST_Y(0) + (s16)((menu->itemCursor[player] >> 1) * ROW_STEP + 4);
    } else {
        row = &menu->rows[50];
        x = LIST_X(0);
        y = LIST_Y(0);
        firstX = x;
        col = 0;
        for (i = 0; i < count; i++) {
            if (row->flags & 0x80) {
                x = firstX;
                y += ROW_STEP;
                col += 2;
            } else {
                if ((col & 1) == 0) {
                    x += ROW_STEP;
                } else {
                    x = firstX;
                    y += ROW_STEP;
                }
                col++;
            }
            row++;
        }
    }

    if (second == 0) {
        D_00720B80[0xC] = entry;
        D_00720B80[0xD] = (row->flags & 0x80) ? 1 : 0;
        *(s16 *)&D_00720B80[0xE] = x;
        *(s16 *)&D_00720B80[0x10] = y;
    } else {
        D_00720B80[0x12] = entry;
        D_00720B80[0x13] = (row->flags & 0x80) ? 1 : 0;
        *(s16 *)&D_00720B80[0x14] = x;
        *(s16 *)&D_00720B80[0x16] = y;
        D_00720B80[0x23] = 1;
    }
    *outEntry = entry;
}
#endif

/* A player character as the ready-weapon action sees it. */
typedef struct {
    u8 pad0[2];
    u8 type;                /* 0x002 */
    u8 pad3[5];
    u8 act[4];              /* 0x008: action, its step and sub-steps */
    u8 padC[0x10 - 0xC];
    s16 repeat;             /* 0x010: frames until the next repeat */
    u8 pad12[0x24 - 0x12];
    s32 target;             /* 0x024: the aim's target */
    u8 pad28[0xB98 - 0x28];
    u8 character;           /* 0xB98 */
    u8 padB99[2];
    u8 condition;           /* 0xB9B */
    u8 padB9C[0xBA4 - 0xB9C];
    s32 flags;              /* 0xBA4 */
    u8 padBA8[0xBCD - 0xBA8];
    u8 unkBCD;              /* 0xBCD */
    u8 padBCE[0xC7C - 0xBCE];
    u8 item;                /* 0xC7C: the item in hand (0: none) */
    u8 padC7D[0xCA8 - 0xC7D];
    u16 weapon;             /* 0xCA8: the held weapon's kind */
    u8 padCAA[0xCDC - 0xCAA];
    u8 aimSlot;             /* 0xCDC: 0xFF none */
    u8 padCDD[0xF78 - 0xCDD];
    Ctrl ctrl;              /* 0xF78 */
} ReadyActor;

/* A weapon kind's record (0x44 bytes). */
typedef struct {
    u32 flags;              /* 0x00 */
    u8 unk4;
    u8 kind;                /* 0x05: 0xC for the kind with no aim pose */
    u8 pad6[0x44 - 6];
} WeaponInfo;

extern WeaponInfo D_006E5940[];
extern f32 D_006D5700[];
extern ItemSlot D_003967D0[];
extern u8 D_0030659C[];
s32 Char_CheckZonesAndIdle(ReadyActor *o);
void Char_SaveStart(ReadyActor *o);
void Char_TakeOutItem(ReadyActor *o, u8 item);
u16 Char_GetHeldWeaponKind(ReadyActor *o);
s32 Char_PickAimTarget(ReadyActor *o);
s32 enter_character_specific_secondary_action_fourteen_to_twentyseven(ReadyActor *o);
s32 select_resource_use_action_from_quantity_class_template_and_character_flags(ReadyActor *o);
void update_local_actor_resource_pose_pitch_candidate(ReadyActor *o, s32 aiming);

#define START_ACTION(o, step) \
    do { \
        (o)->act[0] = 2; \
        (o)->act[1] = (step); \
        (o)->act[2] = 0; \
        (o)->act[3] = 0; \
        Char_SaveStart(o); \
    } while (0)

/* The standing ready-weapon action of a player: takes the weapon out, starts the aim, the fire or the reload
   from the buttons, and counts down the repeat delay. Returns 1 when it started another action. */
#ifdef NON_MATCHING /* the first 0x16c bytes match; after that the original has 16 more words: a nop in the delay slot after the act[1] test and an explicit branch after the character == 0 test, which ours folds away */
s32 apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(ReadyActor *o) {
    s32 character;
    s32 item;
    WeaponInfo *weapon;

    if (o->act[1] == 1 && o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 0x440)) {
        START_ACTION(o, 7);
        return 1;
    }
    item = o->item;
    if (item != 0 && D_003967D0[(u8)item].active == 0) {
        Char_TakeOutItem(o, item);
        o->item = 0;
    }
    o->weapon = Char_GetHeldWeaponKind(o);
    if ((o->ctrl.pressed & 0x20) && select_resource_use_action_from_quantity_class_template_and_character_flags(o) != 0) {
        return 1;
    }
    if ((o->ctrl.pressed & 0x10) && enter_character_specific_secondary_action_fourteen_to_twentyseven(o) != 0) {
        return 1;
    }
    if (o->ctrl.pressed & 0x800) {
        o->target = Char_PickAimTarget(o);
        if (o->aimSlot != 0xFF) {
            START_ACTION(o, 0xA);
            return 1;
        }
    }

    character = o->character;
    if (o->act[1] == 1 && (character == 5 || character == 1 || character == 0)) {
        switch (o->act[2]) {
        case 0:
            if (D_0030659C[0] != 0) {
                o->repeat = D_006D5700[character] / 2.0f;
            } else {
                o->repeat = D_006D5700[character];
            }
            break;
        case 0xB:
            if (character == 1) {
                if (o->unkBCD != 1 || !(D_006E5940[o->weapon].flags & 0x10000)) {
                    break;
                }
            } else if (o->unkBCD != 1 || o->condition >= 2 || !(D_006E5940[o->weapon].flags & 0x800) || D_003967D0[o->item].unk24 == 0) {
                break;
            }
            if (o->repeat > 0) {
                o->repeat--;
            } else if (!(o->flags & 0x800)) {
                o->act[2] = 0xC;
            }
            break;
        }
    }

    switch (o->ctrl.cur & 0xC) {
    case 8:
        START_ACTION(o, 5);
        return 1;
    case 4:
        START_ACTION(o, 6);
        return 1;
    default:
        weapon = &D_006E5940[o->weapon];
        if (weapon->kind != 0xC) {
            update_local_actor_resource_pose_pitch_candidate(o, (weapon->flags & 2) ? 1 : 0);
        }
        return 0;
    }
}
#endif

/* A key of a move: the offset it reaches and the frame it is reached at (a negative frame ends the list). */
typedef struct {
    f32 offset;
    s32 frame;
} MoveKey;

/* A task that moves a bound model slot along keyframes, and the task that spawned it. */
typedef struct SlotTask SlotTask;
typedef struct {
    u8 pad0[0x74];
    SlotTask *children[2]; /* 0x74 */
    u8 pad7C;
    u8 done;                /* 0x7D: how many of its children have finished */
} SlotOwner;

struct SlotTask {
    u8 pad0[4];
    u8 moveIndex;           /* 0x04: its entry in D_0023B320 */
    u8 pad5;
    u8 slot;                /* 0x06: the model slot it moves */
    u8 pad7;
    u8 step;                /* 0x08: 0 start, 1 and 3 move, 2 wait, 4 and up clean up */
    u8 pad9[3];
    s16 time;               /* 0x0C: frames into the current key pair */
    s16 key;                /* 0x0E: the current key */
    u8 pad10[2];
    s16 delay;              /* 0x12: frames to wait in step 2 */
    u8 pad14[0x28 - 0x14];
    SlotOwner *owner;      /* 0x28 */
    u8 pad2C[4];
    f32 pose[16];           /* 0x30: the slot's matrix when it started; moved along x */
    u8 pad70[0x10];
    f32 angle;              /* 0x80: (the yaw task) its angle in degrees */
    f32 angleStep;          /* 0x84: degrees per frame */
};

extern MoveKey *D_0023B320[];
extern u8 D_00470090[];
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void unbind_model_slot_and_clear_external_pose_pointer(s32 slot);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
void request_bank2_sound_remapped(f32 *pos, s32 a);
extern u8 D_0030659C[];

#define SLOT_MATRIX(slot) ((f32 *)(D_00470090 + ((slot) << 6) + 0xB20))

/* Moves a bound model slot along a keyframed horizontal path (the keys of `moves`), tells the task that spawned it when
   each part is done, and releases the slot at the end. */
#ifdef NON_MATCHING /* STATIC-HELPER, 130 words off (measured with the body written into the function), confidence high: asm of both functions read in full and identical except the key list; the original has the body twice and keeps the model matrix base in a saved register; next: write the body out in each function */
static void slide_along_keys(SlotTask *t, MoveKey **moves) {
    MoveKey *key;
    f32 x;
    f32 local[3];
    f32 step[3];
    s32 i;
    s32 steps;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        for (i = 0; i < 16; i++) {
            t->pose[i] = SLOT_MATRIX(t->slot)[i];
        }
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, t->pose);
        request_bank2_sound_remapped(&SLOT_MATRIX(t->slot)[12], 0x19);
        break;
    case 1:
    case 3:
        steps = D_0030659C[0] + 1;
        for (i = 0; i < steps; i++) {
            key = &moves[t->moveIndex][t->key];
            x = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame)
                + key[0].offset;
            t->time++;
            if (t->time >= key[1].frame) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
                if (t->owner != NULL) {
                    t->owner->done++;
                }
            }
            local[0] = x;
            local[1] = 0.0f;
            local[2] = 0.0f;
            flvecApplyMat33(step, local, t->pose);
            t->pose[12] = SLOT_MATRIX(t->slot)[12] + step[0];
            t->pose[14] = SLOT_MATRIX(t->slot)[14] + step[2];
        }
        break;
    case 2:
        t->delay--;
        if (t->delay <= 0) {
            if (t->owner != NULL) {
                t->owner->done++;
            }
            request_bank2_sound_remapped(&SLOT_MATRIX(t->slot)[12], 0x1A);
            t->step++;
            t->time = 0;
            t->key = 0;
            t->moveIndex++;
        }
        break;
    default:
        for (i = 0; i < 2; i++) {
            if (t->owner->children[i] == t) {
                t->owner->children[i] = NULL;
            }
        }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        func_005436F0(t);
        break;
    }
}

void tick_bound_model_slot_horizontal_keyframe_task_and_parent_completion_candidate(SlotTask *t) {
    slide_along_keys(t, D_0023B320);
}

extern MoveKey *D_0023B198[];

/* The same slide with the scene's other key lists (a second horizontal curve), run for a task that notifies its parent. */
void task_bind_scene_matrix_run_two_horizontal_curves_and_notify_parent_candidate(SlotTask *t) {
    slide_along_keys(t, D_0023B198);
}
#endif

/* An attacker or victim as the contact value code reads it. */
typedef struct {
    u8 pad0[2];
    u8 type;                /* 0x002 */
    u8 kind;                /* 0x003 */
    u8 pad4[0x38 - 4];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0xB98 - 0x44];
    u8 character;           /* 0xB98 */
    u8 padB99[0xBC4 - 0xB99];
    f32 damageScale;        /* 0xBC4 */
} ContactActor;

/* One hit record: its kind code (200 and up carry their own power) and what class of reaction it asks for. */
typedef struct {
    u8 pad0[2];
    s16 power;              /* 0x02 */
    u8 pad4[0x11 - 4];
    u8 reaction;            /* 0x11 */
    u8 pad12;
    u8 code;                /* 0x13 */
} ContactRecord;

extern s16 *D_00707390[];       /* per attacker kind: its table by hit code and distance band (value, class) */
extern s16 D_00700090[];        /* per hit code: its base percentage */
f32 flvecCalcDistance(const f32 *a, const f32 *b);

/* Works out the damage value of a hit `rec` from `attacker` on `victim` (scaled by `scale`) and the class of
   reaction it asks for (0 to 2, written to `reactionOut`). */
#ifdef NON_MATCHING /* 1 word fewer, about 20 words differ: the second early compare uses $v0 where the original uses $at; the multiply of damage by damageScale and scale is scheduled differently around the -32767 constant load; the upper clamp ends with a branch to the exit where the original has an empty-then plus jump; the tail's result and reactionOut registers differ */
s32 compute_category_and_distance_scaled_contact_value_candidate(ContactActor *attacker, ContactActor *victim,
                                                                ContactRecord *rec, u8 *reactionOut, f32 scale) {
    f32 dist;
    f32 value;
    s16 band;
    s16 percent;
    s16 damage;
    s32 result;
    s16 *entry;
    s16 *table;
    u8 code = rec->code;

    if (code >= 200) {
        *reactionOut = rec->reaction;
        return (s32)((f32)rec->power * victim->damageScale);
    }
    if (code >= 0x80) {
        *reactionOut = 0;
        return 0;
    }
    dist = flvecCalcDistance(attacker->pos, victim->pos);
    if (dist < 200.0f) {
        band = 0;
    } else if (dist < 600.0f) {
        band = 1;
    } else {
        band = 2;
    }
    table = D_00707390[attacker->kind];
    if (table != NULL) {
        entry = &table[(band + rec->code * 3) * 2];
        percent = entry[0];
        *reactionOut = entry[1];
    } else {
        *reactionOut = 0;
        percent = 100;
    }
    damage = percent * D_00700090[rec->code] / 100;
    if (victim->type == 0 && victim->character == 1) {
        u8 c = rec->code;
        switch (c) {
        case 0x22:
        case 0x23:
        case 0x26:
        case 0x27:
        case 0x29:
        case 0x2A:
        case 0x35:
        case 0x36:
        case 0x37:
            damage = 1.5f * damage;
            break;
        }
    }
    value = (f32)damage * victim->damageScale * scale;
    if (value < (f32)-0x7FFF) {
        value = (f32)-0x7FFF;
    } else if (value <= (f32)0x7FFF) {
    } else {
        value = (f32)0x7FFF;
    }
    result = (s32)value;
    if (!(scale <= 1.0f) && *reactionOut < 2) {
        (*reactionOut)++;
    }
    return (s16)result;
}
#endif

/* A thrown pose effect (a pose work record) as its flight task sees it. */
typedef struct {
    u8 pad0[5];
    u8 unk5;                /* 0x005: which entry of D_006D5610 it follows */
    u8 pad6[2];
    u8 step;                /* 0x008: 0 start, 1 fly, 2 wait, 3 and up release */
    u8 pad9[3];
    s16 life;               /* 0x00C: frames left to fly */
    u8 padE[0x38 - 0xE];
    f32 pos[3];             /* 0x038 */
    f32 prevPos[3];         /* 0x044 */
    f32 mtx[16];            /* 0x050 */
    u8 pad90[0xF0 - 0x90];
    f32 speed;              /* 0x0F0 */
    u8 padF4[0x114 - 0xF4];
    u8 unk114[2];
    u8 flags115;            /* 0x115: bit 0 hides it */
    u8 unk116;              /* 0x116: 1 and 2 may make a sound */
    u8 unk117[4];           /* 0x117: all 0xFF when free */
    u8 pad11B[0x188 - 0x11B];
    u8 unk188;              /* 0x188 */
} PoseShot;

/* What a thrown effect becomes when it hits: per entry, the hit kind it answers to, the descriptor that replaces it and
   a packed sound. */
typedef struct {
    u8 match;
    u8 next;
    u8 sound;
} ShotReplacement;

extern ShotReplacement D_006D5610[6];
void construct_type1a_effect_copying_parent_matrix_candidate(PoseShot *o);
void flvecApplyMat33_2(f32 *out, const f32 *m);
void route_packed_sound_byte(PoseShot *o, u8 sound);
void attach_contact_descriptor_from_three_banks_to_owner_packet(PoseShot *o, s32 descriptor, s32 mode);
void construct_dual_pool_white_transient_light_from_point_surface_query_candidate(f32 *pos);
void clear_pose_work_active_and_render_flags_then_return_pool_record(PoseShot *o);

/* Flies a thrown pose effect forward 50 units a frame; when its time runs out or it hits, it picks the descriptor that
   replaces it (a white flash for 0x6B) or is released. */
#ifdef NON_MATCHING /* REG-ONLY, 123 words off, confidence high: asm read in full; the loop's early exit and the vector zeroing are laid out differently; next: try a pointer walk over the replacement table */
void advance_fifty_unit_pose_projectile_then_select_contact_replacement_and_release(PoseShot *o) {
    f32 step[3] = { 0.0f, 0.0f, 0.0f };
    u8 i;

    switch (o->step) {
    case 0:
        o->speed = 50.0f;
        o->prevPos[0] = o->pos[0];
        o->prevPos[1] = o->pos[1];
        o->prevPos[2] = o->pos[2];
        o->step++;
        o->life = 0x3C;
        construct_type1a_effect_copying_parent_matrix_candidate(o);
        break;
    case 1:
        o->prevPos[0] = o->pos[0];
        o->prevPos[1] = o->pos[1];
        o->prevPos[2] = o->pos[2];
        step[2] = o->speed;
        flvecApplyMat33_2(step, o->mtx);
        o->pos[0] += step[0];
        o->pos[1] += step[1];
        o->pos[2] += step[2];
        o->life--;
        if (o->life <= 0) {
            o->step = 3;
            o->flags115 |= 1;
            break;
        }
        if (o->unk116 == 0) {
            break;
        }
        for (i = 0; i < 6; i++) {
            if (o->unk5 == D_006D5610[i].match) {
                if (o->unk117[0] == 0xFF && o->unk117[1] == 0xFF && o->unk117[2] == 0xFF && o->unk117[3] == 0xFF
                    && o->unk188 == 0 && (o->unk116 == 1 || o->unk116 == 2)) {
                    route_packed_sound_byte(o, D_006D5610[i].sound);
                }
                i = D_006D5610[i].next;
                break;
            }
        }
        if (i >= 0x64) {
            o->step = 2;
            o->flags115 &= ~1;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, i, 0);
            if (i == 0x6B) {
                construct_dual_pool_white_transient_light_from_point_surface_query_candidate(o->pos);
            }
        } else {
            o->step = 3;
            o->flags115 |= 1;
        }
        break;
    case 2:
        o->step = 3;
        o->flags115 |= 1;
        break;
    default:
        clear_pose_work_active_and_render_flags_then_return_pool_record(o);
        break;
    }
}
#endif

/* A UI sprite description (12 bytes): where it is drawn is in x and y. */
typedef struct {
    s32 unk0;
    s16 x;                  /* 0x04 */
    s16 y;                  /* 0x06 */
    s32 unk8;
} UiSprite;

extern u8 *D_006FE520[];        /* per action menu: its action list, ended by 0xFF */
extern s16 D_006FED50[][2];     /* the position of each action's row (x, y) */
extern UiSprite D_006FED70;     /* the row's background */
extern UiSprite D_006FED7C;     /* the highlight over the chosen row */
extern u8 D_00720B82;           /* the chosen row */
extern u8 D_00720BA0;           /* the popup is open */
extern u8 D_00720BA1;           /* which action menu */
void draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(UiSprite *s, s32 n, u32 color);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_font_line_and_advance_size(s32 size);
void set_active_font_packed_rgba(u32 rgba);
u8 *get_inventory_menu_label(s32 n);
void func_001B43C0(u8 *text);

/* Draws the item action popup: a background and a label for each action of the open menu, and a highlight behind the
   chosen one. */
#ifdef NON_MATCHING /* REG-ONLY, 82 words off, confidence high: asm read in full; the original keeps the stack addresses of the sprite fields in saved registers; next: write the x and y stores through pointers */
void draw_inventory_action_popup_from_ff_terminated_numeric_action_list_candidate(void) {
    UiSprite row;
    UiSprite highlight;
    u8 *action;
    s32 i;
    s16 x;
    s16 y;

    if (D_00720BA0 == 0) {
        return;
    }
    action = D_006FE520[D_00720BA1];
    if (action == NULL || *(u8 *)((u8 *)D_0023BFBC + 0x3038) >= 5) {
        return;
    }
    set_font_line_and_advance_size(0x10);
    set_active_font_packed_rgba(0x80808080);
    row = D_006FED70;
    highlight = D_006FED7C;
    for (i = 0; *action != 0xFF; i++, action++) {
        x = D_006FED50[i][0];
        y = D_006FED50[i][1];
        row.x = x;
        row.y = y;
        draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&row, 1, -1);
        if (D_00720B82 == i) {
            highlight.x = x;
            highlight.y = y;
            draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&highlight, 1, -1);
        }
        set_active_font_cursor_xy(x + 0x12, y + 4);
        if (D_00720BA1 == 9 && *action == 4) {
            func_001B43C0(get_inventory_menu_label(0xB));
        } else {
            func_001B43C0(get_inventory_menu_label(*action - 1));
        }
    }
}
#endif

/* A sprite of the item message window's background (0x24 bytes). */
typedef struct {
    s16 x;                  /* 0x00 */
    s16 y;                  /* 0x02 */
    u8 pad4[0x1C];
    void **uvSlots;         /* 0x20 */
} BgSprite;

/* The item message window's background block (D_0023BFD4). */
typedef struct {
    u8 pad0[0x30];
    s32 uvSlot;             /* 0x30: which of the slots is in use */
    u8 pad34[0x58 - 0x34];
    s32 slots[8];           /* 0x58 */
} BgBlock;

extern BgBlock *D_0023BFD4;
extern s32 D_006FFAA4[9];
extern s32 D_006FFAC8[9];
extern s16 D_0023B208[];        /* the x of each of the three columns */
extern u8 D_00723F9E;           /* the chosen column */
void func_006A9E20(BgSprite *spr);
void write_item_message_background_uv_scroll(BgBlock *bg, s32 slot);

/* Draws the item message window's three column backgrounds, then the chosen column's highlight, and updates the
   background's scrolling picture. */
#ifdef NON_MATCHING /* REG-ONLY, 61 words off, confidence high: asm read in full; the original copies the two sprite templates word by word through registers; next: copy as nine words in a loop */
void func_006AA100(void) {
    BgBlock *bg = D_0023BFD4;
    BgSprite spr;
    s32 i;

    spr = *(BgSprite *)D_006FFAA4;
    for (i = 0; i < 3; i++) {
        spr.x = D_0023B208[i] + 7;
        spr.y = 0x1C;
        func_006A9E20(&spr);
    }
    spr = *(BgSprite *)D_006FFAC8;
    spr.uvSlots = (void **)&bg->slots[0];
    spr.x = D_0023B208[D_00723F9E] + 7;
    spr.y = 0x1C;
    func_006A9E20(&spr);
    write_item_message_background_uv_scroll(bg, bg->slots[bg->uvSlot]);
}
#endif

/* A character or enemy standing in a door's trigger zone, as the zone code sets it up. */
typedef struct {
    u8 pad0[2];
    u8 type;                    /* 0x002 */
    u8 kind;                    /* 0x003 */
    u8 padAB8[0xAB8 - 4];
    u8 atDoor;                  /* 0xAB8 */
    u8 motion;                  /* 0xAB9 */
    u8 unkABA;                  /* 0xABA */
    u8 padABB;
    f32 startPos[3];            /* 0xABC */
    s32 doorYaw;                /* 0xAC8 */
    f32 reach;                  /* 0xACC */
    s8 doorId;                  /* 0xAD0 */
    s8 unkAD1;                  /* 0xAD1 */
    u8 padAD2[0xAEA - 0xAD2];
    s16 unkAEA;                 /* 0xAEA */
    u8 padAEC[0xB99 - 0xAEC];
    u8 unkB99;                  /* 0xB99 */
    u8 padB9A[0x102D - 0xB9A];
    s8 unk102D;                 /* 0x102D */
    u8 pad102E[0x115C - 0x102E];
    s8 unk115C;                 /* 0x115C */
} ZoneActor;

/* A door's trigger zone of kind 1 as the interaction code reads it. */
typedef struct {
    u8 pad0[0x34];
    ZoneActor *who;             /* 0x34 */
    u8 pad38[8];
    s32 id;                     /* 0x40 */
    s32 room2;                  /* 0x44 */
    s32 id2;                    /* 0x48 */
    u8 pad4C[0x5C - 0x4C];
    f32 pos[3];                 /* 0x5C */
    s32 yaw;                    /* 0x68 */
    u32 kind;                   /* 0x6C */
    u8 pad70[0x84 - 0x70];
    u16 flagRef;                /* 0x84: the session flag to raise (bits 12 to 15 its kind, low 9 its number) */
    s8 unk86;
    u8 pad87;
    s8 unk88;                   /* 0x88 */
} ProxyZone;

extern u8 D_006D6D70[];         /* per zone kind: its motion */
extern f32 D_006D7740[][3];
extern f32 D_006D7760[][3];
extern u16 D_003065AA[];
s32 is_locally_controlled_actor(void *o);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void set_missing_session_flag(s32 kind, s32 number);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);

/* Hands the one standing in a door's trigger zone its door: the door's id, motion, direction and where to start, and
   (when it is our own character) raises the zone's session flag once. */
#ifdef NON_MATCHING /* REG-ONLY, 42 words off, confidence high: asm and jump table read in full; the original writes the repeated door-actor stores per case in a different order; next: reorder the four stores of the first switch */
void collision_proxy_publish_kind_one_interaction_and_optional_room_transition_candidate(ProxyZone *z) {
    ZoneActor *a = z->who;
    f32 mat[16];
    f32 offset[3];

    switch (a->type) {
    case 0:
        a->doorId = z->id + 0x10;
        a->unkAD1 = -1;
        a->atDoor = 1;
        a->motion = D_006D6D70[z->kind];
        a->unkABA = 1;
        if (is_locally_controlled_actor(a) != 0) {
            D_0048BF60.unk35 = z->id2;
            D_0048BF60.unk37 = 2;
            D_003065AA[3] = D_003065AA[0];
            D_003065AA[4] = z->room2;
        }
        break;
    case 1:
        a->doorId = z->id;
        a->unkAD1 = -1;
        a->atDoor = 1;
        a->motion = D_006D6D70[z->kind];
        a->unkABA = 1;
        a->unk102D = z->id2;
        a->unk115C = z->room2;
        break;
    case 2:
        a->doorId = z->id;
        a->unkAD1 = -1;
        a->atDoor = 1;
        a->motion = D_006D6D70[z->kind];
        a->unkABA = 1;
        break;
    }

    switch (z->kind) {
    case 0:
        a->unkAEA = 0;
        /* fall through */
    case 7:
        a->doorYaw = z->yaw;
        a->startPos[0] = z->pos[0];
        a->startPos[1] = z->pos[1];
        a->startPos[2] = z->pos[2];
        a->reach = 168.0f;
        break;
    case 8:
        a->unkAEA = 0;
        a->doorYaw = z->yaw;
        a->startPos[0] = z->pos[0];
        a->startPos[1] = z->pos[1];
        a->startPos[2] = z->pos[2];
        a->reach = 0.0f;
        break;
    case 1:
        a->doorYaw = z->yaw;
        func_00340310(0, z->yaw, 0, mat);
        flvecApplyMat33(offset, D_006D7740[a->unkB99], mat);
        func_003404F0(a->startPos, z->pos, offset);
        break;
    case 2:
    case 4:
    case 3:
    case 5:
        a->doorYaw = z->yaw;
        func_00340310(0, z->yaw, 0, mat);
        flvecApplyMat33(offset, D_006D7760[a->unkB99], mat);
        func_003404F0(a->startPos, z->pos, offset);
        a->reach = 168.0f;
        break;
    }

    if (a->type == 0 && a->kind == D_0048BF60.unk1D && z->unk88 == 1) {
        z->unk88 = -1;
        set_missing_session_flag((s32)(z->flagRef & 0xF000) >> 12, z->flagRef & 0x1FF);
    }
}
#endif

/* A door's definition as the zone code reads it. */
typedef struct {
    u8 pad0[0x40];
    s32 id;                     /* 0x40: the door's switch */
    s32 room2;                  /* 0x44: the room on the other side */
    s32 id2;                    /* 0x48: its switch there */
    s32 model;                  /* 0x4C: whose matrix */
    u8 pad50[0x58 - 0x50];
    s32 yaw;                    /* 0x58 */
    u8 pad5C[0x73 - 0x5C];
    s8 call;                    /* 0x73: 1 until its session flag is raised */
    u16 flagRef;                /* 0x74: the session flag to raise (bits 12 to 15 its kind, low 9 its number) */
} DoorDef;

/* A character or enemy standing in a kind 0 door zone, as the zone code sets it up. */
typedef struct {
    u8 pad0[2];
    u8 type;                    /* 0x002 */
    u8 kind;                    /* 0x003 */
    u8 pad4[0xAB8 - 4];
    u8 atDoor;                  /* 0xAB8 */
    u8 motion;                  /* 0xAB9 */
    u8 unkABA;                  /* 0xABA */
    s8 doorModel;               /* 0xABB */
    u8 padABC[0xAC8 - 0xABC];
    s32 doorYaw;                /* 0xAC8 */
    f32 reach;                  /* 0xACC */
    s8 doorId;                  /* 0xAD0 */
    s8 unkAD1;                  /* 0xAD1 */
} DoorZoneActor;


/* A door's trigger zone of kind 0 and the one standing in it. */
typedef struct {
    u8 pad0[0x34];
    DoorZoneActor *who;         /* 0x34 */
    u8 pad38[8];
    DoorDef *door;              /* 0x40 */
    u8 pad44[0x54 - 0x44];
    s32 shape;                  /* 0x54: its entry in D_0023A8F0 */
} DoorProxyZone;

/* Hands the one standing in a door's trigger zone the door's motion and direction; our own character also marks the
   door as seen and notes the room it is going to. Others do nothing. */
#ifdef NON_MATCHING /* REG-ONLY, 48 words off, confidence high: asm read in full; 111 against 112 instructions, the original orders the stores of the seen-door branch differently; next: move the room-note stores after the flag set */
void DoorZone_TouchPrompt(DoorProxyZone *z) {
    DoorDef *door = z->door;
    DoorZoneActor *a = z->who;

    switch (a->type) {
    case 2:
        a->motion = 7;
        a->atDoor = 1;
        a->reach = 168.0f;
        a->unkAD1 = -1;
        break;
    case 0:
        if (a->kind != D_0048BF60.unk1D) {
            return;
        }
        if (is_locally_controlled_actor(a) != 0) {
            D_003065AA[3] = D_003065AA[0];
            D_003065AA[4] = door->room2;
            D_0048BF60.unk35 = door->id2;
            D_0048BF60.unk37 = 5;
            D_0048AFB2[D_003065AA[1]][0] |= (u16)(1 << door->id);
        }
        a->reach = 168.0f;
        a->motion = D_0023A8F0[z->shape] + 0x1F;
        a->atDoor = 1;
        a->unkABA = 1;
        a->doorId = door->id;
        a->unkAD1 = -1;
        break;
    case 1:
        return;
    }
    a->doorYaw = (u16)(door->yaw - 0x8000);
    a->doorModel = door->model;
    if (a->type == 0 && a->kind == D_0048BF60.unk1D && door->call == 1) {
        door->call = -1;
        set_missing_session_flag((s32)(door->flagRef & 0xF000) >> 12, door->flagRef & 0x1FF);
    }
}
#endif


/* The job that shows a delayed text request and removes it when the time is up. */
typedef struct {
    u8 pad0[5];
    u8 mode;                /* 0x05 */
    u8 pad6[2];
    u8 step;                /* 0x08: 0 wait, 1 show, 2 and up finish */
    u8 pad9[3];
    s16 time;               /* 0x0C: how long it stays up */
    s16 bank;               /* 0x0E */
    s16 delay;              /* 0x10: frames before it shows */
    s16 entry;              /* 0x12 */
    u8 pad14[0x70 - 0x14];
    f32 x;                  /* 0x70 */
    f32 y;                  /* 0x74 */
} TextJob;

void remove_text_bank_messages(s32 bank, s32 entry);
void adapt_text_bank_layout_parameters_then_apply_auxiliary_flags_candidate(s32 bank, s32 entry, s32 x, s32 y, s32 color, s32 mode);

extern u8 D_0071A000[];
extern u8 D_006DC780[];
extern EnemySet D_0071A030[];
s32 is_session_submode_1_or_2();
void encode_float_xyz(f32 *xyz, u8 *out, s32 a, u8 *b);
void publish_shared_record_message(Thing *t);

/* Records a change to an enemy's set entry (its new room, and for kind 0x33 the position it was last at) in the
   shared message buffer and publishes it; only in the modes where the session shares actors. */
void update_actor_record_state_and_optional_type33_payload_candidate(Thing *t, s32 room, s8 kind) {
    EnemySet *rec;
    f32 pos[3];
    u8 spare;

    if (is_session_submode_1_or_2() != 0 && t->unkB9C != 1) {
        D_0071A000[0] = kind;
        D_0071A000[1] = D_006DC780[kind];
        D_0071A000[3] = t->set;
        rec = &D_0071A030[t->set];
        pos[0] = rec->pos[0];
        pos[1] = rec->pos[1];
        pos[2] = rec->pos[2];
        switch (kind) {
        case 0x33:
            D_0071A000[4] = room;
            D_0071A000[5] = 0;
            spare = 0;
            encode_float_xyz(pos, &D_0071A000[6], 0, &spare);
            break;
        }
        rec->room = room;
        rec->unk23[1] = 0;
        rec->unk39 = 0;
        publish_shared_record_message(t);
    }
}

/* What sampling a piece's scene track gives: where it is, how big it is and how it is turned. */
typedef struct {
    f32 translation[3];
    f32 scale[3];
    s16 angle[4];
} PieceChannels;

/* A joint effect's program record, as the piece builder reads it. */
typedef struct {
    u8 pad0[4];
    u8 flags;               /* 0x004: bit 7 makes the piece follow its own angles instead of the camera */
    u8 pad5[0x10 - 5];
    s16 frame;              /* 0x010: the frame of the program's tracks */
    u8 pad12[0x44 - 0x12];
    f32 pos[3];             /* 0x044 */
    u8 pad50[0x80 - 0x50];
    f32 camOffset[3];       /* 0x080 */
    u8 pad8C[0x94 - 0x8C];
    s16 spin;               /* 0x094 */
    u8 pad96[0x1F0 - 0x96];
    f32 *matrix;            /* 0x1F0: the matrix its offset is rotated by (0: none) */
    u8 **tracks;            /* 0x1F4: its track data (a pointer to the data's base at 0x1C) */
    u8 pad1F8[0x206 - 0x1F8];
    u16 trackGroup;         /* 0x206 */
    f32 color[3];           /* 0x208 */
} JointProgram;

/* A piece the effect draws: its colour, position, angles and scale. */
typedef struct {
    u8 pad0[0xC];
    f32 color[3];           /* 0x0C */
    u8 pad18[0x24 - 0x18];
    f32 pos[3];             /* 0x24 */
    s16 angle[4];           /* 0x30 */
    f32 scale[3];           /* 0x38 */
} EffectPiece;

void sample_scene_track_group_into_piece_scale_translation_and_angle_channels(JointProgram *p, PieceChannels *out, u16 group, s32 index);
void sample_piece_type_eleven_channels_as_one_minus_value_over_sixteen(JointProgram *p, EffectPiece *piece);
void sample_texture_offsets(JointProgram *p, EffectPiece *piece, u16 group, s32 index);
void adjust_child_position_relative_to_camera_candidate(JointProgram *p, EffectPiece *piece, f32 distance);

/* Fills a piece of a joint effect from the effect's scene track at `index` (counted from 1): its position (with the
   effect's own offset), colour, angles and scale, shifted to face the camera unless the piece follows its own angles.
   Returns 1 when it filled the piece. */
#ifdef NON_MATCHING /* REG-ONLY, 109 words off, confidence high: asm read in full; the original keeps the piece and program pointers in saved registers and copies the vector as a doubleword and a word; next: copy the offset with a struct assignment */
s32 apply_joint_effect_piece_program_rgb_transform_and_optional_camera_offset_candidate(JointProgram *p, EffectPiece *piece, s32 index) {
    PieceChannels ch;
    f32 offset[3];
    s32 i;

    if (piece == NULL || index == 0) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        ch.translation[i] = 0.0f;
        ch.scale[i] = 1.0f;
    }
    for (i = 0; i < 4; i++) {
        ch.angle[i] = 0;
    }
    sample_scene_track_group_into_piece_scale_translation_and_angle_channels(p, &ch, p->trackGroup, index - 1);
    sample_piece_type_eleven_channels_as_one_minus_value_over_sixteen(p, piece);
    sample_texture_offsets(p, piece, p->trackGroup, index - 1);
    if (p->matrix != NULL) {
        flvecApplyMat33(offset, ch.translation, p->matrix);
    } else {
        offset[0] = ch.translation[0];
        offset[1] = ch.translation[1];
        offset[2] = ch.translation[2];
    }
    piece->pos[0] = p->pos[0] + offset[0];
    piece->pos[1] = p->pos[1] + offset[1];
    piece->pos[2] = p->pos[2] + offset[2];
    piece->color[0] = p->color[0];
    piece->color[1] = p->color[1];
    piece->color[2] = p->color[2];
    if (!(p->flags & 0x80)) {
        piece->pos[0] += p->camOffset[0];
        piece->pos[1] += p->camOffset[1];
        piece->pos[2] += p->camOffset[2];
        adjust_child_position_relative_to_camera_candidate(p, piece, 20.0f);
        piece->pos[0] -= p->camOffset[0];
        piece->pos[1] -= p->camOffset[1];
        piece->pos[2] -= p->camOffset[2];
    } else {
        ch.angle[2] += p->spin;
    }
    piece->angle[0] = ch.angle[0];
    piece->angle[1] = ch.angle[1];
    piece->angle[2] = ch.angle[2];
    piece->angle[3] = ch.angle[3];
    piece->scale[0] = ch.scale[0];
    piece->scale[1] = ch.scale[1];
    piece->scale[2] = ch.scale[2];
    return 1;
}
#endif

/* A task running the delayed ten-channel curve (its start fields). */
typedef struct {
    u8 pad0[4];
    u8 channelSet;          /* 0x04 */
    u8 pad5;
    u8 slot;                /* 0x06: the model slot it moves */
    u8 pad7[9];
    s16 delay;              /* 0x10 */
    u8 pad12[0x24 - 0x12];
    void *channels;         /* 0x24 */
    u8 pad28[0x30 - 0x28];
    f32 pose[16];           /* 0x30: its matrix; the translation (pose[12]) is where the task sounds from */
} CurveSpawn;

/* One room pair that opens a scene: the two rooms, the model it uses and a spare byte. */
typedef struct {
    s8 room;
    s8 other;
    s8 model;
    s8 pad;
} RoomPair;

/* The scene work memory D_003065F4 points to: its resident data and the table of model slots by scene model. */
typedef struct {
    u8 pad0[0x8000];
    u8 resident[4];         /* 0x8000: the scene's resident data starts here (curve key offsets count from it) */
    u8 *slotByModel;        /* 0x8004 */
} SceneWork;

extern SceneWork *D_003065F4[];
extern RoomPair D_006D5240[0x22];
extern u32 D_0048ADD0[];
extern void *D_0023A7A0[];      /* per kind: the curve channels */
void *create_callback_task(void *arg, void *fn);
void EvFlag_PutAsOurs(s32 id, s32 on);
void request_bank1_sound_no_owner(f32 *pos, s32 sound);
void tick_delayed_ten_channel_matrix_curve_task_and_conditional_commit_candidate(void *t);

/* The first time a player enters one of the listed room pairs, raises its event flag and starts the scene's matrix
   curve task and sound; returns the kind it started (2 when the pair was already done, 0 when it is not listed). */
#ifdef NON_MATCHING /* 123 words here against 121: logic and constants match, the table-scan loop does not. The original enters the loop with a jump to its test and keeps the index in a saved register (s2) with the kind in s3; here the compiler drops the first test and puts the index in a temporary, which shifts every register after it. */
s8 admit_room_pair_policy_once_and_spawn_scene_matrix_text_work_candidate(s8 room, s8 other) {
    CurveSpawn *task;
    u32 i;
    s8 model = -1;
    s32 bit;
    s8 kind;
    RoomPair *p = D_006D5240;

    for (i = 0; i < 0x22; i++, p++) {
        if (p->room == room && p->other == other) {
            model = p->model;
            kind = (((u32 *)&D_0048AC10)[((s32)i + 0x60) >> 5] & (1 << (((s32)i + 0x60) & 0x1F))) != 0;
            break;
        }
    }
    if (model == -1) {
        return kind;
    }
    bit = 1 << (((s32)i + 0x60) & 0x1F);
    if ((D_0048ADD0[((s32)i + 0x60) >> 5] & bit) || room != D_003065AA[1]) {
        return 2;
    }
    EvFlag_PutAsOurs((s32)i + 0x60, 1);
    D_0048ADD0[((s32)i + 0x60) / 32] |= bit;
    if (kind >= 2) {
        kind = 0;
    }
    task = create_callback_task(0, tick_delayed_ten_channel_matrix_curve_task_and_conditional_commit_candidate);
    if (task != NULL) {
        task->slot = D_003065F4[0]->slotByModel[model];
        task->channelSet = 0;
        bind_model_slot_to_external_pose_and_copy_current_pose(task->slot, task->pose);
        task->channels = D_0023A7A0[kind];
        task->delay = 0;
    }
    request_bank1_sound_no_owner(&task->pose[12], kind + 0x29);
    return kind;
}
#endif

extern MoveKey *D_0023B328[];
f32 func_00341850(f32 degrees);
void flmatMul33(f32 *out, const f32 *a, const f32 *b);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);

/* Turns a bound model slot about its vertical axis, 10 degrees less each frame from -12, and writes the matrix back to
   the slot when the task is released. */
#ifdef NON_MATCHING /* FLOAT-ORDER, 69 words off, confidence high: asm read in full; the unsigned float conversions and the angle scaling compile to different sequences; next: try the wrapped angle as a float local */
void tick_bound_model_slot_rounded_yaw_task_and_commit_pose_candidate(SlotTask *t) {
    f32 rot[16];
    s32 i;
    s32 steps;
    s32 yaw;
    u32 wrapped;

    switch (t->step) {
    case 0:
        t->step++;
        t->angle = -12.0f;
        t->angleStep = -10.0f;
        for (i = 0; i < 16; i++) {
            t->pose[i] = SLOT_MATRIX(t->slot)[i];
        }
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, t->pose);
        break;
    case 1:
        steps = D_0030659C[0] + 1;
        for (i = 0; i < steps; i++) {
            t->angle += t->angleStep;
            wrapped = (u32)func_00341850(t->angle) & 0xFFFF;
            yaw = (s16)(0.5f + 65536.0f * (f32)wrapped / 360.0f);
            func_00340310(0, (u16)yaw, 0, rot);
            flmatMul33(t->pose, SLOT_MATRIX(t->slot), rot);
            t->pose[12] = SLOT_MATRIX(t->slot)[12];
            t->pose[13] = SLOT_MATRIX(t->slot)[13];
            t->pose[14] = SLOT_MATRIX(t->slot)[14];
            t->pose[15] = SLOT_MATRIX(t->slot)[15];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        for (i = 0; i < 16; i++) {
            SLOT_MATRIX(t->slot)[i] = t->pose[i];
        }
        func_005436F0(t);
        break;
    }
}
#endif

/* Lifts a bound model slot along keyframes (up and down), ends the task at the last key and releases the slot. */
#ifdef NON_MATCHING /* REG-ONLY, 116 words off, confidence high: asm read in full; the original reloads the slot matrix address for each of the four stores; next: write the four stores as separate lines through a function-local base */
void tick_bound_model_slot_selected_vertical_curve_task_and_commit_candidate(SlotTask *t) {
    MoveKey *key;
    f32 y;
    s32 i;
    s32 steps;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        for (i = 0; i < 16; i++) {
            t->pose[i] = SLOT_MATRIX(t->slot)[i];
        }
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, t->pose);
        break;
    case 1:
        steps = D_0030659C[0] + 1;
        for (i = 0; i < steps; i++) {
            key = &D_0023B328[t->moveIndex][t->key];
            y = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame)
                + key[0].offset;
            t->time++;
            if (t->time >= key[1].frame) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
            }
            t->pose[12] = SLOT_MATRIX(t->slot)[12];
            t->pose[13] = SLOT_MATRIX(t->slot)[13] + y;
            t->pose[14] = SLOT_MATRIX(t->slot)[14];
            t->pose[15] = SLOT_MATRIX(t->slot)[15];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        for (i = 0; i < 16; i++) {
            SLOT_MATRIX(t->slot)[i] = t->pose[i];
        }
        func_005436F0(t);
        break;
    }
}
#endif

/* A key of a sound schedule: the sound to request once the task is past the frame. */
typedef struct {
    s32 sound;
    s32 frame;
} SoundKey;

/* A 4x4 matrix copied as one block. */
typedef struct {
    f32 m[16];
} Pose16;

/* The actor a curve task works for. */
typedef struct {
    u8 pad0[0xB99];
    u8 variant;             /* 0xB99 */
    u8 padB9A[0xBA0 - 0xB9A];
    s32 flags;              /* 0xBA0: bit 17 ends its curve tasks of set 1 */
} CurveOwner;

/* A task that moves an actor's second matrix along its curve and sounds on schedule. */
typedef struct {
    u8 pad0[4];
    u8 set;                 /* 0x04: 0 or 1; selects the curve of the actor's variant */
    u8 pad5;
    u8 slot;                /* 0x06 */
    u8 pad7;
    u8 step;                /* 0x08: 0 and 1 move, 2 and up clean up */
    u8 pad9[3];
    s16 time;               /* 0x0C */
    s16 key;                /* 0x0E */
    s16 soundKey;           /* 0x10: the next sound of the schedule (-1: none left) */
    u8 pad12[0x28 - 0x12];
    CurveOwner *owner;      /* 0x28 */
    u8 pad2C[4];
    f32 pose[16];           /* 0x30 */
} VariantCurveTask;

extern MoveKey *D_0023AF80[];       /* per actor variant and set: the curve */
extern SoundKey **D_006EF060[];     /* per model: the sound schedules by actor variant and set */
extern u8 D_00472F10[];             /* per slot: its model */

#define SECOND_MATRIX(slot) ((f32 *)(D_00470090 + ((slot) << 6) + 0x4D30))
#define SECOND_MATRIX_IN(base, slot) ((f32 *)((base) + ((slot) << 6) + 0x4D30))

/* Moves the second matrix of an actor's model slot sideways (along its own z) by the actor variant's keyframed curve,
   requesting the sounds of the curve's schedule as the frames pass; at the end the task is released. */
#ifdef NON_MATCHING /* 209 words against 211: the original keeps the address of local[1] in a saved register and reaches local[2] and step[2] through address registers, and its stack frame is 0x10 larger (one more saved register); the slot base now sits in s1 as in the original */
void tick_actor_variant_local_z_curve_matrix_task_and_cleanup_candidate_006841A0(VariantCurveTask *t) {
    s32 i;
    SoundKey **schedules;
    CurveOwner *owner = t->owner;
    s32 count;
    MoveKey *key;
    SoundKey *sounds;
    u8 *base = D_00470090;

    switch (t->step) {
    case 0:
        t->time = 0;
        t->key = 0;
        t->soundKey = 0;
        t->step++;
        *(Pose16 *)t->pose = *(Pose16 *)SECOND_MATRIX_IN(base, t->slot);
        /* fall through */
    case 1:
        schedules = D_006EF060[D_00472F10[t->slot]];
        count = D_0030659C[0] == 0 ? 1 : 2;
        for (i = 0; i < count; i++) {
            f32 local[3];
            f32 step[3];

            key = &D_0023AF80[owner->variant + t->set * 2][t->key];
            *(Pose16 *)t->pose = *(Pose16 *)SECOND_MATRIX_IN(base, t->slot);
            local[0] = 0.0f;
            local[1] = 0.0f;
            local[2] = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame)
                       + key[0].offset;
            flvecApplyMat33(step, local, t->pose);
            t->pose[12] += step[0];
            t->pose[14] += step[2];
            sounds = schedules[owner->variant + t->set * 2];
            if (sounds != NULL && t->soundKey != -1 && sounds[t->soundKey].frame < t->time) {
                request_bank2_sound_remapped(&t->pose[12], sounds[t->soundKey].sound);
                t->soundKey = sounds[t->soundKey + 1].frame == -1 ? -1 : t->soundKey + 1;
            }
            t->time++;
            if (key[1].frame < t->time) {
                t->key++;
                if (key[2].frame == -1) {
                    t->step++;
                    return;
                }
            }
        }
        break;
    case 2:
        if (t->set == 0) {
            *(Pose16 *)SLOT_MATRIX_IN(base, t->slot) = *(Pose16 *)t->pose;
        }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        func_005436F0(t);
        break;
    }
}
#endif

/* One channel of the scene curve task: where its keys are (a byte offset from the scene's resident data, 0 when it has
   none) and, for channel 0, whether the matrix is written back at the end. */
typedef struct {
    s32 keysOffset;
    s32 commit;
} SceneChannel;

/* The scene curve task: ten channels of keys (three angles, three offsets, a sound) drive a model slot's matrix. */
typedef struct {
    u8 pad0[6];
    u8 slot;                /* 0x06 */
    u8 pad7;
    u8 step;                /* 0x08: 0 wait, 1 run, 2 clean up */
    u8 pad9[3];
    s16 time;               /* 0x0C */
    s16 key;                /* 0x0E */
    s16 delay;              /* 0x10 */
    u8 pad12[0x24 - 0x12];
    SceneChannel *channels; /* 0x24 */
    u8 pad28[0x30 - 0x28];
    f32 pose[16];           /* 0x30 */
} SceneCurveTask;

void flmatInit(f32 *m);
void build_matrix_basis_yxz_rotation_candidate(f32 rx, f32 ry, f32 rz, f32 *m);
void *memset(void *p, s32 c, u32 n);

#define SLOT_MATRIX_COPY_TO_POSE(t) \
    do { \
        s32 n_; \
        for (n_ = 0; n_ < 16; n_++) { \
            (t)->pose[n_] = SLOT_MATRIX((t)->slot)[n_]; \
        } \
    } while (0)

/* After a delay, steps ten keyframe channels one frame at a time to turn and move a model slot's matrix; when every
   channel is past its last key it ends, writing the matrix back to the slot if asked. */
#ifdef NON_MATCHING /* REG-ONLY, 147 words off, confidence high: asm compared with 0x684930's (read in full), only the channel key lookup differs; the original writes the matrix copies out; next: write the matrix copies out as doubleword moves */
void tick_ten_channel_scene_curve_matrix_task_and_release_bound_slot_candidate(SceneCurveTask *t) {
    f32 chan[10];
    f32 rot[16];
    SceneChannel *ch;
    MoveKey *k;
    s32 i;
    s8 finished;

    switch (t->step) {
    case 0:
        t->delay--;
        if (t->delay >= 0) {
            return;
        }
        t->time = 0;
        t->key = 0;
        t->delay = 0;
        t->step++;
        SLOT_MATRIX_COPY_TO_POSE(t);
        /* fall through */
    case 1:
        ch = t->channels;
        finished = 0;
        memset(chan, 0, sizeof(chan));
        for (i = 0; i < 10; i++, ch++) {
            if (ch->keysOffset == 0) {
                finished++;
                continue;
            }
            k = (MoveKey *)(D_003065F4[0]->resident + ch->keysOffset);
            while (k[1].frame != -1 && t->time >= k[1].frame) {
                k++;
            }
            if (k[1].frame == -1) {
                finished++;
                chan[i] = k->offset;
            } else {
                chan[i] = (k[1].offset - k->offset) * (f32)(t->time - k->frame) / (f32)(k[1].frame - k->frame) + k->offset;
            }
            if (i == 9 && t->time == k->frame) {
                request_bank2_sound_remapped(&t->pose[12], (s32)chan[9]);
            }
        }
        t->time++;
        flmatInit(rot);
        build_matrix_basis_yxz_rotation_candidate(chan[0], chan[1], chan[2], rot);
        flmatInit(t->pose);
        flmatMul33(t->pose, rot, SLOT_MATRIX(t->slot));
        t->pose[12] = SLOT_MATRIX(t->slot)[12] + chan[3];
        t->pose[13] = SLOT_MATRIX(t->slot)[13] + chan[4];
        t->pose[14] = SLOT_MATRIX(t->slot)[14] + chan[5];
        t->pose[15] = SLOT_MATRIX(t->slot)[15];
        if (finished == 10) {
            t->step = 2;
        }
        break;
    case 2:
        if (t->channels[0].commit != 0) {
            for (i = 0; i < 16; i++) {
                SLOT_MATRIX(t->slot)[i] = t->pose[i];
            }
        }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        func_005436F0(t);
        break;
    }
}
#endif

extern MoveKey *D_006EED60[];       /* per actor variant and set: the yaw curve (radians) */
extern SoundKey **D_006EEE98[];     /* per model: the sound schedules for those curves */
extern void *D_00472D10[];          /* per slot: the external pose it is bound to */
s32 flConvertRtoS(f32 radians);

/* Turns the second matrix of an actor's model slot by the actor variant's keyframed yaw curve, sounding on schedule; the
   curve ends when the last key passes or, for set 1, when the actor's flag asks for it, and the task releases the slot. */
#ifdef NON_MATCHING /* REG-ONLY, 131 words off, confidence high: asm read in full; the original reloads the slot matrix address for each store and unrolls the copies; next: write the four translation stores out */
void tick_actor_variant_yaw_curve_matrix_task_with_owner_and_binding_cleanup_candidate(VariantCurveTask *t) {
    CurveOwner *owner = t->owner;
    SoundKey **schedules;
    SoundKey *sounds;
    MoveKey *key;
    f32 rot[16];
    s32 i;
    s32 j;
    s32 count;

    if (t->set == 1 && (owner->flags & 0x20000)) {
        t->step = 2;
    }
    switch (t->step) {
    case 0:
        t->time = 0;
        t->key = 0;
        t->soundKey = 0;
        t->step++;
        for (i = 0; i < 16; i++) {
            t->pose[i] = SECOND_MATRIX(t->slot)[i];
        }
        /* fall through */
    case 1:
        schedules = D_006EEE98[D_00472F10[t->slot]];
        count = D_0030659C[0] == 0 ? 1 : 2;
        for (i = 0; i < count; i++) {
            key = &D_006EED60[owner->variant + t->set * 2][t->key];
            func_00340310(0, (u16)flConvertRtoS((key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame)
                                                    / (f32)(key[1].frame - key[0].frame) + key[0].offset),
                          0, rot);
            flmatInit(t->pose);
            flmatMul33(t->pose, rot, SECOND_MATRIX(t->slot));
            for (j = 12; j < 16; j++) {
                t->pose[j] = SECOND_MATRIX(t->slot)[j];
            }
            t->time++;
            sounds = schedules[owner->variant + t->set * 2];
            if (sounds != NULL && t->soundKey != -1 && sounds[t->soundKey].frame < t->time) {
                request_bank2_sound_remapped(&t->pose[12], sounds[t->soundKey].sound);
                t->soundKey = sounds[t->soundKey + 1].frame == -1 ? -1 : t->soundKey + 1;
            }
            if (key[1].frame < t->time) {
                t->key++;
                if (key[2].frame == -1) {
                    if (t->set == 1) {
                        t->step = 3;
                    } else {
                        t->step++;
                    }
                    return;
                }
            }
        }
        break;
    case 3:
        if (D_00472D10[t->slot] != t->pose) {
            func_005436F0(t);
        }
        break;
    case 2:
        if (t->set == 0 || t->set == 6) {
            for (i = 0; i < 16; i++) {
                SLOT_MATRIX(t->slot)[i] = t->pose[i];
            }
        }
        if (D_00472D10[t->slot] == t->pose) {
            unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        }
        func_005436F0(t);
        break;
    }
}
#endif

/* A four-digit entry task: which step it is in, the digit under the cursor and the four digits. */
typedef struct {
    u8 pad0[4];
    s8 step;                /* 0x04 */
    u8 pad5[0x12 - 5];
    s16 cursor;             /* 0x12 */
    s16 digit[4];           /* 0x14 */
} DigitEntry;

extern u32 D_003063F8[];        /* the buttons pressed this frame */
extern u32 D_003063E0[];        /* the buttons pressed, with repeat */
extern u32 D_0048C020[];        /* the confirm and cancel buttons */
extern u8 *D_0070E2A4[];
s32 DemoCameraRequest(s32 kind, s32 arg);
void display_indexed_task_message_without_extra_parameter_candidate(s32 msg, u16 color);
void display_at_most_two_resource_pointer_lines_at_coordinates_candidate(u8 **lines, u16 color, u8 n, s32 x, s32 y);
void rewrite_code_line(DigitEntry *j);
void write_four_digit_template_glyphs(DigitEntry *j);

#ifdef NON_MATCHING /* 106 against 104 instructions, about 68 words differ (the second function has its body written out): the original turns the digit-down and cursor-left tests into a set-less-than plus branch with the subtract in the delay slot, where this compiles a branch-on-greater-than with an empty delay slot (2 extra nops), and the digit address adds its operands in the other order (3 words) */
/* Reads the pad for a four-digit entry (up and down change the digit under the cursor, left and right move it, one
   button confirms and another cancels to step `cancelStep`), then redraws the digits with `redraw` and shows the
   message. */
static void edit_digits(DigitEntry *j, s32 max, s32 cancelStep, s32 msg, void (*redraw)(DigitEntry *)) {
    s16 *digit;

    if (D_003063F8[0] & 0xF) {
        DemoCameraRequest(0xB, 0);
    }
    if (D_003063F8[0] & 1) {
        digit = &j->digit[j->cursor];
        *digit = *digit >= (s16)max ? 0 : *digit + 1;
    } else if (D_003063F8[0] & 2) {
        digit = &j->digit[j->cursor];
        *digit = *digit <= 0 ? (s16)max : *digit - 1;
    } else if (D_003063E0[0] & 4) {
        j->cursor = j->cursor <= 0 ? 0 : j->cursor - 1;
    } else if (D_003063E0[0] & 8) {
        j->cursor = j->cursor >= 3 ? 3 : j->cursor + 1;
    } else if (D_0048C020[0] & 0x20) {
        j->step++;
        DemoCameraRequest(0xC, 0);
        return;
    } else if (D_0048C020[0] & 0x10) {
        j->step = cancelStep;
    }
    redraw(j);
    display_indexed_task_message_without_extra_parameter_candidate(msg, 1);
    display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
}

void edit_four_digit_task_values_and_cursor_from_input_candidate(DigitEntry *j, s32 max, s32 cancelStep, s32 msg) {
    if (D_003063F8[0] & 0xF) {
        DemoCameraRequest(0xB, 0);
    }
    if (D_003063F8[0] & 1) {
        j->digit[j->cursor] = j->digit[j->cursor] >= (s16)max ? 0 : j->digit[j->cursor] + 1;
    } else if (D_003063F8[0] & 2) {
        j->digit[j->cursor] = j->digit[j->cursor] > 0 ? j->digit[j->cursor] - 1 : (s16)max;
    } else if (D_003063E0[0] & 4) {
        j->cursor = j->cursor <= 0 ? 0 : j->cursor - 1;
    } else if (D_003063E0[0] & 8) {
        j->cursor = j->cursor >= 3 ? 3 : j->cursor + 1;
    } else if (D_0048C020[0] & 0x20) {
        j->step++;
        DemoCameraRequest(0xC, 0);
        return;
    } else if (D_0048C020[0] & 0x10) {
        j->step = cancelStep;
    }
    rewrite_code_line(j);
    display_indexed_task_message_without_extra_parameter_candidate(msg, 1);
    display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
}

void edit_four_task_digits_and_cursor_with_repeat_and_confirm_candidate(DigitEntry *j, s32 max, s32 cancelStep, s32 msg) {
    s16 *digit;

    if (D_003063F8[0] & 0xF) {
        DemoCameraRequest(0xB, 0);
    }
    if (D_003063F8[0] & 1) {
        digit = &j->digit[j->cursor];
        *digit = *digit >= (s16)max ? 0 : *digit + 1;
    } else if (D_003063F8[0] & 2) {
        digit = &j->digit[j->cursor];
        *digit = *digit <= 0 ? (s16)max : *digit - 1;
    } else if (D_003063E0[0] & 4) {
        j->cursor = j->cursor <= 0 ? 0 : j->cursor - 1;
    } else if (D_003063E0[0] & 8) {
        j->cursor = j->cursor >= 3 ? 3 : j->cursor + 1;
    } else if (D_0048C020[0] & 0x20) {
        j->step++;
        DemoCameraRequest(0xC, 0);
        return;
    } else if (D_0048C020[0] & 0x10) {
        j->step = cancelStep;
    }
    write_four_digit_template_glyphs(j);
    display_indexed_task_message_without_extra_parameter_candidate(msg, 1);
    display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
}
#endif

typedef struct {
    f32 m[16];
} Mat4;

extern MoveKey *D_006EF070[];      /* per mode: the keys of the turn (a key's frame may carry a sound in bits 16 to 30) */
extern u8 D_0023AFA0[4];           /* per mode: write the matrix back to the slot at the end */

/* The sound packed into a key's frame, 0 for none. */
#define PACKED_BITS(frame) ((frame) & 0x7FFF0000)
#define PACKED_SOUND(frame) ((u16)(PACKED_BITS(frame) >> 16))

/* Turns a bound model slot's matrix about the vertical axis (modes 0 and 3) or the sideways axis (the others) by the
   mode's keyframed angle, requesting the sound packed into a key when it is reached; at the end the matrix is written
   back to the slot if the mode asks for it and the task is released. */
#define MATS_SLOT(slot) ((f32 *)(mats + ((slot) << 6) + 0xB20))
void tick_four_mode_axis_rotation_curve_task_with_packed_sound_and_commit_candidate(SlotTask *t);
#ifdef NON_MATCHING   /* 16 words: the matrix copy addresses add the base register in the other operand order in two places, and the key pointer and count swap saved registers (s0 and s1) */
void tick_four_mode_axis_rotation_curve_task_with_packed_sound_and_commit_candidate(SlotTask *t) {
    f32 rot[16];
    s32 count;
    u16 angle;
    u8 *mats = D_00470090;
    s32 i;

    switch (t->step) {
    case 0:
        t->time = 0;
        t->key = 0;
        t->step++;
        *(Mat4 *)t->pose = *(Mat4 *)MATS_SLOT(t->slot);
        if (PACKED_BITS(D_006EF070[t->moveIndex][0].frame) != 0) {
            request_bank2_sound_remapped(&t->pose[12], PACKED_SOUND(D_006EF070[t->moveIndex][0].frame));
        }
        /* fall through */
    case 1:
        count = D_0030659C[0] == 0 ? 1 : 2;
        for (i = 0; i < count; i++) {
            MoveKey *key = &D_006EF070[t->moveIndex][t->key];
            angle = flConvertRtoS((key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame)
                                  + key[0].offset);
            if (t->moveIndex == 0 || t->moveIndex == 3) {
                func_00340310(0, angle, 0, rot);
            } else {
                func_00340310(angle, 0, 0, rot);
            }
            flmatInit(t->pose);
            flmatMul33(t->pose, rot, MATS_SLOT(t->slot));
            t->pose[12] = MATS_SLOT(t->slot)[12];
            t->pose[13] = MATS_SLOT(t->slot)[13];
            t->pose[14] = MATS_SLOT(t->slot)[14];
            t->pose[15] = MATS_SLOT(t->slot)[15];
            t->time++;
            if (key[1].frame < t->time) {
                t->key++;
                if (PACKED_BITS(key[1].frame) != 0) {
                    request_bank2_sound_remapped(&t->pose[12], PACKED_SOUND(key[1].frame));
                }
                if (key[2].frame == -1) {
                    t->step = 2;
                    return;
                }
            }
        }
        break;
    case 2:
        if (D_0023AFA0[t->moveIndex] != 0) {
            *(Mat4 *)MATS_SLOT(t->slot) = *(Mat4 *)t->pose;
        }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        func_005436F0(t);
        break;
    }
}
#endif
#undef MATS_SLOT

/* The probe segments of the four-way surface check: four start offsets and four end offsets, relative to the actor. */
typedef struct {
    f32 v[4][3];
} ProbeTable;
extern ProbeTable D_006DBCF0;
extern ProbeTable D_006DBD20;

typedef struct {
    f32 x, y, z;
} ProbeVec;

/* The part of an actor the surface probe reads. */
typedef struct {
    u8 pad0[0x38];
    f32 pos[3];             /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x92 */
} ProbeActor;

s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(f32 *from, f32 *to, f32 *hit, f32 *normal, s32 mask, s32 a, s32 *kind);
f32 flvecCalcDistance(const f32 *a, const f32 *b);
s32 func_00346C50(f32 *from, f32 *to);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);

/* Probes the surface in the four directions around an actor (front, back and the sides) and, for the nearest solid
   floor-type hit, returns the angle from the actor's heading to the hit and its normal and point (0 when nothing was hit). */
#ifdef NON_MATCHING /* 19 words differ: the original computes the address of hits[i] once, before the shorten call, and keeps it in s1 for the distance call too; here it is recomputed after the call */
s32 probe_four_cardinal_surfaces_and_return_selected_yaw_difference_candidate(ProbeActor *a, f32 *normalOut, f32 *pointOut) {
    ProbeTable startTable = D_006DBCF0;
    ProbeTable endTable = D_006DBD20;
    ProbeVec normal;
    ProbeVec bestNormal;
    ProbeVec unused = {0.0f, 0.0f, 0.0f};
    ProbeVec hits[4];
    s32 kind;
    f32 dist;
    f32 bestDist = 10000.0f;
    s8 best = -1;
    s32 diff = 0;
    s8 i;

    for (i = 0; i < 4; i++) {
        func_003404F0(startTable.v[i], startTable.v[i], a->pos);
        func_003404F0(endTable.v[i], endTable.v[i], a->pos);
        if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(endTable.v[i], startTable.v[i], &hits[i].x, &normal.x, -1, 0, &kind) != 0
            && (kind & 1) && (kind & 0x100000)) {
            dist = flvecCalcDistance(a->pos, &hits[i].x);
            if (dist < bestDist) {
                bestDist = dist;
                best = i;
                bestNormal = normal;
            }
        }
    }
    if (best >= 0) {
        diff = (s16)((s16)func_00346C50(a->pos, &hits[best].x) - a->yaw);
        if (normalOut != NULL) {
            *(ProbeVec *)normalOut = bestNormal;
        }
        if (pointOut != NULL) {
            *(ProbeVec *)pointOut = hits[best];
        }
    }
    return diff;
}
#endif

/* An enemy that aligns itself to the surface under it, as its alignment task sees it. */
typedef struct {
    u8 pad0[8];
    u8 act[4];              /* 0x008: action, its step and sub-steps */
    u8 padC[2];
    s16 timer;              /* 0x00E */
    u8 pad10[0x32 - 0x10];
    u8 unk32;               /* 0x032 */
    u8 pad33[0x38 - 0x33];
    f32 pos[3];             /* 0x038 */
    f32 prevPos[3];         /* 0x044 */
    u8 pad50[0x92 - 0x50];
    s16 yaw;                /* 0x092 */
    u8 pad94[0x9A - 0x94];
    s16 yawStep;            /* 0x09A: the fixed turn per frame */
    u8 pad9C[0x188 - 0x9C];
    u8 wide;                /* 0x188 */
    u8 pad189[0x54A - 0x189];
    u16 flags54A;           /* 0x54A */
    u8 pad54C[0xBA1 - 0x54C];
    u8 profile;             /* 0xBA1: its row in D_006F4DC0 */
    u8 padBA2;
    s8 aligned;             /* 0xBA3 */
    u8 padBA4[0xBAC - 0xBA4];
    u8 scenarioBit;         /* 0xBAC: its bit in the event flags D_0048AD90 */
    u8 padBAD[0xC94 - 0xBAD];
    u32 flagsC94;           /* 0xC94 */
    u8 padC98[0xD00 - 0xC98];
    f32 surfaceNormal[3];   /* 0xD00 */
    f32 surfacePoint[3];    /* 0xD0C */
    f32 alignment[4];       /* 0xD18: the quaternion that turns it to the surface */
} AlignThing;

extern f32 D_006F4DC0[][3];
s32 Thing_PickTarget(AlignThing *t, s32 range);
s32 func_0062ABA0(void *t, f32 *normal, f32 *point);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *quat, f32 *normal, s32 mode);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(AlignThing *t, s32 motion);
void activate_actor_animation_track_banks(AlignThing *t);
s32 tick_actor_animation_tracks_candidate(void *t, f32 speed);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(AlignThing *t);
void select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(AlignThing *t);

/* Aligns the enemy to the surface found under it, plays motion 8 for two seconds and then picks its target or its base
   state. */
void initialize_surface_alignment_from_cardinal_probe_then_run_timed_motion8_and_reselect_target(AlignThing *t) {
    t->flags54A |= 5;
    t->flagsC94 |= 0x301;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->aligned = 1;
        if (func_0062ABA0(t, t->surfaceNormal, t->surfacePoint) != 0) {
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(t->alignment, t->surfaceNormal, t->aligned);
            func_003404F0(t->pos, t->surfacePoint, t->surfaceNormal);
            *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
        } else {
            t->aligned = 0;
        }
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 8);
        activate_actor_animation_track_banks(t);
        t->timer = 120 / D_0023BF7C;
        break;
    case 1:
        if (--t->timer < 0) {
            if (Thing_PickTarget(t, 0xFA) != 0) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
            } else {
                select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(t);
            }
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->profile][0]);
        break;
    case 0xA:
        t->act[2] = 0;
        break;
    }
}

extern u32 D_0048AD90[];
void select_related_actor_motion_or_tick_when_already_selected_candidate(void *t, s32 motion, f32 start);

/* Plays motion 0x14, then 0x11; on entering the second it publishes the actor's scenario bit when it is not set yet. */
void related_actor_motion14_then11_and_scenario_bit_publish_candidate(AlignThing *t);
#ifdef NON_MATCHING   /* REG-ONLY, 8 words: in the scenario-bit test the original loads the flag table into a3 and the constant 1 into a1 first and computes the word index before the bit number; here the table goes to v1 and the bit number comes first */
void related_actor_motion14_then11_and_scenario_bit_publish_candidate(AlignThing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 0x14, 0.0f);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 0x11, 0.0f);
        activate_actor_animation_track_banks(t);
        if (*(u16 *)0x3065AA == 2 && *(u16 *)0x3065AC == 0x23) {
            u8 id = t->scenarioBit;
            if (!(D_0048AD90[id >> 5] & (1 << (id & 0x1F)))) {
                EvFlag_PutAsOurs(id, 1);
            }
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}
#endif

extern MoveKey *D_0023B330;         /* the fixed lift keys */

/* Lifts a bound model slot along the fixed keyframes, sounding 0xAA at the start, ends the task at the last key and
   releases the slot. */
typedef struct {
    f32 m[16];
} SlotMatrix;

#ifdef NON_MATCHING /* 78 of 139 words differ: the original rereads the step count D_0030659C[0] + 1 on each pass of the case 1 loop, keeping the loop counter in v1; ours loads it once before the loop, so the counter lands in a0 and the loop body is shifted by two words */
void tick_bound_model_slot_fixed_vertical_curve_with_audio_aa_candidate(SlotTask *t) {
    MoveKey *key;
    f32 y;
    s8 i;
    s32 j;
    u8 *base = D_00470090;
#undef SLOT_MATRIX
#define SLOT_MATRIX(slot) ((f32 *)(((slot) << 6) + (u32)base + 0xB20))

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        *(SlotMatrix *)t->pose = *(SlotMatrix *)SLOT_MATRIX(t->slot);
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, t->pose);
        request_bank2_sound_remapped(NULL, 0xAA);
        break;
    case 1:
        i = 0;
        while (i < D_0030659C[0] + 1) {
            key = &D_0023B330[t->key];
            y = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame)
                + key[0].offset;
            t->time++;
            if (t->time >= key[1].frame) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
            }
            t->pose[12] = SLOT_MATRIX(t->slot)[12];
            t->pose[13] = SLOT_MATRIX(t->slot)[13] + y;
            t->pose[14] = SLOT_MATRIX(t->slot)[14];
            t->pose[15] = SLOT_MATRIX(t->slot)[15];
            i++;
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        *(SlotMatrix *)SLOT_MATRIX(t->slot) = *(SlotMatrix *)t->pose;
        func_005436F0(t);
        break;
    }
}
#undef SLOT_MATRIX
#define SLOT_MATRIX(slot) ((f32 *)(D_00470090 + ((slot) << 6) + 0xB20))
#endif

extern MoveKey *D_0023B334;        /* the radian yaw keys */
void EvFlag_PutAsOurs(s32 id, s32 on);

/* Turns a bound model slot's matrix about the vertical axis along the keyed radian angles; its start raises event flag
   0x86 and sounds 0xA7, its end writes the matrix back to the slot and releases the task. */
#ifdef NON_MATCHING /* FLOAT-ORDER, 123 words off, confidence high: asm read in full and compared with 0x6c6550's; the interpolation and the angle conversion compile to different sequences; next: try the interpolated angle as a float local */
void tick_bound_model_slot_radian_yaw_curve_with_scene_flag_candidate(SlotTask *t) {
    MoveKey *key;
    f32 rot[16];
    s32 i;
    s32 steps;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        t->moveIndex = 3;
        EvFlag_PutAsOurs(0x86, 1);
        request_bank2_sound_remapped(NULL, 0xA7);
        for (i = 0; i < 16; i++) {
            t->pose[i] = SLOT_MATRIX(t->slot)[i];
        }
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, t->pose);
        break;
    case 1:
        steps = D_0030659C[0] + 1;
        for (i = 0; i < steps; i++) {
            key = &D_0023B334[t->key];
            func_00340310(0, (u16)flConvertRtoS((key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame)
                                                    / (f32)(key[1].frame - key[0].frame) + key[0].offset),
                          0, rot);
            t->time++;
            if (t->time >= key[1].frame) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
            }
            flmatInit(t->pose);
            flmatMul33(t->pose, SLOT_MATRIX(t->slot), rot);
            t->pose[12] = SLOT_MATRIX(t->slot)[12];
            t->pose[13] = SLOT_MATRIX(t->slot)[13];
            t->pose[14] = SLOT_MATRIX(t->slot)[14];
            t->pose[15] = SLOT_MATRIX(t->slot)[15];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        for (i = 0; i < 16; i++) {
            SLOT_MATRIX(t->slot)[i] = t->pose[i];
        }
        func_005436F0(t);
        break;
    }
}
#endif

/* A task that lowers a bound model slot along the keys while it is awake and raises an event flag at the last key. */
typedef struct {
    u8 pad0[4];
    u8 flagId;              /* 0x04: the event flag it raises */
    u8 pad5;
    u8 slot;                /* 0x06 */
    u8 pad7;
    u8 step;                /* 0x08 */
    u8 pad9[3];
    s16 time;               /* 0x0C */
    s16 key;                /* 0x0E */
    s16 awake;              /* 0x10: 1 while it moves */
    u8 pad12[0x30 - 0x12];
    f32 pose[16];           /* 0x30 */
} DropTask;

extern MoveKey *D_0023AB08;         /* the drop keys */

/* Lowers a bound model slot along the keyed heights (y of the slot's matrix minus the key value) while the task is awake;
   at the last key it raises its event flag, sounds 0x82 and, a step later, writes the matrix back and ends. */
#ifdef NON_MATCHING /* REG-ONLY, 68 words off, confidence high: asm read in full and compared with 0x6c67f0's; 146 against 150 instructions, the original reloads the slot matrix address for each store; next: write the four stores out through separate loads */
void animate_y_translation_child_and_set_selector_scenario_flag_candidate(DropTask *t) {
    MoveKey *key;
    f32 drop;
    s32 i;
    s32 steps;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        for (i = 0; i < 16; i++) {
            t->pose[i] = SLOT_MATRIX(t->slot)[i];
        }
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, t->pose);
        break;
    case 1:
        steps = D_0030659C[0] + 1;
        for (i = 0; i < steps; i++) {
            if (t->awake != 1) {
                continue;
            }
            key = &D_0023AB08[t->key];
            drop = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame)
                   + key[0].offset;
            t->time++;
            if (t->time >= key[1].frame) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
                EvFlag_PutAsOurs(t->flagId, 1);
                request_bank2_sound_remapped(NULL, 0x82);
            }
            t->pose[12] = SLOT_MATRIX(t->slot)[12];
            t->pose[13] = SLOT_MATRIX(t->slot)[13] - drop;
            t->pose[14] = SLOT_MATRIX(t->slot)[14];
            t->pose[15] = SLOT_MATRIX(t->slot)[15];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        for (i = 0; i < 16; i++) {
            SLOT_MATRIX(t->slot)[i] = t->pose[i];
        }
        func_005436F0(t);
        break;
    }
}
#endif

/* A scene slot's job as the first-segment evaluation sees it. */
typedef struct {
    u8 pad0[6];
    u8 slot;                /* 0x06 */
    u8 pad7[2];
    u8 curve;               /* 0x09: which curve of D_006ED8D0 */
    u8 mode;                /* 0x0A: 0 turn, 1 slide sideways, 2 lift, 3 slide forward */
    u8 padB;
    s16 time;               /* 0x0C */
    u8 padE[0x20 - 0xE];
    f32 pose[16];           /* 0x20 */
} SceneSlotJob;

extern MoveKey *D_006ED8D0[];       /* per curve: its keys */
extern u8 D_00470BB0[];

#define SAVED_MATRIX(slot) ((f32 *)(D_00470BB0 + ((slot) << 6)))

/* Sets a scene slot's pose from the first segment of its curve at the job's time, without stepping the job: the slot's
   saved matrix is turned, slid or lifted by the curve's value according to the mode. */
#ifdef NON_MATCHING /* REG-ONLY, 154 words off, confidence high: asm read in full; 194 against 192 instructions, the original unrolls the matrix copies and reloads the slot matrix address for each store; next: write the copies as eight doubleword moves */
void evaluate_scene_slot_first_curve_segment_into_matrix_without_advancement_candidate(SceneSlotJob *t) {
    MoveKey *key;
    f32 v;
    f32 rot[16];
    f32 local[3];
    f32 out[3];
    s32 i;

    for (i = 0; i < 16; i++) {
        t->pose[i] = SAVED_MATRIX(t->slot)[i];
    }
    key = D_006ED8D0[t->curve];
    v = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame) + key[0].offset;
    switch (t->mode) {
    case 0:
        func_00340310(0, (u16)flConvertRtoS(v), 0, rot);
        flmatInit(t->pose);
        flmatMul33(t->pose, SLOT_MATRIX(t->slot), rot);
        t->pose[12] = SLOT_MATRIX(t->slot)[12];
        t->pose[13] = SLOT_MATRIX(t->slot)[13];
        t->pose[14] = SLOT_MATRIX(t->slot)[14];
        t->pose[15] = SLOT_MATRIX(t->slot)[15];
        break;
    case 1:
        for (i = 0; i < 16; i++) {
            t->pose[i] = SLOT_MATRIX(t->slot)[i];
        }
        local[0] = v;
        local[1] = 0.0f;
        local[2] = 0.0f;
        flvecApplyMat33(out, local, t->pose);
        t->pose[12] = SLOT_MATRIX(t->slot)[12] + out[0];
        t->pose[14] = SLOT_MATRIX(t->slot)[14] + out[2];
        break;
    case 2:
        for (i = 0; i < 16; i++) {
            t->pose[i] = SLOT_MATRIX(t->slot)[i];
        }
        t->pose[13] = SLOT_MATRIX(t->slot)[13] + v;
        break;
    case 3:
        for (i = 0; i < 16; i++) {
            t->pose[i] = SLOT_MATRIX(t->slot)[i];
        }
        local[0] = 0.0f;
        local[1] = 0.0f;
        local[2] = v;
        flvecApplyMat33(out, local, t->pose);
        t->pose[12] = SLOT_MATRIX(t->slot)[12] + out[0];
        t->pose[14] = SLOT_MATRIX(t->slot)[14] + out[2];
        break;
    }
}
#endif

f32 Key_Interpolate(void *keys, s32 frame, s32 n);

/* One animation channel of a track: where its keys are, how many and which quantity it drives. */
typedef struct {
    s32 keys;               /* 0x00: offset of its keys from the data base */
    s16 count;              /* 0x04 */
    s16 kind;               /* 0x06: 0 to 2 scale, 3 to 5 angles, 6 to 8 position */
} TrackChannel;

/* Samples every channel of one track of a track group at the program's frame into `out`: scale, angles (as 16-bit
   turns) and position. */
#ifdef NON_MATCHING /* FLOAT-ORDER, 72 words off, confidence high: asm and jump table read in full; 203 against 223 instructions, the original converts each of the three angles with its own unsigned conversion sequence; next: write the angle cases through a macro that keeps the conversion in the case and try u16 casts */
void sample_scene_track_group_into_piece_scale_translation_and_angle_channels(JointProgram *p, PieceChannels *out, u16 group, s32 index) {
    u8 *base = (u8 *)p->tracks[0x1C / 4];
    u8 *track = base + *(s32 *)(base + group * 20) + index * 8;
    TrackChannel *ch = (TrackChannel *)(base + *(s32 *)track);
    s32 i;

    for (i = 0; i < track[7]; i++, ch++) {
        f32 v;
        s32 angle;

        if ((u16)ch->kind > 8) {
            continue;
        }
        v = Key_Interpolate(base + ch->keys, p->frame, ch->count);
        switch (ch->kind) {
        case 0:
            out->scale[0] = v / 16.0f;
            break;
        case 1:
            out->scale[1] = v / 16.0f;
            break;
        case 2:
            out->scale[2] = v / 16.0f;
            break;
        case 3:
            out->angle[0] = (u32)(0.5f + 65536.0f * (0.02197265625f * v) / 360.0f);
            break;
        case 4:
            out->angle[1] = (u32)(0.5f + 65536.0f * (0.02197265625f * v) / 360.0f);
            break;
        case 5:
            out->angle[2] = (u32)(0.5f + 65536.0f * (0.02197265625f * v) / 360.0f);
            break;
        case 6:
            out->translation[0] = v / 16.0f;
            break;
        case 7:
            out->translation[1] = v / 16.0f;
            break;
        case 8:
            out->translation[2] = v / 16.0f;
            break;
        }
    }
}
#endif

extern Vec3 D_006D6210;
extern Vec3 D_006D6220;
void func_00340310(s32 x, s32 y, s32 z, f32 *m);

/* Mirrors an enemy's heading across the horizontal line whose direction comes from the given vector. */
void reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(HitThing *t, f32 *vec);
#ifdef NON_MATCHING   /* 5 words: the float registers for the heading's z component and the squared z side differ (f4/f5 swapped), so one multiply picks another operand register */
void reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(HitThing *t, f32 *vec) {
    Vec3 fwd = D_006D6210;
    f32 spare[3] = {0};
    Vec3 up = D_006D6220;
    f32 m[16];
    f32 side[3];
    f32 out[3];
    f32 a, c, d, n, k, fx, fz, aa, cc, ac;

    func_00340310(0, t->yaw, 0, m);
    flvecApplyMat33_2(&fwd.x, m);
    flvecOuterProduct(side, &up.x, vec);
    if (side[0] == 0.0f && side[1] == 0.0f && side[2] == 0.0f) {
        return;
    }
    flvecNormalize(side);
    out[1] = 0.0f;
    a = side[0];
    c = side[2];
    fz = fwd.z;
    fx = fwd.x;
    cc = c * c;
    ac = a * c;
    aa = a * a;
    n = aa + cc;
    k = ac * -2.0f;
    d = aa - cc;
    out[0] = (k * fz - d * fx) / n;
    out[2] = (k * fx + d * fz) / n;
    t->yaw = func_00346C50(out, spare);
}
#endif

extern u8 D_0023BF7C;
void choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(AlignThing *t);
void reset_actor_family_to_primary_one_with_random_idle_choice_candidate(AlignThing *t);
void select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(AlignThing *t, f32 start, s32 motion);

/* Starts a turn at a fixed signed step (wide or narrow, left or right) and plays its motion; then turns by the step each frame until the timer runs out or a target is found. */
void primary_one_state2_signed_fixed_yaw_step_with_timeout_candidate(AlignThing *t) {
    s16 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->wide != 0) {
            if (t->act[3] != 0) {
                t->yawStep = D_0023BF7C * -0xB6;
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0.0f, 9);
            } else {
                t->yawStep = D_0023BF7C * 0xB6;
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0.0f, 0xA);
            }
        } else if (t->act[3] != 0) {
            t->yawStep = D_0023BF7C * -0xA3;
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0.0f, 7);
        } else {
            t->yawStep = D_0023BF7C * 0xA3;
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0.0f, 8);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        t->yaw += t->yawStep;
        left = t->timer - 1;
        t->timer = left;
        if (left < 0) {
            reset_actor_family_to_primary_one_with_random_idle_choice_candidate(t);
        } else if (Thing_PickTarget(t, 0xFA) != 0) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

extern u8 D_003FFCA0[][0xD90];
s8 sample_first_route_point_with_unrestricted_following_node_candidate(f32 *out, s8 node, s8 scen);
void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);
void apply_record_state_to_entity_when_record_room_matches_candidate(Thing *entity, EnemySet *rec);

/* Moves an enemy's set entry to a room and sends where it is (kind 0x33) to the other players; then refreshes the
   thing the entry is linked to. */
void send_type33_record_position_event_and_refresh_linked_entity_candidate(EnemySet *rec, s32 room, s32 kind) {
    f32 pos[3];
    u8 spare;

    if (is_session_submode_1_or_2() != 0 && rec->unk2B != 1) {
        if (sample_first_route_point_with_unrestricted_following_node_candidate(pos, room, rec->room) < 0) {
            pos[0] = rec->pos[0];
            pos[1] = rec->pos[1];
            pos[2] = rec->pos[2];
        }
        D_0071A000[0] = 0x33;
        D_0071A000[1] = 0xE;
        D_0071A000[3] = rec->index;
        spare = 0;
        D_0071A000[4] = room;
        D_0071A000[5] = kind;
        encode_float_xyz(pos, &D_0071A000[6], 0, &spare);
        func_001AF000(8, D_0071A000, 0, 4);
        rec->pos[0] = pos[0];
        rec->pos[1] = pos[1];
        rec->pos[2] = pos[2];
        rec->room = room;
        rec->unk23[1] = kind;
        rec->unk39 = 0;
        if (rec->obj != 0xFF) {
            apply_record_state_to_entity_when_record_room_matches_candidate((Thing *)D_003FFCA0[rec->obj], rec);
        }
    }
}

extern void (*D_006D6490[])(Thing *t);
extern u8 D_006D64E0[];
f32 Thing_UpdateTargetDistance(Thing *t, void *target);
s16 Thing_GetTargetAngle(Thing *t, void *target);
u8 apply_related_actor_damage_and_choose_reaction_action_candidate(Thing *t);
void initialize_related_actor_transition_counter_or_random_variant_candidate(Thing *t);
s32 try_related_actor_interaction_after_vertical_and_action_admission_candidate(Thing *t);
void build_rotated_actor_displacement_candidate_0062CA30(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void func_00577870(Thing *t, u8 *a, u8 *b);

/* Runs one frame of an actor that has taken a hit: it answers the hit, then runs its state's handler. */
void service_related_actor_damage_admission_primary_state_and_pose_response_candidate(Thing *t);
#ifdef NON_MATCHING   /* 9 words differ: the four rotation halfwords are loaded into other registers (the original loads 0x90 first), and the original sets v1 to 1 after the last call */
void service_related_actor_damage_admission_primary_state_and_pose_response_candidate(Thing *t) {
    s32 r;
    void *target;
    s16 a, b, c, d;

    a = t->rot[0];
    b = t->rot[1];
    c = t->rot[2];
    d = t->unk96;
    t->prevRot[0] = a;
    t->prevRot[1] = b;
    t->prevRot[2] = c;
    t->prevRot[3] = d;
    t->unk54A = 0x17;
    t->unkBA5 = 1;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC94 &= ~0x100;
    target = t->target;
    if (target != 0) {
        t->unkBD4 = Thing_UpdateTargetDistance(t, target);
        t->unkBD8 = Thing_GetTargetAngle(t, target);
    }
    if (t->unk13F != 0) {
        r = apply_related_actor_damage_and_choose_reaction_action_candidate(t);
        if (r != 0) {
            if (r == 1) {
                initialize_related_actor_transition_counter_or_random_variant_candidate(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->unkC94 |= 0x301;
    } else {
        t->unkC94 &= ~0x301;
    }
    t->unkC29 = t->unkBA3;
    if (try_related_actor_interaction_after_vertical_and_action_admission_candidate(t) == 0) {
        D_006D6490[t->act[0]](t);
    }
    if (t->unkC82 == 0) {
        build_rotated_actor_displacement_candidate_0062CA30(t);
    }
    enqueue_work_pointer_with_tags2_7(t);
    func_00577870(t, D_006D64E0, t->unkCD8);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
    is_session_submode_1_or_2();
}
#endif

/* The three-digit rotary lock task: the dial turns with the pad, each confirmed digit is compared with the
   combination, and three right digits open the lock. */
typedef struct {
    u8 pad0[0xC];
    u8 model;               /* 0x0C */
    u8 padD[3];
    s16 combo[8][3];        /* 0x10: the combinations, three digits each */
    s16 code[3];            /* 0x40: the chosen combination */
    u16 count;              /* 0x46: digits confirmed */
    u8 dial;                /* 0x48: the digit shown */
    u8 hits;                /* 0x49: digits that were right */
    u16 time;               /* 0x4A: frames left in the step */
    s32 slot;               /* 0x4C: the dial's model slot */
} RotaryState;

typedef struct {
    u8 pad0[4];
    s8 step;                /* 0x04 */
    u8 pad5[0x20 - 5];
    Mat44 mat;              /* 0x20: the dial's matrix */
    RotaryState st;         /* 0x60 */
    u8 padB0[0x100 - 0xB0];
    u8 player;              /* 0x100 */
} RotaryJob;

extern u8 D_0048BF7D[];
#define SCENE_BITS ((u32 *)&D_0048AC10)
extern u32 D_0048ADCC[];
extern u32 D_00477970[][0x10E0 / 4];
extern u8 D_00470090[];
u8 resolve_resource_byte_id_table32(u8 id);
void display_at_most_two_indexed_resource(s32 a, s32 b, s32 c);
void initialize_confirmation_selection_and_register_draw_callback_candidate(void *j, s8 side);
s8 tick_confirmation_input_and_route_parent_task_phase_candidate(void *j, s8 yes, s8 no);
void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 msg, u16 color);
s32 test_selected_control_lock_byte_or_player_BA0_mask80000_candidate(void);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(void *j);
u16 func_001ADEF0(s32 n);

#define HIDE_DIAL_MODEL(id) \
    j->slot = resolve_resource_byte_id_table32(id); \
    m[0x8A0 + j->slot] &= 0x7F;

void advance_three_digit_rotary_input_interaction_task_candidate(RotaryJob *job);
#ifdef NON_MATCHING   /* REG-ONLY, 497 against 498 instructions: the combination row address adds its operands in the other order (1 word), and the dial angle's unsigned-to-float conversion loads the 65536.0f constant after the conversion where the original loads it first (about 12 words, one instruction short) */
void advance_three_digit_rotary_input_interaction_task_candidate(RotaryJob *job) {
    RotaryState *j = &job->st;
    u8 *m = D_00470090;
    f32 rot[16];
    s16 mode;
    u16 left;
    u8 digit;
    u32 angle;
    s16 *c;
    s32 bits;
    s32 *src;
    s32 *dst;
    s32 n;

    if ((D_00477970[D_0048BF7D[0]][0] & 0x20000) || test_selected_control_lock_byte_or_player_BA0_mask80000_candidate()) {
        job->step = 6;
    }
    switch (job->step) {
    case 0:
        job->step = 1;
        j->combo[0][0] = 3;
        j->combo[0][1] = 2;
        j->combo[0][2] = 7;
        j->combo[1][0] = 3;
        j->combo[1][1] = 2;
        j->combo[1][2] = 7;
        j->combo[2][0] = 9;
        j->combo[2][1] = 8;
        j->combo[2][2] = 0;
        j->combo[3][0] = 9;
        j->combo[3][1] = 8;
        j->combo[3][2] = 0;
        j->combo[4][0] = 1;
        j->combo[4][1] = 0;
        j->combo[4][2] = 4;
        j->combo[5][0] = 1;
        j->combo[5][1] = 0;
        j->combo[5][2] = 4;
        j->combo[6][0] = 6;
        j->combo[6][1] = 6;
        j->combo[6][2] = 5;
        j->combo[7][0] = 6;
        j->combo[7][1] = 6;
        j->combo[7][2] = 5;
        j->dial = 0;
        return;
    case 1:
        if (SCENE_BITS[2] & 0x40) {
            job->step = 3;
        }
        break;
    case 3:
        job->step = 4;
        bits = SCENE_BITS[1];
        if (bits & 1) {
            mode = 0;
        }
        if (bits & 2) {
            mode = 2;
        }
        if (bits & 4) {
            mode = 4;
        }
        if (bits & 8) {
            mode = 6;
        }
        c = (s16 *)((s16)(mode + (func_001ADEF0(0) & 1)) * 6 + (u8 *)j);
        j->code[0] = c[8];
        j->code[1] = c[9];
        j->code[2] = c[10];
        j->dial = 0;
        j->time = 9000;
        j->slot = resolve_resource_byte_id_table32(j->model);
        job->mat = ((Mat44 *)(m + 0xB20))[j->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose((u8)j->slot, &job->mat);
        return;
    case 4:
        left = j->time - 1;
        j->time = left;
        if (left <= 0) {
            job->step = 6;
            return;
        }
        if (D_0048ADCC[0] & 0x4000) {
            job->step = 7;
            j->time = 0x3C;
            request_bank2_sound_remapped(0, 0x9B);
            return;
        }
        if (j->count == 3) {
            if (j->hits == 3) {
                job->step = 7;
                j->time = 0x3C;
                request_bank2_sound_remapped(0, 0x9B);
                return;
            }
            job->step = 6;
            display_at_most_two_indexed_resource(0x21, 0x28, 4);
            return;
        }
        if (D_003063E0[0] & 4) {
            digit = j->dial - 1;
            j->dial = digit;
            if (digit >= 10) {
                j->dial = 9;
            }
            request_bank2_sound_remapped(0, 0xBA);
        } else if (D_003063E0[0] & 8) {
            digit = j->dial + 1;
            j->dial = digit;
            if (digit >= 10) {
                j->dial = 0;
            }
            request_bank2_sound_remapped(0, 0xBA);
        }
        if (D_0048C020[0] & 0x20) {
            job->step = 8;
            j->time = 0x28;
            if (j->code[j->count] == j->dial) {
                j->hits++;
            }
            j->count++;
            request_bank2_sound_remapped(0, 0xBB);
        }
        if (D_0048C020[0] & 0x10) {
            job->step = 5;
            initialize_confirmation_selection_and_register_draw_callback_candidate(job, 1);
        }
        angle = (u16)(j->dial * 0x24);
        func_00340310(0, 0, (s16)(angle * 65536.0f / 360.0f + 0.5f), rot);
        flmatMul33(job->mat.m[0], (f32 *)(m + 0xB20 + (j->slot << 6)), rot);
        job->mat.m[3][0] = ((f32 *)(m + (j->slot << 6)))[0xB50 / 4];
        job->mat.m[3][1] = ((f32 *)(m + (j->slot << 6)))[0xB54 / 4];
        job->mat.m[3][2] = ((f32 *)(m + (j->slot << 6)))[0xB58 / 4];
        job->mat.m[3][3] = ((f32 *)(m + (j->slot << 6)))[0xB5C / 4];
        return;
    case 5:
        tick_confirmation_input_and_route_parent_task_phase_candidate(job, 6, 4);
        display_indexed_task_message_and_two_confirmation_strings_candidate(0x1F, 1);
        return;
    case 6:
        job->step = 0;
        j->count = 0;
        j->hits = 0;
        HIDE_DIAL_MODEL(1);
        HIDE_DIAL_MODEL(2);
        HIDE_DIAL_MODEL(3);
        HIDE_DIAL_MODEL(4);
        HIDE_DIAL_MODEL(5);
        HIDE_DIAL_MODEL(6);
        HIDE_DIAL_MODEL(7);
        HIDE_DIAL_MODEL(8);
        HIDE_DIAL_MODEL(9);
        HIDE_DIAL_MODEL(10);
        if (SCENE_BITS[2] & 0x40) {
            PlayerFlag_Put(0x46, 0, job->player);
            PlayerFlag_Put(0x47, 1, job->player);
        }
        break;
    case 7:
        left = j->time - 1;
        j->time = left;
        if (left <= 0) {
            job->step = 9;
            EvFlag_PutAsOurs(0x1EE, 1);
            PlayerFlag_Put(0x6E, 1, job->player);
        }
        break;
    case 8:
        j->time--;
        if (j->time == 0) {
            job->step = 4;
            m[0x8AD] &= 0x7F;
            return;
        }
        if (j->time < 0x28 && j->time > 0) {
            m[0x8AD] |= 0x80;
            if (j->time == 0x25) {
                m[0x8A2 + j->dial] |= 0x80;
            }
            if (j->time == 3) {
                m[0x8A2 + j->dial] &= 0x7F;
            }
        }
        break;
    case 9:
        Job_Clear(job);
        break;
    }
}
#endif

/* The sixteen-light grid task: the pad moves a cursor over a 4x4 grid of lights, the confirm button flips the lights
   under the cursor's pattern, and the lock opens when all the lights are on. */
typedef struct {
    s16 sol[8];             /* 0x00: the starting patterns, two per mode */
    u16 mask[16];           /* 0x10: the lights a cursor cell flips */
    u8 cell[4][4];          /* 0x30: the light number under each cursor cell */
    s16 unk40;              /* 0x40 */
    u16 lights;             /* 0x42: the lights that are on */
    u16 before;             /* 0x44: the lights before the last flip */
    u16 cursor;             /* 0x46: the lights the cursor cell flips */
    u16 unk48;              /* 0x48 */
    u8 pad4A[2];
    u8 model;               /* 0x4C */
    u8 pad4D[3];
    s32 slot;               /* 0x50: the grid's model slot */
    u16 time;               /* 0x54: frames left in the step */
} GridState;

typedef struct {
    u8 pad0[3];
    s8 kind;                /* 0x03 */
    s8 step;                /* 0x04 */
    u8 pad5[3];
    s8 tick;                /* 0x08 */
    s8 col;                 /* 0x09 */
    s8 row;                 /* 0x0A */
    u8 padB[0x20 - 0xB];
    Mat44 mat;              /* 0x20: the grid's matrix */
    GridState st;           /* 0x60 */
    u8 padB8[0x100 - 0xB8];
    u8 player;              /* 0x100 */
} GridJob;

void set_remapped_model_slot_style_word(u8 slot, s32 word);
void reset_all_128_model_slot_style_words_to_minus_one(void);
extern u8 D_0048C01A[];

void advance_sixteen_bit_grid_toggle_interaction_task_candidate(GridJob *job);
#ifdef NON_MATCHING   /* REG-ONLY, 32 of 745 words differ: in the cell-light loops of steps 4 and 9 the loop counter and the two bit copies sit in other saved registers (s2/s3/s4 swapped, about 30 words), and the grid's z position adds its two floats in the other order (1 word) */
void advance_sixteen_bit_grid_toggle_interaction_task_candidate(GridJob *job) {
    GridState *j = &job->st;
    u8 *m = D_00470090;
    u16 a;
    u16 b;
    u16 left;
    s8 n;
    f32 dy;
    f32 dz;
    s32 u;
    s32 t;
    s16 i;

    if (D_00477970[D_0048BF7D[0]][0] & 0x20000) {
        job->step = 7;
    }
    if (SCENE_BITS[0x6F] & 0x8000) {
        job->step = 0xC;
    }
    switch (job->step) {
    case 0:
        job->step = 1;
        job->kind = 0xD;
        j->sol[0] = 0;
        j->sol[1] = 0;
        j->sol[2] = -0x6FF7;
        j->sol[3] = 0x6996;
        j->sol[4] = -0x7DBF;
        j->sol[5] = -0xFF1;
        j->sol[6] = 0x6FF6;
        j->sol[7] = -0x661;
        j->mask[0] = 0x13;
        j->mask[1] = 0x27;
        j->mask[2] = 0x4E;
        j->mask[3] = 0x8C;
        j->mask[4] = 0x131;
        j->mask[5] = 0x272;
        j->mask[6] = 0x4E4;
        j->mask[7] = 0x8C8;
        j->mask[8] = 0x1310;
        j->mask[9] = 0x2720;
        j->mask[10] = 0x4E40;
        j->mask[11] = 0x8C80;
        j->mask[12] = 0x3100;
        j->mask[13] = 0x7200;
        j->mask[14] = 0xE400;
        j->mask[15] = 0xC800;
        j->cell[0][0] = 0;
        j->cell[0][1] = 1;
        j->cell[0][2] = 2;
        j->cell[0][3] = 3;
        j->cell[1][0] = 4;
        j->cell[1][1] = 5;
        j->cell[1][2] = 6;
        j->cell[1][3] = 7;
        j->cell[2][0] = 8;
        j->cell[2][1] = 9;
        j->cell[2][2] = 10;
        j->cell[2][3] = 11;
        j->cell[3][0] = 12;
        j->cell[3][1] = 13;
        j->cell[3][2] = 14;
        j->cell[3][3] = 15;
        reset_all_128_model_slot_style_words_to_minus_one();
        set_remapped_model_slot_style_word(1, -1);
        set_remapped_model_slot_style_word(2, 0x88888888);
        return;
    case 1:
        job->step = 2;
        for (i = 0; i < 0x10; i++) {
            set_remapped_model_slot_style_word(i + 3, 0x88888888);
        }
        return;
    case 2:
        if (SCENE_BITS[2] & 0x4000) {
            job->step = 3;
            job->tick = 0;
        }
        break;
    case 3:
        i = D_0048C01A[0] * 2;
        j->lights = j->sol[(s16)(i + (func_001ADEF0(0) & 1))];
        a = j->lights;
        if (++job->tick < 0xF) {
            for (i = 0; i < 0x10; i++) {
                t = a;
                if ((t & 1) == 1) {
                    set_remapped_model_slot_style_word(i + 3, job->tick * 0x1111111111111111LL + 0x1111111111111111LL);
                } else {
                    set_remapped_model_slot_style_word(i + 3, 0x88888888);
                }
                a = t >> 1;
            }
            return;
        }
        job->step = 4;
        break;
    case 4:
        job->step = 5;
        j->unk40 = 0;
        j->lights = 0;
        j->before = 0;
        j->cursor = j->mask[j->cell[job->row][job->col]];
        i = D_0048C01A[0] * 2;
        j->lights = j->sol[(s16)(i +(func_001ADEF0(0) & 1))];
        j->unk48 = j->cursor;
        j->time = 0x384;
        a = j->lights;
        for (i = 0; i < 0x10; i++) {
            t = a;
            if ((t & 1) == 1) {
                set_remapped_model_slot_style_word(i + 3, -1);
            } else {
                set_remapped_model_slot_style_word(i + 3, 0x88888888);
            }
            a = t >> 1;
        }
        j->slot = resolve_resource_byte_id_table32(j->model);
        job->mat = ((Mat44 *)(m + 0xB20))[j->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose((u8)j->slot, &job->mat);
        return;
    case 5:
        left = j->time - 1;
        j->time = left;
        if (left <= 0) {
            job->step = 0xB;
            request_bank2_sound_remapped(0, 0xCE);
            display_indexed_task_message_without_extra_parameter_candidate(0x20, 0x28);
            j->time = 0x3C;
            return;
        }
        if (D_0048ADCC[0] & 0x8000) {
            job->step = 8;
            set_remapped_model_slot_style_word(1, 0x88888888);
            set_remapped_model_slot_style_word(2, -1);
            j->time = 0x3C;
            request_bank2_sound_remapped(0, 0x9E);
        }
        if (j->lights == 0xFFFF) {
            job->step = 8;
            set_remapped_model_slot_style_word(1, 0x88888888);
            set_remapped_model_slot_style_word(2, -1);
            j->time = 0x3C;
            request_bank2_sound_remapped(0, 0x9E);
            return;
        }
        if (D_003063E0[0] & 1) {
            n = job->row - 1;
            job->row = n;
            if (n <= -1) {
                job->row = 0;
            } else {
                DemoCameraRequest(0xB, 0);
            }
            j->cursor = j->mask[j->cell[job->row][job->col]];
        } else if (D_003063E0[0] & 2) {
            n = job->row + 1;
            job->row = n;
            if (n >= 4) {
                job->row = 3;
            } else {
                DemoCameraRequest(0xB, 0);
            }
            j->cursor = j->mask[j->cell[job->row][job->col]];
        } else if (D_003063E0[0] & 4) {
            n = job->col - 1;
            job->col = n;
            if (n <= -1) {
                job->col = 0;
            } else {
                DemoCameraRequest(0xB, 0);
            }
            j->cursor = j->mask[j->cell[job->row][job->col]];
        } else if (D_003063E0[0] & 8) {
            n = job->col + 1;
            job->col = n;
            if (n >= 4) {
                job->col = 3;
            } else {
                DemoCameraRequest(0xB, 0);
            }
            j->cursor = j->mask[j->cell[job->row][job->col]];
        }
        if (D_0048C020[0] & 0x20) {
            job->step = 9;
            job->tick = 0;
            j->before = j->lights;
            j->lights = j->lights ^ j->cursor;
            request_bank2_sound_remapped(0, 0x9D);
        }
        if (D_0048C020[0] & 0x10) {
            job->step = 6;
            initialize_confirmation_selection_and_register_draw_callback_candidate(job, 1);
        }
        dy = job->row * 8;
        dz = job->col * 12;
        job->mat.m[3][0] = ((f32 *)((j->slot << 6) + (u32)m))[0xB50 / 4];
        job->mat.m[3][1] = ((f32 *)((j->slot << 6) + (u32)m))[0xB54 / 4] - dy;
        job->mat.m[3][2] = ((f32 *)((j->slot << 6) + (u32)m))[0xB58 / 4] + dz;
        job->mat.m[3][3] = ((f32 *)((j->slot << 6) + (u32)m))[0xB5C / 4];
        return;
    case 6:
        tick_confirmation_input_and_route_parent_task_phase_candidate(job, 7, 5);
        display_indexed_task_message_and_two_confirmation_strings_candidate(9, 1);
        return;
    case 7:
        job->step = 0;
        job->tick = 0;
        job->col = 0;
        job->row = 0;
        if (SCENE_BITS[2] & 0x4000) {
            PlayerFlag_Put(0x4E, 0, job->player);
            PlayerFlag_Put(0x4F, 1, job->player);
        }
        j->slot = resolve_resource_byte_id_table32(j->model);
        job->mat = ((Mat44 *)(m + 0xB20))[j->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose((u8)j->slot, &job->mat);
        return;
    case 8:
        left = j->time - 1;
        j->time = left;
        if (left <= 0) {
            job->step = 0xA;
            DemoCameraRequest(0x9E, 0);
            EvFlag_PutAsOurs(0x1EF, 1);
            EvFlag_PutAsOurs(0x11C, 1);
            return;
        }
        break;
    case 9:
        if (++job->tick < 8) {
            a = j->lights;
            b = j->before;
            for (i = 0; i < 0x10; i++) {
                t = a;
                if ((t & 1) == 1) {
                    u = b;
                    if ((u & 1) == 1) {
                        set_remapped_model_slot_style_word(i + 3, -1);
                    } else {
                        set_remapped_model_slot_style_word(i + 3, job->tick * 0x1111111111111111LL + 0x8888888888888888ULL);
                    }
                } else if (((u = b) & 1) == 1) {
                    set_remapped_model_slot_style_word(i + 3, 0xFFFFFFFFFFFFFFFFULL - job->tick * 0x1111111111111111LL);
                } else {
                    set_remapped_model_slot_style_word(i + 3, 0x88888888);
                }
                a = t >> 1;
                b = u >> 1;
            }
            return;
        }
        job->step = 5;
        break;
    case 10:
        Job_Clear(job);
        break;
    case 11:
        left = j->time - 1;
        j->time = left;
        if (left <= 0) {
            job->step = 7;
        }
        break;
    case 12:
        job->step = 0xA;
        reset_all_128_model_slot_style_words_to_minus_one();
        set_remapped_model_slot_style_word(1, 0x88888888);
        set_remapped_model_slot_style_word(2, -1);
        for (i = 0; i < 0x10; i++) {
            set_remapped_model_slot_style_word(i + 3, -1);
        }
        break;
    case 13:
        job->step = 7;
        break;
    }
}
#endif

void set_related_actor_action_and_initialize_transition_candidate(Thing *t, s32 act, s32 step);
/* Plays the motion sequence 0x12, 0x13, 0x10, each waited out, then hands over to action 4. */
void func_005802C0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 0x12, 0.0f);
        if (D_003065AA[0] == 2 && D_003065AA[1] == 0x23 && !(*(s32 *)0x48ADB4 & 0x4000)) {
            EvFlag_PutAsOurs(0x12E, 1);
        }
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 0x13, 0.0f);
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 4:
        t->act[2]++;
        t->pos[1] = t->unk170;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 0x10, 0.0f);
        break;
    case 5:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            set_related_actor_action_and_initialize_transition_candidate(t, 4, 1);
        }
        break;
    }
}

extern u16 D_003065AC[];
void clear_entity_control_and_assign_category_reset_code_candidate(Thing *t);
/* Loads a set entry's state into its thing when the entry is in the current room, otherwise clears the thing. */
void apply_record_state_to_entity_when_record_room_matches_candidate(Thing *t, EnemySet *rec) {
    if (t != NULL) {
        if (rec->room == D_003065AC[0]) {
            t->visible = 0;
            t->hp = rec->hp;
            t->unkBA3 = rec->unk20;
            memset(&t->act[0], 0, 4);
            memset(&t->unkC[0], 0, 8);
            switch (t->kind) {
            case 1:
                t->act[0] = 7;
                if (rec->unk23[1] >= 0x10) {
                    t->act[1] = 5;
                } else {
                    t->act[1] = 4;
                }
                break;
            case 22:
                t->act[0] = 7;
                if (rec->unk23[1] >= 0x10) {
                    t->act[1] = 1;
                } else {
                    t->act[1] = 0;
                }
                break;
            case 27:
                t->unkC2B = 2;
                break;
            case 32:
                t->unkC2B = 5;
                break;
            case 33:
                t->unkC2B = 1;
                break;
            case 41:
                t->unkC2B = 1;
                break;
            case 43:
                t->unkC2B = 2;
                break;
            case 45:
                if (rec->unk23[1] >= 0x10) {
                    t->unkC2B = 3;
                } else {
                    t->unkC2B = 2;
                }
                break;
            }
        } else {
            clear_entity_control_and_assign_category_reset_code_candidate(t);
        }
    }
}
