/* GAME.BIN (File 1 only): functions that behave like the original but do not rebuild its bytes yet. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "item.h"

#ifdef NON_MATCHING /* the drafts below only build with the guard */

extern s32 D_0048BEE8[];
extern u8 D_0048BF51[];
extern u32 D_0048BF38[];
void Script_SkipFalseIf();

/* Script condition: compares one of four counters with a value (by the mode word: equal, different, below, above, at
   most or at least) and skips the false branch when the test holds. NOTE: 2 words differ (the beq operand order of modes 0 and 1); REG-ONLY, 7 attempts */
s32 script_op_condition_counter_four_unsigned_compare(u32 *args) {
    u32 value = args[1];
    u32 mode = args[2];
    u32 counter = args[0];

    if (counter > 3) {
        return 0;
    }
    D_0048BEE8[D_0048BF51[0]]++;
    switch (mode) {
    case 0:
        if (value != D_0048BF38[counter]) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 1:
        if (value == D_0048BF38[counter]) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 2:
        if (D_0048BF38[counter] < value) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 3:
        if (value < D_0048BF38[counter]) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 4:
        if (D_0048BF38[counter] <= value) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 5:
        if (D_0048BF38[counter] >= value) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    }
    return 0;
}

typedef struct {
    u8 pad0[0xABC];
    f32 unkABC[3]; /* 0xABC */
    f32 unkAC8[2]; /* 0xAC8 */
    f32 unkAD0[2]; /* 0xAD0 */
} V6C0BE0;

s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
s8 func_006C4850(u16 scenario, f32 *pos);
s8 resolve_next_route_edge_pose(Thing *t, f32 *a, f32 *b, f32 *c);

/* Rates the actor's standing in the room against the other side (0 none, 1 equal, 2 ahead, 3 behind): 0 as soon as one
   of its four thresholds is above 250. NOTE: 6 words differ (delay slots of the shared returns); DELAY-SLOT, 6 attempts */
u8 func_006C0BE0(Thing *t) {
    V6C0BE0 *v = (V6C0BE0 *)t;
    s16 i;
    s8 mine;
    s8 theirs;
    u8 result;

    if (!(test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) & 0xFF)) {
        return 0;
    }
    if (t->scenario == 0x56) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (t->unkBF8[0][i] > 0xFA) {
            return 0;
        }
    }
    if (resolve_next_route_edge_pose(t, v->unkAD0, v->unkAC8, v->unkABC) == 0) {
        return 0;
    }
    if (t->scenario != 0x56 && t->scenario != 0x50) {
        return 1;
    }
    mine = func_006C4850(t->scenario, t->pos);
    theirs = func_006C4850(t->scenario, v->unkABC);
    if (mine == -1 || theirs == -1) {
        return 0;
    }
    if (mine == theirs) {
        return 1;
    }
    if (mine < theirs) {
        return 2;
    }
    result = 0;
    if (theirs < mine) {
        result = 3;
    }
    return result;
}


extern DrawObjFull D_00476DD0[];
extern ItemSlot D_003967D0[];
extern s8 D_0023BE14;
void select_actor_attached_resource_candidate(DrawObjFull *o, u8 v);

/* Script op: selects the attached resource of a player character whose item slot holds the item id args[1] (ids 400 to
   420 live in the extra item list at 0xC88, the others in the four-slot list). NOTE: 81 against 79 words, 65 differ (the open
   exit shape of the active test); DELAY-SLOT, 6 attempts */
s32 script_op_select_actor_resource_by_id_candidate(s8 *args) {
    s8 who = args[0];
    s16 id = *(s16 *)(args + 4);
    DrawObjFull *obj;
    u8 slot;
    s32 i;

    if (who < 0 || id < 0) {
        return 0;
    }
    if (who >= D_0023BE14) {
        return 0;
    }
    obj = &D_00476DD0[who];
    if (obj->active == 0) {
        return 0;
    }
    if (id >= 400 && id < 421) {
        for (i = 0; i < 0x20; i++) {
            slot = obj->unkC88[i];
            if (slot != 0 && id == D_003967D0[slot].unk6) {
                select_actor_attached_resource_candidate(obj, slot);
                break;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            slot = obj->unkC84[i];
            if (slot != 0 && id == D_003967D0[slot].unk6) {
                select_actor_attached_resource_candidate(obj, slot);
                break;
            }
        }
    }
    return 0;
}

#endif
