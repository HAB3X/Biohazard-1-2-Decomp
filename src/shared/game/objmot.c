/* GAME.BIN: starting a motion on one layer of a character (players, NPCs, enemies alike). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "gamedecl.h"

/* A character's motion layer (0x20 bytes from 0x1E4). */
typedef struct {
    f32 start;          /* 0x00: the frame it started on */
    f32 unk4;           /* 0x04: the motion's length */
    f32 unk8;           /* 0x08 */
    s8 unkC;            /* 0x0C */
    s8 flags;           /* 0x0D: 0x8 blending in, 0x10 (the blend time was negative) */
    s16 motion;         /* 0x0E */
    f32 blendStep;      /* 0x10 */
    f32 blendPos;       /* 0x14: 0 to 1 */
    u16 blendFrames;    /* 0x18 */
    u8 unk1A[6];
} ObjLayer;

/* A loaded motion set: the motion ids per (motion, layer). */
typedef struct {
    u8 first;           /* 0x0: its first layer */
    u8 nlayers;         /* 0x1 */
    u8 kind;            /* 0x2: 0 and 2 by frame/100 and frame%100; 1 through an index */
    u8 pad3;
    u16 ids[1];         /* 0x4 */
} MotionSet;

typedef struct {
    f32 x, y, z;
} Vec3f;

/* The model's root bone: 0x70 its motion this frame. */
typedef struct {
    u8 unk0[0x70];
    Vec3f delta;        /* 0x70 */
} AnimRoot;

/* What a character's model animates with: the animation and its root bone. */
typedef struct {
    void *anim;
    AnimRoot *root;     /* 0x4 */
} ObjAnim;

/* The root positions (0x4E4, 0x4F0, 0x4FC, 0x508). */
#define R(o) ((f32 *)(o)->unk4E4)

/* A motion layer's play state (0x20 bytes from 0x1E4). */
typedef struct {
    f32 frame;          /* 0x00 */
    f32 end;            /* 0x04 */
    f32 loopStart;      /* 0x08 */
    s8 loop;            /* 0x0C */
    s8 flags;           /* 0x0D: 0x10 held */
    u8 unkE[0x20 - 0xE];
} MotLayer;

/* (weapon flags, D_006E5940: 0x20 ...) */
typedef struct {
    u32 flags;
    u8 unk4[0x40];
} MotWeapon;

extern MotWeapon D_006E5940[];

void flCalcTransVelocity(f32 from, f32 to, f32 *out, AnimRoot *root);
void flSetMotionEx(void *anim, s32 id, u16 layer);
void sample_whole_node_tree_tail_adapter(void *anim, f32 frame);
void func_00192BD0(void *anim, f32 frame, u16 layer); /* frame before layer: the order the original's call sites evaluate them in */
void copy_track_specific_model_node_transforms_to_secondary_bank_candidate(DrawObjFull *o, u16 layer);
void consume_model_root_translation_delta(DrawObjFull *o, ObjAnim *a);
u8 blend_actor_animation_track(DrawObjFull *o, u16 layer);
void *memset(void *p, s32 c, u32 n);
s32 configure_actor_animation_track_candidate(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);
void flBlendMotionEx(void *anim, void *other, u16 layer, f32 w, f32 inv);
void MotionEvents_005661C0(DrawObjFull *o, f32 speed);
void MotionEvents_0056A440(DrawObjFull *o, f32 speed);
void MotionEvents_005BB880(DrawObjFull *o, f32 speed);
void dispatch_ce_three_motion_indexed_surface(DrawObjFull *o, f32 speed);
void dispatch_ce_four_motion_indexed_surface(DrawObjFull *o, f32 speed);
void dispatch_ce_five_motion_events(DrawObjFull *o, f32 speed);
void dispatch_ce_six_primary(DrawObjFull *o, f32 speed);
void emit_motion212_specific_frame_events_set(DrawObjFull *o, f32 speed);
void dispatch_ce_eight_motion_surface(DrawObjFull *o, f32 speed);
void dispatch_ce_nine_motion_indexed_surface(DrawObjFull *o, f32 speed);
void MotionEvents_00570310(DrawObjFull *o, f32 speed);
void dispatch_extended_actor_ce_effect_sparse_types_to_fifteen_handlers(DrawObjFull *o, f32 speed);
void dispatch_twenty_three_active_entity_category_callbacks_candidate(DrawObjFull *o, f32 speed);
void lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate(DrawObjFull *o, s32 m, s32 x);

/* Item motions' timed events (sounds and effects at frames), by the motion (unk212) and the
   second motion (unk1F2). */
void MotEvent_Footstep(s32 frame, DrawObjFull *o, s32 se, f32 speed);

void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void emit_actor_1b8c70_event_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 unused, s32 se, f32 speed);
void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Footstep0(s32 frame, DrawObjFull *o, s32 a, f32 speed);
void create_actor_effect_callback_after_resource_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 unused, f32 speed);
void emit_alternate_actor_audio_range_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void emit_model_node_audio_selector_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed);
void emit_position_audio_event_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed);
void dispatch_actor_6b4420_control_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, s32 unused, f32 speed);
void dispatch_additional_bank_one_motion_audio_and_effect_schedules_candidate(DrawObjFull *o, f32 speed);

/* Starts motion (in ms) on layer of o from frame start, blending over blend frames. 1 when
   there's no such motion (layer 2's is then cleared).
   match: the layer's address and the index-table read (the 0x7D0 entries behind ids) are written as byte-address sums so the
   operands join in the original's order; the type test is a switch. */
s32 configure_actor_animation_track_candidate(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend) {
    ObjLayer *l = (ObjLayer *)((s32)o + ((u32)layer << 5) + 0x1E4);
    ObjAnim *a = *(ObjAnim **)o->model;
    f32 speed;
    f32 scale;
    u32 id;

    if (motion & 0x4000) {
        return 1;
    }
    if (motion >= 2000) {
        return 1;
    }
    switch (ms->kind) {
    case 0:
    case 2:
        id = ms->ids[(layer - ms->first) + (motion / 100 * 200 + motion % 100 * ms->nlayers)];
        break;
    case 1:
#ifdef VERSION_F2
        id = ms->ids[(*(u16 *)((u8 *)ms + 0xFA4 + (motion & 0x7FFF) * 2) & 0x7FFF) + layer];
#else
        id = ms->ids[*(u16 *)((u8 *)ms + 0xFA4 + (motion & 0x7FFF) * 2) + layer];
#endif
        if (id == 0 && layer == 2) {
            find_and_clear_animation_track_links(a->anim, layer);
            memset(l, 0, sizeof(ObjLayer));
            return 1;
        }
        break;
    }
    if (id == 0) {
        return 1;
    }
    l->motion = motion;
    l->start = start;
    if (D_00306590.unkC) {
        speed = 2.0f;
    } else {
        speed = 1.0f;
    }
    blend /= speed;
    l->blendFrames = blend;
    l->flags &= ~8;
    l->flags &= ~0x10;
    if (blend != 0.0f) {
        if (blend < 0.0f) {
            l->flags |= 0x10;
            blend = flAbs(blend);
            l->blendFrames = blend;
        }
        l->flags |= 8;
        l->blendStep = 1.0f / (1.0f + blend);
        l->blendPos = 0.0f;
        copy_track_specific_model_node_transforms_to_secondary_bank_candidate(o, layer);
        if (layer == 0) {
            *(Vec3f *)&R(o)[6] = *(Vec3f *)&R(o)[0];
        }
    }
    id = (u16)id;
    flSetMotionEx(a->anim, id, layer);
    func_00192BD0(a->anim, start, layer);
    if (layer == 0) {
        if (start < speed) {
            R(o)[9] = 0.0f;
            R(o)[10] = 0.0f;
            R(o)[11] = 0.0f;
            consume_model_root_translation_delta(o, a);
        } else {
            switch (o->type) {
            case 0:
            case 1:
                scale = o->unkBA8;
                break;
            default:
                scale = 1.0f;
            }
            flCalcTransVelocity(start - speed * scale, start, R(o), a->root);
            *(Vec3f *)&R(o)[9] = a->root->delta;
            a->root->delta.x = 0.0f;
            a->root->delta.y = 0.0f;
            a->root->delta.z = 0.0f;
        }
        *(Vec3f *)&R(o)[3] = *(Vec3f *)&R(o)[0];
    }
    blend_actor_animation_track(o, layer);
    l->unk4 = flGetMotionSetTime(id);
    l->unkC = flGetMotionSetLoopInfo(id, &l->unk8);
    if (l->unk8 < 0.0f) {
        l->unk8 = 0.0f;
    }
    if ((s32)l->unk4 % 2 != 0) {
        l->unk4 -= 1.0f;
    }
#ifndef VERSION_F2
    if (l->unkC % 2 != 0) {
        l->unkC -= 1.0f;
    }
#endif
    return 0;
}

/* Mixes layer's motion into o's other motion by w (and inv), when it has one. */
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, u16 layer, f32 w, f32 inv) {
    void **m = (void **)o->model;

    if (*(void **)m[1] != NULL) {
        flBlendMotionEx(((ObjAnim *)m[0])->anim, *(void **)m[1], layer, w, inv);
    }
}

/* Advances layer's blend: mixes the motion in (and, on layer 0, the root position). Returns the
   blend frames left (0 when not blending). */
#ifdef NON_MATCHING   /* where the layer pointer is formed; the else branch's multiply order */
u8 blend_actor_animation_track(DrawObjFull *o, u16 layer) {
    ObjLayer *l;
    void **m;
    f32 w;
    f32 inv;

    if (!(((ObjLayer *)&o->unk1E4)[layer].flags & 8)) {
        return 0;
    }
    m = (void **)o->model;
    if (((ObjLayer *)&o->unk1E4)[layer].blendFrames == 0) {
        return 0;
    }
    l = &((ObjLayer *)&o->unk1E4)[layer];
    l->blendPos += l->blendStep;
    w = plFCVFcurveInterpolateHermite(l->blendPos, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    inv = 1.0 - w;
    if (*(void **)m[1] != NULL) {
        flBlendMotionEx(((ObjAnim *)m[0])->anim, *(void **)m[1], layer, w, inv);
    }
    if (!(l->flags & 2) && layer == 0) {
        if (l->flags & 0x10) {
            R(o)[0] = R(o)[3] * l->blendPos + R(o)[6] * (1.0f - l->blendPos);
            R(o)[1] = R(o)[4] * l->blendPos + R(o)[7] * (1.0f - l->blendPos);
            R(o)[2] = R(o)[5] * l->blendPos + R(o)[8] * (1.0f - l->blendPos);
        } else {
            R(o)[0] = R(o)[6] * (1.0f - l->blendPos) + R(o)[0] * l->blendPos;
            R(o)[1] = R(o)[7] * (1.0f - l->blendPos) + R(o)[1] * l->blendPos;
            R(o)[2] = R(o)[8] * (1.0f - l->blendPos) + R(o)[2] * l->blendPos;
        }
    }
    l->blendFrames--;
    if (l->blendFrames == 0) {
        l->flags &= ~8;
        l->flags &= ~0x10;
        l->flags &= ~2;
    }
    return l->blendFrames;
}
#endif

/* Takes the root's motion since the last frame (from where it was, 0x508) into o's 0x4E4, and
   clears it. */
void consume_model_root_translation_delta(DrawObjFull *o, ObjAnim *a) {
    R(o)[0] = a->root->delta.x - R(o)[9];
    R(o)[1] = a->root->delta.y - R(o)[10];
    R(o)[2] = a->root->delta.z - R(o)[11];
    *(Vec3f *)&R(o)[9] = a->root->delta;
    a->root->delta.x = 0.0f;
    a->root->delta.y = 0.0f;
    a->root->delta.z = 0.0f;
}

/* Builds the rotation r (x, y, z) into o's model part k's matrix (+0x40). */
void compose_actor_model_node_basis_from_signed16_angle_triple_candidate(DrawObjFull *o, u8 k, s16 *r) {
    u8 *m = FIELD(o, u8 *, 0x34);

    func_00340210(r[0], r[1], r[2], (f32 *)(((u8 **)(m + 0x820))[k] + 0x40));
}

/* Clears the start-over mark of every motion layer of o (both copies, 0x1F0 and 0x370). */
void clear_active_byte_zero_for_both_actor_animation_track_banks(DrawObjFull *o) {
    u32 i;

    for (i = 0; i < (u8)o->unk524; i++) {
        ((u8 *)o)[0x1F0 + i * 0x20] = 0;
        ((u8 *)o)[0x370 + i * 0x20] = 0;
    }
}

/* Marks every motion layer of o (both copies, 0x1F0 and 0x370) to start over. */
void activate_actor_animation_track_banks(DrawObjFull *o) {
    u32 i;

    for (i = 0; i < (u8)o->unk524; i++) {
        ((u8 *)o)[0x1F0 + i * 0x20] = 1;
        ((u8 *)o)[0x370 + i * 0x20] = 1;
    }
}

/* Sets bits 1 and 7 of the first motion layer's flags (0x1F1). */
void or_primary_animation_track_flags_82(DrawObjFull *o) {
    ((s8 *)o)[0x1F1] |= 0x82;
}

/* A character's own step for its current motion's set (another character's: dispatch_extended_actor_ce_effect_sparse_types_to_fifteen_handlers). */
void dispatch_actor_ce_effect(DrawObjFull *o, f32 speed) {
    switch (o->unkCE0) {
    case 0:
        break;
    case 0xFF:
        dispatch_extended_actor_ce_effect_sparse_types_to_fifteen_handlers(o, speed);
        return;
    }
    switch (o->unkCE1) {
    case 0:
        MotionEvents_005661C0(o, speed);
        break;
    case 1:
        MotionEvents_0056A440(o, speed);
        break;
    case 2:
        MotionEvents_005BB880(o, speed);
        break;
    case 3:
        dispatch_ce_three_motion_indexed_surface(o, speed);
        break;
    case 4:
        dispatch_ce_four_motion_indexed_surface(o, speed);
        break;
    case 5:
        dispatch_ce_five_motion_events(o, speed);
        break;
    case 6:
        dispatch_ce_six_primary(o, speed);
        break;
    case 7:
        emit_motion212_specific_frame_events_set(o, speed);
        break;
    case 8:
        dispatch_ce_eight_motion_surface(o, speed);
        break;
    case 9:
        dispatch_ce_nine_motion_indexed_surface(o, speed);
        break;
    case 10:
        MotionEvents_00570310(o, speed);
        break;
    }
}

/* Before the motions advance: characters' and things' own step. */
void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed) {
    if (o->type == 0 || o->type == 1) {
        dispatch_actor_ce_effect(o, speed);
    } else if (o->type == 2) {
        dispatch_twenty_three_active_entity_category_callbacks_candidate(o, speed);
    }
}

/* Advances layer l by speed (backwards when negative). 0 within the motion; 1 when it reached
   an end (0x40), 2 when it wrapped round (looping layers; 0x20 too), 3 for an empty motion. */
s8 advance_animation_track_frame_and_boundary_flags(ObjLayer *l, f32 speed) {
    f32 over;

    l->flags &= ~0x60;
    if (l->flags & 0x10) {
        return 0;
    }
    if (l->unk4 == 0.0f) {
        l->flags |= 0x40;
        if (l->unkC) {
            l->flags |= 0x20;
        }
        return 3;
    }
    if (!(speed < 0.0f)) {
        l->start += speed;
        over = l->start - l->unk4;
        if (!(over <= 0.0f)) {
            if (l->unkC) {
                l->start = l->unk8 + over;
                if (!(l->start <= l->unk4)) {
                    l->start = l->unk4;
                }
                l->flags |= 0x20;
                return 2;
            }
            l->start = l->unk4;
            l->flags |= 0x40;
            return 1;
        }
        if (over == 0.0f) {
            l->flags |= 0x40;
            return 1;
        }
        if (l->start + speed > l->unk4) {
            l->flags |= 0x40;
            return 1;
        }
    } else {
        l->start += speed;
        if (l->start == 0.0f) {
            l->start = l->unk4;
            l->flags |= 0x40;
            if (l->unkC) {
                l->flags |= 0x20;
            }
            return 1;
        }
        if (l->start < 0.0f) {
            over = l->start;
            l->start = l->unk4 + over;
            l->flags |= 0x40;
            if (l->unkC) {
                l->flags |= 0x20;
            }
            return 2;
        }
    }
    return 0;
}

/* Advances o's motion layer by speed (twice as fast at 30 fps) and poses the model; layer 0
   also moves the root (0x4E4) by the motion's root travel. Returns advance_animation_track_frame_and_boundary_flags's result. */
/* x itself. Reading a value through it makes MW load that operand first (the original's order). */
static inline f32 Value(f32 x) {
    return x;
}

s32 advance_actor_animation_track_and_extract_motion_candidate(DrawObjFull *o, u16 layer, f32 speed) {
    ObjAnim **m;
    ObjLayer *l;
    f32 prev;
    Vec3f tmp;
    s32 r;

    l = &((struct {
             u8 pad[0x1E4];
             ObjLayer l[4];
         } *)o)
             ->l[layer];
    m = (ObjAnim **)o->model;

    if (D_00306590.unkC) {
        speed *= 2.0f;
    }
    prev = l->start;
    r = advance_animation_track_frame_and_boundary_flags(l, speed);
    if (r >= 2 && layer == 0) {
        if (l->start != 0.0f) {
            func_00192BD0((*m)->anim, l->start, layer);
            flCalcTransVelocity(prev, l->unk4, &tmp.x, (*m)->root);
            flCalcTransVelocity(l->unk8, l->start, R(o), (*m)->root);
            R(o)[0] += tmp.x;
            R(o)[1] += Value(tmp.y);
            R(o)[2] += Value(tmp.z);
            *(Vec3f *)&R(o)[9] = (*m)->root->delta;
            (*m)->root->delta.x = 0.0f;
            (*m)->root->delta.y = 0.0f;
            (*m)->root->delta.z = 0.0f;
            blend_actor_animation_track(o, layer);
            return r;
        }
        R(o)[9] = 0.0f;
        R(o)[10] = 0.0f;
        R(o)[11] = 0.0f;
    }
    func_00192BD0((*m)->anim, l->start, layer);
    if (layer == 0) {
        consume_model_root_translation_delta(o, *m);
    }
    blend_actor_animation_track(o, layer);
    return r;
}

/* Advances o's layer 0 motion by speed, adds the root travel across a wrap and poses it; the
   frame advance's result. */
s8 tick_primary_animation_and_accumulate_root_motion_across_wrap_boundary(DrawObjFull *o, f32 speed) {
    ObjAnim **m = (ObjAnim **)o->model;
    ObjLayer *l = (ObjLayer *)&o->unk1E4;
    f32 prev;
    Vec3f tmp;
    s8 r;

    if (D_00306590.unkC) {
        speed *= 2.0f;
    }
    prev = l->start;
    r = advance_animation_track_frame_and_boundary_flags(l, speed);
    if (r >= 2) {
        if (l->start != 0.0f) {
            sample_whole_node_tree_tail_adapter((*m)->anim, l->start);
            flCalcTransVelocity(prev, l->unk4, &tmp.x, (*m)->root);
            flCalcTransVelocity(l->unk8, l->start, R(o), (*m)->root);
            R(o)[0] += tmp.x;
            R(o)[1] += Value(tmp.y);
            R(o)[2] += Value(tmp.z);
            *(Vec3f *)&R(o)[9] = (*m)->root->delta;
            (*m)->root->delta.x = 0.0f;
            (*m)->root->delta.y = 0.0f;
            (*m)->root->delta.z = 0.0f;
            return r;
        }
        R(o)[9] = 0.0f;
        R(o)[10] = 0.0f;
        R(o)[11] = 0.0f;
    }
    sample_whole_node_tree_tail_adapter((*m)->anim, l->start);
    consume_model_root_translation_delta(o, *m);
    return r;
}

/* Advances o's motion layers by speed (layer 0 last); the result is layer 0's (-1 when it is
   held). For players, 0xCE2 tells whether the motion is past its frame 0xCE3 (0x80) and, for
   ours, whether 0xF80 has any of 0xF3F (0x40). */
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed) {
    s8 i;
    s8 r;

    dispatch_actor_category_cleanup_candidate(o, speed);
    for (i = 1; i < (u8)o->unk524; i++) {
        if (!(((u8 *)o)[0x1FE + i * 0x20] & 1)) {
            advance_actor_animation_track_and_extract_motion_candidate(o, i, speed);
        }
    }
    if (((u8 *)o)[0x1FE] & 1) {
        r = -1;
    } else {
        r = advance_actor_animation_track_and_extract_motion_candidate(o, 0, speed);
    }
    if (o->type == 0) {
        if (o->unkCE3 != 0) {
            o->unkCE2 = (o->unk1E4 >= (f32)(u32)o->unkCE3) ? 0x80 : 0;
            if (o->kind == D_0048BF60.unk1D) {
                o->unkCE2 |= (u8)((FIELD(o, s32, VER(0xF80, 0xF90)) & 0xF3F) ? 0x40 : 0);
            }
        } else {
            o->unkCE2 = 0;
        }
    }
    return r;
}

/* Advances layer of o's first (which 0) or second motion by speed (twice at 30 fps) and poses
   it; advance_animation_track_frame_and_boundary_flags's result, -1 when there is no such motion. */
s8 advance_and_evaluate_actor_animation_channel_in_bank_candidate(DrawObjFull *o, u16 layer, f32 speed, s32 which) {
    void **m = (void **)o->model;
    s32 first = (which != 0) ^ 1;
    void *anim;
    s8 r;
    ObjLayer *l;

    if (first) {
        anim = ((ObjAnim *)m[0])->anim;
    } else {
        anim = *(void **)m[1];
    }
    if (first) {
        l = (ObjLayer *)((u8 *)o + (layer << 5) + 0x1E4);
    } else {
        l = (ObjLayer *)((u8 *)o + (layer << 5) + 0x364);
    }
    if (anim == NULL) {
        return -1;
    }
    if (D_00306590.unkC) {
        speed *= 2.0f;
    }
    r = advance_animation_track_frame_and_boundary_flags(l, speed);
    func_00192BD0(anim, l->start, layer);
    return r;
}

#ifdef VERSION_F2
void func_0055F9D0(DrawObjFull *o, s32 m, s32 x);
#endif
/* lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate with o's motion set (0x518). */
void lookup_actor_current_descriptor_motion_variant_entry_candidate(DrawObjFull *o, s32 x) {
#ifdef VERSION_F2
    func_0055F9D0(o, FIELD(o, s32, 0x518), x);
#else
    lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate(o, FIELD(o, s32, 0x518), x);
#endif
}

/* Whether layer's motion passes frame in this step of speed (twice as fast when Options.unkC
   is 1), wrapping at the loop. */
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed) {
    MotLayer *l = (MotLayer *)((u8 *)o + layer * 0x20 + 0x1E4);

    if (l->flags & 0x10) {
        return 0;
    }
    if (D_00306590.unkC == 1) {
        speed *= 2.0f;
    }
    if (l->loop != 0) {
        if (l->end < l->frame + speed) {
            if (!(frame < l->frame) && frame <= l->end) {
                return 1;
            }
            if (!(frame < l->loopStart) && frame < l->loopStart + (l->frame + speed - l->end)) {
                return 1;
            }
        } else if (!(frame < l->frame) && frame < l->frame + speed) {
            return 1;
        }
    } else if (!(frame < l->frame) && frame < l->frame + speed) {
        return 1;
    }
    return 0;
}

void dispatch_ce_three_motion_indexed_surface(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x6E, o, 0, speed);
        MotEvent_Effect(0x22, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x48, o, 6, 0x82, 0, speed);
        MotEvent_Effect(0x6E, o, 6, 0x81, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        MotEvent_Footstep(0x72, o, 0, speed);
        MotEvent_Footstep(0xA0, o, 0, speed);
        MotEvent_Effect(0x1C, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0x46, o, 6, 0x42, 0, speed);
        MotEvent_Effect(0x72, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0xA0, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x1C, o, 1, speed);
        MotEvent_Footstep(0x36, o, 1, speed);
        MotEvent_Sound(0x3A, o, 2, 8, speed);
        MotEvent_Effect(0x1C, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x36, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x173:
    case 0x175:
    case 0x176:
    case 0x177:
    case 0x178:
    case 0x179:
        break;
    case 0x130:
        MotEvent_Sound(0x16, o, 2, 3, speed);
        MotEvent_Attack(0x1E, o, 0, 0x7A, speed);
        MotEvent_Footstep(0x30, o, 0, speed);
        MotEvent_Footstep(0x60, o, 0, speed);
        break;
    case 0x133:
        MotEvent_Footstep(0x26, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, o, 0, 1, speed);
        MotEvent_Sound(0x12, o, 2, 3, speed);
        MotEvent_Attack(0xC, o, 2, 0, speed);
        MotEvent_Attack(0x14, o, 3, 0, speed);
        break;
    case 0x172:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    case 0x174:
        MotEvent_Footstep(0x14, o, 0, speed);
        break;
    }
    switch (o->unk1F2) {
    case 0x17A:
        MotEvent_Footstep(0x12, o, 0, speed);
        MotEvent_Footstep(0x20, o, 0, speed);
        break;
    case 0x17B:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x16, o, 0, speed);
        break;
    }
}

/* The same for another item's motions. */
void dispatch_ce_nine_motion_indexed_surface(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x46, o, 6, 0x82, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x4E, o, 0, speed);
        MotEvent_Footstep(0x7E, o, 0, speed);
        MotEvent_Footstep(0xB1, o, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0x4E, o, 6, 0x42, 0, speed);
        MotEvent_Effect(0x7E, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0xB1, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x16, o, 1, speed);
        MotEvent_Footstep(0x30, o, 1, speed);
        MotEvent_Sound(0x34, o, 2, 8, speed);
        MotEvent_Effect(0x16, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x30, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    case 0x125:
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x3E, o, 0, speed);
        break;
    case 0x12C:
        MotEvent_Footstep(0xA, o, 0, speed);
        MotEvent_Sound(0xA, o, 2, 8, speed);
        break;
    }
}

/* Requests the sounds, effects and footsteps of the player character's motions as their listed frames pass: first by the motion of layer 0
   (unk1F2), then by the motion of layer 1 (unk212), then the common motion event pass. */
void MotionEvents_005661C0(DrawObjFull *o, f32 speed) {
    switch (o->unk1F2) {
    case 0xA0:
        MotEvent_Footstep0(0xE, o, 0, speed);
        MotEvent_Footstep0(0x2E, o, 0, speed);
        break;
    case 0xA1:
        MotEvent_Footstep0(0xE, o, 0, speed);
        MotEvent_Footstep0(0x2E, o, 0, speed);
        break;
    case 0xA2:
        MotEvent_Footstep0(0x18, o, 0, speed);
        MotEvent_Footstep0(0x34, o, 0, speed);
        break;
    case 0xA3:
        MotEvent_Footstep0(0x18, o, 0, speed);
        MotEvent_Footstep0(0x34, o, 0, speed);
        break;
    case 0xA4:
        MotEvent_Footstep0(0x12, o, 0, speed);
        MotEvent_Footstep0(0x32, o, 0, speed);
        break;
    case 0xA5:
        MotEvent_Footstep0(0x28, o, 0, speed);
        MotEvent_Footstep0(0x46, o, 0, speed);
        break;
    case 0xA6:
        MotEvent_Footstep0(0x1E, o, 0, speed);
        MotEvent_Footstep0(0x3E, o, 0, speed);
        break;
    case 0xA7:
        MotEvent_Footstep0(0x24, o, 0, speed);
        MotEvent_Footstep0(0x40, o, 0, speed);
        break;
    case 0xAF:
        MotEvent_Footstep0(1, o, 0, speed);
        MotEvent_Footstep0(0x1F, o, 0, speed);
        break;
    case 0xB0:
        MotEvent_Footstep0(0x19, o, 0, speed);
        MotEvent_Footstep0(0x41, o, 0, speed);
        break;
    case 0x17A:
        MotEvent_Footstep0(0x12, o, 0, speed);
        MotEvent_Footstep0(0x24, o, 0, speed);
        break;
    case 0x17B:
        MotEvent_Footstep0(4, o, 0, speed);
        MotEvent_Footstep0(0xA, o, 0, speed);
        break;
    }
    {
        switch (o->unk212) {
        case 0x65:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            MotEvent_Footstep(0x74, o, 0, speed);
            MotEvent_Effect(0x1A, o, 6, 0x81, 0, speed);
            MotEvent_Effect(0x46, o, 6, 0x82, 0, speed);
            MotEvent_Effect(0x74, o, 6, 0x81, 0, speed);
            break;
        case 0x66:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            MotEvent_Footstep(0x72, o, 0, speed);
            MotEvent_Footstep(0xA0, o, 0, speed);
            MotEvent_Effect(0x1C, o, 6, 0x41, 0, speed);
            MotEvent_Effect(0x46, o, 6, 0x42, 0, speed);
            MotEvent_Effect(0x72, o, 6, 0x41, 0, speed);
            MotEvent_Effect(0xA0, o, 6, 0x42, 0, speed);
            break;
        case 0x67:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x3C, o, 0, speed);
            MotEvent_Footstep(0x60, o, 0, speed);
            MotEvent_Footstep(0x82, o, 0, speed);
            if (o->type == 0) {
                MotEvent_Sound(0x58, o, 2, 8, speed);
            } else {
                emit_alternate_actor_audio_range_on_frame_crossing_candidate(0x58, o, 0, 5, speed);
            }
            MotEvent_Effect(0x1A, o, 6, 0x81, 0, speed);
            MotEvent_Effect(0x3C, o, 6, 0x82, 0, speed);
            MotEvent_Effect(0x60, o, 6, 0x81, 0, speed);
            MotEvent_Effect(0x82, o, 6, 0x82, 0, speed);
            break;
        case 0x68:
            MotEvent_Footstep(8, o, 0, speed);
            MotEvent_Footstep(0x18, o, 0, speed);
            break;
        case 0x7C:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x56, o, 0, speed);
            MotEvent_Effect(0x1C, o, 6, 0x81, 0, speed);
            MotEvent_Effect(0x56, o, 6, 0x82, 0, speed);
            break;
        case 0x7D:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x32, o, 0, speed);
            MotEvent_Effect(0x1A, o, 6, 0x81, 0, speed);
            MotEvent_Effect(0x32, o, 6, 0x82, 0, speed);
            break;
        case 0x7E:
            MotEvent_Footstep(0x10, o, 0, speed);
            MotEvent_Footstep(0x3C, o, 0, speed);
            MotEvent_Footstep(0x66, o, 0, speed);
            MotEvent_Footstep(0x96, o, 0, speed);
            MotEvent_Effect(0x10, o, 6, 0x41, 0, speed);
            MotEvent_Effect(0x3C, o, 6, 0x42, 0, speed);
            MotEvent_Effect(0x66, o, 6, 0x41, 0, speed);
            MotEvent_Effect(0x96, o, 6, 0x42, 0, speed);
            break;
        case 0x7F:
            MotEvent_Footstep(0, o, 0, speed);
            MotEvent_Footstep(0x14, o, 0, speed);
            break;
        case 0x83:
            MotEvent_Sound(0x40, o, 2, 0xA, speed);
            break;
        case 0x84:
            MotEvent_Sound(0x1C, o, 2, 0xA, speed);
            break;
        case 0x85:
            MotEvent_Footstep(0xA, o, 0, speed);
            break;
        case 0x86:
            MotEvent_Footstep(0xC, o, 0, speed);
            break;
        case 0x87:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x52, o, 0, speed);
            MotEvent_Footstep(0x3C, o, 3, speed);
            MotEvent_Sound(0x5C, o, 2, 0xA, speed);
            MotEvent_Footstep(0x68, o, 3, speed);
            break;
        case 0x88:
            MotEvent_Footstep(0x2A, o, 0, speed);
            MotEvent_Footstep(0x2C, o, 3, speed);
            MotEvent_Sound(0x70, o, 2, 0xA, speed);
            break;
        case 0x89:
            MotEvent_Footstep(0x30, o, 0, speed);
            MotEvent_Footstep(0x4C, o, 0, speed);
            MotEvent_Footstep(0x6C, o, 0, speed);
            MotEvent_Footstep(0x58, o, 3, speed);
            MotEvent_Sound(0x7E, o, 2, 8, speed);
            break;
        case 0x8A:
            MotEvent_Footstep(0x28, o, 0, speed);
            MotEvent_Sound(0x32, o, 2, 0xA, speed);
            break;
        case 0x8B:
            MotEvent_Footstep(0x28, o, 0, speed);
            MotEvent_Sound(0x32, o, 2, 0xA, speed);
            break;
        case 0x92:
            MotEvent_Footstep(0x2A, o, 0, speed);
            MotEvent_Footstep(0x4C, o, 0, speed);
            break;
        case 0x8D:
            MotEvent_Footstep(0xA, o, 0, speed);
            MotEvent_Footstep(0x16, o, 0, speed);
            break;
        case 0x8E:
            MotEvent_Footstep(0x50, o, 3, speed);
            MotEvent_Sound(0x36, o, 2, 0xA, speed);
            break;
        case 0x8F:
            MotEvent_Footstep(8, o, 3, speed);
            MotEvent_Sound(0xA, o, 2, 0xA, speed);
            break;
        case 0x95:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x32, o, 0, speed);
            break;
        case 0x99:
            MotEvent_Footstep(0x5C, o, 2, speed);
            MotEvent_Footstep(0xBA, o, 2, speed);
            break;
        case 0x9A:
            MotEvent_Effect(0x7E, o, 2, 0, 0, speed);
            MotEvent_Footstep(0x30, o, 2, speed);
            MotEvent_Footstep(0x5E, o, 2, speed);
            MotEvent_Footstep(0x7E, o, 0, speed);
            break;
        case 0x9C:
            break;
        case 0x9F:
            break;
        case 0xA9:
            MotEvent_Footstep(8, o, 0, speed);
            MotEvent_Footstep(0x18, o, 0, speed);
            MotEvent_Footstep(0x62, o, 0, speed);
            MotEvent_Footstep(0x7E, o, 0, speed);
            break;
        case 0xAC:
            MotEvent_Footstep(0x1D, o, 0, speed);
            MotEvent_Footstep(0x32, o, 0, speed);
            break;
        case 0xAD:
            MotEvent_Footstep(0x27, o, 0, speed);
            MotEvent_Footstep(0x48, o, 0, speed);
            MotEvent_Footstep(0x71, o, 0, speed);
            MotEvent_Footstep(0x96, o, 0, speed);
            break;
        case 0xAE:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            MotEvent_Footstep(0x68, o, 0, speed);
            MotEvent_Footstep(0x8D, o, 0, speed);
            break;
        case 0xB1:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x7A, o, 0, speed);
            MotEvent_Footstep(0x8C, o, 0, speed);
            break;
        case 0xB9:
            MotEvent_Footstep(0xA, o, 0, speed);
            MotEvent_Footstep(0x2A, o, 0, speed);
            break;
        case 0xBC:
            MotEvent_Footstep(0x2C, o, 0, speed);
            break;
        case 0xBD:
            MotEvent_Footstep(6, o, 0, speed);
            MotEvent_Footstep(0x33, o, 0, speed);
            MotEvent_Footstep(0x54, o, 0, speed);
            MotEvent_Footstep(0x86, o, 0, speed);
            break;
        case 0xBE:
            MotEvent_Footstep(0x37, o, 0, speed);
            MotEvent_Footstep(0x52, o, 0, speed);
            MotEvent_Footstep(0x86, o, 0, speed);
            MotEvent_Footstep(0xA3, o, 0, speed);
            break;
        case 0xBF:
            MotEvent_Footstep(0x2E, o, 0, speed);
            break;
        case 0xC0:
            MotEvent_Footstep(0x32, o, 0, speed);
            break;
        case 0xC1:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x5E, o, 0, speed);
            break;
        case 0xC2:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x86, o, 0, speed);
            break;
        case 0xD5:
            MotEvent_Footstep(0xC, o, 0, speed);
            break;
        case 0xD7:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Attack(0x12, o, 1, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, o, 0, 0, speed);
            break;
        case 0xFC:
            MotEvent_Attack(0x12, o, 1, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, o, 0, 0, speed);
            break;
        case 0xFD:
            MotEvent_Attack(0x12, o, 1, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, o, 0, 0, speed);
            break;
        case 0xE3:
            MotEvent_Footstep(0xC, o, 0, speed);
            break;
        case 0xE7:
            MotEvent_Footstep(2, o, 0, speed);
            MotEvent_Footstep(0x29, o, 0, speed);
            MotEvent_Footstep(0x49, o, 0, speed);
            MotEvent_Footstep(0x74, o, 0, speed);
            MotEvent_Footstep(0xBE, o, 0, speed);
            break;
        case 0xE8:
            MotEvent_Footstep(0, o, 0, speed);
            MotEvent_Footstep(0x18, o, 0, speed);
            MotEvent_Footstep(0x68, o, 0, speed);
            MotEvent_Footstep(0x85, o, 0, speed);
            MotEvent_Footstep(0xA5, o, 0, speed);
            MotEvent_Footstep(0xC4, o, 0, speed);
            break;
        case 0xE9:
            MotEvent_Sound(0xA, o, 2, 3, speed);
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x2A, o, 0, speed);
            MotEvent_Attack(0xA, o, 1, 0, speed);
            MotEvent_Attack(0x18, o, 3, 0, speed);
            break;
        case 0xED:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x1E, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            break;
        case 0x11E:
            MotEvent_Footstep(0x3A, o, 0, speed);
            MotEvent_Sound(0x12, o, 2, 3, speed);
            MotEvent_Attack(0x10, o, 0, 0x7E, speed);
            MotEvent_Attack(0x16, o, 3, 0, speed);
            break;
        case 0x154:
            MotEvent_Footstep(0x2A, o, 0, speed);
            MotEvent_Footstep(0x54, o, 0, speed);
            MotEvent_Footstep(0x7A, o, 0, speed);
            break;
        case 0x155:
            MotEvent_Footstep(0x3C, o, 0, speed);
            MotEvent_Footstep(0x54, o, 0, speed);
            MotEvent_Footstep(0x6A, o, 0, speed);
            MotEvent_Footstep(0x8A, o, 0, speed);
            break;
        case 0x156:
            MotEvent_Footstep(0x54, o, 0, speed);
            MotEvent_Footstep(0x6E, o, 0, speed);
            MotEvent_Footstep(0x8A, o, 0, speed);
            MotEvent_Footstep(0xB2, o, 0, speed);
            break;
        case 0x157:
            MotEvent_Footstep(0x28, o, 0, speed);
            MotEvent_Footstep(0x5C, o, 0, speed);
            MotEvent_Footstep(0x70, o, 0, speed);
            MotEvent_Footstep(0x84, o, 0, speed);
            MotEvent_Footstep(0x9E, o, 0, speed);
            MotEvent_Footstep(0xB8, o, 0, speed);
            break;
        case 0x158:
            emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, o, 0, speed);
            break;
        case 0x159:
            emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, o, 0, speed);
            break;
        case 0x15A:
        case 0x15B:
            if (o->unk54F == 0x39) {
                MotEvent_Attack(1, o, 0, 0xC8, speed);
                MotEvent_Attack(0x64, o, 3, 0, speed);
            }
            break;
        case 0x15C:
            emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, o, 0, speed);
            break;
        case 0x15D:
            emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, o, 0, speed);
            break;
        case 0x160:
            MotEvent_Footstep(0x12, o, 0, speed);
            break;
        case 0x165:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x24, o, 0, speed);
            break;
        case 0x169:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            break;
        case 0x172:
            MotEvent_Footstep(8, o, 0, speed);
            break;
        case 0x174:
            MotEvent_Footstep(0x10, o, 0, speed);
            break;
        case 0x17D:
            MotEvent_Footstep(8, o, 0, speed);
            break;
        case 0x19A:
            MotEvent_Footstep(0x16, o, 0, speed);
            break;
        case 0x19C:
        case 0x19F:
        case 0x1A1:
            MotEvent_Effect(0x28, o, 4, 0, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x28, o, 0, 6, speed);
            break;
        case 0x19D:
            MotEvent_Footstep(8, o, 0, speed);
            MotEvent_Footstep(0x1C, o, 0, speed);
            break;
        case 0x1A2:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x30, o, 0, speed);
            break;
        case 0x1A3:
            MotEvent_Footstep(0x12, o, 0, speed);
            MotEvent_Footstep(0x20, o, 0, speed);
            break;
        case 0x1A4:
            MotEvent_Footstep(0x10, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            break;
        case 0x1A5:
            MotEvent_Footstep(0x1E, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            break;
        case 0x1A6:
            dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, o, 2, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, o, 0, 2, speed);
            break;
        case 0x1A7:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, o, 0, 6, speed);
            break;
        case 0x1A9:
            MotEvent_Footstep(0x16, o, 0, speed);
            break;
        case 0x1AC:
            MotEvent_Footstep(0xA, o, 0, speed);
            MotEvent_Footstep(0x1C, o, 0, speed);
            break;
        case 0x1B1:
            MotEvent_Footstep(0x22, o, 0, speed);
            break;
        case 0x1B2:
            MotEvent_Footstep(0x20, o, 0, speed);
            break;
        case 0x1B3:
            MotEvent_Footstep(0xE, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            break;
        case 0x1B4:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x44, o, 0, speed);
            break;
        case 0x1C1:
            MotEvent_Footstep(8, o, 0, speed);
            MotEvent_Footstep(0x16, o, 0, speed);
            break;
        case 0x1C4:
            MotEvent_Footstep(0xA, o, 0, speed);
            MotEvent_Footstep(0x1C, o, 0, speed);
            break;
        case 0x1C9:
            MotEvent_Footstep(0x12, o, 0, speed);
            MotEvent_Footstep(0x24, o, 0, speed);
            break;
        case 0x1CA:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x20, o, 0, speed);
            break;
        case 0x1CB:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x24, o, 0, speed);
            break;
        case 0x1CC:
            MotEvent_Footstep(0x1E, o, 0, speed);
            MotEvent_Footstep(0x48, o, 0, speed);
            break;
        case 0x1D0:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x18, o, 0, speed);
            break;
        case 0x1D2:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x2E, o, 0, speed);
            break;
        case 0x1D3:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x20, o, 0, speed);
            break;
        case 0x1D5:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x2E, o, 0, speed);
            break;
        case 0x1D7:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x2E, o, 0, speed);
            break;
        case 0x1D8:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x20, o, 0, speed);
            break;
        case 0x1D9:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x20, o, 0, speed);
            break;
        case 0x1DB:
            dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, o, 2, 0, speed);
            MotEvent_Effect(0, o, 5, 0x1D, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, o, 0, 2, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x38, o, 0, 3, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x62, o, 0, 0x18, speed);
            break;
        case 0x1DC:
            MotEvent_Footstep(0x10, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            break;
        case 0x1DD:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x48, o, 0, speed);
            break;
        case 0xEB:
            MotEvent_Footstep(0xD, o, 0, speed);
            MotEvent_Footstep(0x1F, o, 0, speed);
            break;
        case 0xEC:
            MotEvent_Footstep(0x28, o, 0, speed);
            MotEvent_Footstep(0x3C, o, 0, speed);
            break;
        case 0x108:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, o, 0, 1, speed);
            MotEvent_Sound(0xE, o, 2, 3, speed);
            MotEvent_Attack(0xE, o, 2, 0, speed);
            MotEvent_Attack(0x16, o, 3, 0, speed);
            break;
        case 0x109:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, o, 0, 1, speed);
            MotEvent_Sound(0xE, o, 2, 3, speed);
            MotEvent_Attack(0xE, o, 2, 0, speed);
            MotEvent_Attack(0x16, o, 3, 0, speed);
            break;
        case 0x10A:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, o, 0, 1, speed);
            MotEvent_Sound(0xE, o, 2, 3, speed);
            MotEvent_Attack(0xE, o, 2, 0, speed);
            MotEvent_Attack(0x16, o, 3, 0, speed);
            break;
        case 0x10C:
            MotEvent_Footstep(0x16, o, 0, speed);
            break;
        case 0x10D:
            MotEvent_Footstep(0xC, o, 0, speed);
            break;
        case 0x10E:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0, o, 0, 0x11, speed);
            break;
        case 0x10F:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0, o, 0, 0x11, speed);
            break;
        case 0x110:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0, o, 0, 0x11, speed);
            break;
        case 0x115:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, o, 0, 1, speed);
            MotEvent_Sound(0xE, o, 2, 3, speed);
            MotEvent_Attack(0xE, o, 2, 0, speed);
            MotEvent_Attack(0x12, o, 3, 0, speed);
            break;
        case 0x116:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, o, 0, 1, speed);
            MotEvent_Sound(0xE, o, 2, 3, speed);
            MotEvent_Attack(0x10, o, 2, 0, speed);
            MotEvent_Attack(0x14, o, 3, 0, speed);
            break;
        case 0x117:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, o, 0, 1, speed);
            MotEvent_Sound(0xE, o, 2, 3, speed);
            MotEvent_Attack(0xE, o, 2, 0, speed);
            MotEvent_Attack(0x12, o, 3, 0, speed);
            break;
        case 0x119:
            MotEvent_Footstep(0x10, o, 0, speed);
            MotEvent_Footstep(0x2A, o, 0, speed);
            break;
        case 0x11A:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x30, o, 0, speed);
            break;
        case 0x346:
            MotEvent_Footstep(0x1E, o, 0, speed);
            MotEvent_Footstep(0x32, o, 0, speed);
            break;
        case 0x348:
            MotEvent_Footstep(0x28, o, 0, speed);
            MotEvent_Footstep(0x40, o, 0, speed);
            break;
        case 0x349:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x22, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            break;
        case 0x34E:
            MotEvent_Footstep(0x16, o, 0, speed);
            MotEvent_Footstep(0x28, o, 0, speed);
            break;
        case 0x350:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x2A, o, 0, speed);
            break;
        case 0x351:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x22, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            break;
        case 0x1F9:
            MotEvent_Footstep(0x18, o, 0, speed);
            MotEvent_Footstep(0x2E, o, 0, speed);
            MotEvent_Footstep(0x5A, o, 0, speed);
            break;
        case 0x1FB:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x32, o, 0, speed);
            MotEvent_Footstep(0x60, o, 0, speed);
            break;
        case 0x1FF:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x32, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            break;
        case 0x200:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x2A, o, 0, speed);
            MotEvent_Footstep(0x38, o, 0, speed);
            MotEvent_Footstep(0x50, o, 0, speed);
            break;
        case 0x201:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x54, o, 2, speed);
            MotEvent_Footstep(0x130, o, 0, speed);
            MotEvent_Footstep(0x172, o, 0, speed);
            break;
        case 0x205:
            MotEvent_Footstep(4, o, 0, speed);
            MotEvent_Footstep(0x40, o, 0, speed);
            break;
        case 0x206:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x50, o, 0, speed);
            break;
        case 0x207:
            MotEvent_Footstep(0x10, o, 1, speed);
            MotEvent_Sound(0x22, o, 2, 8, speed);
            MotEvent_Footstep(0x24, o, 1, speed);
            break;
        case 0x208:
            MotEvent_Footstep(0xA, o, 0, speed);
            MotEvent_Footstep(0x40, o, 0, speed);
            break;
        case 0x209:
            MotEvent_Footstep(0x10, o, 0, speed);
            MotEvent_Footstep(0x4C, o, 0, speed);
            break;
        case 0x20A:
            MotEvent_Footstep(6, o, 1, speed);
            MotEvent_Sound(0x1A, o, 2, 8, speed);
            MotEvent_Footstep(0x1C, o, 1, speed);
            break;
        case 0x20B:
            MotEvent_Sound(0xC, o, 2, 0xA, speed);
            MotEvent_Footstep(0xE, o, 0, speed);
            MotEvent_Footstep(0x4E, o, 0, speed);
            break;
        case 0x20C:
            MotEvent_Footstep(0x12, o, 0, speed);
            MotEvent_Sound(0x20, o, 2, 0xA, speed);
            MotEvent_Footstep(0x4E, o, 0, speed);
            break;
        case 0x20D:
            MotEvent_Footstep(0xB, o, 1, speed);
            MotEvent_Sound(0x10, o, 2, 8, speed);
            MotEvent_Footstep(0x28, o, 1, speed);
            break;
        case 0x20E:
            MotEvent_Footstep(2, o, 0, speed);
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Sound(0x14, o, 2, 0xA, speed);
            break;
        case 0x20F:
            MotEvent_Footstep(0xE, o, 0, speed);
            MotEvent_Sound(0x14, o, 2, 0xA, speed);
            MotEvent_Footstep(0x50, o, 0, speed);
            break;
        case 0x210:
            MotEvent_Footstep(0, o, 1, speed);
            MotEvent_Footstep(0xA, o, 1, speed);
            MotEvent_Sound(0xE, o, 2, 8, speed);
            break;
        case 0x211:
            MotEvent_Footstep(0x2C, o, 0, speed);
            MotEvent_Footstep(0x68, o, 0, speed);
            break;
        case 0x212:
            MotEvent_Footstep(2, o, 0, speed);
            MotEvent_Footstep(0x48, o, 0, speed);
            break;
        case 0x213:
            MotEvent_Footstep(0xE, o, 1, speed);
            MotEvent_Sound(0x1E, o, 2, 8, speed);
            MotEvent_Footstep(0x20, o, 1, speed);
            break;
        case 0x214:
            MotEvent_Footstep(6, o, 0, speed);
            MotEvent_Footstep(0x40, o, 0, speed);
            break;
        case 0x215:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            break;
        case 0x216:
            MotEvent_Footstep(6, o, 1, speed);
            MotEvent_Sound(0x18, o, 2, 8, speed);
            MotEvent_Footstep(0x1A, o, 1, speed);
            break;
        case 0x21A:
            MotEvent_Footstep(0x36, o, 0, speed);
            MotEvent_Footstep(0x42, o, 0, speed);
            break;
        case 0x21B:
            MotEvent_Footstep(0x2F, o, 0, speed);
            MotEvent_Footstep(0x6A, o, 0, speed);
            break;
        case 0x21C:
            MotEvent_Footstep(7, o, 0, speed);
            MotEvent_Footstep(0x11, o, 0, speed);
            break;
        case 0x21D:
            MotEvent_Footstep(0x23, o, 0, speed);
            MotEvent_Footstep(0x2A, o, 0, speed);
            break;
        case 0x21E:
            MotEvent_Footstep(0x71, o, 0, speed);
            MotEvent_Footstep(0x99, o, 0, speed);
            break;
        case 0x222:
            MotEvent_Footstep(0x66, o, 0, speed);
            MotEvent_Footstep(0x84, o, 0, speed);
            MotEvent_Sound(0x36, o, 0, 6, speed);
            break;
        case 0x223:
            MotEvent_Footstep(0x5E, o, 0, speed);
            MotEvent_Footstep(0x5F, o, 0, speed);
            break;
        case 0x229:
            MotEvent_Footstep(0x5C, o, 0, speed);
            break;
        case 0x22A:
            MotEvent_Footstep(0xD, o, 0, speed);
            break;
        case 0x22E:
            MotEvent_Footstep(0x42, o, 0, speed);
            break;
        case 0x234:
            MotEvent_Sound(0x22, o, 2, 8, speed);
            MotEvent_Sound(0x96, o, 0, 6, speed);
            MotEvent_Sound(0x96, o, 2, 0xC, speed);
            MotEvent_Sound(0xE0, o, 2, 0xC, speed);
            MotEvent_Sound(0x11A, o, 2, 0xC, speed);
            MotEvent_Sound(0x1A8, o, 2, 0xC, speed);
            MotEvent_Sound(0x1CC, o, 2, 0xC, speed);
            MotEvent_Footstep(0x1B4, o, 4, speed);
            MotEvent_Footstep(0x1D8, o, 4, speed);
            break;
        case 0x235:
            MotEvent_Footstep(0x10B, o, 0, speed);
            MotEvent_Footstep(8, o, 4, speed);
            MotEvent_Footstep(0x3A, o, 4, speed);
            break;
        case 0x236:
            MotEvent_Footstep(0x60, o, 0, speed);
            break;
        case 0x237:
            MotEvent_Sound(0x1E, o, 2, 8, speed);
            MotEvent_Sound(0x96, o, 0, 6, speed);
            MotEvent_Sound(0x96, o, 2, 0xC, speed);
            MotEvent_Sound(0xE0, o, 2, 0xC, speed);
            MotEvent_Sound(0x11A, o, 2, 0xC, speed);
            MotEvent_Footstep(0x1A8, o, 0, speed);
            break;
        case 0x2E1:
            MotEvent_Footstep(0x18, o, 3, speed);
            MotEvent_Footstep(0x40, o, 0, speed);
            MotEvent_Footstep(0x54, o, 0, speed);
            break;
        case 0x246:
            MotEvent_Footstep(0x24, o, 0, speed);
            MotEvent_Footstep(0x3C, o, 0, speed);
            break;
        case 0x247:
            MotEvent_Footstep(0x36, o, 0, speed);
            MotEvent_Footstep(0x54, o, 0, speed);
            MotEvent_Footstep(0x7C, o, 3, speed);
            MotEvent_Footstep(0xA2, o, 0, speed);
            break;
        case 0x248:
            MotEvent_Footstep(0x16, o, 0, speed);
            MotEvent_Footstep(0x3E, o, 0, speed);
            break;
        case 0x249:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x66, o, 0, speed);
            MotEvent_Footstep(0x84, o, 0, speed);
            MotEvent_Footstep(0xAC, o, 0, speed);
            MotEvent_Footstep(0xCA, o, 0, speed);
            break;
        case 0x24A:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x34, o, 0, speed);
            break;
        case 0x24B:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x34, o, 0, speed);
            break;
        case 0x24D:
            MotEvent_Footstep(0x36, o, 0, speed);
            MotEvent_Sound(0x72, o, 2, 0xC, speed);
            MotEvent_Sound(0xB2, o, 2, 0xC, speed);
            MotEvent_Sound(0xEA, o, 2, 0xC, speed);
            MotEvent_Sound(0x112, o, 2, 0xC, speed);
            break;
        case 0x24E:
            MotEvent_Footstep(2, o, 4, speed);
            MotEvent_Footstep(0x38, o, 4, speed);
            MotEvent_Sound(0x6E, o, 2, 0xC, speed);
            MotEvent_Sound(0x94, o, 2, 0xC, speed);
            MotEvent_Footstep(0xCC, o, 0, speed);
            MotEvent_Footstep(0xF2, o, 0, speed);
            MotEvent_Footstep(0x120, o, 0, speed);
            MotEvent_Footstep(0x13C, o, 0, speed);
            break;
        case 0x254:
            MotEvent_Footstep(0x10, o, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, o, 0, 1, speed);
            MotEvent_Sound(0x10, o, 2, 3, speed);
            MotEvent_Attack(0x10, o, 2, 0, speed);
            MotEvent_Attack(0x1E, o, 3, 0, speed);
            break;
        case 0x255:
            MotEvent_Footstep(0x10, o, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, o, 0, 1, speed);
            MotEvent_Sound(0x10, o, 2, 3, speed);
            MotEvent_Attack(0x10, o, 2, 0, speed);
            MotEvent_Attack(0x1C, o, 3, 0, speed);
            break;
        case 0x256:
            MotEvent_Footstep(0x14, o, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x16, o, 0, 1, speed);
            MotEvent_Sound(0x16, o, 2, 3, speed);
            MotEvent_Effect(0x18, o, 3, 0x12, 0, speed);
            MotEvent_Attack(0x16, o, 2, 0, speed);
            MotEvent_Attack(0x1E, o, 3, 0, speed);
            break;
        case 0x258:
            MotEvent_Footstep(0, o, 0, speed);
            MotEvent_Footstep(0x12, o, 0, speed);
            break;
        case 0x259:
            MotEvent_Footstep(0x12, o, 0, speed);
            MotEvent_Footstep(0x20, o, 0, speed);
            break;
        case 0x25A:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x1E, o, 0, 1, speed);
            MotEvent_Sound(0x1E, o, 2, 3, speed);
            MotEvent_Attack(0x20, o, 2, 0, speed);
            MotEvent_Attack(0x28, o, 3, 0, speed);
            MotEvent_Footstep(0x65, o, 0, speed);
            break;
        case 0x25B:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x1E, o, 0, 1, speed);
            MotEvent_Sound(0x1E, o, 2, 3, speed);
            MotEvent_Footstep(0x1E, o, 0, speed);
            MotEvent_Attack(0x26, o, 2, 0, speed);
            MotEvent_Attack(0x2C, o, 3, 0, speed);
            break;
        case 0x25C:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x24, o, 0, 1, speed);
            MotEvent_Sound(0x24, o, 2, 3, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Attack(0x28, o, 2, 0, speed);
            MotEvent_Attack(0x2E, o, 3, 0, speed);
            break;
        case 0x25D:
            MotEvent_Footstep(0x22, o, 0, speed);
            MotEvent_Footstep(0x3D, o, 0, speed);
            break;
        case 0x25E:
            MotEvent_Footstep(0x34, o, 0, speed);
            MotEvent_Footstep(0x69, o, 0, speed);
            break;
        case 0x25F:
            MotEvent_Footstep(0x18, o, 0, speed);
            MotEvent_Footstep(0x4A, o, 0, speed);
            break;
        case 0x263:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            break;
        case 0x266:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            break;
        case 0x268:
            MotEvent_Footstep(0x1E, o, 0, speed);
            break;
        case 0x269:
            MotEvent_Footstep(0x12, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x3E, o, 0, speed);
            break;
        case 0x26B:
            MotEvent_Footstep(0x3A, o, 0, speed);
            break;
        case 0x2D5:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            MotEvent_Footstep(0x5E, o, 0, speed);
            break;
        case 0x2D6:
            MotEvent_Footstep(0x22, o, 0, speed);
            break;
        case 0x2D7:
            MotEvent_Footstep(0x30, o, 0, speed);
            MotEvent_Footstep(0x54, o, 0, speed);
            MotEvent_Footstep(0x66, o, 0, speed);
            MotEvent_Footstep(0x7B, o, 0, speed);
            break;
        case 0x2D8:
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x3C, o, 0, speed);
            MotEvent_Footstep(0x5A, o, 4, speed);
            MotEvent_Footstep(0x74, o, 4, speed);
            MotEvent_Footstep(0x8A, o, 4, speed);
            MotEvent_Footstep(0xB4, o, 4, speed);
            break;
        case 0x2D9:
            MotEvent_Footstep(0x14, o, 4, speed);
            MotEvent_Footstep(0x32, o, 4, speed);
            MotEvent_Footstep(0x54, o, 4, speed);
            MotEvent_Footstep(0x76, o, 4, speed);
            break;
        case 0x2DD:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            MotEvent_Footstep(0x48, o, 0, speed);
            break;
        case 0x2DE:
            MotEvent_Footstep(0x22, o, 4, speed);
            MotEvent_Footstep(0x48, o, 4, speed);
            break;
        case 0x2DF:
            MotEvent_Footstep(0x24, o, 4, speed);
            MotEvent_Footstep(0x4C, o, 4, speed);
            break;
        case 0x302:
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            break;
        case 0x303:
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            break;
        case 0x305:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x34, o, 0, speed);
            MotEvent_Footstep(0x50, o, 0, speed);
            break;
        case 0x306:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x34, o, 0, speed);
            MotEvent_Footstep(0x50, o, 0, speed);
            break;
        case 0x307:
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x42, o, 0, speed);
            MotEvent_Footstep(0x60, o, 0, speed);
            break;
        case 0x308:
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x42, o, 0, speed);
            MotEvent_Footstep(0x60, o, 0, speed);
            break;
        case 0x309:
            MotEvent_Footstep(0x22, o, 0, speed);
            MotEvent_Footstep(0x42, o, 0, speed);
            MotEvent_Footstep(0x68, o, 0, speed);
            MotEvent_Footstep(0x8A, o, 0, speed);
            MotEvent_Footstep(0xAC, o, 0, speed);
            break;
        case 0x30A:
            MotEvent_Footstep(0x22, o, 0, speed);
            MotEvent_Footstep(0x42, o, 0, speed);
            MotEvent_Footstep(0x68, o, 0, speed);
            MotEvent_Footstep(0x88, o, 0, speed);
            MotEvent_Footstep(0xAC, o, 0, speed);
            break;
        case 0x30B:
            MotEvent_Footstep(0x24, o, 0, speed);
            break;
        case 0x30E:
            MotEvent_Footstep(0x14E, o, 0, speed);
            MotEvent_Footstep(0x178, o, 0, speed);
            MotEvent_Sound(0x3E, o, 0, 6, speed);
            break;
        case 0x364:
            MotEvent_Footstep(8, o, 0, speed);
            MotEvent_Footstep(0x16, o, 0, speed);
            MotEvent_Footstep(0x90, o, 0, speed);
            MotEvent_Footstep(0xA2, o, 0, speed);
            MotEvent_Footstep(0xD0, o, 0, speed);
            MotEvent_Footstep(0xE2, o, 0, speed);
            MotEvent_Footstep(0xF4, o, 0, speed);
            MotEvent_Footstep(0x19A, o, 0, speed);
            MotEvent_Footstep(0x1BC, o, 0, speed);
            break;
        case 0x379:
            MotEvent_Footstep(0x1E, o, 0, speed);
            MotEvent_Footstep(0x2E, o, 0, speed);
            MotEvent_Footstep(0x3C, o, 0, speed);
            MotEvent_Footstep(0x6C, o, 0, speed);
            MotEvent_Footstep(0x78, o, 0, speed);
            MotEvent_Footstep(0x9E, o, 0, speed);
            MotEvent_Footstep(0xB0, o, 0, speed);
            break;
        case 0x37A:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Sound(0, o, 2, 3, speed);
            MotEvent_Footstep(0x86, o, 0, speed);
            MotEvent_Footstep(0xBC, o, 0, speed);
            break;
        case 0x37B:
            MotEvent_Sound(0, o, 2, 3, speed);
            break;
        case 0x37F:
            MotEvent_Sound(0, o, 2, 1, speed);
            break;
        case 0x380:
            MotEvent_Footstep(0x154, o, 0, speed);
            MotEvent_Footstep(0x180, o, 0, speed);
            MotEvent_Sound(0x4A, o, 0, 6, speed);
            break;
        case 0x381:
            MotEvent_Footstep(0xD7, o, 0, speed);
            MotEvent_Footstep(0xEE, o, 0, speed);
            MotEvent_Footstep(0x129, o, 0, speed);
            MotEvent_Footstep(0x139, o, 0, speed);
            break;
        case 0x382:
            MotEvent_Footstep(0xD, o, 0, speed);
            MotEvent_Footstep(0x7F, o, 0, speed);
            MotEvent_Footstep(0x150, o, 0, speed);
            break;
        case 0x383:
            MotEvent_Sound(0, o, 0, 5, speed);
            break;
        case 0x386:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x16, o, 0, speed);
            MotEvent_Sound(0x24, o, 2, 3, speed);
            MotEvent_Footstep(0x4A, o, 0, speed);
            MotEvent_Footstep(0x4E, o, 0, speed);
            break;
        case 0x97:
            MotEvent_Footstep(0x4C, o, 0, speed);
            MotEvent_Footstep(0x80, o, 0, speed);
            MotEvent_Footstep(0x97, o, 0, speed);
            break;
        case 0xAA:
            MotEvent_Footstep(0x12, o, 0, speed);
            MotEvent_Footstep(0x30, o, 0, speed);
            MotEvent_Footstep(0x9C, o, 0, speed);
            MotEvent_Footstep(0xA8, o, 0, speed);
            break;
        case 0xB2:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x2E, o, 0, speed);
            MotEvent_Footstep(0x98, o, 0, speed);
            MotEvent_Footstep(0xAA, o, 0, speed);
            break;
        case 0xBA:
            MotEvent_Footstep(0xC8, o, 0, speed);
            MotEvent_Footstep(0xF8, o, 0, speed);
            break;
        case 0x399:
            MotEvent_Sound(0xE, o, 2, 8, speed);
            break;
        case 0x39A:
            MotEvent_Sound(0xA, o, 2, 8, speed);
            MotEvent_Sound(0x26, o, 2, 0xC, speed);
            break;
        case 0x39B:
            MotEvent_Sound(0xA, o, 2, 8, speed);
            MotEvent_Sound(0x26, o, 2, 0xC, speed);
            break;
        case 0x39E:
            MotEvent_Footstep(4, o, 0, speed);
            break;
        case 0x18D:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x1E, o, 0, 4, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x20, o, 0, 4, speed);
            dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, o, 2, 0, speed);
            break;
        case 0x18E:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, o, 0, 2, speed);
            dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, o, 3, 0, speed);
            break;
        case 0x190:
            break;
        case 0x191:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, o, 0, 0x19, speed);
            break;
        case 0x192:
            create_actor_effect_callback_after_resource_frame_crossing_candidate(0, o, 0, speed);
            if (D_006E5940[(u16)o->unkCA8].flags & 0x20) {
                emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, o, 0, 7, speed);
                emit_actor_1b8c70_event_on_frame_crossing_candidate(0x32, o, 0, 2, speed);
            }
            break;
        case 0x193:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, o, 0, 0x18, speed);
            dispatch_actor_6b4420_control_on_frame_crossing_candidate(0x22, o, 5, 0, speed);
            break;
        }
    }
    dispatch_additional_bank_one_motion_audio_and_effect_schedules_candidate(o, speed);
}

/* Player motions' timed events (sounds and effects at frames), by the second motion (unk1F2)
   and the motion (unk212); then dispatch_additional_bank_one_motion_audio_and_effect_schedules_candidate's. */
void MotionEvents_0056A440(DrawObjFull *o, f32 speed) {
    switch (o->unk1F2) {
    case 0xA0:
        MotEvent_Footstep0(0x26, o, 0, speed);
        break;
    case 0xA1:
        MotEvent_Footstep0(0x28, o, 0, speed);
        break;
    case 0xA2:
        MotEvent_Footstep0(0x22, o, 0, speed);
        break;
    case 0xA3:
        MotEvent_Footstep0(0x28, o, 0, speed);
        break;
    case 0xA4:
        MotEvent_Footstep0(0x16, o, 0, speed);
        MotEvent_Footstep0(0x44, o, 0, speed);
        break;
    case 0xA5:
        MotEvent_Footstep0(0x22, o, 0, speed);
        break;
    case 0xA6:
        MotEvent_Footstep0(0x1E, o, 0, speed);
        MotEvent_Footstep0(0x42, o, 0, speed);
        break;
    case 0xA7:
        MotEvent_Footstep0(0x16, o, 0, speed);
        MotEvent_Footstep0(0x3E, o, 0, speed);
        break;
    case 0xAF:
        MotEvent_Footstep0(1, o, 0, speed);
        MotEvent_Footstep0(0x1F, o, 0, speed);
        break;
    case 0xB0:
        MotEvent_Footstep0(0x19, o, 0, speed);
        MotEvent_Footstep0(0x43, o, 0, speed);
        break;
    case 0xBF:
        MotEvent_Footstep0(0x2C, o, 0, speed);
        break;
    case 0xC0:
        MotEvent_Footstep0(0x2E, o, 0, speed);
        break;
    case 0x17A:
        MotEvent_Footstep0(0x14, o, 0, speed);
        MotEvent_Footstep0(0x20, o, 0, speed);
        break;
    case 0x17B:
        MotEvent_Footstep0(0x12, o, 0, speed);
        MotEvent_Footstep0(0x26, o, 0, speed);
        break;
    }
    switch (o->unk212) {
    case 0x65:
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x3A, o, 0, speed);
        MotEvent_Effect(0x18, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x3A, o, 6, 0x82, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Effect(0x16, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0x36, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Sound(0x32, o, 2, 8, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Effect(0x1C, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x34, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    case 0x7C:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x4C, o, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x4C, o, 6, 0x82, 0, speed);
        break;
    case 0x7D:
        MotEvent_Footstep(0x1E, o, 1, speed);
        MotEvent_Footstep(0x36, o, 1, speed);
        MotEvent_Effect(0x1E, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x36, o, 6, 0x82, 0, speed);
        break;
    case 0x7E:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        MotEvent_Footstep(0x74, o, 0, speed);
        MotEvent_Footstep(0xA4, o, 0, speed);
        MotEvent_Effect(0x10, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x44, o, 6, 0x82, 0, speed);
        MotEvent_Effect(0x74, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0xA4, o, 6, 0x82, 0, speed);
        break;
    case 0x7F:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    case 0x83:
        MotEvent_Sound(0x20, o, 2, 0xA, speed);
        break;
    case 0x84:
        MotEvent_Sound(0x46, o, 2, 0xA, speed);
        break;
    case 0x85:
        MotEvent_Footstep(0xC, o, 0, speed);
        break;
    case 0x86:
        MotEvent_Footstep(8, o, 0, speed);
        break;
    case 0x87:
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 3, speed);
        MotEvent_Sound(0x2E, o, 2, 0xA, speed);
        MotEvent_Footstep(0x68, o, 3, speed);
        break;
    case 0x88:
        MotEvent_Sound(0x38, o, 2, 0xA, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Footstep(0x2C, o, 3, speed);
        break;
    case 0x89:
        MotEvent_Footstep(0x26, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        MotEvent_Footstep(0x72, o, 0, speed);
        MotEvent_Sound(0x72, o, 2, 8, speed);
        MotEvent_Footstep(0x5C, o, 3, speed);
        break;
    case 0x8A:
        MotEvent_Sound(0x16, o, 2, 0xA, speed);
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x38, o, 0, speed);
        break;
    case 0x8B:
        MotEvent_Sound(0x16, o, 2, 0xA, speed);
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x38, o, 0, speed);
        break;
    case 0x8D:
        MotEvent_Footstep(2, o, 0, speed);
        MotEvent_Footstep(0x12, o, 0, speed);
        break;
    case 0x8E:
        MotEvent_Footstep(0x4A, o, 3, speed);
        MotEvent_Sound(0x22, o, 2, 0xA, speed);
        break;
    case 0x8F:
        MotEvent_Footstep(0x12, o, 3, speed);
        MotEvent_Footstep(0x44, o, 3, speed);
        MotEvent_Sound(0x3C, o, 2, 0xA, speed);
        break;
    case 0x92:
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x50, o, 0, speed);
        break;
    case 0x95:
        MotEvent_Footstep(2, o, 0, speed);
        break;
    case 0x99:
        MotEvent_Footstep(0x56, o, 2, speed);
        MotEvent_Footstep(0xB0, o, 2, speed);
        break;
    case 0x9A:
        MotEvent_Effect(0x5C, o, 2, 0, 0, speed);
        MotEvent_Footstep(0x10, o, 2, speed);
        MotEvent_Footstep(0x4A, o, 2, speed);
        MotEvent_Footstep(0x5C, o, 0, speed);
        break;
    case 0x9C:
        break;
    case 0x9F:
        break;
    case 0xA8:
        break;
    case 0xA9:
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        MotEvent_Footstep(0x76, o, 0, speed);
        MotEvent_Footstep(0x8C, o, 0, speed);
        break;
    case 0xAC:
        MotEvent_Footstep(0x34, o, 0, speed);
        break;
    case 0xAD:
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x74, o, 0, speed);
        MotEvent_Footstep(0x96, o, 0, speed);
        break;
    case 0xAE:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        MotEvent_Footstep(0x68, o, 0, speed);
        MotEvent_Footstep(0x8D, o, 0, speed);
        break;
    case 0xB1:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x29, o, 0, speed);
        MotEvent_Footstep(0x45, o, 0, speed);
        MotEvent_Footstep(0x7A, o, 0, speed);
        MotEvent_Footstep(0x8C, o, 0, speed);
        break;
    case 0xB9:
        MotEvent_Footstep(0xA, o, 0, speed);
        MotEvent_Footstep(0x2A, o, 0, speed);
        break;
    case 0xBC:
        MotEvent_Footstep(0x17, o, 0, speed);
        MotEvent_Footstep(0x32, o, 0, speed);
        break;
    case 0xBD:
        MotEvent_Footstep(2, o, 0, speed);
        MotEvent_Footstep(0x32, o, 0, speed);
        MotEvent_Footstep(0x54, o, 0, speed);
        MotEvent_Footstep(0x87, o, 0, speed);
        break;
    case 0xBE:
        MotEvent_Footstep(0x3A, o, 0, speed);
        MotEvent_Footstep(0x56, o, 0, speed);
        MotEvent_Footstep(0x82, o, 0, speed);
        MotEvent_Footstep(0xA0, o, 0, speed);
        break;
    case 0xBF:
        MotEvent_Footstep(0x2E, o, 0, speed);
        break;
    case 0xC0:
        MotEvent_Footstep(0x32, o, 0, speed);
        break;
    case 0xD5:
        MotEvent_Footstep(0xE, o, 0, speed);
        break;
    case 0xD7:
        MotEvent_Attack(0x14, o, 1, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, o, 0, 0, speed);
        break;
    case 0xFC:
        MotEvent_Attack(0x14, o, 1, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, o, 0, 0, speed);
        break;
    case 0xFD:
        MotEvent_Attack(0x14, o, 1, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, o, 0, 0, speed);
        break;
    case 0xE3:
        MotEvent_Footstep(0xA, o, 0, speed);
        break;
    case 0xE7:
        MotEvent_Footstep(2, o, 0, speed);
        MotEvent_Footstep(0x29, o, 0, speed);
        MotEvent_Footstep(0x49, o, 0, speed);
        MotEvent_Footstep(0x74, o, 0, speed);
        MotEvent_Footstep(0x8C, o, 0, speed);
        MotEvent_Footstep(0xBE, o, 0, speed);
        break;
    case 0xE8:
        MotEvent_Footstep(2, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x4A, o, 0, speed);
        MotEvent_Footstep(0x6E, o, 0, speed);
        MotEvent_Footstep(0xA5, o, 0, speed);
        MotEvent_Footstep(0xC4, o, 0, speed);
        break;
    case 0xE9:
        MotEvent_Sound(0xA, o, 2, 3, speed);
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x26, o, 0, speed);
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Attack(0xA, o, 1, 0, speed);
        MotEvent_Attack(0x18, o, 3, 0, speed);
        break;
    case 0xED:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x36, o, 0, speed);
        break;
    case 0x11E:
        MotEvent_Footstep(0x3A, o, 0, speed);
        MotEvent_Sound(0x12, o, 2, 3, speed);
        MotEvent_Attack(0x10, o, 0, 0x7E, speed);
        MotEvent_Attack(0x16, o, 3, 0, speed);
        break;
    case 0x154:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x30, o, 0, speed);
        MotEvent_Footstep(0x50, o, 0, speed);
        MotEvent_Footstep(0x6A, o, 0, speed);
        break;
    case 0x155:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Footstep(0x5A, o, 0, speed);
        MotEvent_Footstep(0x7E, o, 0, speed);
        MotEvent_Footstep(0x94, o, 0, speed);
        break;
    case 0x156:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x56, o, 0, speed);
        MotEvent_Footstep(0x68, o, 0, speed);
        MotEvent_Footstep(0x88, o, 0, speed);
        MotEvent_Footstep(0xA2, o, 0, speed);
        break;
    case 0x157:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x32, o, 0, speed);
        MotEvent_Footstep(0x62, o, 0, speed);
        MotEvent_Footstep(0x80, o, 0, speed);
        MotEvent_Footstep(0x94, o, 0, speed);
        MotEvent_Footstep(0xCC, o, 0, speed);
        break;
    case 0x158:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, o, 0, speed);
        break;
    case 0x159:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, o, 0, speed);
        break;
    case 0x15A:
    case 0x15B:
        if (o->unk54F == 0x39) {
            MotEvent_Attack(1, o, 0, 0xC8, speed);
            MotEvent_Attack(0x64, o, 3, 0, speed);
        }
        break;
    case 0x15C:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, o, 0, speed);
        break;
    case 0x15D:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, o, 0, speed);
        break;
    case 0x160:
        MotEvent_Footstep(0x14, o, 0, speed);
        break;
    case 0x164:
        MotEvent_Footstep(0xE, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x24, o, 0, speed);
        break;
    case 0x165:
        MotEvent_Footstep(0x30, o, 0, speed);
        break;
    case 0x169:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x56, o, 0, speed);
        break;
    case 0x36B:
        MotEvent_Footstep(0x38, o, 0, speed);
        break;
    case 0x36C:
        break;
    case 0x36D:
        MotEvent_Footstep(0x42, o, 0, speed);
        break;
    case 0x370:
        MotEvent_Footstep(0x25, o, 0, speed);
        MotEvent_Footstep(0x3E, o, 0, speed);
        break;
    case 0x371:
        break;
    case 0x372:
        MotEvent_Footstep(0x41, o, 0, speed);
        MotEvent_Footstep(0x57, o, 0, speed);
        break;
    case 0x375:
        MotEvent_Footstep(0x15, o, 0, speed);
        MotEvent_Footstep(0x3A, o, 0, speed);
        break;
    case 0x376:
        MotEvent_Footstep(0x40, o, 0, speed);
        MotEvent_Footstep(0x5C, o, 0, speed);
        break;
    case 0x377:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        break;
    case 0x378:
        MotEvent_Footstep(0x41, o, 0, speed);
        MotEvent_Footstep(0x5A, o, 0, speed);
        break;
    case 0x16D:
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x106, o, 0, speed);
        MotEvent_Footstep(0x120, o, 0, speed);
        break;
    case 0x16E:
        MotEvent_Footstep(0x26, o, 0, speed);
        MotEvent_Footstep(0x104, o, 0, speed);
        MotEvent_Footstep(0x122, o, 0, speed);
        break;
    case 0x172:
        MotEvent_Footstep(0x10, o, 0, speed);
        break;
    case 0x174:
        MotEvent_Footstep(2, o, 0, speed);
        break;
    case 0x19A:
        MotEvent_Footstep(0x28, o, 0, speed);
        break;
    case 0x19C:
    case 0x19F:
    case 0x1A1:
        MotEvent_Effect(0x28, o, 4, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x28, o, 0, 6, speed);
        break;
    case 0x19D:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x26, o, 0, speed);
        break;
    case 0x1A2:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x2D, o, 0, speed);
        break;
    case 0x1A3:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x2D, o, 0, speed);
        break;
    case 0x1A4:
        MotEvent_Footstep(0x12, o, 0, speed);
        break;
    case 0x1A5:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        break;
    case 0x1A6:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, o, 2, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, o, 0, 2, speed);
        break;
    case 0x1A7:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, o, 0, 6, speed);
        break;
    case 0x1AC:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x24, o, 0, speed);
        break;
    case 0x1B1:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x30, o, 0, speed);
        break;
    case 0x1B2:
        MotEvent_Footstep(0x1D, o, 0, speed);
        MotEvent_Footstep(0x2E, o, 0, speed);
        break;
    case 0x1B4:
        MotEvent_Footstep(0x1E, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        break;
    case 0x1B5:
        break;
    case 0x1B8:
        break;
    case 0x1BD:
        break;
    case 0x1BE:
        break;
    case 0x1D0:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x28, o, 0, speed);
        break;
    case 0x1D2:
        MotEvent_Footstep(0x26, o, 0, speed);
        MotEvent_Footstep(0x38, o, 0, speed);
        break;
    case 0x1D3:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x36, o, 0, speed);
        break;
    case 0x1D5:
        MotEvent_Footstep(0x26, o, 0, speed);
        MotEvent_Footstep(0x38, o, 0, speed);
        break;
    case 0x1D7:
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x3A, o, 0, speed);
        break;
    case 0x1D8:
        MotEvent_Footstep(2, o, 0, speed);
        MotEvent_Footstep(0x20, o, 0, speed);
        break;
    case 0x1D9:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x2A, o, 0, speed);
        break;
    case 0x1DB:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, o, 2, 0, speed);
        MotEvent_Effect(0, o, 5, 0x19, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, o, 0, 2, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x48, o, 0, 3, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x70, o, 0, 0x18, speed);
        break;
    case 0x1DC:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x2A, o, 0, speed);
        break;
    case 0x1DD:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        break;
    case 0x3A3:
        emit_position_audio_event_on_frame_crossing_candidate(0x6E, o, 0xB7, speed);
        break;
    case 0xEB:
        MotEvent_Footstep(0x16, o, 0, speed);
        break;
    case 0xEC:
        MotEvent_Footstep(0xC, o, 0, speed);
        break;
    case 0x108:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, o, 0, 1, speed);
        MotEvent_Sound(0x12, o, 2, 3, speed);
        MotEvent_Attack(0x12, o, 2, 0, speed);
        MotEvent_Attack(0x1C, o, 3, 0, speed);
        break;
    case 0x109:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, o, 0, 1, speed);
        MotEvent_Sound(0x10, o, 2, 3, speed);
        MotEvent_Attack(0x12, o, 2, 0, speed);
        MotEvent_Attack(0x1C, o, 3, 0, speed);
        break;
    case 0x10A:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, o, 0, 1, speed);
        MotEvent_Sound(0x14, o, 2, 3, speed);
        MotEvent_Attack(0x12, o, 2, 0, speed);
        MotEvent_Attack(0x1C, o, 3, 0, speed);
        break;
    case 0x10C:
        MotEvent_Footstep(0x1A, o, 0, speed);
        break;
    case 0x10D:
        MotEvent_Footstep(0x1A, o, 0, speed);
        break;
    case 0x10E:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0, o, 0, 0x11, speed);
        break;
    case 0x10F:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0, o, 0, 0x11, speed);
        break;
    case 0x110:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0, o, 0, 0x11, speed);
        break;
    case 0x115:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, o, 0, 1, speed);
        MotEvent_Sound(0xE, o, 2, 3, speed);
        MotEvent_Attack(0xE, o, 2, 0, speed);
        MotEvent_Attack(0x14, o, 3, 0, speed);
        break;
    case 0x116:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, o, 0, 1, speed);
        MotEvent_Sound(0xE, o, 2, 3, speed);
        MotEvent_Attack(0xE, o, 2, 0, speed);
        MotEvent_Attack(0x14, o, 3, 0, speed);
        break;
    case 0x117:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, o, 0, 1, speed);
        MotEvent_Sound(0xE, o, 2, 3, speed);
        MotEvent_Attack(0xE, o, 2, 0, speed);
        MotEvent_Attack(0x14, o, 3, 0, speed);
        break;
    case 0x119:
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 0, speed);
        break;
    case 0x11A:
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x32, o, 0, speed);
        break;
    case 0x346:
        MotEvent_Footstep(0x1E, o, 0, speed);
        MotEvent_Footstep(0x32, o, 0, speed);
        break;
    case 0x348:
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x40, o, 0, speed);
        break;
    case 0x349:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    case 0x350:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x32, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        break;
    case 0x1F9:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x26, o, 0, speed);
        break;
    case 0x1FB:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x30, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        break;
    case 0x1FF:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x56, o, 0, speed);
        break;
    case 0x200:
        MotEvent_Footstep(4, o, 0, speed);
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        break;
    case 0x201:
        MotEvent_Footstep(0x130, o, 0, speed);
        break;
    case 0x205:
        MotEvent_Footstep(0x1E, o, 0, speed);
        MotEvent_Footstep(0x54, o, 0, speed);
        break;
    case 0x206:
        MotEvent_Footstep(0x1E, o, 0, speed);
        MotEvent_Footstep(0x54, o, 0, speed);
        break;
    case 0x207:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Sound(0x1E, o, 2, 8, speed);
        MotEvent_Footstep(0x20, o, 0, speed);
        break;
    case 0x208:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        break;
    case 0x209:
        MotEvent_Footstep(0x12, o, 0, speed);
        MotEvent_Footstep(0x4A, o, 0, speed);
        break;
    case 0x20A:
        MotEvent_Footstep(0xA, o, 0, speed);
        MotEvent_Sound(0x1C, o, 2, 8, speed);
        MotEvent_Footstep(0x1E, o, 0, speed);
        break;
    case 0x20B:
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Sound(0x1E, o, 2, 0xA, speed);
        break;
    case 0x20C:
        MotEvent_Sound(0x1E, o, 2, 0xA, speed);
        MotEvent_Footstep(0x1E, o, 0, speed);
        MotEvent_Footstep(0x62, o, 0, speed);
        break;
    case 0x20D:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Sound(0x12, o, 2, 8, speed);
        MotEvent_Footstep(0x2E, o, 0, speed);
        break;
    case 0x20E:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Sound(0x20, o, 2, 0xA, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        break;
    case 0x20F:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Sound(0x12, o, 2, 0xA, speed);
        MotEvent_Footstep(0x5A, o, 0, speed);
        break;
    case 0x210:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Sound(0xC, o, 2, 8, speed);
        MotEvent_Footstep(0x28, o, 0, speed);
        break;
    case 0x211:
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x56, o, 0, speed);
        break;
    case 0x212:
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x5A, o, 0, speed);
        break;
    case 0x213:
        MotEvent_Footstep(0xE, o, 0, speed);
        MotEvent_Sound(0x1E, o, 2, 8, speed);
        MotEvent_Footstep(0x20, o, 0, speed);
        break;
    case 0x214:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        break;
    case 0x215:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x4A, o, 0, speed);
        break;
    case 0x216:
        MotEvent_Footstep(0xE, o, 0, speed);
        MotEvent_Sound(0x20, o, 2, 8, speed);
        MotEvent_Footstep(0x22, o, 0, speed);
        break;
    case 0x21A:
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Footstep(0x4A, o, 0, speed);
        break;
    case 0x21B:
        MotEvent_Footstep(0x44, o, 0, speed);
        MotEvent_Footstep(0x78, o, 0, speed);
        break;
    case 0x21C:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x22, o, 0, speed);
        break;
    case 0x21D:
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x28, o, 0, speed);
        break;
    case 0x21E:
        MotEvent_Footstep(0x96, o, 0, speed);
        MotEvent_Footstep(0xA2, o, 0, speed);
        break;
    case 0x222:
        MotEvent_Footstep(0x64, o, 0, speed);
        MotEvent_Sound(0x2C, o, 0, 6, speed);
        break;
    case 0x223:
        MotEvent_Footstep(0x54, o, 0, speed);
        break;
    case 0x229:
        MotEvent_Footstep(0x64, o, 0, speed);
        break;
    case 0x22A:
        MotEvent_Footstep(0xC, o, 0, speed);
        break;
    case 0x22E:
        MotEvent_Footstep(0x40, o, 0, speed);
        MotEvent_Footstep(0x60, o, 0, speed);
        break;
    case 0x234:
        MotEvent_Sound(0x1A, o, 2, 8, speed);
        MotEvent_Sound(0x94, o, 0, 6, speed);
        MotEvent_Sound(0x94, o, 2, 0xC, speed);
        MotEvent_Sound(0xE8, o, 2, 0xC, speed);
        MotEvent_Sound(0x136, o, 2, 0xC, speed);
        MotEvent_Sound(0x162, o, 2, 0xC, speed);
        MotEvent_Sound(0x1A8, o, 2, 0xC, speed);
        MotEvent_Sound(0x1DA, o, 2, 0xC, speed);
        MotEvent_Footstep(0x1F6, o, 4, speed);
        MotEvent_Footstep(0x23A, o, 4, speed);
        break;
    case 0x235:
        MotEvent_Footstep(0x12A, o, 0, speed);
        MotEvent_Footstep(0xA, o, 4, speed);
        MotEvent_Footstep(0x3E, o, 4, speed);
        break;
    case 0x236:
        MotEvent_Footstep(0x5C, o, 0, speed);
        break;
    case 0x237:
        MotEvent_Sound(0x1E, o, 2, 8, speed);
        MotEvent_Sound(0x94, o, 0, 6, speed);
        MotEvent_Sound(0x94, o, 2, 0xC, speed);
        MotEvent_Sound(0xD8, o, 2, 0xC, speed);
        MotEvent_Sound(0x112, o, 2, 0xC, speed);
        MotEvent_Footstep(0x1A6, o, 0, speed);
        break;
    case 0x246:
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 0, speed);
        break;
    case 0x247:
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Footstep(0x54, o, 0, speed);
        MotEvent_Footstep(0x7C, o, 3, speed);
        MotEvent_Footstep(0xA2, o, 0, speed);
        break;
    case 0x248:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x3E, o, 0, speed);
        break;
    case 0x249:
        MotEvent_Footstep(0x20, o, 0, speed);
        MotEvent_Footstep(0x64, o, 0, speed);
        MotEvent_Footstep(0x84, o, 0, speed);
        MotEvent_Footstep(0xAE, o, 0, speed);
        MotEvent_Footstep(0xCC, o, 0, speed);
        break;
    case 0x24A:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        break;
    case 0x24B:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        break;
    case 0x24D:
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Sound(0x72, o, 2, 0xC, speed);
        MotEvent_Sound(0xB2, o, 2, 0xC, speed);
        MotEvent_Sound(0xEA, o, 2, 0xC, speed);
        MotEvent_Sound(0x112, o, 2, 0xC, speed);
        break;
    case 0x24E:
        MotEvent_Footstep(2, o, 4, speed);
        MotEvent_Footstep(0x38, o, 4, speed);
        MotEvent_Sound(0x6E, o, 2, 0xC, speed);
        MotEvent_Sound(0x94, o, 2, 0xC, speed);
        MotEvent_Footstep(0xCC, o, 0, speed);
        MotEvent_Footstep(0xF2, o, 0, speed);
        MotEvent_Footstep(0x12A, o, 0, speed);
        MotEvent_Footstep(0x146, o, 0, speed);
        break;
    case 0x253:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Footstep(0x13, o, 0, speed);
        break;
    case 0x254:
        MotEvent_Footstep(0x10, o, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, o, 0, 1, speed);
        MotEvent_Sound(0x14, o, 2, 3, speed);
        MotEvent_Attack(0x12, o, 2, 0, speed);
        MotEvent_Attack(0x22, o, 3, 0, speed);
        break;
    case 0x255:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, o, 0, 1, speed);
        MotEvent_Sound(0x14, o, 2, 3, speed);
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Attack(0x14, o, 2, 0, speed);
        MotEvent_Attack(0x20, o, 3, 0, speed);
        break;
    case 0x256:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x5E, o, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x18, o, 0, 1, speed);
        MotEvent_Sound(0x18, o, 2, 3, speed);
        MotEvent_Effect(0x1E, o, 3, 0x12, 0, speed);
        MotEvent_Attack(0x1A, o, 2, 0, speed);
        MotEvent_Attack(0x26, o, 3, 0, speed);
        break;
    case 0x257:
        MotEvent_Footstep(0xA, o, 0, speed);
        break;
    case 0x258:
        MotEvent_Footstep0(0x10, o, 0, speed);
        MotEvent_Footstep0(0x26, o, 0, speed);
        break;
    case 0x259:
        MotEvent_Footstep0(0x14, o, 0, speed);
        MotEvent_Footstep0(0x28, o, 0, speed);
        break;
    case 0x25A:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x5E, o, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x22, o, 0, 1, speed);
        MotEvent_Sound(0x22, o, 2, 3, speed);
        MotEvent_Attack(0x24, o, 2, 0, speed);
        MotEvent_Attack(0x2A, o, 3, 0, speed);
        break;
    case 0x25B:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x5E, o, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x24, o, 0, 1, speed);
        MotEvent_Sound(0x24, o, 2, 3, speed);
        MotEvent_Attack(0x26, o, 2, 0, speed);
        MotEvent_Attack(0x2C, o, 3, 0, speed);
        break;
    case 0x25C:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x5E, o, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x22, o, 0, 1, speed);
        MotEvent_Sound(0x22, o, 2, 3, speed);
        MotEvent_Attack(0x24, o, 2, 0, speed);
        MotEvent_Attack(0x2A, o, 3, 0, speed);
        break;
    case 0x25D:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x2C, o, 0, speed);
        break;
    case 0x25E:
        MotEvent_Footstep(0x23, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        break;
    case 0x25F:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        break;
    case 0x263:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 0, speed);
        break;
    case 0x266:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 0, speed);
        break;
    case 0x268:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x22, o, 0, speed);
        break;
    case 0x269:
        MotEvent_Footstep(0x12, o, 0, speed);
        MotEvent_Footstep(0x2B, o, 0, speed);
        break;
    case 0x26B:
        MotEvent_Footstep(0x24, o, 0, speed);
        break;
    case 0x2D5:
        MotEvent_Footstep(0x23, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 0, speed);
        break;
    case 0x2D6:
        MotEvent_Footstep(0x2E, o, 0, speed);
        break;
    case 0x2D7:
        MotEvent_Footstep(0x32, o, 0, speed);
        MotEvent_Footstep(0x54, o, 0, speed);
        MotEvent_Footstep(0x66, o, 0, speed);
        MotEvent_Footstep(0x7A, o, 0, speed);
        break;
    case 0x2D8:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x8A, o, 3, speed);
        MotEvent_Footstep(0xC4, o, 3, speed);
        break;
    case 0x2D9:
        MotEvent_Footstep(0x18, o, 3, speed);
        MotEvent_Footstep(0x6E, o, 3, speed);
        break;
    case 0x2E1:
        MotEvent_Footstep(0x18, o, 3, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Footstep(0x4A, o, 0, speed);
        break;
    case 0x2DD:
        MotEvent_Footstep(0x30, o, 0, speed);
        MotEvent_Footstep(0x4B, o, 0, speed);
        break;
    case 0x2DE:
        MotEvent_Footstep(2, o, 4, speed);
        MotEvent_Footstep(0x4C, o, 4, speed);
        break;
    case 0x2DF:
        MotEvent_Footstep(0x18, o, 4, speed);
        break;
    case 0x2E3:
        MotEvent_Footstep(0x3A, o, 0, speed);
        break;
    case 0x2F8:
        MotEvent_Footstep(0xF, o, 0, speed);
        MotEvent_Footstep(0x14, o, 0, speed);
        break;
    case 0x302:
        MotEvent_Footstep(0xA, o, 0, speed);
        MotEvent_Footstep(0x20, o, 0, speed);
        MotEvent_Footstep(0x30, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        break;
    case 0x303:
        MotEvent_Footstep(0xA, o, 0, speed);
        MotEvent_Footstep(0x20, o, 0, speed);
        MotEvent_Footstep(0x30, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        break;
    case 0x305:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Footstep(0x50, o, 0, speed);
        break;
    case 0x306:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Footstep(0x50, o, 0, speed);
        break;
    case 0x307:
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        break;
    case 0x308:
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        break;
    case 0x309:
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        MotEvent_Footstep(0x68, o, 0, speed);
        MotEvent_Footstep(0x8A, o, 0, speed);
        MotEvent_Footstep(0xAC, o, 0, speed);
        break;
    case 0x30A:
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        MotEvent_Footstep(0x68, o, 0, speed);
        MotEvent_Footstep(0x88, o, 0, speed);
        MotEvent_Footstep(0xAC, o, 0, speed);
        break;
    case 0x30B:
        MotEvent_Footstep(0x24, o, 0, speed);
        break;
    case 0x30E:
        MotEvent_Footstep(0x14E, o, 0, speed);
        MotEvent_Footstep(0x178, o, 0, speed);
        MotEvent_Sound(0x3E, o, 0, 6, speed);
        break;
    case 0x318:
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x60, o, 0, speed);
        MotEvent_Footstep(0x7D, o, 0, speed);
        break;
    case 0x319:
        MotEvent_Footstep(0x3C, o, 0, speed);
        MotEvent_Footstep(0x3F, o, 0, speed);
        break;
    case 0x355:
        MotEvent_Footstep(0x19, o, 0, speed);
        break;
    case 0x357:
        MotEvent_Footstep(0x19, o, 0, speed);
        break;
    case 0x358:
        MotEvent_Footstep(0x14, o, 0, speed);
        break;
    case 0x35A:
        MotEvent_Footstep(0x54, o, 0, speed);
        break;
    case 0x364:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x32, o, 0, speed);
        MotEvent_Footstep(0xA, o, 0, speed);
        MotEvent_Footstep(0x96, o, 0, speed);
        MotEvent_Footstep(0xAA, o, 0, speed);
        MotEvent_Footstep(0xD5, o, 0, speed);
        MotEvent_Footstep(0xE4, o, 0, speed);
        MotEvent_Footstep(0xFD, o, 0, speed);
        MotEvent_Footstep(0x195, o, 0, speed);
        MotEvent_Footstep(0x1B5, o, 0, speed);
        break;
    case 0x379:
        MotEvent_Footstep(0x1E, o, 0, speed);
        MotEvent_Footstep(0x2E, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 0, speed);
        MotEvent_Footstep(0x6C, o, 0, speed);
        MotEvent_Footstep(0x78, o, 0, speed);
        MotEvent_Footstep(0x9E, o, 0, speed);
        MotEvent_Footstep(0xB0, o, 0, speed);
        break;
    case 0x37A:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x26, o, 0, speed);
        MotEvent_Sound(0, o, 2, 3, speed);
        MotEvent_Footstep(0x86, o, 0, speed);
        MotEvent_Footstep(0xBC, o, 0, speed);
        break;
    case 0x37B:
        MotEvent_Sound(0, o, 2, 3, speed);
        break;
    case 0x37F:
        MotEvent_Sound(0, o, 2, 1, speed);
        break;
    case 0x380:
        MotEvent_Footstep(0x154, o, 0, speed);
        MotEvent_Footstep(0x180, o, 0, speed);
        MotEvent_Sound(0x4A, o, 0, 6, speed);
        break;
    case 0x381:
        MotEvent_Footstep(0xD7, o, 0, speed);
        MotEvent_Footstep(0xEE, o, 0, speed);
        MotEvent_Footstep(0x129, o, 0, speed);
        MotEvent_Footstep(0x139, o, 0, speed);
        break;
    case 0x382:
        MotEvent_Footstep(0xD, o, 0, speed);
        MotEvent_Footstep(0x7F, o, 0, speed);
        MotEvent_Footstep(0x150, o, 0, speed);
        break;
    case 0x383:
        MotEvent_Sound(0, o, 0, 5, speed);
        break;
    case 0x385:
        MotEvent_Footstep(0x26, o, 0, speed);
        break;
    case 0x386:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Sound(0x24, o, 2, 3, speed);
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x4C, o, 0, speed);
        break;
    case 0x38E:
        MotEvent_Footstep(0x1C, o, 0, speed);
        break;
    case 0x97:
        MotEvent_Footstep(0x4C, o, 0, speed);
        MotEvent_Footstep(0x86, o, 0, speed);
        MotEvent_Footstep(0x96, o, 0, speed);
        break;
    case 0xAA:
        MotEvent_Footstep(0x19, o, 0, speed);
        MotEvent_Footstep(0x2E, o, 0, speed);
        MotEvent_Footstep(0x96, o, 0, speed);
        MotEvent_Footstep(0xAC, o, 0, speed);
        break;
    case 0xB2:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Footstep(0x96, o, 0, speed);
        MotEvent_Footstep(0xAC, o, 0, speed);
        break;
    case 0xBA:
        MotEvent_Footstep(0xBC, o, 0, speed);
        MotEvent_Footstep(0xFC, o, 0, speed);
        break;
    case 0x399:
        MotEvent_Sound(0xE, o, 2, 8, speed);
        break;
    case 0x39A:
        MotEvent_Sound(0xA, o, 2, 8, speed);
        MotEvent_Sound(0x26, o, 2, 0xC, speed);
        break;
    case 0x39B:
        MotEvent_Sound(0xA, o, 2, 8, speed);
        MotEvent_Sound(0x26, o, 2, 0xC, speed);
        break;
    case 0x39E:
        MotEvent_Footstep(4, o, 0, speed);
        break;
    case 0x18D:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x1E, o, 0, 4, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x20, o, 0, 4, speed);
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, o, 2, 0, speed);
        break;
    case 0x18E:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, o, 0, 2, speed);
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, o, 3, 0, speed);
        break;
    case 0x190:
        break;
    case 0x191:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, o, 0, 0x19, speed);
        break;
    case 0x192:
        create_actor_effect_callback_after_resource_frame_crossing_candidate(0, o, 0, speed);
        if (D_006E5940[(u16)o->unkCA8].flags & 0x20) {
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, o, 0, 7, speed);
        }
        break;
    case 0x193:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, o, 0, 0x18, speed);
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0x22, o, 5, 0, speed);
        break;
    }
    dispatch_additional_bank_one_motion_audio_and_effect_schedules_candidate(o, speed);
}

/* Starts motion on every layer the set has (from start, blending over blend frames) and notes
   it in each layer. */
void initialize_each_bank_track_and_store_motion_selector_candidate(DrawObjFull *o, MotionSet *ms, s32 motion, f32 start, f32 blend) {
    u32 i;

    for (i = 0; i < ms->nlayers; i++) {
        configure_actor_animation_track_candidate(o, ms, motion, i, start, blend);
        ((ObjLayer *)((u8 *)o + i * 0x20 + 0x1E4))->motion = motion;
    }
}

/* A frame of o's motion with two layers at speed: both layers advance, layer 0 is mixed in by
   its blend position, and the pose is rebuilt; the result is layer 0's. */
u8 tick_related_actor_blended_motion(DrawObjFull *o, f32 speed) {
    u8 r;

    dispatch_actor_category_cleanup_candidate(o, speed);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, speed, 1);
    advance_actor_animation_track_and_extract_motion_candidate(o, 1, speed);
    r = advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, speed, 0);
    blend_actor_primary_and_secondary_channel_nodes_candidate(o, 0, ((ObjLayer *)&o->unk1E4)->blendPos, 1.0f - ((ObjLayer *)&o->unk1E4)->blendPos);
    consume_model_root_translation_delta(o, *(ObjAnim **)o->model);
    return r;
}

/* Starts motion set ms on anim's layer 0 at frame start and fills layer l: the start, the
   motion's length, its loop frame (not below 0) and loop flag. */
void initialize_scalar_frame_record_bind(void *anim, ObjLayer *l, s32 ms, f32 start) {
    l->start = start;
    flSetMotionEx(anim, ms, 0);
    func_00192BD0(anim, l->start, 0);
    l->unk4 = flGetMotionSetTime(ms);
    l->unkC = flGetMotionSetLoopInfo(ms, &l->unk8);
    if (l->unk8 < 0.0f) {
        l->unk8 = 0.0f;
    }
}

/* The same as tick_related_actor_blended_motion. */
u8 tick_related_actor_blended_motion_and_consume_root_delta_candidate_00580E50(DrawObjFull *o, f32 speed) {
    u8 r;

    dispatch_actor_category_cleanup_candidate(o, speed);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, speed, 1);
    advance_actor_animation_track_and_extract_motion_candidate(o, 1, speed);
    r = advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, speed, 0);
    blend_actor_primary_and_secondary_channel_nodes_candidate(o, 0, ((ObjLayer *)&o->unk1E4)->blendPos, 1.0f - ((ObjLayer *)&o->unk1E4)->blendPos);
    consume_model_root_translation_delta(o, *(ObjAnim **)o->model);
    return r;
}
