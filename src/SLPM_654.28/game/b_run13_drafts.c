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
s8 resolve_next_snapshot_route_edge_to_interaction_pose_outputs_candidate(Thing *t, f32 *a, f32 *b, f32 *c);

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
    if (resolve_next_snapshot_route_edge_to_interaction_pose_outputs_candidate(t, v->unkAD0, v->unkAC8, v->unkABC) == 0) {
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


typedef struct {
    u8 pad0[4];
    u8 kind; /* 0x04 */
    u8 pad5[3];
    u8 step; /* 0x08 */
    u8 pad9[0x24 - 0x9];
    DrawObjFull *owner; /* 0x24 */
} PosTask;

typedef struct {
    u8 pad0[0x1F0];
    f32 *mat; /* 0x1F0 */
    u8 pad1F4[0x214 - 0x1F4];
    f32 param; /* 0x214 */
} PosOwnerView;

extern DrawObjFull *D_0023BDDC;
extern u16 D_0023B358[4];
extern f32 D_00239DC4;
u16 func_001ADEF0(s32 n);
void flmatGetTrans(f32 *out, const f32 *m);
void request_scenario_remapped_bank_two_sound_with_optional_position_candidate(f32 *pos, s32 a);
s32 func_005436F0(void *p);

/* Task that finds the room thing of a type and plays one of two sounds at its model slot while it is above a threshold,
   then deletes itself. NOTE: 70 against 67 words, 64 differ (delay slot after the state compare chain); DELAY-SLOT, 6 attempts */
void func_006C7630(PosTask *task) {
    DrawObjFull *o;
    PosOwnerView *ov;
    f32 pos[4];

    switch (task->step) {
    case 0:
        for (o = D_0023BDDC; o != NULL; o = o->next) {
            if (o->active != 0 && o->unk30 == D_0023B358[task->kind]) {
                break;
            }
        }
        if (o == NULL) {
            task->step = 2;
            return;
        }
        task->owner = o;
        task->step++;
    case 1:
        ov = (PosOwnerView *)task->owner;
        flmatGetTrans(pos, ov->mat);
        if (!(ov->param < D_00239DC4)) {
            if (func_001ADEF0(1) & 1) {
                request_scenario_remapped_bank_two_sound_with_optional_position_candidate(pos, 0x39);
            } else {
                request_scenario_remapped_bank_two_sound_with_optional_position_candidate(pos, 0x3A);
            }
        }
        return;
    case 2:
        func_005436F0(task);
        break;
    }
}


typedef struct {
    u8 pad0[0x8];
    u8 step; /* 0x08 */
    u8 pad9[3];
    s16 timer; /* 0x0C */
    u8 padE[0x24 - 0xE];
    DrawObjFull *owner; /* 0x24 */
} SoundTask;

typedef struct {
    u8 pad0[0x1F0];
    f32 *mat; /* 0x1F0 */
    u8 pad1F4[0x214 - 0x1F4];
    f32 param; /* 0x214 */
} SoundOwnerView;

extern DrawObjFull *D_0023BDDC;
void flmatGetTrans(f32 *out, const f32 *m);
void request_scenario_remapped_bank_two_sound_with_optional_position_candidate(f32 *pos, s32 a);
s32 func_005436F0(void *p);

/* Task that finds the room thing of type 0x10 and plays sound 0x44 at its model slot when its parameter is not above 0,
   then waits 20 frames. NOTE: 83 against 77 words, 59 differ (the delay slot of the missing-thing exit); DELAY-SLOT, 5 attempts */
void task_request_model_type10_sound_when_parameter_nonpositive_candidate(SoundTask *task) {
    DrawObjFull *o;
    SoundOwnerView *ov;
    f32 pos[4];

    switch (task->step) {
    case 0:
        for (o = D_0023BDDC; o != NULL; o = o->next) {
            if (o->active != 0 && o->unk30 == 0x10) {
                break;
            }
        }
        if (o == NULL) {
            task->step = 2;
            return;
        }
        task->owner = o;
        task->timer = 8;
        task->step++;
    case 1:
        ov = (SoundOwnerView *)task->owner;
        flmatGetTrans(pos, ov->mat);
        pos[0] += task->owner->unk38[0];
        pos[1] += task->owner->unk38[1];
        pos[2] += task->owner->unk38[2];
        if (task->timer == 0) {
            if (ov->param <= 0.0f) {
                request_scenario_remapped_bank_two_sound_with_optional_position_candidate(pos, 0x44);
                task->timer = 0x14;
            }
            return;
        }
        task->timer--;
        return;
    case 2:
        func_005436F0(task);
        break;
    }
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

extern DrawObjFull D_00476DD0[];
extern s8 D_0023BE14;
ItemSlot *ItemSlot_NewOwned(u16 who, u16 id, s16 arg, s16 extra);
void func_00836C40(DrawObjFull *obj, u8 item, s16 count);

/* Script op: gives item args[1] to a computer-controlled partner and hands it its item slot. NOTE: 53 against 56 words, 51
   differ (the original loads id, count and player in another order and its early returns share an exit); REG-ONLY, 7
   attempts */
s32 func_006CFB10(s16 *args) {
    s16 id = args[2];
    s16 arg = args[4];
    s16 count = args[6];
    s16 who = args[0];
    DrawObjFull *obj;
    ItemSlot *item;

    if (id < 0 || who < 0 || who >= D_0023BE14) {
        return 0;
    }
    obj = &D_00476DD0[who];
    if (obj == NULL || obj->active == 0 || obj->isNpc == 0) {
        return 0;
    }
    item = ItemSlot_NewOwned(who, id, arg, who);
    if (item != NULL) {
        func_00836C40(obj, item->index, count);
    }
    return 0;
}

/* A script task bound to a model slot: the owner it follows, its state and the slot's pose. */
typedef struct {
    u8 pad0[4];
    u8 kind; /* 0x04 */
    u8 pad5;
    u8 slot; /* 0x06 */
    u8 pad7;
    u8 state; /* 0x08 */
    u8 pad9[3];
    s16 angle; /* 0x0C */
    u8 padE[0x28 - 0x0E];
    Thing *owner; /* 0x28 */
    u8 pad2C[4];
    f32 pose[12]; /* 0x30 */
    f32 pos[3]; /* 0x60 */
} PoseTask;

typedef struct {
    f32 v;
    u8 pad[0x3C];
} Row40F;

extern Row40F D_00470BE0[];
extern Row40F D_00470BE4[];
extern Row40F D_00470BE8[];
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void unbind_model_slot_and_clear_external_pose_pointer(u8 n);
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
s32 func_005436F0(void *p);

/* Task that turns a model slot with its owner (left or right, 0x100 steps) until the owner reaches state 0xFF, then
   releases the slot. NOTE: 88 against 86 words, 73 differ (the delay slots of the state compare chain); DELAY-SLOT, 6 attempts */
void func_006C7330(PoseTask *task) {
    Thing *owner = task->owner;

    switch (task->state) {
    case 0:
        task->state++;
        bind_model_slot_to_external_pose_and_copy_current_pose(task->slot, task->pose);
        task->angle = 0;
    case 1:
        if (task->kind == 0) {
            if (owner->unkE != 0) {
                if (owner->unkE == 1) {
                    task->angle += 0x100;
                } else if (owner->unkE == 2) {
                    task->angle -= 0x100;
                }
            }
        }
        func_00340310(0, task->angle, 0, task->pose);
        task->pos[0] = D_00470BE0[task->slot].v;
        task->pos[1] = owner->mtx[4] + D_00470BE4[task->slot].v;
        task->pos[2] = D_00470BE8[task->slot].v;
        if (owner->unkE == 0xFF) {
            task->state++;
        }
        return;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(task->slot);
        func_005436F0(task);
        break;
    }
}

#endif
