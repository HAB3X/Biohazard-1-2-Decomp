/* GAME.BIN: collision proxies and small list helpers. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"

/* File 2's names for the same functions and data. */
#ifdef VERSION_F2
#define D_00341EB0 func_00341EB0
#define select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390 select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30
#define D_00343030 func_00343030
#define configure_all_animation_tracks_from_category_motion_descriptor_candidate func_0057CC60
#endif

s32 func_00340940(Zone *z, s32 *xz, s32 n);
void dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(Zone *z);
ItemObj *ItemObj_New(s32 id, s32 a);
void ItemSlot_SetItem(ItemSlot *e, s16 id);
f32 query_floor_height_and_return_class_with_local_scratch_candidate(f32 *pos, u8 *kind, s32 want);
u16 func_001ADEF0(s32 n);
Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags, void *update);
void func_00542D00(Obj250L *e);
void clear_pose_work_active_and_render_flags_then_return_pool_record(void *w);
f32 flAbs(f32 v);
f32 flvecCalcDistance(const f32 *a, const f32 *b);
void flvecNormalize(f32 *v);
void flmatInit(f32 *m);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void add_rotated_local_velocity_to_pose_work_xyz(void *w);
void func_005B4600(DrawObjFull *o, s32 motion, f32 start);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void set_variant_e_action_and_initialize_transition_candidate(DrawObjFull *o, s32 action, s32 a);
Obj250L *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void set_render_work_and_children_three_float_parameter_override_candidate(Obj250L *p, f32 r, f32 g, f32 b);
void sample_parent_bound_effect_then_hold_fade_and_emit_type1e_parent_particles(Obj250L *e);
s8 find_nearest_room_point(DrawObjFull *o, f32 *point);
void update_actor_record_state_and_optional_type33_payload_candidate(DrawObjFull *o, s32 a, s32 b);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void admit_room_pair_policy_once_and_spawn_scene_matrix_text_work_candidate(s32 room, s32 point);
void switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(DrawObjFull *o, s32 motion, f32 start);
void save_actor_primary_state_replace_it_and_initialize_new_state_timer(DrawObjFull *o, s32 act, s32 step);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, s32 a, s32 b);
s16 S16_ClampAbs(s16 v, s16 lim);
s32 Thing_TakeCandidateTarget(DrawObjFull *o);
void choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(DrawObjFull *o);
void request_spatial_actor_sound_bank12(DrawObjFull *o, s32 a, s32 b);
void func_00554740(Obj250L *p, s32 k, s32 b, DrawObjFull *owner);
void set_three_model_instance_scale_fields(void *o, u16 id, f32 x, f32 y, f32 z);
Obj250L *create_render_work_for_resolved_resource_candidate(s16 id);
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(DrawObjFull *o, s32 bank, s32 slot, f32 start);
void activate_actor_animation_track_banks(DrawObjFull *o);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_00548520(s32 owner, void *w, s32 a, s32 b, s32 c);
void func_00620530(Obj250L *e);
s32 refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(DrawObjFull *o);
void choose_variant_f_random_primary_one_state_zero_to_two_candidate(DrawObjFull *o);
void choose_variant_f_target_action_or_turn_from_relationship_candidate(DrawObjFull *o);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(DrawObjFull *o, s32 motion, f32 start);
s32 refresh_related_target_and_resource_choice_then_return_either_success_candidate(DrawObjFull *o);
void choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(DrawObjFull *o);
void switch_secondary_actor_to_target_policy_or_substate_seven_candidate(DrawObjFull *o);
void switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(DrawObjFull *o, s32 motion, f32 start);
void func_00340210(s32 rx, s32 ry, s32 rz, Mat44 *m);
void build_variant_e_rotation_from_three_unsigned_turn_angles_candidate(s16 rx, s16 ry, s16 rz, Mat44 *m);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void func_3404F0(f32 *out, f32 *a, f32 *b);
void release_model_alt_status_gate(void *model);
void release_model_parts_keep_motion(void *m);
void release_auxiliary_actor_attachment_slot(u8 i);
void release_assets_by_key_range(s32 first, s32 n);
void func_00651040(void);
void func_005BB110(s32 mode, s32 a);
void reconcile_state2_roster(void);
void flCompact(void);
void update_effect_subrecords_candidate(Obj250L *p);
Shot *func_00551E30(s32 last);
void Shot_Update(Shot *s);
s32 reject_room_1b_or_nonvariant_two_room20(u8 a, u16 room);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(DrawObjFull *o, s16 motion, f32 start, f32 blend);
void build_render_work_matrix_from_short_angles_and_position_candidate(DrawObjFull *o);
s32 query_grid_b_first_list_with_triangle_segment_hit_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 a, s32 b, s32 *kind);
void select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(DrawObjFull *o, s32 motion, f32 start);
void set_actor_family_primary_substate_and_reinitialize_phase_timer(DrawObjFull *o, s32 a, s32 b);
void flmatCopy(f32 *dst, const f32 *src);
void select_linked_sequence_motion_with_signed_selector_and_zero_blend_arguments(DrawObjFull *o, s32 a);
void set_seven_sequence_part_visibility_bytes_from_mask_38(DrawObjFull *o);
void EvFlag_PutAsOurs(s32 id, s32 on);
void request_bank2_sound_remapped(f32 *pos, s32 a);
f32 set_room_gated_effect_visibility(Obj250L *e);
void advance_room_gated_effect_channels_and_countdown_by_two_candidate(Obj250L *e);
void rotate_vector_by_low16_turn_angle_about_y_candidate(f32 *v, s16 angle);
void insert_or_replace_bounded_position_record_by_byte_id_candidate(void *rec);

/* Finds the first live proxy zone (kind 0x83) of a given sub-kind and, if the point is not inside its polygon, sets who stepped in and runs the proxy's callback; stops at the first live match either way. */
void dispatch_first_proxy_outside_polygon(const f32 *point, void *who, u8 subKind) {
    s32 xz[2];
    Zone *z;

    xz[0] = point[0];
    xz[1] = point[2];
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind != 0x83) {
            z = z->next;
            continue;
        }
        if (*(u8 *)&z->unk44 != subKind) {
            z = z->next;
            continue;
        }
        if (z->on == 0) {
            z = z->next;
            continue;
        }
        if (func_00340940(z, xz, 4) == 0) {
            z->who = who;
            dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(z);
        }
        break;
    }
}

#pragma push
#pragma optimize_for_size off
/* Publishes the position of every room item in `room` that nobody holds and that has flag 1 set, as a class 5 map position, and returns how many it published.
   match: optimize_for_size off keeps the record's member addresses in saved registers. */
s8 collect_unowned_flagged_item_positions(s32 room) {
    ItemPosition rec;
    s8 count = 0;
    s32 i;
    ItemSlot *item = D_003967D0;

    for (i = 0; i < 0x100; i++, item++) {
        if (item->active != 0 && item->owner == 0 && (item->flags & 1) && (u8)item->unk1 == (u16)room) {
            rec.kind = 5;
            rec.slot = item->index;
            rec.room = (u8)item->unk1;
            rec.x = item->pos[0];
            rec.z = item->pos[2];
            insert_or_replace_bounded_position_record_by_byte_id_candidate(&rec);
            count++;
        }
    }
    return count;
}
#pragma pop

extern Options D_00306590;

/* Turns a room item of id 0x3201 into an unowned item of id 0x3200 in the actor's room at a point (2 units above it) and, if that room is the one on screen, creates its object there. */
void convert_item_3201_to_3200(DrawObjFull *o, s32 index, f32 *at) {
    ItemSlot *item = &D_003967D0[(u16)index];
    ItemObj *obj;

    if (item->unk6 == 0x3201) {
        ItemSlot_SetItem(item, 0x3200);
        item->owner = 0;
        item->flags |= 0x200000;
        item->flags &= ~0x800;
        item->unk1 = o->unk1E2;
        *(Vec3 *)item->pos = *(Vec3 *)at;
        item->pos[1] += 2.0f;
        item->unk16 = 0;
        item->unk14 = 0;
        item->place = 0;
        if (D_00306590.unk1C == (u8)item->unk1) {
            if ((obj = ItemObj_New(item->unk6, 1)) != NULL) {
                *(Vec3 *)obj->pos = *(Vec3 *)item->pos;
                obj->flags = item->flags;
                obj->index = item->index;
                item->obj = obj;
                query_floor_height_and_return_class_with_local_scratch_candidate(obj->pos, obj->unk241, 0xFF);
            }
        }
    }
}

/* The members of an effect that effect.h does not name. */
typedef struct {
    u8 pad0[0xE8];
    f32 height;
} BurstView;

/* Spawns three to six small effects (id 0xB9) at a point, each with a random start of 0 to 7 frames, hanging 5 units above the source's height and following the source. */
void spawn_effect_b9_burst(DrawObjFull *src, f32 *at) {
    Obj250L *e;
    s32 i;
    s32 count = (func_001ADEF0(1) & 3) + 3;

    for (i = 0; i < count; i++) {
        e = create_child_render_work_and_optional_parent_matrix_candidate(0, at, 0, 0xB9, 0, 0x1A193, func_00542D00);
        if (e != NULL) {
            e->kind = 0xB;
            e->unk4 = 0x80;
            e->unk5 = 3;
            e->unk1 = 0;
            ((BurstView *)e)->height = 5.0f + src->unk38[1];
            e->unkC = func_001ADEF0(1) & 7;
            e->target = src;
        }
    }
}

/* A pose work that rises: its height (pos y) grows by a speed that itself grows each frame. */
typedef struct {
    s8 active;
    s8 visible;
    u8 pad2[6];
    u8 state;           /* 0x08 */
    u8 pad9[3];
    s16 timer;          /* 0x0C */
    u8 padE[0x38 - 0xE];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0xC4 - 0x44];
    f32 speed;          /* 0xC4 */
    u8 padC8[0xD0 - 0xC8];
    f32 accel;          /* 0xD0 */
    u8 padD4[0x115 - 0xD4];
    u8 flags;           /* 0x115 */
    u8 pad116[0x13F - 0x116];
    u8 hold;            /* 0x13F */
} RisingWork;

extern f32 D_00239D50;
extern f32 D_00239D58;
extern u8 D_0023BF7C;

/* Lifts a pose work for a set time (3 frames' worth per unit of frame rate) by an accelerating rise, then releases it. */
void tick_rising_pose_work(RisingWork *w) {
    switch (w->state) {
    case 0:
        w->state++;
        w->visible = 1;
        w->speed = D_00239D50;
        w->accel = D_00239D58;
        w->timer = 0x3C / D_0023BF7C * 3;
    case 1:
        w->pos[1] += w->speed;
        w->speed += w->accel;
        if (w->hold != 0 || --w->timer <= 0) {
            w->state++;
            w->flags |= 1;
            clear_pose_work_active_and_render_flags_then_return_pool_record(w);
        }
        return;
    }
}

/* When the target is within step + slack of the start, writes the step vector toward it (the unit direction times step) and returns 1; otherwise returns 0. */
s32 step_toward_point(const f32 *from, const f32 *to, f32 *out, f32 step, f32 slack) {
    f32 dir[3];

    if (step + slack < flAbs(flvecCalcDistance(from, to))) {
        return 0;
    }
    dir[0] = to[0] - from[0];
    dir[1] = to[1] - from[1];
    dir[2] = to[2] - from[2];
    flvecNormalize(dir);
    out[0] = dir[0] * step;
    out[1] = dir[1] * step;
    out[2] = dir[2] * step;
    return 1;
}

/* A pose work that is thrown and falls: its velocity (x, y, z, one spare) and the acceleration added to the second and third each frame. */
typedef struct {
    s8 active;
    s8 visible;
    u8 pad2[3];
    u8 turn;            /* 0x05: quarter turns of its start heading */
    u8 pad6[2];
    u8 state;           /* 0x08 */
    u8 pad9[0x28 - 9];
    s32 owner;          /* 0x28 */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 heading;        /* 0x92 */
    u8 pad94[0xC0 - 0x94];
    f32 vel[4];         /* 0xC0 */
    f32 accel[2];       /* 0xD0 */
    u8 padD8[0x115 - 0xD8];
    u8 flags;           /* 0x115 */
    u8 pad116[0x170 - 0x116];
    f32 floor;          /* 0x170 */
} FallingWork;

extern f32 D_00239D74;
extern f32 D_00239D78;

/* Throws a pose work out turned by its own number of quarter turns and lets it fall with a growing speed until it reaches the floor, where it settles and is released. */
void tick_falling_pose_work(FallingWork *w) {
    Mat44 unused;
    u8 kind;

    flmatInit(unused.m[0]);
    switch (w->state) {
    case 0:
        w->state++;
        w->vel[0] = 0;
        w->vel[1] = 8.0f;
        w->vel[2] = -4.0f;
        w->vel[3] = 0;
        w->accel[0] = D_00239D74;
        w->accel[1] = D_00239D78;
        w->heading += (s16)(w->turn << 14);
        break;
    case 1:
        add_rotated_local_velocity_to_pose_work_xyz(w);
        w->vel[1] += w->accel[0];
        w->vel[2] += w->accel[1];
        w->floor = Coll_GetFloorHeight(w->pos, &kind, 0xFF);
        if (w->pos[1] <= w->floor) {
            w->state++;
            w->pos[1] = w->floor;
            w->flags |= 1;
            clear_pose_work_active_and_render_flags_then_return_pool_record(w);
        }
        break;
    }
}

/* A variant E actor's chain of three motions (0x11, 0x14, 0x17): each one starts the next when its animation ends, and the last one changes the actor's action to 4. */
void tick_variant_e_stand_sequence(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        func_005B4600(o, 0x11, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            func_005B4600(o, 0x14, 0.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            func_005B4600(o, 0x17, 0.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            set_variant_e_action_and_initialize_transition_candidate(o, 4, 0);
        }
        break;
    }
}

extern f32 D_00239D7C;

/* Puts three linked effects at 5 units above an actor: 0x74 turned a quarter turn from its heading and bound to the actor, and 0x72 and 0x73 unturned, numbered 0, 1 and 2, each with the same colour override. */
void spawn_linked_effects_72_73_74(DrawObjFull *o) {
    f32 at[3];
    Mat44 m;
    Obj250L *e;

    *(Vec3 *)at = *(Vec3 *)o->unk38;
    at[1] += 5.0f;
    flmatInit(m.m[0]);
    func_00340310(0x4000, o->unk92, 0, &m);
    e = create_child_render_work_and_optional_parent_matrix_candidate(&m, at, 0xFF, 0x74, 0, 0x1A193, sample_parent_bound_effect_then_hold_fade_and_emit_type1e_parent_particles);
    if (e != NULL) {
        e->unk4 = 0;
        e->target = o;
        set_render_work_and_children_three_float_parameter_override_candidate(e, D_00239D7C, 0.0f, 0.0f);
    }
    e = create_child_render_work_with_default_callback_tail_adapter_candidate(0, at, 0, 0x72, 0, 0x1A193);
    if (e != NULL) {
        e->unk4 = 1;
        set_render_work_and_children_three_float_parameter_override_candidate(e, D_00239D7C, 0.0f, 0.0f);
    }
    e = create_child_render_work_with_default_callback_tail_adapter_candidate(0, at, 0, 0x73, 0, 0x1A193);
    if (e != NULL) {
        e->unk4 = 2;
        set_render_work_and_children_three_float_parameter_override_candidate(e, D_00239D7C, 0.0f, 0.0f);
    }
}

/* The members of an actor that object.h does not name. */
typedef struct {
    u8 pad0[0xBA5];
    s8 unkBA5;
    u8 padBA6[0xC37 - 0xBA6];
    s8 unkC37;
    u8 padC38[0xC94 - 0xC38];
    u32 unkC94;
    u8 padC98[0xD0C - 0xC98];
    f32 roomPoint[3];
    u8 padD18[0xD2E - 0xD18];
    s16 unkD2E;
} RoomPointView;

/* An actor that arrives at the room point nearest to it, plays its motion and then leaves: step 0 starts motion 6, finds the nearest point and moves the actor there; step 1 waits for the motion, then records the leave and moves to state 5, and at frame 64 of the motion admits the room's text work. */
void tick_actor_enter_and_leave_room_point(DrawObjFull *o) {
    RoomPointView *v = (RoomPointView *)o;

    o->unk54A |= 5;
    v->unkBA5 = 1;
    o->unk31[1] = 0xFF;
    v->unkC94 |= 0x201;
    v->unkC37 = 0;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 6, 0.0f);
        o->act[3] = find_nearest_room_point(o, v->roomPoint);
        *(Vec3 *)o->unk38 = *(Vec3 *)v->roomPoint;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            v->unkD2E = 0;
            update_actor_record_state_and_optional_type33_payload_candidate(o, 0x23, 0x33);
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 5, 0);
        }
        if (animation_event_crosses_frame_candidate_00543460(o, 0, 64.0f, 1.0f) != 0) {
            admit_room_pair_policy_once_and_spawn_scene_matrix_text_work_candidate((s8)o->unk1E2, (s8)o->act[3]);
        }
        break;
    }
}

/* The members of an actor that object.h does not name. */
typedef struct {
    u8 pad0[0xB1E];
    u8 unkB1E;
    u8 unkB1F;
    u8 padB20[VER(0xBD8, 0xBF4) - 0xB20];
    s16 unkBD8;
    s16 padBDA;
    s16 unkBDC;
} TurnAttackView;

/* A secondary actor's attack turn: it starts motion 14 and turns toward its target by the clamped step while it plays; at the end it picks its next approach or wait, and when its hit moment (byte 0xB1E = 1) is reached and it has a target it plays its sound and goes to state 2 with step 2 or 3 by its mode. */
void tick_secondary_attack_turn_state(DrawObjFull *o) {
    TurnAttackView *v = (TurnAttackView *)o;

    if (o->unk24 != 0) {
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 0xE, 0.0f);
            v->unkB1E = 0;
            o->unkF4[0x21] &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x4C, 1);
            break;
        case 1:
            o->unk92 += S16_ClampAbs(v->unkBD8, v->unkBDC);
            if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
                o->unkF4[0x21] |= 1;
                choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(o);
                break;
            }
            if (v->unkB1E == 1 && Thing_TakeCandidateTarget(o) != 0) {
                request_spatial_actor_sound_bank12(o, 0xE, 0);
                if (v->unkB1F == 0) {
                    save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 2, 2);
                    break;
                }
                save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 2, 3);
            }
            break;
        }
    }
}

/* One character's model size record: its three scales from 4. */
typedef struct {
    u32 pad0;
    f32 scale[3];
    u8 pad10[0x4C - 0x10];
} ModelSizeRecord;

/* The step an effect takes toward its target size each frame, from 0xCC. */
typedef struct {
    u8 pad0[0xCC];
    f32 step[3];
} BurstStep;

extern ModelSizeRecord D_004BEEF0[];
extern f32 D_00239D14;
extern f32 D_00239D18;

/* Creates the three work objects of a model grow-in (0x70 and the helpers 0x6E and 0x6F) for an actor, sets the main one's size to the character's record and the step per frame toward it (over 120 frames), and applies the start scale to the model. */
void create_three_model_works(DrawObjFull *o, s32 arg) {
    Obj250L *main;
    Obj250L *helper;
    ModelSizeRecord *size;
    u16 id;

    if ((main = create_render_work_for_resolved_resource_candidate(0x70)) != NULL) {
        if ((helper = create_render_work_for_resolved_resource_candidate(0x6E)) != NULL) {
            func_00554740(helper, 1, arg, o);
        }
        if ((helper = create_render_work_for_resolved_resource_candidate(0x6F)) != NULL) {
            func_00554740(helper, 2, arg, o);
        }
        func_00554740(main, 0, arg, o);
        id = *(u16 *)((u8 *)o->model + 8);
        size = &D_004BEEF0[id];
        main->unkB4[0] = size->scale[0];
        main->unkB4[1] = size->scale[1];
        main->unkB4[2] = size->scale[2];
        ((BurstStep *)main)->step[0] = (size->scale[0] - D_00239D14) / 120.0f;
        ((BurstStep *)main)->step[1] = (size->scale[1] - D_00239D18) / 120.0f;
        ((BurstStep *)main)->step[2] = (size->scale[2] - D_00239D18) / 120.0f;
        set_three_model_instance_scale_fields(o, id, D_00239D14, D_00239D18, D_00239D18);
    }
}

/* The two variant numbers of an actor. */
typedef struct {
    u8 pad0[VER(0xCE6, 0xCFE)];
    u8 variantA;
    u8 variantB;
} VariantView;

extern s32 D_0023A7F4[];
extern DrawObjFull *D_0023BE58;

/* Sets up an actor spawned from another one (D_0023BE58): when its first byte is 0 it shows with the shared motion setup; otherwise it is hidden, turned to its own angles with the first angle set to -0x2000, given a random pair of variant numbers and the motion bank 1, and takes the parent's flags and byte values. */
void init_actor_variant_placement(DrawObjFull *o) {
    if (o->unk4[0] == 0) {
        o->act[0] = 1;
        o->visible = 1;
        o->unk1D8 = D_0023A7F4[0];
        initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(o, 0, 0, 0.0f);
        activate_actor_animation_track_banks(o);
    } else {
        func_00340310(o->unk90, o->unk92, o->unk94, (Mat44 *)o->unk50);
        o->act[0] = 3;
        o->visible = 0;
        o->unk90 = -0x2000;
        o->unk1D8 = D_0023A7F4[0];
        ((VariantView *)o)->variantA = func_001ADEF0(2) & 3;
        ((VariantView *)o)->variantB = func_001ADEF0(0) & 7;
        initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(o, 1, 0, 0.0f);
        activate_actor_animation_track_banks(o);
        o->unk554[0] = D_0023BE58->unk554[0];
        o->unk31[2] = D_0023BE58->unk31[2];
    }
    *((u8 *)&o->unkBA0 + 1) = *((u8 *)&D_0023BE58->unkBA0 + 1);
}

extern f32 D_00239D7C;

/* The second falling pose work: like the first but thrown more upward (4 and 8), and it tells its owner at the start. */
void tick_upward_falling_pose_work(FallingWork *w) {
    Mat44 unused;
    u8 kind;

    flmatInit(unused.m[0]);
    switch (w->state) {
    case 0:
        w->state++;
        w->vel[0] = 0;
        w->vel[1] = 4.0f;
        w->vel[2] = 8.0f;
        w->vel[3] = 0;
        w->accel[0] = D_00239D74;
        w->accel[1] = D_00239D7C;
        w->heading += (s16)(w->turn << 14);
        func_00548520(w->owner, w, 0, 0, 0);
        func_00548520(w->owner, w, 1, 0, 0);
        break;
    case 1:
        add_rotated_local_velocity_to_pose_work_xyz(w);
        w->vel[1] += w->accel[0];
        w->vel[2] += w->accel[1];
        w->floor = Coll_GetFloorHeight(w->pos, &kind, 0xFF);
        if (w->pos[1] <= w->floor) {
            w->state++;
            w->pos[1] = w->floor;
            w->flags |= 1;
            clear_pose_work_active_and_render_flags_then_return_pool_record(w);
        }
        break;
    }
}

extern f32 D_006D5890[][3];
extern f32 D_00239DB4;
extern f32 D_00239DB8;

/* The scroll speed of a room work effect. */
typedef struct {
    u8 pad0[0xC8];
    f32 scroll;
} ScrollView;

/* A room work effect that starts at a fixed position of the table (by its number) and scrolls along z; every 150 frames, if it has passed 0, it jumps back to the table's far value; it ends through the usual release. */
void scroll_room_work_effect(Obj250L *e) {
    switch (e->unk8[0]) {
    case 0:
        e->flags = 0x2C003;
        e->pos = *(Vec3 *)D_006D5890[e->unk4];
        ((ScrollView *)e)->scroll = D_00239DB4;
        e->unkB4[2] = 1.0f;
        e->unkB4[1] = 1.0f;
        e->unkB4[0] = 1.0f;
        e->unkC = 0x96;
        e->unk1 = 1;
        e->unk8[0]++;
    case 1:
        e->pos.z += ((ScrollView *)e)->scroll;
        if (--e->unkC <= 0) {
            e->unkC = 0x96;
            if (e->pos.z <= 0.0f) {
                e->pos.z = D_00239DB8;
            }
        }
        break;
    case 2:
        e->unk8[0]++;
        e->unk1 = 0;
        break;
    default:
    case 3:
        func_00620530(e);
        break;
    }
}

extern f32 D_006F4DC0[][3];

/* The turn step of an actor, in the halfword at 0x9A. */
typedef struct {
    u8 pad0[0x9A];
    s16 turnStep;
} TurnStepView;

/* A variant F actor turning on the spot: it starts the left or right turn motion (by byte 0xB) with a turn step of one frame-rate unit times 364 and turns each frame until the wait runs out; then it picks its next state, or, when its target changes, turns toward the target. */
void tick_variant_f_turn_wait(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->act[3] != 0) {
            ((TurnStepView *)o)->turnStep = D_0023BF7C * 0x16C;
            select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(o, 4, 0.0f);
        } else {
            ((TurnStepView *)o)->turnStep = D_0023BF7C * -0x16C;
            select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(o, 3, 0.0f);
        }
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        o->unk92 += ((TurnStepView *)o)->turnStep;
        if (--o->unkE < 0) {
            choose_variant_f_random_primary_one_state_zero_to_two_candidate(o);
        } else if (refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(o) != 0) {
            choose_variant_f_target_action_or_turn_from_relationship_candidate(o);
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[*((u8 *)&o->unkBA0 + 1)][0]);
        break;
    }
}

/* A secondary actor turning on the spot while idle: it starts the left or right turn motion (7 or 8, by byte 0xB) with a turn step of about 273 per frame-rate unit and turns each frame until its wait runs out; then it picks an idle substate, or switches to its target policy when the target choice changes. */
void tick_secondary_idle_turn_wait(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->act[3] != 0) {
            ((TurnStepView *)o)->turnStep = D_0023BF7C * 0x111;
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 8, 0.0f);
        } else {
            ((TurnStepView *)o)->turnStep = D_0023BF7C * -0x111;
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 7, 0.0f);
        }
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        o->unk92 += ((TurnStepView *)o)->turnStep;
        if (--o->unkE < 0) {
            choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(o);
        } else if (refresh_related_target_and_resource_choice_then_return_either_success_candidate(o) != 0) {
            switch_secondary_actor_to_target_policy_or_substate_seven_candidate(o);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Applies the pending deltas of a variant E actor: builds its matrix from its three angles (the turn-angle builder unless its first state byte is 2), moves the position by the local delta turned by the matrix plus the world delta, clears both deltas and writes the new position into the matrix. */
void apply_variant_e_deltas(DrawObjFull *o) {
    f32 moved[3];
    Mat44 *m = (Mat44 *)o->unk50;

    flmatInit(m->m[0]);
    if (o->act[0] == 2) {
        func_00340210(o->unk90, o->unk92, o->unk94, m);
    } else {
        build_variant_e_rotation_from_three_unsigned_turn_angles_candidate(o->unk90, o->unk92, o->unk94, m);
    }
    flvecApplyMat33(moved, o->unkD8, m->m[0]);
    o->unk38[0] += moved[0] + o->unkE4[0];
    o->unk38[1] += moved[1] + o->unkE4[1];
    o->unk38[2] += moved[2] + o->unkE4[2];
    o->unkD8[0] = o->unkD8[1] = o->unkD8[2] = 0;
    o->unkE4[0] = o->unkE4[1] = o->unkE4[2] = 0.0f;
    m->m[3][0] = o->unk38[0];
    m->m[3][1] = o->unk38[1];
    m->m[3][2] = o->unk38[2];
}

/* Traces a segment of `length` forward from a variant E actor's position, turned by its pitch and its heading plus yawOffset, against the room; when it hits, returns 1 with the surface normal in `normal` and the hit point in `hit`. */
s32 probe_variant_e_forward(DrawObjFull *o, f32 *normal, f32 *hit, s16 yawOffset, f32 length) {
    s32 kind;
    f32 point[3];
    f32 forward[3];
    f32 end[3];
    Mat44 m;
    s16 pitch = o->unk90;
    s16 yaw = o->unk92 + yawOffset;

    forward[2] = length;
    forward[1] = 0;
    forward[0] = 0;
    flmatInit(m.m[0]);
    func_00340210((s16)pitch, (s16)yaw, 0, &m);
    flvecApplyMat33(end, forward, m.m[0]);
    func_3404F0(end, end, o->unk38);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(o->unk38, end, point, forward, 0x20FFFF, 0, &kind) != 0) {
        *(Vec3 *)normal = *(Vec3 *)forward;
        *(Vec3 *)hit = *(Vec3 *)point;
        return 1;
    }
    return 0;
}

/* One slot of the model table at D_003B9490: the flag that says its model has parts loaded (at 0x80C). */
typedef struct {
    u8 pad0[0x80C];
    s32 loaded;
    u8 pad810[0x824 - 0x810];
} ModelSlot;

extern Npc D_003E8230[10];
extern ModelSlot D_003B9490[];

/* Releases the models of the ten NPCs (and the held model of those that hold one), then the assets of the 0x1600 range, and reloads the room's NPC range (4 normally, 1 when told so); finishes by updating the roster and compacting memory. */
void release_npc_models_and_reload_range(s32 keepOne) {
    Npc *npc = D_003E8230;
    s32 i;
    ModelSlot *slot;

    for (i = 0; i < 10; i++, npc++) {
        if (npc->model != 0) {
            release_model_alt_status_gate(npc->model);
        }
        if (npc->unk54D == 1) {
            if (npc->held != 0xFF && npc->active != 0) {
                slot = &D_003B9490[npc->held];
                if (slot->loaded != 0) {
                    release_model_parts_keep_motion((u8 *)slot + 4);
                    release_auxiliary_actor_attachment_slot(npc->held);
                }
            }
        }
    }
    release_assets_by_key_range(0x1600, 0x200);
    func_00651040();
    if (keepOne == 0) {
        func_005BB110(4, 2);
    } else {
        func_005BB110(1, 2);
    }
    reconcile_state2_roster();
    flCompact();
}

/* The fixed interaction pose a kind 1 zone holds: where an actor stands (x, y, z) and the angle it faces. */
typedef struct {
    u8 pad0[0x4C];
    f32 pos[3];         /* 0x4C */
    s32 angle;          /* 0x58 */
} PoseZone;

/* Looks up the last kind 1 zone with the given id and, when the actor is a player or enemy of the types that use fixed poses (kinds 1, 0x16, 0x29, 0x2B), copies the zone's position to `pos` and its facing (turned half a circle) to `angle`; returns 1 when the zone exists, 0 otherwise. */
s32 find_fixed_interaction_pose(s32 id, DrawObjFull *o, f32 *pos, s32 *angle) {
    Zone *z;
    Zone *found;

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    found = NULL;
    while (z != NULL) {
        if (z->kind != 1) {
            z = z->next;
            continue;
        }
        if (z->u.id != (u8)id) {
            z = z->next;
            continue;
        }
        found = z;
        z = z->next;
    }
    if (found == NULL) {
        return 0;
    }
    switch (o->type) {
    case 2:
        switch (o->kind) {
        case 1:
        case 0x16:
        case 0x29:
        case 0x2B:
#ifdef VERSION_F2
        case 0x2D:
#endif
            pos[0] = ((PoseZone *)found)->pos[0];
            pos[1] = ((PoseZone *)found)->pos[1];
            pos[2] = ((PoseZone *)found)->pos[2];
            *angle = (((PoseZone *)found)->angle - 0x8000) & 0xFFFF;
            break;
        }
        break;
    }
    return 1;
}

/* The motion fields of an effect with a local offset. */
typedef struct {
    u8 pad0[0x94];
    s16 angleZ;         /* 0x94 */
    u8 pad96[0xC0 - 0x96];
    f32 vel[3];         /* 0xC0 */
    f32 accel[3];       /* 0xCC */
    f32 local[3];       /* 0xD8: offset turned by the effect's own angle */
    u8 padE4[4];
    f32 floor;          /* 0xE8 */
    u8 padEC[0x234 - 0xEC];
    s32 angle;          /* 0x234 */
} LocalMotionView;

/* Moves an effect's local offset by its speed (which accelerates), places the effect at its position plus the offset turned by its own angle, and when it falls to the floor level puts it on it, turns it a quarter turn left or right at random and starts its 15-frame end. */
void integrate_local_effect_motion(Obj250L *e) {
    LocalMotionView *v = (LocalMotionView *)e;
    f32 turned[3];
    Mat44 m;

    flmatInit(m.m[0]);
    func_00340310(0, v->angle, 0, &m);
    flvecApplyMat33(turned, v->local, m.m[0]);
    e->ofs[0] = e->pos.x + turned[0];
    e->ofs[1] = e->pos.y + turned[1];
    e->ofs[2] = e->pos.z + turned[2];
    v->local[0] += v->vel[0];
    v->local[1] += v->vel[1];
    v->local[2] += v->vel[2];
    v->vel[0] += v->accel[0];
    v->vel[1] += v->accel[1];
    v->vel[2] += v->accel[2];
    if (e->ofs[1] <= v->floor) {
        e->ofs[1] = v->floor;
        v->angleZ = !(func_001ADEF0(1) & 1) ? 0xC000 : 0x4000;
        e->unk12 = 0xF;
        e->unk8[0] = 2;
    }
    update_effect_subrecords_candidate(e);
}

extern s8 D_006D56E8[][5];
extern s8 D_006D56E9[][5];
extern s8 D_006D56EA[][5];
extern s16 D_0023BDA4;
extern u8 D_00341EB0[];

/* Creates a shot of weapon `item` for an owner at a position, with the matrix it flies by and no end of life: its kind, one byte at 0x30 and the contact descriptor come from the weapon table. */
void create_pose_shot(DrawObjFull *owner, f32 *matrix, f32 *pos, s32 item) {
    Shot *s;

    if ((s = func_00551E30(1)) != NULL) {
        s->active = 1;
        s->type = 9;
        s->item = item;
        s->kind = D_006D56E8[(u8)item][0];
        s->unk30 = D_006D56E9[(u8)item][0];
        s->update = Shot_Update;
        s->draw = D_00341EB0;
        s->owner = owner;
        s->unk31 = 0x40 - D_0023BDA4;
        s->life = -1;
        *(Vec3 *)s->pos = *(Vec3 *)pos;
        s->mtx = *(Mat44 *)matrix;
        s->unkC4 = 0;
        s->unkC0 = 0;
        s->unkC8 = 0;
        attach_contact_descriptor_from_three_banks_to_owner_packet((DrawObjFull *)s, D_006D56EA[(u8)item][0], 2);
    }
}

/* Creates a shot of the given kind and weapon item for an owner, with the optional position and matrix to start from and a life in frames, and attaches its contact descriptor (item) with the given mode; returns the shot, or 0 when there is none free. */
Shot *create_shot(DrawObjFull *owner, s32 mode, s32 kind, s32 item, f32 *matrix, f32 *pos, s32 life) {
    Shot *s;

    if ((s = func_00551E30(1)) != NULL) {
        s->active = 1;
        s->type = 9;
        s->item = item;
        s->kind = kind;
        s->unk30 = 0xFF;
        s->update = Shot_Update;
        s->draw = D_00341EB0;
        s->owner = owner;
        s->unk31 = 0x40 - D_0023BDA4;
        s->life = life;
        if (pos != NULL) {
            *(Vec3 *)s->pos = *(Vec3 *)pos;
        }
        if (matrix != NULL) {
            s->mtx = *(Mat44 *)matrix;
        }
        attach_contact_descriptor_from_three_banks_to_owner_packet((DrawObjFull *)s, (u8)item, mode);
    }
    return s;
}

extern s8 D_006FC010[];
extern f32 *D_006FC040[];

/* Finds the point of the current room's point table that is nearest to an actor, within 10000 units, copies it to `out` and returns its number; returns -1 for a room that refuses or has no table, or when none is near enough. */
s8 find_nearest_room_point(DrawObjFull *o, f32 *out) {
    f32 dist;
    f32 nearest = 10000;
    s32 i;
    s32 best = -1;
    f32 *points;

    if ((s8)reject_room_1b_or_nonvariant_two_room20(*((u8 *)&o->unkBA8 + 1), o->unk1E2) != 0) {
        return -1;
    }
    points = D_006FC040[o->unk1E2];
    if (points == NULL) {
        return -1;
    }
    for (i = 0; i < D_006FC010[o->unk1E2]; i++) {
        dist = flvecCalcDistance(o->unk38, points + i * 3);
        if (dist < nearest) {
            nearest = dist;
            best = i;
        }
    }
    if (best >= 0) {
        *(Vec3 *)out = *(Vec3 *)(D_006FC040[o->unk1E2] + best * 3);
    }
    return best;
}

/* Picks the motion descriptor an actor restarts with: in its action 4 by the sub-action (0x2C, 0x2F or 0x32; any other by the flag at 0x188), otherwise 3 or 0 by the same flag; then switches the track banks on. */
void select_actor_resume_motion(DrawObjFull *o) {
    if (o->act[0] == 4) {
        switch (o->act[1]) {
        case 0:
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0x2C, 0.0f, 0.0f);
            break;
        case 3:
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0x2F, 0.0f, 0.0f);
            break;
        case 6:
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0x32, 0.0f, 0.0f);
            break;
        default:
            if (o->unk188 != 0) {
                configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0x32, 0.0f, 0.0f);
            } else {
                configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0x2C, 0.0f, 0.0f);
            }
            break;
        }
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->unk188 != 0) {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 3, 0.0f, 0.0f);
    } else {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0, 0.0f, 0.0f);
    }
    activate_actor_animation_track_banks(o);
}

/* The scattering pose work's fields beyond the object: spin, acceleration and scale. */
typedef struct {
    u8 pad0[0x98];
    s16 spin[3];        /* 0x98 */
    u8 pad9E[0xCC - 0x9E];
    f32 accel[3];       /* 0xCC */
    u8 padD8[0x214 - 0xD8];
    f32 scale;          /* 0x214 */
} ScatterStepView;

/* One step of a scattering pose work: turns it by its spin, moves it by its speed (which accelerates), shrinks its scale once its time is up and ends it when the scale is gone or its path hits the room. */
void tick_scattered_pose_work(DrawObjFull *o) {
    ScatterStepView *v = (ScatterStepView *)o;
    f32 hit[3];
    f32 normal[3];
    s32 kind;

    o->unk90 += v->spin[0];
    o->unk92 += v->spin[1];
    o->unk94 += v->spin[2];
    *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
    o->unk38[0] += o->unkC0[0];
    o->unk38[1] += o->unkC0[1];
    o->unk38[2] += o->unkC0[2];
    o->unkC0[0] += v->accel[0];
    o->unkC0[1] += v->accel[1];
    o->unkC0[2] += v->accel[2];
    if (--o->unkC < 0) {
        v->scale -= o->unkF0;
        if (v->scale < 0.0f) {
            v->scale = 0.0f;
            o->act[0] = 2;
            o->visible = 0;
        }
    }
    build_render_work_matrix_from_short_angles_and_position_candidate(o);
    if (query_grid_b_first_list_with_triangle_segment_hit_candidate(o->unk44, o->unk38, hit, normal, 0, 0, &kind) != 0) {
        o->act[0] = 2;
        o->visible = 0;
    }
}

/* A family actor turning toward a push (the signed amount at 0xBD8): it starts the side-step motion (7 to 10 by the flag at 0x188 and the push's sign) with a turn step of 163 or 182 per frame-rate unit, turns by the clamped step until its timer ends or the push is small, then returns to the primary state 1. */
void tick_family_side_step_turn(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->unk188 != 0) {
            if (((TurnAttackView *)o)->unkBD8 < 0) {
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 9, 0.0f);
            } else {
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 0xA, 0.0f);
            }
            ((TurnStepView *)o)->turnStep = D_0023BF7C * 0xB6;
        } else {
            if (((TurnAttackView *)o)->unkBD8 < 0) {
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 7, 0.0f);
            } else {
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 8, 0.0f);
            }
            ((TurnStepView *)o)->turnStep = D_0023BF7C * 0xA3;
        }
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (--o->unkE < 0 || (((TurnAttackView *)o)->unkBD8 < 0x800 && ((TurnAttackView *)o)->unkBD8 > -0x800)) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(o, 1, o->act[3]);
        } else {
            o->unk92 += S16_ClampAbs(((TurnAttackView *)o)->unkBD8, ((TurnStepView *)o)->turnStep);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

extern s32 D_006D5690[];
extern f32 D_00239D1C;
extern u8 D_00343030[];

/* The motion and look fields of a model-bound effect. */
typedef struct {
    u8 pad0[0x90];
    s16 angle[3];       /* 0x90 */
    u8 pad96[0xC0 - 0x96];
    f32 speed;          /* 0xC0 */
    u8 padC4[0xD8 - 0xC4];
    f32 local[3];       /* 0xD8 */
    u8 padE4[0xEC - 0xE4];
    f32 height;         /* 0xEC */
} ModelBoundView;

static inline s32 IdS32(s32 v) {
    return v;
}

/* Starts a model-bound effect on the actor it follows: visible, state 1, the matrix copied from one of the actor's model joints (by its number), a random lift of the first table value minus 0 to 5, scale 1, and the look by its kind (0x21 with a height of 10, or 1 for kinds 1 and 2).
   match: the joint table address goes through an identity inline so the index is added first. */
void init_model_bound_effect(Obj250L *e) {
    DrawObjFull *parent = e->target;
    ModelBoundView *v = (ModelBoundView *)e;
    f32 speed;

    e->unk1 = 1;
    e->unk8[0] = 1;
    e->unk8[2] = 0;
    e->unk8[3] = 0;
    if (e->unk32[0] == 0 || e->unk12 != -1) {
        speed = D_00239D1C;
        e->unkF0 = speed;
        v->speed = speed;
    }
    e->ofs[0] = 0;
    e->ofs[1] = 0;
    e->ofs[2] = 0;
    v->local[0] = 0;
    v->local[1] = D_006D5690[e->unk4] - func_001ADEF0(1) % 6;
    v->local[2] = 0;
    v->angle[2] = 0;
    v->angle[1] = 0;
    v->angle[0] = 0;
    e->unkB4[2] = 1.0f;
    e->unkB4[1] = 1.0f;
    e->unkB4[0] = 1.0f;
    flmatCopy(e->unk50.m[0], (*(Mat44 **)(IdS32((s32)parent->model) + (e->unk5 << 2) + 0x820))->m[0]);
    e->mtx = &e->unk50;
    if (e->unk4 == 1 || e->unk4 == 2) {
        e->unk23E = 1;
    } else {
        e->unk23E = 0x21;
        v->height = 10.0f;
    }
    e->unkC = 0xF;
    e->draw = D_00343030;
    e->owner = parent;
}

extern u8 D_0071A050[][0x60];
extern u32 D_0048AD90[];

/* A linked sequence actor that follows the actor it belongs to (o->unk24): while that one is in state 1 with step 0xD7 to 0xD9 it waits for the event bit 0x8000000 (then restarts itself with an 0x88-frame wait and 0x41-frame lead) or, at 0xD9, sets its parts, event flag 0x1C and a sound; otherwise it ends; after that it fades. */
void follow_linked_sequence_actor(DrawObjFull *o) {
    DrawObjFull *parent = (DrawObjFull *)o->unk24;

    if (o->act[2] == 0) {
        if (parent->act[0] == 1) {
            switch (parent->act[1]) {
            case 0xD8:
                tick_actor_animation_tracks_candidate(o, 1.0f);
            case 0xD7:
                if (D_0048AD90[0] & 0x8000000) {
                    o->act[1] = 1;
                    o->act[2] = 0;
                    o->unkE = 0x88;
                    *(s16 *)o->unk10 = 0x41;
                    select_linked_sequence_motion_with_signed_selector_and_zero_blend_arguments(o, 2);
                }
                break;
            case 0xD9:
                select_linked_sequence_motion_with_signed_selector_and_zero_blend_arguments(o, 1);
                set_seven_sequence_part_visibility_bytes_from_mask_38(o);
                EvFlag_PutAsOurs(0x1C, 1);
                request_bank2_sound_remapped(o->unk38, 0x67);
                D_0071A050[o->unkB98][0] = 1;
                o->act[2] = 1;
                break;
            default:
                o->act[0] = 3;
                break;
            }
        } else {
            o->act[0] = 3;
        }
    } else {
        tick_fade_linked_sequence(o);
    }
}

extern Vec3 D_006D81C8;

/* Builds a room-gated effect that sits on a joint of the actor it follows: the offset from the table (z -10 and the effect turned half a circle for kind 1) is turned by the actor's heading and added to the joint's position, with the height the room gating returns, then it counts down its channels. */
void init_room_gated_effect_matrix(Obj250L *e) {
    Vec3 offset = D_006D81C8;
    f32 height;
    DrawObjFull *parent;
    u8 *joints;

    height = set_room_gated_effect_visibility(e);
    if (e->unk5 == 1) {
        e->unk23E = 2;
        e->unk92 = -0x8000;
        offset.z = -10.0f;
    }
    parent = e->target;
    joints = (u8 *)parent->model + 0x820;
    flmatInit(e->unk50.m[0]);
    func_00340210(0, parent->unk92, 0, &e->unk50);
    rotate_vector_by_low16_turn_angle_about_y_candidate(&offset.x, parent->unk92);
    e->unk50.m[3][0] = offset.x + (*(Mat44 **)(joints + e->unk4 * 4))->m[3][0];
    e->unk50.m[3][1] = parent->unk38[1] + height;
    e->unk50.m[3][2] = offset.z + (*(Mat44 **)(joints + e->unk4 * 4))->m[3][2];
    e->mtx = &e->unk50;
    e->draw = D_00343030;
    advance_room_gated_effect_channels_and_countdown_by_two_candidate(e);
}
