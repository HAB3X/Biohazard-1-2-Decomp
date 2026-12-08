#include "common.h"
#include "actorf2.h"
#include "gamedecl.h"
#include "enemy.h"

typedef struct {
    u8 kind; /* 0x00 */
    u8 pad1[3];
    u8 id; /* 0x04 */
    u8 pad5[3];
    s32 flag; /* 0x08 */
} ScriptOpArgs;

typedef struct {
    u16 id[3];
} IdList;

typedef struct {
    u8 pad0[0x16];
    s8 unk16; /* 0x16 */
    s8 unk17; /* 0x17 */
    u8 pad18[5];
    s8 unk1D; /* 0x1D */
    u8 pad1E;
    s8 unk1F; /* 0x1F */
} GridRect;

extern u32 D_24AFCC;
extern u8 D_00476DD0[];
extern f32 D_249310;
extern RoomObjRec D_00395720[];
extern ActorF2 *D_24AFAC;
#define D_00490102 (*(u8 *)0x490102)
extern f32 D_249308;
extern IdList D_249E00;
extern IdList D_249E08;
extern s8 D_24B1AC;
#define D_0039721C (*(s16 *)0x39721C)
#define D_0039721E (*(s16 *)0x39721E)
extern u32 D_007586C0[][3];
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
u16 func_001ADEF0(s32 n);
u8 *Char_Get(s32 kind, s32 id);
s32 get_actor_primary_or_fallback_related_identity_byte(void *a);
void EvFlag_PutAsOurs(s32 id, s32 on);
s32 f2_func_00687AD0(ActorF2 *a);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(ActorF2 *a);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(ActorF2 *a, Vec3 *off, s16 ang, Vec3 *hit, Vec3 *normal);
void func_006782F0(ActorF2 *a);
void publish_actor_category_dependent_c36_event_selector_candidate(ActorF2 *a, s32 n);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(ActorF2 *a, s32 act, s32 step);
#define D_00490102 (*(u8 *)0x490102)
s8 func_00596B10(f32 *pos, s8 range, s32 alive);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(ActorF2 *a, s16 turn, s16 step);
void func_00678E60(ActorF2 *a, s32 motion, s32 mode);
s32 choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(ActorF2 *a, IdList *list);
void *memset(void *p, s32 c, u32 n);
#define D_0039721C (*(s16 *)0x39721C)
#define D_0039721E (*(s16 *)0x39721E)

/* Script op: sets the event flag at +8 when some actor's character record matches the kind at +0 and the id at +4; always returns 0. */
s32 func_00670F30(ScriptOpArgs *op) {
    s32 flag;
    u8 kind;
    u8 id;
    u32 i;
    u8 *rec;

    flag = op->flag;
    kind = op->kind;
    id = op->id;
    for (i = 0; i < D_24AFCC; i++) {
        rec = Char_Get(2, get_actor_primary_or_fallback_related_identity_byte(D_00476DD0 + i * 0x1100));
        if (rec != NULL && rec[3] == kind && rec[4] == id) {
            EvFlag_PutAsOurs(flag, 1);
            break;
        }
    }
    return 0;
}

/* Action handler: turns the actor toward the heading at 0x10, with a faster animation and three times the turn step once the flag at 0xC55 is set, and moves to the next step when the turn is done, starting motion 3 if the flag was not set yet. */
void func_00676C90(ActorF2 *a) {
    s16 step;

    a->unkC9E = 1;
    if (a->unkC55 != 0) {
        tick_actor_animation_tracks_candidate(a, D_249308);
        step = a->unkBF6 * 3;
    } else {
        tick_actor_animation_tracks_candidate(a, 1.0f);
        step = a->unkBF6;
    }
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(a, a->unk10 - a->rot[1], step) != 0) {
        a->act[2]++;
        if (a->unkC55 == 0) {
            func_00678E60(a, 3, 0);
        }
        a->unkC55 = 1;
    }
}

/* Action handler: slows the animation speed by D_249310 a frame down to 1.0, then routes the actor's authority when its second timer runs out or, with the animation still running, when the flag at 0xD5D is set. */
void func_00676F20(ActorF2 *a) {
    f32 speed;
    s16 left;

    speed = a->unkC5C - D_249310;
    a->unkC5C = speed;
    if (speed <= 1.0f) {
        a->unkC5C = 1.0f;
    }
    if (f2_func_00687AD0(a) == 0) {
        if ((s8)tick_actor_animation_tracks_candidate(a, a->unkC5C) == 2) {
            left = a->unkE - 1;
            a->unkE = left;
            if (left <= 0) {
                route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
            }
        } else if (((ActorAltF2 *)a)->unkD5D != 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        }
    }
}

/* Action handler: probes the point (0, 110, 120) from the actor's heading; when the probe hits it enters state 1 step 0x12, otherwise it picks 0 or 10 at random as the step and starts it. */
void func_00684D10(ActorF2 *a) {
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
    if (func_001ADEF0(1) & 1) {
        ((ActorAltF2 *)a)->unkBB8 = 0;
    } else {
        ((ActorAltF2 *)a)->unkBB8 = 0xA;
    }
    a->act[0] = 1;
    a->act[1] = *(u8 *)((s32)a + 0xBB8); /* match: read back through an integer address */
    func_006782F0(a);
    publish_actor_category_dependent_c36_event_selector_candidate(a, 0);
}

/* Action handler: probes the point (0, 110, 120) from the actor's heading; when the probe hits it enters state 1 step 0x12, otherwise it picks 0 or 10 at random as the step and starts it. */
void func_00684F40(ActorF2 *a) {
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
    if (func_001ADEF0(1) & 1) {
        ((ActorAltF2 *)a)->unkBB8 = 0;
    } else {
        ((ActorAltF2 *)a)->unkBB8 = 0xA;
    }
    a->act[0] = 1;
    a->act[1] = *(u8 *)((s32)a + 0xBB8); /* match: read back through an integer address */
    func_006782F0(a);
    publish_actor_category_dependent_c36_event_selector_candidate(a, 0);
}

/* Action handler: picks a random entry from one of two id lists (by the flag at 0xB37) and turns it into a direction 0 to 3 (0x12D, 0x12E, 0x136, 0x137), then enters step 0 of that direction. */
void func_00686D10(ActorF2 *a) {
    IdList first;
    IdList second;
    s32 dir;

    if (a->unkB37 == 0) {
        first = D_249E00;
        dir = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(a, &first);
    } else {
        second = D_249E08;
        dir = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(a, &second);
    }
    switch (dir) {
    case 0x12D:
        dir = 0;
        break;
    case 0x137:
        dir = 3;
        break;
    case 0x12E:
        dir = 1;
        break;
    case 0x136:
        dir = 2;
        break;
    }
    a->act[1] = 0;
    a->act[3] = dir;
}

/* Claims the first free record of the room object table (slot 0 is never used) unless 15 are in use, clears it, and fills in the two bytes it is given; returns the record, or 0 when 15 are already in use. */
RoomObjRec *func_00688890(s8 room, s8 unk2) {
    s32 i;
    RoomObjRec *r;

    if (D_24B1AC >= 15) {
        return NULL;
    }
    for (i = 1; i < 16; i++) {
        r = &D_00395720[i];
        if (r->used == 0) {
            memset(r, 0, sizeof(RoomObjRec));
            r->used = 1;
            r->room = room;
            r->unk2 = unk2;
            r->index = i;
            D_24B1AC++;
            return r;
        }
    }
}

/* Returns 1 when the column just past the rectangle's first extent is inside the grid and free in every row the rectangle covers, otherwise 0. */
s32 func_0068B420(GridRect *r) {
    s32 row;
    s32 col;
    s32 last;
    s32 rows;
    u32 *bits;

    col = r->unk16 + r->unk1D;
    row = r->unk17;
    last = row + (r->unk1F - 1);
    if (col >= D_0039721C) {
        return 0;
    }
    rows = D_0039721E;
    bits = D_007586C0[col];
    for (; row <= last; row++) {
        if (row < 0 || row >= rows) {
            return 0;
        }
        if (bits[row >> 5] & (1 << (row & 0x1F))) {
            return 0;
        }
    }
    return 1;
}

/* Returns 1 when the column before the rectangle is inside the grid and free in every row the rectangle covers, otherwise 0. */
s32 f2_func_0068B4E0(GridRect *r) {
    s32 col;
    s32 row;
    s32 last;
    s32 rows;
    u32 *bits;

    col = r->unk16 - 1;
    row = r->unk17;
    last = row + (r->unk1F - 1);
    if (col < 0) {
        return 0;
    }
    rows = D_0039721E;
    bits = D_007586C0[col];
    for (; row <= last; row++) {
        if (row < 0 || row >= rows) {
            return 0;
        }
        if (bits[row >> 5] & (1 << (row & 0x1F))) {
            return 0;
        }
    }
    return 1;
}

/* Returns 1 when the row just past the rectangle's second extent is inside the grid and free in every column the rectangle covers, otherwise 0. */
s32 func_0068B590(GridRect *r) {
    s32 col;
    s32 row;
    s32 last;
    s32 cols;

    col = r->unk16;
    last = col + (r->unk1D - 1);
    row = r->unk17 + r->unk1F;
    if (row >= D_0039721E) {
        return 0;
    }
    cols = D_0039721C;
    for (; col <= last; col++) {
        if (col < 0 || col >= cols) {
            return 0;
        }
        if (D_007586C0[col][row >> 5] & (1 << (row & 0x1F))) {
            return 0;
        }
    }
    return 1;
}

/* Returns 1 when the row before the rectangle is inside the grid and free in every column the rectangle covers, otherwise 0. */
s32 func_0068B650(GridRect *r) {
    s32 col;
    s32 row;
    s32 last;
    s32 cols;

    col = r->unk16;
    last = col + (r->unk1D - 1);
    row = r->unk17 - 1;
    if (row < 0) {
        return 0;
    }
    cols = D_0039721C;
    for (; col <= last; col++) {
        if (col < 0 || col >= cols) {
            return 0;
        }
        if (D_007586C0[col][row >> 5] & (1 << (row & 0x1F))) {
            return 0;
        }
    }
    return 1;
}

/* Records the direction an actor faces toward the room object with the given id: stores the facing quarter in the object's direction byte and sets the actor's bit in its mask, unless the object already holds another direction. */
void func_0068BA70(s32 id, ActorF2 *a) {
    RoomObjRec *r;
    u8 dir;

    if (a == NULL || (r = &D_00395720[(u8)id & 0x1F]) == NULL || r->used == 0) {
        return;
    }
    dir = (1 << (((u16)a->rot[1] + 0x2000) / 0x4000 & 3)) & r->unk18;
    if (r->unk27 == 0 || r->unk1B == 0 || r->unk1B == dir) {
        r->unk1B = dir;
        r->unk27 |= 1 << a->kind;
    }
}

/* Walks the actor list and runs the update function of each live, visible actor that is not blocked by func_00596B10 while the byte at 0x490102 is 0, remembering in the byte at 0x198 whether it ran. */
void func_00695990(void) {
    ActorF2 *a;
    ThingDef *defs;

    for (a = D_24AFAC; a != NULL; a = a->next) {
        defs = D_00357500[a->kind].defs;
        if (a->active != 0 && a->visible != 0
            && func_00596B10(a->pos, defs[a->unk549].unkC, a->unk540 > 0) == 0
            && D_00490102 == 0) {
            ((void (*)(ActorF2 *))a->update)(a);
            a->unk198 = 1;
        } else {
            a->unk198 = 0;
        }
    }
}
