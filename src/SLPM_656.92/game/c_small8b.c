/* GAME.BIN (File 2): small task updates and effect starters. */

#include "common.h"
#include "object.h"
#include "model.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"

Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags, void *update);
void update_effect_with_random_yaw(Obj250L *e);

/* A callback task that follows an owner thing. */
typedef struct {
    u8 pad0[8];
    u8 state;           /* 0x08 */
    u8 pad9[0x28 - 9];
    Thing *owner;       /* 0x28 */
} OwnerTask;

extern s8 D_3134E4[];

/* Waits out the owner's kind counter, then moves on a state; ends at once when the owner is gone, dead, or the flag
   at 0x3B31F5 is set. */
void func_005ABAE0(OwnerTask *t) {
    Thing *owner = t->owner;
    s8 *counter;

    if (owner == NULL || owner->hp <= 0 || *(u8 *)0x3B31F5 != 0) {
        t->state = 0xFF;
    }
    switch (t->state) {
    case 0:
        counter = &D_3134E4[owner->kind];
        if (--*counter < 0) {
            t->state++;
        }
        break;
    default:
        func_005436F0(t);
        break;
    }
}

/* Starts effect 0x41 at bone bone's position (and o's height), scaled by scale unless that is 1. */
void func_005B0640(Thing *o, s32 bone, f32 scale) {
    f32 at[3];
    Obj250L *fx;
    s32 m = (s32)o->model;

    at[0] = (*(FlBone **)((bone << 2) + m + 0x820))->world[3][0];
    at[1] = o->pos[1];
    at[2] = (*(FlBone **)((bone << 2) + m + 0x820))->world[3][2];
    fx = create_child_render_work_and_optional_parent_matrix_candidate(NULL, at, -1, 0x41, 0, 0x1A193, update_effect_with_random_yaw);
    if (fx != NULL && scale != 1.0f) {
        fx->unkB4[2] = scale;
        fx->unkB4[1] = scale;
        fx->unkB4[0] = scale;
    }
}

void request_scenario_remapped_bank_two_sound_with_optional_position_candidate(f32 *pos, s32 id);
void clear_pose_work_active_and_render_flags_then_return_pool_record(void *w);
u16 func_001ADEF0(s32 a);

/* The parts of a one-shot sound effect task. */
typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 state;           /* 0x008 */
    u8 pad9[3];
    s16 timer;          /* 0x00C */
    u8 padE[0x38 - 0xE];
    f32 pos[3];         /* 0x038 */
    u8 pad44[0x115 - 0x44];
    u8 flags;           /* 0x115 */
    u8 trigger;         /* 0x116 */
} SoundFx;

/* Plays a splash sound (0x88 or 0x89 at random) at its position when triggered, and ends when triggered again or when
   its timer runs out. */
void func_005541A0(SoundFx *fx) {
    switch (fx->state) {
    case 0:
        fx->state++;
        fx->visible = 1;
        break;
    }
    if (fx->trigger != 0) {
        fx->trigger = 0;
        request_scenario_remapped_bank_two_sound_with_optional_position_candidate(fx->pos, (func_001ADEF0(1) & 1) + 0x88);
    }
    if (fx->trigger != 0 || --fx->timer <= 0) {
        fx->flags |= 1;
        clear_pose_work_active_and_render_flags_then_return_pool_record(fx);
    }
}

typedef struct {
    s16 v[16];
} TurnTable;

extern TurnTable D_00717620;

/* The heading the held direction buttons give a character: its stick heading when it has none (or has status bit 23),
   otherwise its own heading plus an offset by which of the four buttons are held. */
s16 func_00557E10(DrawObjFull *o) {
    TurnTable turn = D_00717620;
    s32 held = 0;

    if (o->unkBA0 & 0x800000) {
        return o->unkBCE;
    }
    if (o->ctrl.cur & 1) {
        held |= 1;
    }
    if (o->ctrl.cur & 4) {
        held |= 2;
    }
    if (o->ctrl.cur & 2) {
        held |= 4;
    }
    if (o->ctrl.cur & 8) {
        held |= 8;
    }
    if (held == 0) {
        return o->unkBCE;
    }
    return o->unk92 + turn.v[held];
}

/* Hides the thing and sets its pose group (member at 0xC48) by its kind. */
void func_0057D430(Thing *o) {
    if (o != NULL) {
        o->visible = 0;
        switch (o->kind) {
        case 1:
            FIELD(o, u8, 0xC48) = 0x11;
            break;
        case 0x16:
            FIELD(o, u8, 0xC48) = 1;
            break;
        case 0x1B:
            FIELD(o, u8, 0xC48) = 1;
            break;
        case 0x20:
            FIELD(o, u8, 0xC48) = 7;
            break;
        case 0x29:
            FIELD(o, u8, 0xC48) = 2;
            break;
        case 0x2B:
            FIELD(o, u8, 0xC48) = 4;
            break;
        case 0x2D:
            FIELD(o, u8, 0xC48) = 1;
            break;
        }
    }
}

extern u8 D_00387670[];
extern u8 D_389560[];
void finish_pose_request_clear_two_session_flags_and_recycle_candidate(u8 *j, void *a);

/* Finishes the pose request of the thing's kind (the session's own bank in a session, the shared one otherwise) once it
   is in the state that waits to be finished. */
void func_00590760(Thing *o) {
    u8 *req;

    if (is_idle() == 1) {
        req = D_00387670 + o->kind * 0xAA0 + 0x770;
    } else {
        req = D_389560;
    }
    if (o->kind == req[0x100] && req[0] != 0 && req[1] == 7 && req[2] == 1) {
        req[6] = 1;
        finish_pose_request_clear_two_session_flags_and_recycle_candidate(req, o);
    }
}

s32 Char_TakeMotionChange(DrawObjFull *o);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);

/* Puts a character at zero health into action 4: marks it down and dropping its items, and sends the new state. */
void func_0059E380(DrawObjFull *o) {
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unkBA0 |= 0x210000;
        o->unk544 = 0;
        o->unkBA0 |= 0x40;
        Char_DropHeldItems(o, 0);
        o->unk54F = 0xA0;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        break;
    }
}

s32 Char_FindItemSlot(DrawObjFull *obj, u16 a);

/* The members of a character that the held-item pose reset touches. */
typedef struct {
    u8 pad0[0x13D];
    u8 pose;            /* 0x13D: the held-item pose requested */
    u8 pad13E[2];
    u8 unk140;          /* 0x140 */
    u8 pad141[2];
    u8 flags;           /* 0x143 */
} PoseView;

/* Clears the held-item pose request of a character that has item 0x1A4 (or when no special flag blocks it) and is in one
   of six pose kinds. */
void func_005A3A60(PoseView *o) {
    if (Char_FindItemSlot((DrawObjFull *)o, 0x1A4) != 0 || (!(*(u8 *)0x491366 & 8) && *(u8 *)0x49135A == 0)) {
        switch (o->pose) {
        case 0x45:
        case 0x48:
        case 0x4B:
        case 0x4C:
        case 0x51:
        case 0x54:
            o->pose = 0;
            o->unk140 = 2;
            o->flags &= 0xF7;
            break;
        }
    }
}

extern u8 D_006DE480[];
void count_down_effect_callback_delay_then_install_and_run_standard_sampler(Obj250L *e);

/* Starts child effect id (mask from D_006DE480) at ofs from matrix m, or at the origin; with a life it counts down
   before running its sampler. */
void func_005B2910(s32 id, Mat44 *m, f32 *ofs, s16 life) {
    f32 zero[3] = {0.0f, 0.0f, 0.0f};
    Obj250L *fx;

    if (ofs == NULL) {
        ofs = zero;
    }
    fx = create_child_render_work_and_optional_parent_matrix_candidate(m, ofs, D_006DE480[id], id, 0, 0x1A193,
        life != 0 ? (void *)count_down_effect_callback_delay_then_install_and_run_standard_sampler : (void *)update_effect_with_random_yaw);
    if (fx != NULL) {
        fx->unkC = life;
    }
}
