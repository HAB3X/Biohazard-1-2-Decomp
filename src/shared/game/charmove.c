// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* GAME.BIN: the characters' per-frame work: head and eye turning, looking for things in view, movement, pushing and
   floors, the hit shapes, bleeding, poison and breathing, picking up and using items, and their action handlers
   (D_006DEC90). */

#include "common.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"

typedef struct {
    f32 v[4];
} F32x4;     /* four floats copied as one (four loads, then four stores) */

/* A character's skeleton: its bones by number (0x14 the neck, 0x15 the head); none when [0] is. */
#define OBJ_BONES(o) ((FlBone **)((u8 *)(o)->model + 0x820))

/* An angle in radians as the game's (0x10000 a turn), rounded. */
#define ANG(r) ((s16)(0.5f + 65536.0f * (r) / D_00239E18) & 0xFFFF)

/* A bone link: bone's link kind (0 0xC8, 1 0xD0, 2 0xCC) to parent (0xFF none). */
typedef struct {
    u8 bone;
    u8 kind;
    u8 parent;
} BoneLink;

/* An eye (or a pair of them) of a face: a chain of bones turned to look at a point ahead. */
typedef struct {
    u16 bones;          /* 0x0: D_006DB730's (first bone, end) */
    u16 flags;          /* 0x2: 1: clamp every bone, not just the first */
    s16 aim;            /* 0x4: D_006DB780: how far ahead */
    s16 pos;            /* 0x6: D_006DB790: the point, in the head's frame */
    s16 reach;          /* 0x8: D_006DB850: the head sphere's radius per bone */
    s16 ofs;            /* 0xA: D_006DB740 (-1: none) */
    s16 lim;            /* 0xC: D_006DB7D0: the turn's limits (-1: none) */
    s16 decay;          /* 0xE: D_0023ABB0 */
    s16 pull;           /* 0x10: D_006DB7C0 */
} EyeDef;

/* A capsule (a segment and its radius), as hit_cap_pk builds a matrix for. */
typedef struct {
    f32 p0[3];
    f32 p1[3];
    f32 r;
} Capsule;

/* A capsule ready for tests: the segment, its radius, direction and middle, and a sphere about
   the middle that holds it all. */
typedef struct {
    f32 p0[3];          /* 0x00 */
    f32 p1[3];          /* 0x0C */
    f32 r;              /* 0x18 */
    f32 dir[3];         /* 0x1C: p1 - p0 */
    f32 mid[3];         /* 0x28 */
    f32 bound;          /* 0x34: the sphere's radius */
} CapsuleInfo;

/* The step that moves o to to in frames frames (none when it's further than 500: it is put
   there). */
typedef struct {
    f32 v[3];
} MoveVec;

typedef struct {
    u8 unk0[4];
    f32 crit;           /* 0x4: % chance of a critical hit */
    u8 unk8[0x44 - 8];
} WeaponDef;

typedef struct {
    s32 corner[4][2];
    s32 top;            /* 0x20 */
    s32 bottom;         /* 0x24 */
} PickShape;            /* (D_006EF080's) */

/* Requests for this frame (32 at most): a character and what to do for it. */
typedef struct {
    s16 b;              /* 0x0 */
    s16 a;              /* 0x2 */
    DrawObjFull *o;     /* 0x4 */
} CharRequest;

/* Action 1's step tables (0x20 bytes per set, by Char_CheckWalk's a). */
typedef struct {
    u16 s[16];          /* 1, 2 turning (left, right); 3 forward; 4, 5 turning on the spot (or
                           walking: 8 and 4); 6 running; 9 backing away (5: while aiming); 7, 8,
                           10, 11, 13, 14 turning in the other motions */
} StepSet;

typedef struct {
    s16 v[4];
} Rot4;

/* The breathing curve: (value, time) keys, ended by a time of -1. */
typedef struct {
    f32 val;
    f32 t;
} BreathKey;

/* The model's animation and two of its bones (0x60, 0x68). */
typedef struct {
    void *anim;
    u8 *unk4;           /* 0x04: the root bone */
    u8 unk8[0x54 - 8];
    u8 *unk54;          /* 0x54: the head bone */
    u8 unk58[8];
    u8 *unk60;
    u8 unk64[4];
    u8 *unk68;
} ModelBones;

typedef struct {
    u8 unk0[8];
    f32 scale;          /* 0x08 */
    u8 unkC[8];
} NpcModelScale;        /* 0x14 */

/* Per weapon (0x44 bytes): what it allows, and how it sits in the hand. */
typedef struct {
    u32 flags;          /* 0x00: 1 aiming, 4 its run */
    u8 unk4;
    u8 hold;            /* 0x05: how it is held (0xC: two-handed, its own way in motion 0x80) */
    u8 unk6[0xA];
    f32 ofs[2][3];      /* 0x10: in the hand (own, shared motions) */
    u16 rot[2][4];      /* 0x28: its turn in the hand (0x10000 a turn) */
    u8 unk38[0xC];
} WeaponInfo;

/* An enemy set slot as Char_Get sees it (0x60 bytes). */
typedef struct {
    u8 unk0;
    u8 thing;           /* 0x01: its thing in D_003FFCA0 */
    u8 unk2[0x60 - 0x2];
} SetThing;

/* unkCDD read signed: the low 7 bits a count, bit 7 doubles what reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate takes. */
#define CDD(o) (*(s8 *)&(o)->unkCDD)

/* A character's step, by its action (act[0]) and then the action's kind (act[1]): tables of
   handlers, each reached by a tail call. */
typedef void (*CharStep)(DrawObjFull *o);

typedef struct {
    u8 heavy;           /* 0x00 */
    u8 unk1;            /* 0x01: its turn-speed column (action 0x80) */
    u8 unk2[0x42];
} WeaponTurn;

typedef struct {
    s32 w[8];
} MotLayer32;

/* The motion layers as Char_StepWalkLayer sees them (cf. objmot.c ObjLayer at 0x1E4). */
typedef struct {
    u8 unk0[0x1E4];
    f32 frame0;         /* 0x1E4: the first layer's frame */
    f32 len0;           /* 0x1E8: the first layer's length */
    u8 unk1EC[0x1F1 - 0x1EC];
    s8 flags0;          /* 0x1F1 */
    u8 unk1F2[0x364 - 0x1F2];
    f32 frame;          /* 0x364: the extra layer's frame */
    f32 len;            /* 0x368: its length */
    u8 unk36C[0x4FC - 0x36C];
    f32 root[3];        /* 0x4FC */
} MotLayers;

/* Back to standing after picking up. */
#define PICKUP_DONE(o) \
    (o)->unk54F = 0; \
    (o)->unk548 &= ~1; \
    (o)->act[0] = 1; \
    (o)->act[1] = 0; \
    (o)->act[2] = 1; \
    (o)->act[3] = 0; \
    Char_SaveStart(o); \
    Char_StartMotion(o, 0x2050, 0.0f, 10.0f); \
    activate_actor_animation_track_banks(o)

/* The task that hides the item being taken in hand (Char_StepTakeInHand) for timer frames. */
typedef struct {
    s8 active;          /* 0x00 */
    u8 unk1[7];
    u8 state;           /* 0x08: 0xFF ends it */
    u8 unk9[3];
    s16 timer;          /* 0x0C */
    u8 unkE[0x28 - 0xE];
    DrawObjFull *owner; /* 0x28 */
} HandTask;


/* Adds the motion's root moves into unkC40 and moves the model's bones by them (unscaled). */
#define DOOR_ROOT(o) \
    do { \
        f32 d[3]; \
        f32 *r; \
        (o)->unkC40[0] += *(f32 *)&(o)->unk4E4[0]; \
        (o)->unkC40[1] += *(f32 *)&(o)->unk4E4[1]; \
        (o)->unkC40[2] += *(f32 *)&(o)->unk4E4[2]; \
        d[0] = (o)->unkC40[0] * (1.0f / (o)->unkB4[1]); \
        d[1] = (o)->unkC40[1] * (1.0f / (o)->unkB4[1]); \
        d[2] = (o)->unkC40[2] * (1.0f / (o)->unkB4[1]); \
        r = (f32 *)(o)->model->unk828; \
        r[0x11C / 4] += d[0]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x120 / 4] += d[1]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x124 / 4] += d[2]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x70 / 4] += d[0]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x74 / 4] += d[1]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x78 / 4] += d[2]; \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)

typedef struct {
    s16 v[4];
} CmMotRef;

typedef struct {
    u8 unk0[8];
    s16 frame1;         /* 0x8 */
    s16 frame0;         /* 0xA */
} CmMotInfo;

extern Thing D_003FFCA0[50];
extern u32 D_0023ACC0;          /* how long it keeps looking at someone: the random part */
extern u32 D_0023ACC4;          /* and the fixed part */
extern f32 D_00477EE8[3];      /* a point in the room (mode 2 looks 170 above it) */
extern s8 D_0048BF88[];
extern DrawObjFull D_00476DD0[];
extern u32 D_0023BE14;
extern u16 D_00389692[];
extern u8 D_003065A8[];

/* The character's expression (its face's motion table, by kind or NPC model). */
extern u8 D_0023ABA0[8];        /* per character kind */

extern u8 D_0023ABA8[8];        /* (the zombie forms) */
extern u8 D_006DB4FF[];         /* per NPC model (from 1) */
extern u8 D_006DB500[];
extern u8 D_006DB5E0[];
extern void *D_006DB880[];
extern s16 D_006DB6C0[][4];     /* per face: its eyes, -1 ended */
extern EyeDef D_006DB6E0[];
extern u16 D_006DB730[][2];
extern f32 D_006DB740[][3];
extern f32 D_006DB780[];
extern f32 D_006DB790[][3];
extern f32 D_006DB7C0[];
extern f32 D_006DB7D0[][6];
extern f32 D_006DB850[][2];
extern f32 D_0023ABB0[2];
extern s8 D_0023ABE8[8];        /* Cindy's: the four bones the pairs hang from, then the four */
extern s8 D_0023ABF0[8];        /* (her zombie form) */
extern f32 D_006DB8A0[2][3];    /* where the pairs hang, from the bones */
extern f32 D_00239E98;          /* how far the first of a pair hangs */
extern f32 D_00239E9C;          /* and the second */
extern void *D_006DB890[];      /* the faces' other links (by the same number) */
extern u8 D_00470090[0x6D40];
extern u8 D_0048BF92[];
extern u32 D_006E6C90[];        /* per character: its virus per second */
extern f32 D_006E6BF0[];        /* (NPC models, by unkBBE & 7) its rate */
extern f32 D_00239DC8;          /* the % at which the virus is full */
extern u8 D_006FB3E0[][4];      /* per hit kind: its damage set, health set and stagger chance */
extern u16 D_006F9BE0[][4][8];  /* damage sets: by difficulty, eight to pick from */
extern u16 D_006FA7E0[][4][8];  /* the second set (adjust_actor_bac_progression_gauge_with_authority_modifier_and_cap_event_gates) */
extern WeaponDef D_006E5948[];
extern PickShape D_006EF080[];
extern f32 D_006E76E0[4];       /* the heights of the four ways to pick up */
extern CharRequest D_00386650[32];
extern Vec3 D_006DEC28;         /* the ground samples: ahead */
extern Vec3 D_006DEC38;         /* ahead to the left */
extern Vec3 D_006DEC48;         /* ahead to the right */
extern Vec3 D_006DEC58;         /* up */
extern StepSet D_006DD930[];   /* [0] on ordinary floors, [1] on kind 3 */
extern BreathKey D_006D75A0[];  /* the own models' */
extern BreathKey D_006D75D0[];  /* the shared models' */
extern NpcModelScale D_006E2490[];  /* per NPC model (from 1) */
extern f32 D_00239E8C;
extern f32 D_00239E90;
extern void (*D_006DEC90[])(DrawObjFull *o);
extern u8 D_0048AEA8[];
extern void (*D_006DDA80[])(DrawObjFull *o);    /* the reactions */
extern void (*D_006DDB30[])(DrawObjFull *o);    /* action 1's steps */
extern WeaponInfo D_006E5940[];
extern Npc D_003E8230[];
extern SetThing D_0071A030[];
extern u16 D_006DD9B0[][2];     /* per zone action: its step (alone, and from 0x61D9A0's b) */
extern f32 D_00239D84;          /* (two-handed in motion 0x80) its turn */
extern f32 D_00239D88;
extern f32 D_00239D8C;
extern f32 D_00239D90;          /* and place */
extern f32 D_00239D94;
extern f32 D_00239D98;
extern u8 D_0048C01D[];
extern u8 D_003AEF54[];         /* the camera cut this frame */
extern f32 D_00306344[3];       /* what it looks at */
extern u16 D_006DEC10[5][2];    /* (motion 0x16) the stick's sectors against the heading */
extern u16 D_006DEBF0[5][2];    /* (the others) */
extern s16 D_003967F4[][0x1E];  /* per item: (+0) ... */
extern void (*jtbl_006DEC90[])(DrawObjFull *o);    /* per action: its step */
extern void (*jtbl_006DECD0[])(DrawObjFull *o);    /* per action: after the step */
extern u8 D_0023BF14;           /* the action before the step */
extern u8 D_0023BF10;           /* its sub-step */
extern s16 D_0023AE70[];
extern s8 D_00389694[];
extern CharStep jtbl_006DECD0[];
extern CharStep jtbl_006DED10[];
extern WeaponTurn D_006E5944[];
extern s16 D_006E7210[][13];    /* (action 0x80) by condition */
extern s16 *D_006E72E0[];       /* by the action's kind: [condition * 5 + heavy] */
extern s16 *D_006E7690[];       /* (the same while 0xBA0 & 0x2000) */
extern s16 D_006E76C0[];        /* (0xBA0 & 0x80) by the action's kind */
extern s16 D_006E7280[][8];     /* 0x8000 | n: per character */
extern s16 D_006E7630[][8];
extern f32 D_00239DFC;
extern u16 D_006E7C10[][3];     /* the walk motions (by condition), per kind 0-2 */

extern f32 D_006E76F0[][4][6];  /* pick-up motions' frame to take the item (shared motions, condition,
                                   height) */

extern s16 D_006E77E0[];        /* the pick-up motions by height (0xC79) */

void append_work_pointer_and_halfword_tags_to_bounded32_queue_candidate(DrawObjFull *o, s32 a, s32 b);
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
s32 func_00346C50(const f32 *a, const f32 *b);
Thing *Char_FindThingInView(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range);
void rebuild_node_tree_matrices_with_parent_scale_compensation_candidate(FlBone *b, f32 *parent, f32 sx, f32 sy, f32 sz);
void Char_TurnHead(DrawObjFull *o, s16 *ang);
void apply_three_signed_angles_to_selected_model_node_matrix40(DrawObjFull *o, s32 bone, s16 *ang);
void func_00346CD0(s16 *ang, const f32 *from, const f32 *to);
void Char_UpdateHeadLook(DrawObjFull *o, u8 mode);
void advance_actor_ce8_highbyte_increase_candidate(DrawObjFull *o, s32 flags);
void advance_actor_ce8_highbyte_decrease_candidate(DrawObjFull *o, s32 flags);
u32 append_eligible_owned_resources_and_regroup_auxiliary_list_candidate(s8 who, u8 *items, s32 n);
void *memset(void *p, s32 c, u32 n);
void Char_SaveStart(DrawObjFull *o);
void func_00340410(f32 *out, f32 *a, f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void flmatGetTrans(f32 *out, const f32 *m);
void rebuild_node_tree_matrices_with_unit_parent_scale_adapter(FlBone *b, f32 *parent);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
void Face_UpdateEyes(DrawObjFull *o, u8 n);
s32 Coll_SphereCapsule(f32 *p, CapsuleInfo *c, f32 *out, f32 r);
void Char_UpdateHangingBones(DrawObjFull *o);
void Char_UpdateFace(DrawObjFull *o);
s32 func_00340940(Zone *z, s32 *xz, s32 n);
void dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(Zone *z);
s32 func_00340DB0(Zone *z, s32 *xz, s32 n, f32 r);
s32 admit_collision_proxy_by_actor_class_policy_and_local_identity_candidate(Zone *z, DrawObjFull *o);
s32 RoomObj_IsAtPushSide(DrawObjFull *o, u8 item);
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 kind);
s16 func_00346F20(s32 from, s32 to, s32 n);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
void Char_MoveCollSphere(DrawObjFull *o);
u16 func_005445D0(f32 *p);
void Char_GetStepTo(DrawObjFull *o, f32 *to, f32 *step, u32 frames);
void Char_GetTurnStepTo(DrawObjFull *o, s16 *to, s16 *step, u32 frames);
s32 Char_TiltToGround(DrawObjFull *o);
void request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(DrawObjFull *o, s32 a);
s32 gate_actor_health_adjustment_and_refresh_remote_class_candidate(DrawObjFull *o, u16 dmg, s32 a);
s32 admit_owner_periodic_effect_for_flagged_motion_states_except_substate34(DrawObjFull *o);
void Char_Recover(DrawObjFull *o, s32 cond);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 kind);
#ifdef VERSION_F2
s32 is_locally_controlled_actor_candidate(void *o);
#else
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
#endif
s32 QuestNet_IsRunning(void);
void set_actor_flag400_and_reset_motion_candidate(DrawObjFull *o);
void actor_recovery_or_action_four_transition_candidate(DrawObjFull *o, s32 a);
void notify_progression_gauge_threshold_crossings_candidate(DrawObjFull *o, u32 from, u32 to);
void relocate_single_actor_to_admitted_plain_node_candidate(DrawObjFull *o);     /* SINGLE.BIN */
s32 Player_UpdateVirus(DrawObjFull *o);
s32 tick_room29_type3717_inventory_quantities_and_transform_at_zero_candidate(DrawObjFull *o);
s32 is_session_submode_1_or_2(void);
void adjust_actor_bac_progression_gauge_with_authority_modifier_and_cap_event_gates(DrawObjFull *o, u16 a, s32 b);
void set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(DrawObjFull *o, s32 a);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s32 test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(DrawObjFull *o, u16 item);
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, u8 what);
s32 Char_StartPickUp(DrawObjFull *o, u8 item);
s32 apply_resource_quantity_policy_refresh_depletion_and_mark_local_use_candidate(DrawObjFull *o, u8 item);
void func_0062CF10(DrawObjFull *o, u8 item);
s8 test_owned_resource_use_by_template_flag_priority_candidate(u8 item, DrawObjFull *o);
void request_resource_qualified_actor_sound_or_class_one_event_remap_candidate(DrawObjFull *o, s32 a);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
f32 func_00340100(s16 a);

f32 Coll_FindFloor(const f32 *p, f32 *normal, f32 *m, u8 *kind, s32 want, u8 *sub, u16 *id, u8 doMtx);

s32 consume_actor_cooperation_request_kind2_candidate(DrawObjFull *o);
void update_command_actor_terminal_flags_then_secondary_or_FB7_dispatch_candidate(DrawObjFull *o);
void func_006AE930(void);
s32 apply_owned_resource_quantity_pair_operation_candidate(u8 item, u8 other, u8 holder);
s32 remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, u8 slot);
void Char_TidyItems(DrawObjFull *p);
void func_00346DE0(DrawObjFull *o, DrawObjFull *p, s16 *ang);
void Char_TakePendingHit(DrawObjFull *o);
void func_005C41A0(DrawObjFull *o);
void select_terminal_or_recovery_action_from_ba0_and_actor143_flags_candidate(DrawObjFull *o, s32 a);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 enter_substate_b7_from_flag80_and_f78_bit20(DrawObjFull *o);
s32 enter_action_two_state15_for_selected_character_one_candidate(DrawObjFull *o);
s32 Char_CheckStickFlick(DrawObjFull *o);
s32 actor_primary_transition_disabled_zero_stub_f680(DrawObjFull *o);
s32 actor_primary_transition_disabled_zero_stub_e950(DrawObjFull *o);
s32 Char_CheckObstacle(DrawObjFull *o);
s32 gate_control_request_consumption_by_local_input_candidate(DrawObjFull *o);
s32 actor_primary_transition_disabled_zero_stub_fb70(DrawObjFull *o);
s32 actor_primary_transition_disabled_zero_stub_fb80(DrawObjFull *o);
s32 Char_CheckAim(DrawObjFull *o);
s32 Char_CheckQuickTurn(DrawObjFull *o);
s32 Char_CheckUseHandItem(DrawObjFull *o);
s32 actor_primary_transition_disabled_zero_stub_dcf0(DrawObjFull *o, s32 a);
s32 select_first_sorted_target_with_height_yaw_and_cached_admission_candidate(DrawObjFull *o, f32 range);
s32 Char_PickAimTarget(DrawObjFull *o);
s32 test_resource_below_capacity_and_available_compatible_inventory_quantity(DrawObjFull *o, u8 item);
s32 Char_CheckActionButton(DrawObjFull *o);
f32 func_003400C0(s16 a);
u8 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
s32 prepare_contact_offset_alignment_target_candidate(DrawObjFull *o, s32 angle, f32 dist);
s32 derive_room_grid_object_exit_half_height_and_conditionally_uncount_candidate(DrawObjFull *o);
s32 Char_DoZoneAction(DrawObjFull *o, u8 b);
void dispatch_first_active_kind83_proxy_when_point_is_outside_polygon_candidate(f32 *pos, DrawObjFull *o, u8 a);
void promote_actor_cdd_high_flag_from_action_five_resource_contact_candidate(DrawObjFull *o);
s8 calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate(DrawObjFull *o);
void set_actor_flag_10000_and_local_status_byte_on_authority_candidate(DrawObjFull *o);
void execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(DrawObjFull *o);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, s32 a, u8 b);
s32 test_actor_action_one_substate_admission_set_candidate(DrawObjFull *o);
void select_actor_numeric_locomotion_substate_from_target_delta_candidate(DrawObjFull *o);
s32 Char_StepNetPush(DrawObjFull *o);
u16 get_resource_action_class_as_signed_byte_adapter_candidate(u8 item);
void flmatInit(f32 *m);
void flvecNormalize(f32 *v);
void Char_PlaceHandItem(DrawObjFull *o, u8 item, s32 bone);
void set_paired_model_node_y_and_actor_pose_flag_by_four_modes_candidate(DrawObjFull *o, s32 a);
void refresh_actor_b9b_class_from_flags_and_percentage_candidate(DrawObjFull *o);
DrawObjFull *Char_GetLinked(DrawObjFull *o);
void update_cooperation_request_fields_and_optional_notify_candidate(DrawObjFull *o, s32 k);
u16 Char_GetNetId(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void dispatch_actor_secondary_action_immediately_candidate(DrawObjFull *o);
void Npc_StepWay(DrawObjFull *o);
void release_resource_instances_with_actor_locality_gate_and_journal_candidate(DrawObjFull *o, s32 a, u8 b);
void Player_PutAwayHandItem(DrawObjFull *o);
void clear_actor_ba0_bit_80000(DrawObjFull *o);
void clear_nonnull_class_zero_actor_d28_word(DrawObjFull *o);
void func_00636F90(DrawObjFull *o);
s32 override_pending_hit_response_for_selected_54f_action_classes_candidate(DrawObjFull *o);
void Npc_WayStand(DrawObjFull *o);
void Npc_WayWalkTo(DrawObjFull *o);
void tick_FB7_two_point_approach_using_substate_six_candidate(DrawObjFull *o);
void tick_FB7_three_explicit_yaw_alignment_and_control_request_completion_candidate(DrawObjFull *o);
void tick_FB7_four_substate_F_approach_until_full_distance_below_fifty_candidate(DrawObjFull *o);
void tick_FB7_five_substate_10_approach_until_full_distance_below_fifty_candidate(DrawObjFull *o);
void tick_FB7_six_interaction_request_and_substate_completion_candidate(DrawObjFull *o);
void tick_FB7_seven_reverse_point_approach_then_face_away_candidate(DrawObjFull *o);
void tick_FB7_eight_action_one_48_or_49_with_command_halfword_candidate(DrawObjFull *o);
void tick_FB7_nine_enter_action_two_and_acknowledge_dispatch_phase_candidate(DrawObjFull *o);
void tick_FB7_ten_action_two_refresh_then_wait_for_substate_one_candidate(DrawObjFull *o);
void tick_FB7_eleven_action_two_substate_seven_until_return_to_action_one_candidate(DrawObjFull *o);
void tick_FB7_twelve_or_fourteen_repeated_target_action_two_sequence_candidate(DrawObjFull *o);
void tick_FB7_thirteen_align_explicit_command_yaw_and_clear_acknowledgement_candidate(DrawObjFull *o);
void tick_FB7_fifteen_classify_command_yaw_then_point_steer_substate_six_candidate(DrawObjFull *o);
u8 Char_GetStepToward(DrawObjFull *o, f32 *to, s16 tol);
f32 Char_GetFloorDistance(DrawObjFull *o, f32 *to);
void Char_TurnToward(DrawObjFull *o, s32 a);
void Char_RunKindStep(DrawObjFull *o);
s16 func_346C50(f32 *from, f32 *to);
void func_005E91A0(DrawObjFull *o);
s32 Char_TakeMotionChange(DrawObjFull *o);

/* The actions a character may start this frame, first come first served (players only for
   most). */
s32 Char_CheckConditionChange(DrawObjFull *o);

void Char_ClearStart(DrawObjFull *o);
void Char_StepStand(DrawObjFull *o);
s16 Char_GetTurnSpeed(DrawObjFull *o);
f32 Char_GetMotionLoopFrame(DrawObjFull *o, u16 motion, s32 a);
DrawObjFull *func_00634C00(s32 i);

/* What o holds on to (0xC66: a player, or with 0x8000 a thing; 0xFFFF: nothing). */

u8 classify_actor_yaw_relative_to_queried_surface_up_axis_projection_candidate(DrawObjFull *o);
f32 Char_MapFrameToMotion(DrawObjFull *o, u16 id, s32 c);
void copy_matching_model_component_parameters_into_instance_component_bank_candidate(DrawObjFull *o, s32 a);
void Char_StartWalkMotion(DrawObjFull *o, u8 n);
void Char_StepWalkLayer(DrawObjFull *o);
f32 Char_GetStrideFrame(DrawObjFull *o, u16 motion);
void Char_TakeStepMove(DrawObjFull *o);
u8 Char_IsFloorKind1Ahead(DrawObjFull *o, f32 *out);
s8 advance_animation_track_frame_and_boundary_flags(void *l, f32 speed);
void func_192BD0(f32 frame, s32 a, s32 b);
s32 flCalcTransVelocity(f32 t0, f32 t1, f32 *out, void *b);
s32 transition_directional_substate_from_f78_edge_bits_candidate(DrawObjFull *o, u8 set);
s32 set_actor_phase_ff_when_f80_turn_bits_released(DrawObjFull *o);
s32 Char_CheckStopTurn(DrawObjFull *o);
s32 Char_CheckResumeWalk(DrawObjFull *o);
s32 Char_CheckWalkTurn(DrawObjFull *o);
s32 Char_CheckResumeRun(DrawObjFull *o);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
DrawObjFull *func_00651300(s32 i);
#ifdef VERSION_F2
void ItemSlot_Release(u8 slot, u8 owner);
#else
void ItemSlot_Release(u8 item, u8 who);
#endif
s32 pickup_confirmation_ui_service(DrawObjFull *o, s32 a);
s32 execute_single_inventory_admission_result_candidate(DrawObjFull *o, u8 item, u8 at, s8 how);
void Char_StepPickUp(DrawObjFull *o);
void *ItemSlot_ShowInHand(u8 slot);
s16 Char_GetHeldWeaponKind(void *o);
void Char_StepTakeInHand(DrawObjFull *o);
s32 select_nearby_eligible_related_actor_and_record_request_candidate(DrawObjFull *o);
void start_substate_a1_and_publish_related_actor_request_candidate(DrawObjFull *o, s32 a);
void request_mode2_spk_text_with_sixty_lifetime_and_priority_one(s32 n);
s32 derive_room_grid_object_entry_half_height_and_conditionally_count_candidate(u8 thing, DrawObjFull *o);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
void select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(DrawObjFull *o, u8 model);
void Char_StartColorFade(DrawObjFull *o, s32 a, s32 b);
void Char_StepDoor(DrawObjFull *o);
s32 Char_SlideToDoorSpot(DrawObjFull *o);
s16 flConvertRtoS(f32 rad);
CmMotRef *Char_GetMotionRef(DrawObjFull *o, u16 motion);
void Char_UnpackMotionRef(DrawObjFull *o, CmMotInfo *info, CmMotRef *m);
void configure_animation_from_actor_resource518_then_store_selected_motion_halfword(DrawObjFull *o, s16 frame, s32 a, f32 start, f32 blend);
void select_primary_motion_and_secondary_motion_id_then_blend_both_channels_candidate(DrawObjFull *o, u16 a, u16 b, f32 c);
s8 advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(DrawObjFull *o, f32 speed, f32 w);
void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed);
s8 advance_and_evaluate_actor_animation_channel_in_bank_candidate(DrawObjFull *o, s32 a, s32 b, f32 speed);
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, s32 a, f32 w, f32 inv);
s32 advance_actor_animation_track_and_extract_motion_candidate(DrawObjFull *o, u16 layer, f32 speed);
void interpolate_xyz_with_actor_alignment_curve_candidate(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);

/* The collision sphere (0x1AC): keeps last frame's, then moves it towards its target (0xCB8)
   over the frames left in 0xCB2. */
void Char_StepCollSphere(DrawObjFull *o) {
    *(F32x4 *)o->unk1BC = *(F32x4 *)o->unk1AC;
    if (o->unkCB1[1] == 0) {
        return;
    }
    if (--o->unkCB1[1] != 0) {
        o->unk1AC[0] += FIELD(o, f32, VER(0xCC8, 0xCD8));
        o->unk1AC[1] += FIELD(o, f32, VER(0xCCC, 0xCDC));
        o->unk1B4[0] += FIELD(o, f32, VER(0xCD0, 0xCE0));
        return;
    }
    *(F32x4 *)o->unk1AC = *(F32x4 *)(u32)o->unkCB8;
}

/* Unless D_0048BF60.unk28 is 1 or 0x54A bit 2: queues request (1, 0) for another player or an
   enemy that isn't idle, else (1, 3). */
void enqueue_actor_tag1_with_class_and_locality_selected_tag0_or3_candidate(DrawObjFull *o) {
    if (D_0048BF60.unk28 != 1 && !(o->unk54A & 4)) {
        if (is_idle() == 0 && o->type == 0 && o->kind != D_0048BF60.unk1D) {
            append_work_pointer_and_halfword_tags_to_bounded32_queue_candidate(o, 1, 0);
        } else if (o->type == 1) {
            append_work_pointer_and_halfword_tags_to_bounded32_queue_candidate(o, 1, 0);
        } else {
            append_work_pointer_and_halfword_tags_to_bounded32_queue_candidate(o, 1, 3);
        }
    }
}

/* The nth thing (enemy) in o's view: active, posed, not hidden (0xC94 bit 0), within range, at
   most 300 above and 100 below, in sight, and within fov/2 of o's heading (by the heading kept
   in the relation tables, or with mode 1 by the line from o's bone 11 to its watched bone). Goes
   by o's list of things, nearest first. */
#ifdef NON_MATCHING   /* register allocation; the original places the loop's setup after the loop */
Thing *Char_FindThingInView(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range) {
    Vec3 eye;
    Vec3 to;
    s32 half;
    u8 n;
    u8 i;
    Relation *rel;
    Thing *t;
    u8 *list;

    i = 0;
    n = 0;
    if (o->type == 0) {
        list = D_003840E0[o->kind];
        rel = D_00385490[o->kind];
    } else {
        list = D_00383D50[o->kind];
        rel = D_003844F0[o->kind];
    }
    for (half = fov / 2; list[i] != 0xFF && i < 50; i++) {
        t = &D_003FFCA0[list[i]];
        if (t == NULL || t->active == 0 || t->model == NULL || (t->unkC94 & 1)) {
            continue;
        }
        if (!(rel[list[i]].dist <= range) || !(t->pos[1] - o->unk38[1] <= 300.0f) ||
            !(o->unk38[1] - t->pos[1] <= 100.0f) || (u8)rel[list[i]].hidden != 0) {
            continue;
        }
        if (mode != 1) {
            if (!(flAbs((s16)(rel[list[i]].angle - o->unk92)) <= flAbs(half))) {
                continue;
            }
        } else {
            eye = *(Vec3 *)OBJ_BONES(o)[0xB]->world[3];
            if (((FlBone **)t->model->unk820)[0] != NULL) {
                to = *(Vec3 *)((FlBone **)t->model->unk820)[t->unk552]->world[3];
            } else {
                to = *(Vec3 *)t->pos;
            }
            if (!(flAbs((s16)((s16)func_00346C50(&eye.x, &to.x) - o->unk92)) <= flAbs(half))) {
                continue;
            }
        }
        if (n == nth) {
            return t;
        }
        n++;
    }
    return NULL;
}
#endif

/* Where o's bone b is (its position when it has no skeleton). */
void Char_GetBonePos(DrawObjFull *o, u8 b, f32 *out) {
    FlBone **bones = OBJ_BONES(o);
    Vec3 *p;

    if (bones[0] != NULL) {
        p = (Vec3 *)bones[b]->world[3];
    } else {
        p = (Vec3 *)o->unk38;
    }
    *(Vec3 *)out = *p;
}

/* Turns the head toward ang (x, y; limited to +-0x17FF and +-0x1FFF) over the frames left in
   unkBD2, a step a call, and poses the head bone (its matrix kept at 0xBF0). */
#ifdef NON_MATCHING   /* the head bone is loaded once where the original reloads it */
void Char_TurnHead(DrawObjFull *o, s16 *ang) {
    FlBone **bones = OBJ_BONES(o);
    s16 x;
    s16 y = ang[1];

    x = ang[0];

    if (y >= 0x2000) {
        y = 0x1FFF;
    }
    if (y < -0x1FFF) {
        y = -0x1FFF;
    }
    if (x >= 0x1800) {
        x = 0x17FF;
    }
    if (x < -0x17FF) {
        x = -0x17FF;
    }
    if (o->unkBD2 == 0) {
        o->unkBD2 = 1;
    }
    o->unkBD4[0] = (x - o->unkBD8[0]) / o->unkBD2;
    o->unkBD4[1] = (y - o->unkBD8[1]) / o->unkBD2;
    o->unkBD2--;
    o->unkBD8[0] += o->unkBD4[0];
    o->unkBD8[1] += o->unkBD4[1];
    func_00340310(o->unkBDC[0] = o->unkBD8[0], o->unkBDC[1] = o->unkBD8[1], ANG(bones[0x15]->cur[1][2]),
                  (Mat44 *)bones[0x15]->local);
    rebuild_node_tree_matrices_with_parent_scale_compensation_candidate(bones[0x15], bones[0x14]->world[0], bones[0x14]->cur[0][0], bones[0x14]->cur[0][1],
                  bones[0x14]->cur[0][2]);
    flmatCopy(o->unkBF0, bones[0x15]->local[0]);
}
#endif

/* The head's turn (from the skeleton's head bone) as angles. */
void Char_ReadHeadTurn(DrawObjFull *o) {
    u8 *m = (u8 *)o->model;

    o->unkBD8[0] = 0.5f + 65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x110) / D_00239E18;
    o->unkBD8[1] = 0.5f + 65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x114) / D_00239E18;
    o->unkBD4[1] = 0;
    o->unkBD4[0] = 0;
    o->unkBD1 = 0;
    o->unkBD2 = 0;
    o->unkC30 = 0;
    o->unkBE0 = NULL;
}

/* Where the head looks (mode, from the caller; forced to 0 while hurt (0xBA0 0x8038), and on
   motions with 0x211 bits 0x18 it is taken as already done): 0 back to the motion's own turn,
   1 at the nearest character in view within 1000 (0xBE0; another one after unkC30 frames), 2
   along the room's point D_00477EE8 (170 up), 4 at 0xB48's target for 0xB60 frames, 5 by the
   left stick, 6 at the room's origin (170 up). */
#ifdef NON_MATCHING   /* register allocation; ang[1] through a pointer in the original */
void Char_UpdateHeadLook(DrawObjFull *o, u8 mode) {
    f32 m[4][4];
    s16 ang[3];
    Vec3 from;
    Vec3 tgt;
    Vec3 tmp;
    Vec3 d;
    Vec3 eye;
    Vec3 to;
    s16 dir;
    FlBone **bones;
    DrawObjFull *t;
    DrawObjFull *near;
    f32 dist;
    f32 a;
    s16 hx;
    s16 hy;
    u32 div;
    f32 rate = D_00306590.unkC ? 6 : 12;

    if (D_0023BB98 == 1 && D_0048BF88[0] == 0) {
        return;
    }
    bones = OBJ_BONES(o);
    if (o->unkBA0 & 0x8000) {
        mode = 0;
    }
    if (o->unkBA0 & 0x38) {
        mode = 0;
    }
    if ((((s8 *)o->unk204)[0xD] & 0x18) && mode != 0) {
        mode = 0;
        o->unkBD1 = 1;
    }
    t = o->unkBE0;
    hx = ANG(bones[0x15]->cur[1][0]);
    hy = ANG(bones[0x15]->cur[1][1]);
    if (t != NULL && (t->active == 0 || t->model == NULL)) {
        o->unkBE0 = NULL;
    }
    switch (mode) {
    case 0:
        if (o->unkBD1 != 0) {
            o->unkBD1 = 0;
            if (D_0048BF88[0] != 0) {
                if (o->unkB60 > 0) {
                    o->unkBD2 = o->unkB60;
                    o->unkBD2 = (D_00306590.unkC ? o->unkBD2 / 2 : o->unkBD2) + 1;
                } else {
                    o->unkBD2 = 10;
                }
            } else {
                o->unkBD2 = 10;
            }
        }
        if (o->unkBD1 == 0 && o->unkBD2 != 0) {
            ang[0] = 0.5f + 65536.0f * bones[0x15]->cur[1][0] / D_00239E18;
            ang[1] = 0.5f + 65536.0f * bones[0x15]->cur[1][1] / D_00239E18;
            ang[2] = 0.5f + 65536.0f * bones[0x15]->cur[1][2] / D_00239E18;
            Char_TurnHead(o, ang);
            if (o->unkBD2 == 0) {
                Char_ReadHeadTurn(o);
            }
        }
        break;
    case 1:
        near = (DrawObjFull *)Char_FindThingInView(o, 1, -0x8000, 0, 1000.0f);
        if (o->unkBD1 == 0) {
            if (o->unkBD2 != 0) {
                Char_UpdateHeadLook(o, 0);
                break;
            }
            if (o->unkC30 == 0) {
                if (o->unkBE0 == NULL && near == NULL) {
                    break;
                }
                o->unkBE0 = near;
                o->unkBD2 = 1;
                div = D_00306590.unkC ? 2 : 1;
                o->unkC30 = (D_0023ACC4 + (func_001ADEF0(1) & 0xFFFF) % D_0023ACC0) / div;
            } else {
                o->unkC30--;
                break;
            }
        }
        t = o->unkBE0;
        if (t != NULL) {
            eye = *(Vec3 *)OBJ_BONES(o)[0x14]->world[3];
            if (OBJ_BONES(t)[0] != NULL) {
                to = *(Vec3 *)OBJ_BONES(t)[t->unk552]->world[3];
            } else {
                to = *(Vec3 *)t->unk38;
            }
            d.x = to.x - eye.x;
            d.y = to.y - eye.y;
            d.z = to.z - eye.z;
            dir = func_00346C50(&eye.x, &to.x);
            dist = flvecCalcLength(&d.x);
            a = flAbs((s16)(dir - o->unk92));
            if (a > flAbs(16384.0f)) {
                o->unkBD2 = 0;
                o->unkC30 = 0;
            }
            if (dist > 1000.0f) {
                o->unkBD2 = 0;
                o->unkC30 = 0;
            }
        }
        if (o->unkBD2 == 0) {
            if (o->unkC30 == 0) {
                near = (DrawObjFull *)Char_FindThingInView(o, 1, -0x8000, 1, 1000.0f);
                if (near == o->unkBE0) {
                    near = (DrawObjFull *)Char_FindThingInView(o, 1, -0x8000, 0, 1000.0f);
                } else if (near == NULL) {
                    near = (DrawObjFull *)Char_FindThingInView(o, 1, -0x8000, 0, 1000.0f);
                }
                o->unkBD1 = 0;
                o->unkBE0 = near;
                div = D_00306590.unkC ? 2 : 1;
                o->unkC30 = (D_0023ACC4 + (func_001ADEF0(1) & 0xFFFF) % D_0023ACC0) / div;
            } else {
                o->unkC30--;
            }
        }
        t = o->unkBE0;
        if (t == NULL) {
            o->unkBD1 = 1;
            Char_UpdateHeadLook(o, 0);
            break;
        }
        Char_GetBonePos(t, t->unk552, &tgt.x);
        flmatInvert(m[0], bones[0x14]->world[0]);
        from.x = bones[0x15]->cur[2][0];
        from.y = bones[0x15]->cur[2][1];
        from.z = bones[0x15]->cur[2][2];
        flvecApplyMat33_2(&tgt.x, m[0]);
        tgt.x += m[3][0];
        tgt.y += m[3][1];
        tgt.z += m[3][2];
        func_00346CD0(ang, &from.x, &tgt.x);
        ang[0] = -ang[0];
        ang[1] -= ANG(bones[0x15]->cur[1][1]);
        ang[2] = 0.5f + 65536.0f * bones[0x15]->cur[1][2] / D_00239E18;
        if (o->unkBD1 != 1) {
            if (flAbs(ang[0] - o->unkBD8[0]) > flAbs(ang[1] - o->unkBD8[1])) {
                o->unkBD2 = 1.0f + flAbs(ang[0] - o->unkBD8[0]) / (6144.0f / rate);
            } else {
                o->unkBD2 = 1.0f + flAbs(ang[1] - o->unkBD8[1]) / (8192.0f / rate);
            }
        }
        o->unkBD1 = 1;
        Char_TurnHead(o, ang);
        break;
    case 2:
        if (o->unkBD1 == 2 && o->unkBD2 != 0) {
            o->unkBD2--;
            o->unkBD8[0] += o->unkBD4[0];
            o->unkBD8[1] += o->unkBD4[1];
            ang[0] = o->unkBD8[0];
            ang[1] = o->unkBD8[1];
            ang[2] = 0.5f + 65536.0f * bones[0x15]->bind[1][2] / D_00239E18;
            apply_three_signed_angles_to_selected_model_node_matrix40(o, 0x15, ang);
            break;
        }
        tgt = *(Vec3 *)D_00477EE8;
        tgt.y += 170.0f;
        Char_GetBonePos(o, 0x15, &from.x);
        func_00346CD0(ang, &from.x, &tgt.x);
        ang[0] = -ang[0];
        ang[1] -= o->unk92;
        o->unkBD1 = 2;
        break;
    case 4:
        if (o->unkB60 > 0) {
            o->unkBD2 = o->unkB60;
            o->unkBD2 = (D_00306590.unkC ? o->unkBD2 / 2 : o->unkBD2) + 1;
            o->unkBD1 = 4;
        }
        if (o->unkB60 != 0) {
            switch (o->unkB48) {
            case 0:
                tgt = *(Vec3 *)o->unkB54;
                break;
            case 1:
                Char_GetBonePos(o->unkB4C, 0, &tmp.x);
                Char_GetBonePos(o->unkB4C, 2, &tgt.x);
                tgt.y = tmp.y + o->unkB50;
                break;
            }
            Char_GetBonePos(o, 0x15, &from.x);
            flmatInvert(m[0], bones[0x14]->world[0]);
            flvecApplyMat33_2(&from.x, m[0]);
            from.x += m[3][0];
            from.y += m[3][1];
            from.z += m[3][2];
            flvecApplyMat33_2(&tgt.x, m[0]);
            tgt.x += m[3][0];
            tgt.y += m[3][1];
            tgt.z += m[3][2];
            func_00346CD0(ang, &from.x, &tgt.x);
            ang[0] = -ang[0];
            ang[1] -= ANG(bones[0x15]->cur[1][1]);
            ang[2] = 0.5f + 65536.0f * bones[0x15]->cur[1][2] / D_00239E18;
            Char_TurnHead(o, ang);
            break;
        }
        Char_UpdateHeadLook(o, 0);
        break;
    case 5:
        if (o->unkBD1 != 5) {
            o->unkBD1 = 5;
            o->unkBD2 = 1;
            o->unkBD8[0] = hx;
            o->unkBD8[1] = hy;
        }
        ang[0] = hx + (s16)((f32)(o->ctrl.ly * 0x1800) / 127.0f);
        ang[1] = hy - (s16)((f32)(o->ctrl.lx << 13) / 127.0f);
        ang[2] = 0.5f + 65536.0f * bones[0x15]->bind[1][2] / D_00239E18;
        Char_TurnHead(o, ang);
        break;
    case 6:
        if (o->unkBD1 == 6 && o->unkBD2 != 0) {
            o->unkBD2--;
            o->unkBD8[0] += o->unkBD4[0];
            o->unkBD8[1] += o->unkBD4[1];
            ang[0] = o->unkBD8[0];
            ang[1] = o->unkBD8[1];
            ang[2] = 0.5f + 65536.0f * bones[0x15]->bind[1][2] / D_00239E18;
            Char_TurnHead(o, ang);
            break;
        }
        tgt.y = 0.0f;
        tgt.x = 0.0f;
        tgt.z = 0.0f;
        tgt.y += 170.0f;
        Char_GetBonePos(o, 0x15, &from.x);
        func_00346CD0(ang, &from.x, &tgt.x);
        ang[0] = -ang[0];
        ang[1] -= o->unk92;
        if (o->unkBD1 != 6) {
            if (flAbs(ang[0]) > flAbs(ang[1])) {
                o->unkBD2 = 1.0f + flAbs(ang[0] - o->unkBD8[0]) / (6144.0f / rate);
            } else {
                o->unkBD2 = 1.0f + flAbs(ang[1] - o->unkBD8[1]) / (8192.0f / rate);
            }
        }
        o->unkBD1 = 6;
        Char_TurnHead(o, ang);
        break;
    }
}
#endif

/* Runs advance_actor_ce8_highbyte_increase_candidate for flag 0x4000 (unkBA4), else advance_actor_ce8_highbyte_decrease_candidate for 0x8000. */
void tick_actor_ce8_highbyte_direction_from_ba4_priority_adapter(DrawObjFull *o) {
    s32 f = o->unkBA4;

    if (f & 0x4000) {
        advance_actor_ce8_highbyte_increase_candidate(o, f);
        return;
    }
    if (f & 0x8000) {
        advance_actor_ce8_highbyte_decrease_candidate(o, f);
        return;
    }
}

/* Moves a character by its velocity (0x4E4, in its own frame: through its rotation and its
   x/z scale, times its speed factor). */

/* likely: Char_ApplyVelocity (high; moves a character by its velocity 0x4E4; not applied: a netwk comment names it, and the rename tool would add the symbol to netwk) */
void build_rotated_actor_displacement_candidate_0062CA30(DrawObjFull *o) {
    f32 v[4];
    f32 m[16];
    f32 s[16];

    flmatInit(m);
    func_00340310(o->unk90, o->unk92, o->unk94, (Mat44 *)m);
    if (!(o->unk54A & 8)) {
        flmatMakeScale(o->unkB4[0], 1.0f, o->unkB4[2], s);
        flmatMul2(m, s);
    }
    o->unk54A &= ~8;
    flvecApplyMat33(v, (f32 *)o->unk4E4, m);
    v[0] *= o->unkF0;
    v[1] *= o->unkF0;
    v[2] *= o->unkF0;
    o->unk38[0] += v[0];
    o->unk38[1] += v[1];
    o->unk38[2] += v[2];
}

#ifdef VERSION_F2
void func_00631CE0(void);
typedef struct {
    u8 pad0[0x10AC];
    u8 held[3];         /* 0x10AC */
    u8 pad10AF[0x10B6 - 0x10AF];
    u8 extra;           /* 0x10B6 */
} HeldView;
#endif
/* Drops what character o holds (a: 0 our own player only, 1 the others only, else any): puts
   away the item in hand, then once (0x2000000) drops the extra items (unkC84, and unkC88 for
   character 6). Returns how many dropped, -1 when nothing. */
s32 Char_DropHeldItems(DrawObjFull *o, s32 a) {
#ifdef VERSION_F2
    HeldView *view = (HeldView *)o;
#endif
    s32 n;
    s32 m;

    if (o->type != 0) {
        return -1;
    }
    m = (u8)a;
    switch (m) {
    case 0:
        if (o->kind != D_0048BF60.unk1D) {
            return -1;
        }
#ifdef VERSION_F2
        func_00631CE0();
#endif
        break;
    case 1:
        if (o->kind == D_0048BF60.unk1D) {
            return -1;
        }
        break;
    }
    if (o->unkC7C != 0) {
        ItemSlot_PutAway(o->unkC7C);
        o->unkC7C = 0;
        o->unkCA8 = 0;
    }
    if (o->unkBA4 & 0x2000000) {
        return -1;
    }
    o->unkBA4 |= 0x2000000;
    if (o->unkC84[0] == 0 && o->unkC88[0] == 0) {
        return -1;
    }
    n = (s8)append_eligible_owned_resources_and_regroup_auxiliary_list_candidate(o->kind, o->unkC84, 4);
    if (o->unkB98 == 6) {
        n = (s8)(n + append_eligible_owned_resources_and_regroup_auxiliary_list_candidate(o->kind, o->unkC88, 0x20));
    }
#ifdef VERSION_F2
    if (o->isNpc != 0) {
        ItemSlot_Release(view->held[0], o->kind);
        ItemSlot_Release(view->held[1], o->kind);
        ItemSlot_Release(view->held[2], o->kind);
        ItemSlot_Release(view->extra, o->kind);
        view->held[0] = 0;
        view->held[1] = 0;
        view->held[2] = 0;
        view->extra = 0;
    }
#endif
    memset(o->unkC84, 0, 4);
    memset(o->unkC88, 0, 0x20);
    if (m == 1) {
        return n;
    }
    o->unkD92 |= 0x2000;
    return n;
}

#ifdef VERSION_F2
extern u16 D_0038AE12[];
void func_0034B7D0(s32 a, s32 b, s32 c);
typedef struct {
    u8 pad0[0x148];
    u8 attackerKind;    /* 0x148 */
    u8 attackerSlot;    /* 0x149 */
    u8 attackerKind2;   /* 0x14A */
    u8 attackerSlot2;   /* 0x14B */
    u8 pad14C[0xB3C - 0x14C];
    DrawObjFull *target; /* 0xB3C */
} ReportView;
typedef struct {
    u8 pad0[0x1096];
    u8 hitBy;           /* 0x1096 */
    u8 hitTo;           /* 0x1097 */
} HitLinkView;
#endif
/* o was hit by its attacker (unkB24) on behalf of player 0x149 (or 0x14B): an online hit counts
   (D_00389692) and is reported (messages 7 and 8) unless both are on the same team. */
void Net_ReportHit(DrawObjFull *o) {
    DrawObjFull *q;
#ifdef VERSION_F2
    DrawObjFull *p = ((ReportView *)o)->target;
#else
    DrawObjFull *p = FIELD(o, DrawObjFull *, 0xB24);
#endif

#ifdef VERSION_F2
    if (((ReportView *)o)->attackerKind != 0) {
        if (((ReportView *)o)->attackerKind2 != 0) {
#else
    if (FIELD(o, u8, 0x148) != 0) {
        if (FIELD(o, u8, 0x14A) != 0) {
#endif
            return;
        }
#ifdef VERSION_F2
        if (((ReportView *)o)->attackerSlot2 >= D_0023BE14) {
#else
        if (FIELD(o, u8, 0x14B) >= D_0023BE14) {
#endif
            return;
        }
#ifdef VERSION_F2
        q = &D_00476DD0[((ReportView *)o)->attackerSlot2];
#else
        q = &D_00476DD0[FIELD(o, u8, 0x14B)];
#endif
    } else {
#ifdef VERSION_F2
        if (((ReportView *)o)->attackerSlot >= D_0023BE14) {
#else
        if (FIELD(o, u8, 0x149) >= D_0023BE14) {
#endif
            return;
        }
#ifdef VERSION_F2
        q = &D_00476DD0[((ReportView *)o)->attackerSlot];
#else
        q = &D_00476DD0[FIELD(o, u8, 0x149)];
#endif
    }
    if (p == NULL || p->active == 0 || p->visible == 0) {
        return;
    }
#ifdef VERSION_F2
    if (p->type == 0 && q->kind == p->kind) {
#else
    if (p->type == 0 && q->unkB98 == p->unkB98) {
#endif
        return;
    }
    if (is_locally_controlled_actor_candidate(q) == 1) {
#ifdef VERSION_F2
        D_0038AE12[0]++;
#else
        D_00389692[0]++;
#endif
        if (p->type == 0) {
#ifdef VERSION_F2
            func_0034B7D0(7, (u16)(((p->unkB98 & 0xF) << 12) | (p->unkBB4 & 0xFFF)), 0);
#else
            func_0034B7D0(7, p->unkB98, 0);
#endif
        }
    }
    if (is_locally_controlled_actor_candidate(p) == 1 && p->type == 0) {
#ifdef VERSION_F2
        func_0034B7D0(8, (u16)(((q->unkB98 & 0xF) << 12) | (q->unkBB4 & 0xFFF)), 0);
    }
    if (q->type == 0) {
        ((HitLinkView *)q)->hitTo = 0;
        ((HitLinkView *)q)->hitBy = 0;
    }
    if (p->type == 0) {
        ((HitLinkView *)p)->hitTo = 0;
        ((HitLinkView *)p)->hitBy = 0;
    }
    if (q->type == 0) {
        switch (p->type) {
        case 0:
            ((HitLinkView *)q)->hitBy = p->kind + 1;
            ((HitLinkView *)p)->hitTo = q->kind + 1;
            break;
#else
        func_0034B7D0(8, q->unkB98, 0);
#endif
    }
}
#ifdef VERSION_F2
}
#endif

/* o stops (unkBD0) with status 0x10000; for our own player D_003065A8 is set. */
void set_actor_flag_10000_and_local_status_byte_on_authority_candidate(DrawObjFull *o) {
    o->unkBD0 = 0;
    o->unkBA0 |= VER(0x10000, 0x2000000);
    if (is_locally_controlled_actor_candidate(o) == 1) {
        D_003065A8[0] = 1;
    }
}

/* Status bits (unkBA0) Player_StepHeldStill reads (what sets them isn't known yet); File 2 numbers them otherwise. */
#ifdef VERSION_F2
#define ST_HOLD_ANY 0x160       /* any of these, with flag 0x80 (unkBA4), sets ST_HOLD_SET */

#define ST_HOLD_SET 0x4001C0

#define ST_HOLD 0x80            /* our player is held still */

#define ST_HOLD_HIDE 0x400000   /* and hidden meanwhile */
#else
#define ST_HOLD_ANY 0x1A0

#define ST_HOLD_SET 0x1160

#define ST_HOLD 0x40

#define ST_HOLD_HIDE 0x1000
#endif

/* Our player's control step while it is held still (ST_HOLD): hidden, or shown standing (action 4, 1). */
void Player_StepHeldStill(DrawObjFull *o) {
    s32 f;

    if ((o->unkBA4 & 0x80) && (o->unkBA0 & ST_HOLD_ANY)) {
        o->unkBA0 |= ST_HOLD_SET;
    }
    if (o->unk1E2 != D_00306590.unk1C) {
        return;
    }
    f = o->unkBA0;
    if (!(f & ST_HOLD)) {
        return;
    }
    if (f & ST_HOLD_HIDE) {
        o->visible = 0;
        return;
    }
    o->visible = 1;
    if (o->act[0] != 4 || o->act[1] != 1) {
        Char_DropHeldItems(o, 0);
        o->unk54F = 0xA0;
        o->act[0] = 4;
        o->act[1] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
    }
}

/* Links the face's bones (a list ended by 0xFF) to their parents. */
void Face_LinkBones(void *bones, void *face, u8 n) {
    u8 **b = bones;
    BoneLink *l = face;
    u8 *p;

    for (; l->bone != 0xFF; l++) {
        if (l->parent == 0xFF) {
            p = NULL;
        } else {
            p = b[l->parent];
        }
        switch (l->kind) {
        case 0:
            *(u8 **)(b[l->bone] + 0xC8) = p;
            break;
        case 1:
            *(u8 **)(b[l->bone] + 0xD0) = p;
            break;
        case 2:
            *(u8 **)(b[l->bone] + 0xCC) = p;
            break;
        }
    }
}

/* Links the bones of the character's face, picked by kind, costume, NPC model and the zombie
   form (0x54D); nothing for a character without one (0xFF). */
void Char_LinkFace(DrawObjFull *o) {
    u8 n;

    if (o->active != 0 && o->visible != 0 && !(o->unk54A & 0x40)) {
        switch (o->type) {
        case 0:
            if (o->unkBB4 == 0) {
                if (o->unk54D == 1) {
                    n = D_0023ABA8[o->unkB98];
                    switch (n) {
                    case 0xFF:
                        return;
                    }
                } else if (o->costume == 0) {
                    n = D_0023ABA0[o->unkB98];
                    switch (n) {
                    case 0xFF:
                        return;
                    }
                } else {
                    return;
                }
            } else {
                n = D_006DB4FF[o->unkBB4];
                switch (n) {
                case 0xFF:
                    return;
                }
            }
            break;
        default:
            return;
        case 1:
            if (o->unk54D == 1) {
                n = D_006DB5E0[o->unkBB4];
                switch (n) {
                case 0xFF:
                    return;
                }
            } else {
                n = D_006DB500[o->unkBB4];
                switch (n) {
                case 0xFF:
                    return;
                }
            }
            break;
        }
        Face_LinkBones((u8 *)o->model + 0x820, D_006DB880[n], n);
    }
}

/* How far p lies inside a sphere of radius r about c along the direction dir: when it is (or
   is behind it), out is the push along dir (dot + r) and 1. */
s32 Coll_PushOutOfSphereAlong(f32 *p, f32 *c, f32 *dir, f32 *out, f32 r) {
    f32 t[3];
    f32 n[3];
    f32 dot;

    func_00340560(t, c, p);
    flvecCopy(n, dir);
    flvecNormalize(n);
    dot = flvecInnerProduct(n, t);
    if (dot <= 0.0f && !(-dot <= r)) {
        return 0;
    }
    dot += r;
    func_003405D0(out, n, dot);
    return 1;
}

/* Turns face n's eyes: each bone of each eye toward a point ahead of the head, pulled by its
   motion and drifting (0xE58), within its limits. */
#ifdef NON_MATCHING   /* stack layout and register allocation; logic follows the asm */
void Face_UpdateEyes(DrawObjFull *o, u8 n) {
    f32 m[16];
    f32 pm[16];
    f32 hm[16];
    EyeDef *defs[4];
    f32 wpos[3];
    f32 v[3];
    f32 y[3];
    f32 x[3];
    f32 out[3];
    f32 c[3];
    f32 d[3];
    f32 a[3];
    f32 tgt[3];
    f32 pos[3];
    f32 dir[3];
    s16 *l;
    s16 i;
    s16 cnt;
    s16 k;
    s16 j;
    s16 b;
    u16 first;
    s32 end;
    FlBone **bones;
    FlBone **bp;
    EyeDef **dp;
    f32 *e;
    s32 count;
    f32 rx;
    f32 ry;
    u8 *eyes;

    l = D_006DB6C0[n];
    cnt = 0;
    for (i = 0; i < 4; i++) {
        if (*l == -1) {
            break;
        }
        defs[i] = &D_006DB6E0[*l++];
        cnt++;
    }
    count = cnt;
    if (count == 0) {
        return;
    }
    bones = OBJ_BONES(o);
    flmatCopy(hm, bones[0x15]->world[0]);
    for (k = 0; k < count; k++) {
        if (defs[k]->ofs != -1) {
            flvecCopy(c, D_006DB740[defs[k]->ofs]);
            flvecApplyMat33_2(c, OBJ_BONES(o)[0xA]->world[0]);
        }
        dp = &defs[k];
        a[0] = 0.0f;
        a[1] = D_006DB780[(*dp)->aim];
        a[2] = 0.0f;
        v[0] = D_006DB790[(*dp)->pos][0];
        v[1] = D_006DB790[(*dp)->pos][1];
        v[2] = D_006DB790[(*dp)->pos][2];
        flvecApplyMat33_2(v, hm);
        func_003404F0(a, a, v);
        eyes = (u8 *)o + k * 0x48;
        first = D_006DB730[(*dp)->bones][0];
        end = D_006DB730[(*dp)->bones][1];
        for (j = 0, b = first; b < end; b++, j++) {
            bp = &bones[b];
            flmatGetTrans(pos, (*bp)->world[0]);
            flmatGetTrans(v, (*bp)->local[0]);
            if (j == 0) {
                flmatCopy(pm, hm);
            } else {
                Mtx_Mul(m, (*bp)->parent->local[0], pm);
                flmatCopy(pm, m);
            }
            flvecApplyMat33_2(v, pm);
            func_003404F0(wpos, &pm[12], v);
            v[1] = -10.0f;
            v[2] = 0.0f;
            v[0] = 0.0f;
            flvecApplyMat33(dir, v, (*bp)->world[0]);
            func_00340410(d, pos, wpos);
            func_003405D0(d, d, D_006DB7C0[(*dp)->pull]);
            func_003404F0(dir, dir, d);
            flvecOuterProduct(x, dir, a);
            flvecOuterProduct(y, x, dir);
            flvecNormalize(y);
            func_003405D0(y, y, flvecInnerProduct(y, a));
            e = (f32 *)(eyes + 0xE58 + j * 0x24);
            func_003404F0(e, e, y);
            func_003404F0(dir, dir, e);
            func_003404F0(tgt, wpos, dir);
            flmatInvert(m, pm);
            if ((*dp)->ofs == -1) {
                d[0] = -dir[0];
                d[1] = -dir[1];
                d[2] = -dir[2];
                flvecApplyMat33_2(d, m);
                flvecNormalize(d);
            } else {
                if (Coll_PushOutOfSphereAlong(tgt, bones[0x15]->world[3], c, out, D_006DB850[(*dp)->reach][j])) {
                    func_003404F0(tgt, tgt, out);
                }
                func_00340410(d, wpos, tgt);
                flvecApplyMat33_2(d, m);
                flvecNormalize(d);
            }
            if ((j == 0 || ((*dp)->flags & 1)) && (*dp)->lim != -1) {
                f32 *lim = D_006DB7D0[(*dp)->lim];

                if (d[0] < lim[0]) {
                    d[0] = lim[0];
                } else if (!(d[0] <= lim[1])) {
                    d[0] = lim[1];
                }
                if (d[1] < lim[2]) {
                    d[1] = lim[2];
                } else if (!(d[1] <= lim[3])) {
                    d[1] = lim[3];
                }
                if (d[2] < lim[4]) {
                    d[2] = lim[4];
                } else if (!(d[2] <= lim[5])) {
                    d[2] = lim[5];
                }
            }
            ry = atan2_float_tail_adapter_candidate(d[2], d[1]);
            rx = atan2_float_tail_adapter_candidate(-d[0], func_00341860(d[1] * d[1] + d[2] * d[2]));
            flmatInit(m);
            flmatRotZ33(rx, m);
            flmatRotX33(ry, m);
            flvecCopy((*bp)->local[0], &m[0]);
            flvecCopy((*bp)->local[1], &m[4]);
            flvecCopy((*bp)->local[2], &m[8]);
            func_003405D0(e, e, D_0023ABB0[(*dp)->decay]);
        }
    }
    rebuild_node_tree_matrices_with_unit_parent_scale_adapter(bones[first], hm);
}
#endif

// src: MH1-SYM 0x0028CD20
void hit_cap_pk(Capsule *c, CapsuleInfo *out) {
    flvecCopy(out->p0, c->p0);
    flvecCopy(out->p1, c->p1);
    out->r = c->r;
    out->dir[0] = c->p1[0] - c->p0[0];
    out->dir[1] = c->p1[1] - c->p0[1];
    out->dir[2] = c->p1[2] - c->p0[2];
    out->mid[0] = 0.5f * (c->p0[0] + c->p1[0]);
    out->mid[1] = 0.5f * (c->p0[1] + c->p1[1]);
    out->mid[2] = 0.5f * (c->p0[2] + c->p1[2]);
    out->bound = flvecCalcDistance(c->p0, out->mid);
    out->bound += c->r;
}

/* Whether spheres (a, ra) and (b, rb) touch. */
// src: MH1-SYM 0x0028CE50
u8 hit_sphr_sphr(f32 *a, f32 *b, f32 ra, f32 rb) {
    f32 r = ra + rb;
    f32 dx = a[0] - b[0];
    f32 dy = a[1] - b[1];
    f32 dz = a[2] - b[2];

    if (dx * dx + dy * dy + dz * dz <= r * r) {
        return 1;
    }
    return 0;
}

/* Whether a sphere at p of radius r touches capsule c; if so out is where p is pushed out to
   (c's radius from its axis, or from the end it is past). */
#ifdef NON_MATCHING   /* register allocation (radius and distance swap f20/f21) */
s32 Coll_SphereCapsule(f32 *p, CapsuleInfo *c, f32 *out, f32 r) {
    f32 dist;
    f32 n[3];
    f32 t[3];
    f32 u[3];
    f32 w[3];
    f32 q[3];
    f32 e[3];
    u8 hit;
    f32 rr;

    hit = hit_sphr_sphr(p, c->mid, r, c->bound);
    if (!hit) {
        return 0;
    }
    flvecCopy(n, c->dir);
    t[0] = c->p0[0] - p[0];
    t[1] = c->p0[1] - p[1];
    t[2] = c->p0[2] - p[2];
    flvecOuterProduct(u, n, t);
    flvecOuterProduct(w, n, u);
    flvecNormalize(w);
    dist = flvecInnerProduct(w, t);
    rr = r + c->r;
    if (!(flAbs(dist) <= rr)) {
        return 0;
    }
    u[0] = dist * w[0];
    u[1] = dist * w[1];
    u[2] = dist * w[2];
    q[0] = p[0] + u[0];
    q[1] = p[1] + u[1];
    q[2] = p[2] + u[2];
    t[0] = q[0] - c->p0[0];
    t[1] = q[1] - c->p0[1];
    t[2] = q[2] - c->p0[2];
    if (flvecInnerProduct(t, n) < 0.0f) {
        if (!(flvecCalcDistance(c->p0, p) <= rr)) {
            return 0;
        }
        t[0] = p[0] - c->p0[0];
        t[1] = p[1] - c->p0[1];
        t[2] = p[2] - c->p0[2];
        flvecNormalize(t);
        t[0] *= c->r;
        t[1] *= c->r;
        t[2] *= c->r;
        out[0] = c->p0[0] + t[0];
        out[1] = c->p0[1] + t[1];
        out[2] = c->p0[2] + t[2];
        return 1;
    }
    t[0] = q[0] - c->p1[0];
    t[1] = q[1] - c->p1[1];
    t[2] = q[2] - c->p1[2];
    n[0] = -n[0];
    n[1] = -n[1];
    n[2] = -n[2];
    if (flvecInnerProduct(t, n) < 0.0f) {
        if (!(flvecCalcDistance(c->p1, p) <= rr)) {
            return 0;
        }
        t[0] = p[0] - c->p1[0];
        t[1] = p[1] - c->p1[1];
        t[2] = p[2] - c->p1[2];
        flvecNormalize(t);
        t[0] *= c->r;
        t[1] *= c->r;
        t[2] *= c->r;
        out[0] = c->p1[0] + t[0];
        out[1] = c->p1[1] + t[1];
        out[2] = c->p1[2] + t[2];
        return 1;
    }
    if (flAbs(dist) < D_00239E88) {
        /* On the axis: any direction across it will do. */
        flvecCopy(e, q);
        e[0] += 5.0f;
        t[0] = e[0] - c->p1[0];
        t[1] = e[1] - c->p1[1];
        t[2] = e[2] - c->p1[2];
        flvecOuterProduct(u, t, n);
        if (flvecInnerProduct(u, u) < D_00239E88) {
            q[1] += 5.0f;
            t[0] = e[0] - c->p1[0];
            t[1] = e[1] - c->p1[1];
            t[2] = e[2] - c->p1[2];
            flvecOuterProduct(u, t, n);
        }
        flvecOuterProduct(t, u, n);
        flvecNormalize(t);
    } else {
        t[0] = p[0] - q[0];
        t[1] = p[1] - q[1];
        t[2] = p[2] - q[2];
        flvecNormalize(t);
    }
    t[0] *= c->r;
    t[1] *= c->r;
    t[2] *= c->r;
    out[0] = q[0] + t[0];
    out[1] = q[1] + t[1];
    out[2] = q[2] + t[2];
    return 1;
}
#endif

/* Cindy's hanging bones (kind 7 in her first costume): two pairs, each hung from two points on
   bones 0 and 2 toward the matching points on the other one, and kept out of the capsules
   between bones 0-1 and 2-3. */
#ifdef NON_MATCHING   /* register allocation (the original spills bone 2 to the stack) */
void Char_UpdateHangingBones(DrawObjFull *o) {
    f32 d[3];
    f32 v[3];
    FlBone *a[4];
    FlBone *b[4];
    f32 p[4][3];
    Capsule cap;
    CapsuleInfo m0;
    CapsuleInfo m1;
    s32 i;
    s8 *ids;
    s32 j;

    if (o->unkB98 == 7 && o->costume == 0 && o->unkBB4 == 0) {
        ids = D_0023ABE8;
        if (o->unk54D == 1) {
            ids = D_0023ABF0;
        }
        for (i = 0; i < 4; i++) {
            a[i] = ((FlBone **)((Slot1468 *)o->model)->unk820)[ids[i]];
            b[i] = ((FlBone **)((Slot1468 *)o->model)->unk820)[ids[i + 4]];
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                flvecApplyMat33(p[j + i * 2], D_006DB8A0[j], a[i * 2]->world[0]);
                p[j + i * 2][0] += a[i * 2]->world[3][0];
                p[j + i * 2][1] += a[i * 2]->world[3][1];
                p[j + i * 2][2] += a[i * 2]->world[3][2];
            }
        }
        v[0] = 0.0f;
        cap.r = 10.5f;
        v[1] = -100.0f;
        v[2] = 0.0f;
        flvecCopy(cap.p0, a[0]->world[3]);
        flvecCopy(cap.p1, a[1]->world[3]);
        hit_cap_pk(&cap, &m0);
        flvecCopy(cap.p0, a[2]->world[3]);
        flvecCopy(cap.p1, a[3]->world[3]);
        hit_cap_pk(&cap, &m1);
        for (i = 0; i < 2; i++) {
            d[0] = p[i + 2][0] - p[i][0];
            d[1] = p[i + 2][1] - p[i][1];
            d[2] = p[i + 2][2] - p[i][2];
            flvecNormalize(d);
            v[0] = D_00239E98 * d[0];
            v[1] = D_00239E98 * d[1];
            v[2] = D_00239E98 * d[2];
            flmatCopy(b[i]->world[0], a[0]->world[0]);
            b[i]->world[3][0] = v[0] + p[i][0];
            b[i]->world[3][1] = v[1] + p[i][1];
            b[i]->world[3][2] = v[2] + p[i][2];
            if (Coll_SphereCapsule(b[i]->world[3], &m0, v, 1.0f)) {
                b[i]->world[3][0] = v[0];
                b[i]->world[3][1] = v[1];
                b[i]->world[3][2] = v[2];
            }
            v[0] = D_00239E9C * d[0];
            v[1] = D_00239E9C * d[1];
            v[2] = D_00239E9C * d[2];
            flmatCopy(b[i + 2]->world[0], a[2]->world[0]);
            b[i + 2]->world[3][0] = v[0] + p[i + 2][0];
            b[i + 2]->world[3][1] = v[1] + p[i + 2][1];
            b[i + 2]->world[3][2] = v[2] + p[i + 2][2];
            if (Coll_SphereCapsule(b[i + 2]->world[3], &m1, v, 1.0f)) {
                b[i + 2]->world[3][0] = v[0];
                b[i + 2]->world[3][1] = v[1];
                b[i + 2]->world[3][2] = v[2];
            }
        }
    }
}
#endif

/* Sets up the character's face for its expression table (as Char_LinkFace, with the other
   links; online players by 0xFAC, the zombie forms by 0x54D). */
#ifdef NON_MATCHING   /* the early returns' branch layout */
void Char_UpdateFace(DrawObjFull *o) {
    u8 n;
    u8 k;

    if (o->active != 0 && o->visible != 0 && !(o->unk54A & 0x40)) {
        if (D_0023BB98 == 1 && D_0048BF88[0] == 0) {
            k = 0;
            switch (o->unkFAC) {
            case 0:
            case 1:
            case 3:
                k = 0;
                break;
            case 4:
                break;
            default:
                k = 0xFF;
                break;
            }
        } else {
            k = o->type;
        }
        switch (k) {
        default:
            return;
        case 1:
            if (o->unk54D == 1) {
                n = D_006DB5E0[o->unkBB4];
            } else {
                n = D_006DB500[o->unkBB4];
            }
            if (n == 0xFF) {
                return;
            }
            break;
        case 0:
            k = 1;
            if (o->unkBB4 == 0) {
                k = (o->unk54D == 1) ? 3 : 0;
            }
            switch (k) {
            case 0:
                Char_UpdateHangingBones(o);
                n = D_0023ABA0[o->unkB98];
                if (n == 0xFF || o->costume != 0) {
                    return;
                }
                break;
            case 1:
                n = D_006DB500[o->unkB98];
                if (n == 0xFF) {
                    return;
                }
                break;
            case 3:
                Char_UpdateHangingBones(o);
                n = D_0023ABA8[o->unkB98];
                if (n == 0xFF) {
                    return;
                }
                break;
            case 4:
                n = D_006DB5E0[o->unkB98];
                if (n == 0xFF) {
                    return;
                }
                break;
            }
            break;
        }
        Face_UpdateEyes(o, n);
        Face_LinkBones((u8 *)o->model + 0x820, D_006DB890[n], n);
    }
}
#endif

/* The floor switches (zones of kind 0x85 whose switch is armed) a character steps on. */
void Zone_CheckFloorSwitches(DrawObjFull *o) {
    s32 hit;
    s32 xz[2];
    f32 y;
    f32 top;
    Zone *z;

    if (D_0023BD88 == 0x80) {
        return;
    }
    z = D_0023BD90;
    xz[0] = o->unk38[0];
    xz[1] = o->unk38[2];
    while (z != NULL) {
        if (z->kind == 0x85) {
            if (D_00470090[VER(0x4731, 0x4F41) + z->u.def[0x10] * 0x60] == 2 && func_00340940(z, xz, 4) == 1) {
                top = z->top;
                y = o->unk38[1];
                hit = 0;
                if (!(top <= y)) {
                    if (top <= y + 200.0f) {
                        hit = 1;
                    }
                } else if (top < y) {
                    if (!(z->bottom < y)) {
                        hit = 1;
                    }
                } else {
                    hit = 1;
                }
                if (hit) {
                    z->who = o;
                    dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(z);
                }
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
}

/* Whether p stands in zone z: inside its outline (func_00340940) and between its bottom and up to
   200 below its top. */
s32 Zone_Contains(Zone *z, f32 *p) {
    s32 xz[2];
    f32 y;
    f32 top;
    s32 hit;

    xz[0] = p[0];
    xz[1] = p[2];
    if (!func_00340940(z, xz, 4)) {
        return 0;
    }
    top = z->top;
    y = p[1];
    hit = 0;
    if (!(top <= y)) {
        if (top <= y + 200.0f) {
            hit = 1;
        }
    } else if (top < y) {
        if (!(z->bottom < y)) {
            hit = 1;
        }
    } else {
        hit = 1;
    }
    return hit;
}

/* (Item zones, kind 0x81) whether o sets the zone off: anyone but a player does; a player
   when RoomObj_IsAtPushSide says so for the zone's item. */
s32 Zone_ItemAllows(Zone *z, DrawObjFull *o) {
    if (o->type != 0) {
        return 1;
    }
    return RoomObj_IsAtPushSide(o, ((ItemObj *)z->u.def)->index) != 0;
}

/* Sets off the trigger zone (the lowest unk32 of those it is in, within 200 below to its
   bottom) that who of the given kind (0 player, 2 ...) at pos sets off; r is the reach for
   the round ones (0x80, 0x81). */
#ifdef NON_MATCHING   /* close: s-register choices; one store through a pointer */
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 kind) {
    u8 k = kind;
    s32 xz[2];
    s32 oxz[2];
    Zone *best = NULL;
    Zone *z = D_0023BD90;
    u8 *slot = &o->unkC82;
    f32 *ox = &o->unk38[0];
    f32 *oz = &o->unk38[2];
    s32 hit;
    f32 top;
    f32 y;

    xz[0] = pos[0];
    xz[1] = pos[2];
    while (z != NULL) {
        if (!z->on) {
            z = z->next;
            continue;
        }
        if (z->unk3D) {
            z = z->next;
            continue;
        }
        switch (z->unk31) {
        case 4:
            if (k == 0 || k == 2 || k == 5 || k == 6 || k == 4) {
                break;
            }
            z = z->next;
            continue;
        case 2:
            if (z->unk31 != k) {
                z = z->next;
                continue;
            }
            if (z->unk48 != D_003967D0[*slot].unk6) {
                z = z->next;
                continue;
            }
            break;
        case 6:
            if (k == 2 || k == 6) {
                if (D_003967D0[*slot].unk6 >= 0x19E && D_003967D0[*slot].unk6 < 0x1A2) {
                    break;
                }
            }
            z = z->next;
            continue;
        default:
            if (z->unk31 != k) {
                z = z->next;
                continue;
            }
            break;
        }
        switch (z->kind) {
        case 2:
            if (FIELD(z, s32, 0x58) != 2 && D_00470090[0x4731 + z->u.id * 0x60] != 0) {
                z = z->next;
                continue;
            }
            if (!func_00340940(z, xz, 4)) {
                z = z->next;
                continue;
            }
            break;
        case 1:
            if (!admit_collision_proxy_by_actor_class_policy_and_local_identity_candidate(z, o)) {
                z = z->next;
                continue;
            }
            if (!func_00340940(z, xz, 4)) {
                z = z->next;
                continue;
            }
            break;
        case 0x80:
            if (!func_00340DB0(z, xz, 4, r)) {
                z = z->next;
                continue;
            }
            break;
        case 0x81:
            if (!Zone_ItemAllows(z, o)) {
                z = z->next;
                continue;
            }
            if (!func_00340DB0(z, xz, 4, r)) {
                z = z->next;
                continue;
            }
            break;
        case 0x85:
            oxz[0] = *ox;
            oxz[1] = *oz;
            if (!func_00340940(z, oxz, 4)) {
                z = z->next;
                continue;
            }
            break;
        default:
            if (!func_00340940(z, xz, 4)) {
                z = z->next;
                continue;
            }
            break;
        }
        top = z->top;
        y = pos[1];
        hit = 0;
        if (!(top <= y)) {
            if (top <= y + 200.0f) {
                hit = 1;
            }
        } else if (top < y) {
            if (!(z->bottom < y)) {
                hit = 1;
            }
        } else {
            hit = 1;
        }
        if (hit) {
            if (best != NULL) {
                if (z->unk32 < best->unk32) {
                    best = z;
                }
            } else {
                best = z;
            }
        }
        z = z->next;
    }
    if (best != NULL) {
        best->who = o;
        best->unk3E = kind;
        dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(best);
    }
}
#endif

#pragma push

#pragma optimization_level 4

/* Moves o's collision sphere (0x1AC: its offset and radius) with it, from where it was (its
   last position plus the offset then, 0x1CC) to where it is, and pushes o out of the walls it
   meets (0x16C bit 0, with what query_swept_sphere_grid_and_collect_contacts_candidate found at 0x154 and 0x160). */
void Char_MoveCollSphere(DrawObjFull *o) {
    f32 *sph = o->unk1AC;
    f32 from[4];
    f32 to[4];
    f32 n[4];
    f32 push[4];
    f32 q[4];
    f32 off[4];
    s32 thing;

    o->unkF4[0x78] &= ~1;
    from[0] = o->unk44[0] + o->unk1CC[0];
    from[1] = o->unk44[1] + o->unk1CC[1];
    from[2] = o->unk44[2] + o->unk1CC[2];
    flvecApplyMat33(off, sph, (f32 *)((u8 *)o + 0x50));
    to[0] = o->unk38[0] + off[0];
    to[1] = o->unk38[1] + off[1];
    to[2] = o->unk38[2] + off[2];
    *(MoveVec *)o->unk1CC = *(MoveVec *)off;
    if (o->unk54A & 1) {
        return;
    }
    thing = 0;
    if (o->type == 2) {
        thing = 1;
    }
    if (query_swept_sphere_grid_and_collect_contacts_candidate(sph[3], from, to, n, push, q, o->unk190, FIELD(o, u32, 0x194), thing)) {
        to[0] += push[0];
        to[2] += push[2];
        o->unk38[0] = to[0] - off[0];
        o->unk38[2] = to[2] - off[2];
        FIELD(o, f32, 0x154) = n[0];
        FIELD(o, f32, 0x158) = n[1];
        FIELD(o, f32, 0x15C) = n[2];
        FIELD(o, f32, 0x160) = q[0];
        FIELD(o, f32, 0x164) = q[1];
        FIELD(o, f32, 0x168) = q[2];
        o->unkF4[0x78] |= 1;
    }
}

#pragma pop

/* A character's move for the frame (ours, or anyone's with D_0048BF88): the step itself
   (Char_MoveCollSphere, noting how far it went in 0xCF4), the floor it ends on (its height, kept
   halfway on stairs unless 0xBA4 has 0x80) and the walls (constrain_xz_movement_by_room_grid_footprint_and_bounded_slide_candidate). */
void Char_StepMove(DrawObjFull *o) {
    MoveVec v;
    FlBone **b;
    f32 y;
    f32 d;
    f32 d2;
    f32 y2;

    if (o->active == 0) {
        return;
    }
    if (D_0048BF88[0] == 0 && o->unk1E2 != D_00306590.unk1C) {
        return;
    }
    if (!(o->unk54A & 1)) {
        *(MoveVec *)o->unkCF4 = *(MoveVec *)o->unk38;
        if (o->unkBA0 & 0x80) {
            o->unk190 = 0x41FFFF;
        }
        Char_MoveCollSphere(o);
        o->unkCF4[0] = o->unk38[0] - o->unkCF4[0];
        o->unkCF4[1] = o->unk38[1] - o->unkCF4[1];
        o->unkCF4[2] = o->unk38[2] - o->unkCF4[2];
    } else {
        Char_MoveCollSphere(o);
    }
    if (!(o->unk54A & 2)) {
        if (o->unk54F != 0x14) {
            switch (o->unk174) {
            case 1:
                break;
            case 3:
                y = o->unk38[1];
                d = o->unk184 - 160.0f - y;
                if (o->unkBA4 & 0x80) {
                    o->unk170 = y + d;
                } else {
                    o->unk170 = y + d / 2.0f;
                }
                break;
            case 2:
                y2 = o->unk38[1];
                d2 = o->unk170 - y2;
                if (o->unkBA4 & 0x80) {
                    o->unk170 = y2 + d2;
                } else {
                    o->unk170 = y2 + d2 / 2.0f;
                }
                break;
            }
            if (o->unkD90 == 0 || (o->unk54A & 0x4000)) {
                o->unk38[1] = o->unk170;
            }
            o->unk176 = func_005445D0(o->unk38);
        } else {
            b = (FlBone **)((Slot1468 *)o->model)->unk820;
            query_floor_height_and_return_class_with_local_scratch_candidate(b[2]->world[3], &o->unk175, 0xFF);
            o->unk176 = func_005445D0(b[2]->world[3]);
        }
    }
    switch (o->unk174) {
    case 1:
        break;
    case 2:
        o->unk553 = 0;
        break;
    case 3:
        o->unk553 = 0;
        break;
    }
    if (!(o->unk54A & 1) || ((o->unk54A & 1) && (o->unkBA0 & 0x4000))) {
        if (!(o->unk54A & 2)) {
            constrain_xz_movement_by_room_grid_footprint_and_bounded_slide_candidate(o->unk38, o->unk44, v.v);
            *(MoveVec *)o->unk38 = v;
        }
    }
}

#ifdef NON_MATCHING   /* close: the length's two loads go through the pointers */
void Char_GetStepTo(DrawObjFull *o, f32 *to, f32 *step, u32 frames) {
    f32 d[3];
    f32 *dy;
    f32 *dz;

    if (frames == 0) {
        step[0] = 0.0f;
        step[1] = 0.0f;
        step[2] = 0.0f;
        return;
    }
    dy = &d[1];
    dz = &d[2];
    d[0] = to[0] - o->unk38[0];
    *dy = to[1] - o->unk38[1];
    *dz = to[2] - o->unk38[2];
    if (!(func_00341860(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]) <= 500.0f)) {
        o->unk38[0] = to[0];
        o->unk38[1] = to[1];
        o->unk38[2] = to[2];
        d[0] = 0.0f;
        *dy = 0.0f;
        *dz = 0.0f;
    }
    d[0] /= (f32)frames;
    *dy /= (f32)frames;
    *dz /= (f32)frames;
    *(Vec3 *)step = *(Vec3 *)d;
}
#endif

/* An s16 read into a local: the call loads it before its other arguments (as the original does). */
static inline s32 S16Val(s16 v) {
    return v;
}

/* The turn per frame from o's heading to to over frames frames. */
void Char_GetTurnStepTo(DrawObjFull *o, s16 *to, s16 *step, u32 frames) {
    if (frames == 0) {
        *step = 0;
        return;
    }
    *step = func_00346F20(o->unk92, S16Val(*to), frames);
}

/* Sets up o's push (0xD74 and 0xD8C over 0xD90 frames). */
void Char_SetUpPush(DrawObjFull *o) {
    Char_GetStepTo(o, o->unkD74, o->unkD80, o->unkD90);
    Char_GetTurnStepTo(o, &o->unkD8C, &o->unkD8E, o->unkD90);
}

/* The character's world matrix (at 0x50) from its angles and position, its facing (0xA8), and
   the frame's pushes (0xD8 in its own frame, 0xE4 in the world's) applied. */
void Char_UpdateMatrix(DrawObjFull *o) {
    f32 d[4];
    f32 z[4];
    f32 r[16];
    f32 *m = (f32 *)((u8 *)o + 0x50);

    flmatInit(m);
    flmatInit(r);
    func_00340310(0, o->unk92, 0, (Mat44 *)r);
    z[2] = 1.0f;
    z[0] = 0.0f;
    z[1] = 0.0f;
    flvecApplyMat33((f32 *)&o->unkA8, z, r);
    func_00340210(o->unk90, o->unk92, o->unk94, m);
    flvecApplyMat33(d, o->unkD8, m);
    o->unk38[0] += d[0] + o->unkE4[0];
    o->unk38[1] += d[1] + o->unkE4[1];
    o->unk38[2] += d[2] + o->unkE4[2];
    o->unkD8[2] = 0.0f;
    o->unkD8[1] = 0.0f;
    o->unkD8[0] = 0.0f;
    o->unkE4[2] = 0.0f;
    o->unkE4[1] = 0.0f;
    o->unkE4[0] = 0.0f;
    Char_TiltToGround(o);
    m[12] = o->unk38[0];
    m[13] = o->unk38[1];
    m[14] = o->unk38[2];
}

/* o is put down (status 0x18) with action 1 step 0x60 (sub-step step); one that is out (0x800) or
   held (0x143 bit 8) instead goes to action 4 (status 0x40000800, motion 0xA0). */
void select_terminal_or_recovery_action_from_ba0_and_actor143_flags_candidate(DrawObjFull *o, s32 step) {
    if ((o->unkBA0 & 0x800) || (FIELD(o, u8, 0x143) & 8)) {
        o->unkBA0 |= 0x40000800;
        Char_DropHeldItems(o, 0);
        o->unk54F = 0xA0;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = step;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        Char_DropHeldItems(o, 0);
    } else {
        o->unkBA0 &= ~0xA8;
        o->unkBA0 |= 0x18;
        o->act[0] = 1;
        o->act[1] = 0x60;
        o->act[2] = step;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
    }
}

/* Bleeding (0xBA0 & 1: 1 damage every 20 frames) and poison (& 2: 5 every 60, for a random
   40-150 seconds, then it wears off), while above 1 health; 0x18 cleared while alive. Counts
   are halved at 30 fps (Options.unkC). */
void Char_UpdateBleedPoison(DrawObjFull *o) {
    u16 bleed = D_00306590.unkC ? 10 : 20;
    u16 hurt = D_00306590.unkC ? 30 : 60;
    s32 lo = D_00306590.unkC ? 1200 : 2400;
    s32 hi = D_00306590.unkC ? 4500 : 9000;
    u16 last = (D_00306590.unkC ? 1200 : 2400) + (u16)((func_001ADEF0(1) & 0xFFFF) % (u16)(hi - lo));

    if (D_0048BF88[0] != 0) {
        return;
    }
    if (o->unkBA0 & 0x400000) {
        return;
    }
    if ((o->unkBA0 & 0x18) && o->unk544 != 0) {
        o->unkBA0 &= ~0x18;
    }
    if ((o->unkBA0 & 1) && o->unk544 > 1) {
        if (D_0048BF92[0] % 4 == 0 && D_0048BF93[0] == 0) {
            request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 6);
        }
        if (o->unkC60 > bleed) {
            o->unkC60 = bleed;
        }
        if (o->unkC60 != 0) {
            if (--o->unkC60 == 0) {
                gate_actor_health_adjustment_and_refresh_remote_class_candidate(o, 1, 0);
            }
        } else {
            o->unkC60 = bleed;
        }
    }
    if (o->unkBA0 & 2) {
        if (o->unkC5A > last) {
            o->unkC5A = last;
        }
        if (o->unkC5A == 0) {
            return;
        }
        if (o->unk544 > 1) {
            if (o->unkC58 > hurt) {
                o->unkC58 = hurt;
            }
            if (o->unkC58 != 0) {
                if (--o->unkC58 == 0 && admit_owner_periodic_effect_for_flagged_motion_states_except_substate34(o)) {
                    gate_actor_health_adjustment_and_refresh_remote_class_candidate(o, 5, 0);
                    if (o->unk544 == 0) {
                        o->unk544 = 1;
                    }
                    request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 6);
                }
            } else {
                o->unkC58 = hurt;
            }
        }
        if (--o->unkC5A == 0 || o->unk544 < 2) {
            o->unkC5A = 0;
            o->unkC58 = 0;
            Char_Recover(o, 3);
        }
    }
}

/* Our player's virus (0xBAC) for this frame: it grows by the character's rate once a second
   (every frame, faster, while 0x10 or the character's grapple holds it), less what the three
   anti-virus timers (0xBB6-0xBBA, set by 0xBA4 8, 0x10, 0x20) hold back. At 100% it turns:
   1 when it did. */
/* match: opt_lifetimes off (the add amount stays in a saved register across the calls, as in the original). The declaration order
   gives the original's load order of the constants. */
#pragma push
#pragma opt_lifetimes off
#ifdef VERSION_F2
extern u32 D_00728520[];
extern f32 D_00728480[];
extern u8 D_0048BF93[];
extern u8 D_0048BF7D[];
void func_00633540(DrawObjFull *o, s32 a);
void func_007DC7A0(DrawObjFull *o);
void func_006BC0C0(void);
#endif
s32 Player_UpdateVirus(DrawObjFull *o) {
    f32 cur = (f32)(u32)o->unkBAC;
#ifdef VERSION_F2
    f32 hold1 = 1.0f;
    f32 hold2 = hold1;
    f32 hold3 = hold1;
    f32 add = (f32)D_00728520[o->unkB98];
    u8 step = 60;
#else
    f32 hold1 = 100.0f;
#endif
    f32 rate = 0.0f;
#ifndef VERSION_F2
    f32 hold2 = hold1;
    u32 add = D_006E6C90[o->unkB98];
    u8 step = 60;
    f32 hold3 = hold1;
#endif
    f32 t;
    u32 max;
#ifdef VERSION_F2
    u32 nv;
#endif

#ifdef VERSION_F2
    if (return_disabled_resident_feature_query_zero_candidate(8) != 0) {
        return 0;
    }
#endif
    if (D_0048BF88[0] != 0) {
        return 0;
    }
    if (o->type != 0) {
        return 0;
    }
    if (o->kind != D_0048BF7D[0]) {
        return 0;
    }
#ifdef VERSION_F2
    if (o->unkBA0 & 0x10000000) {
#else
    if (o->unkBA0 & 0x400000) {
#endif
        return 0;
    }
#ifdef VERSION_F2
    if (o->unkBA0 & 4) {
        if (D_00306590.unk1A == 10) {
            if (o->unkBA0 & 8) {
                rate = 90.0f;
            } else if (o->unkB98 == 2 && o->unk54F == 0x41 && o->act[2] >= 3) {
                rate = 12.0f;
            } else {
                rate = 2.0f;
            }
        } else {
            if (o->unkBA0 & 8) {
                rate = 120.0f;
            } else if (o->unkB98 == 2 && o->unk54F == 0x41 && o->act[2] >= 3) {
                rate = 20.0f;
            } else {
                rate = 60.0f;
            }
        }
    } else {
        if (o->unkBA0 & 8) {
#else
    if (o->unkBA0 & 0x10) {
#endif
        rate = 60.0f;
    }
    if (o->unkB98 == 2 && o->unk54F == 0x41 && o->act[2] >= 3) {
        rate = 10.0f;
    }
#ifdef VERSION_F2
    }
    if (o->unk54F == 0x46) {
        rate = 30.0f;
    }
#endif
    if (o->unkBB4 != 0) {
#ifdef VERSION_F2
        add *= D_00728480[o->unkBBE & 7];
    }
    if (Char_FindItemSlot(o, 0x1A4) != 0) {
        add *= 0.75f;
#else
        rate *= D_006E6BF0[o->unkBBE & 7];
#endif
    }
    if (rate != 0.0f) {
#ifdef VERSION_F2
        if (return_disabled_resident_feature_query_zero_candidate(0xAD) == 0) {
#endif
        if (is_locally_controlled_actor_candidate(o) == 1) {
#ifdef VERSION_F2
                func_006BC0C0();
#else
            start_or_extend_actor_stat_notification_candidate();
#endif
        }
#ifdef VERSION_F2
        }
        add = add * rate / (f32)(D_00306590.unkC ? 30 : 60);
#else
        add = (f32)add * rate / (f32)(D_00306590.unkC ? 30 : 60);
#endif
        step = 2;
    } else if (D_0048BF93[0] != 0) {
        return 0;
    }
    if (o->unkBA0 & 0x1E0) {
        o->unkBB6 = 0;
        o->unkBB8 = 0;
        o->unkBBA = 0;
        return 0;
    }
#ifdef VERSION_F2
    if (o->unkBA0 & 0x10) {
#else
    if (o->unkBA0 & 0x400) {
#endif
        o->unkBB6 = 0;
        o->unkBB8 = 0;
        o->unkBBA = 0;
    }
    if (o->unkBA4 & 0x80000) {
        o->unkBA4 &= ~0x80000;
        return 0;
    }
    if (o->unkBA4 & 8) {
        o->unkBA4 &= ~8;
        o->unkBB6 = 5400;
    }
    if (o->unkBB6 != 0) {
        t = (f32)o->unkBB6 - (f32)step;
        hold1 = 0.0f;
        if (t <= hold1) {
            t = hold1;
        }
        o->unkBB6 = t;
    }
#ifdef VERSION_F2
    add *= hold1;
#else
    add = (f32)add * (hold1 / 100.0f);
#endif
    if (o->unkBA4 & 0x10) {
        o->unkBA4 &= ~0x10;
        o->unkBB8 = 10800;
    }
    if (o->unkBB8 != 0) {
        t = (f32)o->unkBB8 - (f32)step;
        hold2 = 0.0f;
        if (t <= hold2) {
            t = hold2;
        }
        o->unkBB8 = t;
    }
#ifdef VERSION_F2
    add *= hold2;
#else
    add = (f32)add * (hold2 / 100.0f);
#endif
    if (o->unkBA4 & 0x20) {
        o->unkBA4 &= ~0x20;
        o->unkBBA = 1800;
    }
    if (o->unkBBA != 0) {
        t = (f32)o->unkBBA - (f32)step;
        hold3 = 0.0f;
        if (t <= hold3) {
            t = hold3;
        }
        o->unkBBA = t;
    }
#ifdef VERSION_F2
    add *= hold3;
    cur += add;
#else
    add = (f32)add * (hold3 / 100.0f);
    cur += (f32)add;
#endif
    max = D_006E6C70[o->unkB98];
    if (!(100.0f * (cur / (f32)max) < D_00239DC8)) {
        cur = (f32)max;
    }
    if (!(cur < (f32)max)) {
        if (is_locally_controlled_actor_candidate(o) == 1 && !QuestNet_IsRunning()) {
            clear_gameplay_ui_owner_gate_and_close_candidate();
        }
        set_actor_flag400_and_reset_motion_candidate(o);
        o->unkBAC = D_006E6C70[o->unkB98];
        if (!(o->unkBA4 & 0x100)) {
            return 0;
        }
        o->unk544 = 0;
        if (is_locally_controlled_actor_candidate(o) == 1 && !(o->unkBA4 & 0x10000000)) {
            o->unkBA4 |= 0x10000000;
            func_0034B7D0(0x24, 0, 0);
        }
#ifdef VERSION_F2
        if (o->unkBA0 & 8) {
            o->unkBA0 &= ~8;
#else
        if (o->unkBA0 & 0x18) {
            o->unkBA0 &= ~0x18;
#endif
            switch (o->type) {
            case 0:
                if (o->isNpc && o->unk1E2 != D_00306590.unk1C) {
#ifdef VERSION_F2
                    o->unkBA0 |= 0xC0;
#else
                    o->unkBA0 |= 0x60;
#endif
                    Char_DropHeldItems(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 1;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
#ifdef VERSION_F2
                    func_007DC7A0(o);
#else
                    relocate_single_actor_to_admitted_plain_node_candidate(o);
#endif
                } else {
#ifdef VERSION_F2
                    o->unkBA0 |= 0x40;
#else
                    o->unkBA0 |= 0x20;
#endif
                    if (is_idle() == 1) {
#ifdef VERSION_F2
                        o->unkBA0 |= 0x10000;
#else
                        o->unkBA0 |= 0x40000000;
#endif
                    }
                    Char_DropHeldItems(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                }
                break;
            case 1:
#ifdef VERSION_F2
                o->unkBA0 |= 0x80;
#else
                o->unkBA0 |= 0x40;
#endif
                Char_DropHeldItems(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                break;
            }
        } else {
#ifdef VERSION_F2
            func_00633540(o, 2);
#else
            actor_recovery_or_action_four_transition_candidate(o, 2);
#endif
            if (o->type == 0 && o->isNpc && o->unk1E2 != D_00306590.unk1C) {
#ifdef VERSION_F2
                func_007DC7A0(o);
#else
                relocate_single_actor_to_admitted_plain_node_candidate(o);
#endif
            }
        }
        return 1;
    }
#ifdef VERSION_F2
    nv = cur;
    notify_progression_gauge_threshold_crossings_candidate(o, o->unkBAC, nv);
    o->unkBAC = nv;
#else
    add = cur;
    notify_progression_gauge_threshold_crossings_candidate(o, o->unkBAC, add);
    o->unkBAC = add;
#endif
    return 0;
}
#pragma pop

/* Character o is hit by kind: our own player (or, online, a character we run) takes damage from
   the kind's sets, picked at random by difficulty, and staggers by its chance (in %). */
void Char_TakeHitByKind(DrawObjFull *o, u8 kind) {
    u16 dmg;
    u16 dmg2;
    f32 chance;

    switch (o->type) {
    case 0:
        if (o->kind != D_0048BF60.unk1D) {
            return;
        }
        if (is_locally_controlled_actor_candidate(o) == 1) {
            request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 3);
            start_or_extend_actor_stat_notification_candidate();
        }
        break;
    case 1:
        if (is_session_submode_1_or_2() == 1 && !test_first_room_owner_by_session_mode_candidate(D_0048BF60.unk1D)) {
            return;
        }
        break;
    }
    if (o->unkBA0 & 0x400000) {
        return;
    }
    dmg = D_006F9BE0[D_006FB3E0[kind][0]][D_0048C01A[0] & 3][func_001ADEF0(1) & 7];
    dmg2 = D_006FA7E0[D_006FB3E0[kind][1]][D_0048C01A[0] & 3][func_001ADEF0(1) & 7];
    chance = D_006FB3E0[kind][2];
    if (gate_actor_health_adjustment_and_refresh_remote_class_candidate(o, dmg, 0)) {
        o->unk544 = 1;
    }
    adjust_actor_bac_progression_gauge_with_authority_modifier_and_cap_event_gates(o, dmg2, 0);
    if ((f32)(func_001ADEF0(1) % 100) < chance) {
        set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(o, 2);
    }
}

/* Damage factor of o's hit with item: 2 on a critical (the weapon's chance plus o's unkBB0, sure
   with status 0x800), else 1. */
f32 Char_GetCritFactor(DrawObjFull *o, u8 *item) {
    f32 c;

    if (item[0xD] >= 100) {
        c = 0.0f;
    } else {
        c = D_006E5948[item[0xD]].crit;
    }
    if (c == 0.0f) {
        return 1.0f;
    }
    c += o->unkBB0;
    if (!(c < 100.0f)) {
        c = 100.0f;
    }
    if (c < 0.0f) {
        c = 0.0f;
    }
    if (!(o->unkBA4 & 0x800)) {
        if (!((f32)((u16)func_001ADEF0(1) % 100) < c)) {
            return 1.0f;
        }
    }
    if (is_locally_controlled_actor_candidate(o) == 1) {
        request_port_zero_vibration_pattern_with_saved_option_gate_candidate(8);
    }
    return 2.0f;
}

/* o is knocked down: facing the hit (from model point 0x874) or not picks the motion; already
   hurt (unk544) or out (status 0x80) it goes to action 3 step 0x11 / 0x10 instead. */
void Char_KnockDown(DrawObjFull *o) {
    s32 front = (u16)((s16)func_00346C50(o->unk38, (f32 *)(FIELD(FIELD(o, u8 *, 0x34), u8 *, 0x874) + 0x30)) -
                      o->unk92 + 0x4000) < 0x8000;

    if (o->unk544 == 0 && !(o->unkBA0 & 0x80)) {
        if (o->type == 1) {
            Char_DropHeldItems(o, 0);
            o->unk54F = 0xA0;
            o->act[0] = 4;
            o->act[1] = 0;
            o->act[2] = 10;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            select_terminal_or_recovery_action_from_ba0_and_actor143_flags_candidate(o, 10);
        }
        switch (o->unk520) {
        case 0x1043:
            tick_actor_animation_tracks_candidate(o, 1.0f);
            break;
        case 0x1044:
            tick_actor_animation_tracks_candidate(o, 1.0f);
            break;
        default:
            or_primary_animation_track_flags_82(o);
            if (front) {
                Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
            } else {
                Char_StartMotion(o, 0x1044, 0.0f, 10.0f);
            }
            break;
        }
    } else {
        o->act[0] = 3;
        o->act[1] = front ? 0x11 : 0x10;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
    }
    serialize_actor_state_message_candidate(o, 1);
}

/* tick_room29_type3717_inventory_quantities_and_transform_at_zero_candidate for o, unless it's ours and the map's request is on, or in motion 0x15. */
void actor_auxiliary_tick_unless_ui_or_state15(DrawObjFull *o) {
    if ((is_locally_controlled_actor_candidate(o) != 1 || !func_006AC490()) && o->unk54F != 0x15) {
        tick_room29_type3717_inventory_quantities_and_transform_at_zero_candidate(o);
    }
}

/* Infected for good (0xBA4 & 0x1000): no virus gauge, and once dying (0xBA0 & 0x18) it turns
   after 3 (6 at 60 fps) minutes. */
void Player_UpdateDyingInfection(DrawObjFull *o) {
    if ((o->unkBA4 & 0x1000) && o->act[0] != 4) {
        o->unkBAC = 0;
        if (o->unkBA0 & VER(0x18, 0x8)) {
            if (o->unkC62 != 0) {
                if (--o->unkC62 == 0) {
                    o->unkBA0 |= VER(0x40000000, 0x10000);
                    Char_DropHeldItems(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                }
            } else {
                o->unkC62 = D_00306590.unkC ? 10800 : 21600;
            }
        }
    }
}

/* Whether o (character 2) is in motion 0x41. */
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o) {
    if (o->unkB98 != 2) {
        return 0;
    }
    return o->unk54F == 0x41;
}

/* o starts to use item (motion 0x17, action 1/0x2F) unless it's gone or o can't now. */
s32 Char_StartUseItem(DrawObjFull *o, u8 item) {
    if (D_003967D0[item].active == 0) {
        return 1;
    }
    if (test_actor_flags_and_mode_specific_resource_action_blocking_candidate(o, 1) != 0) {
        return 1;
    }
    o->unkC7F = item;
    o->unk54F = 0x17;
    o->act[0] = 1;
    o->act[1] = 0x2F;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    return 0;
}

#pragma push

#pragma optimization_level 4

/* o starts to pick up item (motion 9, action 1/0x16) at the height it lies (or 2: carried by
   someone); 1 if it can't. */
s32 Char_StartPickUp(DrawObjFull *o, u8 item) {
    u32 i;
    f32 h;

    if (D_003967D0[item].active == 0) {
        return 1;
    }
    if (test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(o, item) != 0) {
        return 1;
    }
    o->unk54F = 9;
    o->act[0] = 1;
    o->act[1] = 0x16;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    o->unkC7A = item;
    if ((u16)D_003967D0[item].owner != 0) {
        o->unkC79 = 2;
    } else {
        h = D_003967D0[item].pos[1] +
            (f32)((D_006EF080[(s8)D_003967D0[item].unk2C].bottom + D_006EF080[(s8)D_003967D0[item].unk2C].top) / 2) -
            o->unk38[1];
        for (i = 0; i < 4; i++) {
            if (h < D_006E76E0[i]) {
                break;
            }
        }
        o->unkC79 = i;
    }
    return 0;
}

#pragma pop

/* (Offline) a player not in our scenario: kept still. */
void tick_actor_persistent_response_gauge_auxiliary_and_terminal_flags_candidate(DrawObjFull *o) {
    o->unkBA4 |= 0x100;
    Char_UpdateBleedPoison(o);
    Player_UpdateVirus(o);
    actor_auxiliary_tick_unless_ui_or_state15(o);
    Player_UpdateDyingInfection(o);
    Player_StepHeldStill(o);
}

/* The item in hand's per-frame work (bit 31 of unkBA0 asked for it). */
void Char_UpdateHeldItem(DrawObjFull *o) {
    u8 item = o->unkC7C;

    o->unkBA0 &= 0x7FFFFFFF;
    if (item == 0) {
        return;
    }
    if (o->type == 0 && o->kind == D_0048BF60.unk1D) {
        if (apply_resource_quantity_policy_refresh_depletion_and_mark_local_use_candidate(o, item) != 0) {
            func_0062CF10(o, item);
        }
    } else {
        if (o->type == 1) {
            switch (test_owned_resource_use_by_template_flag_priority_candidate(item, o)) {
            case 0:
                request_resource_qualified_actor_sound_or_class_one_event_remap_candidate(o, 1);
                return;
            case 1:
                if (apply_resource_quantity_policy_refresh_depletion_and_mark_local_use_candidate(o, item) == 0) {
                    return;
                }
                break;
            }
        }
        func_0062CF10(o, item);
    }
}

/* Queues request (a, b) for o. */
void append_work_pointer_and_halfword_tags_to_bounded32_queue_candidate(DrawObjFull *o, s32 a, s32 b) {
    if (D_0023BD94 < 32) {
        D_00386650[D_0023BD94].o = o;
        D_00386650[D_0023BD94].b = b;
        D_00386650[D_0023BD94].a = a;
        D_0023BD94++;
    }
}

/* Starts o's colour fade (status 0x8000): alpha a over b frames, as 0xFFFFFF | a << 24 and the
   step (a / b) << 24. */
void Char_StartColorFade(DrawObjFull *o, s32 a, s32 b) {
    u8 k = a;

    o->unkBA4 |= 0x8000;
    o->unkCE8 = (k << 24) | 0xFFFFFF;
    o->unkCF0 = b;
    o->unkCEC = (k / (u32)o->unkCF0) << 24;
}

/* Tilts o to the ground under it (when 0x548 bit 0 is on; players and NPCs start it when 0xBA0
   bit 3 is set): three floor heights around it give the slope, and the matrix is blended toward
   it by unkB90 (which runs 0-1 by unkB94). Gives up on steps over 80 or slopes too steep. */
#ifdef NON_MATCHING   /* first draft: stack layout and the type branch */
s32 Char_TiltToGround(DrawObjFull *o) {
    f32 m2[16];
    f32 m[16];
    Vec3 up;
    Vec3 n;
    Vec3 a = D_006DEC28;
    Vec3 b = D_006DEC38;
    Vec3 c = D_006DEC48;
    Vec3 pc;
    Vec3 pb;
    Vec3 pa;
    u8 kind;

    if (o->type == 1 || o->type == 0) {
        if ((o->unkBA0 & 8) && !(o->unk548 & 1)) {
            o->unk548 |= 1;
            o->unkB94 = D_00239CD0;
        }
        if (!(o->unk548 & 1)) {
            return 1;
        }
    } else if (!(o->unk548 & 1)) {
        return 1;
    }
    o->unkB90 += o->unkB94;
    if (o->unkB94 > 0.0f) {
        if (o->unkB90 > 1.0f) {
            o->unkB90 = 1.0f;
        }
    } else if (o->unkB90 < 0.0f) {
        o->unkB90 = 0.0f;
    }
    flvecRotY(&a.x, D_00239E18 * (u16)o->unk92 / 65536.0f);
    flvecRotY(&b.x, D_00239E18 * (u16)(o->unk92 - 0x71C) / 65536.0f);
    flvecRotY(&c.x, D_00239E18 * (u16)(o->unk92 + 0x71C) / 65536.0f);
    pa.x = a.x + o->unk38[0];
    pa.y = a.y + o->unk38[1];
    pa.z = a.z + o->unk38[2];
    pb.x = b.x + o->unk38[0];
    pb.y = b.y + o->unk38[1];
    pb.z = b.z + o->unk38[2];
    pc.x = c.x + o->unk38[0];
    pc.y = c.y + o->unk38[1];
    pc.z = c.z + o->unk38[2];
    pa.y = Coll_GetFloorHeight(&pa.x, &kind, 0xFF);
    pb.y = Coll_GetFloorHeight(&pb.x, &kind, 0xFF);
    pc.y = Coll_GetFloorHeight(&pc.x, &kind, 0xFF);
    b.x = pb.x - pa.x;
    b.y = pb.y - pa.y;
    b.z = pb.z - pa.z;
    c.x = pc.x - pa.x;
    c.y = pc.y - pa.y;
    c.z = pc.z - pa.z;
    flvecOuterProduct(&n.x, &b.x, &c.x);
    if (flAbs(pa.y - pc.y) <= 80.0f && flAbs(pa.y - pb.y) <= 80.0f) {
        up = D_006DEC58;
        if (flvecInnerProduct((f32 *)((u8 *)o + 0x178), &up.x) <= func_00340100(0x100)) {
            build_orthonormal_basis_from_yz_inputs_candidate(m, &n.x, (f32 *)&o->unkA8);
            flmatCopy(m2, (f32 *)((u8 *)o + 0x50));
            m[14] = 0.0f;
            m[13] = 0.0f;
            m[12] = 0.0f;
            m2[14] = 0.0f;
            m2[13] = 0.0f;
            m2[12] = 0.0f;
            flmatBlend((f32 *)((u8 *)o + 0x50), m2, m, 1.0f - o->unkB90, o->unkB90);
            return 0;
        }
    }
    o->unk548 &= ~1;
    o->unkB90 = 0.0f;
    return 0;
}
#endif

/* Walking from one kind of floor onto the other: a character in action 1 (and without 0x54A
   bit 1) whose step is in the other floor's table takes the same step from this one's (set 1 on
   kind 3). Stepping onto kind 3 with no such step starts step 0's; when hit (0xBA0 0x88) it goes
   back to where it was instead. */
void remap_actor_substate_after_surface_type_change_candidate(DrawObjFull *o) {
    Vec3 p;
    u8 kind;
    u8 was;
    u8 i;

    if (!(o->unk54A & 2) && o->act[0] == 1) {
        p = *(Vec3 *)o->unk38;
        p.y += 50.0f;
        was = o->unk174;
        Coll_GetFloorHeight(&p.x, &kind, 0xFF);
        switch (was) {
        case 2:
        case 0:
        case 1:
            switch (kind) {
            case 2:
            case 0:
            case 1:
                for (i = 0; i < 16; i++) {
                    if (D_006DD930[1].s[i] == o->act[1]) {
                        break;
                    }
                }
                if (i == 16) {
                    break;
                }
                o->act[0] = 1;
                o->act[1] = D_006DD930[0].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                o->unkCE2 |= 0x20;
                break;
            case 3:
                if (o->unkBA0 & 0x88) {
                    *(Vec3 *)o->unk38 = *(Vec3 *)o->unk44;
                    *(Rot4 *)&o->unk90 = *(Rot4 *)o->unkA0;
                    break;
                }
                for (i = 0; i < 16; i++) {
                    if (o->act[1] == D_006DD930[0].s[i]) {
                        break;
                    }
                }
                if (i == 16) {
                    i = 0;
                }
                o->act[0] = 1;
                o->act[1] = D_006DD930[1].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                o->unkCE2 |= 0x20;
                break;
            }
            break;
        case 3:
            switch (kind) {
            case 2:
            case 0:
            case 1:
                for (i = 0; i < 16; i++) {
                    if (D_006DD930[1].s[i] == o->act[1]) {
                        break;
                    }
                }
                if (i == 16) {
                    i = 0;
                }
                o->act[0] = 1;
                o->act[1] = D_006DD930[0].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                o->unkCE2 |= 0x20;
                break;
            case 3:
                for (i = 0; i < 16; i++) {
                    if (o->act[1] == D_006DD930[0].s[i]) {
                        break;
                    }
                }
                if (i == 16) {
                    break;
                }
                o->act[0] = 1;
                o->act[1] = D_006DD930[1].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                o->unkCE2 |= 0x20;
                break;
            }
        }
    }
}

/* *h eased (Hermite, 0 to 1) from *from to *to over n frames, t in. */
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n) {
    f32 r;

    if (n == 0.0f) {
        r = 1.0f;
    } else {
        r = t / n;
    }
    r = plFCVFcurveInterpolateHermite(r, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    {
        f32 d = (s16)(*to - *from);

        *h = *from + (s16)(d * r);
    }
}

/* Whether the character is out of the game (gone, or status 0x5E0); with a != 0 always 0. */
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a) {
    u8 r;

    if (a != 0) {
        return 0;
    }
    r = (p->unkBA0 & VER(0x5E0, 0x1F0)) != 0;
    if (p->active == 0) {
        r = 1;
    }
    return r;
}

/* Remembers o's position and heading as where its action started. */
void Char_SaveStart(DrawObjFull *o) {
    *(Vec3 *)o->unkD94 = *(Vec3 *)o->unk38;
    o->unkDA0 = o->unk92;
}

/* Clears the remembered start (0xD94-0xDA0). */
void Char_ClearStart(DrawObjFull *o) {
    FIELD(o, s32, VER(0xD94, 0xD98)) = 0;
    FIELD(o, s32, VER(0xD98, 0xD9C)) = 0;
    FIELD(o, s32, VER(0xD9C, 0xDA0)) = 0;
    FIELD(o, s16, VER(0xDA0, 0xDA4)) = 0;
}

/* Takes o's pending motion change (unkBA4 4): 0 none (or the step is 0xFF), 2 with flag 0x80,
   else 1. */
s32 Char_TakeMotionChange(DrawObjFull *o) {
    if (o->unkBA4 & 4) {
        o->unkBA4 &= ~4;
        o->unk520 = 0;
        if (o->act[2] == 0xFF) {
            return 0;
        }
        return (o->unkBA4 & 0x80) ? 2 : 1;
    }
    return 0;
}

/* The room script's second table (at its 0x8004): an entry per room object model (< 0x20). */
u8 resolve_resource_byte_id_table32(u8 model) {
    if (model >= 0x20) {
        return 0;
    }
    return (*(u8 **)(D_00306590.script + 0x8004))[model];
}

/* The floor under p for character o (its height, normal, kind, sub-kind and id). */
void Char_FindFloor(DrawObjFull *o, f32 *p, s32 want) {
    f32 m[16];

    o->unk170 = Coll_FindFloor(p, o->unk178, m, &o->unk174, want, &o->unk175, &o->unk176, 0);
}

/* The floor under a character (50 above its feet), and its fall: on kind-3 ground the height it
   falls from (0x170) is reset; when it is hit (status 0x88) there, it goes back to where it was
   last frame (0x44, heading 0xA0). */
void Char_UpdateFloor(DrawObjFull *o) {
#ifdef VERSION_F2
    Vec3 probe;
    f32 *probeY = &probe.y;
#else
    Vec3 p;
#endif

#ifdef VERSION_F2
    probe = *(Vec3 *)o->unk38;
    *probeY += 50.0f;
    Char_FindFloor(o, &probe.x, 0xFF);
#else
    p = *(Vec3 *)o->unk38;
    p.y += 50.0f;
    Char_FindFloor(o, &p.x, 0xFF);
#endif
    switch (o->unk174) {
    case 3:
        o->unk174 = 3;
        o->unk553 = 0;
        if (o->unk188 != 0) {
            o->unk170 = o->unk184;
        } else {
            o->unk170 = 160.0f + o->unk38[1];
        }
        break;
#ifdef VERSION_F2
    case 0:
    case 1:
        o->unk188 = 0;
#endif
    default:
#ifdef VERSION_F2
        if (o->unk170 == *probeY) {
#else
        if (o->unk170 == p.y) {
#endif
            o->unk170 = o->unk38[1];
        }
        break;
    }
#ifndef VERSION_F2
    if ((o->unkBA0 & 0x88) && o->unk174 == 3) {
        *(Vec3 *)o->unk38 = *(Vec3 *)o->unk44;
        *(Rot4 *)&o->unk90 = *(Rot4 *)o->unkA0;
#endif
    }
#ifndef VERSION_F2
}
#endif

/* While the head bone is more than D_00239E8C above the feet, sets bone 1's 0x74 from how far,
   scaled by 0xAA8 and the character's size (never below the scaled 0xAA8). */
void adjust_model_root_y_from_reference_joint_height_and_actor_scale_parameter_candidate(DrawObjFull *o) {
    ModelBones *b;
    f32 h;
    f32 s;
    f32 v;

    if (D_0048BF88[0] && o->unkB40 == 1) {
        return;
    }
    b = (ModelBones *)&o->model->unk0[0x820];
    h = FIELD(b->unk54, f32, 0x34) - o->unk38[1] - D_00239E8C;
    if (h <= 0.0f) {
        return;
    }
    switch (o->type) {
    case 0:
    case 1:
        s = o->unkAA8 * (o->unkB4[1] / (o->unkBB4 ? D_006E2490[o->unkBB4 - 1].scale : D_006E6CB0[o->unkB98][0]));
        break;
    case 2:
        s = o->unkAA8;
        break;
    default:
        s = 0.0f;
        break;
    }
    v = h * s / D_00239E90;
    if (v < s) {
        v = s;
    }
    FIELD(b->unk4, f32, 0x74) = v;
}

/* Breathing: while alive and not busy, sets two bones' 0x74 from the curve at the timer, then
   advances it by s (looping). */
void Char_Breathe(DrawObjFull *o, f32 s) {
    BreathKey *k;
    ModelBones *b;

    if (o->unk54D == 0 && D_0048BF88[0] == 0 && FIELD(o, u16, 0x232) == 0 && o->unk544 > 0) {
        if (*(u8 *)&o->unkB99) {
            k = D_006D75D0;
        } else {
            k = D_006D75A0;
        }
        b = (ModelBones *)&o->model->unk0[0x820];
        FIELD(b->unk60, f32, 0x74) = ((f32)o->unkC50 - k[o->unkC52].t) * (k[1 + o->unkC52].val - k[o->unkC52].val) /
                                     (k[o->unkC52 + 1].t - k[o->unkC52].t);
        FIELD(b->unk60, f32, 0x74) += k[o->unkC52].val;
        FIELD(b->unk68, f32, 0x74) = FIELD(b->unk60, f32, 0x74);
        s *= D_00306590.unkC ? 2.0f : 1.0f;
        o->unkC50 = (f32)o->unkC50 + s;
        if (!((f32)o->unkC50 < k[o->unkC52 + 1].t)) {
            o->unkC52++;
            if (k[o->unkC52 + 1].t == -1.0f) {
                if (k[o->unkC52].val) {     /* both arms the same in the original */
                    o->unkC50 = (f32)o->unkC50 - k[o->unkC52].t;
                    o->unkC52 = 0;
                } else {
                    o->unkC50 = (f32)o->unkC50 - k[o->unkC52].t;
                    o->unkC52 = 0;
                }
            }
        }
    }
}

/* The kind 0x81 surface at o (looked for from 1000 above it): 0x188 whether there is one, 0x184
   its height. */
void sample_actor_surface_height_type81_candidate(DrawObjFull *o) {
    f32 p[3];
    f32 *y;
    u8 kind;

    y = &p[1];
    *(Vec3 *)p = *(Vec3 *)o->unk38;
    *y += 1000.0f;
    *y = Coll_GetFloorHeight(p, &kind, 0x81);
    if (kind == 0x81) {
        o->unk184 = *y;
        o->unk188 = 1;
    } else {
        o->unk184 = 0.0f;
        o->unk188 = 0;
    }
}

/* Clears a player's unkD2C. */
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o) {
    if (o != NULL && o->type == 0) {
        o->unkD2C = 0;
    }
}

/* Runs o's action handler (D_006DEC90). */
void Char_RunAction(DrawObjFull *o) {
    D_006DEC90[o->act[0]](o);
}

/* Clears D_0048BF60.unk1E[0] and runs func_006AE930. */
void clear_gameplay_ui_owner_gate_and_close_candidate(void) {
    D_0048BF60.unk1E[0] = 0;
    func_006AE930();
}

/* o uses item (with other, from holder): mode 0 only for our own player, mode 1 only for the
   others (an NPC, type 1, always). Returns apply_owned_resource_quantity_pair_operation_candidate's result (0 nothing, 1 done, 2/3 item or
   other used up: removed and the inventory redrawn), or -1 when it isn't o's turn. Outside mode 1
   the use is recorded in unkD92 (0x1000) and unkDA2-4 for the network. */
s8 Char_UseItem(DrawObjFull *o, u8 mode, u8 item, u8 other, u8 holder) {
    s8 r = 0;
    s8 k;

    if (o->type != 1) {
        switch (mode) {
        case 0:
            if (o->kind != D_0048BF7D[0]) {
                return -1;
            }
            break;
        case 1:
            if (o->kind == D_0048BF7D[0]) {
                return -1;
            }
            break;
        }
    }
    k = apply_owned_resource_quantity_pair_operation_candidate(item, other, holder);
    switch (k) {
    case 0:
        return 0;
    case 1:
        r = 1;
        break;
    case 2:
        r = 2;
        remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, item);
        Char_TidyItems(o);
        break;
    case 3:
        r = 3;
        remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, other);
        Char_TidyItems(o);
        break;
    }
    if (mode == 1) {
        return r;
    }
    o->unkD92 |= 0x1000;
    o->unkDA2 = item;
    o->unkDA3 = other;
    o->unkDA4 = holder;
    return r;
}

/* Whether p is in front of o: by p's heading (how 0) or by the direction to it (1), within 90
   degrees either way of o's heading. */
s32 Char_IsInFrontOf(DrawObjFull *o, DrawObjFull *p, s8 how) {
    s16 ang[4];

    switch (how) {
    case 0:
        return (u16)(s16)(p->unk92 - o->unk92 + 0x4000) < 0x8001;
    case 1:
        func_00346DE0(o, p, ang);
        return (u16)(ang[1] - o->unk92 + 0x4000) < 0x8001;
    }
}

/* Counts a hit on player o (unkD30, up to 0xFFFF). */
void Player_CountHit(DrawObjFull *o) {
    if (o != NULL && o->type == 0 && *(u16 *)o->unkD30 < 0xFFFF) {
        (*(u16 *)o->unkD30)++;
    }
}

/* Our own player puts its item in hand away: kept in unkC7F, item event 0x20 (unkD92) for it. */
void Player_PutAwayHandItem(DrawObjFull *o) {
    if (o->type == 0 && o->kind == D_0048BF60.unk1D) {
        o->unkC7F = o->unkC7C;
        o->unkD92 |= 0x20;
        o->unkDA2 = o->kind;
    }
}

/* A player's frame counters (0xD2C, 0xD28): counting unless stopped (-1). */
void increment_actor_counter_d2c_unless_disabled(DrawObjFull *o) {
    if (o != NULL && o->type == 0 && o->unkD2C != -1) {
        o->unkD2C++;
    }
}

/* A player's second frame counter (0xD28), as increment_actor_counter_d2c_unless_disabled's. */
void increment_actor_counter_d28_unless_disabled(DrawObjFull *o) {
    if (o != NULL && o->type == 0 && o->unkD28 != -1) {
        o->unkD28++;
    }
}

/* (Ours, when 0x48BF7E holds our player number + 1, 1-4) the map's request: done once
   func_006AC490 says so. */
#ifdef NON_MATCHING   /* close: register pair swapped; the outer default's branch */
void func_005C41A0(DrawObjFull *o) {
    s32 w;
    s32 k;

    if (o->type != 0) {
        return;
    }
    w = D_0048BF7E[0];
    k = o->kind + 1;
    if (k != w) {
        return;
    }
    switch (w) {
    case 1:
    case 2:
    case 3:
    case 4:
        switch (D_0023BB98) {
        case 1:
            goto one;
        default:
            if (k == w && !func_006AC490()) {
                D_0048BF7E[0] = 0;
                return;
            }
            break;
        }
        break;
    default:
        break;
    }
    return;
one:
    if (w == 0) {
        func_006AE930();
    }
}
#endif

/* Restores o's health (1), clears status bits 1 / 2, or both, by what; then serialize_actor_state_message_candidate 0xE. */
void Char_Recover(DrawObjFull *o, s32 what) {
    switch ((u8)what) {
    case 0:
        break;
    case 1:
        o->unk544 = o->unk546;
        break;
    case 2:
        o->unkBA0 &= ~1;
        break;
    case 3:
        o->unkBA0 &= ~2;
        break;
    case 4:
        o->unk544 = o->unk546;
        o->unkBA0 &= ~1;
        o->unkBA0 &= ~2;
        break;
    case 5:
        o->unkBA0 &= ~1;
        o->unkBA0 &= ~2;
        break;
    case 6:
        o->unk544 = o->unk546;
        o->unkBA0 &= ~1;
        break;
    case 7:
        o->unk544 = o->unk546;
        o->unkBA0 &= ~2;
        break;
    case 8:
        break;
    case 9:
        o->unk544 = o->unk546;
        o->unkBA0 &= ~1;
        o->unkBA0 &= ~2;
        break;
    }
    serialize_actor_state_message_candidate(o, 0xE);
}

/* Out of health, standing or walking (action 1, 2): NPCs die at once (action 4/0); players
   die (4/3, 0xBA0 |= 0x120) unless something holds them (0x1F0: 0x80 waits 0xC5E frames for
   0xBA4 & 0x100, 0x10 stops it). */
void Char_CheckDeath(DrawObjFull *o) {
    s32 f;

    if (D_0048BF88[0] == 0 && D_0023BB98 != 1 && o->unk544 == 0) {
        switch (o->act[0]) {
        case 1:
        case 2:
            f = o->unkBA0;
            if (!(f & VER(0x1F0, 0x1E8))) {
                if (o->type == 1) {
                    Char_DropHeldItems(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                } else if (o->unkBA4 & 0x100) {
                    select_terminal_or_recovery_action_from_ba0_and_actor143_flags_candidate(o, 0);
                }
            } else if (f & VER(0x80, 0x20)) {
                if (o->unkC5E != 0) {
                    o->unkC5E--;
                }
                if (o->unkC5E == 0 && (o->unkBA4 & 0x100)) {
                    o->unkBA0 |= VER(0x120, 0x140);
                    Char_DropHeldItems(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 3;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                }
            } else if (!(f & VER(0x10, 0x8))) {
                o->unkBA0 = f | VER(0x120, 0x140);
                Char_DropHeldItems(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 3;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            }
            break;
        }
    }
}

/* Drops what the player was doing for a reaction: 0x200000 and the motion's hold cleared, and
   (when 0xBD0 held the controls) the buttons let go. */

/* likely: Player_CancelForReaction (medium; clears 0x200000 and lets the buttons go before a reaction) */
void clear_actor_transient_command_and_restore_saved_word_candidate(DrawObjFull *o) {
    D_0048AEA8[0] = 0;
    o->unkBA0 &= ~0x200000;
    if (o->unkBD0) {
        o->unkBD0 = 0;
        o->ctrl.prev[0] = o->ctrl.cur;
        o->ctrl.repeat = 0;
        o->ctrl.released = 0;
        o->ctrl.pressed = 0;
    }
}

#ifdef VERSION_F2
u8 *func_0063A6B0(DrawObjFull *o, s32 kind, f32 range);

s32 func_00632420(DrawObjFull *o, f32 range);

/* Picks the aim's target: the nearest within the weapon's range (its byte 0xA, in metres of 100). File 2 picks
   it its own way for the guns of items 0xF-0x12 and 0x135 (and keeps the target's kind, 0xFF none). */
s32 Char_PickAimTarget(DrawObjFull *o) {
    u8 *t;

    if ((u16)o->unkCA8 != 0) {
        switch (D_003967D0[o->unkC7C].unk6) {
        case 0xF:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x135:
            t = func_0063A6B0(o, 5, 100.0f * D_006E5940[(u16)o->unkCA8].unk6[4]);
            if (t != NULL) {
                o->unkCDC = t[3] | 0x80;
            } else {
                o->unkCDC = 0xFF;
            }
            return (s32)t;
        }
    }
    return func_00632420(o, 100.0f * D_006E5940[(u16)o->unkCA8].unk6[4]);
}
#else
s32 Char_PickAimTarget(DrawObjFull *o) {
    return select_first_sorted_target_with_height_yaw_and_cached_admission_candidate(o, 100.0f * D_006E5940[(u16)o->unkCA8].unk6[4]);
}
#endif

/* The standing step's checks: each starts its action (1 when it did). */

/* Walking forward (up). */
s32 Char_CheckWalk(DrawObjFull *o, u8 set) {
    if (o->ctrl.cur & 1) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[3];
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Running (up with run held). */
s32 Char_CheckRun(DrawObjFull *o, u8 set) {
    u32 c;

    if (o->unkBA0 & 8) {
        return 0;
    }
    c = o->ctrl.cur;
    if ((c & 0x10) && (c & 1)) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[6];
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* One of the action checks: never starts anything. */
s32 actor_primary_transition_disabled_zero_stub_dcf0(DrawObjFull *o, s32 a) {
    return 0;
}

/* Backing away (down). */
s32 Char_CheckBackAway(DrawObjFull *o, u8 set) {
    if (o->unkBA0 & 0x80) {
        if (o->ctrl.cur & 2) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[5];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        return 0;
    }
    if (o->ctrl.cur & 2) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[9];
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Aiming (0x400 at the nearest target, 0x40 at nothing): action 2. */
s32 Char_CheckAim(DrawObjFull *o) {
    if (o->unkBA0 & VER(0x98, 0x28)) {
        return 0;
    }
    if ((u16)o->unkCA8 != 0 && !(D_006E5940[(u16)o->unkCA8].flags & 1)) {
        return 0;
    }
    if (o->ctrl.cur & 0x400) {
        o->unk24 = Char_PickAimTarget(o);
        o->act[0] = 2;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->ctrl.cur & 0x40) {
        o->unkCDC = 0xFF;
        o->unk24 = 0;
        o->act[0] = 2;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* The quick turn (run pressed while backing away). */
s32 Char_CheckQuickTurn(DrawObjFull *o) {
    if (o->unkBA0 & VER(0x98, 0x28)) {
        return 0;
    }
    if (o->unkB9B == 3) {
        return 0;
    }
    if ((u16)o->unkCA8 != 0 && !(D_006E5940[(u16)o->unkCA8].flags & 4)) {
        return 0;
    }
    if ((o->ctrl.pressed & 0x10) && (o->ctrl.cur & 2)) {
        o->act[0] = 1;
        o->act[1] = 0x15;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Using the item in hand (0x800). */
s32 Char_CheckUseHandItem(DrawObjFull *o) {
    if (o->unkBA0 & VER(0x98, 0x28)) {
        return 0;
    }
    if (o->unkC7C != 0 && test_resource_below_capacity_and_available_compatible_inventory_quantity(o, o->unkC7C) && (o->ctrl.pressed & 0x800)) {
        o->act[0] = 1;
        o->act[1] = 0x38;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* (Busy, 0xBA0 & 0x80) 0x20 pressed: step 0xB7. */
s32 enter_substate_b7_from_flag80_and_f78_bit20(DrawObjFull *o) {
    if (!(o->unkBA0 & VER(0x80, 0x20))) {
        return 0;
    }
    if (!(o->ctrl.pressed & 0x20)) {
        return 0;
    }
    o->act[0] = 1;
    o->act[1] = 0xB7;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    return 1;
}

/* The right stick flicked (0xF00000): up for step 0x11, down for 0x3C. */
s32 Char_CheckStickFlick(DrawObjFull *o) {
    s32 q;

    if (o->unkBA0 & VER(0x98, 0x28)) {
        return 0;
    }
    if (o->ctrl.cur & 0x80) {
        return 0;
    }
    if (!(o->ctrl.pressed & 0xF00000)) {
        return 0;
    }
    q = ((o->ctrl.langle + 0x2000) & 0xC000) >> 14;
    if (q == 0 && o->unk54F != 0x1E) {
        o->act[0] = 1;
        o->act[1] = 0x11;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (q == 2 && o->unk54F != 0x42) {
        o->act[0] = 1;
        o->act[1] = 0x3C;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* One of the action checks: never starts anything. */
s32 actor_primary_transition_disabled_zero_stub_e950(DrawObjFull *o) {
    return 0;
}

/* 0x20 pressed (or a partner): Char_CheckActionButton's, unless ours with 0x8000 and no map request. */
s32 gate_control_request_consumption_by_local_input_candidate(DrawObjFull *o) {
    if (o->type == 0 && !(o->ctrl.pressed & 0x20)) {
        return 0;
    }
    if (is_locally_controlled_actor_candidate(o) == 1 && (o->ctrl.pressed & 0x8000) && D_0048BF7E[0] == 0) {
        return 0;
    }
    return Char_CheckActionButton(o) != 0;
}

/* One of the action checks: never starts anything. */
s32 actor_primary_transition_disabled_zero_stub_f680(DrawObjFull *o) {
    return 0;
}

/* One of the action checks: never starts anything. */
s32 actor_primary_transition_disabled_zero_stub_fb70(DrawObjFull *o) {
    return 0;
}

/* One of the action checks: never starts anything. */
s32 actor_primary_transition_disabled_zero_stub_fb80(DrawObjFull *o) {
    return 0;
}

/* (Character 1, ours) 0x10 with 0x440 held: action 2/0x15/10. */
s32 enter_action_two_state15_for_selected_character_one_candidate(DrawObjFull *o) {
    u32 c;

    if (o->unkBA0 & VER(0x98, 0x28)) {
        return 0;
    }
    if (o->unkB98 == 1 && o->kind == D_0048BF7D[0] && ((c = o->ctrl.cur) & 0x10) && (c & 0x440)) {
        o->act[0] = 2;
        o->act[1] = VER(0x15, 0x1F);
        o->act[2] = 10;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Probes dist ahead of o (10 up) for what is there (mask, 0: all but walls): its kind (0x528 the
   point, 0x534 the surface), 0 for nothing. */
#ifdef VERSION_F2
s32 Char_ProbeAhead(DrawObjFull *o, s32 mask, s32 b, f32 dist) {
#else
u16 Char_ProbeAhead(DrawObjFull *o, s32 mask, s32 b, f32 dist) {
#endif
    s32 kind;
    f32 p[3];

    if (mask == 0) {
        mask = 0xFFFF003E;
    }
    p[0] = o->unk38[0] + dist * func_003400C0(o->unk92);
    p[2] = o->unk38[2] + dist * func_00340100(o->unk92);
    p[1] = 10.0f + o->unk38[1];
    o->unk540 = shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(o->unk38, p, o->unk528, o->unk534, mask, b, &kind);
    if (o->unk540) {
        return kind;
    }
    return 0;
}

/* Character n of type 0 (a player), 1 (an NPC) or 2 (the thing of enemy set slot n). */
void *Char_Get(u8 type, u8 n) {
    void *p = NULL;

    switch (type) {
    case 0:
        p = &D_00476DD0[n];
        break;
    case 1:
        p = &D_003E8230[n];
        break;
    case 2:
        p = &D_003FFCA0[D_0071A030[n].thing];
        break;
    }
    return p;
}

/* Takes calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate (twice with bit 7 set) from the low 7 bits of unkCDD, down to 0; returns
   what is left. */
s8 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(DrawObjFull *o) {
    s8 n;
    s32 k;

    promote_actor_cdd_high_flag_from_action_five_resource_contact_candidate(o);
    n = CDD(o) & 0x7F;
    k = (CDD(o) & 0x80) ? 2 : 1;
    n -= (s8)(calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate(o) * k);
    if (n <= 0) {
        n = 0;
    }
    CDD(o) = (CDD(o) & 0x80) | n;
    return CDD(o) & 0x7F;
}

/* Sets off the trigger zones at the player (what 0), just ahead of it (1, 3) or what is in
   front of it (2, dispatch_first_active_kind83_proxy_when_point_is_outside_polygon_candidate), for zone kind kind. */
void Char_TouchZones(DrawObjFull *o, u8 what, s32 kind) {
    f32 p[3];

    switch (what) {
    case 0:
        p[0] = o->unk38[0];
        p[1] = o->unk38[1];
        p[2] = o->unk38[2];
        Zone_Trigger(50.0f, p, o, kind);
        break;
    case 1:
        p[0] = o->unk38[0] + (46.0f + o->unk1B4[0]) * func_003400C0(o->unk92);
        p[2] = o->unk38[2] + (46.0f + o->unk1B4[0]) * func_00340100(o->unk92);
        p[1] = o->unk38[1];
        Zone_Trigger(50.0f, p, o, kind);
        break;
    case 2:
        p[0] = o->unk38[0] + 46.0f * func_003400C0(o->unk92);
        p[2] = o->unk38[2] + 46.0f * func_00340100(o->unk92);
        p[1] = o->unk38[1];
        dispatch_first_active_kind83_proxy_when_point_is_outside_polygon_candidate(p, o, o->unkCB0);
        break;
    case 3:
        p[0] = o->unk38[0] + o->unk1B4[0] * func_003400C0(o->unk92);
        p[2] = o->unk38[2] + o->unk1B4[0] * func_00340100(o->unk92);
        p[1] = o->unk38[1];
        Zone_Trigger(60.0f, p, o, kind);
        break;
    }
}

/* What is ahead (Char_ProbeAhead's kinds, 55 ahead, 75 in danger, behind when backing): 0x20 at
   a step, ledge or the like starts climbing it (1/0x13, 0x47, 0x14, 0x3B, 0x56-0x58); then a
   wall 96 ahead pushed against for a second (ours) Char_TouchZones and Char_DoZoneAction. 1 when an
   action started. */
#ifdef NON_MATCHING   /* close: the push-against-a-wall tail's branches and one delay slot */
s32 Char_CheckObstacle(DrawObjFull *o) {
    f32 v[3];
    f32 d;
    f32 a;
    s32 k;
    u16 w;

    if (o->unkBA0 & 8) {
        return 0;
    }
    if (o->unk174 == 1) {
        return 0;
    }
    if (o->unkB9B == 2) {
        d = 75.0f;
    } else {
        d = 55.0f;
    }
    if (o->unk54F == 2) {
        d = -d;
    }
    k = Char_ProbeAhead(o, -1, 0, d);
    switch ((u16)k) {
    case 4:
    case 0x10:
        if ((o->ctrl.pressed & 0x20) && prepare_contact_offset_alignment_target_candidate(o, 0x2000, 50.0f)) {
            if (k == 4) {
                o->act[0] = 1;
                o->act[1] = 0x13;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            } else {
                o->act[0] = 1;
                o->act[1] = 0x47;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            }
            serialize_actor_state_message_candidate(o, 6);
            return 1;
        }
        break;
    case 8:
    case 0x20:
        if (o->ctrl.pressed & 0x20) {
            if ((o->unkBA0 & 0x4000) && !(s8)derive_room_grid_object_exit_half_height_and_conditionally_uncount_candidate(o)) {
                break;
            }
            if (prepare_contact_offset_alignment_target_candidate(o, 0x2000, 50.0f)) {
                if (k == 8) {
                    o->act[0] = 1;
                    o->act[1] = 0x14;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                } else {
                    o->act[0] = 1;
                    o->act[1] = 0x3B;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                }
                serialize_actor_state_message_candidate(o, 6);
                return 1;
            }
        }
        break;
    case 0x40:
        if (o->ctrl.pressed & 0x20) {
            if (!(u8)prepare_contact_offset_alignment_target_candidate(o, 0x2000, 50.0f)) {
                return 0;
            }
            o->act[0] = 1;
            o->act[1] = 0x56;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 6);
            return 1;
        }
        break;
    case 0x100:
        if (o->ctrl.pressed & 0x20) {
            if (!(u8)prepare_contact_offset_alignment_target_candidate(o, 0x2000, 50.0f)) {
                return 0;
            }
            o->act[0] = 1;
            o->act[1] = 0x58;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 6);
            return 1;
        }
        break;
    case 0x80:
        if (o->ctrl.pressed & 0x20) {
            if (!(u8)prepare_contact_offset_alignment_target_candidate(o, 0x2000, 50.0f)) {
                return 0;
            }
            o->act[0] = 1;
            o->act[1] = 0x57;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 6);
            return 1;
        }
        break;
    case 0x800:
        if (o->ctrl.pressed & 0x20) {
            if (!(u8)prepare_contact_offset_alignment_target_candidate(o, 0x2000, 50.0f)) {
                return 0;
            }
            o->act[0] = 1;
            o->act[1] = 0x56;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 6);
            return 1;
        }
        break;
    case 0x200:
        if (o->ctrl.pressed & 0x20) {
            if (!(u8)prepare_contact_offset_alignment_target_candidate(o, 0x2000, 50.0f)) {
                return 0;
            }
            o->act[0] = 1;
            o->act[1] = 0x57;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 6);
            return 1;
        }
        break;
    }
    w = Char_ProbeAhead(o, -1, 0, o->unk54F == 2 ? -96.0f : 96.0f);
    if (w != 2) {
        o->unkCDE = 0;
    }
    switch (w) {
    case 0:
        return 0;
    case 2:
        if (is_locally_controlled_actor_candidate(o) == 1 && !(o->unkBA0 & 0x90)) {
            if (o->ctrl.cur & 1) {
                v[0] = -1.0f * o->unk534[0];
                v[1] = -1.0f * o->unk534[1];
                v[2] = -1.0f * o->unk534[2];
                a = flvecInnerProduct((f32 *)&o->unkA8, v);
                if (a < func_00340100(0x2000)) {
                    o->unkCDE = 0;
                } else {
                    o->unkCDE++;
                    if (o->unkCDE >= (D_00306590.unkC ? 30 : 60)) {
                        Char_TouchZones(o, 1, 5);
                        o->unkCDE = 0;
                        if (Char_DoZoneAction(o, 0)) {
                            serialize_actor_state_message_candidate(o, 3);
                            return 1;
                        }
                    }
                }
            } else {
                o->unkCDE = 0;
            }
        }
        break;
    }
    return 0;
}
#endif

/* A zone's action for the player (0xAB8 asked, 0xAB9 which): the step D_006DD9B0 gives (while
   busy only some), or with b 0 and not walking, set_actor_flag_10000_and_local_status_byte_on_authority_candidate/execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate and request_room_owner_by_session_mode_candidate.
   1 when it acted. */
#ifdef NON_MATCHING   /* close: an extra mask of the zone action before the compares; one branch order */
s32 Char_DoZoneAction(DrawObjFull *o, u8 b) {
    s32 k;

    if (!o->unkAB8) {
        return 0;
    }
    o->unkAB8 = 0;
    k = o->unkAB9;
    if (!k) {
        return 0;
    }
    if (o->unkBA0 & 0x80) {
        if (k != 0x2F && k != 0x30 && k != 0x20 && k != 0x1F && k != 7 && k != 0x29 && k != 0x1A && k != 2 && k != 1) {
            return 0;
        }
    }
    if (b == 0 && o->act[0] != 1 && o->type == 0) {
        if (is_locally_controlled_actor_candidate(o) == 1) {
            set_actor_flag_10000_and_local_status_byte_on_authority_candidate(o);
        } else if (is_idle() == 1) {
            execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(o);
            o->unkBD0 = 0;
        }
        request_room_owner_by_session_mode_candidate(o->kind);
        return 1;
    }
    o->act[0] = 1;
    o->act[1] = D_006DD9B0[o->unkAB9][b];
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    switch (o->unkAB9) {
    case 0:
        return 1;
    case 1:
    case 2:
        if (b == 0) {
            o->act[0] = 1;
            o->act[1] = o->unkABA ? 0x17U : 0x18U;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
    return 1;
}
#endif

/* (Also with the map up) the item and pick-up checks (Char_DoZoneAction), held 0xAB8 (in motion
   0x16: step 0xDD), and standing idle (0xBBD frames; 20/40 in motions 1, 3 starts step 0xAE
   for 900/1800 frames). 1 when an action started. */
s32 Char_CheckZonesAndIdle(DrawObjFull *o) {
    u8 old = o->unkBBD;

    Char_TouchZones(o, 3, 7);
    Char_TouchZones(o, 3, 1);
    if (o->unkAD4) {
        o->unkAB8 = 0;
        return 1;
    }
    if (o->unkAB8) {
        switch (o->unk54F) {
        case 0x16:
            o->unkAB8 = 0;
            if (!o->unkAB9) {
                return 0;
            }
            o->act[0] = 1;
            o->act[1] = 0xDD;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    if (Char_DoZoneAction(o, 0)) {
        serialize_actor_state_message_candidate(o, 3);
        return 1;
    }
    if (o->unkBBD == old) {
        o->unkBBD = 0;
    }
    if (!(o->unkBA0 & 0x90) && o->unkBBD >= (D_00306590.unkC ? 20 : 40)) {
        switch (o->unk54F) {
        case 1:
        case 3:
            o->unkC = D_00306590.unkC ? 900 : 1800;
            o->act[0] = 1;
            o->act[1] = 0xAE;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 3, o->unkCB0);
            return 1;
        }
    }
    return 0;
}

/* Turning (left 8, right 4 in 0xF80): standing turns at once; walking and the other motions
   turn their way, pressed (0xF78) for a quick turn, held (act[2] 1) to keep turning. */
s32 Char_CheckTurn(DrawObjFull *o, u8 set) {
    u32 c;
    u32 p;

    switch (o->unk54F) {
    case 0:
    case 0x21:
    case 0x2D:
        c = o->ctrl.cur;
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[1];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        } else if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[2];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    case 1:
    case 0x22:
    case 0x2E:
        if (!(o->unkBA0 & 0x2000)) {
            p = o->ctrl.pressed;
            if (p & 8) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[4];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
            if (p & 4) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[5];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[4];
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[5];
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    case 2:
    case 0x23:
    case 0x2F:
        if (o->unkBA0 & 0x80) {
            c = o->ctrl.cur;
            if (c & 8) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[4];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
            if (c & 4) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[5];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
            break;
        }
        if (!(o->unkBA0 & 0x2000)) {
            p = o->ctrl.pressed;
            if (p & 8) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[11];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
            if (p & 4) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[10];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[11];
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[10];
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    case 3:
    case 0x24:
        if (!(o->unkBA0 & 0x2000)) {
            p = o->ctrl.pressed;
            if (p & 8) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[7];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
            if (p & 4) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[8];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[7];
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[8];
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    case 4:
        if (!(o->unkBA0 & 0x2000)) {
            p = o->ctrl.pressed;
            if (p & 8) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[13];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
            if (p & 4) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[14];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[13];
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[14];
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    default:
        c = o->ctrl.cur;
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[1];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[2];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* (Online) another player's push (0xD80 a frame for 0xD90 frames, ending at 0xD74 facing
   0xD8C), while standing or walking: 2 while it lasts, 1 on its last frame, 0 when there's
   none (out of those steps it is put at the end at once). 0x54A & 0x4000: test_actor_action_one_substate_admission_set_candidate says it
   can't be pushed (any push is dropped). */
#ifdef NON_MATCHING /* same code; ours merges the two copies of the put-at-the-end tail and fills the case delay slots */
s32 Char_StepNetPush(DrawObjFull *o) {
    f32 *vy;
    f32 *vz;

    if (!is_session_submode_1_or_2()) {
        return 0;
    }
    if (is_idle() == 1) {
        return 0;
    }
    if (o->type != 0) {
        return 0;
    }
    if (o->kind == D_0048BF7D[0]) {
        return 0;
    }
    if (!(o->unk54A & 0x4000)) {
        if (test_actor_action_one_substate_admission_set_candidate(o)) {
            o->unk54A &= ~0x4000;
        } else {
            o->unk54A |= 0x4000;
        }
    }
    if (o->unk54A & 0x4000) {
        o->unkD90 = 0;
        o->unkD80[0] = 0.0f;
        o->unkD80[1] = 0.0f;
        o->unkD80[2] = 0.0f;
        o->unkD8E = 0;
        return 0;
    }
    switch (o->act[0]) {
    case 1:
        switch (o->act[1]) {
        default:
            if (o->unkD90 != 0) {
                *(Vec3 *)o->unk38 = *(Vec3 *)o->unkD74;
                o->unk92 = o->unkD8C;
                o->unkD90 = 0;
                o->unkD80[0] = 0.0f;
                o->unkD80[1] = 0.0f;
                o->unkD80[2] = 0.0f;
                o->unkD8E = 0;
            }
            return 0;
        case 0:
        case 1:
        case 0x2:
        case 0x3:
        case 0x4:
        case 0x5:
        case 0x6:
        case 0x7:
        case 0x8:
        case 0x9:
        case 0xA:
        case 0xB:
        case 0xC:
        case 0xD:
        case 0xE:
        case 0x31:
        case 0x32:
        case 0x98:
        case 0x99:
        case 0x9A:
        case 0x9B:
        case 0x9C:
        case 0x9D:
        case 0x9E:
        case 0x9F:
        case 0xA0:
        case 0x24:
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x77:
        case 0x78:
        case 0x79:
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x4A:
        case 0x4B:
        case 0x4C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
        case 0x50:
        case 0x51:
        case 0x52:
        case 0x53:
        case 0x54:
        case 0x55:
        case 0xCD:
        case 0xD0:
        case 0xD1:
        case 0x81:
        case 0x82:
        case 0x83:
            Char_SetUpPush(o);
            vy = &o->unkD80[1];
            vz = &o->unkD80[2];
            o->unk38[0] += o->unkD80[0];
            o->unk38[1] += *vy;
            o->unk38[2] += *vz;
            o->unk92 += o->unkD8E;
            select_actor_numeric_locomotion_substate_from_target_delta_candidate(o);
            if (o->unkD90 == 0) {
                return 0;
            }
            if (--o->unkD90 != 0) {
                o->unk54A |= 1;
                return 2;
            }
            *(Vec3 *)o->unk38 = *(Vec3 *)o->unkD74;
            o->unk92 = o->unkD8C;
            if (o->unkD90 == 0) {
                o->unkD80[0] = 0.0f;
                *vy = 0.0f;
                *vz = 0.0f;
                o->unkD8E = 0;
            }
            return 1;
        }
    default:
        if (o->unkD90 != 0) {
            *(Vec3 *)o->unk38 = *(Vec3 *)o->unkD74;
            o->unk92 = o->unkD8C;
            o->unkD90 = 0;
            o->unkD80[0] = 0.0f;
            o->unkD80[1] = 0.0f;
            o->unkD80[2] = 0.0f;
            o->unkD8E = 0;
        }
        return 0;
    }
}
#endif

/* Puts the item in o's hand on bone bone (15: the left hand, mirrored): its matrix from the
   bone's, turned and moved as the weapon table says for the character. */
#ifdef NON_MATCHING /* close: the item slot's address operand order; the three angles' evaluation order */
void Char_PlaceHandItem(DrawObjFull *o, u8 item, s32 bone) {
    f32 m[16];
    f32 p[3];
    ItemObj *it;
    u8 **b;
    WeaponInfo *e;
    u16 *r;
    f32 *py;
    f32 *pz;

    if (item == 0) {
        return;
    }
    it = D_003967D0[item].obj;
    if (it == NULL) {
        return;
    }
    if (o->model == NULL) {
        return;
    }
    b = (u8 **)((u8 *)o->model + bone * 4 + 0x820);
    if (*b == NULL) {
        return;
    }
    flmatInit(m);
    *(Mat44 *)it->mat = *(Mat44 *)*b;
    flvecNormalize(&it->mat[0]);
    flvecNormalize(&it->mat[4]);
    flvecNormalize(&it->mat[8]);
    e = &D_006E5940[get_resource_action_class_as_signed_byte_adapter_candidate(item)];
    if (e == NULL) {
        return;
    }
    py = &p[1];
    pz = &p[2];
    r = e->rot[(u8)o->unkB99];
    *(Vec3 *)p = *(Vec3 *)e->ofs[(u8)o->unkB99];
    p[0] *= o->unkB4[0];
    *py *= o->unkB4[1];
    *pz *= o->unkB4[2];
    if (bone == 15) {
        p[0] *= -1.0f;
    }
    if (o->unk54F == 0x80) {
        switch (o->act[1]) {
        case 0:
        case 7:
            if (D_006E5940[(u16)o->unkCA8].hold == 0xC) {
                Mtx_Mul(it->mat, it->parts[5].m[0], it->mat);
                flmatGetTrans(it->pos, it->mat);
                return;
            }
            break;
        default:
            if (D_006E5940[(u16)o->unkCA8].hold == 0xC) {
                flmatSetXYZ33(D_00239D84, D_00239D88, D_00239D8C, m);
                m[12] = D_00239D90;
                m[13] = D_00239D94;
                m[14] = D_00239D98;
                if (bone == 15) {
                    m[0] *= -1.0f;
                    m[4] *= -1.0f;
                    m[8] *= -1.0f;
                }
                Mtx_Mul(it->mat, m, it->mat);
                flmatGetTrans(it->pos, it->mat);
                return;
            }
            break;
        }
    }
    flmatSetXYZ33(D_00239D30 * (s32)r[0] / 65536.0f, D_00239D30 * (s32)r[1] / 65536.0f,
                  D_00239D30 * (s32)r[2] / 65536.0f, m);
    m[12] = p[0];
    m[13] = *py;
    m[14] = *pz;
    if (bone == 15) {
        m[0] *= -1.0f;
        m[4] *= -1.0f;
        m[8] *= -1.0f;
    }
    Mtx_Mul(it->mat, m, it->mat);
    flmatGetTrans(it->pos, it->mat);
}
#endif

/* Action 1's standing step: the first of the player's possible actions that starts (each
   func_0061Cxxx-func_0061Exxx checks its buttons and starts it); 1 when one did. With the map
   screen up only Char_CheckZonesAndIdle's. */
s32 Char_CheckStandActions(DrawObjFull *o) {
    if (o->type != 0) {
        return 0;
    }
    if (is_locally_controlled_actor_candidate(o) == 1 && func_006AC490()) {
        if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
            return 1;
        }
        return 0;
    }
    o->unkBBD = 0;
    if (o->type == 0 && enter_substate_b7_from_flag80_and_f78_bit20(o)) {
        return 1;
    }
    if (o->type == 0 && enter_action_two_state15_for_selected_character_one_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckStickFlick(o)) {
        return 1;
    }
    if (actor_primary_transition_disabled_zero_stub_f680(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_fb70(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_fb80(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_dcf0(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckWalk(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckUseHandItem(o)) {
        return 1;
    }
    return 0;
}

/* Action 1 (standing, walking): its step, unless held (0xBA4 & 4). */
void Char_RunStep(DrawObjFull *o) {
    if (!(o->unkBA4 & 4)) {
        D_006DDB30[o->act[1]](o);
    }
}

/* A pending reaction (0xAD4, which 0xAD5) starts, unless the player is busy (0xBA0 & 0x80). */
void Char_StartReaction(DrawObjFull *o) {
    if (o->unkAD4) {
        o->unkAD4 = 0;
        if (!(o->unkBA0 & VER(0x80, 0x20))) {
            clear_actor_transient_command_and_restore_saved_word_candidate(o);
            o->unkBA0 &= ~VER(0x80000, 0x8000000);
            D_006DDA80[o->unkAD5](o);
        }
    }
}

/* Turns the player's left stick into direction buttons (0xF80's low 4 bits: 1 forward, 2 back,
   4 and 8 turning; 0x10 running), by the stick's angle against the camera and the heading:
   8 ways for the motions that use them, otherwise by sectors (D_006DEBF0). */
/* What Player_SetStickButtons reads where the games differ: the status bits (unkBA0) for the stick being out and for
   (meaning not known yet) the free turn on a held back button, the computer-partner flag, and the nearest-target
   search (File 2's own, as Char_FindThingInView). File 2 also waits out a floor of kind 3, keeps the stick's heading
   (unkBCE) turning with it across a camera cut, and leaves it in action 2, 0x32. */
#ifdef VERSION_F2
#define WALK_ST_STICK 0x800000

#define WALK_ST_FREE 0x20

#define WALK_NPC(o) ((o)->unkB9C)

#define WALK_NEAR func_006328D0

Thing *func_006328D0(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range);
#else
#define WALK_ST_STICK 0x2000

#define WALK_ST_FREE 0x80

#define WALK_NPC(o) ((o)->isNpc)

#define WALK_NEAR Char_FindThingInView
#endif

void Player_SetStickButtons(DrawObjFull *o) {
    s32 dir;
    u8 eight;
    u16 d;
    u16 sect;
    u8 hold;
    u8 walk;
    u16 i;
    s32 a;
    s32 r;

    dir = 0;
    hold = 1;
    walk = hold;
    eight = 0;
#ifdef VERSION_F2
    if (o->unkBD0 || D_0048C01D[0]) {
#else
    if (o->unkBD0 || ((o->unkBA0 & 0x80) && D_0048C01D[0])) {
#endif
        memset(&o->ctrl, 0, sizeof(Ctrl));
    }
    if (is_locally_controlled_actor_candidate(o) == 1 && (D_0048BF7E[0] || func_006AC490())) {
        walk = 1;
    }
    if (o->ctrl.rmag < 0x10) {
        o->unkFAA = 0;
#ifdef VERSION_F2
        o->unkFA8 = 0;
        o->unkBA0 &= ~WALK_ST_STICK;
        if (o->unk174 != 3 && (o->unkBA0 & WALK_ST_FREE) && (o->ctrl.cur & 2)) {
#else
        o->unkBA0 &= ~WALK_ST_STICK;
        if ((o->unkBA0 & WALK_ST_FREE) && (o->ctrl.cur & 2)) {
#endif
            dir &= ~2;
            r = o->ctrl.cur & 0xC;
            dir |= r ? r : 4;
            o->ctrl.cur &= ~0xF;
            o->ctrl.cur |= dir;
            o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
            o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
        }
        return;
    }
    o->unkBA0 |= WALK_ST_STICK;
    switch (o->unk54F) {
#ifdef VERSION_F2
    case 0x1A:
    case 0xB0:
    case 0x27:
    case 0x31:
        eight = 1;
        break;
    case 0x80:
        if (o->act[1] != 0x32) {
            eight = 1;
        }
        break;
#else
    case 0x1A:
    case 0xB0:
    case 0x80:
    case 0x27:
    case 0x31:
        eight = 1;
        break;
#endif
    case 0x15:
        hold = 1;
    case 0x16:
        walk = 1;
        break;
    }
    if (o->unkB98 == 1 && o->unk54F == 0x41) {
        eight = 1;
    }
    if (eight) {
        switch ((o->ctrl.rangle + 0x2000) & 0xC000) {
        case 0:
            dir = 1;
            break;
        case 0x2000:
            dir = 5;
            break;
        case 0x4000:
            dir = 4;
            break;
        case 0x6000:
            dir = 6;
            break;
        case 0x8000:
            dir = 2;
            break;
        case 0xA000:
            dir = 10;
            break;
        case 0xC000:
            dir = 8;
            break;
        case 0xE000:
            dir = 9;
            break;
        }
        o->ctrl.cur &= ~0xF;
        o->ctrl.cur |= dir;
        if (o->unkBD0) {
            o->ctrl.cur = 0;
        }
        o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
        o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
        return;
    }
    if (D_003AEF54[0] && !WALK_NPC(o)) {
#ifdef VERSION_F2
        if (o->unkFAA) {
            o->unkBCE += (s16)((o->ctrl.rangle & 0xFFF0) - (o->unkFA8 & 0xFFF0));
        }
#endif
        o->unkFAA = 1;
        o->unkFA8 = o->ctrl.rangle;
    }
    D_003AEF54[0] = 0;
    a = (s16)((s16)func_00346C50(D_00306338, D_00306344) & 0xFFF0);
    a = a + (s16)(o->ctrl.rangle & 0xFFF0);
    d = a - o->unk92;
#ifdef VERSION_F2
    if (!(o->unkFAA && o->act[0] == 2 && o->act[1] == 0x32)) {
        o->unkBCE = a;
    }
#else
    o->unkBCE = a;
#endif
    for (i = 0; i < 5; i++) {
        if (o->unk54F == 0x16) {
            if (d >= D_006DEC10[i][0] || d <= D_006DEC10[i][1]) {
                sect = i;
                break;
            }
        } else {
            if (d >= D_006DEBF0[i][0] || d <= D_006DEBF0[i][1]) {
                sect = i;
                break;
            }
        }
    }
    if (o->unkFAA) {
        if ((u16)(o->unkFA8 - o->ctrl.rangle + 0x71C) < 0xE39) {
            if (o->unk54F == 2) {
                sect = 4;
            } else {
                sect = 0;
            }
        }
    }
    switch (sect) {
    case 0:
        dir |= 1;
        break;
    case 1:
        dir |= 1;
        dir |= (d & 0x8000) ? 8U : 4U;
        break;
    case 2:
        dir |= 1;
        dir |= (d & 0x8000) ? 8U : 4U;
        break;
    case 3:
    case 4:
        if (WALK_NPC(o)) {
            dir |= 1;
            dir |= (d & 0x8000) ? 8U : 4U;
            break;
        }
#ifdef VERSION_F2
        if ((o->unkBA0 & WALK_ST_FREE) && o->unk174 != 3) {
#else
        if (o->unkBA0 & WALK_ST_FREE) {
#endif
            dir |= 1;
            dir |= (d & 0x8000) ? 8U : 4U;
            break;
        }
        if (o->unkFAA) {
            hold = 1;
        }
        r = (s32)WALK_NEAR(o, 0, -0x8000, 0, o->unk54F == 2 ? 320.0f : 300.0f);
        if (r && !(o->ctrl.cur & 0x10)) {
            walk = 1;
            hold = 0;
        }
        if (o->unk54F == 2 && o->unkFAA && ((o->ctrl.pressed & 0x10) || !r)) {
            walk = 0;
            hold = 1;
        }
        if (hold && walk) {
            dir |= 1;
            dir |= (d & 0x8000) ? 8U : 4U;
        } else {
            dir |= 2;
        }
        if (!walk) {
            dir |= 0x10;
            o->ctrl.prev[0] &= ~0x10;
        }
        break;
    }
    o->ctrl.cur &= ~0xF;
    o->ctrl.cur |= dir;
    if (o->unkBD0) {
        o->ctrl.cur = 0;
    }
    o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
    o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
}

/* Whether the player may be interrupted (by act/step) in its current action. */

/* likely: Char_IsMinorStepChange (medium; Player_Step sends no message for these changes) */
s32 test_actor_action_one_or_two_substate_context_admission_candidate(DrawObjFull *o, u8 act, u8 step) {
    switch (o->act[0]) {
    case 1:
        switch (o->act[1]) {
        case 0x1:
        case 0x2:
        case 0x3:
        case 0x4:
        case 0x5:
        case 0x6:
        case 0x7:
        case 0x8:
        case 0x31:
        case 0x9:
        case 0xA:
        case 0xB:
        case 0xC:
        case 0xD:
        case 0xE:
        case 0x32:
        case 0x98:
        case 0x99:
        case 0x9A:
        case 0x9B:
        case 0x9C:
        case 0x9D:
        case 0x9E:
        case 0x9F:
        case 0xA0:
        case 0xA3:
        case 0xA4:
        case 0xA5:
        case 0xA6:
        case 0xA7:
        case 0xA8:
        case 0xA9:
        case 0xAA:
        case 0xAB:
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x77:
        case 0x78:
        case 0x79:
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x4A:
        case 0x4B:
        case 0x4C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
        case 0x50:
        case 0x51:
        case 0x52:
        case 0x53:
        case 0x54:
        case 0x55:
        case 0xCD:
        case 0xD0:
        case 0xD1:
        case 0x81:
        case 0x82:
        case 0x83:
            return 1;
        }
        break;
    case 2:
        if (act == 2) {
            switch (step) {
            case 1:
                switch (o->act[1]) {
                case 2:
                    if (D_003967F4[o->unkC7C][0] == 0) {
                        return 1;
                    }
                    break;
                }
                break;
            case 5:
            case 6:
                switch (o->act[1]) {
                case 9:
                    return 1;
                case 2:
                    if (D_003967F4[o->unkC7C][0] == 0) {
                        return 1;
                    }
                    break;
                }
                break;
            }
        }
        switch (o->act[1]) {
        case 2:
            if (D_003967F4[o->unkC7C][0] == 0) {
                return 1;
            }
            break;
        case 0:
        case 1:
        case 7:
        case 5:
        case 6:
        case 10:
            return 1;
        }
        break;
    }
    return 0;
}

/* Our player, every 30 ticks while standing or walking (action 1 and these steps): the
   serialize_actor_state_message_candidate 2 message. */

/* likely: Player_SendWalkUpdate (medium; every 30 frames serialize_actor_state_message_candidate(o, 2) while walking) */
void periodically_serialize_selected_actor_substate_set_candidate(DrawObjFull *o) {
    if (D_0048BF88[0] == 0 && D_0048BF93[0] % 30 == 0 && o->kind == D_0048BF7D[0]) {
        switch (o->act[0]) {
        case 1:
            switch (o->act[1]) {
            case 0:
            case 1:
            case 0x2:
            case 0x3:
            case 0x4:
            case 0x5:
            case 0x6:
            case 0x7:
            case 0x8:
            case 0x9:
            case 0xA:
            case 0xB:
            case 0xC:
            case 0xD:
            case 0xE:
            case 0x99:
            case 0x9A:
            case 0x9B:
            case 0x9C:
            case 0x9D:
            case 0x9E:
            case 0x9F:
            case 0xA0:
            case 0x24:
            case 0x74:
            case 0x75:
            case 0x76:
            case 0x77:
            case 0x78:
            case 0x79:
            case 0x7A:
            case 0x7B:
            case 0x7C:
            case 0x4A:
            case 0x4B:
            case 0x4C:
            case 0x4D:
            case 0x4E:
            case 0x4F:
            case 0x50:
            case 0x51:
            case 0x52:
            case 0x53:
            case 0x54:
            case 0x55:
            case 0xCD:
            case 0xD0:
            case 0xD1:
            case 0x81:
            case 0x82:
            case 0x83:
                serialize_actor_state_message_candidate(o, 2);
                break;
            }
            break;
        }
    }
}

/* A player's frame: the position and angles before the move kept, controls and the action's
   step (for those we run), then the after-step, breathing and 0xBA0 & 0x80's set_paired_model_node_y_and_actor_pose_flag_by_four_modes_candidate. */
void Player_Step(DrawObjFull *o) {
    sample_actor_surface_height_type81_candidate(o);
    Char_UpdateFloor(o);
    *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
    *(Rot4 *)o->unkA0 = *(Rot4 *)&o->unk90;
    increment_actor_counter_d2c_unless_disabled(o);
    increment_actor_counter_d28_unless_disabled(o);
    if (o->type != 0 || (D_0048BF88[0] == 0 && (is_session_submode_1_or_2() != 1 || o->kind == D_0048BF7D[0]))) {
        D_0023BF14 = o->act[0];
        D_0023BF10 = o->act[1];
        func_005C41A0(o);
        Char_UpdateBleedPoison(o);
        Char_CheckDeath(o);
        Char_TakePendingHit(o);
        Player_UpdateVirus(o);
        actor_auxiliary_tick_unless_ui_or_state15(o);
        Player_UpdateDyingInfection(o);
        if (o->type == 0) {
            Char_StartReaction(o);
            Player_SetStickButtons(o);
            consume_actor_cooperation_request_kind2_candidate(o);
            if (is_locally_controlled_actor_candidate(o) == 1) {
                if (D_0048BF7E[0] == 0) {
                    jtbl_006DEC90[o->act[0]](o);
                } else {
                    Char_CheckZonesAndIdle(o);
                }
            } else {
                jtbl_006DEC90[o->act[0]](o);
            }
            if (o->act[0] != D_0023BF14 || o->act[1] != D_0023BF10 || o->act[2] == 0xFF) {
                if (o->act[2] == 0xFF) {
                    Char_SaveStart(o);
                }
                switch (o->act[0]) {
                case 3:
                case 4:
                case 5:
                    serialize_actor_state_message_candidate(o, 5);
                    break;
                default:
                    if (!test_actor_action_one_or_two_substate_context_admission_candidate(o, D_0023BF14, D_0023BF10)) {
                        serialize_actor_state_message_candidate(o, 1);
                    }
                    break;
                }
            }
            periodically_serialize_selected_actor_substate_set_candidate(o);
        }
    }
    o->unkBA0 &= ~0x800000;
    o->unkBA4 &= ~0x10100;
    if (is_session_submode_1_or_2() == 1) {
        if (o->unk1E2 == D_00306590.unk1C || D_0048BF88[0] != 0) {
            jtbl_006DECD0[o->act[0]](o);
        }
    } else {
        jtbl_006DECD0[o->act[0]](o);
    }
    o->unkBA4 &= ~0x400;
    if (o->unkBD0) {
        o->unkBA4 &= ~0x100;
    }
    Char_Breathe(o, 1.0f);
    if (o->unkBA0 & 0x80) {
        set_paired_model_node_y_and_actor_pose_flag_by_four_modes_candidate(o, 3);
    }
}

/* The reduced per-frame step: the floor, a pending event, death and the action, breathing. */
void service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(DrawObjFull *o) {
    Char_UpdateFloor(o);
    consume_actor_cooperation_request_kind2_candidate(o);
    update_command_actor_terminal_flags_then_secondary_or_FB7_dispatch_candidate(o);
    Char_Breathe(o, 1.0f);
}

/* Whether o's condition changed since its motion started (then action 1/0x62 plays the
   change; not while bleeding). */
s32 Char_CheckConditionChange(DrawObjFull *o) {
    u8 cond;

    if (o->unkBA0 & VER(0x80, 0x20)) {
        return 0;
    }
    refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
    cond = o->unkB9B;
    if (o->unkBA0 & 8) {
        cond = 3;
    }
    if (cond != o->unkB9C) {
        o->unk54A |= 0x10;
        o->act[0] = 1;
        o->act[1] = 0x62;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* A character's pending hit (unkC64 2): what hit it (unkC65) decides the reaction. */

/* likely: Char_StartPendingEvent (medium; starts the reaction the pending event 0xC64 asks for) */
s32 consume_actor_cooperation_request_kind2_candidate(DrawObjFull *o) {
    s32 k;

    if (D_0048BF60.unk28 != 0) {
        return 0;
    }
    if (o->unkC64 == 2) {
        o->unkC64 = 0;
        switch (o->unkC65) {
        case 1:
            k = (s32)Char_GetLinked(o);
            if ((D_0048BF60.unkB9 & 2) || (o->unkB9B != 2 && !(o->unkBA0 & 8)) || (o->unkBA4 & 0x10000) ||
                o->unkBD0 != 0) {
                update_cooperation_request_fields_and_optional_notify_candidate(o, k);
                return 1;
            }
            switch (o->act[0]) {
            case 1:
                switch (o->act[1]) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 0xA:
                case 0xB:
                case 0xC:
                case 0xD:
                case 0xE:
                case 0x31:
                case 0x32:
                    if (is_session_submode_1_or_2() == 1) {
                        switch (o->type) {
                        case 0:
                            o->unkC64 = 2;
                            o->unkC65 = 3;
                            o->unkC66 = Char_GetNetId((DrawObjFull *)k);
                            serialize_actor_state_message_candidate(o, 8);
                            break;
                        case 1:
                            break;
                        }
                    }
                    o->unkC64 = 0;
                    o->unkC65 = 0;
                    o->unkC66 = Char_GetNetId((DrawObjFull *)k);
                    o->unkBA0 |= 0x80000;
                    o->act[0] = 1;
                    o->act[1] = 0xAC;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                    break;
                default:
                    update_cooperation_request_fields_and_optional_notify_candidate(o, k);
                    return 1;
                }
                break;
            default:
                update_cooperation_request_fields_and_optional_notify_candidate(o, k);
                return 1;
            }
            break;
        case 2:
            o->unkBA0 &= ~0x80000;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 1);
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            return 1;
        case 3:
            if (o->unk54F == 0x16) {
                o->act[0] = 1;
                o->act[1] = 0xA1;
                o->act[2] = 2;
                o->act[3] = 0;
                Char_SaveStart(o);
                serialize_actor_state_message_candidate(o, 1);
            }
            break;
        case 4:
            if (o->unk54F == 0x16 && o->act[1] != 0xA2) {
                o->act[0] = 1;
                o->act[1] = 0xA2;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                serialize_actor_state_message_candidate(o, 1);
            }
            break;
        default:
            return 0;
        }
        if (is_locally_controlled_actor_candidate(o) == 1) {
            clear_gameplay_ui_owner_gate_and_close_candidate();
        }
        return 1;
    }
    return 0;
}

/* Death (health 0: falls, action 4), then the action's step: actions 3 and up (dying, down)
   on their own, else the usual movement. */

/* likely: Npc_Step (medium; death check then the action or the way of moving) */
void update_command_actor_terminal_flags_then_secondary_or_FB7_dispatch_candidate(DrawObjFull *o) {
    if (o->unk544 == 0) {
        switch (o->act[0]) {
        case 3:
        case 4:
        case 5:
            break;
        default:
            if (o->unkBA4 & 2) {
                o->unkBA0 |= 0x60;
                Char_DropHeldItems(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            } else {
                Char_DropHeldItems(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            }
            break;
        }
    }
    Player_StepHeldStill(o);
    Char_TakePendingHit(o);
    if (o->act[0] >= 3) {
        o->unkBA0 |= 0x100000;
        dispatch_actor_secondary_action_immediately_candidate(o);
        if (o->act[0] < 3) {
            o->wayStep = 0;
            o->unkFB9[0] = 0;
            o->unkFB9[1] = 0;
            o->unkFB9[2] = 0;
        }
        return;
    } else {
        o->unkBA0 &= ~0x100000;
        if (o->unkBA0 & 0x80000) {
            dispatch_actor_secondary_action_immediately_candidate(o);
        } else {
            Npc_StepWay(o);
        }
    }
}

/* A hit taken this frame (0x13F set): falls in a pit (kind-2 floor, 9), bleeds (status 0x80),
   or takes the damage (0x138) and reacts with action 3 (or 5 for strong hits, 0x13D >= 0x80).
   match: HitView names the fields the function reads at many offsets (one address register per FIELD otherwise); the slot's owner
   is read into `cur` before the compare so it joins the compare first. */
typedef struct {
    u8 pad115[0x115];
    u8 f115;
    u8 pad138[0x22];
    s32 f138;
    u8 pad13D[0x1];
    u8 f13D;
    u8 pad13F[0x1];
    u8 f13F;
    u8 f140;
    u8 pad143[0x2];
    u8 f143;
    u8 pad148[0x4];
    u8 f148;
    u8 f149;
    u8 pad14E[0x4];
    u16 f14E;
    u8 f150;
    u8 padC5E[0xC5E - 0x151];
    u16 fC5E;
} HitView;

void Char_TakePendingHit(DrawObjFull *o) {
    HitView *h = (HitView *)o;
    s16 hp;
    s32 id;

    if (D_0048BF60.unk28 != 0) {
        h->f13F = 0;
        return;
    }
    if (h->f13F == 0) {
        return;
    }
    h->f13F = 0;
    h->f115 |= 1;
    if (o->type == 0 && h->f150 == 2 && h->f13D == 9) {
        o->unkBA0 |= 0x40000800;
        o->unk544 = 0;
        o->unkBA0 |= 0x20;
        Char_DropHeldItems(o, 0);
        o->unk54F = 0xA0;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        h->f115 |= 1;
        serialize_actor_state_message_candidate(o, 5);
        return;
    }
    if (o->unkBA0 & 0x200008) {
        return;
    }
    if (o->type == 1 && test_first_room_owner_by_session_mode_candidate(D_0048BF60.unk1D) == 0) {
        return;
    }
    if (o->unkBD0 != 0 && h->f148 == 0) {
        return;
    }
    if (o->unkBA0 & 0x80) {
        if ((s16)h->fC5E - D_0023AE70[h->f140] <= 0) {
            h->fC5E = 1;
        } else {
            h->fC5E -= D_0023AE70[h->f140];
        }
        if (h->f13D >= 0x10) {
            h->f13D = 1;
        }
        o->act[0] = 3;
        o->act[1] = h->f13D;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        h->f115 |= 1;
        return;
    }
    if (h->f148 == 0 && is_locally_controlled_actor_candidate(o) == 1 && (D_00476DD0[h->f149 & 3].unkBA0 & 0x80)) {
        func_0034B7D0(0x25, D_00476DD0[h->f149].unkB98, 0);
    }
    if ((h->f143 & 2) && !(o->unkBA0 & 0x400000)) {
        set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(o, 1);
    }
    if ((h->f143 & 4) && !(o->unkBA0 & 0x400000)) {
        set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(o, 2);
    }
    o->unkC64 = 0;
    o->unkAB8 = 0;
    o->unkAD4 = 0;
    if (is_locally_controlled_actor_candidate(o) == 1) {
        clear_gameplay_ui_owner_gate_and_close_candidate();
    }
    if (o->type == 0 && o->act[0] == 1 && o->act[1] == 0x16) {
        if (o->type == 0) {
            id = o->kind + 1;
        } else {
            id = o->unkBB4 + 5;
        }
        {
            u16 cur = D_003967D0[o->unkC7A].owner;

            if (cur != id) {
                clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->unkC7A);
            }
        }
    }
    if (o->type == 0 && o->act[0] == 1 && o->act[1] == 0x24) {
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 1, o->unkC7F);
        release_resource_instances_with_actor_locality_gate_and_journal_candidate(o, 0, o->unkC7F);
    }
    if (o->type == 0 && o->act[0] == 2 && o->act[1] == 0xB) {
        o->unkBA0 |= 0x80000000;
        Player_PutAwayHandItem(o);
    }
    clear_actor_ba0_bit_80000(o);
    clear_nonnull_class_zero_actor_d28_word(o);
    if (h->f14E != 0) {
        adjust_actor_bac_progression_gauge_with_authority_modifier_and_cap_event_gates(o, h->f14E, 0);
    }
    if (is_locally_controlled_actor_candidate(o) == 1) {
        start_or_extend_actor_stat_notification_candidate();
    }
    func_00636F90(o);
    if (is_locally_controlled_actor_candidate(o) == 1 && !(h->f143 & 1)) {
        D_00389694[0] = 1;
    }
    if (h->f13D >= 0x80) {
        if (o->unkBA0 & 0x800000) {
            return;
        }
        if (o->unkBA0 & 0xB8) {
            return;
        }
        if (override_pending_hit_response_for_selected_54f_action_classes_candidate(o) != 0) {
            return;
        }
        o->act[0] = 5;
        o->act[1] = (s8)h->f13D - 0x80;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        memset(&FIELD(o, u8, 0xB1C), 0, 0x18);
    } else {
        hp = o->unk544;
        if (h->f138 > 0) {
            request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 3);
        }
        if (gate_actor_health_adjustment_and_refresh_remote_class_candidate(o, h->f138, 0) != 0) {
            o->unk544 = 0;
            if (override_pending_hit_response_for_selected_54f_action_classes_candidate(o) != 0) {
                return;
            }
            if (hp > 1) {
                o->unk544 = 1;
            }
            o->act[0] = 3;
            o->act[1] = h->f13D;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 5);
        } else {
            if (override_pending_hit_response_for_selected_54f_action_classes_candidate(o) != 0) {
                return;
            }
            o->act[0] = 3;
            o->act[1] = h->f13D;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 5);
        }
    }
    h->f115 |= 1;
    if (is_session_submode_1_or_2() == 1 && o->type == 1) {
        o->unkBA0 |= 0x10000000;
        serialize_actor_state_message_candidate(o, 5);
        o->unkBA0 &= ~0x10000000;
    }
}

/* The movement step of a character's current way of moving (0xFB7). */
void Npc_StepWay(DrawObjFull *o) {
    switch (o->way) {
    case 0:
        Npc_WayStand(o);
        break;
    case 1:
        Npc_WayWalkTo(o);
        break;
    case 2:
        tick_FB7_two_point_approach_using_substate_six_candidate(o);
        break;
    case 3:
        tick_FB7_three_explicit_yaw_alignment_and_control_request_completion_candidate(o);
        break;
    case 4:
        tick_FB7_four_substate_F_approach_until_full_distance_below_fifty_candidate(o);
        break;
    case 5:
        tick_FB7_five_substate_10_approach_until_full_distance_below_fifty_candidate(o);
        break;
    case 6:
        tick_FB7_six_interaction_request_and_substate_completion_candidate(o);
        break;
    case 7:
        tick_FB7_seven_reverse_point_approach_then_face_away_candidate(o);
        break;
    case 8:
        tick_FB7_eight_action_one_48_or_49_with_command_halfword_candidate(o);
        break;
    case 9:
        tick_FB7_nine_enter_action_two_and_acknowledge_dispatch_phase_candidate(o);
        break;
    case 10:
        tick_FB7_ten_action_two_refresh_then_wait_for_substate_one_candidate(o);
        break;
    case 11:
        tick_FB7_eleven_action_two_substate_seven_until_return_to_action_one_candidate(o);
        break;
    case 12:
        tick_FB7_twelve_or_fourteen_repeated_target_action_two_sequence_candidate(o);
        break;
    case 13:
        tick_FB7_thirteen_align_explicit_command_yaw_and_clear_acknowledgement_candidate(o);
        break;
    case 14:
        tick_FB7_twelve_or_fourteen_repeated_target_action_two_sequence_candidate(o);
        break;
    case 15:
        tick_FB7_fifteen_classify_command_yaw_then_point_steer_substate_six_candidate(o);
        break;
    case 16:
        break;
    }
}

/* Way 1: walking to 0xFDC (Char_GetStepToward picks the step: 3 there, 1/2 turning, 0x15 ...), then
   standing once within 20. */
void Npc_WayWalkTo(DrawObjFull *o) {
    u8 old = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, o->unkFDC, 0x600);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 4;
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        if (o->act[1] != old) {
            o->act[3] = 0;
            o->act[2] = 0;
            Char_RunKindStep(o);
        }
        break;
    case 2:
        Char_RunKindStep(o);
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, o->unkFDC, 0x600);
        if (o->act[1] == 3) {
            o->wayStep = 4;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 3;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        if (Char_GetFloorDistance(o, o->unkFDC) < 20.0f) {
            o->unkFCC = 0;
        }
        Char_TurnToward(o, 0);
        Char_RunKindStep(o);
        break;
    }
}

/* The step that turns the character toward `to`: 3 already facing it (within tol), 1 turning
   left (0xA000 and over), 2 right (under 0x6000), 0x15 turning round. */
u8 Char_GetStepToward(DrawObjFull *o, f32 *to, s16 tol) {
    u16 d = func_346C50(o->unk38, to) - o->unk92;

    if (d >= (u16)-tol || d < (u16)tol) {
        return 3;
    }
    if (d >= 0xA000) {
        return 1;
    }
    if (d < 0x6000) {
        return 2;
    }
    return 0x15;
}

/* Turns the character toward 0xFDC (mode 2: away from it), eased, at most 0x400 a frame. */
void Char_TurnToward(DrawObjFull *o, s32 mode) {
    u16 step;
    u16 target;
    s16 ds;
    u16 d;

    switch (mode) {
    case 0:
        step = 0x400;
        target = func_346C50(o->unk38, o->unkFDC);
        break;
    case 1:
        step = 0x400;
        target = func_346C50(o->unk38, o->unkFDC);
        break;
    case 2:
        step = 0x400;
        target = func_346C50(o->unk38, o->unkFDC) + 0x7FFF + 1;
        break;
    }
    d = (u32)((s16)((target - o->unk92) & 0xFFFF) *
              plFCVFcurveInterpolateHermite(flAbs((s16)(target - o->unk92)) / 32768.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
                                            0.0f));
    ds = d;
    if (flAbs(ds) < step) {
        o->unk92 += ds;
    } else if (d < 0x8000) {
        o->unk92 += (s16)step;
    } else {
        o->unk92 -= (s16)step;
    }
}

/* Runs the action's after-step (jtbl_006DECD0 by act[0]). */
void dispatch_actor_secondary_action_immediately_candidate(DrawObjFull *o) {
    jtbl_006DECD0[o->act[0]](o);
}

/* Action 0: the character appears (then the action's kind runs at once). */
void Char_ActAppear(DrawObjFull *o) {
    o->act[0]++;
    o->visible = 1;
    func_005E91A0(o);
    o->unkBA4 |= 0x8000000;
    if (o->type == 0) {
        o->unkBD0 = 0;
    }
    route_session_operation_with_two_zero_arguments(o->kind);
    Char_RunKindStep(o);
}

/* Runs the handler of the action's step (act[1], jtbl_006DED10), with status 0x200 cleared. */
void Char_RunKindStep(DrawObjFull *o) {
    o->unkBA0 &= ~0x200;
    jtbl_006DED10[o->act[1]](o);
}

/* Way 0 (standing about): after two frames, a character not busy with something (actions 3-5,
   7) goes back to standing. */
#ifdef NON_MATCHING /* branch layout of the case-1 test and delay slots */
void Npc_WayStand(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        switch (o->act[0]) {
        case 1:
            if (o->act[1] == 0) {
                break;
            }
        default:
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            Char_RunKindStep(o);
            break;
        case 3:
        case 4:
        case 5:
        case 7:
            break;
        }
        break;
    case 2:
        dispatch_actor_secondary_action_immediately_candidate(o);
        break;
    case 3:
        o->unkFCC = 0;
        break;
    }
}
#endif

/* How fast the character turns this frame (0x10000 a turn): by its action, condition and
   weapon, doubled at 30 fps; while aiming (0xBA0 & 0x2000) scaled by how far it has to turn. */
#ifdef NON_MATCHING /* close: delay slots in the action switch and the tail's returns */
s16 Char_GetTurnSpeed(DrawObjFull *o) {
    s16 sp;
    u8 cond;
    s16 t;
    f32 f;
    s16 d;
    s16 r;
    u8 w;

    cond = o->unkB9B;
    if (o->unkD90 != 0) {
        return 0;
    }
    if (o->unkBA0 & 0x18) {
        cond = 3;
    }
    if (o->unkBA0 & 0x20) {
        cond = 0;
    }
    switch (o->unk54F) {
    case 0xA:
    case 0:
        f = o->unkBA8;
        t = 0;
        break;
    case 1:
        f = 1.0f;
        t = 1;
        break;
    case 2:
        f = 1.0f;
        t = 2;
        break;
    case 3:
        f = 1.0f;
        t = 3;
        break;
    case 4:
        f = 1.0f;
        t = 4;
        break;
    case 7:
    case 0x2D:
    case 0x2F:
    case 0x2E:
        f = 1.0f;
        t = 5;
        break;
    case 0x80:
        f = o->unkBA8;
        t = 0;
        break;
    case 0x21:
        f = o->unkBA8;
        t = 6;
        break;
    case 0x22:
        f = 1.0f;
        t = 7;
        break;
    case 0x23:
        f = 1.0f;
        t = 8;
        break;
    case 0x24:
        f = 1.0f;
        t = 9;
        break;
    default:
        t = 0;
        f = 1.0f;
        break;
    }
    switch (o->unk54F) {
    default:
        w = D_006E5944[(u16)o->unkCA8].heavy;
        if (o->unkBA0 & 0x2000) {
            sp = D_006E7690[t][cond * 10 + w];
        } else {
            sp = D_006E72E0[t][cond * 10 + w];
        }
        if (o->unkBA0 & 0x80) {
            sp = D_006E76C0[t];
        }
        break;
    case 0x80:
        sp = D_006E7210[cond][D_006E5944[(u16)o->unkCA8].unk1];
        break;
    }
    if (sp & 0x8000) {
        if (o->unkBA0 & 0x2000) {
            sp = D_006E7630[sp & 0x7FFF][o->unkB98];
        } else {
            sp = D_006E7280[sp & 0x7FFF][o->unkB98];
        }
    }
    sp *= (s16)(D_00306590.unkC ? 2 : 1);
    if (!(f <= 0.0f)) {
        sp = sp * f;
    }
    if (!(o->unkBA0 & 0x2000)) {
        return sp;
    }
    if (o->unk54F == 0x80) {
        return sp;
    }
    switch (o->act[1]) {
    case 4:
    case 5:
    case 7:
    case 8:
        if (o->unk1E4 < FIELD(o, f32, 0x1EC)) {
            sp *= 2;
        }
        break;
    }
    switch (o->act[1]) {
    case 9:
    case 10:
    case 11:
        if (flAbs(o->unkBCE - 0x8000 - o->unk92) <= sp) {
            sp = flAbs(o->unkBCE - 0x8000 - o->unk92);
        }
        return sp;
    }
    d = o->unkBCE - o->unk92;
    if (d == -0x8000) {
        d = 0x7FFF;
    }
    r = flAbs(d);
    if (r < sp) {
        sp = r;
    } else if (r > 0x6000) {
        sp *= 4;
    } else if (r > 0x4000) {
        sp *= 2;
    }
    return sp;
}
#endif

/* Kind 1/2 of action 1: turning on the spot (act[1] 1 one way, else the other). */
void Char_StepTurn(DrawObjFull *o) {
    s16 m;

    o->unkBA4 |= 0x100;
    if (Char_TakeMotionChange(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->act[1] == 1) {
        o->unk92 -= Char_GetTurnSpeed(o);
    } else {
        o->unk92 += Char_GetTurnSpeed(o);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->unkBA8 = 1.0f;
        if (o->unkBA0 & 8) {
            o->unkBA8 = 1.0f;
        }
        if (o->unkBA0 & 0x80) {
            o->unkBA8 = D_00239DFC;
        }
    case 1:
        o->act[2]++;
        if (!(o->unkBA0 & 0x2000)) {
            or_primary_animation_track_flags_82(o);
            switch (o->unk520) {
            case 0x2003:
                m = 0x2003;
                break;
            case 0x2004:
                m = 0x2004;
                break;
            default:
                m = 0x2003;
                break;
            }
            if (o->unk520 != m) {
                Char_StartMotion(o, m, Char_GetMotionLoopFrame(o, m, 0), 14.0f);
                activate_actor_animation_track_banks(o);
            } else {
                tick_actor_animation_tracks_candidate(o, o->unkBA8);
                activate_actor_animation_track_banks(o);
            }
        } else {
            tick_actor_animation_tracks_candidate(o, o->unkBA8);
        }
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    case 0xFF:
    default:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 12.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* How far pos is from o. */
f32 Char_GetDistance(DrawObjFull *o, f32 *pos) {
    f32 d[3];

    d[0] = pos[0] - o->unk38[0];
    d[1] = pos[1] - o->unk38[1];
    d[2] = pos[2] - o->unk38[2];
    return flvecCalcLength(d);
}

/* How far pos is from o across the floor (the height left out). */
f32 Char_GetFloorDistance(DrawObjFull *o, f32 *pos) {
    Vec3 d;
    f32 *p = &d.x;

    p[0] = pos[0] - o->unk38[0];
    p[1] = pos[1] - o->unk38[1];
    p[2] = pos[2] - o->unk38[2];
    d.y = 0.0f;
    return flvecCalcLength(p);
}

/* The character 0xC66 names (a player's number, or with 0x8000 func_00634C00's); NULL for 0xFFFF. */
DrawObjFull *Char_GetLinked(DrawObjFull *o) {
    DrawObjFull *r = NULL;
    u16 h = o->unkC66;

    if (h == 0xFFFF) {
        return r;
    }
    switch ((s32)(h & 0x8000) >> 15) {
    case 0:
        r = &D_00476DD0[h & 0x7FFF];
        break;
    case 1:
        r = func_00634C00(h & 0x7FFF);
        break;
    }
    return r;
}

/* o's identity for the network: a player's number, or an NPC's model + 1 with bit 0x8000. */
u16 Char_GetNetId(DrawObjFull *o) {
    switch (o->type) {
    case 0:
        return o->kind;
    case 1:
        return o->unkBB4 | 0x8000;
    }
}

/* Whether the floor 30 ahead of o (50 up; behind it when it moves backwards, 0x4EC < 0) is of
   kind 1; out gets the point. */
u8 Char_IsFloorKind1Ahead(DrawObjFull *o, f32 *out) {
    u8 kind;
    u8 r = 0xFF;

    out[0] = 0.0f;
    out[1] = 50.0f;
    out[2] = 30.0f;
    if (!(*(f32 *)&o->unk4E4[2] < 0.0f)) {
        flvecRotY(out, D_00239D30 * (s32)(u16)o->unk92 / 65536.0f);
    } else {
        flvecRotY(out, D_00239D30 * (s32)((o->unk92 + 0x7FFF + 1) & 0xFFFF) / 65536.0f);
    }
    out[0] += o->unk38[0];
    out[1] += o->unk38[1];
    out[2] += o->unk38[2];
    Coll_GetFloorHeight(out, &kind, 1);
    if (kind == 1) {
        r = 1;
    }
    Coll_GetFloorHeight(out, &kind, 0xFF);
    return r;
}

/* Starts walk motion n (0-2) unless it already plays (act[2] = 1), carrying the frame over when
   the walk kind is the same; on a floor of another kind (or while walk motion 0x2010-0x2015
   plays) it uses the first condition's motion. */
#ifdef NON_MATCHING /* the original leaves nops in two branch delay slots; the jump table's addi */
void Char_StartWalkMotion(DrawObjFull *o, u8 n) {
    f32 frame;
    u8 kind;
    u8 r;
    u16 *id;
    f32 tmp[4];

    if (o->act[2] == 0xFF) {
        return;
    }
    r = Char_IsFloorKind1Ahead(o, tmp);
    switch (n) {
    case 0:
        kind = 1;
        break;
    case 1:
        kind = 2;
        break;
    case 2:
        kind = 3;
        break;
    }
    if (r == 1) {
        id = &D_006E7C10[classify_actor_yaw_relative_to_queried_surface_up_axis_projection_candidate(o) & 3][n];
        if (o->unk520 == *id) {
            o->act[2] = 1;
            return;
        }
        if (o->unk54F == kind) {
            frame = Char_MapFrameToMotion(o, *id, 0);
            *(MotLayer32 *)((u8 *)o + 0x364) = *(MotLayer32 *)((u8 *)o + 0x1E4);
            copy_matching_model_component_parameters_into_instance_component_bank_candidate(o, 0);
        } else {
            frame = 0.0f;
            memset((u8 *)o + 0x364, 0, 0x20);
        }
        o->unkBA8 = 1.0f;
        o->unkBA8 *= o->unkBC0;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, *id, frame, 30.0f);
        activate_actor_animation_track_banks(o);
        o->unk54F = kind;
        o->act[2] = 2;
        return;
    }
    switch (o->unk520) {
    case 0x2010:
    case 0x2011:
    case 0x2012:
    case 0x2013:
    case 0x2014:
    case 0x2015:
        id = &D_006E7C10[0][n];
        frame = Char_MapFrameToMotion(o, *id, 0);
        *(MotLayer32 *)((u8 *)o + 0x364) = *(MotLayer32 *)((u8 *)o + 0x1E4);
        copy_matching_model_component_parameters_into_instance_component_bank_candidate(o, 0);
        o->unkBA8 = 1.0f;
        o->unkBA8 *= o->unkBC0;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, *id, frame, 30.0f);
        activate_actor_animation_track_banks(o);
        o->unk54F = kind;
        o->act[2] = 2;
        break;
    }
}
#endif

/* Action 1, steps 3-5: walking (turning left 4, right 5), its motion 0x2003 at the walking speed. */
void Char_StepWalk(DrawObjFull *o) {
    f32 start = 0.0f;
    u8 r;
    f32 tmp[4];

    if (Char_TakeMotionChange(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, start, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[1]) {
    case 3:
    case 4:
    case 5:
        o->unkBA4 |= 0x100;
        break;
    }
    switch (o->act[1]) {
    case 3:
        break;
    case 4:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    case 5:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    }
    r = Char_IsFloorKind1Ahead(o, tmp);
    Char_StartWalkMotion(o, 0);
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (r != 1) {
            switch (o->unk54F) {
            case 3:
            case 4:
                Char_StepWalkLayer(o);
                start = Char_GetStrideFrame(o, 0x2003);
                break;
            }
        }
        o->unk54F = 1;
        o->unkD10[0] = 1;
        if (o->unk520 != 0x2003) {
            Char_StartMotion(o, 0x2003, start, 10.0f);
        }
        break;
    case 1:
        if (r != 1 && o->unk520 != 0x2003) {
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            Char_StartMotion(o, 0x2003, 0.0f, 10.0f);
        }
        o->act[2]++;
        o->unk54F = 1;
        o->unkD10[0] = 1;
        switch (o->act[1]) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            Char_ClearStart(o);
            break;
        }
        activate_actor_animation_track_banks(o);
        o->unkBA8 = 1.0f;
        if (o->unkBA0 & 0x80) {
            o->unkBA8 *= D_00239DFC;
        }
        o->unkBA8 *= o->unkBC0;
    case 2:
        Char_StepWalkLayer(o);
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        break;
    case 0xFF:
    default:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
    Char_TakeStepMove(o);
}

/* Action 1, step 0x15 (?): turning round on the spot (motion 0x200A, then 0x200B), then
   standing. */
void Char_StepTurnRound(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    o->unkBA4 |= 0x100;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 5;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->unkBA8 = 1.0f;
        Char_StartMotion(o, 0x200A, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            Char_StartMotion(o, 0x200B, 0.0f, 0.0f);
            o->unk92 += 0x8000;
            o->act[2]++;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 12.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    }
}

void Char_StepRun(DrawObjFull *o) {
    f32 start = 0.0f;
    u8 r;
    f32 tmp[4];

    o->unkBA4 |= 0x100;
    if (Char_TakeMotionChange(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, start, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[1]) {
    case 6:
    case 7:
    case 8:
        o->unkBA4 |= 0x100;
        break;
    }
    switch (o->act[1]) {
    case 6:
        break;
    case 7:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    case 8:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    }
    r = Char_IsFloorKind1Ahead(o, tmp);
    Char_StartWalkMotion(o, 2);
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (r != 1) {
            switch (o->unk54F) {
            case 1:
                Char_StepWalkLayer(o);
                start = Char_GetStrideFrame(o, 0x2005);
                break;
            }
        }
        o->unk54F = 3;
        o->unkD10[0] = 2;
        if (o->unk520 != 0x2005) {
            if (o->unkB98 == 0 && o->unk520 != 0x2003 && start < 1.0f) {
                or_primary_animation_track_flags_82(o);
                Char_StartMotion(o, 0x2005, start, -10.0f);
            } else {
                Char_StartMotion(o, 0x2005, start, 10.0f);
            }
        }
        break;
    case 1:
        if (r != 1 && o->unk520 != 0x2005) {
            Char_StartMotion(o, 0x2005, 0.0f, 10.0f);
        }
        o->act[2]++;
        o->unk54F = 3;
        o->unkD10[0] = 2;
        switch (o->act[1]) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            Char_ClearStart(o);
            break;
        }
        o->unkBA8 = 1.0f;
        if (o->unkBA0 & 0x80) {
            o->unkBA8 *= D_00239DFC;
        }
        o->unkBA8 *= o->unkBC0;
        activate_actor_animation_track_banks(o);
    case 2:
        Char_StepWalkLayer(o);
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        break;
    case 0xFF:
    default:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
    Char_TakeStepMove(o);
}

#ifdef NON_MATCHING /* first draft; 73 instructions differ (original: 204) */

/* Per character: the frame ranges of one motion and where they carry over to in another. */
typedef struct {
    s16 *ranges; /* (from, to) frame pairs: a range in the old motion, then its new frames */
    s32 n;
} PhaseMap;

extern PhaseMap *D_006EFA60[4][4]; /* fine and caution, by walking/running motion pair */

extern PhaseMap *D_00719F00[4][4]; /* danger */

f32 Char_GetMotionEndFrame(DrawObjFull *o, u16 id, s32 c);

/* The frame a switch to motion (0x2003, 0x2005, 0x2010, 0x2013) starts on, keeping the stride's
   phase from the current one; else Char_MapFrameToMotion's. */
f32 Char_GetStrideFrame(DrawObjFull *o, u16 motion) {
    MotLayers *l = (MotLayers *)o;
    f32 f = 0.0f;
    s32 from;
    s32 to;
    PhaseMap *m;
    s16 *r;
    s32 i;

    if (o->unkCA8 != 0 && D_006E5940[(u16)o->unkCA8].unk4 != 0) {
        return Char_MapFrameToMotion(o, motion, 0);
    }
    switch (o->unk520) {
    case 0x2003:
        from = 0;
        break;
    case 0x2005:
        from = 1;
        break;
    case 0x2010:
        from = 2;
        break;
    case 0x2013:
        from = 3;
        break;
    default:
        return Char_MapFrameToMotion(o, motion, 0);
    }
    switch (motion) {
    case 0x2003:
        to = 0;
        break;
    case 0x2005:
        to = 1;
        break;
    case 0x2010:
        to = 2;
        break;
    case 0x2013:
        to = 3;
        break;
    default:
        return Char_MapFrameToMotion(o, motion, 0);
    }
    switch (o->unkB9B) {
    case 0:
    case 1:
        m = D_006EFA60[0][to + from * 4];
        break;
    case 2:
        m = D_00719F00[0][to + from * 4];
        break;
    case 3:
    default:
        return Char_MapFrameToMotion(o, motion, 0);
    }
    if (m == NULL) {
        return Char_MapFrameToMotion(o, motion, 0);
    }
    m += o->unkB98;
    if (m->ranges == NULL) {
        return Char_MapFrameToMotion(o, motion, 0);
    }
    for (i = 0; i < m->n; i += 2) {
        r = &m->ranges[i * 2];
        if (!(l->frame0 < r[0]) && l->frame0 < r[1]) {
            f = r[2] + (l->frame0 - r[0]) / (r[1] - r[0]) * (r[3] - r[2]);
        }
    }
    if (f == 0.0f) {
        return Char_MapFrameToMotion(o, motion, 0);
    }
    if (f <= Char_GetMotionEndFrame(o, motion, 0)) {
        return f;
    }
    return Char_MapFrameToMotion(o, motion, 0);
}
#endif

/* Steps an extra motion layer along with the main one (twice as fast with D_30659C set). */
void Char_StepWalkLayer(DrawObjFull *o) {
    MotLayers *l = (MotLayers *)o;
    f32 tmp[4];
    f32 len;
    f32 k;
    s32 a;

    if (Char_IsFloorKind1Ahead(o, tmp) == 1) {
        len = l->len;
        if (len != 0.0f && (l->flags0 & 8)) {
            k = 1.0f;
            if (D_30659C[0]) {
                k *= 2.0f;
            }
            advance_animation_track_frame_and_boundary_flags(&l->frame, k * (o->unkBA8 * (len / l->len0)));
            a = **(s32 **)((u8 *)o->model + 4);
            if (a != 0) {
                func_192BD0(l->frame, a, 0);
                flCalcTransVelocity(l->frame - o->unkBA8 * (k * (l->len / l->len0)), l->frame, l->root,
                                    *(void **)((u8 *)o->model + 0xA24));
                (*(s32 **)((u8 *)o->model + 0xA24))[0x70 / 4] = 0;
                (*(s32 **)((u8 *)o->model + 0xA24))[0x74 / 4] = 0;
                (*(s32 **)((u8 *)o->model + 0xA24))[0x78 / 4] = 0;
            }
        }
    }
}

/* Another chain of the action checks (cf. actor_action_one_primary_state06_priorities): 1 once one starts. */
s32 actor_action_one_primary_states_01_02_priorities(DrawObjFull *o) {
    if (o->type == 0 && enter_substate_b7_from_flag80_and_f78_bit20(o) != 0) {
        return 1;
    }
    if (Char_CheckConditionChange(o) != 0) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o) != 0) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o) != 0) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_dcf0(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckWalk(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && transition_directional_substate_from_f78_edge_bits_candidate(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && set_actor_phase_ff_when_f80_turn_bits_released(o) != 0) {
        return 1;
    }
    return 0;
}

/* Another chain of the action checks (cf. actor_action_one_primary_state06_priorities). */
s32 actor_action_one_primary_state03_priorities(DrawObjFull *o) {
    if (o->type == 0 && enter_substate_b7_from_flag80_and_f78_bit20(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 0)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_dcf0(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckWalkTurn(o)) {
        return 1;
    }
    return 0;
}

/* Another chain of the action checks (cf. actor_action_one_primary_state06_priorities). */
s32 actor_action_one_primary_states_04_05_priorities(DrawObjFull *o) {
    if (o->type == 0 && enter_substate_b7_from_flag80_and_f78_bit20(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 0)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_dcf0(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckWalkTurn(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckResumeWalk(o)) {
        return 1;
    }
    return 0;
}

/* A shorter chain of the action checks (cf. Char_CheckStandActions): 1 once one starts. */
s32 actor_action_one_primary_state06_priorities(DrawObjFull *o) {
    if (o->type == 0 && enter_substate_b7_from_flag80_and_f78_bit20(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckStopTurn(o)) {
        return 1;
    }
    return 0;
}

/* Another chain of the action checks (cf. actor_action_one_primary_state06_priorities). */
s32 actor_action_one_primary_states_07_08_priorities(DrawObjFull *o) {
    if (o->type == 0 && enter_substate_b7_from_flag80_and_f78_bit20(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckStopTurn(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckResumeRun(o)) {
        return 1;
    }
    return 0;
}

/* Always 1. */
s32 return_one_actor_action_admission_stub(DrawObjFull *o) {
    return 1;
}

/* Walking: turning (0x8 left, 0x4 right: action 1's step from the floor's step set) unless
   0xBA0 & 0x2000 (then Char_CheckTurn for players); else carrying on (return_one_actor_action_admission_stub). */
s32 Char_CheckWalkTurn(DrawObjFull *o) {
    u32 c = o->ctrl.cur;
    u8 k;

    if (!(c & 1)) {
        switch (o->unk54F) {
        case 3:
        case 1:
        case 2:
        case 4:
            k = 0;
            break;
        case 0x2E:
        case 0x2F:
            k = 2;
            break;
        case 0x22:
        case 0x24:
        case 0x23:
            k = 1;
            break;
        default:
            k = 0;
            break;
        }
        if (!(o->unkBA0 & 0x2000)) {
            if (c & 8) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[k].s[1];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
            if (c & 4) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[k].s[2];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
        } else if (o->type == 0 && Char_CheckTurn(o, 0)) {
            return 1;
        }
        if (!return_one_actor_action_admission_stub(o)) {
            return 0;
        }
        o->act[2] = 0xFF;
        return 1;
    }
    return 0;
}

/* With 0x1 held: walking (action 1, step 3). */
s32 Char_CheckResumeWalk(DrawObjFull *o) {
    if (o->ctrl.cur & 1) {
        o->act[0] = 1;
        o->act[1] = 3;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* With 0x1 held: running (action 1, step 6). */
s32 Char_CheckResumeRun(DrawObjFull *o) {
    if (o->ctrl.cur & 1) {
        o->act[0] = 1;
        o->act[1] = 6;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Turning on the spot from the controls (0x8 left, 0x4 right: action 1's step from the floor's
   step set); with 0x1 held, backing (step 3) unless 0x10. */
s32 Char_CheckStopTurn(DrawObjFull *o) {
    u32 c = o->ctrl.cur;
    u8 k;

    if (!(c & 1)) {
        switch (o->unk54F) {
        case 3:
        case 1:
        case 2:
        case 4:
            k = 0;
            break;
        case 0x2E:
        case 0x2F:
            k = 2;
            break;
        case 0x22:
        case 0x24:
        case 0x23:
            k = 1;
            break;
        default:
            k = 0;
            break;
        }
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[k].s[1];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[k].s[2];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        } else {
            o->act[2] = 0xFF;
            return 1;
        }
    } else if (!(c & 0x10)) {
        o->act[0] = 1;
        o->act[1] = 3;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Starts action 1 step s[1] / s[2] of set when its button (8 / 4) is pressed. */
s32 transition_directional_substate_from_f78_edge_bits_candidate(DrawObjFull *o, u8 set) {
    if (o->ctrl.pressed & 8) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[1];
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->ctrl.pressed & 4) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[2];
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* With neither button (4, 8) held: the action's sub-step to 0xFF, and 1. */
s32 set_actor_phase_ff_when_f80_turn_bits_released(DrawObjFull *o) {
    if (!(o->ctrl.cur & 0xC)) {
        o->act[2] = 0xFF;
        return 1;
    }
    return 0;
}

/* Whether a player (not an NPC) is in Char_CheckZonesAndIdle's state. */
s32 actor_action_one_primary_state16_control_transition_adapter(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    return 0;
}

/* Action 1/0x16: picking up item unkC7A (Char_StartPickUp): (0-2) the motion for its height (or a
   carried one's), (3) until the frame it's taken, then asks for it (online: the server answers
   in unkB34, 4), (5) partners wait and take it (execute_single_inventory_admission_result_candidate), players until pickup_confirmation_ui_service says,
   (6) the rest of the motion, (7) back to standing. */
#ifdef NON_MATCHING /* a first draft (508 vs 526): the finishing block is shared in the original, registers differ */
void Char_StepPickUp(DrawObjFull *o) {
    u8 cond = o->unkB9B;
    u8 own;
    DrawObjFull *q;

    if (o->unkBA0 & 8) {
        cond = 3;
    }
    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (o->unkBA4 & 0x400) {
        if (o->kind == D_0048BF60.unk1D) {
            if (o->kind + 1 != (u16)D_003967D0[o->unkC7A].owner) {
                clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->unkC7A);
            }
            o->unkC64 = 0;
            if (o->act[2] == 0) {
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                serialize_actor_state_message_candidate(o, 1);
                PICKUP_DONE(o);
                return;
            }
            o->act[2] = 6;
            serialize_actor_state_message_candidate(o, 1);
        }
    }
    if (Char_TakeMotionChange(o) != 0) {
        PICKUP_DONE(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 9;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkE = D_00306590.unkC != 0 ? 900 : 1800;
        if (o->type == 0 && is_idle() == 1 && o->isNpc != 0) {
            o->unkE = D_00306590.unkC != 0 ? 15 : 30;
        }
        /* fall through */
    case 1:
        o->act[2]++;
        /* fall through */
    case 2:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        or_primary_animation_track_flags_82(o);
        if ((u16)D_003967D0[o->unkC7A].owner != 0) {
            o->unkC79 = 2;
            Char_StartMotion(o, 0x2036, 0.0f, 10.0f);
            o->act[3] = 5;
        } else {
            Char_StartMotion(o, D_006E77E0[o->unkC79], 0.0f, 10.0f);
            o->act[3] = o->unkC79;
        }
        if (o->type == 1) {
            o->act[2] = 6;
        }
        break;
    case 3:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, D_006E76F0[o->unkB99][cond][o->act[3]], o->unkBA8) != 0) {
            o->act[2]++;
            o->unkC = D_00306590.unkC != 0 ? 600 : 1200;
            if (is_session_submode_1_or_2() == 1) {
                if (o->kind == D_0048BF60.unk1D) {
                    clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 1, o->unkC7A);
                } else {
                    o->act[2]++;
                }
            } else {
                o->act[2]++;
            }
        }
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        break;
    case 4:
        if (is_session_submode_1_or_2() != 1) {
            break;
        }
        own = (u8)D_003967D0[o->unkC7A].owner;
        if (own != 0 && own != o->kind + 1) {
            if (own < 5) {
                if (D_00476DD0[own - 1].unk54F != 0x15) {
                    o->act[2] = 6;
                    serialize_actor_state_message_candidate(o, 1);
                    if (is_idle() == 1) {
                        o->unkB34 = 0;
                        ItemSlot_Release(o->unkC7A, o->kind);
                    }
                    break;
                }
            } else {
                q = func_00651300(own - 1);
                if (q == NULL || q->unk54F != 0x15) {
                    o->act[2] = 6;
                    serialize_actor_state_message_candidate(o, 1);
                    if (is_idle() == 1) {
                        o->unkB34 = 0;
                        ItemSlot_Release(o->unkC7A, o->kind);
                    }
                    break;
                }
            }
        }
        if (o->unkB34 != 0 && o->unkB35 != o->unkDA7) {
            o->unkB34 = 0;
        }
        if (o->unkB34 == 1) {
            o->unkB34 = 0;
            o->act[2] = 5;
            break;
        }
        if (--o->unkC == 0 || o->unkB34 == 2) {
            o->unkB34 = 0;
            o->act[2] = 6;
            if (o->unkC == 0) {
                clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->unkC7A);
            }
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    case 5:
        o->unk31[1] = 0;
        if (is_idle() == 1 && o->isNpc != 0) {
            if (o->unkE != 0) {
                o->unkE--;
                break;
            }
            o->act[2]++;
            if ((s8)execute_single_inventory_admission_result_candidate(o, o->unk1090, o->unk1094, o->unk1095) == 0) {
                clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->unk1090);
            }
            break;
        }
        if (o->kind != D_0048BF60.unk1D) {
            break;
        }
        if (o->unkE != 0) {
            o->unkE--;
        }
        if (o->unkE == 0) {
            o->ctrl.pressed = 0x10;
            o->ctrl.prev[0] = 0;
        }
        own = (u8)D_003967D0[o->unkC7A].owner;
        if (own != 0 && D_00476DD0[own - 1].unk54F != 0x15) {
            o->ctrl.pressed = 0x10;
            o->ctrl.prev[0] = 0;
        }
        if (pickup_confirmation_ui_service(o, 0) != 0) {
            o->act[2]++;
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    case 6:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, D_006E77E0[o->act[3]], D_006E76F0[o->unkB99][cond][o->act[3]], 10.0f);
        o->unk31[1] = 0;
        if ((s8)tick_actor_animation_tracks_candidate(o, o->unkBA8) <= 0) {
            break;
        }
        /* fall through */
    case 7:
        PICKUP_DONE(o);
        break;
    }
}
#endif

/* The same check as actor_action_one_primary_state16_control_transition_adapter (another action's). */
s32 actor_category_zero_transition_predicate(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    return 0;
}

/* Each frame: the item in the owner's hand stays hidden (unk1 0) until the time's up or it's no
   longer taking it (motion 0x17), then shows again and the task ends. */
void Task_HideTakenItem(HandTask *t) {
    DrawObjFull *o = t->owner;
    ItemObj *g;

    if (--t->timer < 0) {
        t->state = 0xFF;
    }
    if (o->unk54F != 0x17) {
        t->state = 0xFF;
    }
    if (o->unkC7C == 0) {
        t->state = 0xFF;
    }
    g = D_003967D0[o->unkC7C].obj;
    if (g == NULL) {
        t->state = 0xFF;
    }
    if (t->state == 0xFF) {
        if (g != NULL) {
            g->unk1 = 1;
        }
        func_005436F0(t);
    } else if (g != NULL) {
        g->unk1 = 0;
    }
}

/* Action 1/0x2F: taking item unkC7F in hand (Char_StartUseItem): (0) the motion, the item into the
   hand (or put away if it's the one held), its effect's frames; (1) until the motion ends, then
   standing (or action 0x40 if asked). */
#ifdef NON_MATCHING /* first draft; 60 instructions differ (original: 182) */
void Char_StepTakeInHand(DrawObjFull *o) {
    s16 *e;
    s32 n;

    o->unk54A |= 0xC;
    if (Char_TakeMotionChange(o) != 0) {
        PICKUP_DONE(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x17;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        Char_StartMotion(o, 0x2055, 0.0f, 10.0f);
        if (is_session_submode_1_or_2() == 1 && o->kind != D_0048BF60.unk1D) {
            break;
        }
        if (o->unkC7F == 0) {
            break;
        }
        if (o->unkC7C != 0) {
            if (o->unkC7C == o->unkC7F) {
                ItemSlot_PutAway(o->unkC7C);
                o->unkC7C = 0;
                o->unkCA8 = 0;
                break;
            }
            ItemSlot_PutAway(o->unkC7C);
        }
        o->unkC7C = o->unkC7F;
        if (o->type == 0) {
            n = o->kind + 1;
        } else {
            n = o->unkBB4 + 5;
        }
        D_003967D0[o->unkC7C].owner = n;
        ItemSlot_ShowInHand(o->unkC7C);
        o->unkCA8 = Char_GetHeldWeaponKind(o);
        e = create_callback_task(o, Task_HideTakenItem);
        if (e != NULL) {
            if (D_00306590.unkC != 0) {
                n = o->unkB9B == 2 ? 0x22 : 0x1A;
                e[6] = n / 2;
            } else {
                e[6] = o->unkB9B == 2 ? 0x22 : 0x1A;
            }
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        if (*(f32 *)&o->unk204[0] < *(f32 *)&o->unk204[4]) {
            break;
        }
        Char_StartMotion(o, 0x2051, 0.0f, 20.0f);
        if (o->act[3] == 0x40) {
            o->act[0] = 1;
            o->act[1] = 0x40;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
}
#endif

/* In motion 0x200B from frame 6 on: the action checks (cf. actor_action_one_primary_state06_priorities). */
s32 actor_action_one_primary_state15_motion200b_priorities(DrawObjFull *o) {
    if (o->unk520 != 0x200B) {
        return 0;
    }
    if (o->unk1E4 < 6.0f) {
        return 0;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_fb70(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_fb80(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_dcf0(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckWalk(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    return 0;
}

/* The action button's requests (unkC78, unkC74) when o may act: a reaction pending, online
   select_nearby_eligible_related_actor_and_record_request_candidate's, Char_DoZoneAction's (3), a pick-up (1: action 1/0x16) or 3, then the things to
   open or push (unkC75 1: action 0x36, 2: 0x37, told to the server). 1 if one was taken. */
s32 Char_CheckActionButton(DrawObjFull *o) {
    s32 a;
    u8 k;

    if (o->unkBA0 & 0x3E8) {
        return 0;
    }
    if (o->unk544 == 0) {
        return 0;
    }
    switch (o->unk54F) {   /* match: a switch gives the original's branch to the next instruction */
    case 0x1A:
        k = 0;
        break;
    default:
        k = 1;
        break;
    }
    Char_TouchZones(o, k, 0);
    if (o->unkBA0 & 0x4000) {
        Char_TouchZones(o, 2, 0);
    }
    if (o->unkAD4 != 0) {
        o->unkAB8 = 0;
        o->unkC78 = 0;
        o->unkC74 = 0;
        return 1;
    }
    if (o->type == 0 && is_locally_controlled_actor_candidate(o) == 1 && (a = select_nearby_eligible_related_actor_and_record_request_candidate(o)) != 0) {
        start_substate_a1_and_publish_related_actor_request_candidate(o, a);
        o->unkAB8 = 0;
        o->unkC78 = 0;
        o->unkC74 = 0;
        return 1;
    }
    if (Char_DoZoneAction(o, 0) != 0) {
        o->unkC78 = 0;
        o->unkC74 = 0;
        serialize_actor_state_message_candidate(o, 3);
        return 1;
    }
    if (o->type == 0) {
        if (!(o->unkBA0 & 0x80) && o->isNpc == 0) {
            switch (o->unkC78) {
            case 1:
                o->unkC78 = 0;
                o->unkC74 = 0;
                if (o->act[1] == 0x1A) {
                    o->act[2] = 0x1E;
                } else {
                    o->act[0] = 1;
                    o->act[1] = 0x16;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                }
                serialize_actor_state_message_candidate(o, 4);
                return 1;
            case 3:
                o->unkC78 = 0;
                o->unkC74 = 0;
                request_mode2_spk_text_with_sixty_lifetime_and_priority_one(0xD);
                return 1;
            }
        } else {
            o->unkC78 = 0;
        }
    } else {
        o->unkC78 = 0;
    }
    if (o->unkC74 == 1) {
        o->unkC74 = 0;
        if (o->unkBA0 & 0x88) {
            return 0;
        }
        switch (o->unkC75) {
        case 1:
            if (is_session_submode_1_or_2() == 0 && (s8)derive_room_grid_object_entry_half_height_and_conditionally_count_candidate(o->unkCB0, o) == 0) {
                break;
            }
            o->act[0] = 1;
            o->act[1] = 0x36;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            o->act[3] = o->unkC76;
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 5, o->unkCB0);
            serialize_actor_state_message_candidate(o, 1);
            break;
        case 2:
            if (is_session_submode_1_or_2() == 0 && (s8)derive_room_grid_object_exit_half_height_and_conditionally_uncount_candidate(o) == 0) {
                break;
            }
            o->act[0] = 1;
            o->act[1] = 0x37;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            o->act[3] = o->unkAC8 >> 8;
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 6, o->unkCB0);
            serialize_actor_state_message_candidate(o, 1);
            break;
        }
        return 1;
    }
    return 0;
}

/* Going through a door (collision_proxy_classify_kind_zero_room_mask_contact_and_publish_target_candidate set it up): (0) stands where it should,
   (1-3) Char_StepToDoorSpot until (4) the door motion (D_006E78F0 by unkAB9), (5) its root moves
   start, (6) until the door opens (select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate) and the motion's done (then it's moved by the
   root moves, Char_StartColorFade), (7) the room change (online the partner waits, execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate),
   then standing. */
#ifdef NON_MATCHING /* first draft; File 1: 191 instructions differ (original: 376), File 2: 192 instructions differ (original: 376) */
void Char_StepDoor(DrawObjFull *o) {
    f32 m[16];
    f32 v[4];

    o->unk54A |= 0xD;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x38;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = o->unkAC8;
        Char_StepToDoorSpot(o, 1);
        return;
    default:
        if (Char_StepToDoorSpot(o, 1) != 0) {
            o->act[2] = 4;
            o->unk54F = 10;
        }
        break;
    case 4:
        o->act[2]++;
        o->unk54F = 10;
        o->unk38[0] = o->unkC34[0];
        o->unk38[1] = o->unkC34[1];
        o->unk38[2] = o->unkC34[2];
        o->unk92 = o->unkC4C;
        o->unkBA8 = 1.0f;
        or_primary_animation_track_flags_82(o);
        if (o->unk520 == 0x201C || o->unk520 == 0x201B) {
            Char_StartMotion(o, D_006E78F0[o->unkAB9].motion, 0.0f, -10.0f);
        } else {
            Char_StartMotion(o, D_006E78F0[o->unkAB9].motion, 0.0f, 2.0f);
        }
        if (o->unkABA != 0 && o->type == 0) {
            request_room_owner_by_session_mode_candidate(o->kind);
        }
        o->unkBA0 |= 0x10000;
        break;
    case 5:
        o->act[2]++;
        o->unkC40[0] = 0;
        o->unkC40[1] = 0;
        o->unkC40[2] = 0;
        DOOR_ROOT(o);
        break;
    case 6:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, D_006E78F0[o->unkAB9].frame[o->unkB99], o->unkBA8) != 0) {
            select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(o, o->unkABB);
        }
        if (o->type == 0 && animation_event_crosses_frame_candidate_00543460(o, 0, D_006E78F0[o->unkAB9].open, o->unkBA8) != 0) {
            set_actor_flag_10000_and_local_status_byte_on_authority_candidate(o);
        }
        if ((s8)tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            flmatInit(m);
            func_00340310(0, o->unk92, 0, (Mat44 *)m);
            flvecApplyMat33(v, o->unkC40, m);
            o->unk38[0] += v[0];
            o->unk38[1] += v[1];
            o->unk38[2] += v[2];
            o->act[2]++;
            Char_StartColorFade(o, 0xFF, D_00306590.unkC != 0 ? 15 : 30);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            break;
        }
        DOOR_ROOT(o);
        break;
    case 7:
        if (is_idle() == 1 && o->type == 0) {
            if (o->unkCF0 == 0) {
                execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(o);
            }
            break;
        }
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}
#endif

#ifdef NON_MATCHING /* first draft; File 1: 423 instructions differ (original: 583), File 2: 449 instructions differ (original: 510) */

/* Getting o to the spot (unkC34) and heading (unkC4C) before a door's motion (how: 0 walking,
   1 ..., 2 / 3 other motions): turning on the spot if it's near (0xF2: in unk12 frames), else
   turning towards it (0xF0) and walking there (0xF1); 1 once it's there (0xF3). */
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how) {
    f32 d[3];
    f32 a[3];
    f32 b[3];
    CmMotRef ref;
    CmMotInfo info;
    f32 sp;
    f32 t;
    f32 n;
    s16 h;
    s32 sgn;
    s8 r;

    if (D_00306590.unkC != 0) {
        sp = 2.0f;
    } else {
        sp = 1.0f;
    }
    o->unk54A |= 0x4000;
    o->unk54A &= ~2;
    if (how == 1 || (o->unkBA0 & 0x80)) {
        return Char_SlideToDoorSpot(o);
    }
    switch (o->act[2]) {
    case 0:
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->unkBCE = o->unkC4C;
        FIELD(o, s16, 0x12) = 0;
        a[0] = o->unkC34[0] - o->unk38[0];
        a[2] = o->unkC34[2] - o->unk38[2];
        if (!(func_00341860(a[0] * a[0] + a[2] * a[2]) < 20.0f) && how != 2 && how != 3) {
            o->act[2] = 0xF0;
            Char_StartMotion(o, 0x2001, 0.0f, -20.0f);
            break;
        }
        FIELD(o, s16, 0xC4E) = Char_GetTurnSpeed(o);
        if (FIELD(o, s16, 0xC4E) == 0) {
            FIELD(o, s16, 0x12) = 0.0f;
        } else {
            FIELD(o, s16, 0x12) = flAbs((s16)(o->unkC4C - o->unk92) / FIELD(o, s16, 0xC4E));
        }
        sgn = 1;
        if ((s16)(o->unkC4C - o->unk92) < 0) {
            sgn = -1;
        }
        switch (how) {
        case 0:
        case 1:
            Char_StartMotion(o, 0x2003, 0.0f, 10.0f);
            break;
        case 2:
            Char_StartMotion(o, 0x2021, 0.0f, 10.0f);
            break;
        case 3:
            Char_StartMotion(o, 0x1011, 0.0f, 20.0f);
            break;
        }
        if (sgn == -1) {
            FIELD(o, s16, 0xC4E) = -FIELD(o, s16, 0xC4E);
        }
        activate_actor_animation_track_banks(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->unkC40[0] = o->unkC34[0] - o->unk38[0];
        o->unkC40[1] = o->unkC34[1] - o->unk38[1];
        o->unkC40[2] = o->unkC34[2] - o->unk38[2];
        if (FIELD(o, s16, 0x12) < 7) {
            FIELD(o, s16, 0xC4E) = FIELD(o, s16, 0xC4E) * ((1.0f + FIELD(o, s16, 0x12)) / 6.0f);
            FIELD(o, s16, 0x12) = 6;
        }
        o->unkC40[0] /= FIELD(o, s16, 0x12);
        o->unkC40[1] /= FIELD(o, s16, 0x12);
        o->unkC40[2] /= FIELD(o, s16, 0x12);
        o->act[2] = 0xF2;
        break;
    case 0xF0:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (FIELD(o, s8, 0x1F1) & 0x10) {
            break;
        }
        o->act[2]++;
        b[0] = func_003400C0(o->unkC4C);
        b[2] = func_00340100(o->unkC4C);
        b[1] = 0;
        d[0] = o->unkC34[0] - o->unk38[0];
        d[1] = o->unkC34[1] - o->unk38[1];
        d[2] = o->unkC34[2] - o->unk38[2];
        d[1] = 0;
        flvecNormalize(d);
        h = flConvertRtoS(atan2_float_tail_adapter_candidate(d[0], d[2]));
        t = flAbs(flvecInnerProduct(d, b));
        select_primary_motion_and_secondary_motion_id_then_blend_both_channels_candidate(o, (s16)(o->unkC4C - h) > 0 ? 0x201B : 0x201C, (s16)(o->unkC4C - h) > 0 ? 0x201B : 0x201C, t);
        switch (how) {
        case 0:
            break;
        case 1:
            ref = *Char_GetMotionRef(o, D_006E78F0[o->unkAB9].motion);
            Char_UnpackMotionRef(o, &info, &ref);
            configure_animation_from_actor_resource518_then_store_selected_motion_halfword(o, info.frame1, 1, 0.0f, -1.0f * FIELD(o, f32, 0x1E8));
            FIELD(o, s32, 0x388) = 0;
            break;
        }
        FIELD(o, s16, 0x12) = (FIELD(o, f32, 0x1E8) - 12.0f) / sp;
        FIELD(o, s16, 0xC4E) = (s16)(o->unkC4C - o->unk92) / FIELD(o, s16, 0x12);
        o->unkC40[0] = o->unk38[0];
        o->unkC40[1] = o->unk38[1];
        o->unkC40[2] = o->unk38[2];
        break;
    case 0xF1:
        if (FIELD(o, s16, 0x12) != 0) {
            FIELD(o, s16, 0x12)--;
            o->unk92 += FIELD(o, s16, 0xC4E);
            a[0] = o->unkC34[0] - o->unkC40[0];
            a[1] = o->unkC34[1] - o->unkC40[1];
            a[2] = o->unkC34[2] - o->unkC40[2];
            n = (FIELD(o, f32, 0x1E8) - 12.0f) / sp;
            t = plFCVFcurveInterpolateHermite((n - FIELD(o, s16, 0x12)) / n, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
            t *= flvecCalcLength(a);
            flvecNormalize(a);
            a[0] *= t;
            a[1] *= t;
            a[2] *= t;
            o->unk38[0] = o->unkC40[0] + a[0];
            o->unk38[1] = o->unkC40[1] + a[1];
            o->unk38[2] = o->unkC40[2] + a[2];
        }
        r = 0;
        switch (how) {
        case 0:
            r = advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(o, o->unkBA8, FIELD(o, f32, 0x1F8));
            break;
        case 1:
            dispatch_actor_category_cleanup_candidate(o, o->unkBA8);
            advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, 1, o->unkBA8);
            r = advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, 0, o->unkBA8);
            blend_actor_primary_and_secondary_channel_nodes_candidate(o, 0, FIELD(o, f32, 0x1F8), 1.0f - FIELD(o, f32, 0x1F8));
            advance_actor_animation_track_and_extract_motion_candidate(o, 1, o->unkBA8);
            break;
        }
        if (r > 0) {
            o->act[2] = 0xF3;
        }
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    case 0xF2:
        if (FIELD(o, s16, 0x12)-- != 0) {
            tick_actor_animation_tracks_candidate(o, 1.0f);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            o->unk92 += FIELD(o, s16, 0xC4E);
            o->unk38[0] += o->unkC40[0];
            o->unk38[1] += o->unkC40[1];
            o->unk38[2] += o->unkC40[2];
            break;
        }
        /* fall through */
    case 0xF3:
        o->unk38[0] = o->unkC34[0];
        o->unk38[1] = o->unkC34[1];
        o->unk38[2] = o->unkC34[2];
        o->unk92 = o->unkC4C;
        return 1;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING /* first draft; 184 instructions differ (original: 319) */

/* (Char_StepToDoorSpot's how 1, or when 0xBA0 & 0x80) Getting to a door's spot by sliding there: near
   enough (40) in 8 / 16 frames with the door's motion (0xF0), else walking the start motion's
   frames (0xF1); 1 once there. */
s32 Char_SlideToDoorSpot(DrawObjFull *o) {
    f32 d[3];
    CmMotRef ref;
    CmMotInfo info;
    f32 n;
    s16 m;
    u32 w;

    switch (o->act[2]) {
    case 0:
        o->unkC40[0] = o->unk38[0];
        o->unkC40[1] = o->unk38[1];
        o->unkC40[2] = o->unk38[2];
        FIELD(o, s16, 0xC4E) = o->unk92;
        if (o->unkBA0 & 0x80) {
            Char_StartMotion(o, 0x2003, 0.0f, -16.0f);
            FIELD(o, s16, 0x12) = D_00306590.unkC != 0 ? 8 : 16;
            o->act[2] = 0xF0;
            break;
        }
        switch (o->unkAB9) {
        default:
            m = 0x201B;
            if ((u16)((s16)func_00346C50(o->unk38, o->unkC34) - o->unkC4C) < 0x8000) {
                m = 0x201C;
            }
            break;
        case 2:
        case 4:
        case 6:
        case 0xA:
        case 0x22:
        case 0x28:
        case 0x13:
            m = 0x201C;
            if (!((u16)((s16)func_00346C50(o->unk38, o->unkC34) - o->unkC4C) < 0x8001)) {
                m = 0x201B;
            }
            break;
        }
        d[0] = o->unkC34[0] - o->unk38[0];
        d[1] = o->unkC34[1] - o->unk38[1];
        d[2] = o->unkC34[2] - o->unk38[2];
        if (flAbs(flvecCalcLength(d)) <= 40.0f) {
            Char_StartMotion(o, D_006E78F0[o->unkAB9].motion, 0.0f, -16.0f);
            FIELD(o, s16, 0x12) = D_00306590.unkC != 0 ? 8 : 16;
            o->act[2] = 0xF0;
            break;
        }
        Char_StartMotion(o, m, 0.0f, 2.0f);
        w = *(u32 *)&D_006E78F0[o->unkAB9];
        if (w & 0xF000) {
            ref = *Char_GetMotionRef(o, w & 0xFFFF);
            Char_UnpackMotionRef(o, &info, &ref);
            configure_animation_from_actor_resource518_then_store_selected_motion_halfword(o, info.frame1, 1, 0.0f, -1.0f * FIELD(o, f32, 0x1E8));
            FIELD(o, s32, 0x388) = 0;
        } else if (w & 0xFFF) {
            configure_animation_from_actor_resource518_then_store_selected_motion_halfword(o, w & 0xFFF, 1, 0.0f, -1.0f * FIELD(o, f32, 0x1E8));
            FIELD(o, s32, 0x388) = 0;
        }
        if (D_00306590.unkC != 0) {
            FIELD(o, s16, 0x12) = FIELD(o, f32, 0x1E8) / 2.0f;
        } else {
            FIELD(o, s16, 0x12) = FIELD(o, f32, 0x1E8);
        }
        o->act[2] = 0xF1;
        break;
    case 0xF0:
    case 0xF1:
        if (FIELD(o, s16, 0x12) != 0) {
            if (o->act[2] == 0xF1) {
                if (D_00306590.unkC != 0) {
                    n = FIELD(o, f32, 0x1E8) / 2.0f;
                } else {
                    n = FIELD(o, f32, 0x1E8);
                }
            } else {
                n = D_00306590.unkC != 0 ? 8 : 16;
            }
            FIELD(o, s16, 0x12)--;
            interpolate_xyz_with_actor_alignment_curve_candidate(o->unk38, o->unkC40, o->unkC34, n - FIELD(o, s16, 0x12), n);
            Angle_Ease(&o->unk92, &FIELD(o, s16, 0xC4E), &o->unkC4C, n - FIELD(o, s16, 0x12), n);
            if (FIELD(o, s16, 0x12) == 0) {
                o->unk38[0] = o->unkC34[0];
                o->unk38[1] = o->unkC34[1];
                o->unk38[2] = o->unkC34[2];
                o->unk92 = o->unkC4C;
                return 1;
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
    return 0;
}
#endif

/* Never. */
s32 actor_action_one_primary_zero_stub(DrawObjFull *o) {
    return 0;
}
