/* GAME.BIN (File 1): more drafts that behave like the original but do not rebuild its bytes yet; each is guarded by NON_MATCHING and says how far off it is. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"

/* The members of an actor that object.h does not name yet: bytes at 0xBA3 and 0xC38. */
typedef struct {
    u8 pad0[0xBA3];
    u8 unkBA3;
    u8 padBA4[0xC38 - 0xBA4];
    u8 unkC38;
} ModeView;

/* The members of an enemy set record that enemy.h does not name yet: its position in the route ring. */
typedef struct {
    u8 pad0[0x40];
    s8 routeIndex;
} RouteView;

/* The previous, current and next room along a route. */
typedef struct {
    s8 prev;
    s8 cur;
    s8 next;
} RouteTriple;

/* The members of an actor that object.h does not name yet: the scale at 0xC40, the animation set at 0xBA1, the flags byte at 0x115 and the candidate-target byte at 0xB1E. */
typedef struct {
    u8 pad0[0x115];
    u8 unk115;
    u8 pad116[0x1E4 - 0x116];
    f32 unk1E4;
    u8 pad1E8[0xB1E - 0x1E8];
    u8 unkB1E;
    u8 padB1F[0xBA1 - 0xB1F];
    u8 animSet;
    u8 padBA2[0xC40 - 0xBA2];
    f32 scale;
} ScaledView;

/* The members of an actor's model that object.h does not name yet: the height bone and a bone matrix. */
typedef struct {
    u8 pad0[0x870];
    f32 *unk870;
    u8 pad874[0x890 - 0x874];
    Mat44 *unk890;
} ModelBones;

/* The members of an actor that object.h does not name yet: its height at 0x1E4 and 0x1E8, its link state at 0xB1E, the scale at 0xC40 and the link flag at 0xD32. */
typedef struct {
    u8 pad0[0x1E4];
    f32 unk1E4;
    f32 unk1E8;
    u8 pad1EC[0xB1E - 0x1EC];
    u8 unkB1E;
    u8 padB1F[0xC40 - 0xB1F];
    f32 scale;
    u8 padC44[0xD32 - 0xC44];
    s8 linked;
} LinkView;

/* The members of a model that object.h does not name yet: two bones and a bone matrix. */
typedef struct {
    u8 pad0[0x860];
    f32 *unk860;
    u8 pad864[0x870 - 0x864];
    f32 *unk870;
    u8 pad874[0x890 - 0x874];
    Mat44 *unk890;
} LinkModel;

/* A room slot's relocation descriptor: the kind of its entry and the spot it moves an actor to. */
typedef struct {
    u8 kind;
    u8 pad1;
    u16 yaw;
    s32 pos[3];
} RelocDescriptor;

/* The members of an actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0xBA5];
    s8 unkBA5;
    u8 padBA6[0xBB5 - 0xBA6];
    u8 roomSlot;
    u8 padBB6[0xC2B - 0xBB6];
    s8 unkC2B;
    u8 padC2C[2];
    s16 unkC2E;
    u8 padC30[0xD2E - 0xC30];
    u8 unkD2E;
    u8 unkD2F;
} RelocView;

/* The members of an actor that object.h does not name yet: two head-look values at 0xBD4 and 0xBD8. */
typedef struct {
    u8 pad0[0xBD4];
    f32 unkBD4;
    s16 unkBD8;
} RangeView;

/* The members of a leaping actor that object.h does not name yet: its velocity and gravity, its alignment mode, the drop height, the reference vector and its alignment quaternion, and the surface offset. */
typedef struct {
    u8 pad0[0xA8];
    f32 vel[3];
    u8 padB4[0xD0 - 0xB4];
    f32 gravity;
    u8 padD4[VER(0xBA3, 0xBBB) - 0xD4];
    s8 alignMode;
    u8 padBA4;
    s8 unkBA5;
    u8 padBA6[VER(0xC40, 0xC5C) - VER(0xBA6, 0xBBE)];
    f32 dropHeight;
    u8 padC44[VER(0xD00, 0xD18) - VER(0xC44, 0xC60)];
    f32 refVec[3];
    u8 padD0C[VER(0xD18, 0xD30) - VER(0xD0C, 0xD24)];
    f32 refQuat[4];
    u8 padD28[VER(0xD2C, 0xD44) - VER(0xD28, 0xD40)];
    f32 surfaceOfs;
} LeapView;

/* A custom actor's record: its id and the table indexes of its health, size and speed bands. */
typedef struct {
    u16 id;
    u8 pad2;
    u8 healthBand;
    u8 healthFraction;
    u8 flagByte;
    u8 speedBand;
    u8 pad7;
    f32 turnRate;
} CustomRecord;

/* A health band: the least and the most health an actor of the band can have. */
typedef struct {
    s16 lo;
    s16 hi;
} HealthBand;

/* Per actor id (0x14 bytes each): two bytes and two floats copied into the actor. */
typedef struct {
    u8 pad0[2];
    u8 byte2;
    u8 byte3;
    f32 size;
    f32 value;
    u8 padC[8];
} CustomIdRow;

/* The members of an actor that object.h does not name yet: bytes and floats at 0xAA8, 0xB99, 0xBBE, 0xBC0 and 0xBC4. */
typedef struct {
    u8 pad0[0xAA8];
    f32 unkAA8;
    u8 padAAC[0xB99 - 0xAAC];
    u8 unkB99;
    u8 unkB9A;
    u8 padB9B[0xBBE - 0xB9B];
    u8 unkBBE;
    u8 padBBF;
    f32 unkBC0;
    f32 unkBC4;
} CustomView;

/* The members of an actor that object.h does not name yet: its alignment mode, the state byte at 0xC27 and the look byte at 0xBE8. */
typedef struct {
    u8 pad0[0xBA3];
    u8 alignMode;
    u8 padBA4[0xBE8 - 0xBA4];
    u8 unkBE8;
    u8 padBE9[0xC27 - 0xBE9];
    u8 unkC27;
} PickView;

extern f32 D_00239D80;
extern f32 D_00239D14;
extern f32 D_00239D7C;
extern EnemySet D_0071A030[];
extern Obj250L *D_0023BDDC;
extern u16 D_23AAE8[4];
extern f32 D_006F4DC8[][3];
extern Vec3 D_006DBCD8;
extern f32 D_00239E18;
extern u8 D_0071A000[][0x60];
extern u8 D_386310[];
extern u8 D_0023BF7C;
extern f32 D_00239E80;
extern f32 D_00239E14;
extern f32 D_00239CF0;
extern CustomRecord D_00358F00[];
extern HealthBand D_006E6C10[];
extern f32 D_0023AE68[];
extern f32 D_006E6BD0[];
extern CustomIdRow D_006E2490[];
extern u32 D_006D9520[];
extern u8 D_006DA0B0[];
extern u8 D_006DA0BC[];
extern u8 D_006DA11C[];
extern u8 D_006DA29C[];
extern u8 D_006DA2A8[];
extern s16 D_006DA2C0[];
extern s16 D_006DA2C2[];
extern char D_0070ABD0[];
extern struct MenuList *D_0023BEA4;

void activate_actor_animation_track_banks(DrawObjFull *o);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, s32 a, s32 b);
void build_previous_current_next_route_node(EnemySet *rec, s8 *ring, s8 at, s8 *out);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s32 mode);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(DrawObjFull *o, s32 a);
void *create_callback_task(void *owner, void *fn);
f32 flAbs(f32 x);
void flmatGetTrans(f32 *out, const f32 *m);
void flmatScaleFactor33(Mat44 *m, f32 sx, f32 sy, f32 sz);
void flSetRenderState(int state, u32 value);
f32 flvecCalcLength(f32 *v);
void flvecNormalize(f32 *v);
void flvecRotY(f32 angle, f32 *v);
u16 func_001ADEF0(s32 n);
void func_001B43C0(char *s);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void func_003405D0(f32 *out, f32 *v, f32 scale);
s32 func_0034D570(void);
s32 func_005436F0(void *p);
void func_005D0370(void);
void func_005D1B20(void *s, s32 n, u32 color, s32 opaque);
u8 *func_005D1F70(s32 page, s32 line);
void func_005D2050(void);
void func_006290E0(DrawObjFull *o, s32 act, s32 step);
s32 get_first_room_owner(u16 room);
s16 get_oriented_heading(DrawObjFull *o);
s8 lookup_direct_or_recursive_route_neighbor_and_edge_candidate(s8 from, s8 to, s8 *next);
RelocDescriptor *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 slot);
s8 *lookup_record_route_sequence_for_type_bank_and_selector_candidate(EnemySet *rec);
f32 plFCVFcurveInterpolateHermite(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1);
void reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(DrawObjFull *o, f32 *v);
void refresh_actor_control_and_snapshot_current_substate_candidate(s32 index, s32 a);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(DrawObjFull *t, s32 motion, f32 start);
void request_bank2_sound_remapped(f32 *at, s32 id);
s32 resolve_interaction_pose_through_two_id_banks_candidate(u8 id, DrawObjFull *o, Vec3 *out, s32 *frame);
void select_actor_61c3e0_close_target_action_by_surface_and_vertical_gap_candidate(DrawObjFull *o);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(DrawObjFull *o);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(DrawObjFull *o, s32 range, s32 a, f32 far);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_draw_order_word78(s32 a);
void set_font_line_and_advance_size(s32 a);
void set_active_font_packed_rgba(u32 a);
s32 set_active_font_palette_index_word(s32 a);
void set_ballistic_timer(DrawObjFull *o, f32 height, f32 speed);
s32 sprintf(char *dst, const char *fmt, ...);
void task_copy_anchor_matrices_and_apply_motion_window_scale_for_f7_candidate(void *task);
s32 Thing_TakeCandidateTarget(DrawObjFull *o);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(DrawObjFull *t);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(DrawObjFull *t, s32 a, s32 b);

static inline void ScaleBone(Mat44 *m, f32 sx, f32 sy, f32 sz) {
    flmatScaleFactor33(m, sx, sy, sz);
}

static inline f32 MulF(f32 a, f32 b) {
    return a * b;
}

#ifdef NON_MATCHING   /* 19 words (the original leaves the delay slots of the health-band compares empty and keeps the chance as a 64-bit constant move); next: try a switch on the health band */
/* In the room we are in, a wounded actor sometimes starts its flinch action (0xD): the chance rises as its health ratio falls. Falls back to choosing a response to the target. */
void flinch_when_wounded(DrawObjFull *o) {
    ModeView *v = (ModeView *)o;
    f32 ratio;
    u16 chance;

    if (D_0048BF60.unk1D == get_first_room_owner(o->unk1E2)
        && v->unkC38 != 0 && v->unkBA3 == 0) {
        ratio = (f32)o->unk544 / (f32)o->unk546;
        if (ratio >= D_00239D80) {
            chance = 4;
        } else if (ratio >= D_00239D14) {
            chance = 8;
        } else {
            chance = 0x50;
            if (ratio >= D_00239D7C) {
                chance = 0x14;
            }
        }
        if ((func_001ADEF0(1) % 100) < chance) {
            func_006290E0(o, 1, 0xD);
            switch (o->unk520) {
            case 0x1F:
            case 0x1E:
                o->act[2] = 2;
                return;
            }
            return;
        }
    }
    select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
}
#endif

#ifdef NON_MATCHING   /* 10 words (the original reads the three route nodes straight from the stack, not through an element pointer); next: try separate byte locals whose address order matches */
/* Looks up the next route edge of the actor's record and, when it leaves the actor's own room, returns the edge, the pose frame and the position of its interaction pose. */
s32 resolve_next_route_edge_pose(DrawObjFull *o, s8 *edge, s16 *frame, Vec3 *pos) {
    EnemySet *rec = &D_0071A030[o->unkB98];
    s8 *ring;
    u8 next;
    RouteTriple nodes;
    s32 poseFrame;
    Vec3 poseAt;

    ring = lookup_record_route_sequence_for_type_bank_and_selector_candidate(rec);
    if (ring == 0) {
        return 0;
    }
    if (((RouteView *)rec)->routeIndex == 0xFF) {
        return 0;
    }
    build_previous_current_next_route_node(rec, ring, ((RouteView *)rec)->routeIndex, (s8 *)&nodes);
    if (nodes.cur != o->unk1E2) {
        return 0;
    }
    if (nodes.cur == nodes.next) {
        return 0;
    }
    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(nodes.next, nodes.cur, (s8 *)&next) < 0) {
        return 0;
    }
    if (resolve_interaction_pose_through_two_id_banks_candidate(next, o, &poseAt, &poseFrame) == 0) {
        return 0;
    }
    *edge = next;
    *frame = poseFrame;
    *pos = poseAt;
    return 1;
}
#endif

#ifdef NON_MATCHING   /* 21 words (the original fills the delay slot of the no-target test with the load of the finished state); next: try a goto from the loop */
/* Follows an actor of the effect's kind and, every 30 frames while the actor is below height -199, plays one of two sounds at its position; ends when no such actor exists. */
void emit_random_sound_below_height(Obj250L *e) {
    Obj250L *target;
    f32 at[3];

    switch (e->unk8[0]) {
    case 0:
        for (target = D_0023BDDC; target != NULL; target = target->next) {
            if (target->unk0 != 0 && target->unk30 == D_23AAE8[e->unk4]) {
                break;
            }
        }
        if (target == NULL) {
            e->unk8[0] = 2;
            return;
        }
        e->target = target;
        e->unkC = 0;
        e->unk8[0]++;
    case 1:
        target = e->target;
        flmatGetTrans(at, (f32 *)target->mtx);
        at[0] += target->pos.x;
        at[1] += target->pos.y;
        at[2] += target->pos.z;
        if (e->unkC == 0) {
            if (at[1] < -199.0f) {
                if (func_001ADEF0(1) & 1) {
                    request_bank2_sound_remapped(at, 0x2E);
                } else {
                    request_bank2_sound_remapped(at, 0x2F);
                }
                e->unkC = 0x1E;
                return;
            }
            return;
        }
        e->unkC--;
        return;
    case 2:
        func_005436F0(e);
        break;
    }
}
#endif

#ifdef NON_MATCHING   /* 35 words (the original keeps the element addresses of both vectors in saved registers); next: try pointer locals for the three components */
/* Moves a point from one position toward another along a smooth curve: elapsed over total time picks the fraction along the line between them. */
void interpolate_position_smooth(f32 *out, f32 *from, f32 *to, f32 elapsed, f32 total) {
    f32 delta[3];
    f32 progress;
    f32 dist;

    if (total == 0.0f) {
        progress = 1.0f;
    } else {
        progress = elapsed / total;
    }
    progress = plFCVFcurveInterpolateHermite(progress, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    delta[0] = to[0] - from[0];
    delta[1] = to[1] - from[1];
    delta[2] = to[2] - from[2];
    dist = progress * flAbs(flvecCalcLength(delta));
    flvecNormalize(delta);
    delta[0] *= dist;
    delta[1] *= dist;
    delta[2] *= dist;
    out[0] = from[0] + delta[0];
    out[1] = from[1] + delta[1];
    out[2] = from[2] + delta[2];
}
#endif

#ifdef NON_MATCHING   /* 25 words (the original keeps the constant 1.0 in the first float argument register); next: try the three scale arguments as locals */
/* A scaled action that follows the target: starts motion 0x1C with a scale from the target's height, ticks it, and scales the bone by a curve of the actor's height until the action ends or a new target is taken. */
void tick_scaled_height_action(DrawObjFull *o) {
    ScaledView *v = (ScaledView *)o;
    DrawObjFull *target = (DrawObjFull *)o->unk24;
    f32 factor;
    f32 height;
    Mat44 *bone;

    if (target == NULL) {
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0x1C, 0.0f);
        activate_actor_animation_track_banks(o);
        v->scale = (50.0f + (o->unk38[1] - 69.0f - ((ModelBones *)target->model)->unk870[0x34 / 4])) / 95.0f;
        v->unk115 &= 0xFE;
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 7, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, D_006F4DC8[v->animSet][0]) > 0) {
            v->unk115 |= 1;
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 1, 0xD);
            o->act[2] = 2;
        } else if (v->unkB1E == 1 && Thing_TakeCandidateTarget(o) != 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 2, 3);
        }
        if (v->scale != 1.0f) {
            bone = ((ModelBones *)o->model)->unk890 + 1;
            height = v->unk1E4;
            if (height <= 36.0f) {
                factor = 1.0f + (v->scale - 1.0f) / 36.0f * height;
            } else {
                factor = v->scale - (v->scale - 1.0f) / 36.0f * (height - 36.0f);
            }
            flmatScaleFactor33(bone, 1.0f, 1.0f, factor);
        }
        break;
    case 12:
    case 13:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(o);
        break;
    }
}
#endif

#ifdef NON_MATCHING   /* 14 words (one extra instruction in the scale step of the last phase); next: try the scale as a local read once */
/* A scaled action linked to the target: starts motion 0x1D beside the target, then ticks motions 0x1D and 0x1E while scaling the actor's bone to the gap between the two actors, until it hands over to action 1 or 3. */
void tick_linked_scaled_action(DrawObjFull *o) {
    DrawObjFull *target = (DrawObjFull *)o->unk24;
    Vec3 off = D_006DBCD8;
    void *task;

    if (target == NULL) {
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0x1D, 0.0f);
        activate_actor_animation_track_banks(o);
        o->unkE = 4;
        flvecRotY(D_00239E18 * (f32)(get_oriented_heading(o) & 0xFFFF) / 65536.0f, &off.x);
        o->unk38[0] = target->unk38[0] + off.x;
        o->unk38[2] = target->unk38[2] + off.z;
        ((LinkView *)o)->linked = 1;
        break;
    case 1:
        if (((LinkView *)o)->unkB1E == 4 || target->unk54F != 0xB0) {
            o->act[2]++;
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0x1E, 0.0f);
        } else if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            if (--o->unkE <= 0) {
                o->act[2]++;
                ((LinkView *)target)->unkB1E = 0x63;
                request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0x1E, 0.0f);
            }
        }
        if (((LinkView *)o)->unk1E4 == 18.0f) {
            task = create_callback_task(o, task_copy_anchor_matrices_and_apply_motion_window_scale_for_f7_candidate);
            if (task != NULL) {
                ((LinkView *)o)->linked = 0;
                ((u8 *)task)[3] = 0x24;
            }
        }
        ((LinkView *)o)->scale = (((LinkModel *)o->model)->unk860[0x34 / 4] - ((LinkModel *)target->model)->unk870[0x34 / 4]) / 50.0f / o->unkB4[1];
        flmatScaleFactor33(((LinkModel *)o->model)->unk890 + 1, 1.0f, 1.0f, ((LinkView *)o)->scale);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            if (o->unk544 > 0) {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 1, 0xD);
                o->act[2] = 2;
            } else {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 3, 4);
            }
        }
        if (((LinkView *)o)->unk1E4 == 10.0f) {
            ((LinkView *)o)->linked = 1;
        }
        flmatScaleFactor33(((LinkModel *)o->model)->unk890 + 1, 1.0f, 1.0f, (((LinkView *)o)->scale - ((LinkView *)o)->unk1E4 * ((((LinkView *)o)->scale - 1.0f) / ((LinkView *)o)->unk1E8)) / o->unkB4[2]);
        break;
    case 12:
        o->act[2] = 0;
        break;
    }
}
#endif

#ifdef NON_MATCHING   /* 39 words (the original keeps the state constant 1 in a2 and the switch value in a1); next: try the actor pointer copied into a saved register later */
/* Refills the actor's health and clears its owner, then moves it to the spot of its room slot's relocation descriptor and starts the state that descriptor asks for. */
void relocate_actor_to_room_slot(DrawObjFull *o) {
    RelocView *v = (RelocView *)o;
    RelocDescriptor *desc;
    s8 state;

    v->unkBA5 = 1;
    o->unkC82 = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        o->color[2] = 0xFF;
        o->color[1] = 0xFF;
        o->color[0] = 0xFF;
        o->color[3] = 0xFF;
        o->unk544 = o->unk546;
        v->unkC2E = 0;
        D_0071A000[o->unkB98][0x75] = 0;
        refresh_actor_control_and_snapshot_current_substate_candidate(o->unkB98, 1);
        v->unkD2F = 0;
        v->unkD2E = 0;
        break;
    case 1:
        if (D_386310[o->unkB98] == 0xFF) {
            desc = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(D_00306590.unk1C, D_00306590.unk1E, v->roomSlot);
            if (desc != NULL) {
                o->unk38[0] = desc->pos[0];
                o->unk38[1] = desc->pos[1];
                o->unk38[2] = desc->pos[2];
                o->unk92 = desc->yaw;
                switch (desc->kind) {
                case 2:
                    func_006290E0(o, 5, 7);
                    break;
                case 4:
                    func_006290E0(o, 5, 8);
                    break;
                default:
                    o->act[2]++;
                    break;
                }
                if (o->act[0] == 5) {
                    state = o->act[1] + 1;
                    v->unkC2B = state;
                    D_0071A000[o->unkB98][0x5A] = state;
                    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
                }
            } else {
                o->act[2]++;
            }
        }
        break;
    case 2:
        break;
    }
}
#endif

#ifdef NON_MATCHING   /* 4 words (the compare of the state at 0x520 compiles to sltiu into a different register than the original and the first compare chain differs); next: try a switch on the state with ranges merged into one case */
/* Picks the motion variant byte (act[3]) of the actor's current action and step: a random variant for most steps, or a variant from the head-look range for steps 9 and 2. */
void select_variant_for_step(DrawObjFull *o) {
    if (o->act[0] == 1) {
        switch (o->act[1]) {
        case 0:
            o->act[3] = func_001ADEF0(1) % 3;
            break;
        case 3:
            o->act[3] = func_001ADEF0(1) & 1;
            break;
        case 4:
            o->act[3] = func_001ADEF0(1) % 3;
            break;
        case 5:
            if ((u32)(o->unk520 - 3) < 2U || o->unk520 == 5) {
                o->act[3] = func_001ADEF0(1) % 3;
            }
            break;
        case 9:
            if (((RangeView *)o)->unkBD8 > 0) {
                o->act[3] = 1;
            } else {
                o->act[3] = 0;
            }
            break;
        }
    } else if (o->act[0] == 2) {
        if (o->act[1] == 1) {
            if (!(((RangeView *)o)->unkBD4 <= 300.0f)) {
                o->act[3] = 1;
            } else {
                o->act[3] = 0;
            }
        }
    } else if (o->act[0] == 3) {
        if (o->act[1] == 0) {
            if (o->unk520 >= 3 && o->unk520 < 6) {
                o->act[3] = (func_001ADEF0(1) & 1) + 2;
            } else {
                o->act[3] = func_001ADEF0(1) & 1;
            }
        } else if (o->act[0] == 4 && o->act[1] == 3) {
            o->act[3] = func_001ADEF0(1) & 7;
        }
    }
}
#endif

#ifdef NON_MATCHING   /* 29 words (the original loads the float constant 5.0 before the actor step byte); next: try the launch speed as a local read before the step increment */
/* A leap onto a surface: plays the start motion, launches the actor along its reference vector once it has risen enough, bends the reference vector down while it flies, then plays the landing motion with a ballistic timer and falls to the surface. */
void tick_surface_leap(DrawObjFull *o) {
    LeapView *v = (LeapView *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0x24, 0.0f);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (!(o->unk1E4 < 8.0f)) {
            o->act[2]++;
            o->unkC = 0x10 / D_0023BF7C;
            func_003405D0(v->vel, v->refVec, 5.0f * (f32)(u32)D_0023BF7C);
            v->vel[1] = 0.0f;
            v->gravity = (f32)(u32)D_0023BF7C;
        }
        break;
    case 2:
        v->vel[1] -= v->gravity;
        func_003404F0(o->unk38, o->unk38, v->vel);
        if (--o->unkC > 0) {
            v->refVec[1] -= D_00239CF0;
            flvecNormalize(v->refVec);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(v->refQuat, v->refVec, 1);
        } else if (o->unkC == 0) {
            v->vel[2] = 0;
            v->vel[0] = 0;
            v->refVec[1] = -2.0f;
            flvecNormalize(v->refVec);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(v->refQuat, v->refVec, 1);
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            v->unkBA5 = 1;
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0x25, 0.0f);
            activate_actor_animation_track_banks(o);
            v->dropHeight = o->unk38[1] - (D_00239E80 + v->surfaceOfs);
            if (v->dropHeight == 0.0f) {
                v->dropHeight = D_00239E14;
            }
            v->alignMode = 0;
            reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(o, v->refVec);
            set_ballistic_timer(o, v->dropHeight, -10.0f);
        }
        break;
    case 3:
        v->unkBA5 = 1;
        v->vel[1] -= v->gravity;
        o->unk38[1] += v->vel[1];
        if (--o->unkE < 0 || o->unk38[1] <= D_00239E80 + v->surfaceOfs) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 4, 0);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}
#endif

#ifdef NON_MATCHING   /* 78 words (the original keeps five saved registers for the record walk and the table rows); next: try the table rows as pointers advanced with the record */
/* Gives an NPC with a custom id its health, modifiers, size and speeds from the record of its id: the health is drawn at random from the record's band. */
void initialize_custom_actor(DrawObjFull *o) {
    CustomView *v = (CustomView *)o;
    CustomRecord *rec = D_00358F00;
    s32 id;
    s32 hi;
    s32 lo;
    CustomIdRow *row;
    f32 size;

    if (o->unkBB4 != 0) {
        id = o->unkBB4 - 1;
        while (rec->id != 0x3E7 && rec->id != id) {
            rec++;
        }
        lo = D_006E6C10[rec->healthBand & 7].lo;
        hi = D_006E6C10[rec->healthBand & 7].hi;
        row = &D_006E2490[id];
        o->unk546 = lo + func_001ADEF0(0) % (hi - lo + 1);
        o->unk544 = (f32)o->unk546 * D_0023AE68[rec->healthFraction & 7];
        v->unkBBE = rec->flagByte;
        v->unkBC0 = D_006E6BD0[rec->speedBand & 7];
        v->unkBC4 = rec->turnRate;
        v->unkB99 = row->byte2;
        v->unkB9A = row->byte3;
        v->unkAA8 = row->value;
        size = row->size;
        o->unkB4[2] = size;
        o->unkB4[1] = size;
        o->unkB4[0] = size;
    }
}
#endif

#ifdef NON_MATCHING   /* 8 words (the original gives the saved registers in another order to the item name, the end index and the cursor coordinates); next: try the coordinates and name as loop-scoped locals in other orders */
/* Draws a paged list: its panels, a heading with a counter, then up to eight item names from the first shown item, each at the next position of the layout table. */
void draw_item_list(void) {
    char text[64];
    s32 item;
    s32 i;
    s32 x;
    u8 *name;
    s32 end;
    s32 y;
    s16 *pos;
    s32 page;

    func_005D0370();
    func_005D1B20(D_006DA0B0, 1, 0xFFB712FF, 0);
    func_005D1B20(D_006DA0BC, 8, 0xFF2006C0, 0);
    func_005D1B20(D_006DA11C, 0x20, -1, 0);
    if (D_0023BEA4->first > 0) {
        func_005D1B20(D_006DA29C, 1, -1, 0);
    }
    if (D_0023BEA4->first + 8 < D_0023BEA4->count) {
        func_005D1B20(D_006DA2A8, 1, -1, 0);
    }
    func_005D2050();
    set_active_font_draw_order_word78(-2);
    set_active_font_palette_index_word(0);
    set_font_line_and_advance_size(0x14);
    set_active_font_packed_rgba(D_006D9520[0]);
    pos = D_006DA2C0;
    sprintf(text, D_0070ABD0, func_0034D570() & 0xFF);
    set_active_font_cursor_xy(D_006DA2C0[0], D_006DA2C2[0]);
    pos += 2;
    func_001B43C0(text);
    set_font_line_and_advance_size(0x12);
    i = D_0023BEA4->first;
    page = D_0023BEA4->page;
    end = i + 8;
    while (i < end) {
        item = D_0023BEA4->items[i];
        if (item == -1) {
            break;
        }
        x = pos[0];
        y = pos[1];
        pos += 2;
        name = func_005D1F70(page, item);
        set_active_font_cursor_xy(x, y);
        func_001B43C0((char *)name);
        i++;
    }
    flSetRenderState(0x6C, 1);
}
#endif

#ifdef NON_MATCHING   /* 4 words (the original hoists the float constant load into the delay slot of the alignment branch and keeps no second load in the arm); next: try the range and constant set before the branch */
/* Picks the actor's next action step from how it should respond to its target: an idle or approach step by the response code, a random close-range step, or the close-target selection. Returns the response code, -1 when it keeps step 8, or 0 with no target. */
s32 pick_response_action(DrawObjFull *o) {
    PickView *v = (PickView *)o;
    s32 code;
    u8 step;
    s32 r;
    s32 range;
    f32 far;

    if (o->unk24 == 0) {
        return 0;
    }
    if (v->alignMode == 2) {
        far = 300.0f;
        range = 0x10000;
    } else {
        far = 600.0f;
        range = 0x2AA8;
    }
    code = (s8)select_interaction_response_code_from_actor_policy_and_contact_candidate(o, range, 0x10, far);
    switch (code) {
    default:
        o->act[0] = 1;
        if (v->unkC27 == 6 && v->alignMode != 2) {
            step = 0x10;
        } else {
            step = 0xD;
            if (v->unkC27 == 4) {
                step = 8;
                if (o->act[1] == 8) {
                    return -1;
                }
            }
        }
        o->act[1] = step;
        break;
    case 1:
        o->act[0] = 1;
        o->act[1] = (func_001ADEF0(1) & 1) + 5;
        break;
    case 2:
        o->act[0] = 1;
        o->act[1] = (func_001ADEF0(1) & 1) + 9;
        break;
    case 3:
        r = func_001ADEF0(1) & 0xF;
        if (r < 4) {
            o->act[0] = 1;
            o->act[1] = 0xC;
        } else if (r < 6) {
            o->act[0] = 1;
            step = 0xC;
            if (v->alignMode == 2) {
                step = 0xE;
            }
            o->act[1] = step;
        } else if (r < 8 && v->unkBE8 != 2) {
            select_actor_61c3e0_close_target_action_by_surface_and_vertical_gap_candidate(o);
        } else {
            o->act[0] = 1;
            o->act[1] = 0xD;
        }
        break;
    case 4:
        select_actor_61c3e0_close_target_action_by_surface_and_vertical_gap_candidate(o);
        break;
    }
    o->act[2] = 0;
    o->act[3] = 0;
    return code;
}
#endif
