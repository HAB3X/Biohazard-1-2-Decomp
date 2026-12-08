// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* The room's things: the enemies (and such) its enemy sets place, from the pool D_003FFCA0. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

typedef struct {
    u8 unk0[0xD90];
} ObjD90;
#define BIT(a, n) ((a)[(n) >> 5] & (1 << ((n) & 0x1F)))

typedef struct {
    f32 v[3];
} ThingVec;

typedef struct {
    f32 v[3];
} SeePos;

/* An object whose first byte says it is in use. */
typedef struct {
    s8 active;
    u8 unk1[0x1EF];
} Obj1F0View;

typedef struct {
    s8 active;
    u8 unk1[0xBF];
} ObjC0View;
typedef struct {
    s8 active;
    u8 unk1[0xB97];
    u8 set;
    u8 unkB99[0xD90 - 0xB99];
} ThingSetView;

typedef struct {
    f32 speed;
    u8 unk4[8];
} ThingSpeed;

typedef struct {
    u16 v[4];
} IdList4;

extern ObjD90 D_003FFCA0[0x32];
extern Thing *D_00386AD0[0x32];     /* the free ones */
extern Thing *D_0023BDF0;           /* the list's last */
extern Thing *D_0023BDF4;           /* the list */
extern u8 D_00720030[];     /* per scenario: its enemy sets */
extern u8 D_007200B0[];     /* per scenario: the first */
extern EnemySet D_0071A030[];
extern s8 D_0023BF80;
extern s16 D_006D7040[];    /* per type: its update table */
extern void *D_006D7110[];
extern Slot1468 D_0042A2C0[];
extern u32 D_006D6150[];    /* types whose models are shared */
extern u8 D_0048C030[];     /* per type: its motion buffer */
extern u8 D_0048E620[][0x3EC];
extern EnemyMotions D_0048FDB0[];

/* The thing's pattern row (D_006FB4E0[unkBA4][its set's row], 1 with 4 first: 2 from then on). */
extern u8 D_006FB4E0[][8][5];

extern u8 D_006FB508[][5];
extern s32 D_006F6E40[];
extern s32 D_006F6E60[];
extern f32 D_006F6E80[];
extern s16 D_006F78E0[][8];
extern s16 D_006F7960[][8];
extern u8 D_006F7AE0[];
extern u8 D_003E8230[][0x1170];     /* the enemies */
extern u8 D_00476DD0[][0x10E0];     /* the players */
extern s8 D_0023BF7C;
extern u8 D_0023BF84[4];
extern u8 D_0023BD80;
extern s8 D_0023A434;
extern u8 D_00386310[0x100];   /* per enemy set: a timer (0xFF: off) */
extern u16 D_0023AC80[2];       /* the slope's headings: across, then down */
extern f32 D_00239CE4;          /* a tiny x */

/* The best target found so far: kind (0 a player, 1 an enemy), index (0x7F none) and distance. */
extern u8 D_0023BEEC;

extern u8 D_0023BEF0;
extern f32 D_0023BEE0;
extern Obj1F0View D_003BD5B0[];
extern ObjC0View D_003E6A30[];
extern u8 D_006F7B20[];
extern void *D_006F74F0[];
extern s16 D_0023C000;          /* (a shared loop counter) */
extern u8 D_00707B88[][5];      /* per variation: each layer's motion bank */
extern s16 D_0023BF30;          /* (a shared loop counter) */
extern u8 D_006E0690[][5];      /* per variation: each layer's motion bank */
extern void *D_0023BF24;
extern u8 D_006E0710[][6];
extern u16 D_0070BF30[];
extern s16 D_0023C034;          /* (a shared loop counter) */
extern u8 D_007092A0[][5];      /* per variation: each layer's motion bank */
extern s16 D_0023BF94;          /* (a shared loop counter) */
extern void *D_0023BF8C;
extern void *D_0023AFF8[];
extern void *D_0023B000[];
extern Vec4f **D_006F4CCC[];
extern ThingSpeed D_006F4DC0[];
extern s16 D_0023BFB0;          /* (a shared loop counter) */
extern s16 D_0023BE70;          /* (a shared loop counter) */
extern u8 D_0023BF90;           /* the row of D_006FB920 last picked */
extern u8 D_006FB920[][4];      /* action and step pairs to pick from */
extern IdList4 D_0023AE38;      /* ids to pick from, 0xFFFF ends them */
extern s16 D_006F78C0[8];       /* waits to pick from, in 60ths */
extern u8 D_0023AC78[8];

void *memset(void *p, s32 c, u32 n);
void func_001D5100(u8 n, u8 slot, u8 type, u8 def);
void construct_room_descriptor_model_with_cache_flags_and_part_rollback_candidate(u8 n, u8 slot, u8 type, u8 def, s32 shared);
void assign_six_slot_enemy_motion_bank_and_optional_second_bank_candidate(u8 slot, u8 type, u8 def);
s32 test_scene_record_type_and_room_group_against_either_active_group(EnemySet *e);
s32 test_actor_resource_record_byte_six_nonzero_candidate(Thing *t);
s8 read_actor_resource_record_signed_byte_seven_candidate(Thing *t);
void Thing_SetUpFromSet(Thing *t, EnemySet *e);
void initialize_actor_four_priority_selectors_from_emd_policy_candidate(Thing *t);
void clear_entity_control_and_assign_category_reset_code_candidate(Thing *t);
s32 func_00347340(Thing *t, s32 a, u8 type);
void func_00347580(Thing *t, s32 a);
void stream_decode_loop(u8 *types);
s8 select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(Thing *t);
void func_0060F2B0(void);
void func_0060F2C0(void);
void send_type49_record_event_with_ff_payload_candidate(EnemySet *e, s16 i, u8 *timer);
void Char_UpdateMatrix(Thing *t);
void func_00346B90(Thing *t);
void Char_MoveCollSphere(Thing *t);
void Char_FindFloor(Thing *t, f32 *p, s32 want);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);
u8 read_cached_target_auxiliary_byte_unless_actor_flag10_candidate(Thing *t, s8 p);
f32 Thing_MeasurePlayerDistance(Thing *t, s8 p);
f32 Thing_MeasureNpcDistance(Thing *t, s8 n);
s32 Thing_IsInView(Thing *t, f32 *to, u32 range);
void Coll_PutOnFloor(const f32 *p, f32 *m, s32 want);
u32 flConvertRtoS(f32 rad);
void func_00604220(Thing *t, s32 range);
void func_00604520(Thing *t, s32 range);
s16 read_relative_target_bearing_or_actor_override_candidate(Thing *t, s8 p);
s16 read_secondary_relative_bearing_or_actor_override_candidate(Thing *t, s8 n);
void func_00346CD0(s16 *ang, const f32 *from, const f32 *to);
s16 derive_positive_signed16_counter_from_half_input_and_clamped_float_modifier_candidate(f32 dist, f32 rate, s32 a);
s32 choose_unit_turn_step_inside_signed_limit_or_limit_step_outside_candidate(s16 from, s16 to, s16 step);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
s8 Thing_Notices(Thing *t, void *p, s32 a, s32 b, f32 c);
void *Thing_GetHeldObject(Thing *t);
void clear_class_zero_actor_d2c_word_candidate(void *o);
void activate_actor_animation_track_banks(Thing *t);
void adjust_actor_6f18a0_yaw_during_motion_65_frame_window_candidate(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(Thing *t, s16 motion, u32 blend, f32 start);
void effect_family_noop(Thing *t, s32 a, s32 b, s32 c, s32 d);
s32 func_00656040(Thing *t);
void resolve_state_one_pattern_sentinel_and_update_literal_cursor(Thing *t);
s32 func_00659F10(Thing *t);
u8 Nav_NeighbourToward(u8 *route, f32 *pos, s8 from, s32 a, s8 group, s16 ang);
void select_actor_state_one_pattern_with_health_weighted_rejection(Thing *t);
void func_006D3800(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006D3880(Thing *t, s16 motion, u32 blend, f32 start);
u8 func_0068E0F0(Thing *t);
void func_0068E200(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
u16 lookup_actor_motion_variant_through_current_descriptor_adapter_candidate(Thing *t, u16 id);
u16 Thing_GetPlayerDirection(Thing *t, s8 p);
s32 enter_idle_action_with_random_timer_when_global_640640_disallows_candidate(Thing *t);
u16 return_cached_target_bearing_relative_to_source_yaw_minus4000_candidate(Thing *t, Thing *target);
s16 func_00603420(void);
f32 func_003400C0(s32 a);
f32 func_00340100(s32 a);

/* A free thing, put first in the list (last with back). */
Thing *Thing_Alloc(s32 back) {
    Thing *t;

    if (D_0023BDEC == 0) {
        return NULL;
    }
    D_0023BDEC--;
    t = D_00386AD0[D_0023BDEC];
    memset(t, 0, sizeof(ObjD90));
    t->index = (u32)((u8 *)t - (u8 *)D_003FFCA0) / sizeof(ObjD90);
    if (D_0023BDF4 == NULL) {
        D_0023BDF0 = t;
        D_0023BDF4 = t;
        t->prev = NULL;
        t->next = NULL;
    } else if (back == 0) {
        t->next = D_0023BDF4;
        t->prev = NULL;
        D_0023BDF4->prev = t;
        D_0023BDF4 = t;
    } else {
        t->next = NULL;
        t->prev = D_0023BDF0;
        D_0023BDF0->next = t;
        D_0023BDF0 = t;
    }
    return t;
}

/* Gives a thing's model slot the model, textures and motions of its type's entry n. */
void load_descriptor_selected_actor_texture_model_and_sound_resources_candidate(u8 n, u8 slot, u8 type, u8 def, s32 shared) {
    ThingDef *defs = D_00357500[type].defs;

    if (defs[n].tex != 0xFF) {
        func_001D5100(n, slot, type, def);
    }
    if (defs[n].model != 0xFF) {
        construct_room_descriptor_model_with_cache_flags_and_part_rollback_candidate(n, slot, type, def, shared);
    }
    if (defs[n].unk2 != 0xFF) {
        assign_six_slot_enemy_motion_bank_and_optional_second_bank_candidate(slot, type, def);
    }
}

/* Playing offline. */
u8 test_current_session_mode_equals_one_candidate(void) {
    return is_idle() == 1;
}

/* Places the room's enemies: the scenario's enemy sets (when their scene flag is on), then the
   ones placed whatever the scenario, of the groups' types; then loads the types' code. */
#ifdef NON_MATCHING /* first draft; 194 instructions differ (original: 617) */
void instantiate_current_room_and_admitted_remote_emd_actor_nodes_and_sound_set_candidate(void) {
    u8 seen[0x100];
    u8 types[8];
    EnemySet *e;
    Thing *t;
    s8 slot = 0;
    u8 group;
    s8 i;
    s32 j;
    s32 n;
    s32 has;
    s8 k;

    if (D_0048BF60.unk28 != 0) {
        return;
    }
    D_0023BF80 = 0;
    e = &D_0071A030[D_007200B0[D_00306590.unk1C]];
    n = D_00720030[D_00306590.unk1C];
    memset(seen, 0, sizeof(seen));
    group = 0;
    for (i = 0; i < n; i++, e++) {
        e->obj = 0xFF;
        if (!BIT(D_0048AC10.flags, e->flag)) {
            continue;
        }
        if (e->type == 0x3D && (D_0048BF60.unkC6 & 1)) {
            continue;
        }
        if (return_disabled_resident_feature_query_zero_candidate(0x46) == 0) {
            if (e->type == 0xA && e->unk2F[0] == 0xFF) {
                continue;
            }
            if (e->type == 0x29 && e->unk2F[0] == 0xFF) {
                continue;
            }
            if (e->type == 0x1D && e->unk2F[0] == 0xFF) {
                continue;
            }
            if (e->type == 0x13 && e->unk2F[0] == 0xFF) {
                continue;
            }
        }
        if (e->always != 0) {
            continue;
        }
        t = Thing_Alloc(1);
        if (t == NULL) {
            return;
        }
        t->active = 1;
        t->type = 2;
        t->kind = e->type;
        e->obj = t->index;
        t->update = D_006D7110[D_006D7040[e->type]];
        t->draw = D_00341EB0;
        t->slot = slot;
        t->model = &D_0042A2C0[slot];
        slot++;
        t->color[0] = 0xFF;
        t->color[1] = 0xFF;
        t->color[2] = 0xFF;
        t->color[3] = 0xFF;
        t->unkCA0 = -1;
        t->unkCA1 = 0xFF;
        Thing_SetUpFromSet(t, e);
        initialize_actor_four_priority_selectors_from_emd_policy_candidate(t);
        t->scenario = D_00306590.unk1C;
        if (t->kind == 1 || t->kind == 0x11 || t->kind == 0x25) {
            if (test_actor_resource_record_byte_six_nonzero_candidate(t) == 0) {
                t->unk554 = group + 2;
                group++;
            } else {
                t->unk554 = group + 0x21;
            }
            t->variant = read_actor_resource_record_signed_byte_seven_candidate(t);
            if (t->kind == 1) {
                seen[t->kind] = t->variant;
            }
        } else {
            t->unk554 = 0;
            if (seen[t->kind] == 0) {
                t->variant = read_actor_resource_record_signed_byte_seven_candidate(t);
                seen[t->kind] = t->variant;
            } else {
                t->variant = seen[t->kind];
            }
        }
        load_descriptor_selected_actor_texture_model_and_sound_resources_candidate(t->unk54D, t->slot, t->kind, t->def, BIT(D_006D6150, t->kind) != 0);
        t->model->unk1464 = NULL;
        t->model->unk1460 = NULL;
        if (func_00347340(t, 2, t->kind) != 0) {
            func_00347580(t, t->slot + 4);
        }
        for (k = 0; k < t->model->nparts; k++) {
            t->parts[k] = 1;
        }
        t->unk54E = t->kind;
        t->anims = &D_0048FDB0[D_0048C030[t->kind]];
        t->motions[0] = D_0048E620[D_0048C030[t->kind]];
        t->unk524 = t->anims->per;
    }
    for (j = 0, e = D_0071A030; j < D_0048BF60.unkBE; j++, e++) {
        if (return_disabled_resident_feature_query_zero_candidate(0x46) == 0) {
            if (e->type == 0xA && e->unk2F[0] == 0xFF) {
                continue;
            }
            if (e->type == 0x29 && e->unk2F[0] == 0xFF) {
                continue;
            }
            if (e->type == 0x1D && e->unk2F[0] == 0xFF) {
                continue;
            }
            if (e->type == 0x13 && e->unk2F[0] == 0xFF) {
                continue;
            }
        }
        if (e->always == 0) {
            continue;
        }
        if (e->type != D_0048AC10.type[0] && e->type != D_0048AC10.type[1]) {
            continue;
        }
        e->obj = 0xFF;
        if (!BIT(D_0048AC10.flags, e->flag)) {
            continue;
        }
        if (test_scene_record_type_and_room_group_against_either_active_group(e) == 0) {
            continue;
        }
        t = Thing_Alloc(1);
        if (t == NULL) {
            return;
        }
        t->active = 1;
        t->type = 2;
        t->kind = e->type;
        e->obj = t->index;
        t->update = D_006D7110[D_006D7040[e->type]];
        t->draw = D_00341EB0;
        t->slot = slot;
        t->model = &D_0042A2C0[slot];
        slot++;
        t->color[0] = 0xFF;
        t->color[1] = 0xFF;
        t->color[2] = 0xFF;
        t->color[3] = 0xFF;
        t->unkCA0 = -1;
        t->unkCA1 = 0xFF;
        Thing_SetUpFromSet(t, e);
        initialize_actor_four_priority_selectors_from_emd_policy_candidate(t);
        t->scenario = D_00306590.unk1C;
        if (t->kind == 1 || t->kind == 0x11 || t->kind == 0x25) {
            if (test_actor_resource_record_byte_six_nonzero_candidate(t) == 0) {
                t->unk554 = group + 2;
                group++;
            } else {
                t->unk554 = group + 0x21;
            }
            t->variant = read_actor_resource_record_signed_byte_seven_candidate(t);
            if (t->kind == 1) {
                seen[t->kind] = t->variant;
            }
        } else {
            t->unk554 = 0;
            if (seen[t->kind] == 0) {
                t->variant = read_actor_resource_record_signed_byte_seven_candidate(t);
                seen[t->kind] = t->variant;
            } else {
                t->variant = seen[t->kind];
            }
        }
        if (e->room == D_00306590.unk1C) {
            e->unk6 = 1;
        } else {
            clear_entity_control_and_assign_category_reset_code_candidate(t);
        }
        load_descriptor_selected_actor_texture_model_and_sound_resources_candidate(t->unk54D, t->slot, t->kind, t->def, BIT(D_006D6150, t->kind) != 0);
        t->model->unk1464 = NULL;
        t->model->unk1460 = NULL;
        if (func_00347340(t, 2, t->kind) != 0) {
            func_00347580(t, t->slot + 4);
        }
        for (k = 0; k < t->model->nparts; k++) {
            t->parts[k] = 1;
        }
        t->unk54E = t->kind;
        t->anims = &D_0048FDB0[D_0048C030[t->kind]];
        t->motions[0] = D_0048E620[D_0048C030[t->kind]];
        t->unk524 = t->anims->per;
    }
    /* Which types' code to load: type 1 by the others with it (2 with 0x59, 3 with other types,
       4 with only 2 or 3). */
    has = 0;
    memset(types, 0, sizeof(types));
    for (j = 0; j < 0x100; j++) {
        switch (seen[j]) {
        case 0:
            break;
        case 0x59:
            has |= 2;
            break;
        case 3:
        case 2:
            has |= 4;
            break;
        default:
            has |= 1;
            break;
        }
    }
    for (k = 0, j = 0; j < 0x100; j++) {
        if (seen[j] != 0) {
            if (j == 1) {
                if (has & 2) {
                    types[k] = 2;
                } else if (has & 1) {
                    types[k] = 3;
                } else {
                    types[k] = 4;
                }
            } else {
                types[k] = seen[j];
            }
            k++;
        }
    }
    stream_decode_loop(types);
}
#endif

void initialize_actor_four_priority_selectors_from_emd_policy_candidate(Thing *t) {
    u8 row = D_0071A030[t->set].unk42;
    s16 i;
    s16 j;

    switch (t->unkBA4) {
    case 0:
        for (i = 0; i < 4; i++) {
            t->unkBB6[i] = D_006FB4E0[0][row][i];
        }
        break;
    case 1:
        if (D_006FB508[row][0] == 4) {
            t->unkBA4 = 2;
            for (i = 1, j = 0; i < 5; i++, j++) {
                t->unkBB6[j] = D_006FB4E0[1][row][i];
            }
        } else {
            for (i = 0; i < 4; i++) {
                t->unkBB6[i] = D_006FB4E0[1][row][i];
            }
        }
        break;
    case 2:
        for (i = 0; i < 4; i++) {
            t->unkBB6[i] = D_006FB4E0[2][row][i];
        }
        break;
    }
}

/* Sets a thing up from its enemy set. */
void Thing_SetUpFromSet(Thing *t, EnemySet *e) {
    s16 i;

    t->set = e->index;
    t->hp = e->hp;
    t->maxHp = e->maxHp;
    t->unkBA3 = e->unk20;
    t->unkB9E = e->unk21;
    t->pos[0] = e->pos[0];
    t->pos[1] = e->pos[1];
    t->pos[2] = e->pos[2];
    t->rot[0] = e->rot[0];
    t->rot[1] = e->rot[1];
    t->rot[2] = 0;
    t->shadow = 1;
    t->unkAA8 = 0;
    t->def = e->variant;
    t->unkBA9 = e->flag;
    t->unk1DC = t->unkAEC;
    t->unk54D = 0;
    t->unkBA7 = e->unk29;
    t->unkC2B = e->unk2A;
    t->unkB9C = e->unk2B;
    t->unkB9D = e->unk3A;
    t->unkB9A = e->always;
    t->unkBAA = e->unk2D;
    for (i = 0; i < 10; i++) {
        t->unkBAC[i] = e->unk2F[i];
    }
    t->unkC26 = e->unk7 & 0xF;
    if (e->unk7 & 0x80) {
        t->unkC25 = 1;
        t->target = D_003E8230[t->unkC26 % 10];
    } else {
        t->unkC25 = 0;
        t->target = D_00476DD0[t->unkC26 & 3];
    }
    t->unkBA6 = 0;
    t->unkC2E = 0;
    t->unk199 = select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(t);
    t->scale[0] = t->scale[1] = t->scale[2] = D_00357500[t->kind].defs[t->def].scale;
    if (e->scale[0] != 0) {
        t->scale[0] = e->scale[0] / 100.0f;
    }
    if (e->scale[1] != 0) {
        t->scale[1] = e->scale[1] / 100.0f;
    }
    if (e->scale[2] != 0) {
        t->scale[2] = e->scale[2] / 100.0f;
    }
    t->unk4 = e->unk46;
    t->unk5 = e->unk47;
    t->unkB9F = 0;
    t->unkBA1 = e->unk53;
    t->unkC86 = e->unk50;
    t->unkC87 = e->unk51;
    t->unkC88 = e->unk52;
    t->unkC8C = D_006F6E40[e->unk4C];
    t->unkC90 = D_006F6E60[e->unk4D];
    t->unkBCC = D_006F6E80[e->unk4A];
    t->unkBD0 = D_006F6E80[e->unk4B];
    t->unkC89 = e->unk48;
    t->unkC8A = e->unk49;
    t->unkBDA = D_006F78E0[e->unk54][func_001ADEF0(0) & 7];
    t->unkBDC = D_006F7960[e->unk54][func_001ADEF0(0) & 7];
    t->unkC20 = 1;
    t->unkC21 = 0;
    t->unkC22 = 0;
    t->unkC23 = 0;
    t->unkC24 = D_006F7AE0[t->kind];
    t->unkC27 = e->unk55;
    t->unkC28 = e->unk56;
    t->unkC2A = e->unk4E;
    t->unkC85 = e->unk4F;
    t->unkC84 = 3;
    t->unkBA4 = e->unk5A;
    t->target = D_00476DD0[D_0048BF60.unk1D];
}

/* Some types' things outside their room start differently. */
void clear_entity_control_and_assign_category_reset_code_candidate(Thing *t) {
    if (t == NULL) {
        return;
    }
    t->visible = 0;
    switch (t->kind) {
    case 1:
        t->unkC2B = 0x11;
        break;
    case 0x16:
        t->unkC2B = 1;
        break;
    case 0x1B:
        t->unkC2B = 1;
        break;
    case 0x20:
        t->unkC2B = 6;
        break;
    case 0x21:
        t->unkC2B = 2;
        break;
    case 0x29:
        t->unkC2B = 2;
        break;
    case 0x2B:
        t->unkC2B = 4;
        break;
    case 0x2D:
        t->unkC2B = 1;
        break;
    }
}

/* Once a frame: the enemy sets' timers (a tick every 5 seconds of play), then each thing's
   update. */
#ifdef NON_MATCHING /* first draft; File 1: 45 instructions differ (original: 117), File 2: 159 instructions differ (original: 122) */
void func_006897A0(void) {
    ObjD90 *pool;
    Thing *t;
    s8 tick = 0;
    s16 i;

    func_0060F2B0();
    func_0060F2C0();
    if (D_00306590.unkC != 0) {
        D_0023BF7C = 2;
    } else {
        D_0023BF7C = 1;
    }
    for (i = 0; i < 4; i++) {
        D_0023BF84[i] = 0;
    }
    pool = D_003FFCA0;
    if (D_0048BF60.timeS != D_0023BD80) {
        D_0023A434--;
        D_0023BD80 = D_0048BF60.timeS;
        if (D_0023A434 <= 0) {
            tick = 1;
            D_0023A434 = 5;
        }
    }
    if (pool != NULL) {
        for (i = 0; i < 0x100; i++) {
            u8 *c = &D_00386310[i];

            if (*c != 0xFF && tick) {
                (*c)--;
                if (*c == 0) {
                    *c = 0xFF;
                    send_type49_record_event_with_ff_payload_candidate(&D_0071A030[i], i, c);
                }
            }
        }
    }
    for (t = D_0023BDF4; t != NULL; t = t->next) {
        if (t->active != 0) {
            D_0071A030[t->set].unk45 &= ~0x10;
            ((void (*)(Thing *, u8))t->update)(t, t->set);
            if (!(t->unkC94 & 4)) {
                Char_UpdateMatrix(t);
            }
            if (t->unkC8B == 0) {
                t->unkC8B = 1;
                func_00346B90(t);
            }
        }
        t->unkC98 = 0;
    }
}
#endif

/* v limited to -lim..lim. */
s16 S16_ClampAbs(s16 v, s16 lim) {
    if (v >= 0) {
        return (v <= lim) ? v : lim;
    } else {
        s16 n = -lim;
        return (v >= n) ? v : n;
    }
}

/* Whether t notices o: not when o is out of play (Char_IsOutOfGame, test_actor_category_two_substate_forty_one_candidate, status 8) or range
   is 0; o within far, in t's view of range, and seen (read_cached_target_auxiliary_byte_unless_actor_flag10_candidate) unless near (300) with
   status 0x20000000. */
s8 Thing_Notices(Thing *t, void *p, s32 range, s32 b, f32 far) {
    DrawObjFull *o = p;
    f32 d;

    if (Char_IsOutOfGame(o, 0)) {
        return 0;
    }
    if (o->unkBA0 & 8) {
        return 0;
    }
    if (test_actor_category_two_substate_forty_one_candidate(o)) {
        return 0;
    }
    if (range == 0) {
        return 0;
    }
    switch (o->type) {
    case 0:
        d = Thing_MeasurePlayerDistance(t, o->kind);
        break;
    case 1:
        d = Thing_MeasureNpcDistance(t, o->kind);
        break;
    }
    if (!(far < d)) {
        if (Thing_IsInView(t, o->unk38, range)) {
            if (!(300.0f < d) && (o->unkBA0 & 0x20000000)) {
                return 1;
            }
            if (read_cached_target_auxiliary_byte_unless_actor_flag10_candidate(t, o->kind) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

/* v turned by thing t's rotation, into out. */
void Thing_RotateVector(Thing *t, f32 *v, f32 *out) {
    f32 m[16];
    ThingVec a;
    ThingVec r;

    a = *(ThingVec *)v;
    func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    flvecApplyMat33(r.v, a.v, m);
    *(ThingVec *)out = r;
}

/* How thing t stands on the slope of the floor under p: -1 across it, 0 along it, 1 facing down
   it (by the turn from its heading to the slope's, D_0023AC80); 0 off a kind-1 floor. */
s8 classify_floor_basis_up_heading_relative_to_work_yaw_candidate(Thing *t, f32 *p) {
    f32 v[3];
    f32 n[4];
    f32 m[16];
    u32 i;
    s32 d;
    u8 kind;
    u8 r = 0xFF;

    Coll_GetFloorHeight(p, &kind, 1);
    if (kind != 1) {
        return 0;
    }
    Coll_PutOnFloor(p, m, 0xFF);
    v[1] = 1.0f;
    v[0] = 0.0f;
    v[2] = 0.0f;
    flvecApplyMat33(n, v, m);
    if (n[0] == 0.0f) {
        n[0] = D_00239CE4;
    }
    d = (s16)flAbs((s16)(t->rot[1] - (s16)flConvertRtoS(atan2_float_tail_adapter_candidate(n[0], n[2])))) & 0xFFFF;
    for (i = 0; i < 2; i++) {
        if (d < D_0023AC80[i]) {
            break;
        }
    }
    switch (i) {
    case 0:
        r = 0xFF;
        break;
    case 1:
        r = 0;
        break;
    case 2:
        r = 1;
        break;
    }
    return r;
}

/* Turns t (rot[1]) by diff when within step either way (1), else by step towards it (0). */
u8 Thing_TurnBy(Thing *t, s16 diff, s16 step) {
    u8 r;

    if (diff <= step && diff >= -step) {
        t->rot[1] += diff;
        r = 1;
    } else {
        if (diff > 0) {
            t->rot[1] += step;
        } else {
            t->rot[1] -= step;
        }
        r = 0;
    }
    return r;
}

/* The floor of a thing that may stand on an edge (s[1]: 0 its front, -1 its back, 1 its middle):
   its height, then whether that point is over the floor (classify_floor_basis_up_heading_relative_to_work_yaw_candidate; 0x174 = 1). */
void update_surface_and_probe_signed_offset_state_candidate(Thing *t, s8 *s) {
    f32 p[3];
    f32 v[4];
    f32 w[3];
    u8 kind;

    Char_FindFloor(t, t->pos, 0xFF);
    if (t->unk174 == 1) {
        t->unk170 = Coll_GetFloorHeight(t->pos, &kind, 1);
    }
    if (t->unkBA5 == 0) {
        t->pos[1] = t->unk170;
    }
    switch (s[1]) {
    case 0:
        v[2] = 18.0f;
        v[0] = 0.0f;
        v[1] = 0.0f;
        Thing_RotateVector(t, v, w);
        p[0] = t->pos[0] + w[0];
        p[1] = t->pos[1];
        p[2] = t->pos[2] + w[2];
        break;
    case 1:
        *(ThingVec *)p = *(ThingVec *)t->pos;
        break;
    case -1:
        v[2] = -18.0f;
        v[0] = 0.0f;
        v[1] = 0.0f;
        Thing_RotateVector(t, v, w);
        p[0] = t->pos[0] + w[0];
        p[1] = t->pos[1];
        p[2] = t->pos[2] + w[2];
        break;
    }
#ifdef VERSION_F2
    if ((s[1] = classify_floor_basis_up_heading_relative_to_work_yaw_candidate(t, p)) != 0) {
#else
    if ((s[1] = classify_floor_basis_up_heading_relative_to_work_yaw_candidate(t, p)) == 0) {
        t->unk174 = 0;
    } else {
#endif
        t->unk174 = 1;
    }
}

/* Picks t's target within range: the players first (unkBA4 1) or the enemies first (2), and
   records its direction and distance. Returns 0 when there is none. */
s32 Thing_PickTarget(Thing *t, s32 range) {
    if (t->unkB9C == 1) {
        return 0;
    }
    D_0023BEEC = 0;
    D_0023BEE0 = 99999904;
    D_0023BEF0 = 0x7F;
    switch (t->unkBA4) {
    case 0:
        func_00604220(t, range);
        break;
    case 1:
        func_00604220(t, range);
        if (D_0023BEF0 == 0x7F) {
            func_00604520(t, range);
        }
        break;
    case 2:
        func_00604520(t, range);
        if (D_0023BEF0 == 0x7F) {
            func_00604220(t, range);
        }
        break;
    }
    if (D_0023BEF0 == 0x7F) {
        return 0;
    }
    t->unkC25 = D_0023BEEC;
    t->unkC26 = D_0023BEF0;
    if (D_0023BEEC == 0) {
        t->target = D_00476DD0[D_0023BEF0];
        t->unkBD8 = read_relative_target_bearing_or_actor_override_candidate(t, D_00476DD0[D_0023BEF0][3]);
        t->unkBD4 = Thing_MeasurePlayerDistance(t, D_00476DD0[D_0023BEF0][3]);
    } else {
        t->target = D_003E8230[D_0023BEF0];
        t->unkBD8 = read_secondary_relative_bearing_or_actor_override_candidate(t, D_003E8230[D_0023BEF0][3]);
        t->unkBD4 = Thing_MeasureNpcDistance(t, D_003E8230[D_0023BEF0][3]);
    }
    t->unkC94 |= 0x800;
    return 1;
}

/* Clears t's unkBF8 table and unkC30. */
void func_006050D0(Thing *t) {
    s16 i;
    s16 j;

    for (i = 0; i < VER(2, 3); i++) {
        for (j = 0; j < 10; j++) {
            t->unkBF8[i][j] = 0;
        }
    }
    t->unkC30 = 0;
}

/* Whether to is within t's view of width range (0x10000: all round). */
s32 Thing_IsInView(Thing *t, f32 *to, u32 range) {
    s16 ang[4];
    u32 d;

    if (range == 0x10000) {
        return 1;
    }
    func_00346CD0(ang, t->pos, to);
    if ((u32)(u16)t->rot[1] < (u16)ang[1]) {
        d = (u16)ang[1] - (u16)t->rot[1];
        if (d > 0x8000) {
            d = 0x10000 - (u16)ang[1];
        }
    } else {
        d = (u16)t->rot[1] - (u16)ang[1];
        if (d > 0x8000) {
            d = 0x10000 - (u16)t->rot[1];
        }
    }
    return d <= range >> 1;
}

/* t looks at pos (within view; unkC83 when not): every frames frames it turns towards it
   (unkBD8, choose_unit_turn_step_inside_signed_limit_or_limit_step_outside_candidate) by derive_positive_signed16_counter_from_half_input_and_clamped_float_modifier_candidate's step for the distance. */
s32 periodically_recompute_target_heading_and_return_limited_turn_step_candidate(Thing *t, SeePos *pos, s32 a, u16 view, s8 frames) {
    SeePos p = *pos;
    s16 ang[4];
    s16 step;
    f32 dx;
    f32 dz;
    f32 d;

    t->unkC83 = 0;
    if (!Thing_IsInView(t, p.v, view)) {
        t->unkC83 = 1;
        t->unk12 = 1;
    }
    if (t->parts[0x78]) {
        t->unk12 = 1;
    }
    if (--t->unk12 <= 0) {
        dx = p.v[0] - t->pos[0];
        dz = p.v[2] - t->pos[2];
        d = func_00341860(dx * dx + dz * dz);
        t->unk12 = frames;
        step = derive_positive_signed16_counter_from_half_input_and_clamped_float_modifier_candidate(d, D_00239CD0, a);
        func_00346CD0(ang, t->pos, p.v);
        t->unkBD8 = ang[1];
        return choose_unit_turn_step_inside_signed_limit_or_limit_step_outside_candidate(t->rot[1], t->unkBD8, step);
    }
    return 0;
}

/* Once its set's flag 0x20 is raised (and cleared here), t (kind with a D_006F7B20 delay) resets
   its targets (func_006050D0), waits, and goes for the player or enemy its owner (unkC26) names.
   Returns whether it did. */
s32 consume_category_pending_target_rebind_and_restore_score_hold_candidate(Thing *t) {
    u8 *e = &D_0071A075[t->set * 0x60];
    s16 n;
    u8 *p;

    if (!(*e & 0x20)) {
        return 0;
    }
    *e &= ~0x20;
    n = D_006F7B20[t->kind];
    if (n == 0) {
        return 0;
    }
    func_006050D0(t);
    t->unkC30 = n * (s16)(60 / (u8)D_0023BF7C);
    FIELD(t, s16, 0xC32) = 300 / (u8)D_0023BF7C;
    t->unkC94 |= 0x20;
    p = D_00476DD0[t->unkC26];
    if (p[2] == 0) {
        t->target = D_00476DD0[p[6]];
        t->unkC25 = 0;
    } else {
        t->target = D_003E8230[p[6]];
        t->unkC25 = 1;
    }
    t->unkBF8[(u8)t->unkC25][t->unkC26] = 0x1FFF;
    return 1;
}

/* Clears flag 0x20 of set entry e (D_0071A030). */
void clear_work_byte45_bit20_candidate(u8 *e) {
    e[0x45] &= ~0x20;
}

/* What t holds on to, by kind (0 a player, 1 an NPC, 2 the thing of enemy set n, 9 and 5 the
   objects of those pools, when in use): its 0x14A/0x14B pair, else its 0x148/0x149 one. */
void *Thing_GetHeldObject(Thing *t) {
    void *p = NULL;
    u8 i;

    switch (((u8 *)t)[0x14A]) {
    case 0:
        p = D_00476DD0[((u8 *)t)[0x14B]];
        break;
    case 1:
        p = D_003E8230[((u8 *)t)[0x14B]];
        break;
    case 2:
        for (i = 0; i < 50; i++) {
            if (((ThingSetView *)D_003FFCA0)[i].active != 0 &&
                ((u8 *)t)[0x14B] == ((ThingSetView *)D_003FFCA0)[i].set) {
                p = &((ThingSetView *)D_003FFCA0)[i];
                break;
            }
        }
        break;
    case 9:
        if (D_003BD5B0[((u8 *)t)[0x14B]].active != 0) {
            p = &D_003BD5B0[((u8 *)t)[0x14B]];
        }
        break;
    case 5:
        if (D_003E6A30[((u8 *)t)[0x14B]].active != 0) {
            p = &D_003E6A30[((u8 *)t)[0x14B]];
        }
        break;
    default:
        switch (((u8 *)t)[0x148]) {
        case 0:
            p = D_00476DD0[((u8 *)t)[0x149]];
            break;
        case 1:
            p = D_003E8230[((u8 *)t)[0x149]];
            break;
        case 2:
            for (i = 0; i < 50; i++) {
                if (((ThingSetView *)D_003FFCA0)[i].active != 0 &&
                    ((u8 *)t)[0x149] == ((ThingSetView *)D_003FFCA0)[i].set) {
                    p = &((ThingSetView *)D_003FFCA0)[i];
                    break;
                }
            }
            break;
        case 9:
            if (D_003BD5B0[((u8 *)t)[0x149]].active != 0) {
                p = &D_003BD5B0[((u8 *)t)[0x149]];
            }
            break;
        case 5:
            if (D_003E6A30[((u8 *)t)[0x149]].active != 0) {
                p = &D_003E6A30[((u8 *)t)[0x149]];
            }
            break;
        }
        break;
    }
    return p;
}

/* Thing_Notices for a thing that is ours to run; 0 otherwise. */
s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c) {
    if ((u8)test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) == 0) {
        return 0;
    }
    return Thing_Notices(t, p, a, b, c);
}

/* t's held-on object (Thing_GetHeldObject) kept at 0x11C, its handler (D_006F74F0 by 0x141) run with
   a, then clear_class_zero_actor_d2c_word_candidate for the object. */
void dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(Thing *t, s32 a) {
    void *p = Thing_GetHeldObject(t);

    FIELD(t, void *, 0x11C) = p;
    ((void (*)(Thing *, u8))D_006F74F0[FIELD(t, u8, 0x141)])(t, a);
    clear_class_zero_actor_d2c_word_candidate(p);
}

/* The things' moves: carried (0x54A bit 5) or into the walls (Char_MoveCollSphere), then their floor
   (kinds 1, 0x29 and 0x2D their own way). */
void walk_secondary_actor_list_apply_collision_and_surface_state_candidate(void) {
    Thing *t;
    u8 kind;

    for (t = D_0023BDF4; t != NULL; t = t->next) {
        if (t->unk54A & 0x20) {
            t->pos[0] += t->unkB28[0];
            t->pos[1] += t->unkB28[1];
            t->pos[2] += t->unkB28[2];
        } else {
            Char_MoveCollSphere(t);
        }
        switch (t->kind) {
        case 1:
            update_surface_and_probe_signed_offset_state_candidate(t, (s8 *)t + VER(0xD44, 0xD5C));
            break;
        case 0x29:
            update_surface_and_probe_signed_offset_state_candidate(t, (s8 *)t + VER(0xD38, 0xD50));
            break;
        case 0x2D:
            update_surface_and_probe_signed_offset_state_candidate(t, (s8 *)t + VER(0xD24, 0xD3C));
            break;
        default:
            Char_FindFloor(t, t->pos, 0xFF);
            if (t->unk174 == 1) {
                t->unk170 = Coll_GetFloorHeight(t->pos, &kind, 1);
            }
            if (t->unkBA5 == 0) {
                t->pos[1] = t->unk170;
            }
            break;
        }
    }
}

/* Starts motion with variation set: adjust_actor_6f18a0_yaw_during_motion_65_frame_window_candidate, each layer's bank from D_00707B88[set], then
   initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate and activate_actor_animation_track_banks. */
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    adjust_actor_6f18a0_yaw_during_motion_65_frame_window_candidate(t, motion, set, start, blend);
    for (D_0023C000 = 0; D_0023C000 < t->anims->per; D_0023C000++) {
        t->layers[D_0023C000].unk10[0xB] = D_00707B88[set][D_0023C000];
    }
    initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(t, motion, blend, start);
    activate_actor_animation_track_banks(t);
}

/* Starts motion with variation set: each layer's bank from D_006E0690[set], then initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate
   and activate_actor_animation_track_banks. */
void func_00658760(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    for (D_0023BF30 = 0; D_0023BF30 < t->anims->per; D_0023BF30++) {
        t->layers[D_0023BF30].unk10[0xB] = D_006E0690[set][D_0023BF30];
    }
    initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(t, motion, blend, start);
    activate_actor_animation_track_banks(t);
}

/* Runs t's handler (D_006F74F0 by 0x141) with 0x1D, effect_family_noop and clear_class_zero_actor_d2c_word_candidate for
   D_0023BF24. */
void func_00659BF0(Thing *t) {
    ((void (*)(Thing *, u8))D_006F74F0[FIELD(t, u8, 0x141)])(t, 0x1D);
    effect_family_noop(t, 0, 6, 6, 0);
    clear_class_zero_actor_d2c_word_candidate(D_0023BF24);
}

/* Unless func_00656040 takes over: action 1 with the step its table (D_006E0710 by 0xD23, 0xD24)
   gives, a random wait, a new route and resolve_state_one_pattern_sentinel_and_update_literal_cursor, redone while steps 5/6 fail the chance. */
#ifdef NON_MATCHING /* 23 off: t and the chance swap s0/s1 */
void select_actor_state_one_pattern_with_health_weighted_rejection(Thing *t) {
    u8 chance;

    if (func_00656040(t)) {
        return;
    }
    t->act[0] = 1;
    t->act[1] = D_006E0710[FIELD(t, u8, 0xD23)][FIELD(t, u8, 0xD24)];
    t->act[2] = 0xFF;
    t->act[3] = 0;
    FIELD(t, u16, 0xC) = D_0070BF30[func_001ADEF0(1) & 7];
    t->unkC9B = Nav_NeighbourToward(t->unkC44, t->pos, t->unkC9A, 0, t->unkB9D, t->rot[1]);
    resolve_state_one_pattern_sentinel_and_update_literal_cursor(t);
    chance = func_00659F10(t);
loop:
    if ((t->act[1] == 5 || t->act[1] == 6) && func_001ADEF0(1) % 100 >= chance) {
        resolve_state_one_pattern_sentinel_and_update_literal_cursor(t);
        goto loop;
    }
}
#endif

/* func_006C4300 for another kind: func_006D3800, the banks from D_007092A0[set], then
   func_006D3880 and activate_actor_animation_track_banks. */
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    func_006D3800(t, motion, set, start, blend);
    for (D_0023C034 = 0; D_0023C034 < t->anims->per; D_0023C034++) {
        t->layers[D_0023C034].unk10[0xB] = D_007092A0[set][D_0023C034];
    }
    func_006D3880(t, motion, blend, start);
    activate_actor_animation_track_banks(t);
}

/* func_00658760's start of motion without setting the layers' banks. */
void func_0068DF20(Thing *t, s32 motion, u32 blend, f32 start) {
    for (D_0023BF94 = 0; D_0023BF94 < t->anims->per; D_0023BF94++) {
    }
    initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(t, motion, blend, start);
    activate_actor_animation_track_banks(t);
}

/* t picks its player (func_0068E0F0; 0 or 0xFF: player 0) as target (D_0023BF8C too), runs
   func_0068E200 and takes its colours; mode 1 also starts its motion at its speed. */
void func_0068DF90(Thing *t, s32 mode) {
    u8 r;

    FIELD(t, u8, 0xCF5) = 0;
    r = func_0068E0F0(t);
    switch (r) {
    case 0:
        t->unkC26 = r;
        break;
    case 0xFF:
        t->unkC26 = 0;
        break;
    }
    t->target = D_00476DD0[t->unkC26];
    D_0023BF8C = t->target;
    func_0068E200(t);
    FIELD(t, u8, 0x115) |= 1;
    t->unk1A8 = D_0023AFF8[0];
    t->unk1D8 = D_0023B000[0];
    t->unkC70 = **D_006F4CCC[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    if ((u8)mode == 1) {
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
    }
}

/* The same for another kind. */
void set_actor_6ce_descriptor_after_track_count_scan_candidate(Thing *t, s32 motion, u32 blend, f32 start) {
    for (D_0023BFB0 = 0; D_0023BFB0 < t->anims->per; D_0023BFB0++) {
    }
    initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(t, motion, blend, start);
    activate_actor_animation_track_banks(t);
}

/* func_0068DF20's start of motion, with the blend given as a float. */
void func_005A3160(Thing *t, s32 motion, f32 start, f32 blend) {
    for (D_0023BE70 = 0; D_0023BE70 < t->anims->per; D_0023BE70++) {
    }
    initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(t, motion, blend, start);
    activate_actor_animation_track_banks(t);
}

/* One of list's ids (0xFFFF ends it; the first 16 that pass lookup_actor_motion_variant_through_current_descriptor_adapter_candidate for t), picked at
   random; 0 when none passes. */
s32 choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(Thing *t, u16 *list) {
    u16 ok[16];
    s32 n = 0;

    while (*list != 0xFFFF && n < 16) {
        if (lookup_actor_motion_variant_through_current_descriptor_adapter_candidate(t, *list) != 0) {
            ok[n++] = *list;
        }
        list++;
    }
    if (n != 0) {
        n = ok[func_001ADEF0(1) % n];
    }
    return n;
}

/* The direction from player target to t (the relation table's, turned round). */
s16 flip_cached_target_bearing_half_turn_and_return_signed16_candidate(Thing *t, Thing *target) {
    return (s16)Thing_GetPlayerDirection(t, (s8)target->kind) ^ -0x8000;
}

/* Clears o's unkFD0, unkFD2 and unkFD3 and counts unk1150 up. */
static void advance_room_route_script_phase_and_clear_local_subphase_state_candidate(void *o) {
    FIELD(o, u8, VER(0xFD0, 0xFEC)) = 0;
    FIELD(o, s32, VER(0x1150, 0x1168))++;
    FIELD(o, u8, VER(0xFD2, 0xFEE)) = 0;
    FIELD(o, u8, VER(0xFD3, 0xFEF)) = 0;
}

typedef struct {
    u8 pad[VER(0xFD2, 0xFEE)];
    u8 phase;           /* 0 and 1 are handled here */
} ScenView;

/* match: unkFB7 is read through FIELD and cleared through an integer address; the phase as a view member. */
/* Phase 0 of the scenario 29 actor: when unkBA0 does not say otherwise, drops what it held (its action, unkFB7 and
   unkFB8) and shows it; then, as phase 1, advances the room route script. */
void initialize_idle_and_immediately_advance_scenario29_phase_candidate(Thing *t) {
    ScenView *v = (ScenView *)t;
    switch (FIELD(t, u8, VER(0xFD2, 0xFEE))) {
    case 0:
        if (!(FIELD(t, u32, VER(0xBA0, 0xBB8)) & VER(0x80000, 0x8000000))) {
            if (FIELD(t, u8, VER(0xFB7, 0xFD3)) != 0) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                FIELD(t, u8, VER(0xFB8, 0xFD4)) = 0;
            }
            *(u8 *)((s32)t + VER(0xFB7, 0xFD3)) = 0;
            t->visible = 1;
        }
        v->phase++;
    case 1:
        advance_room_route_script_phase_and_clear_local_subphase_state_candidate(t);
        return;
    }
}

/* Unless enter_idle_action_with_random_timer_when_global_640640_disallows_candidate says otherwise, starts a random one of D_006FB920's 16 actions (sub-step
   0xFF, unkCF5 set); with unk4 at 1 it is always action 2, step 0. */
void func_0068E6C0(Thing *t) {
    if (enter_idle_action_with_random_timer_when_global_640640_disallows_candidate(t) == 0) {
        D_0023BF90 = func_001ADEF0(1) & 0xF;
        t->act[0] = D_006FB920[D_0023BF90][0];
        t->act[1] = D_006FB920[D_0023BF90][1];
        t->act[2] = 0xFF;
        t->act[3] = 0;
        FIELD(t, u8, VER(0xCF5, 0xD0D)) = 1;
        if (t->unk4 == 1) {
            t->act[0] = 2;
            t->act[1] = 0;
        }
    }
}

/* The same as advance_room_route_script_phase_and_clear_local_subphase_state_candidate. */
void advance_actor_6d6de0_scenario_sequence_clear_substates(void *o) {
    FIELD(o, u8, VER(0xFD0, 0xFEC)) = 0;
    FIELD(o, s32, VER(0x1150, 0x1168))++;
    FIELD(o, u8, VER(0xFD2, 0xFEE)) = 0;
    FIELD(o, u8, VER(0xFD3, 0xFEF)) = 0;
}

/* One of D_0023AE38's ids that pass for t (choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate), less 100; 0 when none. */
s32 func_00679430(Thing *t) {
    IdList4 list = D_0023AE38;
    s32 r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, list.v);

    if (r != 0) {
        r -= 100;
    }
    return r;
}

/* While test_actor_room_owner_authority_when_session_submode_requires_it_candidate holds: counts unkC39 up; past a second it is cleared and 1 returned. */
s32 pulse_and_reset_actor_c39_counter_after_clock_scaled_threshold_candidate(Thing *t) {
    u8 n;

    if ((u8)test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) == 0) {
        return 0;
    }
    n = t->unkC39 + 1;
    t->unkC39 = n;
    if (n > 60 / (u8)D_0023BF7C) {
        t->unkC39 = 0;
        return 1;
    }
    return 0;
}

/* Whether t is in step 2 with sub-step 2 or 3, or in step 4 with sub-step 0 or 1. */
s32 test_reaction_substate_and_phase_for_alternate_death_route(Thing *t) {
    if (t->act[1] == 2 && (t->act[2] == 2 || t->act[2] == 3)) {
        return 1;
    }
    if (t->act[1] == 4 && t->act[2] <= 1) {
        return 1;
    }
    return 0;
}

/* A random one of D_006F78C0's waits in game frames, at least 1. */
s16 func_00603420(void) {
    s16 n = D_006F78C0[func_001ADEF0(1) & 7];

    n /= (u8)D_0023BF7C;
    if (n == 0) {
        n = 1;
    }
    return n;
}

/* Whether entry i of D_0023AC78 has any of mask's bits. */
s32 func_00605490(u8 i, u8 mask) {
    return (D_0023AC78[i] & mask) != 0;
}

/* Sets out's x and z to 10 times func_003400C0 and func_00340100 of ang. */
void write_length10_yaw_forward_xz_leaving_y_unchanged_candidate(f32 *out, s32 unused1, s32 unused2, s32 ang) {
    out[0] = 10.0f * func_003400C0(ang);
    out[2] = 10.0f * func_00340100(ang);
}
