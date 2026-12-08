/* GAME.BIN: effects, sliding models and small helpers below 0x5C0000. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "effect.h"
#include "item.h"
#include "options.h"
s32 test_cached_primary_state_is_one_or_five_candidate(void *o);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
f32 flvecCalcLength(f32 *v);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags, void *update);
void func_005BA250(Obj250L *p);
void update_effect_with_random_yaw(Obj250L *e);
void set_render_work_and_children_three_float_parameter_override_candidate(Obj250L *p, f32 r, f32 g, f32 b);
void delay_sampled_effect_then_hold_and_fade_child_scalars_before_release(Obj250L *e);
void request_scenario_remapped_bank_two_sound_with_optional_position_candidate(f32 *pos, s32 a);
/* The model slots' pose matrices (from 0xB20). */
typedef struct PoseTable {
    u8 unk0[0xB20];
    Mat44 pose[1];
} PoseTable;

s32 resolve_resource_byte_id_table16_00551650(s32 id);
void flvecApplyMat33_2(f32 *v, f32 *m);
void tick_flag_fade_effect(Obj250L *e);
Obj250L *create_render_work_for_resolved_resource_candidate(s16 id);
void select_render_work_resource_variant_candidate(Obj250L *p, u16 id, s16 variant);
void flmatInit(f32 *m);
void flvecApplyMat33(f32 *out, f32 *in, f32 *m);
void func_3404F0(f32 *out, f32 *a, f32 *b);
void queue_camera_mode_five_task_parameters_and_clear_phase_candidate(s16 a, u8 b, s16 c, f32 d);
void request_port_zero_vibration_pattern_with_saved_option_gate_candidate(s32 pattern);
void apply_x_displacement_to_bound_pose_and_linked_entity_candidate(void *o);
DrawObjFull *func_00651300(s32 i);
void ItemSlot_MakeArea(ItemSlot *item);
u16 func_001ADEF0(s32 n);
void func_00340410(f32 *out, const f32 *a, const f32 *b);
f32 flvecInnerProduct(const f32 *a, const f32 *b);
f32 flvecCalcDistance(const f32 *a, const f32 *b);
Obj250L *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags);
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
s32 test_actor_below_surface_type81_query_height_candidate(DrawObjFull *o);
s16 func_003426E0(s32 id);
void flmatRotY33(Mat44 *m, f32 a);
void flmatSetTrans(Mat44 *m, f32 x, f32 y, f32 z);
f32 turn65536_units_to_radians_single_wrap(u16 a);
void tick_surface_mark(Obj250L *e);
s32 func_005445D0(const f32 *pos);
void resolve_global_scene_track_header_and_relative_group_pointer(s32 unused, void **out, s32 n);
void initialize_render_work_child_matrix_records_candidate(Obj250L *p, void *def, void *parts, s32 mask);
void update_delayed_sampled_effect_with_restart_release_or_hold_completion_modes(Obj250L *p);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

extern u8 D_00343030[];
extern Options D_00306590;
extern f32 D_006D75A0[];
extern f32 D_006D75D0[];
extern u16 D_003967D6[][30];
extern u8 D_0048C01A[];
extern s16 *D_006E3850[];
extern f32 D_00306338[];
extern f32 D_00306344[];
extern DrawObjFull D_00476DD0[];
extern f32 D_006D5F38[];
#ifdef VERSION_F2
#define D_00341EB0 func_00341EB0
#endif
extern u8 D_00341EB0[];
extern u8 D_00363950[];
extern Vec3 D_006D7DF0;
extern PoseTable D_470090;
extern u8 D_006DE480[];
extern s16 D_006D7D08[][2];
extern s16 D_006D7D0A[][2];
extern f32 D_00239CF0;
extern f32 D_00239D80;
extern f32 D_00239CCC;
extern s16 D_0023A7E8;
extern s16 D_0023A7EC;

/* The members of an actor that follow its saved pose. */
typedef struct {
    u8 pad0[VER(0xCA4, 0xCBC)];
    f32 savedPos[3];
    f32 delta[3];
    u8 padCBC[2];
    s16 savedHeading;
    s16 headingDelta;
    u8 mode;
    u8 variant;
    u8 padCC4[6];
    u8 farAway;
} PoseDeltaView;

/* Works out how far an actor is from its saved pose and how much it has turned; returns 0 when the state does not allow it, or when the saved pose is 500 or more units away, and 1 otherwise. */
s32 prepare_pose_interpolation_delta(DrawObjFull *o) {
    PoseDeltaView *v = (PoseDeltaView *)o;
    f32 dist;

    if (test_cached_primary_state_is_one_or_five_candidate(o) != 0) {
        func_00340560(v->delta, v->savedPos, o->unk38);
        dist = flvecCalcLength(v->delta);
        v->headingDelta = v->savedHeading - o->unk92;
        if (dist >= 500.0f) {
            return 0;
        }
        if (dist <= 200.0f) {
            v->farAway = 0;
        } else {
            v->farAway = 1;
        }
        return 1;
    }
    return 0;
}

/* Works out the saved-pose delta of a variant-E actor (modes 8, 9, 12 and 13 of the first mode) and returns 1 when the saved pose is less than 500 units away. */
s32 prepare_variant_e_delta(DrawObjFull *o) {
    PoseDeltaView *v = (PoseDeltaView *)o;
    s32 result = 0;
    f32 dist;

    if (v->mode == 1) {
        u8 kind = v->variant;

        if (kind != 13 && kind != 12 && kind != 9 && kind != 8) {
            return 0;
        }
        func_00340560(v->delta, v->savedPos, o->unk38);
        dist = flvecCalcLength(v->delta);
        v->headingDelta = v->savedHeading - o->unk92;
        if (dist >= 500.0f) {
            return 0;
        }
        result = 1;
    }
    return result;
}

/* Advances a linked sequence's animation and ends the actor's action when it finishes; after the frame threshold the colour fades out evenly and the actor hides once its alpha runs out. */
void tick_fade_linked_sequence(DrawObjFull *o) {
    s32 step;
    u8 alpha;

    if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
        o->act[0] = 3;
    }
    if (o->unk1E4 > (f32)o->unkE) {
        step = 0xFF / ((D_0023A7EC - D_0023A7E8) / 2);
        if (o->color[3] < step) {
            o->visible = 0;
            return;
        }
        o->color[3] -= step;
        alpha = o->color[3];
        o->color[2] = alpha;
        o->color[1] = alpha;
        o->color[0] = alpha;
    }
}

/* Puts effect 0x89 on the floor under a point when the surface 300 units above it is of type 0x81, 2 units above the floor, and starts it. */
void spawn_surface_effect89(const f32 *at) {
    f32 p[3];
    u8 kind;
    Obj250L *e;

    *(Vec3 *)p = *(Vec3 *)at;
    p[1] += 300.0f;
    p[1] = Coll_GetFloorHeight(p, &kind, 0x81);
    if (kind == 0x81) {
        p[1] += 2.0f;
        e = create_child_render_work_and_optional_parent_matrix_candidate(0, p, 0xFF, 0x89, 0, 0x1A193, update_effect_with_random_yaw);
        if (e != NULL) {
            e->unk23E = 0x80;
            func_005BA250(e);
        }
    }
}

/* The effect members that effect.h does not name. */
typedef struct {
    u8 pad0[0xA8];
    f32 unkA8;
    u8 padAC[0xD8 - 0xAC];
    f32 trans[3];
} EffectView;

/* Puts effect 0x1E on the floor under a point when the surface 200 units above it is of type 0x81, 3 units above the floor, and sets up its look, 300 frames of life and timing. */
void spawn_surface_effect1e(void *unused, const f32 *at) {
    f32 p[3];
    u8 kind;
    Obj250L *e;

    *(Vec3 *)p = *(Vec3 *)at;
    p[1] += 200.0f;
    p[1] = Coll_GetFloorHeight(p, &kind, 0x81);
    if (kind == 0x81) {
        p[1] += 3.0f;
        e = create_child_render_work_and_optional_parent_matrix_candidate(0, p, 0xFF, 0x1E, 0, 0x1A193, delay_sampled_effect_then_hold_and_fade_child_scalars_before_release);
        if (e != NULL) {
            set_render_work_and_children_three_float_parameter_override_candidate(e, D_00239CF0, 0.0f, 0.0f);
            ((EffectView *)e)->unkA8 = D_00239D80;
            e->unk23E |= 0x100;
            e->unkC = 0;
            e->unk12 = 0x12C;
            e->unkF0 = D_00239CCC;
        }
    }
}

/* Starts the effect the table names for an index at a point, scaled when the scale is not 1, and plays the sound beside it when it has one (the second half-word is -1 for none). */
void spawn_scaled_effect_by_table(f32 *pos, s32 index, f32 scale) {
    s16 effectId = D_006D7D08[index][0];
    s16 soundId = D_006D7D0A[index][0];
    Obj250L *e;

    e = create_child_render_work_and_optional_parent_matrix_candidate(0, pos, D_006DE480[effectId], effectId, 0, 0x1A193, update_effect_with_random_yaw);
    if (e != NULL) {
        if (scale != 1.0f) {
            e->unkB4[2] = scale;
            e->unkB4[1] = scale;
            e->unkB4[0] = scale;
            e->unk23E = 4;
        }
    }
    if (soundId != -1) {
        request_scenario_remapped_bank_two_sound_with_optional_position_candidate(pos, soundId);
    }
}

/* Starts effect 0x51 at a fixed offset from the pose matrix of a resolved resource slot, with a life of `frames`, and plays its sound at the offset moved to the matrix's position.
   match: the slot reuses the id variable. */
void spawn_fade_effect51(s32 id, s16 frames) {
    Vec3 at = D_006D7DF0;
    Mat44 *pose;
    Obj250L *e;

    id = resolve_resource_byte_id_table16_00551650(id) & 0xFF;
    pose = &D_470090.pose[id];
    flvecApplyMat33_2(&at.x, pose->m[0]);
    e = create_child_render_work_and_optional_parent_matrix_candidate(pose, &at.x, -1, 0x51, 0, 0x1A193, tick_flag_fade_effect);
    if (e != NULL) {
        e->unk1FF = 0;
        e->unk12 = frames;
        at.x += pose->m[3][0];
        at.y += pose->m[3][1];
        at.z += pose->m[3][2];
        request_scenario_remapped_bank_two_sound_with_optional_position_candidate(&at.x, 0xC3);
    }
}

/* The parts of a sliding model's panel that follow it. */
typedef struct {
    u8 pad0[0x4C];
    f32 left;
    u8 pad50[8];
    f32 right;
} SliderPanel;

/* A model that slides along x (a door-like thing): its position, speed, acceleration, speed limit, and the offsets it keeps from an anchor. */
typedef struct {
    u8 pad0[9];
    s8 mode;
    u8 phase;
    u8 padB;
    s16 timer;
    u8 padE[0x38 - 0xE];
    f32 x;
    u8 pad3C[0xC0 - 0x3C];
    f32 speed;
    u8 padC4[8];
    f32 accel;
    u8 padD0[8];
    f32 offset;
    u8 padDC[0xF0 - 0xDC];
    f32 speedLimit;
    u8 padF4[0x508 - 0xF4];
    f32 anchorX;
    u8 pad50C[0xC37 - 0x50C];
    u8 shake;
    u8 padC38[0xC40 - 0xC38];
    SliderPanel *panel;
} Slider;

/* One step of a sliding model: moves it by its speed, speeds it up by the acceleration up to the limit, and puts the panel's bounds half the distance from the anchor either side. */
void integrate_slider_velocity(Slider *s) {
    s->x += s->speed;
    s->speed += s->accel;
    if (s->accel < 0.0f) {
        if (s->speed < s->speedLimit) {
            s->speed = s->speedLimit;
        }
    } else if (s->speed > s->speedLimit) {
        s->speed = s->speedLimit;
    }
    s->offset = s->x - s->anchorX;
    s->panel->left = 50.0f + -s->offset / 2.0f;
    s->panel->right = D_006D5F38[0] - s->offset / 2.0f;
}

/* A sliding model that was pushed: on its first frame it sets its speed limit to 0 and acceleration to 0, starts a 20-frame timer and a sound (and a camera shake and rumble if one was pending); each frame it slides, and it stops (to mode 4) when it reaches x 2255, the timer runs out, or it has reached its speed limit. */
void slide_door_to_stop(Slider *s) {
    s16 left;

    if (s->phase == 0) {
        s->phase = 1;
        s->speedLimit = 0;
        s->accel = 0;
        s->timer = 20;
        request_scenario_remapped_bank_two_sound_with_optional_position_candidate(&s->x, 0x7B);
        if (s->shake != 0) {
            queue_camera_mode_five_task_parameters_and_clear_phase_candidate(0, 0, 10, 5.0f);
            request_port_zero_vibration_pattern_with_saved_option_gate_candidate(1);
            s->shake = 0;
        }
    }
    integrate_slider_velocity(s);
    apply_x_displacement_to_bound_pose_and_linked_entity_candidate(s);
    if (s->x <= (f32)0x8CF) {
        s->x = (f32)0x8CF;
        s->timer = -1;
    }
    left = s->timer - 1;
    s->timer = left;
    if (left < 0 || s->speed == s->speedLimit) {
        s->mode = 4;
        s->phase = 0;
        s->timer = 0x2D;
    }
}

/* Starts action 9 of a room item at its owner: the item takes the owner's position, 90 units higher, and the area is made. */
void start_item_action_nine(s32 index) {
    ItemSlot *item = &D_003967D0[(u8)index];
    DrawObjFull *owner;

    if (item->active != 0) {
        if (item->owner != 0) {
            if (item->owner < 5) {
                owner = &D_00476DD0[item->owner - 1];
            } else {
                owner = func_00651300(item->owner - 5);
            }
            if (owner != NULL) {
                *(Vec3 *)item->pos = *(Vec3 *)owner->unk38;
                item->pos[1] += 90.0f;
            }
            item->unk2C = 9;
            ItemSlot_MakeArea(item);
        }
    }
}

/* 0 for a point behind the camera or nearer than `near`, 1 beyond `far`, and in between a ramp from 0 to 1 over the distance. */
f32 camera_halfspace_ramp(f32 *point, f32 far, f32 near) {
    f32 forward[4];
    f32 toPoint[4];
    f32 dist;

    func_00340410(forward, D_00306338, D_00306344);
    func_00340410(toPoint, D_00306338, point);
    if (flvecInnerProduct(forward, toPoint) < 0.0f) {
        return 0.0f;
    }
    dist = flvecCalcDistance(point, D_00306338);
    if (dist < near) {
        return 0.0f;
    }
    if (far < dist) {
        return 1.0f;
    }
    return (dist - near) / (far - near);
}

/* Puts three effects at an actor's feet, 2 units above its position: 0x72 and 0x73 turned to its heading, and 0x74 turned a quarter turn further with 300 frames of life. */
void spawn_yaw_effects_72_73_74(DrawObjFull *o) {
    f32 at[3];
    Mat44 m;
    Obj250L *e;

    *(Vec3 *)at = *(Vec3 *)o->unk38;
    at[1] += 2.0f;
    flmatInit(m.m[0]);
    func_00340310(0, o->unk92, 0, &m);
    create_child_render_work_with_default_callback_tail_adapter_candidate(&m, at, 0, 0x72, 0, 0x1A193);
    create_child_render_work_with_default_callback_tail_adapter_candidate(&m, at, 0, 0x73, 0, 0x1A193);
    func_00340310(0x4000, o->unk92, 0, &m);
    e = create_child_render_work_and_optional_parent_matrix_candidate(&m, at, 0xFF, 0x74, 0, 0x1A193, delay_sampled_effect_then_hold_and_fade_child_scalars_before_release);
    if (e != NULL) {
        e->unk12 = 0x12C;
        e->unkF0 = D_00239CCC;
    }
}

/* Lays a surface mark (resource 6) on the floor at an actor's position, turned by a random quarter turn, unless the actor is below a type 0x81 surface.
   match: the angle function is declared with a u16 parameter, so the argument is masked at the call. */
void create_random_surface_mark(DrawObjFull *o) {
    Obj250L *e;

    if (test_actor_below_surface_type81_query_height_candidate(o) == 0) {
        if ((e = create_render_work_for_resolved_resource_candidate(6)) != NULL) {
            e->unk0 = 1;
            e->unk2 = 6;
            e->kind = 8;
            e->unk4 = 0xB;
            e->update = tick_surface_mark;
            e->draw = D_00341EB0;
            e->id = 6;
            e->unk23A = func_003426E0(e->id);
            e->unk30 = 0;
            e->unk1F4 = D_00363950;
            flmatInit(e->unk50.m[0]);
            flmatRotY33(&e->unk50, turn65536_units_to_radians_single_wrap((func_001ADEF0(1) & 0xFFFF) & 0xC000));
            flmatSetTrans(&e->unk50, o->unk38[0], o->unk38[1], o->unk38[2]);
            e->mtx = &e->unk50;
            e->flags = 0x18193;
        }
    }
}

/* A random number from 0 up to the table value (plus 1 excluded) the game difficulty gives for a room item whose id is 0x19E to 0x1A1, or 0 for any other item. */
s32 random_content_value_by_difficulty(s16 base, u8 index) {
    u16 id = D_003967D6[index][0];
    s16 *table;
    s32 range;

    if (id < 0x19E || id > 0x1A1) {
        return 0;
    }
    table = D_006E3850[D_0048C01A[0] & 3];
    if ((u32)(id - 0x19E) >= 4) {
        return 0;
    }
    range = table[base + (id - 0x19E) * 8] + 1;
    return func_001ADEF0(1) % range;
}

/* A model node that carries a height at 0x74. */
typedef struct {
    u8 pad0[0x74];
    f32 height;
} HeightNode;

/* The model's node pointers from 0x820. */
typedef struct {
    HeightNode *node[32];
} NodeTable;

/* Sets the height of two paired model nodes by mode (0 the table's first value, 1 the middle of its two values, 2 the second, 3 the first with the second model part shown); only when the actor's flag 0x54D is clear. */
void set_head_node_height_by_mode(DrawObjFull *o, u8 mode) {
    f32 *heights;
    NodeTable *model;

    if (o->unk54D == 0) {
        switch (o->unkB98) {
        case 0:
            heights = D_006D75A0;
            break;
        default:
            heights = D_006D75D0;
        }
        model = (NodeTable *)((u8 *)o->model + 0x820);
        switch (mode) {
        case 0:
            model->node[24]->height = heights[0];
            o->unkF4[1] = 0;
            break;
        case 1:
            model->node[24]->height = heights[2] + (heights[0] - heights[2]) / 2.0f;
            o->unkF4[1] = 0;
            break;
        case 2:
            model->node[24]->height = heights[2];
            o->unkF4[1] = 0;
            break;
        case 3:
            model->node[24]->height = heights[0];
            o->unkF4[1] = 1;
            break;
        }
        model->node[26]->height = model->node[24]->height;
    }
}

/* In room 0x18 at a point whose region is 0x43 or 0x44, creates effect 0x22 there and starts its children. */
void create_room24_effect22(const f32 *at) {
    Obj250L *e;
    void *table[2];
    void *def;
    void *parts;

    if (D_00306590.unk1A == 0x18 && (u32)(((func_005445D0(at) & 0xFFFF) >> 8) - 0x43) < 2) {
        if ((e = create_render_work_for_resolved_resource_candidate(0x22)) != NULL) {
            select_render_work_resource_variant_candidate(e, 0x22, 0);
            resolve_global_scene_track_header_and_relative_group_pointer((s32)e, table, (u16)e->unk206);
            def = table[0];
            parts = table[1];
            e->update = update_delayed_sampled_effect_with_restart_release_or_hold_completion_modes;
            e->kind = 0xC;
            e->draw = D_00343030;
            e->ofs[0] = at[0];
            e->ofs[1] = at[1];
            e->ofs[2] = at[2];
            e->mtx = NULL;
            e->flags = 0x1A393;
            initialize_render_work_child_matrix_records_candidate(e, def, parts, 0);
            e->unk1FF = 1;
        }
    }
}

/* Averages the model-space positions of up to two joints: each offset (3 floats) is turned by its joint's matrix and moved by its position; joints below 0 are skipped. Writes the sum (halved when both joints exist) to `out` and returns how many joints were used. */
s32 average_joint_points(DrawObjFull *o, s8 *joints, f32 (*offsets)[3], f32 *out) {
    f32 point[3];
    s32 used = 0;
    s32 i;

    out[2] = 0.0f;
    out[1] = 0.0f;
    out[0] = 0.0f;
    for (i = 0; i < 2; i++, joints++, offsets++) {
        if (*joints >= 0) {
            flvecApplyMat33(point, *offsets, (*(Mat44 **)((u8 *)o->model + (*joints << 2) + 0x820))->m[0]);
            func_3404F0(point, point, (*(Mat44 **)((u8 *)o->model + (*joints << 2) + 0x820))->m[3]);
            func_3404F0(out, out, point);
            used++;
        }
    }
    if (used == 2) {
        out[0] /= 2.0f;
        out[1] /= 2.0f;
        out[2] /= 2.0f;
    }
    return used;
}
