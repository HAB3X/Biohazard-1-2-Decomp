/* GAME.BIN (File 1 only): small functions of the actors and the zone script ops (fifth pass) */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "zonerec.h"

void func_00340560(Vec3 *out, Vec3 *a, Vec3 *b);
f32 flvecCalcLength(Vec3 *v);
s32 test_saved_primary_cc2_equals_one(Thing *t);
s32 test_actor_6f18a0_target_class_is_one(Thing *t);

typedef struct {
    u8 pad0[0x92];
    s16 yaw;
    u8 pad1[0xCA4 - 0x94];
    Vec3 target;
    Vec3 delta;
    u8 pad2[0xCBE - 0xCBC];
    s16 targetYaw;
    s16 turn;
    u8 pad3[0xCCA - 0xCC2];
    u8 band;
} NearView;

void *create_callback_task(void *owner, void *fn);
u8 resolve_resource_byte_id_table32(u8 model);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 k, void *m);
void tick_four_mode_axis_rotation_curve_task_with_packed_sound_and_commit_candidate(void);

/* Works out the distance and turn to the actor's saved target and which of two ranges it is in; returns 0 when it
   is 500 or more away. */
s32 prepare_saved_state_displacement(Thing *t) {
    NearView *v = (NearView *)t;
    f32 d;

    if (test_saved_primary_cc2_equals_one(t) != 0) {
        func_00340560(&v->delta, &v->target, (Vec3 *)&t->pos[0]);
        d = flvecCalcLength(&v->delta);
        v->turn = v->targetYaw - v->yaw;
        if (d >= 500.0f) {
            return 0;
        }
        if (d <= 200.0f) {
            v->band = 0;
        } else {
            v->band = 1;
        }
        return 1;
    }
    return 0;
}

/* Works out the distance and turn to the actor's cached target and which of two ranges it is in; returns 0 when it
   is 500 or more away. */
s32 test_actor_6f18a0_cached_target_range(Thing *t) {
    NearView *v = (NearView *)t;
    f32 d;

    if (test_actor_6f18a0_target_class_is_one(t) != 0) {
        func_00340560(&v->delta, &v->target, (Vec3 *)&t->pos[0]);
        d = flvecCalcLength(&v->delta);
        v->turn = v->targetYaw - v->yaw;
        if (d >= 500.0f) {
            return 0;
        }
        if (d <= 200.0f) {
            v->band = 0;
        } else {
            v->band = 1;
        }
        return 1;
    }
    return 0;
}

/* Script command: creates a callback task for an actor resource and binds a model slot to it. */
s32 script_op_create_actor_callback_task(s32 *args) {
    u8 *e;

    if ((e = create_callback_task(0, tick_four_mode_axis_rotation_curve_task_with_packed_sound_and_commit_candidate)) != NULL) {
        e[6] = resolve_resource_byte_id_table32(*(u8 *)args);
        bind_model_slot_to_external_pose_and_copy_current_pose(e[6], e + 0x30);
        e[4] = args[1];
    }
    return 0;
}
