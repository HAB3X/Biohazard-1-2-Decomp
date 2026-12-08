#include "common.h"
#include "actorf2.h"
#include "gamedecl.h"

/* File 2 near misses kept for later work. Build with -DNON_MATCHING to compile them. */
#ifdef NON_MATCHING

typedef struct {
    void (*fn[3])(ActorF2 *a, ActorF2 *target, u32 slot);
} CallTable;

typedef struct {
    s32 val; /* 0x00 */
    u8 pad4[0x5C];
} WordRow;

extern u16 D_003065AC[];
extern u8 D_24B1D0;
extern u32 D_24AFCC;
extern u8 D_00476DD0[];
extern RoomObjRec D_00395720[];
#define D_0039721C (*(s16 *)0x39721C)
#define D_0039721E (*(s16 *)0x39721E)
extern ActorF2 *D_24B1F4;
extern s8 D_00730690[];
extern f32 D_2492E0;
extern CallTable D_00720248;
#define D_00397210 (*(f32 *)0x397210)
#define D_00397218 (*(f32 *)0x397218)
extern s8 D_24B1A8;
extern u32 D_00396330[][3];
extern s16 D_24B200;
extern u8 D_24B1F8;
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern WordRow D_0071A040[];
extern WordRow D_0071A048[];
extern u32 D_0048AD90[];
extern Vec3 D_006E5548;
void func_00658C20(ActorF2 *a);
void func_00658A80(ActorF2 *a);
u16 func_001ADEF0(s32 n);
void EvFlag_PutAsOurs();
void func_00678E60(ActorF2 *a, s32 motion, s32 mode);
/* match: no prototype, one caller passes one argument and another two. */
s32 func_0068BDF0();
void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b);
s32 func_00659200();
s32 func_0068BE80(s32 *out, f32 *pos);
s32 func_00611900(ActorF2 *a, ActorF2 *p, s32 mask, s32 id, f32 range);
s32 func_0069F620(ActorF2 *a);
s8 test_actor_and_related_flag176_bit_zero_candidate(s32 id);
s32 test_actor_inactive_flagged_or_selected_action_one_response_states_candidate(ActorF2 *a);
void EvFlag_PutAsOurs();
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode);
s32 find_actor_6c_nearest_horizontal_flagged_surface_heading_delta_candidate(f32 *a, f32 *b);
/* match: no prototype, the callers pass two or three of its arguments. */
s32 conditionally_encode_actor_action_and_flush_changed_record_candidate();

static inline s32 IdS32(s32 v) {
    return v;
}

/* Hands the actor over to its target: saves its state, clears its steps and runs the handler its byte at 5 selects; with a low value in the table at 0xC00 it calls func_00658A80 instead. 
   Draft, 7 words off: registers of the table index (REG-ONLY, 7 attempts); next: a row struct view for the table at 0xC00. */
void func_00658C20(ActorF2 *a) {
    CallTable table;
    ActorF2 *target;
    u8 slot;

    table = D_00720248;
    target = a->target;
    if (target != NULL) {
        a->unkBFC = a->act[0];
        a->unkBFD = a->act[1];
        a->act[2] = 0;
        a->act[3] = 0;
        slot = a->unkC42;
        /* match: integer sum with an identity inline, for the original's operand order */
        if (*(s16 *)(a->unkC43 * 2 + (slot * 0x14 + IdS32((s32)a)) + 0xC00) < 0xFA) {
            func_00658A80(a);
            return;
        }
        table.fn[a->unk5](a, target, slot);
        func_00659200(a);
        a->unkC54 = 1;
    }
}

/* Action handler step: gives the actor the speed to cover a 16th of the way to a point offset from its player row's position each frame, sets the event flag in its byte at 0xBC7 when it is not set yet, and starts motion 0x39. 
   Draft, 29 words off: the scheduling of the last block differs (about 22 by alignment; REG-ONLY, 7 attempts); next: a Vec3 for the two offsets. */
void func_0067B170(ActorF2 *a) {
    Vec3 off;
    u8 flag;
    u8 slot;
    u32 word;
    f32 dx;
    f32 dz;
    s32 off4;

    a->unk32 = 0xFF;
    a->act[2]++;
    a->unk10 = 0x168 / D_24B1D0;
    flag = a->unkBC7;
    off4 = (flag >> 5) * 4;
    word = *(u32 *)((u8 *)D_0048AD90 + off4);
    if (!(word & (1 << (flag & 0x1F)))) {
        EvFlag_PutAsOurs(flag, 1, D_0048AD90, off4);
    }
    off = D_006E5548;
    flvecRotY(&off.x, D_2492E0 * (f32)(s32)(u16)a->rot[1] / 65536.0f);
    slot = a->unkBB0;
    dx = (off.x + (f32)D_0071A040[slot].val - a->pos[0]) / 16.0f;
    dz = (off.z + (f32)D_0071A048[slot].val - a->pos[2]) / 16.0f;
    ((ActorAltF2 *)a)->unkCC[0] = dx;
    ((ActorAltF2 *)a)->unkCC[2] = dz;
    func_00678E60(a, 0x39, 0);
}

/* Returns 1 when a room object is in use, not flagged 2 or 0x40, its limit at 0x24 is not below what func_0068BDF0 reports, and the grid cell of the given position (when it has one) is free in the table at D_00396330; otherwise 0. 
   Draft, 16 words off: the final free test folds into a boolean where the original keeps two return arms (OTHER, 6 attempts); next: a cell struct for the grid row. */
s32 func_0068ABA0(s32 id, f32 *pos, s32 slot) {
    s32 cell[2];
    s32 x;
    s32 z;
    RoomObjRec *r;

    r = &D_00395720[(u8)id & 0x1F];
    if (r->used == 0) {
        return 0;
    }
    if (r->flags & 2) {
        return 0;
    }
    if ((s8)func_0068BDF0(r, slot) > r->unk24) {
        return 0;
    }
    if (r->flags & 0x40) {
        return 0;
    }
    if (func_0068BE80(cell, pos) != 0) {
        z = cell[1];
        x = cell[0];
        if (D_00396330[x][z >> 5] & (1 << (z & 0x1F))) {
            return 0;
        }
        return 1;
    }
    return 1;
}

/* Returns the number of the room object record of the current room that covers the grid cell (x, y), or -1 when there is none or the cell lies outside the grid. 
   Draft, 1 word short: the original keeps a separate return -1 for the first test (OTHER, 5 attempts); next: a macro-shaped cell test. */
s8 func_0068B020(s8 x, s8 y) {
    s32 i;
    RoomObjRec *r;
    s8 x0;
    s8 y0;

    if (x < 0) {
        return -1;
    }
    if (x >= D_0039721C || y < 0 || y >= D_0039721E) {
        return -1;
    }
    r = D_00395720;
    for (i = 0; i < 0x10; i++, r++) {
        if (r->used != 0 && (r->flags & 1) && r->room == D_003065AC[0]) {
            x0 = r->unk16;
            y0 = r->unk17;
            if (x >= x0 && (s8)(x0 + r->unk1D - 1) >= x && y >= y0 && (s8)(y0 + r->unk1F - 1) >= y) {
                return i;
            }
        }
    }
    return -1;
}

/* Turns a world position into the cell of the grid (50 units wide, from the origin at 0x397210 and 0x397218), stores the cell in out when given, and returns 1 when the cell lies inside the grid; 0 when there is no position, no grid or it lies outside. 
   Draft, 6 words off: the dimension loads take v1 where the original uses v0 (REG-ONLY, 10 attempts); next: a statement form that keeps no result variable. */
s32 func_0068BE80(s32 *out, f32 *pos) {
    f32 col;
    f32 row;
    s32 ok;

    if (pos == NULL) {
        return 0;
    }
    if (D_24B1A8 == 0) {
        return 0;
    }
    col = (pos[0] - D_00397210) / 50.0f;
    row = (pos[2] - D_00397218) / 50.0f;
    if (out != NULL) {
        out[0] = col;
        out[1] = row;
    }
    ok = 0;
    if (col >= 0.0f && col < D_0039721C && row >= 0.0f) {
        ok = row < D_0039721E;
    }
    return ok;
}

/* Rebuilds the room objects' mask of which actors stand in them: clears it on every used record, then sets one bit per flagged actor in the record named by the actor's byte at 0xCC0. 
   Draft, about 40 words off: register and loop shapes (REG-ONLY, 7 attempts); next: a pointer local for the player table walk. */
void func_0068C4F0(void) {
    s32 i;
    u32 j;
    RoomObjRec *r;
    u8 *p = D_00476DD0;
    s32 n;
    u32 count;

    for (i = 0; i < 0x10; i++) {
        r = &D_00395720[i];
        if (r->used != 0) {
            r->unk19 = 0;
        }
    }
    count = D_24AFCC;
    for (j = 0; j < count; j++, p += 0x1100) {
        if (((ActorF2 *)p)->active != 0 && (((ActorF2 *)p)->unkBB8 & 0x01000000)) {
            n = ((ActorAltF2 *)p)->unkCC0;
            if (n > 0) {
                r = &D_00395720[n & 0x1F];
                r->unk19 |= 1 << j;
            }
        }
    }
}

/* Picks a random id for the actor: one of six when it carries the value at 0xBC8, one of three when the third argument is a real value, otherwise the table entry for its row and the second argument (-1 when that entry is 0).
   Draft, 2 words off: operand order of the table index sum (ADDU-ORDER, 14 attempts); next: a row struct for D_00730690. */
s32 func_00692D90(ActorF2 *a, s32 kind, s32 value) {
    s32 id;
    s32 pick;
    s32 idx;

    if (a->unkBC8 != 0 && (a->unkBC8 & 0xFFFF) - 1 != 0x5A) {
        return func_001ADEF0(1) % 6 + 0xB8;
    }
    if (value != 0 && ((u16)value - 1) != 0x5A) {
        return func_001ADEF0(1) % 3 + 0x29;
    }
    pick = func_001ADEF0(1) & 1;
    idx = (pick + (u8)kind * 2) + a->unkBB0 * 0x10;
    id = D_00730690[idx];
    if (id == 0) {
        id = -1;
    }
    return id;
}

/* Action handler: step 0 and 1 wait for the actor's player row to be flagged and then set a timer from the row's seconds value; step 2 counts it down and then enters state 1 step 0xC with an alignment turned toward the nearest flat surface, or state 1 step 0 when there is none, and publishes the action record. 
   Draft, 1 word long: the original keeps the state byte in a1 and copies the actor pointer to s0 only in a delay slot (REG-ONLY, 3 attempts); next: a local for the state byte. */
void func_006A9AC0(ActorF2 *a) {
    s16 left;

    a->unk546 = 5;
    a->unk32 = 0xFF;
    a->unkBBD = 1;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        ((ActorAltF2 *)a)->unkBBB = 1;
        a->visible = 0;
    case 1:
        a->visible = 0;
        if (D_0071A05E[a->unkBB0 * 0x60] != 0) {
            a->act[2]++;
            a->unkE = (s16)D_0071A071[a->unkBB0 * 0x60] * 0x3C / D_24B1D0;
        }
        break;
    case 2:
        a->visible = 0;
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            a->visible = 1;
            if (find_actor_6c_nearest_horizontal_flagged_surface_heading_delta_candidate(&a->unkD18, &a->unkD20[1]) != 0) {
                a->act[0] = 1;
                a->act[1] = 0xC;
                a->act[2] = 0;
                a->act[3] = 0;
                build_up_alignment_quaternion_for_one_or_two_modes_candidate(((ActorAltF2 *)a)->unkD30, &a->unkD18, ((ActorAltF2 *)a)->unkBBB);
                func_003404F0((Vec3 *)a->pos, (Vec3 *)&a->unkD20[1], (Vec3 *)&a->unkD18);
            } else {
                a->act[0] = 1;
                a->act[1] = 0;
                a->act[2] = 0;
                a->act[3] = 0;
                ((ActorAltF2 *)a)->unkBBB = 0;
            }
            a->unkC48 = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32);
        }
        break;
    }
}

#endif
