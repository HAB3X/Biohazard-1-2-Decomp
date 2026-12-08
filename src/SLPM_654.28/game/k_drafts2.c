/* GAME.BIN (File 1): guarded drafts, second set. Each sits under NON_MATCHING with one line on what differs; the
   original assembly still builds. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "thing.h"

/* The item icon upload buffer: the icons' colour tables and two packet lists that send them to the GS. */
typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0x14 - 8];
    u32 clutCount;          /* 0x14: how many 256-colour tables */
    s32 unk18;
    u8 *clut;               /* 0x1C: the tables, 4 bytes per colour (alpha last) */
    u8 *packets[2];         /* 0x20: the two upload packet lists */
    u8 *packetEnd[2];       /* 0x28: where each list ends */
    s32 unk30;
    s32 unk34;
    s32 clutBase;           /* 0x38 */
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    u8 pad48[0x50 - 0x48];
    s32 unk50;
    u8 pad54[4];
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
} IconUploadBuf;

extern IconUploadBuf D_00720AA0;
extern s32 D_00720AA4[];
extern s32 D_00720AAC[];
extern s32 D_00720AB0[];
extern s32 D_00720AB4[];
extern s32 D_00720AB8[];
extern s32 D_00720ABC[];
extern s32 D_00720AE4[];
extern u8 D_0048C00C[];
u32 *append_item_icon_clut_upload_reference_packets_candidate(u8 *o, u32 *p);

/* Lays out the item icon upload buffer from `base` and fills in the packet lists that upload the icon colour tables
   (halving their alpha first when the display mode asks for it); returns the first free address after it. */
#ifdef NON_MATCHING /* REG-ONLY, 81 words off, confidence high: the original loads the buffer address first and keeps it in a saved register; next: reorder the global stores, try a local for the packet pointer */
void *func_006A5CB0(s32 unused, s32 base, s32 clutBase) {
    IconUploadBuf *buf = &D_00720AA0;
    s32 end;
    s32 listSize;
    s32 i;
    s32 n;
    u8 *alpha;

    D_00720AB8[0] = base;
    D_00720AA4[0] = 0x30;
    D_00720AAC[0] = 0x75;
    D_00720AB0[0] = 0x900;
    D_00720AB4[0] = 2;
    D_00720AE4[0] = 0x28;
    D_00720ABC[0] = (base + D_00720AB0[0] * D_00720AAC[0] + 0x3F) & ~0x3F;
    end = (D_00720ABC[0] + (D_00720AB4[0] << 10) + 0x3F) & ~0x3F;
    if (D_0048C00C[0] == 0) {
        alpha = buf->clut + 3;
        for (n = 0; n < (s32)(buf->clutCount << 8); n++) {
            if (*alpha != 0) {
                if (*alpha == 0xFF) {
                    *alpha = 0x80;
                } else {
                    *alpha >>= 1;
                    if (*alpha == 0) {
                        *alpha = 1;
                    }
                }
            }
            alpha += 4;
        }
    }
    buf->clutBase = clutBase;
    buf->unk3C = clutBase + 0x20;
    listSize = (buf->clutCount * 0x90 + 0x9F + buf->unk44 * 0x120) & ~0x3F;
    for (i = 0; i < 2; i++) {
        u32 *list = (u32 *)end;

        buf->packets[i] = (u8 *)list;
        end += listSize;
        list[0] = 0x10000004;
        list[1] = 0;
        list[2] = 0;
        list[3] = 0x51000004;
        ((u64 *)list)[2] = 3 | ((u64)0x10000000 << 32);
        ((u64 *)list)[3] = 0xE;
        ((u64 *)list)[4] = 0x3000F;
        ((u64 *)list)[5] = 0x47;
        ((u64 *)list)[6] = 0x44;
        ((u64 *)list)[7] = 0x42;
        ((u64 *)list)[8] = 5;
        ((u64 *)list)[9] = 8;
        buf->packetEnd[i] = (u8 *)append_item_icon_clut_upload_reference_packets_candidate((u8 *)buf, list + 0x14);
    }
    buf->unk30 = 0;
    buf->unk34 = (s32)buf->packetEnd[0];
    buf->unk40 = end - buf->unk18;
    buf->unk50 = buf->unk4;
    buf->unk58 = 0;
    buf->unk5C = 0;
    buf->unk60 = -2;
    buf->unk64 = 0;
    buf->unk68 = 0x80808080;
    return (void *)end;
}
#endif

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
void enter_actor_primary_four_response_from_category_health_and_roster_candidate(HitThing *t);
s32 test_actor_primary_three_substates_two_three_four_six_eight_candidate(HitThing *t);
s32 test_actor_primary_three_initial_substates_against_byte140_candidate(HitThing *t);
s32 test_actor_primary_four_substates_zero_two_ten_eleven_candidate(HitThing *t);
s32 test_actor_primary_four_motion_frame_transition_windows_candidate(HitThing *t);
s32 test_actor_nonpositive_health_and_roster_status_one_candidate(HitThing *t);
void refresh_actor_control_and_store_explicit_substate_candidate(HitThing *t, u8 motion);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(HitThing *t, s8 n);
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
#ifdef NON_MATCHING /* OTHER, 224 words off, confidence high: the original branches where this compiles a conditional move and orders the tail blocks differently; next: compare the compiler's switch layout with the original's four-way split */
s32 func_00678750(HitThing *t) {
    HitThing *held;
    u8 result;
    s8 hardHit = 0;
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
        t->behind = (u16)((u16)((s16)func_00346C50(t->pos, held->pos) - t->yaw) + 0x4000) >> 15;
    } else {
        t->behind = 0;
    }
    D_006F74F0[t->handler](t, (t->unkB9B & 1) ? 0x11 : 1);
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

    switch (t->act[0]) {
    case 2:
        t->flags115 |= 1;
        switch (t->act[1]) {
        case 0:
        case 1:
            if (t->act[2] < 6) {
                REPORT_HIT(t);
                if (result != 0) {
                    enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
                } else {
                    hardHit = enter_hit_response_state(t);
                }
            } else if (result != 0) {
                enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
            } else if (t->unkCEF != 0 && t->unk140 == 1) {
                hardHit = enter_hit_response_state(t);
            } else if (t->unk140 == 2) {
                hardHit = enter_hit_response_state(t);
            } else {
                t->unkCEF = 1;
                initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
            }
            break;
        case 2:
            if (t->act[2] < 4) {
                REPORT_HIT(t);
                if (result != 0) {
                    enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
                } else {
                    hardHit = enter_hit_response_state(t);
                }
            } else if (result != 0) {
                enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
            } else {
                initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
            }
            break;
        case 8:
            if (t->act[2] >= 5) {
                initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
                return 1;
            }
            REPORT_HIT(t);
            t->hp = 0;
            result = 1;
            enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
            break;
        default:
            if (result != 0) {
                enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
            } else {
                hardHit = enter_hit_response_state(t);
            }
            break;
        }
        break;
    case 3:
        if (test_actor_primary_three_substates_two_three_four_six_eight_candidate(t) != 0) {
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
        } else if (result != 0) {
            enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
        } else if (test_actor_primary_three_initial_substates_against_byte140_candidate(t) != 0) {
            hardHit = enter_hit_response_state(t);
        } else {
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
        }
        break;
    case 4:
        if (test_actor_primary_four_substates_zero_two_ten_eleven_candidate(t) != 0) {
            if (result == 1) {
                enter_actor_primary_four_response_from_category_health_and_roster_candidate(t);
            } else {
                initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
            }
        } else if (test_actor_primary_four_motion_frame_transition_windows_candidate(t) != 0) {
            if (result != 0) {
                enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
            } else if (t->unk140 == 1 || t->unk140 == 2) {
                hardHit = enter_hit_response_state(t);
            } else {
                initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
            }
        } else if (result != 0) {
            enter_actor_primary_four_response_from_category_health_and_roster_candidate(t);
            finished = 1;
        } else if (t->unk140 == 2) {
            enter_actor_primary_four_response_from_category_health_and_roster_candidate(t);
            hardHit = 1;
            finished = 1;
        } else {
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
        }
        break;
    default:
        if (result != 0) {
            enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
        } else {
            hardHit = enter_hit_response_state(t);
            if (t->unk4 == 6 || t->unk4 == 9) {
                initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
            }
        }
        break;
    }

    if (result == 1) {
        if (t->unk4 == 6) {
            motion = 8;
        } else if (t->unk4 == 9) {
            motion = 9;
        } else if (test_actor_nonpositive_health_and_roster_status_one_candidate(t) != 0) {
            motion = t->unkBA3 == 1 ? 0xB : 0xA;
        } else {
            motion = t->unkBA3 == 1 ? 2 : 0;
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
#endif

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
#ifdef NON_MATCHING /* OTHER, 331 words off, confidence high: the original repeats each vector-offset block where this shares one, and leaves the offset unset for other actor types (zeroed here); next: write the offset blocks out per case */
void func_00550220(u8 opener, s32 doorId, DoorActor *a) {
    DoorTrigger *z;
    DoorTrigger *door;
    f32 offset[3] = { 0.0f, 0.0f, 0.0f };
    u8 ours = D_0048BF60.unk1D;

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
        if (a->character == ours) {
            D_0048AFB2[D_003065AA[1]][0] |= (u16)(1 << door->id);
        }
        switch (door->state) {
        case 0:
            FlagWord_ClearTold(D_003065AA[1], door->id, 3);
            FlagWord_ClearTold((u16)door->room2, door->id2, 3);
            if (D_0048AFB4[D_003065AA[1]][0] & (1 << door->id)) {
                a->reach = DOOR_REACH;
                a->motion = D_0023A8F0[door->shape] + 0x1F;
            } else if (opener == 5 && a->character == ours) {
                a->reach = DOOR_REACH;
                a->motion = D_0023A8F0[door->shape] + 0x1F;
            } else {
                a->motion = D_0023A8F0[door->shape] + 1;
                func_00590B40(2);
            }
            break;
        case 1:
            if (opener == 5 && a->character == ours) {
                a->reach = DOOR_REACH;
                a->motion = 0x2F;
            } else {
                a->reach = DOOR_REACH;
                a->motion = 0x1A;
                func_00590B40(2);
            }
            break;
        case 3:
            if (opener == 5 && a->character == ours) {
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
s32 test_any_room_owner_by_session_mode_candidate(s32 player);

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
            if (test_any_room_owner_by_session_mode_candidate(p) == 1 && D_003065AA[1] == D_00476DD0[p].unk1E2) {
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
#ifdef NON_MATCHING /* REG-ONLY, 103 words off, confidence high: asm read in full; the original keeps the weapon record address in a register across the two switches; next: reorder the early-return checks */
s32 apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(ReadyActor *o) {
    u8 character;
    WeaponInfo *weapon;

    if (o->act[1] == 1 && o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 0x440)) {
        START_ACTION(o, 7);
        return 1;
    }
    if (o->item != 0 && D_003967D0[o->item].active == 0) {
        Char_TakeOutItem(o, o->item);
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
            weapon = &D_006E5940[o->weapon];
            if (character == 1) {
                if (o->unkBCD != 1 || !(weapon->flags & 0x10000)) {
                    break;
                }
            } else if (o->unkBCD != 1 || o->condition >= 2 || !(weapon->flags & 0x800) || D_003967D0[o->item].unk24 == 0) {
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
void request_scenario_remapped_bank_two_sound_with_optional_position_candidate(f32 *pos, s32 a);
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
        request_scenario_remapped_bank_two_sound_with_optional_position_candidate(&SLOT_MATRIX(t->slot)[12], 0x19);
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
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(&SLOT_MATRIX(t->slot)[12], 0x1A);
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
#ifdef NON_MATCHING /* FLOAT-ORDER, 76 words off, confidence high: asm read in full; the float compare and clamp chain compiles to different branches; next: try the clamp as two ifs on a float local */
s32 compute_category_and_distance_scaled_contact_value_candidate(ContactActor *attacker, ContactActor *victim,
                                                                ContactRecord *rec, u8 *reactionOut, f32 scale) {
    f32 dist;
    f32 value;
    s16 band;
    s16 percent;
    s16 damage;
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
    damage = D_00700090[rec->code] * percent / 100;
    if (victim->type == 0 && victim->character == 1) {
        switch (code) {
        case 0x37:
        case 0x36:
        case 0x35:
        case 0x2A:
        case 0x29:
        case 0x27:
        case 0x26:
        case 0x23:
        case 0x22:
            damage = 1.5f * damage;
            break;
        }
    }
    value = (f32)damage * victim->damageScale * scale;
    if (value < -32767.0f) {
        value = -32767.0f;
    } else if (!(value <= 32767.0f)) {
        value = 32767.0f;
    }
    if (!(scale <= 1.0f) && *reactionOut < 2) {
        (*reactionOut)++;
    }
    return (s16)value;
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
void route_packed_sound_byte_through_actor_or_class_nine_child_candidate(PoseShot *o, u8 sound);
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
                    route_packed_sound_byte_through_actor_or_class_nine_child_candidate(o, D_006D5610[i].sound);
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
void set_active_font_cursor_xy_candidate(s32 x, s32 y);
void set_active_font_line_and_glyph_advance_size_candidate(s32 size);
void set_active_font_packed_rgba_candidate(u32 rgba);
u8 *get_inventory_action_menu_label_unchecked_candidate(s32 n);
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
    set_active_font_line_and_glyph_advance_size_candidate(0x10);
    set_active_font_packed_rgba_candidate(0x80808080);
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
        set_active_font_cursor_xy_candidate(x + 0x12, y + 4);
        if (D_00720BA1 == 9 && *action == 4) {
            func_001B43C0(get_inventory_action_menu_label_unchecked_candidate(0xB));
        } else {
            func_001B43C0(get_inventory_action_menu_label_unchecked_candidate(*action - 1));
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
extern BgSprite D_006FFAA4;
extern BgSprite D_006FFAC8;
extern s16 D_0023B208[];        /* the x of each of the three columns */
extern u8 D_00723F9E;           /* the chosen column */
void func_006A9E20(BgSprite *spr);
void write_item_message_background_uv_scroll_pair_candidate(BgBlock *bg, s32 slot);

/* Draws the item message window's three column backgrounds, then the chosen column's highlight, and updates the
   background's scrolling picture. */
#ifdef NON_MATCHING /* REG-ONLY, 61 words off, confidence high: asm read in full; the original copies the two sprite templates word by word through registers; next: copy as nine words in a loop */
void func_006AA100(void) {
    BgBlock *bg = D_0023BFD4;
    BgSprite spr;
    s32 i;

    spr = D_006FFAA4;
    for (i = 0; i < 3; i++) {
        spr.x = D_0023B208[i] + 7;
        spr.y = 0x1C;
        func_006A9E20(&spr);
    }
    spr = D_006FFAC8;
    spr.uvSlots = (void **)&bg->slots[0];
    spr.x = D_0023B208[D_00723F9E] + 7;
    spr.y = 0x1C;
    func_006A9E20(&spr);
    write_item_message_background_uv_scroll_pair_candidate(bg, bg->slots[bg->uvSlot]);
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
s32 is_locally_controlled_actor_candidate(void *o);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void set_missing_session_flag_or_notify_missing_primary_flag_candidate(s32 kind, s32 number);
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
        if (is_locally_controlled_actor_candidate(a) != 0) {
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
        set_missing_session_flag_or_notify_missing_primary_flag_candidate((s32)(z->flagRef & 0xF000) >> 12, z->flagRef & 0x1FF);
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
        if (is_locally_controlled_actor_candidate(a) != 0) {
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
        set_missing_session_flag_or_notify_missing_primary_flag_candidate((s32)(door->flagRef & 0xF000) >> 12, door->flagRef & 0x1FF);
    }
}
#endif

/* Where a text request takes its lines from and how it lays them out. */
typedef struct {
    s32 bank;               /* 0: the message pack, 1: the item message pack, 2: one resident prompt string */
    s32 entry;              /* the entry (or the prompt's number) */
    s32 x;
    s32 y;
    s32 color;
    s32 size;
    s32 lineStep;           /* how far down each further line goes */
} TextRequest;

/* A message pack entry: where its line offsets start and how many lines it has. */
typedef struct {
    s32 offset;
    s32 count;
} TextPackEntry;

extern u8 *D_0030660C[];
extern u8 *D_00306608[];
u8 *get_resident_interaction_prompt_string_unchecked_candidate(s32 n);
void deactivate_all_queued_messages_matching_text_candidate(u8 *text);
void create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(s32 a, s32 x, s32 y, s32 color, s32 size, u8 *text);

/* Shows every line of a text request one below the other, from the pack its bank names; returns the entry's line
   offsets (0 for a single prompt string). */
#ifdef NON_MATCHING /* REG-ONLY, 26 words off, confidence high: asm read in full; 72 against 71 instructions, register choice only; next: try the loop with a pointer to the entry's offsets */
s32 *draw_resolved_text_bank_entries_with_per_entry_vertical_spacing_candidate(TextRequest *r, s32 mode) {
    u8 *pack;
    TextPackEntry *entry;
    s32 *offsets;
    s32 i;

    switch (r->bank) {
    case 0:
        pack = D_0030660C[0];
        break;
    case 1:
        pack = D_00306608[0];
        break;
    case 2:
        create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(
            mode, r->x, r->y, r->color, r->size, get_resident_interaction_prompt_string_unchecked_candidate(r->entry));
        return NULL;
    default:
        return NULL;
    }
    entry = &((TextPackEntry *)(pack + 4))[r->entry];
    offsets = (s32 *)(pack + entry->offset);
    for (i = 0; i < entry->count; i++) {
        create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(
            mode, r->x, r->y + i * r->lineStep, r->color, r->size, pack + offsets[i]);
    }
    return offsets;
}
#endif

/* Removes every queued message that shows a line of the given pack entry (or the prompt string for bank 2). */
#ifdef NON_MATCHING /* REG-ONLY, 21 words off, confidence high: asm read in full; 51 against 50 instructions, register choice only; next: same loop idea as the drawing twin */
void clean_text_bank_entries_or_single_resolved_text_key_candidate(s32 bank, s32 entry) {
    u8 *pack;
    TextPackEntry *e;
    s32 *offsets;
    s32 i;

    switch (bank) {
    case 0:
        pack = D_0030660C[0];
        break;
    case 1:
        pack = D_00306608[0];
        break;
    case 2:
        deactivate_all_queued_messages_matching_text_candidate(get_resident_interaction_prompt_string_unchecked_candidate(entry));
        return;
    default:
        return;
    }
    e = &((TextPackEntry *)(pack + 4))[entry];
    offsets = (s32 *)(pack + e->offset);
    for (i = 0; i < e->count; i++) {
        deactivate_all_queued_messages_matching_text_candidate(pack + offsets[i]);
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

void clean_text_bank_entries_or_single_resolved_text_key_candidate(s32 bank, s32 entry);
void adapt_text_bank_layout_parameters_then_apply_auxiliary_flags_candidate(s32 bank, s32 entry, s32 x, s32 y, s32 color, s32 mode);

/* Shows a text request after its delay, keeps it up for its time and then frees the job; a cleared flag or a started
   game also removes it at once. */
#ifdef NON_MATCHING /* REG-ONLY, 11 words off, confidence high: asm read in full; 66 against 67 instructions, the step switch is laid out differently; next: try if/else on the step */
void tick_delayed_spk_text_display_then_cancel_or_delete_task_candidate(TextJob *job) {
    if (D_0048BF60.unk3A == 0 || D_0048BF60.unk1E[0] != 0) {
        clean_text_bank_entries_or_single_resolved_text_key_candidate(0, job->entry);
        D_0048BF60.unk3A = 0;
        job->step = 2;
    }
    switch (job->step) {
    case 0:
        if (job->delay != 0) {
            job->delay--;
            break;
        }
        adapt_text_bank_layout_parameters_then_apply_auxiliary_flags_candidate(job->bank, job->entry, (s32)job->x, (s32)job->y,
                                                                               job->time, job->mode);
        job->step++;
        /* fall through */
    case 1:
        job->time--;
        if (job->time <= 0) {
            job->step++;
            D_0048BF60.unk3A = 0;
        }
        break;
    case 2:
        func_005436F0(job);
        break;
    }
}
#endif

extern u8 D_0071A000[];
extern u8 D_006DC780[];
extern EnemySet D_0071A030[];
s32 is_session_submode_1_or_2();
void encode_float_xyz_as_three18bit_integer_fields_candidate(f32 *xyz, u8 *out, s32 a, u8 *b);
void publish_shared_actor_message_after_owner_admission_candidate(Thing *t);

/* Records a change to an enemy's set entry (its new room, and for kind 0x33 the position it was last at) in the
   shared message buffer and publishes it; only in the modes where the session shares actors. */
#ifdef NON_MATCHING /* REG-ONLY, 23 words off, confidence high: asm read in full; the original keeps the record pointer in a saved register and orders the three record stores differently; next: reorder the stores after the payload branch */
void update_actor_record_state_and_optional_type33_payload_candidate(Thing *t, s32 room, s8 kind) {
    EnemySet *rec;
    f32 pos[3];
    u8 spare[1];

    if (is_session_submode_1_or_2() == 0 || t->unkB9C == 1) {
        return;
    }
    D_0071A000[0] = kind;
    D_0071A000[1] = D_006DC780[kind];
    D_0071A000[3] = t->set;
    rec = &D_0071A030[t->set];
    pos[0] = rec->pos[0];
    pos[1] = rec->pos[1];
    pos[2] = rec->pos[2];
    if (kind == 0x33) {
        D_0071A000[4] = room;
        D_0071A000[5] = 0;
        spare[0] = 0;
        encode_float_xyz_as_three18bit_integer_fields_candidate(pos, &D_0071A000[6], 0, spare);
    }
    rec->room = room;
    rec->unk23[1] = 0;
    rec->unk39 = 0;
    publish_shared_actor_message_after_owner_admission_candidate(t);
}
#endif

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
void request_bank_one_sound_with_optional_position_and_zero_owner_candidate(f32 *pos, s32 sound);
void tick_delayed_ten_channel_matrix_curve_task_and_conditional_commit_candidate(void *t);

/* The first time a player enters one of the listed room pairs, raises its event flag and starts the scene's matrix
   curve task and sound; returns the kind it started (2 when the pair was already done, 0 when it is not listed). */
#ifdef NON_MATCHING /* OTHER, 86 words off, confidence high: asm read in full; the original calls the sound even when the task was not created and reuses its caller's value for an unlisted pair (0 and no sound here); next: write the table scan with a pointer into the table */
s8 admit_room_pair_policy_once_and_spawn_scene_matrix_text_work_candidate(s8 room, s8 other) {
    CurveSpawn *task;
    s32 i;
    s32 model = -1;
    s32 bit;
    s8 kind = 0;

    for (i = 0; i < 0x22; i++) {
        if (D_006D5240[i].room == room && D_006D5240[i].other == other) {
            model = D_006D5240[i].model;
            kind = (((u32 *)&D_0048AC10)[(i + 0x60) >> 5] & (1 << ((i + 0x60) & 0x1F))) != 0;
            break;
        }
    }
    if (model == -1) {
        return 0;
    }
    bit = 1 << ((i + 0x60) & 0x1F);
    if ((D_0048ADD0[(i + 0x60) >> 5] & bit) || room != D_003065AA[1]) {
        return 2;
    }
    EvFlag_PutAsOurs(i + 0x60, 1);
    D_0048ADD0[(i + 0x60) >> 5] |= bit;
    task = create_callback_task(0, tick_delayed_ten_channel_matrix_curve_task_and_conditional_commit_candidate);
    if (task != NULL) {
        task->slot = D_003065F4[0]->slotByModel[model];
        task->channelSet = 0;
        bind_model_slot_to_external_pose_and_copy_current_pose(task->slot, task->pose);
        task->channels = D_0023A7A0[kind];
        task->delay = 0;
        request_bank_one_sound_with_optional_position_and_zero_owner_candidate(&task->pose[12], kind + 0x29);
    }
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

/* Moves the second matrix of an actor's model slot sideways (along its own z) by the actor variant's keyframed curve,
   requesting the sounds of the curve's schedule as the frames pass; at the end the task is released. */
#ifdef NON_MATCHING /* REG-ONLY, 151 words off, confidence high: asm read in full; the original keeps the owner and the schedule table in saved registers and unrolls the matrix copy; next: hoist the schedule lookup out of the loop */
void tick_actor_variant_local_z_curve_matrix_task_and_cleanup_candidate_006841A0(VariantCurveTask *t) {
    CurveOwner *owner = t->owner;
    SoundKey **schedules;
    SoundKey *sounds;
    MoveKey *key;
    f32 local[3];
    f32 step[3];
    s32 i;
    s32 j;
    s32 count;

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
        schedules = D_006EF060[D_00472F10[t->slot]];
        count = D_0030659C[0] == 0 ? 1 : 2;
        for (i = 0; i < count; i++) {
            key = &D_0023AF80[owner->variant + t->set * 2][t->key];
            for (j = 0; j < 16; j++) {
                t->pose[j] = SECOND_MATRIX(t->slot)[j];
            }
            local[0] = 0.0f;
            local[1] = 0.0f;
            local[2] = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame)
                       + key[0].offset;
            flvecApplyMat33(step, local, t->pose);
            t->pose[12] += step[0];
            t->pose[14] += step[2];
            sounds = schedules[owner->variant + t->set * 2];
            if (sounds != NULL && t->soundKey != -1 && sounds[t->soundKey].frame < t->time) {
                request_scenario_remapped_bank_two_sound_with_optional_position_candidate(&t->pose[12], sounds[t->soundKey].sound);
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
                request_scenario_remapped_bank_two_sound_with_optional_position_candidate(&t->pose[12], (s32)chan[9]);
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
                request_scenario_remapped_bank_two_sound_with_optional_position_candidate(&t->pose[12], sounds[t->soundKey].sound);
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

extern u32 D_003063F8;          /* the buttons pressed this frame */
extern u32 D_003063E0;          /* the buttons pressed, with repeat */
extern u32 D_0048C020;          /* the confirm and cancel buttons */
extern u8 *D_0070E2A4[];
s32 DemoCameraRequest(s32 kind, s32 arg);
void display_indexed_task_message_without_extra_parameter_candidate(s32 msg, u16 color);
void display_at_most_two_resource_pointer_lines_at_coordinates_candidate(u8 **lines, u16 color, u8 n, s32 x, s32 y);
void rewrite_code_line(DigitEntry *j);
void write_four_digit_template_glyphs_and_selection_markers_candidate(DigitEntry *j);

#ifdef NON_MATCHING /* STATIC-HELPER, 30 words off (measured with the body written into the function; 104 against 104 instructions), confidence high: asm of both functions read in full and identical except the redraw call; next: write the body out in each function and try the digit update as a pointer */
/* Reads the pad for a four-digit entry (up and down change the digit under the cursor, left and right move it, one
   button confirms and another cancels to step `cancelStep`), then redraws the digits with `redraw` and shows the
   message. */
static void edit_digits(DigitEntry *j, s32 max, s32 cancelStep, s32 msg, void (*redraw)(DigitEntry *)) {
    s16 *digit;

    if (D_003063F8 & 0xF) {
        DemoCameraRequest(0xB, 0);
    }
    if (D_003063F8 & 1) {
        digit = &j->digit[j->cursor];
        *digit = *digit >= (s16)max ? 0 : *digit + 1;
    } else if (D_003063F8 & 2) {
        digit = &j->digit[j->cursor];
        *digit = *digit <= 0 ? (s16)max : *digit - 1;
    } else if (D_003063E0 & 4) {
        j->cursor = j->cursor <= 0 ? 0 : j->cursor - 1;
    } else if (D_003063E0 & 8) {
        j->cursor = j->cursor >= 3 ? 3 : j->cursor + 1;
    } else if (D_0048C020 & 0x20) {
        j->step++;
        DemoCameraRequest(0xC, 0);
        return;
    } else if (D_0048C020 & 0x10) {
        j->step = cancelStep;
    }
    redraw(j);
    display_indexed_task_message_without_extra_parameter_candidate(msg, 1);
    display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
}

void edit_four_digit_task_values_and_cursor_from_input_candidate(DigitEntry *j, s32 max, s32 cancelStep, s32 msg) {
    edit_digits(j, max, cancelStep, msg, rewrite_code_line);
}

void edit_four_task_digits_and_cursor_with_repeat_and_confirm_candidate(DigitEntry *j, s32 max, s32 cancelStep, s32 msg) {
    edit_digits(j, max, cancelStep, msg, write_four_digit_template_glyphs_and_selection_markers_candidate);
}
#endif

extern MoveKey *D_006EF070[];       /* per mode: the keys of the turn (a key's frame may carry a sound in bits 16 to 30) */
extern u8 D_0023AFA0[];             /* per mode: write the matrix back to the slot at the end */

/* The sound packed into a key's frame, 0 for none. */
#define PACKED_SOUND(frame) ((u16)(((frame) & 0x7FFF0000) >> 16))

/* Turns a bound model slot's matrix about the vertical axis (modes 0 and 3) or the sideways axis (the others) by the
   mode's keyframed angle, requesting the sound packed into a key when it is reached; at the end the matrix is written
   back to the slot if the mode asks for it and the task is released. */
#ifdef NON_MATCHING /* REG-ONLY, 129 words off, confidence high: asm read in full; 201 against 201 instructions, the original unrolls the matrix copies and reloads the slot matrix address for each store; next: write the four translation stores through separate loads */
void tick_four_mode_axis_rotation_curve_task_with_packed_sound_and_commit_candidate(SlotTask *t) {
    MoveKey *key;
    f32 rot[16];
    s32 i;
    s32 count;
    u16 angle;

    switch (t->step) {
    case 0:
        t->time = 0;
        t->key = 0;
        t->step++;
        for (i = 0; i < 16; i++) {
            t->pose[i] = SLOT_MATRIX(t->slot)[i];
        }
        if (PACKED_SOUND(D_006EF070[t->moveIndex][0].frame) != 0) {
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(&t->pose[12], PACKED_SOUND(D_006EF070[t->moveIndex][0].frame));
        }
        /* fall through */
    case 1:
        count = D_0030659C[0] == 0 ? 1 : 2;
        for (i = 0; i < count; i++) {
            key = &D_006EF070[t->moveIndex][t->key];
            angle = flConvertRtoS((key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame)
                                  + key[0].offset);
            if (t->moveIndex == 0 || t->moveIndex == 3) {
                func_00340310(0, angle, 0, rot);
            } else {
                func_00340310(angle, 0, 0, rot);
            }
            flmatInit(t->pose);
            flmatMul33(t->pose, SLOT_MATRIX(t->slot), rot);
            t->pose[12] = SLOT_MATRIX(t->slot)[12];
            t->pose[13] = SLOT_MATRIX(t->slot)[13];
            t->pose[14] = SLOT_MATRIX(t->slot)[14];
            t->pose[15] = SLOT_MATRIX(t->slot)[15];
            t->time++;
            if (key[1].frame < t->time) {
                t->key++;
                if (PACKED_SOUND(key[1].frame) != 0) {
                    request_scenario_remapped_bank_two_sound_with_optional_position_candidate(&t->pose[12], PACKED_SOUND(key[1].frame));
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

/* The probe segments of the four-way surface check: four start offsets and four end offsets, relative to the actor. */
extern f32 D_006DBCF0[4][3];
extern f32 D_006DBD20[4][3];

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
#ifdef NON_MATCHING /* REG-ONLY, 117 words off, confidence high: asm read in full; the original copies the offset tables with quadword moves and a zeroed spare vector; next: copy the tables as 16-byte structs */
s32 probe_four_cardinal_surfaces_and_return_selected_yaw_difference_candidate(ProbeActor *a, f32 *normalOut, f32 *pointOut) {
    f32 starts[4][3];
    f32 ends[4][3];
    f32 hits[4][3];
    f32 normal[3];
    f32 bestNormal[3];
    f32 dist;
    f32 bestDist = 10000.0f;
    s32 kind;
    s32 best = -1;
    s32 diff;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            starts[i][j] = D_006DBCF0[i][j];
            ends[i][j] = D_006DBD20[i][j];
        }
    }
    for (i = 0; i < 4; i++) {
        func_003404F0(starts[i], starts[i], a->pos);
        func_003404F0(ends[i], ends[i], a->pos);
        if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(ends[i], starts[i], hits[i], normal, -1, 0, &kind) != 0
            && (kind & 1) && (kind & 0x100000)) {
            dist = flvecCalcDistance(a->pos, hits[i]);
            if (dist < bestDist) {
                bestDist = dist;
                best = i;
                bestNormal[0] = normal[0];
                bestNormal[1] = normal[1];
                bestNormal[2] = normal[2];
            }
        }
    }
    if (best < 0) {
        return 0;
    }
    diff = (s16)(func_00346C50(a->pos, hits[best]) - a->yaw);
    if (normalOut != NULL) {
        normalOut[0] = bestNormal[0];
        normalOut[1] = bestNormal[1];
        normalOut[2] = bestNormal[2];
    }
    if (pointOut != NULL) {
        pointOut[0] = hits[best][0];
        pointOut[1] = hits[best][1];
        pointOut[2] = hits[best][2];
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
    u8 pad50[0x54A - 0x50];
    u16 flags54A;           /* 0x54A */
    u8 pad54C[0xBA1 - 0x54C];
    u8 profile;             /* 0xBA1: its row in D_006F4DC0 */
    u8 padBA2;
    s8 aligned;             /* 0xBA3 */
    u8 padBA4[0xC94 - 0xBA4];
    u32 flagsC94;           /* 0xC94 */
    u8 padC98[0xD00 - 0xC98];
    f32 surfaceNormal[3];   /* 0xD00 */
    f32 surfacePoint[3];    /* 0xD0C */
    f32 alignment[4];       /* 0xD18: the quaternion that turns it to the surface */
} AlignThing;

extern f32 D_006F4DC0[][3];
s32 Thing_PickTarget(AlignThing *t, s32 range);
s32 func_0062ABA0(f32 *normal, f32 *point);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *quat, f32 *normal, s32 mode);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(AlignThing *t, s32 motion);
void activate_actor_animation_track_banks(AlignThing *t);
s32 tick_actor_animation_tracks_candidate(AlignThing *t, f32 speed);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(AlignThing *t);
void select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(AlignThing *t);

/* Aligns the enemy to the surface found under it, plays motion 8 for two seconds and then picks its target or its base
   state. */
#ifdef NON_MATCHING /* REG-ONLY, 21 words off, confidence high: asm read in full; 92 against 93 instructions, the switch layout differs; next: try if/else on the step */
void initialize_surface_alignment_from_cardinal_probe_then_run_timed_motion8_and_reselect_target(AlignThing *t) {
    t->flags54A |= 5;
    t->flagsC94 |= 0x301;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->aligned = 1;
        if (func_0062ABA0(t->surfaceNormal, t->surfacePoint) != 0) {
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(t->alignment, t->surfaceNormal, t->aligned);
            func_003404F0(t->pos, t->surfacePoint, t->surfaceNormal);
            t->prevPos[0] = t->pos[0];
            t->prevPos[1] = t->pos[1];
            t->prevPos[2] = t->pos[2];
        } else {
            t->aligned = 0;
        }
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 8);
        activate_actor_animation_track_banks(t);
        t->timer = 120 / D_0023BF7C;
        break;
    case 1:
        t->timer--;
        if (t->timer < 0) {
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
#endif

extern MoveKey *D_0023B330;         /* the fixed lift keys */

/* Lifts a bound model slot along the fixed keyframes, sounding 0xAA at the start, ends the task at the last key and
   releases the slot. */
#ifdef NON_MATCHING /* REG-ONLY, 116 words off, confidence high: asm compared with 0x6c67f0's (read in full), only the key table and the start sound differ; the original reloads the slot matrix address for each store; next: write the four stores out through separate loads */
void tick_bound_model_slot_fixed_vertical_curve_with_audio_aa_candidate(SlotTask *t) {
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
        request_scenario_remapped_bank_two_sound_with_optional_position_candidate(NULL, 0xAA);
        break;
    case 1:
        steps = D_0030659C[0] + 1;
        for (i = 0; i < steps; i++) {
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

extern MoveKey *D_0023B334;         /* the radian yaw keys */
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
        request_scenario_remapped_bank_two_sound_with_optional_position_candidate(NULL, 0xA7);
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
                request_scenario_remapped_bank_two_sound_with_optional_position_candidate(NULL, 0x82);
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
