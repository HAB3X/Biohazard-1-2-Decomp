/* GAME.BIN: starting characters' motions by id (0x2000s: the common ones), with the variants
   for their condition and for carrying a heavy weapon. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "motion.h"
#include "model.h"
#include "gamedecl.h"

/* A motion reference: which set and entry, and two more numbers. */
typedef struct {
    s16 v[4];
} MotRef;

/* (0x44 bytes each, by DrawObjFull.unkCA8) */
typedef struct {
    u8 heavy;           /* 0x00: (1) a weapon with its own walk */
    u8 unk1[0x43];
} WeaponMot;

/* The motion state that a temporary start must not change (0x204-0x223). */
typedef struct {
    u32 w[8];
} MotState;

/* A motion reference unpacked (Char_UnpackMotionRef). */
typedef struct {
    s8 set;             /* 0x0: which of the character's motion sets */
    u8 unk1;
    s8 unk2;            /* 0x2: (nonzero) or_packed_low_and_high_nibbles_into_two_primary_animation_channel_flags_candidate */
    s8 unk3;            /* 0x3: its D_006E7C30 entry */
    s8 unk4;            /* 0x4: its D_006E7C50 entry (the move per frame) */
    u8 unk5;            /* 0x5 */
    u8 unk6;            /* 0x6 */
    u8 pad7;
    s16 frame1;         /* 0x8: layer 1's (and 2-4's) motion */
    s16 frame0;         /* 0xA: layer 0's */
} MotInfo;              /* 0xC */

/* A move: its distance and its length in frames. */
typedef struct {
    f32 v[4];
    s32 frames;         /* 0x10 */
} MotMove;

typedef struct {
    f32 v[4];
} Vec4;

/* A character's motion layer (0x20 bytes from 0x1E4; cf. objmot.c's ObjLayer). */
typedef struct {
    f32 frame;          /* 0x00 */
    f32 end;            /* 0x04: the frame it ends on */
    f32 begin;          /* 0x08: the frame it began on */
    u8 unkC[0x20 - 0xC];
} MotLayer;

typedef struct {
    u8 unk0[0x1E4];
    MotLayer l[2];      /* 0x1E4 */
} MotLayers2;

#define LAYER(o, i) (((MotLayers2 *)(o))->l[i])

/* Effect events: 0 a muzzle (D_006D5C40[c]'s offset from bone b), 1 ..., 2 at its feet,
   3/6 by b, 4/5 the weapon in hand's. */
typedef struct {
    f32 ry;
    f32 rx;
    f32 dy;
    f32 ofs[3];
} MuzzleDef;            /* 0x18 */

typedef struct {
    u8 unk0[0x1C];
    u8 *obj;            /* 0x1C */
    u8 unk20[0x3C - 0x20];
} HeldItem;

/* The fields Char_TakeStepMove reads: layer 0's play state and the move per frame. */
typedef struct {
    u8 unk0[0x1E4];
    f32 pos;            /* 0x1E4: layer 0's frame */
    f32 unk1E8;
    f32 end;            /* 0x1EC: its last frame */
    u8 unk1F0;
    s8 flags;           /* 0x1F1 */
    u16 motion;         /* 0x1F2 */
    u8 unk1F4[0x4EC - 0x1F4];
    f32 move;           /* 0x4EC */
    u8 unk4F0[0xCE4 - 0x4F0];
    f32 start;          /* 0xCE4 */
} StepView;

/* A shot (0x1F0 bytes, pool D_003BD5B0): what a fired weapon sends out, run by Shot_Update. */
typedef struct Shot {
    s8 active;          /* 0x00 */
    u8 unk1;
    u8 type;            /* 0x02: 9 */
    u8 item;            /* 0x03: the weapon (D_003967D0) */
    u8 kind;            /* 0x04: how it flies (Shot_Update's cases) */
    s8 weapon;          /* 0x05: (kind 0xF) its weapon (D_006E5940) */
    u8 index;           /* 0x06: in the pool */
    u8 unk7[0x12 - 0x7];
    s16 life;           /* 0x12: frames left (-1: until it ends itself) */
    void *update;       /* 0x14 */
    void *draw;         /* 0x18 */
    struct Shot *next;  /* 0x1C */
    struct Shot *prev;  /* 0x20 */
    u8 unk24[4];
    DrawObjFull *owner; /* 0x28: who fired it */
    u8 unk2C[4];
    u8 unk30;           /* 0x30 */
    u8 unk31;           /* 0x31: 0x40 less the shots free */
    u8 unk32[0x38 - 0x32];
    f32 pos[3];         /* 0x38 */
    u8 unk44[0x50 - 0x44];
    Mat44 mtx;          /* 0x50 */
    s16 rot[4];         /* 0x90 */
    u8 unk98[0xC0 - 0x98];
    s32 unkC0;          /* 0xC0 */
    s32 unkC4;          /* 0xC4 */
    s32 unkC8;          /* 0xC8 */
    u8 unkCC[0x1F0 - 0xCC];
} Shot;

typedef struct {
    s16 v[4];
} Rot4;

/* Fields of the room's items (0x3C bytes, D_003967D0) and the weapons (0x44, D_006E5940) read through their own
   symbols. */
typedef struct {
    u8 *obj;            /* the item's thing (its muzzle at 0x200, its matrix at 0x1C0) */
    u8 pad[0x3C - 4];
} ItemObjRef;

typedef struct {
    u8 v;               /* 0x06: the sound it fires with */
    u8 pad[0x44 - 1];
} WeaponSound;

extern WeaponMot D_006E5944[];
extern MotRef D_006F2780[];     /* the motions */
extern u16 D_006F26D0[];        /* ids 0x1nnn: one motion each */
extern u16 *D_006F1980[];       /* ids 0x2nnn: per weapon kind, four (by condition) each */
extern u16 D_006F2250[][4];     /* ids 0x3nnn: four (by condition) each */
extern s32 *D_006E7C30[];       /* per character */
extern MotMove **D_006E7C50[];  /* per character */
extern f32 D_0023A8E0;
extern MuzzleDef D_006D5C40[];
extern HeldItem D_003967D0[];
extern u8 D_006E5940[];         /* (WeaponMot entries, flags first) */
extern ItemObjRef D_003967EC[];
extern WeaponSound D_006E5946[];

s32 override_actor_motion_for_flag80_candidate(DrawObjFull *o);
void Char_ApplyMotionRef(DrawObjFull *o, MotRef *m, f32 a, f32 b);
void or_packed_low_and_high_nibbles_into_two_primary_animation_channel_flags_candidate(DrawObjFull *o, s32 a);
s32 configure_actor_animation_track_candidate(DrawObjFull *o, void *ms, s32 motion, u16 layer, f32 start, f32 blend);
void *memset(void *p, s32 c, u32 n);
DrawObjFull *Char_Get(u8 a, u8 b);
void flmatCopy(f32 *dst, const f32 *src);
void copy_track_specific_model_node_transforms_to_secondary_bank_candidate(DrawObjFull *o, u16 layer);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void request_actor_surface_sound_with_random_variant_and_optional_second_layer_candidate(DrawObjFull *o, s8 se);
void request_class_zero_actor_sound_from_identity_bank_candidate(DrawObjFull *o, s32 se);
void request_class_one_actor_sound_in_bank_thirteen_candidate(DrawObjFull *o, s32 se);
void request_resource_qualified_actor_sound_or_class_one_event_remap_candidate(DrawObjFull *o, u16 se);
void expire_resource_visual_task_when_timer_or_owner_action_gate_fails_candidate(void);
void emit_model_node_audio_selected_by_kind_and_surface_table_candidate(DrawObjFull *o, s32 a);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, u8 a, s32 b);
void Shot_Fire(DrawObjFull *o, Mat44 *m, f32 *pos, u8 item);
void select_actor_weapon_wmd_channel_set_and_reset_curve_completion_candidate(DrawObjFull *o, s32 a);
void flmatMakeScale(f32 x, f32 y, f32 z, Mat44 *m);
void flmatInit(Mat44 *m);
void flmatSetXYZ33(f32 rx, f32 ry, f32 rz, Mat44 *m);
void flmatGetTrans(f32 *out, const Mat44 *m);
void flmatMul2(Mat44 *a, const Mat44 *b);
void flmatCopy33(Mat44 *dst, void *src);
void dispatch_actor_contact_effect_type_to_bounded_emission_helpers_candidate(s32 a, Mat44 *m, f32 *pos, s32 b);
void construct_random_quarter_turn_surface_mark_unless_actor_below_type81_surface_candidate(DrawObjFull *o);
void Player_PutAwayHandItem(DrawObjFull *o);
void allocate_room_gated_owner_effect_type10_variant_candidate(DrawObjFull *o, s32 b);
void spawn_actor_surface_height_effects_by_mode_candidate(DrawObjFull *o, s32 b);
void construct_resource22_effect_only_in_scenario18_region43_or44(f32 *pos);
void construct_type7_local_flight_effect_from_mapped_style_and_matrix_y_axis_bearing(DrawObjFull *o, void *mtx, s32 n);
void *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void follow_owner_point_1f0_and_initialize_class_dependent_effect_sound_once(void *e);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void func_00341EB0(void);       /* (SUBMAIN.BIN) the shot's draw */
Shot *func_00551E30(s32 last);
u32 *ItemSlot_GetInfo(u8 i);    /* (an ItemInfo: its flags first) */
void Shot_Update(Shot *s);
void clear_pose_work_active_and_render_flags_then_return_pool_record(Shot *s);
void enable_pose_work_render_flag_on_initial_update_only(Shot *s);
void replace_resource_pose_descriptor_after_initial_visible_phase_or_end_contact_effect(Shot *s);
void follow_linked_resource_pose_until_contact_loss_or_owner_stop_flag(Shot *s);
void advance_forward_falling_pose_effect_and_request_owner_sound_on_floor_contact(Shot *s);
void launch_pose_arc_toward_selected_actor_then_emit_four_landing_children(Shot *s);
void func_005531F0(Shot *s);
void func_00553300(Shot *s);
void func_00553390(Shot *s);
void func_005534E0(Shot *s);
void func_00553990(Shot *s);
void func_005539F0(Shot *s);
void func_00553E80(Shot *s);
void func_00553EF0(Shot *s);
void advance_fifty_unit_pose_projectile_then_select_contact_replacement_and_release(Shot *s);
void launch_owner_state_dependent_pose_work_then_release_below_floor(Shot *s);
void spawn_effect55_and_scene_position_response_then_count_down_hidden_pose_work(Shot *s);
void create_secondary_follow_work_then_walk_pose_on_floor_with_fixed_offset(Shot *s);

/* The motion for id (0x1000s: plain, 0x2000s: by weapon and condition, 0x3000s: by
   condition; the condition is 3 when poisoned or bleeding, 0 with status 0x20). */
MotRef *Char_GetMotionRef(DrawObjFull *o, s32 id) {
    u16 n;
    u8 cond = o->unkB9B;
    u16 *tbl;
    u16 x;

    if (o->unkBA0 & VER(0x18, 0x8)) {
        cond = 3;
    }
    if (o->unkBA0 & VER(0x20, 0x40)) {
        cond = 0;
    }
    x = id;
    n = x & 0xFFF;
    switch ((u16)((x & 0xF000) >> 12)) {
    default:
        return D_006F2780;
    case 1:
        return &D_006F2780[D_006F26D0[n]];
    case 2:
        if ((u16)o->unkCA8 != 0) {
            tbl = D_006F1980[D_006E5944[(u16)o->unkCA8].heavy];
        } else {
            tbl = D_006F1980[0];
        }
        return &D_006F2780[tbl[n * 4 + cond]];
    case 3:
        return &D_006F2780[D_006F2250[n][cond]];
    }
}

/* Starts motion id on o (a and b: the blend and the start frame, it seems). */
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b) {
    MotState save;
    MotRef m;
    s16 alt;
    s32 flags = o->unkBA4;

    if ((o->unkBA0 & 0x80) && override_actor_motion_for_flag80_candidate(o) != 0) {
        return;
    }
    o->unkB9C = o->unkB9B;
    if (o->unkBA0 & 8) {
        o->unkB9C = 3;
    }
    o->unk520 = id;
    switch (id) {
    case 0x2050:
    case 0x2051:
        if (D_006E5944[(u16)o->unkCA8].heavy == 1 && o->unkB9B < 2) {
            m = *Char_GetMotionRef(o, (u16)id);
            Char_ApplyMotionRef(o, &m, a, b);
            if (flags & 2) {
                o->unkBA4 |= 2;
            }
            Char_StartMotion(o, 0x2002, 0.0f, 10.0f);
            o->unk204[0xC] = 1;
            o->unk520 = id;
            return;
        }
        if (o->unkB9B == 1) {
            save = *(MotState *)o->unk204;
            o->unkB9B = 0;
            alt = id == 0x2050 ? 0x200C : 0x200D;
            m = *Char_GetMotionRef(o, (u16)alt);
            Char_ApplyMotionRef(o, &m, a, b);
            o->unkB9B = 1;
            if (((u16 *)&save)[7] == 0x82) {
                *(MotState *)o->unk204 = save;
                return;
            }
            m = *Char_GetMotionRef(o, (u16)id);
            if (flags & 2) {
                o->unkBA4 |= 2;
            }
            Char_ApplyMotionRef(o, &m, a, b);
            return;
        }
        m = *Char_GetMotionRef(o, (u16)id);
        Char_ApplyMotionRef(o, &m, a, b);
        return;
    case 0x2003:
        if (o->unkB98 == 5 && a < 1.0f && D_006E5944[(u16)o->unkCA8].heavy == 1 && o->unkB9B < 2) {
            m = *Char_GetMotionRef(o, (u16)id);
            Char_ApplyMotionRef(o, &m, 62.0f, b);
            return;
        }
        break;
    }
    m = *Char_GetMotionRef(o, (u16)id);
    Char_ApplyMotionRef(o, &m, a, b);
}

/* Unpacks motion reference m (set 0xF: the character's own entry, m's last number on). */
void Char_UnpackMotionRef(DrawObjFull *o, MotInfo *info, MotRef *m) {
    info->set = (((u8 *)m)[0] & 0xF0) >> 4;
    if (info->set == 0xF) {
        switch (o->type) {
        case 0:
            m = &D_006F2780[(u16)m->v[3] + o->unkB98];
            info->set = (((u8 *)m)[0] & 0xF0) >> 4;
            break;
        case 1:
            m = &D_006F2780[(u16)m->v[3] + o->unk4[0]];
            break;
        }
    }
    if (o->type == 1) {
        switch (info->set) {
        case 2:
        case 0xF:
            info->set = 1;
            break;
        }
    }
    info->unk3 = (((u8 *)m)[2] & 0xF0) >> 4;
    info->unk4 = ((u8 *)m)[2] & 0xF;
    info->unk2 = ((u8 *)m)[0] & 0xF;
    info->unk5 = (((u16)m->v[2] & 0xF000) >> 8) | (((u16)m->v[3] & 0xF000) >> 12);
    info->frame1 = (u16)m->v[2] & 0xFFF;
    info->frame0 = (u16)m->v[3] & 0xFFF;
    info->unk6 = ((u8 *)m)[3];
    info->unk2 = ((info->unk2 & 0xC) << 3) | ((info->unk2 & 3) << 1);
}

#pragma push

#pragma optimization_level 4

/* Copies the local matrices and scales of o's bones that motion layer layer moves into the
   second skeleton (model unk4). */

/* likely: Char_CopyLayerBones (high; copies the bones a motion layer moves to the second skeleton; not applied: a netwk comment names it, and the rename tool would add the symbol to netwk) */
void copy_track_specific_model_node_transforms_to_secondary_bank_candidate(DrawObjFull *o, u16 layer) {
    u8 i;
    Slot1468 *m;
    FlBone **src;
    FlBone **dst;

    m = (Slot1468 *)o->model;
    dst = (FlBone **)m->unk4;
    src = (FlBone **)m->unk0;
    if (*dst == NULL) {
        return;
    }
    for (i = 0; i < m->nblocks; i++) {
        if (layer == src[i]->layer) {
            flmatCopy(dst[i]->local[0], src[i]->local[0]);
            dst[i]->cur[0][0] = src[i]->cur[0][0];
            dst[i]->cur[0][1] = src[i]->cur[0][1];
            dst[i]->cur[0][2] = src[i]->cur[0][2];
        }
    }
}

#pragma pop

/* Notes (0xCE0, 0xCE1) which motion set a motion comes from: the shared or own (by unkB99),
   the character's (players: +2; NPCs: 10), or another character's (0xFF and its kind). */
void Char_NoteMotionSource(DrawObjFull *o, u8 set) {
    u8 a = 0;
    u8 b = 0;
    DrawObjFull *p;

    switch (set) {
    case 0:
    case 1:
        b = (u8)o->unkB99 != 0;
        break;
    case 2:
        switch (o->type) {
        case 0:
            b = o->unkB98 + 2;
            break;
        case 1:
            b = 10;
            break;
        }
        break;
    case 3:
    case 4:
    case 5:
        break;
    case 6:
    case 7:
    case 8:
        p = FIELD(o, DrawObjFull *, VER(0xB24, 0xB3C));
        if (p != NULL) {
            b = p->kind;
            a = 0xFF;
        }
        break;
    case 9:
    case 10:
    case 11:
        p = Char_Get(FIELD(o, u8, 0x148), FIELD(o, u8, 0x149));
        if (p != NULL) {
            b = p->kind;
            a = 0xFF;
        }
        break;
    case 12:
    case 13:
    case 14:
        p = Char_Get(FIELD(o, u8, 0x14A), FIELD(o, u8, 0x14B));
        if (p != NULL) {
            b = p->kind;
            a = 0xFF;
        }
        break;
    }
    o->unkCE0 = a;
    o->unkCE1 = b;
}

/* The motion set number set means for o: its own three, or those of another character. */
void *Char_GetMotionSet(DrawObjFull *o, s8 set) {
    void *r;
    DrawObjFull *p;

    Char_NoteMotionSource(o, set);
    switch (set) {
    case 0:
    case 1:
    case 2:
        r = o->motions[set];
        if (o->type == 1) {
            r = o->motions[1];
        }
        break;
    case 3:
    case 4:
    case 5:
        r = o->motions[(u32)(set - 3)];
        break;
    case 6:
    case 7:
    case 8:
        p = FIELD(o, DrawObjFull *, VER(0xB24, 0xB3C));
        if (p == NULL) {
            return NULL;
        }
        r = p->motions[(u32)(set - 6)];
        break;
    case 9:
    case 10:
    case 11:
        p = Char_Get(FIELD(o, u8, 0x148), FIELD(o, u8, 0x149));
        if (p == NULL) {
            return NULL;
        }
        r = p->motions[(u32)(set - 9)];
        break;
    case 12:
    case 13:
    case 14:
        p = Char_Get(FIELD(o, u8, 0x14A), FIELD(o, u8, 0x14B));
        if (p == NULL) {
            return NULL;
        }
        r = p->motions[(u32)(set - 12)];
        break;
    }
    return r;
}

/* Motion f's first slot in set's anims (the original adds index's offset to the set itself; File 2 also
   masks the slot to 15 bits). */
#ifdef VERSION_F2
#define MOT_SLOT(set, f) (*(u16 *)((u8 *)(set) + 0xFA4 + ((f) & 0x7FFF) * 2) & 0x7FFF)
#else
#define MOT_SLOT(set, f) (*(u16 *)((u8 *)(set) + 0xFA4 + ((f) & 0x7FFF) * 2))
#endif

/* The frame motion id's layer-0 (which 0) or layer-1 (1) motion loops back to (0 when it doesn't). */
f32 Char_GetMotionLoopFrame(DrawObjFull *o, s32 id, u16 which) {
    MotInfo info;
    MotRef m;
    f32 len = 0.0f;
    u16 f;
    MotionSet *set;

    m = *Char_GetMotionRef(o, id);
    Char_UnpackMotionRef(o, &info, &m);
    switch (which) {
    case 0:
        f = info.frame0;
        break;
    case 1:
        f = info.frame1;
        break;
    }
    set = Char_GetMotionSet(o, info.set);
    if (set == NULL) {
        return 0.0f;
    }
    flGetMotionSetLoopInfo(set->anims[MOT_SLOT(set, f) + which], &len);
    if (len < 0.0f) {
        len = 0.0f;
    }
    return len;
}

/* The length of motion id's layer-0 (which 0) or layer-1 (1) motion, in frames. */
f32 Char_GetMotionEndFrame(DrawObjFull *o, s32 id, u16 which) {
    MotInfo info;
    MotRef m;
    u16 f;
    MotionSet *set;

    m = *Char_GetMotionRef(o, id);
    Char_UnpackMotionRef(o, &info, &m);
    switch (which) {
    case 0:
        f = info.frame0;
        break;
    case 1:
        f = info.frame1;
        break;
    }
    set = Char_GetMotionSet(o, info.set);
    if (set == NULL) {
        return 0.0f;
    }
    return flGetMotionSetTime(set->anims[MOT_SLOT(set, f) + which]);
}

/* Where layer `which` is in motion id, mapped from its own frames (begin..end) onto id's
   (Char_GetMotionLoopFrame..Char_GetMotionEndFrame). */
f32 Char_MapFrameToMotion(DrawObjFull *o, s32 id, u16 which) {
    s32 off;
    f32 end;
    f32 a;
    f32 t;
    f32 begin = ((MotLayer *)((u8 *)o + 0x1E4))[which].begin;
    f32 b;

    off = which << 5;
    if ((*(MotLayer *)(off + (s32)o + 0x1E4)).frame < begin) {
        t = 0.0f;
    } else {
        t = (*(MotLayer *)(off + (s32)o + 0x1E4)).frame - begin;
    }
    end = (*(MotLayer *)((which << 5) + (s32)o + 0x1E4)).end;
    a = Char_GetMotionLoopFrame(o, id, which);
    b = Char_GetMotionEndFrame(o, id, which);
    if (end - begin <= 0.0f) {
        return 0.0f;
    }
    return a + t * (b - a) / (end - begin);
}

#ifdef VERSION_F2
void func_005A5000(DrawObjFull *o, void *m, s32 a);
#endif
/* Starts motion m on o and records its id (m's last number) in unk520. */
#ifdef VERSION_F2
void Char_StartMotionRef(DrawObjFull *o, void *m) {
    o->unk520 = ((u16 *)m)[3];
    func_005A5000(o, m, 0xFF);
#else
void Char_StartMotionRef(DrawObjFull *o, MotRef *m, f32 a, f32 b) {
    o->unk520 = ((u16 *)m->v)[3];
    Char_ApplyMotionRef(o, m, a, b);
#endif
}

/* Starts motion m on o: its move per frame, its layers' motions. */
#ifdef NON_MATCHING /* first draft; 180 instructions differ (original: 289) */
void Char_ApplyMotionRef(DrawObjFull *o, MotRef *m, f32 a, f32 b) {
    MotInfo info;
    s32 *t30;
    MotMove **t50;
    MotMove *mv;
    void *set;
    u32 i;
    s8 *p;

    Char_UnpackMotionRef(o, &info, m);
    switch (o->type) {
    case 0:
        t50 = D_006E7C50[o->unkB98];
        t30 = D_006E7C30[o->unkB98];
        break;
    case 1:
        t30 = D_006E7C30[o->unk4[0]];
        t50 = D_006E7C50[o->unk4[0]];
        break;
    }
    o->unk1A8 = (s32)&t30[info.unk3];
    FIELD(o, MotMove *, 0xCB8) = t50[info.unk4];
    mv = FIELD(o, MotMove *, 0xCB8);
    FIELD(o, f32, 0xCC8) = mv->v[0] - o->unk1AC[0];
    FIELD(o, f32, 0xCCC) = FIELD(o, MotMove *, 0xCB8)->v[1] - o->unk1AC[1];
    FIELD(o, f32, 0xCD0) = FIELD(o, MotMove *, 0xCB8)->v[2] - o->unk1B4[0];
    FIELD(o, u8, 0xCB2) = t50[info.unk4]->frames;
    if (FIELD(o, u8, 0xCB2) != 0) {
        FIELD(o, f32, 0xCC8) /= (u32)FIELD(o, u8, 0xCB2);
        FIELD(o, f32, 0xCCC) /= (u32)FIELD(o, u8, 0xCB2);
        FIELD(o, f32, 0xCD0) /= (u32)FIELD(o, u8, 0xCB2);
    } else {
        *(Vec4 *)o->unk1AC = *(Vec4 *)FIELD(o, MotMove *, 0xCB8)->v;
    }
    for (i = 0; i < 2; i++) {
        p = &FIELD(o, s8, 0x1F1 + i * 0x20);
        if (*p & 0x80) {
            *p &= 0x7F;
        } else {
            switch (i) {
            case 0:
                if (info.frame0 != 0) {
                    *p = 0;
                }
                break;
            case 1:
                if (info.frame1 != 0) {
                    *p = 0;
                }
                break;
            default:
                *p = 0;
                break;
            }
        }
    }
    if (info.unk2 != 0) {
        or_packed_low_and_high_nibbles_into_two_primary_animation_channel_flags_candidate(o, info.unk2);
    }
    set = Char_GetMotionSet(o, info.set);
    if (set == NULL) {
        return;
    }
    if (o->type == 0 && (o->unkCE2 & 0x20)) {
        b += D_0023A8E0;
    }
    if (o->unkBA4 & 2) {
        o->unkBA4 &= ~2;
        b = 0.0f;
    }
    configure_actor_animation_track_candidate(o, set, info.frame1, 1, info.frame1 != 0 ? a : FIELD(o, f32, 0x204), b);
    configure_actor_animation_track_candidate(o, set, info.frame0, 0, info.frame0 != 0 ? a : o->unk1E4, b);
    FIELD(o, s16, 0x212) = info.frame1;
    FIELD(o, s16, 0x1F2) = info.frame0;
    find_and_clear_animation_track_links(FIELD(o->model, void *, 0x820), 2);
    find_and_clear_animation_track_links(FIELD(o->model, void *, 0x820), 3);
    find_and_clear_animation_track_links(FIELD(o->model, void *, 0x820), 4);
    memset(&FIELD(o, u8, 0x224), 0, 0x20);
    memset(&FIELD(o, u8, 0x244), 0, 0x20);
    memset(&FIELD(o, u8, 0x264), 0, 0x20);
    configure_actor_animation_track_candidate(o, set, info.frame1, 2, a, b);
    configure_actor_animation_track_candidate(o, set, info.frame1, 3, a, b);
    configure_actor_animation_track_candidate(o, set, info.frame1, 4, a, b);
    if (o->type == 0) {
        o->unkCE3 = o->unkB99 != 0 ? info.unk6 : info.unk5;
        o->unkCE2 = 0;
    }
}
#endif

/* Motion events: each fires when layer 1's (0's for MotEvent_Footstep0) motion passes frame. */

/* A footstep: sound se, then one of 12/13. */
void MotEvent_Footstep(s32 frame, DrawObjFull *o, s32 se, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        request_actor_surface_sound_with_random_variant_and_optional_second_layer_candidate(o, se);
        request_class_zero_actor_sound_from_identity_bank_candidate(o, (func_001ADEF0(1) & 0xFFFF) % 2 + 12);
    }
}

/* MotEvent_Footstep on layer 0. */
void MotEvent_Footstep0(s32 frame, DrawObjFull *o, s32 se, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 0, frame, speed)) {
        request_actor_surface_sound_with_random_variant_and_optional_second_layer_candidate(o, se);
        request_class_zero_actor_sound_from_identity_bank_candidate(o, (func_001ADEF0(1) & 0xFFFF) % 2 + 12);
    }
}

/* Sound base (or one of the n from it). */
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        if (n != 0) {
            request_class_zero_actor_sound_from_identity_bank_candidate(o, (u16)base + (u16)func_001ADEF0(1) % (u16)n);
        } else {
            request_class_zero_actor_sound_from_identity_bank_candidate(o, (u16)base);
        }
    }
}

/* MotEvent_Sound through request_class_one_actor_sound_in_bank_thirteen_candidate. */
void emit_alternate_actor_audio_range_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        if (n != 0) {
            request_class_one_actor_sound_in_bank_thirteen_candidate(o, (u16)base + (u16)func_001ADEF0(1) % (u16)n);
        } else {
            request_class_one_actor_sound_in_bank_thirteen_candidate(o, (u16)base);
        }
    }
}

/* Motion event: request_resource_qualified_actor_sound_or_class_one_event_remap_candidate's sound se. */
void emit_actor_1b8c70_event_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 unused, s32 se, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        request_resource_qualified_actor_sound_or_class_one_event_remap_candidate(o, se);
    }
}

/* The weapon in hand's effect (expire_resource_visual_task_when_timer_or_owner_action_gate_fails_candidate's) gets its timer set. */
void create_actor_effect_callback_after_resource_frame_crossing_candidate(s32 frame, DrawObjFull *o, f32 speed) {
    s16 *p;

    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed) && o->unkC7C != 0 && (p = create_callback_task(o, expire_resource_visual_task_when_timer_or_owner_action_gate_fails_candidate)) != NULL) {
        p[6] = D_00306590.unkC ? 0x20 : 0x40;
    }
}

/* Motion event: emit_model_node_audio_selected_by_kind_and_surface_table_candidate(o, a). */
void emit_model_node_audio_selector_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        emit_model_node_audio_selected_by_kind_and_surface_table_candidate(o, a);
    }
}

/* The hit of an attack (what: 0 by b, 1 the weapon's, 2 a thrust, 3 flag only). */
void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed) {
    u8 k;

    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        switch ((u16)what) {
        case 1:
            k = D_006E5944[(u16)o->unkCA8].unk1[1];
            o->unkF4[0x115 - 0xF4] &= ~1;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, k, 0);
            break;
        case 2:
            o->unkF4[0x115 - 0xF4] &= ~1;
            Shot_Fire(o, (Mat44 *)((u8 *)o + 0x50), o->unk38, o->unkC7C);
            break;
        case 3:
            o->unkF4[0x115 - 0xF4] |= 1;
            break;
        case 0:
            o->unkF4[0x115 - 0xF4] &= ~1;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, b, 0);
            break;
        }
    }
}

/* A hit or effect at a frame of the players' motion events. */
#ifdef NON_MATCHING   /* the original keeps the unused offset vector's stores; registers */
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed) {
    Mat44 **bones = (Mat44 **)((u8 *)o->model + 0x820);
    u8 *obj;
    u32 *e;
    Mat44 m;
    f32 v[4];
    f32 pos[4];

    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        switch ((u16)a) {
        case 0:
            if ((u8)D_0048BF60.unk60 != 0 && o->type == 2 && o->kind == 1) {
                b = 0x12;
            }
            flmatInit(&m);
            c = (u16)c;
            flmatSetXYZ33(D_006D5C40[c].rx, D_006D5C40[c].ry, 0.0f, &m);
            v[0] = D_006D5C40[c].ofs[0];
            v[1] = D_006D5C40[c].ofs[1];
            v[2] = D_006D5C40[c].ofs[2] + D_006D5C40[c].dy;
            flmatMul2(&m, bones[(u16)b]);
            flmatGetTrans(pos, &m);
            flmatMakeScale(1.0f, 1.0f, 1.0f, &m);
            dispatch_actor_contact_effect_type_to_bounded_emission_helpers_candidate(0, &m, pos, 1);
            construct_random_quarter_turn_surface_mark_unless_actor_below_type81_surface_candidate(o);
            return;
        case 1:
            o->unkBA0 |= 0x80000000;
            Player_PutAwayHandItem(o);
            break;
        case 6:
            if (D_00306590.unk1A == 0x23) {
                allocate_room_gated_owner_effect_type10_variant_candidate(o, (u16)b);
            }
            break;
        case 3:
            spawn_actor_surface_height_effects_by_mode_candidate(o, (u16)b);
            break;
        case 2:
            construct_resource22_effect_only_in_scenario18_region43_or44(o->unk38);
            break;
        case 4:
            if (D_003967D0[o->unkC7C].obj != NULL) {
                construct_type7_local_flight_effect_from_mapped_style_and_matrix_y_axis_bearing(o, D_003967D0[o->unkC7C].obj + 0x1C0, o->unkCA8 - 1);
            }
            break;
        case 5:
            obj = D_003967D0[o->unkC7C].obj;
            if (obj != NULL) {
                flmatInit(&m);
                flmatCopy33(&m, (u8 *)o + 0x50);
                e = create_child_render_work_and_optional_parent_matrix_candidate(&m, pos, 0xFF, (u16)b, 0, 0x1A193, follow_owner_point_1f0_and_initialize_class_dependent_effect_sound_once);
                if (e != NULL) {
                    e[9] = (u32)o;
                    e[10] = (u32)obj;
                }
            }
            break;
        }
    }
}
#endif

/* Motion event: select_actor_weapon_wmd_channel_set_and_reset_curve_completion_candidate with 1-3 for what 2-4; what 5 runs it with 0 once, for flag 0x100000. */
void dispatch_actor_6b4420_control_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 what, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        switch ((u16)what) {
        case 0:
        case 1:
            break;
        case 5:
            if (o->unkBA4 & 0x100000) {
                select_actor_weapon_wmd_channel_set_and_reset_curve_completion_candidate(o, 0);
                o->unkBA4 &= ~0x100000;
            }
            break;
        case 2:
            select_actor_weapon_wmd_channel_set_and_reset_curve_completion_candidate(o, 1);
            break;
        case 3:
            select_actor_weapon_wmd_channel_set_and_reset_curve_completion_candidate(o, 2);
            break;
        case 4:
            select_actor_weapon_wmd_channel_set_and_reset_curve_completion_candidate(o, 3);
            break;
        }
    }
}

/* Motion event: request_scenario_remapped_bank_two_sound_with_optional_position_candidate's sound a at o. */
void emit_position_audio_event_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        request_scenario_remapped_bank_two_sound_with_optional_position_candidate(o->unk38, a);
    }
}

/* dispatch_actor_two_motion_banks_audio_and_effect_frame_schedules_candidate (not in C yet): the motion events (sounds, effects, steps at given frames) of the players' own
   motions, by layer 0's motion (0x1F2) and then layer 1's (0x212); the rest in dispatch_additional_bank_one_motion_audio_and_effect_schedules_candidate. */

/* dispatch_additional_bank_one_motion_audio_and_effect_schedules_candidate (not in C yet): the rest of the players' motion events, by layer 1's motion. */

/* Motion events of one character's own motions (layer 1's, then layer 0's). */
void emit_motion212_specific_frame_events_set_a_candidate(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        MotEvent_Footstep(0x1E, o, 0, speed);
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x7C, o, 0, speed);
        MotEvent_Effect(0x1E, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x48, o, 6, 0x82, 0, speed);
        MotEvent_Effect(0x7C, o, 6, 0x81, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x76, o, 0, speed);
        MotEvent_Footstep(0xA2, o, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0x48, o, 6, 0x42, 0, speed);
        MotEvent_Effect(0x76, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0xA2, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x1C, o, 1, speed);
        MotEvent_Footstep(0x32, o, 1, speed);
        MotEvent_Sound(0x3A, o, 2, 8, speed);
        MotEvent_Effect(0x1C, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x32, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(0x8, o, 0, speed);
        MotEvent_Footstep(0x12, o, 0, speed);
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
    case 0x12D:
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Sound(0x10, o, 2, 3, speed);
        MotEvent_Attack(0xE, o, 0, 0x78, speed);
        MotEvent_Attack(0x16, o, 3, 0, speed);
        break;
    case 0x172:
        MotEvent_Footstep(0x10, o, 0, speed);
        break;
    case 0x174:
        MotEvent_Footstep(0x10, o, 0, speed);
        break;
    }
    switch (o->unk1F2) {
    case 0x17A:
        MotEvent_Footstep(0xA, o, 0, speed);
        break;
    case 0x17B:
        MotEvent_Footstep(0x8, o, 0, speed);
        break;
    }
}

/* Takes the root's forward move out of the step motions into o's 0x4EC (0-10): motion 0x67
   (as layer 0) while it runs (from where it started, 0xCE4); 10 for other characters. */
void Char_TakeStepMove(DrawObjFull *o) {
    StepView *v = (StepView *)o;
    FlBone *root = (FlBone *)o->model->unk828;
    f32 z = root->local[3][2];
    f32 *t = root->local[3];

    if (o->unkB98 != 0) {
        if (!(v->move < 10.0f)) {
            v->move = 10.0f;
        }
        return;
    }
    switch (v->motion) {
    case 0x65:
        break;
    case 0x67:
        if (v->flags & 0x20) {
            break;
        }
        if (!(v->pos <= v->end)) {
            break;
        }
        if (v->pos < 3.0f - (D_00306590.unkC != 0 ? 1 : 2)) {
            v->start = z;
        }
        if (v->flags & 2) {
            break;
        }
        z -= v->start;
        v->start = t[2];
        t[2] = 0.0f;
        v->move += z;
        if (!(v->move < 10.0f)) {
            v->move = 10.0f;
        }
        if (v->move < 0.0f) {
            v->move = 0.0f;
        }
        break;
    }
}

/* Character o fires item (a weapon in hand): a shot from its muzzle matrix m and pos (or the item thing's own for
   weapons with flag 0x1000000 or 0x10400), with the weapon's sound. Only our own player's. */
void Shot_Fire(DrawObjFull *o, Mat44 *m, f32 *pos, u8 item) {
    s8 w = func_00584800(item);
    Shot *s;
    ItemObjRef *h;
    u32 f;

    if (o->unk1E2 != D_00306590.unk1C) {
        return;
    }
    if (item == 0) {
        return;
    }
    h = &D_003967EC[item];
    if (h->obj == NULL) {
        return;
    }
    if ((s = func_00551E30(1)) == NULL) {
        return;
    }
    s->active = 1;
    s->type = 9;
    s->item = item;
    s->kind = 0;
    s->unk30 = 0xFF;
    s->update = Shot_Update;
    s->draw = func_00341EB0;
    s->owner = o;
    s->unk31 = 0x40 - D_0023BDA4;
    s->life = 1;
    s->unkC4 = 0;
    s->unkC0 = 0;
    s->unkC8 = 0;
    o->unkF4[0x115 - 0xF4] &= ~1;
    if (*ItemSlot_GetInfo(item) & 0x1000000) {
        s->kind = 9;
        s->life = -1;
        *(Vec3 *)s->pos = *(Vec3 *)(h->obj + 0x200);
        s->mtx = *(Mat44 *)(h->obj + 0x1C0);
        *(Rot4 *)s->rot = *(Rot4 *)&o->unk90;
        attach_contact_descriptor_from_three_banks_to_owner_packet((DrawObjFull *)s, D_006E5946[w].v, 0);
        return;
    }
    f = *(u32 *)(D_006E5940 + w * 0x44);   /* 0x10: three frames, 0x10400: from the item, 0x100000: kind 0xF */
    if (f & 0x10400) {
        s->kind = 2;
        s->life = -1;
        *(Vec3 *)s->pos = *(Vec3 *)(h->obj + 0x200);
        s->mtx = *(Mat44 *)(h->obj + 0x1C0);
        attach_contact_descriptor_from_three_banks_to_owner_packet((DrawObjFull *)s, D_006E5946[w].v, 0);
        return;
    }
    if (f & 0x10) {
        s->kind = 1;
        s->life = 3;
    }
    *(Vec3 *)s->pos = *(Vec3 *)pos;
    s->mtx = *m;
    if (f & 0x100000) {
        s->kind = 0xF;
        s->weapon = w;
        s->life = -1;
    }
    attach_contact_descriptor_from_three_banks_to_owner_packet((DrawObjFull *)s, D_006E5946[w].v, 0);
}

/* A shot's frame: it ends when its life runs out, else it flies by its kind. File 2 drops kind 10 and adds 21, 22
   and 101-104 (its own functions). */
#ifdef VERSION_F2
void func_00552600(Shot *s);

void func_00552730(Shot *s);

void func_00553460(Shot *s);

void func_00553F40(Shot *s);

void func_00553FE0(Shot *s);

void func_005540D0(Shot *s);

void func_005541A0(Shot *s);

void func_00554250(Shot *s);

void func_005542A0(Shot *s);

void Shot_Update(Shot *s) {
    if (--s->life == 0) {
        clear_pose_work_active_and_render_flags_then_return_pool_record(s);
        return;
    }
    switch (s->kind) {
    case 0:
        func_00552600(s);
        break;
    case 1:
        replace_resource_pose_descriptor_after_initial_visible_phase_or_end_contact_effect(s);
        break;
    case 2:
        func_00552730(s);
        break;
    case 3:
        func_00552600(s);
        break;
    case 4:
        func_00552600(s);
        break;
    case 5:
        func_00552600(s);
        break;
    case 6:
        advance_forward_falling_pose_effect_and_request_owner_sound_on_floor_contact(s);
        break;
    case 7:
        break;
    case 8:
        break;
    case 9:
        func_00553460(s);
        break;
    case 11:
        func_00553EF0(s);
        break;
    case 12:
        launch_pose_arc_toward_selected_actor_then_emit_four_landing_children(s);
        break;
    case 13:
        func_005531F0(s);
        break;
    case 14:
        func_00553300(s);
        break;
    case 15:
        advance_fifty_unit_pose_projectile_then_select_contact_replacement_and_release(s);
        break;
    case 16:
        func_00553390(s);
        break;
    case 17:
        func_005534E0(s);
        break;
    case 18:
        launch_owner_state_dependent_pose_work_then_release_below_floor(s);
        break;
    case 19:
        func_00553990(s);
        break;
    case 20:
        spawn_effect55_and_scene_position_response_then_count_down_hidden_pose_work(s);
        break;
    case 21:
        func_00553F40(s);
        break;
    case 22:
        func_00553FE0(s);
        break;
    case 100:
        break;
    case 101:
        func_005540D0(s);
        break;
    case 102:
        func_005541A0(s);
        break;
    case 103:
        func_00554250(s);
        break;
    case 104:
        func_005542A0(s);
        break;
    }
}
#else
void Shot_Update(Shot *s) {
    if (--s->life == 0) {
        clear_pose_work_active_and_render_flags_then_return_pool_record(s);

        return;
    }

    switch (s->kind) {
    case 0:
        enable_pose_work_render_flag_on_initial_update_only(s);

        break;

    case 1:
        replace_resource_pose_descriptor_after_initial_visible_phase_or_end_contact_effect(s);

        break;

    case 2:
        follow_linked_resource_pose_until_contact_loss_or_owner_stop_flag(s);

        break;

    case 3:
        enable_pose_work_render_flag_on_initial_update_only(s);

        break;

    case 4:
        enable_pose_work_render_flag_on_initial_update_only(s);

        break;

    case 5:
        enable_pose_work_render_flag_on_initial_update_only(s);

        break;

    case 6:
        advance_forward_falling_pose_effect_and_request_owner_sound_on_floor_contact(s);

        break;

    case 7:
        break;

    case 8:
        break;

    case 9:
        func_005539F0(s);

        break;

    case 10:
        func_00553E80(s);

        break;

    case 11:
        func_00553EF0(s);

        break;

    case 12:
        launch_pose_arc_toward_selected_actor_then_emit_four_landing_children(s);

        break;

    case 13:
        func_005531F0(s);

        break;

    case 14:
        func_00553300(s);

        break;

    case 15:
        advance_fifty_unit_pose_projectile_then_select_contact_replacement_and_release(s);

        break;

    case 16:
        func_00553390(s);

        break;

    case 17:
        func_005534E0(s);

        break;

    case 18:
        launch_owner_state_dependent_pose_work_then_release_below_floor(s);

        break;

    case 19:
        func_00553990(s);

        break;

    case 20:
        spawn_effect55_and_scene_position_response_then_count_down_hidden_pose_work(s);

        break;

    case 100:
        create_secondary_follow_work_then_walk_pose_on_floor_with_fixed_offset(s);

        break;
    }
}
#endif
