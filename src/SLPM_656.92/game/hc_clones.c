/* GAME.BIN, File 2 only: functions that File 1 has once, in src/SLPM_654.28/game, and File 2 has again at other
   addresses (same code, other data addresses). */

#include "common.h"
#include "ver.h"
#include "options.h"

/* A value and the time it is reached. */
typedef struct {
    f32 v;
    s32 t;
} KeyPair;

extern u8 D_0048BF7D[];
s32 is_session_submode_1_or_2(void);
s32 test_local_scene_acknowledgement_bit(u8 slot);
void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);
void mark_player_has_item(u8 slot, u16 *ack);
void *create_callback_task(void *owner, void *fn);
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void tick_ten_channel_scene_curve_matrix_task_and_release_bound_slot_candidate(void *task);
s32 script_op_create_resource_callback_task_6b7000(u8 *args);
void optionally_send_scene_ack_tuple_then_apply_local_ack_candidate(u16 *ack);
f32 evaluate_float_time_pairs_linear_and_mark_end_candidate(KeyPair *k, s32 t, s32 n, s32 *end);

/* Creates a callback task bound to the room script model named by args[0] (through the script's byte table at
   0x8004), with the task's fields filled from the other script arguments. */
s32 script_op_create_resource_callback_task_6b7000(u8 *args) {
    u8 *e;
    u8 *w;

    if ((e = create_callback_task(0, tick_ten_channel_scene_curve_matrix_task_and_release_bound_slot_candidate)) != NULL) {
        w = D_00306590.script + 0x8000;
        e[6] = (*(u8 **)(w + 4))[args[0]];
        bind_model_slot_to_external_pose_and_copy_current_pose(e[6], e + 0x30);
        e[4] = *(s32 *)(args + 4);
        *(u8 **)(e + 0x24) = w + (*(s32 **)(w + 0x10))[args[8]];
        *(s16 *)(e + 0x10) = *(s32 *)(args + 0xC);
    }
    return 0;
}

/* Sends the scene acknowledgement tuple (kind 0x10 and five halfwords) when the session sub-mode is 1 or 2 and the
   local slot has not acknowledged, then applies the acknowledgement locally. */
void optionally_send_scene_ack_tuple_then_apply_local_ack_candidate(u16 *ack) {
    u8 m[0x10];

    if (is_session_submode_1_or_2() == 1 && test_local_scene_acknowledgement_bit(D_0048BF7D[0]) == 0) {
        m[0] = 0;
        m[1] = 0x10;
        *(u16 *)(m + 4) = ack[0];
        *(u16 *)(m + 6) = ack[1];
        *(u16 *)(m + 8) = ack[2];
        *(u16 *)(m + 10) = ack[3];
        *(u16 *)(m + 12) = ack[4];
        func_001AF000(6, m, 0, 4);
    }
    mark_player_has_item(D_0048BF7D[0], ack);
}

/* Linear interpolation over n (value, time) pairs at time t; past the last pair it returns the last value and sets *end. */
f32 evaluate_float_time_pairs_linear_and_mark_end_candidate(KeyPair *k, s32 t, s32 n, s32 *end) {
    s32 i;
    s32 j;
    KeyPair *p;
    KeyPair *q;
    f32 r;

    for (i = 0; i < n; i++) {
        if (k[i].t > t) {
            break;
        }
    }
    if (i == n) {
        *end = 1;
        return k[i - 1].v;
    }
    if (i == 0) {
        return k[0].v;
    }
    j = i - 1;
    q = &k[j];
    p = &k[i];
    r = (f32)(t - q->t) / (f32)(p->t - q->t);
    return q->v + r * (p->v - q->v);
}

typedef struct {
    f32 color[4];
    f32 unk10[4];
    f32 pos[3];
    f32 range;
    f32 reach;
} LightDef;
extern LightDef D_0072D9C0;
s32 allocate_lighting_primary_record(LightDef *def, u8 group, u8 kind);
s32 allocate_lighting_auxiliary_record(LightDef *def, u8 group);
f32 query_floor_height_and_return_class_with_local_scratch_candidate(const f32 *p, u8 *sub, s32 want);
void func_005A8F20(void);
s32 disabled_feature_query_zero(s32 id);
void construct_dual_pool_white_transient_light_from_point_surface_query_candidate(f32 *pos);

/* Creates the white transient light at pos from the preset at D_0072D9C0, unless feature 0xAE is switched off. */
void construct_dual_pool_white_transient_light_from_point_surface_query_candidate(f32 *pos) {
    LightDef l = D_0072D9C0;
    u8 *task;
    u8 sub;

    if (disabled_feature_query_zero(0xAE) != 0) {
        return;
    }
    *(Vec3 *)l.pos = *(Vec3 *)pos;
    if ((task = create_callback_task(0, func_005A8F20)) != NULL) {
        query_floor_height_and_return_class_with_local_scratch_candidate(pos, &sub, 0xFF);
        *(s32 *)(task + 0x28) = allocate_lighting_primary_record(&l, sub, 0);
        *(s32 *)(task + 0x24) = allocate_lighting_auxiliary_record(&l, sub);
    }
}
