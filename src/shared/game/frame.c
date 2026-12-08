/* The per-frame passes over the object lists. */

#include "common.h"
#include "ver.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "job.h"
#include "zone.h"
#include "thing.h"
#include "item.h"
#include "model.h"
#include "effect.h"
#include "gamedecl.h"

#ifdef VERSION_F2
typedef struct Updatable {
    u8 pad0[0x14];
    void (*update)(struct Updatable *o);
    u8 pad18[4];
    struct Updatable *next;
} Updatable;
#else
typedef struct Updatable {
    s8 active;          /* 0x00 */
    u8 unk1[0x14 - 1];
    void (*update)(struct Updatable *o); /* 0x14 */
    u8 unk18[4];
    struct Updatable *next; /* 0x1C */
} Updatable;
#endif

/* Per player, ten timed jobs (offline: players 1 and 2's too, each as "us"). */

typedef struct {
    s8 active;          /* 0x000 */
    u8 unk1[0x14 - 1];
    void (*update)(void *o); /* 0x014 */
    u8 unk18[0x1F0 - 0x18];
} Obj1F0;

/* The things held to be hit this frame (pairs {id, thing}). */
typedef struct {
    u16 unk0;
    u8 unk2[2];
    DrawObjFull *obj;   /* 0x4 */
} HitEntry;

/* The room's switches (16 of 0x60 bytes at D_00470090 + 0x4730), each worked by a zone of
   kind 0 or 2 with its number. */
typedef struct {
    u8 unk0;
    u8 unk1;            /* 0x01: (D_006ED780) */
    u8 unk2;
    u8 state;           /* 0x03: 2 running */
    u8 unk4;            /* 0x04 */
    u8 unk5;
    u8 model;           /* 0x06: its room model */
    u8 anim;            /* 0x07: D_006ED840 entry */
    u8 step;            /* 0x08: in the anim */
    u8 unk9;            /* 0x09 */
    u8 unkA;            /* 0x0A */
    u8 unkB;            /* 0x0B */
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E: in D_006ED8D0[unk9] */
    s16 ev;             /* 0x10: in D_006EDD70[unk9] (-1 done) */
    u8 unk12[0x20 - 0x12];
    Mat44 mtx;          /* 0x20 */
} RoomSwitch;

/* The zones' fields for switches (kinds 0 and 2). */
typedef struct {
    u8 unk0[0x30];
    u8 kind;            /* 0x30 */
    u8 unk31[0x40 - 0x31];
    s32 id;             /* 0x40 */
    u8 model2;          /* 0x44: (kind 2) */
    u8 unk45[3];
    s32 base2;          /* 0x48: (kind 2) D_0023A8F0 entry */
    u8 model0;          /* 0x4C: (kind 0) */
    u8 unk4D[0x54 - 0x4D];
    s32 base0;          /* 0x54: (kind 0) */
    u8 type2;           /* 0x58: (kind 2) */
    u8 unk59[0x60 - 0x59];
    u8 type0;           /* 0x60: (kind 0) */
    u8 unk61[0x71 - 0x61];
    u8 dir;             /* 0x71: (script op Scr_SetActorState) */
} SwitchZone;

#ifdef VERSION_F2
#define SWITCH(i) ((RoomSwitch *)(D_00470090 + (i) * 0x60 + 0x4F40))
#else
#ifdef VERSION_F2
#define SWITCH(i) ((RoomSwitch *)(D_00470090 + (i) * 0x60 + 0x4F40))
#else
#define SWITCH(i) ((RoomSwitch *)(D_00470090 + (i) * 0x60 + 0x4730))
#endif
#endif

/* D_00470090 seen as the switches and the players' pending flags. */
typedef struct {
    u8 unk0[0x4730];
    RoomSwitch sw[0x10];        /* 0x4730 */
    u8 unk4D30[0x6D35 - 0x4D30];
    u8 pend[8];                 /* 0x6D35: per player, func_00540750 to run */
} RoomSw;

#define ROOMSW ((RoomSw *)D_00470090)

/* A task (create_callback_task's, kind 5 in D_0023BDE8's list) that makes a kind-5 zone's effect
   at its point until event flag (or flag, bit 15) unk52 is set. */

typedef struct {
    s8 active;          /* 0x00 */
    u8 unk1;
    u8 kind;            /* 0x02 */
    u8 unk3[5];
    u8 state;           /* 0x08 */
    u8 unk9[3];
    s16 timer;          /* 0x0C */
    s16 unkE;           /* 0x0E: (spawn_random_resource_periodic_effect_and_update_packed_cycle_candidate's) the next wait, low 12 bits */
    u8 unk10[4];
    void (*update)(void *t); /* 0x14 */
    s32 unk18;          /* 0x18 */
    u8 unk1C[0x28 - 0x1C];
    void *owner;        /* 0x28 */
    u8 unk2C[0x70 - 0x2C];
    f32 pos[3];         /* 0x70 */
} ZoneTask;

typedef struct {
    f32 v[3];
} F3;

/* The switches' keyframes (a value at a frame) and timed events. */
typedef struct {
    f32 v;
    s32 t;
} SwitchKey;

typedef struct {
    u16 a;
    s32 t;
} SwitchEv;

#define RPART(k) ((Mat44 *)(r + (k) * 0x40 + 0xB20))

/* An item glint: a sparkle effect (one of three) at pos, and the next wait: wait's top bits
   count 0..2, its low 12 the frames. */

typedef struct {
    f32 v[3];
} GlintVec;

/* A task (create_callback_task's) that turns room model `model` by the keyframes D_0023AB00 (with
   D_0023AB04's timing) while go is 1, then puts the model's matrix back. */
typedef struct {
    u8 unk0[6];
    u8 model;           /* 0x06 */
    u8 unk7;
    u8 state;           /* 0x08 */
    u8 unk9[3];
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E */
    s16 go;             /* 0x10 */
    u8 unk12[0x30 - 0x12];
    Mat44 mtx;          /* 0x30 */
} TurnTask;

extern DrawObjFull D_00476DD0[];
extern Npc *D_0023BE04;
extern DrawObjFull *D_0023BDF4;
extern Updatable *D_0023BDAC;
extern Updatable *D_0023BDE8;
extern Obj1F0 D_003939E0[4];

/* The players' and NPCs' per-frame collision pass (D_0023BF48 set while it runs). */

/* The room's item things, once a frame. */
extern Updatable *D_0023BDB8;

extern s8 D_0023BF44;
extern HitEntry D_00386650[];
extern u8 D_00724230[][0xC];

/* The room's animated textures and such (D_00470090). */
extern u8 D_00470090[0x6D40];

extern u32 D_003938E8[];

/* (In D_00470090) the room object models' matrices: model k's is copied to m, and m is
   remembered (with a bit) as where k is drawn from. */
extern u32 D_00472D00[];

extern Mat44 *D_00472D10[];
extern Mat44 D_00470BB0[];
extern u16 D_0048AFB4[][6];      /* (D_0048AFB0 column 2: the room's switches) */
extern u8 *D_006ED840[];        /* the switch animations */
extern u8 D_006ED780[][2];
extern u16 D_0048AFB6[][6];      /* (column 3) */
extern u8 D_004747C0[][0x60];
extern u8 D_006ED800[];
extern u32 D_0023BE14;          /* players */
extern SwitchKey *D_006ED8D0[];
extern SwitchEv *D_006EDD70[];

/* An animated item thing: each of its bones gets six keyframed channels (position, then
   rotation) until all are done; a carried one shows its holder's pose when it aims. */
extern RoomObjModel D_0039A3D0;

extern f32 D_00239DCC;
extern SwitchKey *D_0023AB00;
extern SwitchKey *D_0023AB04;
extern u8 D_00713FC0[][0x800];  /* each player's weapon data */
extern char D_0070BEE0[];       /* the weapon data file's name (%d) */

void reset_actor_contact_result_and_enqueue_collision_shape_with_cooldown_candidate(void *o);
void transform_terminated_model_joint_collision_points_into_world_xyz_candidate(void *o);
void transform_terminated_collision_points_by_actor_matrix50_candidate(void *o);
void func_006206F0(u8 list);
void Char_StepMove(void *o);
void walk_secondary_actor_list_apply_collision_and_surface_state_candidate(void);
void RoomObj_AddAllCollision(void);
void *memset(void *p, s32 c, u32 n);
void build_world_sphere_or_capsule_work_with_accumulated_horizontal_push_candidate(DrawObjFull *o, u8 *work, s16 i);
void cache_actor_horizontal_collision_midpoint_half_length_and_heading_candidate(DrawObjFull *o, u8 *work);
u8 select_deepest_admitted_actor_overlap_resolve_shape_pair_and_apply_candidate(DrawObjFull *o, u8 *work, u16 id, s8 i);
void tick_active_numeric_kind_zero_auxiliary_collision_boundary_candidate(void);
void clear_actor_contact_registration_count_and_sixty_four_pointer_slots_candidate(void);
void func_00663560(void);
void choose_scene_slot_program_from_resource_type_and_room_variant_candidate(u8 i);
void service_deferred_actor_cleanup_and_sixteen_scripted_interactions_candidate(void);
void *Zone_FindDoor(u8 id);
void *find_linked_interaction_proxy_kind_one_by_id_candidate(u8 id);
void evaluate_scene_slot_first_curve_segment_into_matrix_without_advancement_candidate(RoomSwitch *e, u8 *anim);
void func_00540750(DrawObjFull *o);
void tick_scene_slot_matrix_curve_and_scheduled_position_sound_candidate(u8 i);
s32 test_byte_bank_flag_unbounded(u16 id);
void Zone_RunPeriodicEffect(ZoneTask *t);
#ifdef VERSION_F2
extern Vec4f D_00719910;
void func_005AFE00(f32 *pos, s16 *cycle, f32 *tint);
#endif
s32 flConvertRtoS(f32 a);
void flmatInit(f32 *m);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void request_position_sound_with_scenario_slot_byte_or_event_half_candidate(f32 *pos, u8 a, u16 b);
void ItemObj_Update(ItemObj *o);
f32 evaluate_float_time_pairs_linear_and_mark_end_candidate(u8 *data, s16 frame, s32 n, s32 *end);
void flmatSetXYZ33(f32 rx, f32 ry, f32 rz, f32 *m);
void flmatGetTrans(f32 *out, const f32 *m);
void tick_owned_weapon_instance_six_parts_six_wmd_channels_and_matrices_candidate(ItemObj *o);

Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);

void delay_effect_visibility_then_sample_and_apply_work_f0_child_rotation(Obj250L *e);
void update_effect_with_random_yaw(Obj250L *e);
void unbind_model_slot_and_clear_external_pose_pointer(u8 k);
void animate_z_rotation_child_using_split_curve_and_time_tables_candidate(TurnTask *t);
void func_00550220(s32 a, u8 b, s32 c);
void func_005508A0(u8 a, s32 b);

void reset_room_entity_payload_and_owner_change_queue_counts(void) {
    ((s32 *)D_0070F8B0)[0] = 0;
    ((s32 *)D_0070F8B0)[1] = 0;
}

void reset_and_transform_collision_points_for_eight_active_primary_actors_candidate(void) {
    DrawObjFull *p;
    u8 i;

    for (i = 0; i < 8; i++) {
        p = &D_00476DD0[i];
        if (p->active != 0) {
            reset_actor_contact_result_and_enqueue_collision_shape_with_cooldown_candidate(p);
            transform_terminated_model_joint_collision_points_into_world_xyz_candidate(p);
        }
    }
}

void func_005ABB40(void) {
    Npc *n;

    for (n = D_0023BE04; n != NULL; n = n->next) {
        reset_actor_contact_result_and_enqueue_collision_shape_with_cooldown_candidate(n);
        transform_terminated_model_joint_collision_points_into_world_xyz_candidate(n);
    }
}

void func_005ABB80(void) {
    DrawObjFull *t;

    for (t = D_0023BDF4; t != NULL; t = t->next) {
        reset_actor_contact_result_and_enqueue_collision_shape_with_cooldown_candidate(t);
        if (FIELD(t, s32, VER(0xC94, 0xCB0)) & 2) {
            transform_terminated_collision_points_by_actor_matrix50_candidate(t);
        } else {
            transform_terminated_model_joint_collision_points_into_world_xyz_candidate(t);
        }
    }
}

void dispatch_active_callback_bank_zero_and_session_mode_extra_banks_candidate(void) {
    Job *j;
    s32 i;
    s32 k;

    for (i = 0; i < 10; i++) {
        j = &D_00387670[0][i];
        if (j->active != 0) {
            j->fn(j);
        }
    }
    if (is_idle() == 1) {
        for (i = 1; i < 3; i++) {
            D_0048BF60.unk1D = i;
            for (k = 0; k < 10; k++) {
                j = &D_00387670[i][k];
                if (j->active != 0) {
                    j->fn(j);
                }
            }
        }
        D_0048BF60.unk1D = 0;
    }
}

/* Start job `slot` of the given kind for `player` (offline) or for us. */
void install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(u8 slot, u8 kind, void (*fn)(Job *j), u8 player) {
    u8 me;
    s32 p;

    if (fn != NULL) {
        if (is_idle() == 1) {
            me = player;
            p = me;
        } else {
            p = 0;
            me = D_0048BF60.unk1D;
        }
        D_00387670[p][slot].active = 1;
        D_00387670[p][slot].slot = slot;
        D_00387670[p][slot].fn = fn;
        D_00387670[p][slot].kind = kind;
        D_00387670[p][slot].player = me;
    }
}

void func_00551FF0(void) {
    Updatable *o;

    for (o = D_0023BDAC; o != NULL; o = o->next) {
        o->update(o);
    }
}

void func_005437C0(void) {
    Updatable *o;

    for (o = D_0023BDE8; o != NULL; o = o->next) {
        o->update(o);
    }
}

/* Runs the update functions of object lists 0 and 1 (func_006206F0). The name, from an exact match of this two-call
   shape, does not fit what the code does. */
void CpSnd_pause_on(void) {
    func_006206F0(0);
    func_006206F0(1);
}

void run_four_active_large_callbacks(void) {
    Obj1F0 *o;
    s32 i;

    for (o = D_003939E0, i = 0; i < 4; i++, o++) {
        if (o->active != 0) {
            o->update(o);
        }
    }
}

void func_00602160(void) {
}

void func_005A9D20(void) {
    Npc *n;
    u32 i;

    D_0023BF48 = 1;
    for (i = 0; i < 8; i++) {
        Char_StepMove(&D_00476DD0[i]);
    }
    for (n = D_0023BE04; n != NULL; n = n->next) {
        Char_StepMove(n);
    }
    D_0023BF48 = 0;
    walk_secondary_actor_list_apply_collision_and_surface_state_candidate();
}

#ifdef VERSION_F2
void func_00566DA0(void);
void func_00566E60(void);
#endif
void update_resource_instance_list_and_conditional_followup_candidate(void) {
    Updatable *o;

#ifdef VERSION_F2
    if (*(s8 *)0x491370 != 0) {
#else
    if (D_0048BF60.unkCA != 0) {
#endif
        return;
    }
    o = D_0023BDB8;
    D_0023BF44 = 0;
    for (; o != NULL; o = o->next) {
        o->update(o);
    }
#ifdef VERSION_F2
    func_00566DA0();
    func_00566E60();
#endif
    if (D_0023BF44 != 0) {
        RoomObj_AddAllCollision();
    }
}

void tick_registered_actor_collision_shapes_and_auxiliary_boundary_candidate(void) {
    u8 work[0x40];
    HitEntry *h;
    s32 i;
    DrawObjFull *o;

    memset(D_00724230, 0, D_0023BD94 * 0xC);
    for (i = 0; i < D_0023BD94; i++) {
        o = D_00386650[i].obj;
        if (o->type == 0) {
            FIELD(o, s8, 0xC53) = 0;
        }
    }
    for (i = 0; i < D_0023BD94; i++) {
        h = &D_00386650[i];
        o = h->obj;
        if (FIELD(o, s16 *, 0x1A8) != NULL && FIELD(o, s16 *, 0x1A8)[1] > 0) {
            build_world_sphere_or_capsule_work_with_accumulated_horizontal_push_candidate(o, work, i);
            cache_actor_horizontal_collision_midpoint_half_length_and_heading_candidate(o, work);
            if (h->unk0 != 0) {
                select_deepest_admitted_actor_overlap_resolve_shape_pair_and_apply_candidate(o, work, h->unk0, i);
            }
        }
    }
    tick_active_numeric_kind_zero_auxiliary_collision_boundary_candidate();
    clear_actor_contact_registration_count_and_sixty_four_pointer_slots_candidate();
}

/* Clears byte 2 of the room's 16 texture animations (0x60 each at 0x4730). */
void clear_active_byte_in_sixteen_interaction_records(void) {
    s32 i;

    for (i = 0xF; i >= 0; i--) {
        (D_00470090 + VER(0x4730, 0x4F40) + i * 0x60)[2] = 0;
    }
}

/* Sets the room's 0x80 words at 0x920 to -1. */
void reset_all_128_model_slot_style_words_to_minus_one(void) {
    s32 i;

    for (i = 0x7F; i >= 0; i--) {
        *(s32 *)(D_00470090 + i * 4 + 0x920) = -1;
    }
}

void apply_model_style_override_and_advance_interaction_records_candidate(void) {
    s32 i;
    u8 *g;
    u8 *f;
    u8 *e;

    g = D_00470090;
    if (FIELD(D_00470090, s32, 0x894) != -1) {
        for (i = 0; i < 0x80; i++) {
            *(s32 *)(g + i * 4 + 0x920) = FIELD(g, s32, 0x894);
        }
    }
    if (return_disabled_resident_feature_query_zero_candidate(0x64) != 0 && D_00306590.unk1A == 1 && D_00306590.unk1C == 0x19) {
        func_00663560();
    }
    for (i = 0; i < 0x10; i++) {
        e = g + i * 0x60;
        if (*(f = e + 0x473B) != 0 && e[0x4733] == 0) {
            choose_scene_slot_program_from_resource_type_and_room_variant_candidate(i);
            *f = 0;
        }
    }
    service_deferred_actor_cleanup_and_sixteen_scripted_interactions_candidate();
    for (i = 0x17; i >= 0; i--) {
        *(s16 *)(D_00470090 + i * 2 + 0x4700) = 0;
    }
}

/* Clears bit n + 28 of D_003938E8. */
void clear_indexed_upper_scene_render_mask_bit_candidate(s32 n) {
    D_003938E8[0] &= ~(0x1000 << (n + 0x10));
}

/* Sets bit n + 28 of D_003938E8. */
void set_indexed_upper_scene_render_mask_bit_candidate(s32 n) {
    D_003938E8[0] |= 0x1000 << (n + 0x10);
}

void bind_model_slot_to_external_pose_and_copy_current_pose(u8 k, Mat44 *m) {
    D_00472D00[k >> 5] |= 1 << (k & 0x1F);
    D_00472D10[k] = m;
    *m = D_00470BB0[k];
}

/* Switch id's zone (ids from 0x10 are pooled objects, find_linked_interaction_proxy_kind_one_by_id_candidate): *kind, *room and *bit as the
   switch flags take them; 0 when there is none. */
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(u8 id, u8 *kind, u8 *room, u8 *bit) {
    u8 *z;

    if (id >= 0x10) {
        if ((z = find_linked_interaction_proxy_kind_one_by_id_candidate(id - 0x10)) == NULL) {
            return 0;
        }
    } else {
        if ((z = Zone_FindDoor(id)) == NULL) {
            return 0;
        }
    }
    switch (z[0x30]) {
    case 0:
        *kind = 1;
        *room = FIELD(z, s32, 0x44);
        *bit = FIELD(z, s32, 0x48);
        return 1;
    case 2:
        *kind = 0;
        return 1;
    case 1:
        *kind = 1;
        *room = FIELD(z, s32, 0x44);
        *bit = FIELD(z, s32, 0x48) + 0x10;
        return 1;
    }
    return 0;
}

/* The state of the room's switch id: 1 / 2 / 3 by its flags (columns 2, 0, 3 of the room's row);
   else by its kind (4-6), 0 if the room has no such switch. */
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id) {
    s32 bit = 1 << (u16)id;
    u16 room = D_00306590.unk1C;
    u16 *w;

    w = &D_0048AFB4[room][0];
    if (*w & bit) {
        return 1;
    }
    w = &D_0048AFB0[room][0];
    if (*w & bit) {
        return 2;
    }
    w = &D_0048AFB6[room][0];
    if (*w & bit) {
        return 3;
    }
    if (Zone_FindDoor(id) == NULL) {
        return 0;
    }
    switch (D_004747C0[(u16)id][1]) {
    case 0:
        return 4;
    case 1:
        return 5;
    case 2:
        return 6;
    }
    return 0;
}

/* Sets switch n up as its zone (kind 0 or 2) says, in state 1: its animation by type, its model
   and first key. */
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(s32 unused, u8 n) {
    RoomSwitch *e;
    SwitchZone *z;
    u8 model;
    u8 type;
    u8 base;
    u8 *a;

    e = (RoomSwitch *)(D_00470090 + n * 0x60 + VER(0x4730, 0x4F40));
    z = Zone_FindDoor(n);
    if (z == NULL) {
        return;
    }
    switch (z->kind) {
    case 0:
        model = z->model0;
        base = D_0023A8F0[z->base0];
        type = z->type0;
        break;
    case 2:
        model = z->model2;
        base = D_0023A8F0[z->base2];
        type = z->type2;
        break;
    }
    switch (type) {
    case 0:
        e->anim = base + 7;
        break;
    case 1:
        e->anim = 9;
        break;
    case 3:
        e->anim = 0x17;
        break;
    }
    bind_model_slot_to_external_pose_and_copy_current_pose(model, &e->mtx);
    e->model = model;
    e->state = 1;
    e->unk4 = 1;
    a = D_006ED840[e->anim];
    e->step = 0;
    e->unkA = a[e->step];
    e->step++;
    e->unk1 = D_006ED780[a[e->step]][0];
    e->unk9 = a[e->step] << 2;
}

/* Starts switch n (when the room has it) as its zone says. */
#ifdef NON_MATCHING   /* regalloc in the flag test; kind 0's loads scheduled differently */
void commit_admitted_scene_program_terminal_first_segment_matrix_candidate(u8 n) {
    RoomSwitch *e;
    SwitchZone *z;
    u8 model;
    u8 base;
    u8 type;
    u8 dir;
    u8 *a;

    if (!(D_0048AFB4[D_00306590.unk1C][0] & (1 << n))) {
        return;
    }
    e = (RoomSwitch *)(D_00470090 + n * 0x60 + 0x4730);
    z = Zone_FindDoor(n);
    if (z == NULL) {
        return;
    }
    switch (z->kind) {
    case 0:
        type = z->type0;
        dir = z->dir;
        base = D_0023A8F0[z->base0];
        model = z->model0;
        break;
    case 2:
        model = z->model2;
        type = z->type2;
        dir = z->dir;
        base = D_0023A8F0[z->base2];
        break;
    }
    switch (type) {
    case 0:
        e->anim = base + (dir * 2 + 0x12);
        break;
    case 1:
        e->anim = 0x1A;
        break;
    case 2:
        e->anim = 0x11;
        break;
    case 3:
        e->anim = 0x1B;
        break;
    default:
        return;
    }
    bind_model_slot_to_external_pose_and_copy_current_pose(model, &e->mtx);
    e->model = model;
    e->state = 2;
    e->unk4 = 0;
    a = D_006ED840[e->anim];
    e->step = 0;
    e->unkA = a[e->step];
    e->step++;
    e->unk1 = D_006ED780[a[e->step]][0];
    e->unk9 = a[e->step] << 2;
    evaluate_scene_slot_first_curve_segment_into_matrix_without_advancement_candidate(e, a);
}
#endif

void restart_current_scene_program_curve_group_at_existing_cursor_candidate(u8 i) {
    RoomSwitch *e = SWITCH(i);

    e->unk4 = 1;
    e->unk9 = D_006ED840[e->anim][e->step] << 2;
}

void restart_scene_slot_curve_from_direct_remap_selector_candidate(u8 v, u8 i) {
    RoomSwitch *e = SWITCH(i);

    e->unk4 = 1;
    e->unk9 = D_006ED800[v] << 2;
}

/* Each frame: the players' pending func_00540750, then the switches' animations. */
#pragma push

#pragma optimization_level 4

void service_deferred_actor_cleanup_and_sixteen_scripted_interactions_candidate(void) {
    s32 i;
    u8 p;
    u8 *a;
    u8 *c;

    if (is_idle() == 1) {
        for (i = 0; i < D_0023BE14; i++) {
            if (ROOMSW->pend[i] != 0 && D_00476DD0[i].unk54F != 0x32) {
                ROOMSW->pend[i] = 0;
                func_00540750(&D_00476DD0[i]);
            }
        }
    } else {
        p = D_0048BF60.unk1D;
        a = ROOMSW->pend;
        if (a[p] != 0 && D_00476DD0[p].unk54F != 0x32) {
            a[p] = 0;
            func_00540750(&D_00476DD0[p]);
        }
    }
    for (i = 0; i < 0x10; i++) {
        tick_scene_slot_matrix_curve_and_scheduled_position_sound_candidate(i);
        if (ROOMSW->sw[i].state != 2) {
            continue;
        }
        a = D_006ED840[ROOMSW->sw[i].anim];
        if (ROOMSW->sw[i].unk2 != 0 && ROOMSW->sw[i].unk1 == 2) {
            c = a + ROOMSW->sw[i].step;
            if ((a + ROOMSW->sw[i].step)[1] != 0xFF) {
                if (D_006ED780[c[1]][0] != 2) {
                    ROOMSW->sw[i].state = 1;
                    restart_scene_slot_curve_from_direct_remap_selector_candidate(a[ROOMSW->sw[i].step], i);
                }
            } else {
                ROOMSW->sw[i].unk1 = D_006ED780[c[-1]][1];
                ROOMSW->sw[i].state = 0;
            }
        } else {
            ROOMSW->sw[i].step++;
            c = a + ROOMSW->sw[i].step;
            if (*c != 0xFF) {
                ROOMSW->sw[i].unk1 = D_006ED780[*c][0];
                ROOMSW->sw[i].state = 1;
                restart_current_scene_program_curve_group_at_existing_cursor_candidate(i);
            } else {
                ROOMSW->sw[i].unk1 = D_006ED780[c[-1]][1];
                ROOMSW->sw[i].state = 0;
            }
        }
    }
}

#pragma pop

void create_flag_gated_periodic_effect_task_at_source_payload_xyz_candidate(Zone *z) {
    ZoneTask *t = create_callback_task(z, Zone_RunPeriodicEffect);

    if (t != NULL) {
        *(F3 *)t->pos = *(F3 *)&z->unk44;
    }
}

/* Spawns a random effect at the zone's point at a steady interval until the flag the zone names is set. */
void Zone_RunPeriodicEffect(ZoneTask *t) {
    Zone *z = t->owner;
#ifdef VERSION_F2
    Vec4f tint = D_00719910;
#endif
    u16 f = z->unk52;

    if (f & 0x8000) {
        if (Map_IsLevelShown(f & VER(0x3FFF, 0x1FFF))) {
            t->state = 3;
        }
#ifdef VERSION_F2
    } else if (f & 0x4000) {
        s32 i;

        for (i = 0; i < *(u8 *)&D_0048AEA9; i++) { /* match: read through the address, so the count is reloaded each pass */
            if (*(u16 *)((u8 *)&D_0048AC10 + 0x12F6 + i * 2) == (z->unk52 & 0x1FFF)) {
                t->state = 3;
            }
        }
#endif
    } else {
        if (test_byte_bank_flag_unbounded(f)) {
            t->state = 3;
        }
    }
    switch (t->state) {
    case 0:
        t->state++;
        t->timer = 0;
        t->unkE = 0;
    case 1:
        if (--t->timer < 0) {
#ifdef VERSION_F2
            if (z->unk52 & 0x4000) {
                func_005AFE00(t->pos, &t->unkE, tint.v);
            } else
#endif
            {
                spawn_random_resource_periodic_effect_and_update_packed_cycle_candidate(t->pos, &t->unkE);
            }
            t->state++;
            t->timer = 0;
        }
        break;
    case 2:
        t->timer++;
        if (t->timer >= 4) {
            t->timer = t->unkE & 0xFFF;
            t->state = 1;
        }
        break;
    default:
        func_005436F0(t);
        break;
    }
}

/* Runs switch i's animation: its matrix is its model's, turned or moved by the keyframed
   value as its kind (unkA) says, once or twice a frame (D_00306590.unkC). */
#ifdef NON_MATCHING   /* s-register numbering and add.s operand order */
void tick_scene_slot_matrix_curve_and_scheduled_position_sound_candidate(u8 i) {
    u8 *r = D_00470090;
    RoomSwitch *e = (RoomSwitch *)(r + i * 0x60 + 0x4730);
    SwitchKey *k;
    SwitchEv *ev;
    SwitchEv *evs;
    s32 n;
    s32 j;
    f32 f;
    f32 *vz;
    f32 *vy;
    f32 *oz;
    f32 v[3];
    f32 out[4];
    Mat44 m;

    switch (e->unk4) {
    case 0:
        return;
    case 1:
        e->frame = 0;
        e->key = 0;
        e->ev = 0;
        e->unk4++;
        e->mtx = *RPART(e->model);
    case 2:
        break;
    }
    n = D_00306590.unkC != 0 ? 2 : 1;
    vz = &v[2];
    vy = &v[1];
    oz = &out[2];
    for (j = 0; j < n; j++) {
        k = D_006ED8D0[e->unk9] + e->key;
        f = (k[1].v - k[0].v) * (f32)(e->frame - k[0].t) / (f32)(k[1].t - k[0].t);
        f += k[0].v;
        switch (e->unkA) {
        case 0:
            func_00340310(0, flConvertRtoS(f) & 0xFFFF, 0, &m);
            flmatInit((f32 *)&e->mtx);
            flmatMul33((f32 *)&e->mtx, (f32 *)&m, (f32 *)RPART(e->model));
            e->mtx.m[3][0] = RPART(e->model)->m[3][0];
            e->mtx.m[3][1] = RPART(e->model)->m[3][1];
            e->mtx.m[3][2] = RPART(e->model)->m[3][2];
            e->mtx.m[3][3] = RPART(e->model)->m[3][3];
            break;
        case 1:
            e->mtx = *RPART(e->model);
            v[0] = f;
            *vz = 0.0f;
            *vy = 0.0f;
            flvecApplyMat33(out, v, (f32 *)&e->mtx);
            e->mtx.m[3][0] = out[0] + RPART(e->model)->m[3][0];
            e->mtx.m[3][2] = *oz + RPART(e->model)->m[3][2];
            break;
        case 2:
            e->mtx = *RPART(e->model);
            e->mtx.m[3][1] = f + RPART(e->model)->m[3][1];
            break;
        case 3:
            e->mtx = *RPART(e->model);
            *vz = f;
            *vy = 0.0f;
            v[0] = 0.0f;
            flvecApplyMat33(out, v, (f32 *)&e->mtx);
            e->mtx.m[3][0] = out[0] + RPART(e->model)->m[3][0];
            e->mtx.m[3][2] = *oz + RPART(e->model)->m[3][2];
            break;
        }
        e->frame++;
        evs = D_006EDD70[e->unk9];
        if (evs != NULL && e->ev != -1) {
            ev = &evs[e->ev];
            if (ev->t < e->frame) {
                request_position_sound_with_scenario_slot_byte_or_event_half_candidate(e->mtx.m[3], r[e->model + 0x2E80], ev->a);
                if (ev[1].t == -1) {
                    e->ev = -1;
                } else {
                    e->ev++;
                }
            }
        }
        if (k[1].t < e->frame) {
            e->key++;
            if (k[2].t == -1) {
                e->unk4 = 0;
                e->state = 2;
                return;
            }
        }
    }
}
#endif

#ifdef NON_MATCHING /* regalloc; the original reads v[1..3] through address registers and doesn't fold w - 1 into the address */
void tick_owned_weapon_instance_six_parts_six_wmd_channels_and_matrices_candidate(ItemObj *o) {
    s32 b;
    s32 c;
    s32 *ch;
    s8 *d;
    s32 bit;
    u16 w;
    f32 *v4;
    f32 *v5;
    s32 n;
    f32 pos[3];
    Mat44 m;
    f32 v[6];

    ItemObj_Update(o);
    if (!(o->flags & 0x20000)) {
        return;
    }
    w = D_003967D0[o->index].owner;
    if (w != 0 && (w & 0xFFFF) < 5) {
        if (D_00476DD0[w - 1].unkBA0 & 0x200) {
            for (b = 0; b < D_0039A3D0.count[o->model]; b++) {
                o->partOn[b] = 1;
                o->parts[b] = D_0039A3D0.world[o->model][b];
            }
        }
    } else {
        o->anim = 0;
    }
    switch (o->anim) {
    case 0:
        o->frame = 0;
        o->done[0] = 0;
        o->done[1] = 0;
        o->done[2] = 0;
        o->done[3] = 0;
        o->done[4] = 0;
        o->done[5] = 0;
        o->unk3E[0] = 0;
        w = D_003967D0[o->index].owner;
        if (w != 0) {
            return;
        }
        if ((w & 0xFFFF) < 5) {
            return;
        }
        for (b = 0; b < D_0039A3D0.count[o->model]; b++) {
            o->partOn[b] = 1;
            o->parts[b] = D_0039A3D0.world[o->model][b];
        }
        return;
    case 1:
        v5 = &v[5];
        v4 = &v[4];
        for (b = 0; b < 6; b++) {
            d = &o->done[b];
            if (*d == 0x3F) {
                continue;
            }
            if (o->animTbl[b] == 0) {
                *d = 0x3F;
                continue;
            }
            ch = (s32 *)(o->animData + o->animTbl[b]);
            for (c = 0; c < 6; c++) {
                bit = 1 << c;
                v[c] = 0.0f;
                if (*d & bit) {
                    continue;
                }
                if (ch[c * 2] == 0) {
                    *d |= (s8)bit;
                    continue;
                }
                n = 0;
                v[c] = evaluate_float_time_pairs_linear_and_mark_end_candidate(o->animData + ch[c * 2], o->frame, ch[c * 2 + 1], &n);
                if (n != 0) {
                    *d |= (s8)bit;
                }
            }
            flmatSetXYZ33(v[3], *v4, *v5, (f32 *)&o->parts[b]);
            m = D_0039A3D0.world[o->model][b];
            flmatGetTrans(pos, (f32 *)&m);
            flmatSetTrans(v[0], v[1], v[2], (f32 *)&o->parts[b]);
        }
        o->frame += 2;
        n = 0;
        for (b = 0; b < 6; b++) {
            if (o->done[b] == 0x3F) {
                n++;
            }
        }
        if (n == 6) {
            o->anim = 0;
        }
        break;
    }
}
#endif

void spawn_random_resource_periodic_effect_and_update_packed_cycle_candidate(f32 *pos, s16 *wait) {
    Obj250L *e;
    s16 n;
    s16 t;

    e = create_child_render_work_and_optional_parent_matrix_candidate(NULL, pos, 0, (func_001ADEF0(1) & 0xFFFF) % 3 + 0x24, 0, 0x1A193, delay_effect_visibility_then_sample_and_apply_work_f0_child_rotation);
    if (e == NULL) {
        return;
    }
    *(GlintVec *)&e->pos = *(GlintVec *)pos;
    e->unkC = 0;
    e->unkF0 = 30.0f;
    n = *wait >> 12;
    t = (n == 2) ? 0 : n + 1;
    *wait = t << 12;
    if (t == 0) {
        n = e->unkE / 2 + t * 30 - 4;
    } else {
        n = e->unkE / 2 + (t + 1) * 30 - 4;
    }
    if (n < 0) {
        n = 0;
    }
    *wait |= n;
}

#ifdef VERSION_F2
void func_005B0640(DrawObjFull *o, s32 b, f32 a);
#endif
/* A splash effect (0x41) at t's model's point 0x848 (x, z) and t's height. */
#ifdef VERSION_F2
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(DrawObjFull *o) {
    func_005B0640(o, 10, 1.0f);
#else
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(u8 *t) {
    f32 v[3];
    Obj250L *e;
    u8 *m = FIELD(t, u8 *, 0x34);

    v[0] = FIELD(FIELD(m, u8 *, 0x848), f32, 0x30);
    v[1] = FIELD(t, f32, 0x3C);
    v[2] = FIELD(FIELD(m, u8 *, 0x848), f32, 0x38);
    e = create_child_render_work_and_optional_parent_matrix_candidate(NULL, v, -1, 0x41, 0, 0x1A193, update_effect_with_random_yaw);
    if (e != NULL) {
        e->unk23E = 0x100;
        FIELD(e, f32, 0xA8) = D_00239DCC;
#endif
    }
#ifndef VERSION_F2
}
#endif

#ifdef NON_MATCHING /* the keyframe tables' loads scheduled differently; base register operand order in the copies */
void animate_z_rotation_child_using_split_curve_and_time_tables_candidate(TurnTask *t) {
    s8 j;
    u8 *r;
    SwitchKey *k;
    SwitchKey *e;
    f32 f;
    Mat44 m;

    r = D_00470090;
    switch (t->state) {
    case 0:
        t->state++;
        t->frame = 0;
        t->key = 0;
        t->mtx = *(Mat44 *)(D_00470090 + t->model * 0x40 + 0xB20);
        bind_model_slot_to_external_pose_and_copy_current_pose(t->model, &t->mtx);
        break;
    case 1:
        for (j = 0; j < D_00306590.unkC + 1; j++) {
            if (t->go != 1) {
                continue;
            }
            k = D_0023AB00 + t->key;
            e = D_0023AB04 + t->key;
            f = (k[1].v - k[0].v) * (f32)(t->frame - k[0].t) / (f32)(k[1].t - k[0].t);
            f += k[0].v;
            t->frame++;
            if (e[1].t <= t->frame) {
                t->key++;
                e++;
            }
            if (e[1].t < 0) {
                t->go = 0;
                t->state = 0;
            }
            func_00340310(0, flConvertRtoS(f) & 0xFFFF, 0, &m);
            flmatInit((f32 *)&t->mtx);
            flmatMul33((f32 *)&t->mtx, (f32 *)RPART(t->model), (f32 *)&m);
            t->mtx.m[3][0] = RPART(t->model)->m[3][0];
            t->mtx.m[3][1] = RPART(t->model)->m[3][1];
            t->mtx.m[3][2] = RPART(t->model)->m[3][2];
            t->mtx.m[3][3] = RPART(t->model)->m[3][3];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->model);
        *(Mat44 *)(D_00470090 + t->model * 0x40 + 0xB20) = t->mtx;
        func_005436F0(t);
        break;
    }
}
#endif

/* Loads weapon w's data for player kind (when it holds something). */
void func_00682750(s32 kind, s32 w) {
    char name[0x100];
    u8 *buf = D_00713FC0[kind];

    memset(buf, 0, 0x800);
    if (D_00476DD0[kind].unkC7C != 0) {
        sprintf(name, D_0070BEE0, w);
        gfx_decode_image_dispatch(name, buf, 1, 0);
    }
}

/* func_00550220 for a below 0x10, func_005508A0 for the rest (from 0). */
void route_encoded_interaction_id_to_kind0_or_kind1_actor_placement(u8 a, s32 b) {
    if (a >= 0x10) {
        func_005508A0(a - 0x10, b);
    } else {
        func_00550220(0, a, b);
    }
}
