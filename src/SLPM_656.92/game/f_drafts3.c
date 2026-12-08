#include "common.h"
#include "actorf2.h"
#include "gamedecl.h"
#include "enemy.h"
#include "item.h"
#include "vu0.h"

/* File 2 near misses and unmatched drafts that behave like the original; build with -DNON_MATCHING to compile them. */
#ifdef NON_MATCHING

typedef struct {
    s16 id; /* 0x00 */
    s8 kind; /* 0x02 */
} TalkRef;

typedef struct {
    u8 key; /* 0x00 */
    u8 pad1[3];
    u8 unk4; /* 0x04 */
    u8 pad5[3];
    u8 unk8; /* 0x08 */
} PlayerRowOp;

typedef struct {
    u8 pad0[0x200];
    Vec3 pos; /* 0x200 */
    u8 pad20C[0x241 - 0x20C];
    u8 sub[1]; /* 0x241 */
} RoomSlotView;

typedef struct {
    s8 used; /* 0x00 */
    u8 pad1[7];
    Vec3 pos; /* 0x08 */
    u8 pad14[0x2C - 0x14];
    RoomSlotView *slot; /* 0x2C */
} RoomObjView;

typedef struct {
    u8 pad0[0x30];
    u8 kind; /* 0x30 */
    u8 pad31[0x44 - 0x31];
    u8 modelB; /* 0x44 */
    u8 pad45[3];
    s32 msgB; /* 0x48 */
    u8 modelA; /* 0x4C */
    u8 pad4D[0x54 - 0x4D];
    s32 msgA; /* 0x54 */
    u8 modeB; /* 0x58 */
    u8 pad59[0x60 - 0x59];
    u8 modeA; /* 0x60 */
    u8 pad61[0x71 - 0x61];
    u8 variant; /* 0x71 */
} DoorZoneF2;

typedef struct {
    u8 pad0;
    u8 unk1; /* 0x01 */
    u8 pad2;
    u8 unk3; /* 0x03 */
    u8 unk4; /* 0x04 */
    u8 pad5;
    u8 model; /* 0x06 */
    u8 anim; /* 0x07 */
    u8 cursor; /* 0x08 */
    u8 unk9; /* 0x09 */
    u8 unkA; /* 0x0A */
    u8 pad0B[0x20 - 0x0B];
    u8 pose[0x40]; /* 0x20 */
} DoorSlotF2;

typedef struct {
    u8 pad0[0x20];
    u16 *first; /* 0x20 */
    u16 *groups[3]; /* 0x24 */
    u8 pad30[4];
    u16 *lists[3]; /* 0x34 */
} StageRecF2;

extern u8 D_0071A075[];
extern s8 D_24AFCC;
extern u8 D_00476DD0[];
extern RoomObjRec D_00395720[];
extern ActorF2 *D_24B1F4;
extern u8 D_007267C8[];
extern NpcRecord D_003614F0[];
extern s32 D_0048BEE8[];
extern void (*D_00726820[])(ActorF2 *a);
#define D_00313814 (*(u8 **)0x313814)
extern u8 D_004912BD[];
extern u8 D_00491290[];
extern u8 D_0048BE80[];
extern ActorF2 *D_24B1F4;
#define D_003137AC (*(u8 *)0x3137AC)
#define D_0048FFF4 (*(s32 *)0x48FFF4)
#define D_00491291 (*(u8 *)0x491291)
extern s32 *D_007604DC[];
extern s32 *D_007604C8[];
extern s32 *D_007604CC[];
extern s32 *D_007604B8[];
extern u8 D_007604F4[];
#define D_00313828 (*(u8 **)0x313828)
extern u8 D_004776E0[];
extern u8 D_007253B0[];
#define D_0049135A (*(u8 *)0x49135A)
extern u8 D_00470090[];
extern u8 *D_006ED840[];
extern u8 D_006ED780[];
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void activate_actor_animation_track_banks(ActorF2 *a);
f32 flAbs(f32 x);
s32 Thing_PickTarget(ActorF2 *a, s32 range);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(ActorF2 *a);
void func_00678E60(ActorF2 *a, s32 motion, s32 mode);
void *memset(void *p, s32 c, u32 n);
void or_primary_animation_track_flags_82(ActorF2 *a);
void func_00615DB0(ActorF2 *a, f32 x, f32 *pos, void *table);
void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b);
void func_00340560(Vec3 *out, Vec3 *a, Vec3 *b);
s32 Char_TakeMotionChange(ActorF2 *a);
void Char_SaveStart(ActorF2 *a);
void Char_StartMotion(ActorF2 *a, s32 id, f32 start, f32 blend);
s32 Char_IsOutOfGame(ActorF2 *a, s32 x);
f32 flAbs(f32 x);
TalkRef *func_00692990(s32 who, s32 i, s32 alt);
void Script_SkipFalseIf(void);
void func_00604750(ActorF2 *a, s32 n, f32 x, f32 y, s32 m);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(u8 id);
/* match: no prototype, the callers pass two or three of its arguments. */
void serialize_actor_state_message_candidate();
void advance_room_route_script_phase_and_clear_local_subphase_state_candidate(ActorF2 *a);
void RoomObj_GetPos(f32 *out, RoomObjView *o);
void func_00689620(RoomObjView *o);
void func_00679510();
s32 animation_event_crosses_frame_candidate_00543460(ActorF2 *o, s32 layer, f32 frame, f32 speed);
s8 Char_UseItem(ActorF2 *o, u8 mode, u8 item, u8 other, u8 holder);
void Thing_RotateVector(ActorF2 *t, f32 *v, f32 *out);
void func_005AE270(f32 radius, f32 *pos, ActorF2 *o, s32 kind);
ItemInfo *ItemSlot_GetInfo(u8 item);
DoorZoneF2 *Zone_FindDoor(u8 id);
void func_005F3C90(ActorF2 *a);
f32 Char_GetDistance(ActorF2 *o, f32 *p);
/* match: no prototype, the caller passes none of its arguments. */
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate();
void refresh_actor_b9b_class_from_flags_and_percentage_candidate(ActorF2 *a);
void start_actor_ce8_highbyte_increase(ActorF2 *a, s32 n, s32 value);
/* Action handler: step 0 refreshes the actor's class, moves it to its saved position and starts the effect, step 1 starts motion 0x205D or 0x205E by the action step and remembers the distance at 0xACC, step 2 counts the distance down by the speed at 0x4E8 and, when spent, restarts the action 1 step 0x34 and sends the state message.
   Draft, 7 words off: the original keeps the motion value in v0 where this keeps it in a0 (REG-ONLY, 7 attempts); next: a member for the byte at 0xACC. */
void func_00647490(ActorF2 *a) {
    s32 motion;
    f32 left;

    a->unk546 |= 0x1F;
    ((ActorFlagsF2 *)a)->unkBBC |= 0x10000;
    a->unk32 = 0xFF;
    a->unk54F = 0;
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(a);
        a->unk54B = 0x1A;
        a->unkD14 = 1;
        *(Vec3 *)a->pos = *(Vec3 *)a->unkABC;
        Char_SaveStart(a);
        start_actor_ce8_highbyte_increase(a, 0, D_003137AC != 0 ? 0xF : 0x1E);
        a->unkBC0 = 1.0f;
        a->act[2]++;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        motion = 0x205E;
        if (a->act[1] == 0x45) {
            motion = 0x205D;
        }
        Char_StartMotion(a, (s16)motion, 0.0f, 6.0f);
        activate_actor_animation_track_banks(a);
        a->unkC58 = *(f32 *)((u8 *)a + 0xACC);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, a->unkBC0);
        left = a->unkC58 - flAbs(a->unk4E4[1]);
        a->unkC58 = left;
        if (left <= 0.0f) {
            a->unk32 = D_003137AC != 0 ? 0x1E : 0x3C;
            a->act[0] = 1;
            a->act[1] = 0x34;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a);
            serialize_actor_state_message_candidate(a, 1);
        }
        break;
    }
}

/* The use-item step of an action: uses the held item when the motion reaches its event frame, then waits for the motion to end (twin of func_006491F0 and func_00648FB0).
   Draft, 1 word long: the original leaves a nop in the delay slot before the selected-player test (DELAY-SLOT, 3 attempts); next: none known. */
void func_006490D0(ActorF2 *o, ItemSlot *item, s32 nextStep) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, o->unk20C, 1.0f)) {
        switch (Char_UseItem(o, 0, item->index, *(u8 *)(((ActorAltF2 *)o)->unkC93 + (s32)o + 0xC94), 1)) {
        case 3:
            o->act[3] = 0xFF;
        }
    }
    tick_actor_animation_tracks_candidate(o, o->unkBC0);
    if (o->unk211 & 0x40) {
        if (item->unk24 == ItemSlot_GetInfo(item->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = nextStep;
        } else if (o->kind == D_004912BD[0] && !(o->unkF90 & 0x800)) {
            o->act[3] = 0xFF;
            o->act[2] = nextStep;
        }
    }
}

/* Copies the stage tables into D_0048AC10: the list ended by 0xFF at +0x20, then three groups (two header halfwords and a list ended by 0xFF each) and three lists ended by 0xFFFF; finally fills the table at D_0048A010 with 0xFF.
   Draft, 36 words off by registers (REG-ONLY, 6 attempts, hill climb on the declarations); next: pointer locals for the destination rows. */
void func_0066B860(StageRecF2 *rec) {
    u16 *src;
    u8 *row;
    u8 *pair;
    s32 i;
    s32 j;
    s32 n;

    src = rec->first;
    n = 0;
    while (*src != 0xFF) {
        *(u16 *)((u8 *)&D_0048AC10 + n * 2 + 0x9A0) = *src;
        src++;
        n++;
    }
    for (i = 0; i < 3; i++) {
        pair = (u8 *)&D_0048AC10 + i * 2;
        src = rec->groups[i];
        row = (u8 *)&D_0048AC10 + i * 0x100;
        *(u16 *)(pair + 0xDA0) = src[0];
        j = 0;
        *(u16 *)(pair + 0xDA6) = src[1];
        src += 2;
        while (*src != 0xFF) {
            *(u16 *)(row + j * 2 + 0xAA0) = *src;
            src++;
            j++;
        }
    }
    for (i = 0; i < 3; i++) {
        j = 0;
        src = rec->lists[i];
        row = (u8 *)&D_0048AC10 + i * 0x100;
        while (*src != 0xFFFF) {
            *(u16 *)(row + j * 2 + 0xDB4) = *src;
            src++;
            j++;
        }
    }
    memset(&D_0048A010, 0xFF, 0x800);
}

/* Script op: for each player whose byte at 0xBB0 equals the op's byte at +0, records the op's bytes at +4 and +8 in that player's row and, when the player's kind equals the local player, sets a flag.
   Draft, 3 registers rotated: the original keeps the key in t0, the kind in a3 and the player in a2 (REG-ONLY, 7 attempts, hill climb on the declaration order); next: a view struct for the row bytes. */
s32 func_0066E770(PlayerRowOp *op) {
    s32 i;
    u8 first;
    u8 key;
    u8 zone;
    u8 second;
    ActorF2 *player;
    u8 *row;

    key = op->key;
    first = op->unk4;
    second = op->unk8;
    zone = D_004912BD[0];
    for (i = 0; i < 4; i++) {
        player = (ActorF2 *)(D_00476DD0 + i * 0x1100);
        if (key == player->unkBB0) {
            row = (u8 *)&D_0048AC10 + i * 3;
            row[0x280] = 0;
            row[0x281] = first;
            row[0x282] = second;
            if (zone == player->kind) {
                D_00491290[0] = 1;
            }
        }
    }
    return 0;
}

/* Script op: finds the room entity table entry whose id equals the op's first word (remapped through D_0048BE80 from 200 up) and unregisters it.
   Draft, 27 words off: the original keeps the second argument pointer in v0 across the call (REG-ONLY, 4 attempts); next: a view struct for the op words. */
s32 func_0066EF90(u32 *op) {
    u32 id;
    s32 i;

    id = op[0];
    if (id >= 0xC8) {
        id = D_0048BE80[id] + 0xC8;
    }
    if (func_00663960(id, op[1]) != 0) {
        for (i = 0; i < 0x40; i++) {
            if (D_003614F0[i].unk4 == id) {
                unregister_first_room_entity_matching(1, i);
                break;
            }
        }
    }
    return 0;
}

/* Script op: copies one halfword into the table at D_004776E0, taken from the table at D_007253B0 for values below 100 or from the scenario block otherwise; always returns 0.
   Draft, about 40 words off by registers (REG-ONLY, 8 attempts, hill climb on the declarations); next: a view struct for the table rows. */
s32 func_00671450(s32 *op) {
    s32 table;
    s32 index;
    s32 source;
    u16 *dest;
    u16 value;

    source = op[2];
    index = op[1];
    table = op[0];
    if (source < 0x64) {
        dest = (u16 *)(index * 2 + (s32)(D_004776E0 + (table << 6)));
        value = *(u16 *)((source & 0xF) * 2 + (s32)(D_007253B0 + (D_0049135A << 5)));
    } else {
        dest = (u16 *)(index * 2 + (s32)(D_004776E0 + (table << 6)));
        value = *(s32 *)(((source - 0x64) & 0xF) * 4 + (s32)(*(u8 **)(D_00313814 + 0x30) + (D_0049135A << 6)));
    }
    *dest = value;
    return 0;
}

/* Script op: counts the players whose id at 0x1E2 equals the op's first word, as present or absent, compares the count with the wanted number and skips the false branch of the script when the answer differs from the third word.
   Draft, 1 word long and the loop entry differs (OTHER, 7 attempts); next: write the loop with the player pointer advanced by 0x1100. */
s32 func_00672F50(s32 *op) {
    s32 id;
    s32 mode;
    u32 want;
    s32 count;
    u32 i;
    s32 miss;
    s32 hit;
    ActorF2 *player;
    s32 res;

    count = 0;
    hit = 1;
    miss = 0;
    id = op[0];
    want = op[1];
    mode = op[2];
    D_0048BEE8[D_00491291]++;
    if (id == -1) {
        if (want == *(u32 *)&D_24AFCC) {
            count = 1;
        }
    } else {
        if (want > 6) {
            want -= 6;
            hit = 0;
            miss = 1;
        }
        i = 0;
        if (want == 6) {
            want = *(u32 *)&D_24AFCC;
        }
        for (; i < *(u32 *)&D_24AFCC; i++) {
            player = (ActorF2 *)(D_00476DD0 + i * 0x1100);
            if (id == ((ActorFlagsF2 *)player)->unk1E2) {
                if (!(Char_IsOutOfGame(player, 0) & 0xFF)) {
                    count += hit;
                } else {
                    count += miss;
                }
            }
        }
        if (want != 5) {
            if (want == count) {
                count = 1;
            } else {
                count = 0;
            }
        }
    }
    res = 0;
    if ((mode == 1 && count == 0) || (mode == 0 && count != 0)) {
        Script_SkipFalseIf();
        res = 2;
    }
    return res;
}

/* Starts the actor going for a target: unless its byte at 0xBB4 is 1 it calls func_00604750 with its values at 0xCA8, 0xBE4, 0xBE8 and 0xD6D, shows the actor, picks a target within 4000 units and calls the handler its byte at 4 selects.
   Draft, 4 words off: the original loads the arguments of func_00604750 in the order 0xCA8, 0xBE8, 0xD6D, 0xBE4 (REG-ONLY, 5 attempts); next: another parameter order for func_00604750. */
void func_00675690(ActorF2 *a) {
    if (a->unkBB4 != 1) {
        func_00604750(a, a->unkCA8, a->unkBE4, a->unkBE8, a->unkD6D);
    }
    a->visible = 1;
    Thing_PickTarget(a, 0xFA0);
    D_00726820[a->unk4](a);
}

/* Probes the point 25 units ahead of the actor: by the interaction status read from the room masks it either advances the action to motion 0x34 or checks the probe result, hands over to the category control handler when nothing is hit, and finishes with a second probe from the actor's speed.
   Draft, 55 words off: the probe vectors sit at other stack slots (REG-ONLY, 4 attempts); next: array locals for the two vectors. */
void func_00683140(ActorF2 *a) {
    Vec3 probe;
    Vec3 hit;
    s32 status;

    a->unk546 = 5;
    a->unkC9E = 1;
    tick_actor_animation_tracks_candidate(a, 1.0f);
    status = classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(a->unkAD0);
    if (status == 1 || status == 6 || status == 5) {
        a->act[2]++;
        a->unk115 |= 1;
        func_00678E60(a, 0x34, 0);
        return;
    }
    probe.x = 0.0f;
    probe.y = 0.0f;
    probe.z = 25.0f;
    Thing_RotateVector(a, &probe.x, &hit.x);
    func_003404F0(&probe, (Vec3 *)a->pos, &hit);
    a->unkAB8 = 0;
    a->unkAB9 = 0;
    func_005AE270(50.0f, &probe.x, a, 4);
    if (a->unkAB8 != 0) {
        if (a->unkAB9 == 7) {
            a->act[2]++;
            a->unk115 |= 1;
            func_00678E60(a, 0x34, 0);
        }
    } else {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
    }
    probe.x = ((ActorAltF2 *)a)->unkD60[0];
    probe.y = ((ActorAltF2 *)a)->unkD60[1];
    probe.z = ((ActorAltF2 *)a)->unkD60[2];
    probe.x += ((ActorAltF2 *)a)->unkCC[0];
    probe.z += ((ActorAltF2 *)a)->unkCC[2];
    func_00615DB0(a, 5.0f, &probe.x, D_007267C8);
}

/* Sets the actor's action 3: step 7 for kind 6 (rank 2), step 9 for kind 9 (rank 1), otherwise a step by the byte at 0x140 (rank 1 or 2); the rank is stored at 0xBBB.
   Draft, 2 words long and registers differ (REG-ONLY, 5 attempts); next: a local for the kind byte. */
void func_00686FB0(ActorF2 *a) {
    u8 mode;
    s8 rank;

    a->act[0] = 3;
    a->act[2] = 0;
    a->act[3] = 0;
    mode = a->unk4;
    if (mode == 6) {
        a->act[1] = 7;
        ((ActorAltF2 *)a)->unkBBB = 2;
        return;
    }
    if (mode == 9) {
        a->act[1] = 9;
        ((ActorAltF2 *)a)->unkBBB = 1;
        return;
    }
    switch (a->unk140) {
    case 0:
        a->act[1] = 2;
        ((ActorAltF2 *)a)->unkBBB = 1;
        break;
    case 1:
        a->act[1] = 3;
        ((ActorAltF2 *)a)->unkBBB = 1;
        break;
    case 2:
        func_00679510();
        rank = 1;
        if (a->unkB37 == 0) {
            rank = 2;
        }
        ((ActorAltF2 *)a)->unkBBB = rank;
        break;
    }
}

/* When the byte at 0xCDA is 1 and the mode at 0xCDB is one of the listed ones, measures the vector at 0xCC8 from the actor, stores the turn difference at 0xCD8 and the near flag at 0xCE2, and returns 1 when the distance is below 500, else 0.
   Draft, 1 word long: the original sets the return value in the first branch delay slot (REG-ONLY, 4 attempts); next: a result variable set before the switch. */
s32 func_00688330(ActorF2 *a) {
    f32 dist;

    if (a->unkCDA[0] == 1) {
        switch (a->unkCDA[1]) {
        case 0:
        case 1:
        case 4:
        case 5:
        case 6:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
            func_00340560((Vec3 *)a->unkCC8, (Vec3 *)a->unkCBC, (Vec3 *)a->pos);
            dist = flvecCalcLength(a->unkCC8);
            a->unkCD8 = a->unkCD6 - a->rot[1];
            if (!(dist < 500.0f)) {
                return 0;
            }
            if (dist <= 200.0f) {
                a->unkCE2 = 0;
            } else {
                a->unkCE2 = 1;
            }
            return 1;
        }
    }
    return 0;
}

/* Updates a room object record: gets its position (RoomObj_GetPos), copies it into the record and into the record's slot, queries the floor under it and refreshes the collision proxies (func_00689620).
   Draft, 33 words off: the original keeps the used test in a positive branch with a stub return (REWRITE, 12 attempts, switch and nested forms); next: a view struct that makes the test a member read. */
void func_00688950(RoomObjView *o) {
    Vec3 pos;

    if (o != NULL) {
        if (o->used == 0) {
            return;
        }
        RoomObj_GetPos(&pos.x, o);
        o->pos = pos;
        if (o->slot != NULL) {
            o->slot->pos = pos;
            query_floor_height_and_return_class_with_local_scratch_candidate(&o->pos.x, o->slot->sub, 0xFF);
        }
        func_00689620(o);
    }
}

/* Tells how a room object record can be used by the given actor: 1 when it is free or flagged 0x10, 2 to 6 by its flags, the side the actor faces and the slot tests, 0 when usable.
   Draft, 27 words off by registers and the side byte (REG-ONLY, 8 attempts); next: a view struct for the record. */
s32 func_0068B920(s32 id, ActorF2 *a) {
    s32 result;
    RoomObjRec *rec;
    s32 heading;
    u8 sides;

    rec = &D_00395720[(u8)id & 0x1F];
    result = 1;
    if (rec->used == 0) {
        return result;
    }
    if (rec->flags & 0x10) {
        return result;
    }
    if (rec->flags & 2) {
        return 4;
    }
    if (rec->flags & 0x20) {
        return 3;
    }
    heading = (u16)a->rot[1] + 0x2000;
    sides = (1 << (heading / 0x4000 & 3)) & rec->unk18;
    if (func_0068B2E0(id, sides) != 0) {
        result = 0;
        if (rec->unk27 != 0) {
            if (rec->unk1B == 0 || rec->unk1B == sides) {
                result = 0;
            } else {
                return 2;
            }
        }
        if (func_0068BD80(rec, a->kind) == 0) {
            return 6;
        }
        if (func_0068BCE0(rec, a->kind) == 0) {
            return 5;
        }
    }
    return result;
}

/* Fills the door model slot of the given door id: reads the model, variant, mode and message byte from the door zone by its kind, binds the model pose and starts the slot's animation script.
   Draft, 2 words long and registers differ (REG-ONLY, 6 attempts, hill climb on the declarations); next: struct views with real members for the zone (twin of func_00691760: constants 0x22, 0x21 and 0x1D). */
void func_006915B0(u8 id) {
    DoorZoneF2 *door;
    DoorSlotF2 *slot;
    u8 model;
    u8 variant;
    u8 mode;
    u8 msg;
    u8 *script;

    slot = (DoorSlotF2 *)(D_00470090 + id * 0x60 + 0x4F40);
    door = Zone_FindDoor(id);
    if (door != NULL) {
        switch (door->kind) {
        case 0:
            model = door->modelA;
            variant = door->variant;
            mode = door->modeA;
            msg = D_0023A8F0[door->msgA];
            break;
        case 2:
            model = door->modelB;
            variant = door->variant;
            mode = door->modeB;
            msg = D_0023A8F0[door->msgB];
            break;
        }
        switch (mode) {
        case 0:
            slot->anim = msg + (variant * 2 + 0xC);
            break;
        case 1:
            slot->anim = 0x18;
            break;
        case 3:
            slot->anim = 0x19;
            break;
        default:
            slot->anim = 0x18;
            break;
        }
        bind_model_slot_to_external_pose_and_copy_current_pose(model, slot->pose);
        slot->model = model;
        slot->unk3 = 1;
        slot->unk4 = 1;
        script = D_006ED840[slot->anim];
        slot->cursor = 0;
        slot->unkA = script[slot->cursor];
        slot->cursor++;
        slot->unk1 = D_006ED780[script[slot->cursor] * 2];
        slot->unk9 = script[slot->cursor] * 4;
    }
}

/* Returns the address of the item entry for the given kind, index and second flag in the item tables (NULL when absent).
   Draft, 1 word long: the original fills the delay slot of the first return (DELAY-SLOT, 6 attempts); next: a result pointer. */
TalkRef *func_00692990(s32 kind, s32 index, s32 second) {
    s32 *table;
    s32 offset;

    if (kind == 8) {
        if (second != 0) {
            table = D_007604DC[0];
        } else {
            table = D_007604C8[0];
        }
        if (table == NULL) {
            return NULL;
        }
        offset = table[index];
        if (offset == 0) {
            return NULL;
        }
        return (TalkRef *)(D_00313828 + 0x50000 + offset);
    }
    kind = D_007604F4[kind];
    if (kind == 0xFF) {
        return NULL;
    }
    if (second != 0) {
        table = D_007604CC[kind];
    } else {
        table = D_007604B8[kind];
    }
    if (table == NULL) {
        return NULL;
    }
    offset = table[index];
    if (offset == 0) {
        return NULL;
    }
    return (TalkRef *)(D_00313828 + 0x6000 + kind * 0x12800 + offset);
}

/* The counterpart of func_0069AF10: 1 when the byte at 0xC4A is 0 (other types), or when the player is out of the game, has flag 0x400 set, action 0xA or flag 8; otherwise 0.
   Draft, 1 word shorter: the original has a separate return stub for the first test (OTHER, 5 attempts); next: a result variable. */
s32 func_0069AE70(ActorF2 *a) {
    ActorF2 *player;

    player = D_24B1F4;
    if (player->type != 1 && player->type != 0) {
        if (a->unkC4A == 0) {
            return 1;
        }
        return 0;
    }
    if (Char_IsOutOfGame(player, 0) == 0) {
        player = D_24B1F4;
        if (!(player->unkBB8 & 0x400)) {
            if (player->unk54B == 0xA || (player->unkBB8 & 8)) {
                return 1;
            }
            return 0;
        }
    }
    return 1;
}

/* Answers from the local player's actor: for a type other than 0 or 1 it returns the byte at 0xC4A of the given actor; otherwise 1 when the player is in the game, flag 0x400 is clear, its action byte at 0x54B is not 0xA and flag 8 is clear, else 0.
   Draft, 2 words long: the original has a separate return stub for the first test (OTHER, 5 attempts); next: a result variable. */
u8 func_0069AF10(ActorF2 *a) {
    ActorF2 *player;

    player = D_24B1F4;
    if (player->type != 1 && player->type != 0) {
        return a->unkC4A;
    }
    if (Char_IsOutOfGame(player, 0) == 0) {
        player = D_24B1F4;
        if (!(player->unkBB8 & 0x400)) {
            if (player->unk54B != 0xA && !(player->unkBB8 & 8)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Step 0 enters state 9 and, when its remembered actor is near (under 300) and that actor's row flag 1 is clear, copies that actor's position and enters state 0xC with step 1; step 1 sends the transition message once the flag at 0xFE8 is clear.
   Draft, 1 word short and the state byte sits in a0 instead of v1 (REG-ONLY, 4 attempts, same class as func_006A9AC0); next: a permuter run. */
void func_006A0AB0(ActorF2 *a) {
    ActorF2 *target;

    switch (a->unkFEE) {
    case 0:
        if (a->unkFD3 != 9) {
            a->act[0] = 2;
            a->act[1] = 0;
            a->act[2] = 0;
            a->act[3] = 0;
            a->unkFD4 = 0;
        }
        a->visible = 1;
        a->unkFD3 = 9;
        a->unkFE9 = 8;
        func_005F3C90(a);
        target = a->unk1040;
        if (target != NULL && !(Char_GetDistance(a, target->pos) >= 300.0f) && !(D_0071A075[target->unkBB0 * 0x60] & 1)) {
            a->unkFFC[0] = target->pos[0];
            a->unkFFC[1] = target->pos[1];
            a->unkFFC[2] = target->pos[2];
            a->unk1154 = 1;
            if (a->unkFD3 != 0xC) {
                a->act[0] = 2;
                a->act[1] = 0;
                a->act[2] = 0;
                a->act[3] = 0;
                a->unkFD4 = 0;
            }
            a->visible = 1;
            a->unkFD3 = 0xC;
            a->unkFEE = 1;
            a->unkFE8 = 1;
        }
        break;
    case 1:
        if (a->unkFE8 == 0) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate();
            a->unkFEE = 0;
        }
        break;
    }
}

/* Step 0 enters state 0 and moves on to step 1 when the button bit 0x4000 is set; step 1 advances the route script phase.
   Draft, 2 words off: the original does not move the load of the button word into the branch delay slot (DELAY-SLOT, 4 attempts); next: a pointer to the button word. */
void func_006A4CE0(ActorF2 *a) {
    switch (a->unkFEE) {
    case 0:
        ActorF2_EnterState(a, 0);
        if (D_0048FFF4 & 0x4000) {
            a->unkFEE++;
        }
        break;
    case 1:
        advance_room_route_script_phase_and_clear_local_subphase_state_candidate(a);
        break;
    }
}

#endif
