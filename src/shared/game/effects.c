// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* Making effects. */

#include "common.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"

typedef struct {
    u8 unk0[4];
    u8 unk4;            /* 0x4 */
    u8 unk5;            /* 0x5 */
    u8 unk6;            /* 0x6 */
    u8 unk7;
} EffectPartDef;        /* 0x8 */

typedef struct {
    u8 unk0[0xC];
    u16 nparts;         /* 0xC */
    u8 unkE[4];
    s16 unk12;          /* 0x12 */
} EffectDef;

typedef struct {
    u8 unk0;
    u8 unk1;            /* 0x1 */
    s16 unk2;           /* 0x2 */
    s32 unk4;           /* 0x4 */
    void *owner;        /* 0x8 */
} EffectPart;

/* partIds and parts as one table (the original walks both from one base register). */
typedef struct {
    s16 ids[16];
    EffectPart *parts[16];
} EffectPartTab;

/* Splashes: for each of its owner's bones in D_006D8220 (kind unk4 picks the set in
   D_0023A940), one where the bone is in the water's band and one where it crosses its surface
   (or moves along it), each with its own wait. */
typedef struct {
    s32 bone;
    f32 lo;             /* 0x04: the band, from the water */
    f32 hi;             /* 0x08 */
    f32 vel[3];         /* 0x0C: the splash's */
} SplashBone;           /* 0x18 */

typedef struct {
    f32 prev[11][3];    /* 0x00: each bone's position last frame */
    s8 waitA[11];       /* 0x84 */
    s8 waitB[11];       /* 0x8F */
} SplashState;

typedef struct {
    f32 v[3];
} SplashVec;

/* (weapon flags, D_006E5940: 0x1E0 its class) */
typedef struct {
    u32 flags;
    u8 unk4[0x40];
} EffWeapon;

/* Fields of the enemy set slots (0x60 bytes) and of the things (0xD90) read through their own symbols. */
typedef struct {
    u8 v;
    u8 pad[0x60 - 1];
} SetSlotByte;

typedef struct {
    u8 v;
    u8 pad[0xD90 - 1];
} ThingByte;

typedef struct {
    u16 id;             /* the effect */
    u8 unk2[2];
    u32 flags;
} EffectKindF;

/* An effect part as its pool holds it (EffectPart is its start). */
typedef struct {
    s8 used;
    u8 unk1[0x6F];
} EffectPartSlot;

extern Obj250L *D_0023BDC8;     /* the free list */
extern Obj250L *D_0023BDC4;
extern Obj250L *D_0023BDD0[2];  /* each list's last */
extern Obj250L *D_0023BDD8[2];  /* each list's first */
extern u8 D_00363950[];
extern u8 D_003639B0[];
extern s8 D_00363BB0[];
extern f32 D_0048BE14[4];
extern u8 *D_0036396C[];      /* (one pointer; an array so it is not gp-addressed) */
extern u8 D_00343030[];
extern f32 D_00239CE8;
extern f32 D_00239D00;
extern f32 D_00239D04;
extern f32 D_00239D08;
extern f32 D_00239D0C;
extern f32 D_00239D10;
extern s8 D_0023A940[4][2];     /* per kind: its first SplashBone, how many */
extern SplashBone D_006D8220[];
extern f32 D_006D8580[][3];
extern u16 D_0048AEAA[];
extern u8 D_006DE4B6[];
extern u8 D_006DE4B3[];

/* An effect shows while the room matrix it follows (unk30) is drawn. */

extern EffWeapon D_006E5940[];
extern SetSlotByte D_0071A031[];        /* an enemy set slot's thing */
extern ThingByte D_004001F1[];          /* a thing's bone others aim at (0x551) */
extern Thing D_003FFCA0[50];
extern EffectKindF D_006D5660[];

void *memset(void *p, s32 c, u32 n);
void append_render_work_to_bank_tail(Obj250L *p, u8 list);
void prepend_render_work_to_bank_head(Obj250L *p, u8 list);
void insert_render_work_before_anchor(Obj250L *at, Obj250L *p, u8 list);
void insert_render_work_after_anchor(Obj250L *at, Obj250L *p, u8 list);
s16 func_003426E0(s32 id);     /* s32: create_render_work_for_resolved_resource_candidate extends its s16 id for the call */
void initialize_render_work_resource_and_unit_parameters(Obj250L *p, s16 kind);
EffectPart *func_00620610(void);
void func_00620670(EffectPart *e);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void func_00340410(f32 *out, const f32 *a, const f32 *b);
void update_region_admitted_effect_from_character_joint_with_table_height_offset(Obj250L *p);
void flmatCopy(Mat44 *dst, const Mat44 *src);
void update_delayed_sampled_effect_with_restart_release_or_hold_completion_modes(Obj250L *p);
void spawn_effect_by_id_palette_with_optional_vector_and_counter_candidate(s16 kind, Mat44 *m, f32 *ofs, s16 c);
void periodically_emit_effect7_at_owner_floor_when_status_and_room_admit(Obj250L *p);
void flmatInit(Mat44 *m);
void flmatCopy33(Mat44 *dst, Mat44 *src);
void update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate(Obj250L *p);
void func_005B99B0(Obj250L *p);
void func_00620530(Obj250L *p);
void func_005BA250(Obj250L *p);
void sample_effect_children_until_signed_lifetime_expires_with_optional_random_yaw(Obj250L *p);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
s16 get_resource_action_class_as_signed_byte_adapter_candidate(s32 slot);
ItemInfo *ItemSlot_GetInfo(s32 i);
u8 select_actor_inventory_slot_compatible_with_resource_candidate(DrawObjFull *o, s32 slot, s32 kind);
s32 single_actor_special_reason_or_slot_flag(DrawObjFull *o);
void func_00346E40(DrawObjFull *o, s32 bone, Thing *t, u8 at, s16 *angle);
void func_00346BB0(s16 *v, s32 to, s32 step);
void add_rotated_local_velocity_to_pose_work_xyz(Obj250L *t);
void func_00554810(Obj250L *p);
void attenuate_spatial_sound_then_request_or_change_candidate(s32 a, s32 b, u8 c, s32 d, s32 e, s32 f, u8 g);
void dispatch_eight_follow_work_variants_to_parent_grid_or_timed_scalar_handlers(Obj250L *e);
void flmatRotY33(Mat44 *m, f32 a);
void clear_pose_work_active_and_render_flags_then_return_pool_record(Obj250L *e);
void construct_action_two_substate_b_bound_orange_primary_light_candidate(void *owner, Vec3 *pos);
u8 sample_child_transform_with_flags_and_actor_offsets_candidate(Obj250L *p, EffectPart *part, s16 id, s16 a);

/* A free effect in list (where: 0 first, 1 last, 2 after at, 3 before at). */
Obj250L *func_00620280(Obj250L *at, u8 list, s8 where) {
    Obj250L *p = NULL;

    if (D_0023BDC0 != 0) {
        p = D_0023BDC8;
        D_0023BDC8 = p->prev;
        if (--D_0023BDC0 == 0) {
            D_0023BDC4 = NULL;
        }
        memset(p, 0, sizeof(Obj250L));
        p->unk6 = D_0023BDCC[list];
        p->unk2 = list + 6;
        p->list = list;
        D_0023BDCC[list]++;
        switch (where) {
        case 0:
            append_render_work_to_bank_tail(p, list);
            break;
        case 1:
            prepend_render_work_to_bank_head(p, list);
            break;
        case 2:
            insert_render_work_before_anchor(at, p, list);
            break;
        case 3:
            insert_render_work_after_anchor(at, p, list);
            break;
        }
    }
    return p;
}

/* Puts p first in list. */
#pragma push

#pragma optimization_level 4

void append_render_work_to_bank_tail(Obj250L *p, u8 list) {
    if (D_0023BDD8[list] == NULL && D_0023BDD0[list] == NULL) {
        D_0023BDD0[list] = p;
        D_0023BDD8[list] = p;
        return;
    }
    p->prev = NULL;
    p->next = D_0023BDD8[list];
    D_0023BDD8[list]->prev = p;
    D_0023BDD8[list] = p;
}

#pragma pop

/* Puts p last in list. */
#pragma push

#pragma optimization_level 4

void prepend_render_work_to_bank_head(Obj250L *p, u8 list) {
    if (D_0023BDD8[list] == NULL && D_0023BDD0[list] == NULL) {
        D_0023BDD0[list] = p;
        D_0023BDD8[list] = p;
        return;
    }
    p->next = NULL;
    p->prev = D_0023BDD0[list];
    D_0023BDD0[list]->next = p;
    D_0023BDD0[list] = p;
}

#pragma pop

/* Puts p before at in list. */
void insert_render_work_after_anchor(Obj250L *at, Obj250L *p, u8 list) {
    if (at->prev == NULL) {
        p->prev = NULL;
        p->next = at;
        at->prev = p;
        D_0023BDD8[list] = p;
    } else {
        p->prev = at->prev;
        p->next = at;
        at->prev->next = p;
        at->prev = p;
    }
}

/* Puts p after at in list. */
void insert_render_work_before_anchor(Obj250L *at, Obj250L *p, u8 list) {
    if (at->next == NULL) {
        p->next = NULL;
        p->prev = at;
        at->next = p;
        D_0023BDD0[list] = p;
    } else {
        p->prev = at;
        p->next = at->next;
        at->next->prev = p;
        at->next = p;
    }
}

/* A new effect of model id (none when it isn't loaded). */
Obj250L *create_render_work_for_resolved_resource_candidate(s16 id) {
    Obj250L *p;
    s16 k = func_003426E0(id);

    if (k != -1) {
        if ((p = func_00620280(NULL, 0, 1)) != NULL) {
            initialize_render_work_resource_and_unit_parameters(p, k);
        }
        return p;
    }
    return NULL;
}

/* Starts an effect from its definition: a part for each (made when there is room). */
void initialize_render_work_child_matrix_records_candidate(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask) {
    EffectPartTab *tab = (EffectPartTab *)p->partIds;
    EffectPart *e;
    s32 i;

    p->unk0 = 1;
    p->unkC = 0;
    p->unk240 = p->unkE = def->unk12;
    p->unk10 = 0;
    p->unk12 = 0;
    p->nparts = 0;
    p->unk1FF = 1;
    p->unk1F4 = D_00363950;
    p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
    for (i = 0; i < def->nparts; i++, parts++) {
        if ((e = func_00620610()) != NULL) {
            e->owner = p;
            e->unk2 = func_003426E0(parts->unk4);
            e->unk1 = parts->unk5;
            e->unk4 = p->flags;
            if (!(mask & (1 << i))) {
                e->unk4 |= 0x800;
            }
            tab->ids[i] = parts->unk6;
            p->nparts++;
        } else {
            tab->ids[i] = -1;
        }
        tab->parts[i] = e;
    }
}

/* Frees effect p's parts. */
void release_render_work_child_matrix_records_candidate(Obj250L *p) {
    EffectPartTab *tab = (EffectPartTab *)p->partIds;
    s32 i;

    for (i = 0; i < p->nparts; i++) {
        func_00620670(tab->parts[i]);
    }
}

/* t's matrix from its angles and position. */
void build_render_work_matrix_from_short_angles_and_position_candidate(Thing *t) {
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
    t->mtx[15] = 1.0f;
}

/* Gives effect p and its parts the colour (r, g, b) at full strength (flag 0x40). */
void set_render_work_and_children_three_float_parameter_override_candidate(Obj250L *p, f32 r, f32 g, f32 b) {
    EffectPartTab *tab;
    EffectPart *e;
    s32 i;

    if (p != NULL) {
        tab = (EffectPartTab *)p->partIds;
        p->flags |= 0x40;
        FIELD(p, f32, 0x208) = r;
        FIELD(p, f32, 0x20C) = g;
        FIELD(p, f32, 0x210) = b;
        FIELD(p, f32, 0x214) = 1.0f;
        for (i = 0; i < p->nparts; i++) {
            e = tab->parts[i];
            if (e != NULL) {
                e->unk4 |= 0x40;
                FIELD(e, f32, 0xC) = r;
                FIELD(e, f32, 0x10) = g;
                FIELD(e, f32, 0x14) = b;
                FIELD(e, f32, 0x18) = 1.0f;
            }
        }
    }
}

/* Puts o's 0x1E4 point s along the line from the camera to e, and e there. */
#pragma push

/* match: common-subexpression removal off, so field addresses are not kept in saved registers. */
#pragma opt_common_subs off

/* o is knocked down: facing the hit (from model point 0x874) or not picks the motion; already
   hurt (unk544) or out (status 0x80) it goes to action 3 step 0x11 / 0x10 instead. */
void adjust_child_position_relative_to_camera_candidate(u8 *o, Obj250L *e, f32 s) {
    f32 dir[4];

    func_00340410(dir, D_00306338, (f32 *)((u8 *)e + 0x24));
    func_00340FC0(s, dir, (f32 *)((u8 *)e + 0x24), (f32 *)(o + 0x1E4));
    FIELD(e, f32, 0x24) = FIELD(o, f32, 0x1E4);
    FIELD(e, f32, 0x28) = FIELD(o, f32, 0x1E8);
    FIELD(e, f32, 0x2C) = FIELD(o, f32, 0x1EC);
}

#pragma pop

/* e's colour from D_0048BE14 (set_render_work_and_children_three_float_parameter_override_candidate), its 0xA8 from the fourth, flag 0x100. */
void func_005BA250(Obj250L *e) {
    set_render_work_and_children_three_float_parameter_override_candidate(e, D_0048BE14[0], D_0048BE14[1], D_0048BE14[2]);
    FIELD(e, f32, 0xA8) = D_0048BE14[3];
    e->unk23E |= 0x100;
}

/* Sets an effect's kind and its variant (-1: a random one of the kind's). */
void select_render_work_resource_variant_candidate(Obj250L *p, u16 id, s16 variant) {
    s8 *counts = D_00363BB0;
    u8 *first = D_003639B0;

    p->id = id;
    p->unk23A = func_003426E0((s16)id);
    if (variant == -1) {
        variant = counts[id];
        if (variant > 0) {
            variant = (s16)((func_001ADEF0(1) & 0xFFFF) % (s16)(s32)variant);
        }
    }
    p->unk206 = variant + first[id];
}

/* The definition (and its parts) of effect n. */
void resolve_global_scene_track_header_and_relative_group_pointer(s32 unused, void **out, s32 n) {
    s32 *def = (s32 *)(D_0036396C[0] + n * 0x14);
    u8 *part = D_0036396C[0] + def[0];

    out[0] = def;
    out[1] = part;
}

/* (Room 0x18) three of effect 0x21 around a player. */
void construct_up_to_three_parent_bound_resource21_effect_variants_in_scenario18(DrawObjFull *player) {
    void *def[2];
    void *d0;
    void *d1;
    Obj250L *p;
    s32 i;

    if (D_00306590.unk1A != 0x18) {
        return;
    }
    if (func_003426E0(0x21) == -1) {
        return;
    }
    for (i = 0; i < 3; i++) {
        if ((p = func_00620280(NULL, 0, 1)) == NULL) {
            return;
        }
        select_render_work_resource_variant_candidate(p, 0x21, 0);
        resolve_global_scene_track_header_and_relative_group_pointer((s32)p, def, (u16)p->unk206);
        d0 = def[0];
        d1 = def[1];
        p->update = update_region_admitted_effect_from_character_joint_with_table_height_offset;
        p->kind = 0xC;
        p->draw = D_00343030;
        p->mtx = NULL;
        p->target = player;
        p->flags = 0x1AB93;
        initialize_render_work_child_matrix_records_candidate(p, d0, d1, -1);
        p->unk5 = i;
        p->unk1FF = 0;
    }
}

/* A new effect id (variant) with flags and update, at ofs (from m when given: the effect keeps
   a copy of it); mask says which of its parts show. */
Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update) {
    void *def[2];
    EffectDef *d;
    EffectPartDef *parts;
    Obj250L *p;

    if ((p = create_render_work_for_resolved_resource_candidate(id)) != NULL) {
        select_render_work_resource_variant_candidate(p, id, variant);
        resolve_global_scene_track_header_and_relative_group_pointer((s32)p, def, (u16)p->unk206);
        d = def[0];
        parts = def[1];
        p->update = update;
        p->unk4 = 0;
        p->draw = D_00343030;
        p->ofs[0] = ofs[0];
        p->ofs[1] = ofs[1];
        p->ofs[2] = ofs[2];
        p->mtx = NULL;
        if (m != NULL) {
            flmatCopy(&p->unk50, m);
            p->mtx = &p->unk50;
        }
        p->flags = flags | 0xA000;
        initialize_render_work_child_matrix_records_candidate(p, d, parts, mask);
    }
    return p;
}

/* create_child_render_work_and_optional_parent_matrix_candidate with update_delayed_sampled_effect_with_restart_release_or_hold_completion_modes as the update. */
Obj250L *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags) {
    return create_child_render_work_and_optional_parent_matrix_candidate(m, ofs, mask, id, variant, flags, update_delayed_sampled_effect_with_restart_release_or_hold_completion_modes);
}

/* Effect kind (its mask from D_006DE480) on matrix m at ofs (or 0), its 0xC set to c. */
#ifdef NON_MATCHING   /* 7 off: kind is passed on unextended (as an s16 parameter would be) yet indexes the table */
void spawn_effect_by_id_palette_with_optional_vector_and_counter_candidate(s16 kind, Mat44 *m, f32 *ofs, s16 c) {
    f32 zero[3] = {0};
    Obj250L *e;

    if (ofs == NULL) {
        ofs = zero;
    }
    e = create_child_render_work_with_default_callback_tail_adapter_candidate(m, ofs, D_006DE480[kind], kind, 0, 0x1A193);
    if (e != NULL) {
        e->unkC = c;
    }
}
#endif

/* (A poisoned player) its effect. */
void construct_context_attached_type15_effect_with_random_counter_candidate(DrawObjFull *player) {
    Obj250L *p;

    if ((p = create_render_work_for_resolved_resource_candidate(7)) != NULL) {
        select_render_work_resource_variant_candidate(p, 7, -1);
        p->unk0 = 1;
        p->unk1 = 0;
        p->update = periodically_emit_effect7_at_owner_floor_when_status_and_room_admit;
        p->draw = D_00341EB0;
        p->kind = 0x15;
        p->unk4 = 0;
        p->target = player;
        p->unkC = (s16)func_001ADEF0(1) & 0xF;
    }
}

/* The effects some items carry (a glow and the like), started on their thing o. */
void func_005AEA90(ItemObj *o, s8 quiet) {
    Mat44 m;
    f32 ofs[3];
    s8 kind;
    s16 n;
    Obj250L *e;
    Obj250L *e2;

    e = NULL;
    {   /* (an inlined byte-wise clear, as in many of the game's functions) */
        u8 *q = (u8 *)ofs;
        s32 k = sizeof(ofs);

        if (q != NULL) {
            do {
                *q++ = 0;
            } while (--k != 0);
        }
    }
    n = 0;
    if (o == NULL) {
        return;
    }
    flmatInit(&m);
    flmatCopy33(&m, (Mat44 *)o->mat);
    switch (o->id) {
    case 0x72:
        ofs[1] = D_00239CE8;
        e = create_child_render_work_and_optional_parent_matrix_candidate(&m, ofs, 0, 0x27, 0, 0x1A193, update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate);
        kind = 0;
        n = 1;
        break;
    case 0x3200:
        ofs[1] = -1.0f;
        e = create_child_render_work_and_optional_parent_matrix_candidate(&m, ofs, 0xFFFF, 0x7F, 0, 0x1A193, update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate);
        kind = 6;
        n = 1;
        if (quiet == 0) {
            e->unk10 = e->unkE;
            e->unkE = 2;
        }
        break;
    case 0x1C:
        ofs[1] = D_00239D00;
        ofs[2] = D_00239D04;
        e = create_child_render_work_and_optional_parent_matrix_candidate(&m, ofs, 0, 0x44, 0, 0x1A193, update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate);
        kind = 3;
        n = 0xE;
        break;
    case 0x1D:
        ofs[1] = D_00239D08;
        ofs[2] = 3.5f;
        e2 = create_child_render_work_and_optional_parent_matrix_candidate(&m, ofs, 0, 0x40, 0, 0x1A193, update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate);
        if (e2 != NULL) {
            e2->target = o;
            e2->unk1FF = 4;
            e2->unk234 = o->id;
            e2->unk23C = 0x15;
        }
        ofs[1] = D_00239D00;
        ofs[2] = D_00239D04;
        e = create_child_render_work_and_optional_parent_matrix_candidate(&m, ofs, 0x20, 0x3F, 0, 0x1A193, update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate);
        kind = 3;
        n = 0x4E;
        break;
    case 0x135:
        ofs[1] = D_00239D00;
        ofs[2] = D_00239D04;
        e = create_child_render_work_and_optional_parent_matrix_candidate(&m, ofs, 0, 0x43, 0, 0x1A193, update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate);
        kind = 3;
        n = 0xE;
        break;
    case 0x75:
        ofs[0] = D_00239D0C;
        ofs[1] = D_00239D10;
        e = create_child_render_work_and_optional_parent_matrix_candidate(&m, ofs, 0, 0x91, 0, 0x1A193, update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate);
        kind = 5;
        if (e != NULL) {
            e->unkEC = 10.0f;
        }
        n = 0xA5;
        break;
    }
    if (e != NULL) {
        e->kind = 0x1C;
        e->target = o;
        e->unk1FF = kind;
        e->unk234 = o->id;
        e->unk23C = n;
    }
}

/* Starts t's effect n (a kind 0x32 effect following t), except for type 1's flagged variants. */
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(Thing *t, s8 n) {
    Obj250L *p;

    if (t->kind == 1 && D_00357500[1].defs[t->def].unk5 == 1) {
        return;
    }
    p = func_00620280(NULL, 0, 1);
    if (p != NULL) {
        p->unk0 = 1;
        p->unk1 = 0;
        p->update = func_005B99B0;
        p->draw = D_00341EB0;
        p->kind = 0x32;
        p->unk4 = n;
        p->target = t;
    }
}

/* Runs the update of every effect in list. */
void func_006206F0(u8 list) {
    Obj250L *p;

    for (p = D_0023BDD8[list]; p != NULL; p = p->next) {
        ((void (*)(Obj250L *))p->update)(p);
    }
}

#ifdef NON_MATCHING   /* s-register numbering; the original reads p[1] through an address register */
void func_005B99B0(Obj250L *e) {
    DrawObjFull *o = e->target;
    SplashState *st = (SplashState *)&e->partIds;
    SplashBone *d;
    Mat44 *m;
    Obj250L *x;
    s32 i;
    s32 fl;
    s16 r;
    f32 w;
    f32 top;
    f32 lo;
    f32 hi;
    u8 k;
    f32 p[3];
    f32 c[3];
    s32 n;

    if (o->active == 0 || o->visible == 0) {
        func_00620530(e);
        return;
    }
    n = D_0023A940[e->unk4][1];
    if (e->unk8[0] == 0) {
        if (!(D_0048AEAA[0] & 1)) {
            func_00620530(e);
            return;
        }
        for (i = 0; i < n; i++) {
            st->waitB[i] = 1;
        }
        e->unk8[0] = 1;
    }
    *(SplashVec *)p = *(SplashVec *)o->unk38;
    p[1] += 200.0f;
    w = Coll_GetFloorHeight(p, &k, 0x81);
    if (k != 0x81) {
        return;
    }
    top = 3.0f + w;
    d = &D_006D8220[D_0023A940[e->unk4][0]];
    for (i = 0; i < n; i++, d++) {
        fl = 0;
        m = ((Mat44 **)((u8 *)o->model + 0x820))[d->bone];
        *(SplashVec *)p = *(SplashVec *)m->m[3];
        lo = w + d->lo;
        hi = w + d->hi;
        if (st->waitA[i] >= 0) {
            st->waitA[i]--;
        }
        if (!(p[1] < lo) && p[1] <= hi) {
            fl = 4;
            if (st->waitA[i] < 0) {
                fl |= 1;
            }
        }
        if (st->waitB[i] >= 0) {
            st->waitB[i]--;
        }
        if (st->waitB[i] < 0) {
            if ((st->prev[i][1] <= hi && !(p[1] <= hi)) || (!(st->prev[i][1] < hi) && p[1] < hi)) {
                fl |= 2;
            } else if (fl & 4) {
                if (!(func_00341860((p[0] - st->prev[i][0]) * (p[0] - st->prev[i][0]) +
                                    (p[2] - st->prev[i][2]) * (p[2] - st->prev[i][2])) < 8.0f)) {
                    fl |= 2;
                }
            }
        }
        *(SplashVec *)st->prev[i] = *(SplashVec *)p;
        if (!(fl & 3)) {
            continue;
        }
        c[0] = p[0];
        c[1] = top;
        c[2] = p[2];
        if (e->unk4 == 1) {
            flvecApplyMat33(p, D_006D8580[i], (f32 *)m);
            c[0] += p[0];
            c[2] += p[2];
        }
        r = func_001ADEF0(1);
        if (fl & 1) {
            x = create_child_render_work_and_optional_parent_matrix_candidate(NULL, c, D_006DE4B6[0], 0x36, 0, 0x1A193, sample_effect_children_until_signed_lifetime_expires_with_optional_random_yaw);
            if (x != NULL) {
                *(SplashVec *)x->unkB4 = *(SplashVec *)d->vel;
                x->unk92 = r;
                x->unk23E = 6;
                func_005BA250(x);
                st->waitA[i] = 10;
            }
        }
        if (fl & 2) {
            x = create_child_render_work_and_optional_parent_matrix_candidate(NULL, c, D_006DE4B3[0], 0x33, 0, 0x1A193, sample_effect_children_until_signed_lifetime_expires_with_optional_random_yaw);
            if (x != NULL) {
                *(SplashVec *)x->unkB4 = *(SplashVec *)d->vel;
                x->unk23E = 4;
                func_005BA250(x);
                st->waitB[i] = 15;
            }
        }
    }
}
#endif

void set_work_visibility_from_selected_bit_of_global_effect_mask_candidate(Obj250L *p) {
    if (D_003AEF6C[0] & (1 << p->unk30)) {
        p->unk1 = 1;
    } else {
        p->unk1 = 0;
    }
}

/* Whether o can load the weapon in slot now (not full, and ammunition of its kinds at hand,
   select_actor_inventory_slot_compatible_with_resource_candidate). */
s32 test_resource_below_capacity_and_available_compatible_inventory_quantity(DrawObjFull *o, s32 slot) {
    u16 w = get_resource_action_class_as_signed_byte_adapter_candidate(slot);
    s16 n;

    if (o->unkBA0 & 8) {
        return 0;
    }
    if (slot == 0) {
        return 0;
    }
    n = D_003967D0[slot & 0xFF].unk24;
    if (!(n < ItemSlot_GetInfo(slot)->max)) {
        return 0;
    }
    switch (D_006E5940[w].flags & 0x1E0) {
    case 0x20:
    case 0x40:
        if (select_actor_inventory_slot_compatible_with_resource_candidate(o, slot, 0xC) != 0xFF) {
            break;
        }
        /* fall through */
    case 0x80:
    case 0x100:
        if (select_actor_inventory_slot_compatible_with_resource_candidate(o, slot, 1) != 0xFF) {
            break;
        }
        return 0;
    default:
        return 0;
    }
    return 1;
}

#ifdef VERSION_F2
Thing *func_0063E0D0(u8 slot);

void func_00346CD0(s16 *angle, f32 *from, f32 *to);

void Angle_Ease(s16 *out, s16 *v, s16 *to, f32 a, f32 b);
#endif

/* Our player's gun elevation (0xBC8) from the stick's up and down (ctrl bits 1, 2): eased toward +-0x1FFF when
   smooth, else set to +-0x2000; a computer partner (offline) aims at its target's thing (0xCDC, an enemy set slot)
   instead, within +-0x2000. File 2 aims that way at the target for our player too while button 0x800 is held,
   easing toward it (from the model's bone 0x84C to the thing's bone 0x551, 80 lower for weapons with flag
   0x1000000). */
#ifdef VERSION_F2
void update_local_actor_resource_pose_pitch_candidate(DrawObjFull *o, s32 smooth) {
    f32 from[3];
    f32 to[3];
    s16 angle[4];
    Thing *t = NULL;
    u8 **bones;
    f32 *b;

    if (o->type == 1) {
        return;
    }
    if (o->kind != D_0048BF60.unk1D) {
        return;
    }
    if (is_idle() == 1 && o->unkB9C && single_actor_special_reason_or_slot_flag(o)) {
        o->unkBC8 = 0;
        return;
    }
    if (o->unkCDC != 0xFF) {
        t = func_0063E0D0(o->unkCDC);
    }
    if ((is_idle() == 1 && o->unkB9C) || (o->ctrl.cur & 0x800)) {
        if (t != NULL && t->active != 0) {
            *(Vec3 *)from = *(Vec3 *)(*(u8 **)((u8 *)o->model + 0x84C) + 0x30);
            if (t->model == NULL) {
                *(Vec3 *)to = *(Vec3 *)t->pos;
            } else {
                bones = (u8 **)((u8 *)t->model + 0x820);
                if (bones[0] != NULL) {
                    b = (f32 *)(bones[t->unk551] + 0x30);
                } else {
                    b = t->pos;
                }
                *(Vec3 *)to = *(Vec3 *)b;
            }
            if (ItemSlot_GetInfo(o->unkC7C)->flags & 0x1000000) {
                to[1] -= 80.0f;
            }
            func_00346CD0(angle, from, to);
            Angle_Ease(&o->unkBC8, &o->unkBC8, angle, 1.0f, 4.0f);
            if (o->unkBC8 > 0x2000) {
                o->unkBC8 = 0x2000;
            }
            if (o->unkBC8 < -0x2000) {
                o->unkBC8 = -0x2000;
            }
        }
        return;
    }
    if (smooth) {
        switch (o->ctrl.cur & 3) {
        case 1:
            func_00346BB0(&o->unkBC8, 0x1FFF, 0x492);
            break;
        case 2:
            func_00346BB0(&o->unkBC8, -0x1FFF, 0x492);
            break;
        default:
            func_00346BB0(&o->unkBC8, 0, 0xAAA);
            break;
        }
    } else {
        switch (o->ctrl.cur & 3) {
        case 1:
            o->unkBC8 = 0x2000;
            break;
        case 2:
            o->unkBC8 = -0x2000;
            break;
        default:
            o->unkBC8 = 0;
            break;
        }
    }
}
#else
void update_local_actor_resource_pose_pitch_candidate(DrawObjFull *o, s32 smooth) {
    s16 angle[4];

    Thing *t;

    u8 k;

    if (o->type == 1) {
        return;
    }

    if (o->kind != D_0048BF60.unk1D) {
        return;
    }

    if (is_idle() == 1 && o->isNpc) {
        if (single_actor_special_reason_or_slot_flag(o)) {
            o->unkBC8 = 0;

            return;
        }

        if (o->unkCDC != 0xFF && (k = D_0071A031[o->unkCDC].v, t = &D_003FFCA0[k], t->active != 0)) {
            func_00346E40(o, 0xB, t, D_004001F1[k].v, angle);

            o->unkBC8 = angle[0];

            if (o->unkBC8 > 0x2000) {
                o->unkBC8 = 0x2000;
            }

            if (o->unkBC8 < -0x2000) {
                o->unkBC8 = -0x2000;
            }
        } else {
            o->unkBC8 = 0;
        }

        return;
    }

    if (smooth) {
        switch (o->ctrl.cur & 3) {
        case 1:
            func_00346BB0(&o->unkBC8, 0x1FFF, 0x492);

            break;

        case 2:
            func_00346BB0(&o->unkBC8, -0x1FFF, 0x492);

            break;

        default:
            func_00346BB0(&o->unkBC8, 0, 0xAAA);

            break;
        }
    } else {
        switch (o->ctrl.cur & 3) {
        case 1:
            o->unkBC8 = 0x2000;

            break;

        case 2:
            o->unkBC8 = -0x2000;

            break;

        default:
            o->unkBC8 = 0;

            break;
        }
    }
}
#endif

/* Moves t by its unkC0 vector turned by its rotation. */
#ifdef NON_MATCHING   /* the original loads the vector's y and z before the position's (6 off) */
void add_rotated_local_velocity_to_pose_work_xyz(Obj250L *t) {
    Mat44 m;
    f32 v[3];

    flmatInit(&m);
    func_00340310(FIELD(t, s16, 0x90), t->unk92, FIELD(t, s16, 0x94), (f32 *)&m);
    flvecApplyMat33(v, (f32 *)t->unkC0, (f32 *)&m);
    t->pos.x += v[0];
    t->pos.y = v[1] + t->pos.y;
    t->pos.z = v[2] + t->pos.z;
}
#endif

/* Sets effect p up as kind 0xF, entry k of D_006D5660 (with b), for owner. */
void func_00554740(Obj250L *p, s32 k, s32 b, DrawObjFull *owner) {
    void *def[2];

    p->kind = 0xF;
    p->unk4 = k;
    p->unk5 = b;
    p->update = func_00554810;
    p->draw = NULL;
    p->unk32[0] = 0;
    p->unk32[1] = owner->unkB98;
    p->flags = D_006D5660[k].flags;
    p->target = owner;
    select_render_work_resource_variant_candidate(p, D_006D5660[k].id, 0);
    resolve_global_scene_track_header_and_relative_group_pointer((s32)p, def, (u16)p->unk206);
    initialize_render_work_child_matrix_records_candidate(p, def[0], def[1], (p->flags & 0x800) ? 0 : -1);
    FIELD(p, void *, 0x98) = owner;
}

/* attenuate_spatial_sound_then_request_or_change_candidate (0xC) with a and b for an owner whose unk554 or variant is set. */
void request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(Thing *t, s32 a, s32 b) {
    s32 k = t->unk554;

    if (k != 0 || t->variant != 0) {
        attenuate_spatial_sound_then_request_or_change_candidate(0xC, a, k, b, 1, 0, t->variant);
    }
}

/* Takes a free effect part (of the 0x100 at D_00306590.unk84); NULL when none is free. */
EffectPart *func_00620610(void) {
    EffectPartSlot *p;
    s32 i;

    if (D_0023BDBC == 0) {
        return NULL;
    }
    for (p = (EffectPartSlot *)D_00306590.unk84, i = 0; i < 0x100; i++, p++) {
        if (p->used == 0) {
            p->used = 1;
            D_0023BDBC--;
            return (EffectPart *)p;
        }
    }
    return NULL;
}

/* A new effect in list `list` drawn by D_00341EB0, with update, b and owner. */
void create_render_work_with_callback_and_owner_candidate(void *owner, void *update, s32 b, u8 list) {
    Obj250L *e = func_00620280(NULL, list, 1);

    if (e != NULL) {
        e->unk0 = 1;
        e->update = update;
        e->unk4 = b;
        e->draw = D_00341EB0;
        FIELD(e, void *, 0x28) = owner;
    }
}

/* A new effect in list 1 for target, updated by dispatch_eight_follow_work_variants_to_parent_grid_or_timed_scalar_handlers, with b. */
Obj250L *construct_secondary_follow_work_with_parent_variant_and_shared_render_callback(void *target, s32 b) {
    Obj250L *e = func_00620280(NULL, 1, 0);

    if (e == NULL) {
        return NULL;
    }
    e->unk0 = 1;
    e->unk4 = b;
    e->unk30 = b;
    FIELD(e, u8, 0x1FE) = 1;
    e->target = target;
    e->update = dispatch_eight_follow_work_variants_to_parent_grid_or_timed_scalar_handlers;
    e->draw = D_00341EB0;
    e->unk1F4 = D_0036397C;
    return e;
}

/* Turns the vector v round the y axis by ang (0x10000 a turn). */
void rotate_vector_by_low16_turn_angle_about_y_candidate(f32 *v, s32 ang) {
    Mat44 m;

    flmatInit(&m);
    flmatRotY33(&m, turn65536_units_to_radians_single_wrap((u16)ang));
    flvecApplyMat33_2(v, (f32 *)&m);
}

/* In room 0x14 of scenario 1, with at least 8 effects free: makes the seven effects 1 to 7 of
   construct_secondary_follow_work_with_parent_variant_and_shared_render_callback (stopping when one can't be made). */
void spawn_seven_parentless_follow_work_variants_in_scenario1_room14(void) {
    s32 i;

    if (D_00306590.unk1A == 1 && D_00306590.unk1C == 0x14 && D_0023BDC0 >= 8) {
        for (i = 1; i < 8; i++) {
            if (construct_secondary_follow_work_with_parent_variant_and_shared_render_callback(NULL, i) == NULL) {
                break;
            }
        }
    }
}

/* An effect's update: step 0 takes its owner's position as its offset and waits 10 frames in
   step 1, then clear_pose_work_active_and_render_flags_then_return_pool_record. */
void func_00553300(Obj250L *e) {
    switch (e->unk8[0]) {
    case 0:
        e->unk8[0]++;
        e->unkC = 10;
        *(Vec3 *)e->ofs = *(Vec3 *)FIELD(e, DrawObjFull *, 0x28)->unk38;
        break;
    case 1:
        if (--e->unkC <= 0) {
            clear_pose_work_active_and_render_flags_then_return_pool_record(e);
        }
        break;
    }
}

/* An effect's update: step 0 lowers its z by 400; step 1 counts unkC down while unk116 is
   clear. */
void func_00553990(Obj250L *e) {
    switch (e->unk8[0]) {
    case 0:
        e->unk8[0]++;
        e->pos.z -= 400.0f;
        break;
    case 1:
        if (FIELD(e, u8, 0x116) == 0) {
            e->unkC--;
        }
        break;
    }
}

/* An effect's update: step 0 hides it, makes effect 0x55 at its position and tells its owner
   (construct_action_two_substate_b_bound_orange_primary_light_candidate); after 0x4B frames it sets bit 0 of unk115 and clear_pose_work_active_and_render_flags_then_return_pool_record. */
void spawn_effect55_and_scene_position_response_then_count_down_hidden_pose_work(Obj250L *e) {
    if (e->unk8[0] == 0) {
        e->unk8[0] = 1;
        e->unk1 = 0;
        create_child_render_work_with_default_callback_tail_adapter_candidate(NULL, &e->pos.x, D_006DE480[0x55], 0x55, 0, 0x1A193);
        e->unk12 = 0x4B;
        e->unkC = 0x4B;
        construct_action_two_substate_b_bound_orange_primary_light_candidate(FIELD(e, void *, 0x28), &e->pos);
    }
    if (e->unkC-- < 0) {
        e->unk8[0]++;
        FIELD(e, u8, 0x115) |= 1;
        clear_pose_work_active_and_render_flags_then_return_pool_record(e);
    }
}

/* An effect's update: every part through sample_child_transform_with_flags_and_actor_offsets_candidate (its result kept from 0xF4), unk10 up
   and unkE down by 2; step 2 once unkE is below 0. */
void advance_room_gated_effect_channels_and_countdown_by_two_candidate(Obj250L *e) {
    EffectPartTab *tab = (EffectPartTab *)e->partIds;
    s32 i;
    EffectPart *part;
    s32 id;

    for (i = 0; i < e->nparts; i++) {
        id = tab->ids[i];
        part = tab->parts[i];
        e->unkF4[i] = sample_child_transform_with_flags_and_actor_offsets_candidate(e, part, id, e->unk23E);
    }
    e->unk10 += 2;
    e->unkE -= 2;
    if (e->unkE < 0) {
        e->unk8[0] = 2;
    }
}
