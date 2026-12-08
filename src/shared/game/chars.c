/* The characters' models: D_0070E4D0's slots say which kind (and detail) each slot has. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "gamedecl.h"

typedef struct {
    u8 room;            /* 0x00: the room (and its two sub-numbers) loaded */
    u8 sub1;
    u8 sub2;
    u8 unk3;
    struct {
        u8 kind;        /* 0xFF: none */
        u8 high;
    } slot[8];          /* 0x04 */
} LoadedChars;

typedef struct {
    u8 *buf;
    u8 pad[0x1468 - 4];
} SlotBufView;

/* A character's setup: model, parts, motions and the per-character tables; when the characters
   are set up already only the start position (unless Options.unk18). */
typedef struct {
    u8 unk0[0x10];
    u32 hidden;         /* 0x10: parts the NPC model doesn't draw */
} NpcModelInfo;

typedef struct {
    u8 unk0[0xA];
    s16 unkA;           /* 0x0A */
    u8 unkC;
    u8 unkD;            /* 0x0D */
    u8 unkE[0x2E - 0xE];
    u8 unk2E;           /* 0x2E */
    u8 unk2F[0x10C - 0x2F];
} SavedChar;

typedef struct {
    u8 b[8];
} Bytes8;

extern LoadedChars D_0070E4D0;
extern Slot1468 D_0047F4D0[];
extern u8 D_003BB520[][0x824];
#ifdef VERSION_F2
extern u8 D_004A8180[][0x1F48];
#else
extern u8 D_004A8180[][0x1F44];
#endif
extern SlotBufView D_0047FCD8[];    /* D_0047F4D0[].buf (0x808) */
extern f32 D_00712280[];

/* The room's geometry, when it isn't the one loaded. */
extern u8 D_004700F0[];

extern u8 D_0038E774[];
extern NpcModelInfo D_006E2490[];
extern s8 D_0023AE78[];
extern u8 D_0023AE80[];
extern s16 D_006E6ED0[];
extern f32 D_006E6D10[];
extern SavedChar D_002FC4D0[];
extern u8 *D_006E7C30[];
extern f32 **D_006E7C50[];
extern s32 *D_006E7C70[];

/* The condition from the health percentage (D_006E6EE0: the two thresholds) and the status. */
extern f32 D_006E6EE0[];

/* The character's unk199 (players: by character, partners 10; type 1: 30; type 2: per slot,
   offline or online table). */
extern u8 D_006FFFF0[];

extern u8 D_00700040[];
extern Bytes8 D_0023B280;          /* {8, 9, 5, 4, 7, 4, 3, 2}: t's initializer (.sdata) */

/* Character slot's model, let go. */
extern u8 D_0070E4D4[];         /* D_0070E4D0.slot */

extern DrawObjFull *D_0023BDF4;     /* the things in use */

void set_current_asset_registry_key_candidate(s32 base);
void destroy_model_resources_nodes_and_part_array_candidate(Slot1468 *m);
void release_active_model_record_and_clear_active_flag_candidate(u8 *held);
void release_and_clear_character_motion_resource_record_candidate(u8 *p);
void initialize_or_restore_actor_slot_models_statistics_collision_programs_and_pose_candidate(DrawObjFull *obj, u8 kind);
void select_actor_texture_list_by_model_mode_identity_and_variant_candidate(DrawObjFull *obj, u8 kind, u8 costume);
void prepare_actor_main_model_record_and_asset_registry_key_candidate(DrawObjFull *obj, u8 kind, u8 costume);
void func_001D4E00(u8 kind);
void load_actor_nbd_bundle_textures_and_model_resources_candidate(s32 slot, DrawObjFull *obj);
void reset_single_actor_ai_session_state_candidate(DrawObjFull *obj);
void release_model_parts_auxiliary_and_part_array_keep_motion_candidate(void *m);
void func_001D5110(u8 room, u8 a, u8 b);
void load_room_object_resources_candidate(u8 room, u8 a, u8 b);
void load_room_script_and_event_data(u8 room, u8 a, u8 b);
void func_001A97A0(u8 room, u8 a, u8 b);
void room_collision_load_adapter(u8 room, u8 a, u8 b);
void Player_Step(DrawObjFull *obj);
void func_00341EB0(DrawObjFull *obj);
void initialize_custom_actor_health_and_modifiers_from_id_lookup_and_owned_bands_candidate(DrawObjFull *obj, u16 npc);
s16 Char_GetHeldWeaponKind(DrawObjFull *obj);
s32 refresh_actor_b9b_class_from_flags_and_percentage_candidate(DrawObjFull *obj);
void func_005A5FC0(DrawObjFull *obj);
u8 select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(DrawObjFull *obj);
void release_actor_model_resource_slot_candidate(s32 slot, DrawObjFull *obj);
void release_model_and_conditionally_release_node_ownership_candidate(void *model);
void release_six_motion_store_pairs_and_reset_id_map_candidate(void);
void func_005BB110(s32 a, s32 b);

void release_actor_model_and_group_candidate(s32 slot, DrawObjFull *obj, s32 tex) {
    u8 **buf = &D_0047FCD8[slot].buf;

    if (*buf != NULL) {
        destroy_model_resources_nodes_and_part_array_candidate(&D_0047F4D0[slot]);
    }
    if (tex == 0x1100) {
        release_active_model_record_and_clear_active_flag_candidate(D_003BB520[slot]);
        release_first_matching_asset_for_each_key_in_range_candidate(slot * 8 + 0x1100, 8);
    } else {
        release_first_matching_asset_for_each_key_in_range_candidate(slot * 8 + 0x1000, 8);
    }
    obj->visible = 0;
    *buf = NULL;
}

void release_character_resource_record_tail_adapter_candidate(s32 kind) {
    release_and_clear_character_motion_resource_record_candidate(D_004A8180[kind]);
}

void initialize_actor_resource_bundle_candidate(s32 slot, DrawObjFull *obj) {
    set_current_asset_registry_key_candidate(slot * 8 + 0x1000);
    select_actor_texture_list_by_model_mode_identity_and_variant_candidate(obj, obj->unkB98, obj->costume);
    prepare_actor_main_model_record_and_asset_registry_key_candidate(obj, obj->unkB98, obj->costume);
    initialize_or_restore_actor_slot_models_statistics_collision_programs_and_pose_candidate(obj, obj->unkB98);
}

void conditionally_prepare_character_resource_candidate(DrawObjFull *obj) {
    if (D_0048BF60.unk28 == 0) {
        func_001D4E00(obj->unkB98);
    }
}

/* Character slot's model, reloaded when it holds another kind (or detail). */
void ensure_actor_model_resource_slot_candidate(s32 slot, DrawObjFull *obj) {
    LoadedChars *p;
    s32 shared;
    u8 *kind;
    s32 i;
    s32 tex;

    p = &D_0070E4D0;
    shared = 0;
    for (i = 0; i < 8; i++) {
        if (p->slot[i].kind == obj->unkB98) {
            shared = 1;
            break;
        }
    }
    kind = (u8 *)((slot << 1) + (s32)p + 4);
    if (*kind != 0xFF) {
        if (*kind != obj->unkB98 || p->slot[slot].high != obj->unk54D) {
            if (p->slot[slot].high == 1) {
                tex = 0x1100;
            } else {
                tex = 0x1000;
            }
            release_actor_model_and_group_candidate(slot, obj, tex);
            release_character_resource_record_tail_adapter_candidate(*kind);
            flCompact();
        } else {
            initialize_or_restore_actor_slot_models_statistics_collision_programs_and_pose_candidate(obj, obj->unkB98);
            return;
        }
    }
    if (D_00306590.unk17 == 0) {
        initialize_actor_resource_bundle_candidate(slot, obj);
        if (shared == 0) {
            conditionally_prepare_character_resource_candidate(obj);
        }
    } else {
        load_actor_nbd_bundle_textures_and_model_resources_candidate(slot, obj);
        if (shared == 0) {
            conditionally_prepare_character_resource_candidate(obj);
        }
    }
    *kind = obj->unkB98;
    p->slot[slot].high = obj->unk54D;
    flCompact();
}

void reset_active_actor_progression_and_temporary_modifiers_from_runtime_category_table_candidate(DrawObjFull *obj) {
    if (obj->active != 0) {
        obj->unkD2C = -1;
        obj->unkD28 = -1;
        obj->unkBB0 = D_00712280[obj->unkB98];
        obj->unkBAC = 0;
        obj->unkBB6 = 0;
        obj->unkBB8 = 0;
        if (is_idle() == 1) {
            reset_single_actor_ai_session_state_candidate(obj);
        }
    }
}

void ensure_room_resources_for_cache_key(u8 room, u8 a, u8 b) {
    LoadedChars *p;

    p = &D_0070E4D0;
    if (D_0070E4D0.room != room || p->sub1 != a || p->sub2 != b) {
        release_model_parts_auxiliary_and_part_array_keep_motion_candidate(D_004700F0);
        release_model_parts_auxiliary_and_part_array_keep_motion_candidate(D_0038E774);
        release_first_matching_asset_for_each_key_in_range_candidate(0x1800, 0x800);
        flCompact();
        p->room = room;
        p->sub1 = a;
        p->sub2 = b;
        if (D_00306590.unk17 == 0) {
            func_001D5110(room, a, b);
            flCompact();
            load_room_object_resources_candidate(room, a, b);
            flCompact();
            load_room_script_and_event_data(room, a, b);
            flCompact();
        } else {
            func_001A97A0(room, a, b);
            load_room_script_and_event_data(room, a, b);
            flCompact();
        }
        room_collision_load_adapter(room, a, b);
    }
}

#ifdef NON_MATCHING /* first draft; File 1: 163 instructions differ (original: 318), File 2: 171 instructions differ (original: 340) */
void initialize_or_restore_actor_slot_models_statistics_collision_programs_and_pose_candidate(DrawObjFull *obj, u8 kind) {
    u8 slot = obj->kind;
    f32 *p;
    u16 i;
    u32 k;

    if (D_0048BF60.unk2B == 0 || D_0048BF60.unk28 != 0) {
        obj->active = 1;
        obj->kind = slot;
        obj->unk6 = slot;
        obj->unkB98 = kind;
        obj->type = 0;
        obj->update = Player_Step;
        obj->draw = (void (*)(DrawObjFull *))func_00341EB0;
        obj->model = (ObjModel *)&D_0047F4D0[obj->kind];
        obj->unk30 = obj->unkB98;
        for (i = 0; i < ((Slot1468 *)obj->model)->nparts; i++) {
            obj->unkF4[i] = 1;
        }
        if (obj->unk54D != 1) {
            obj->unkF4[1] = 0;
            if (obj->unkBB4 != 0) {
                for (k = 0; k < 0x20; k++) {
                    if ((1 << k) & D_006E2490[obj->unkBB4 - 1].hidden) {
                        obj->unkF4[k] = 0;
                    }
                }
            }
        }
        if (obj->unkBB4 != 0) {
            initialize_custom_actor_health_and_modifiers_from_id_lookup_and_owned_bands_candidate(obj, obj->unkBB4);
        } else {
            obj->unkB99 = D_0023AE78[obj->unkB98];
#ifndef VERSION_F2 /* File 2 has no unkB9A */
            obj->unkB9A = D_0023AE80[obj->unkB98];
#endif
            obj->unk544 = D_006E6ED0[obj->unkB98];
            obj->unk546 = D_006E6ED0[obj->unkB98];
            obj->unkB4[0] = D_006E6CB0[obj->unkB98][0];
            obj->unkB4[1] = D_006E6CB0[obj->unkB98][1];
            obj->unkB4[2] = D_006E6CB0[obj->unkB98][2];
            obj->unkAA8 = D_006E6D10[obj->unkB98];
            obj->unkBC4 = 1.0f;
            obj->unkBC0 = 1.0f;
        }
        if (D_002F88D0[0] != 0) {
            obj->unk544 = D_002FC4D0[obj->kind].unkA;
            obj->unkB9B = D_002FC4D0[obj->kind].unkD;
            obj->unkC7C = D_002FC4D0[obj->kind].unk2E;
            obj->unkCA8 = Char_GetHeldWeaponKind(obj);
        }
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(obj);
        obj->unkB9C = obj->unkB9B;
        obj->unkA8 = 0;
        obj->unkAC = 0;
        obj->unkB0 = 0;
        obj->motions[0] = D_004BBA40;
        obj->motions[1] = (u8)obj->unkB99 != 0 ? D_004B7BA0 : D_004B9AF0;
        obj->motions[2] = D_004A8180[obj->unkB98];
        obj->motions2[0] = D_004BBA40;
        obj->motions2[1] = (u8)obj->unkB99 != 0 ? D_004B7BA0 : D_004B9AF0;
        obj->motions2[2] = D_004A8180[obj->unkB98];
        obj->unk524 = 5;
        obj->unkD8[2] = 0;
        obj->unkD8[1] = 0;
        obj->unkD8[0] = 0;
        obj->unkE4[2] = 0;
        obj->unkE4[1] = 0;
        obj->unkE4[0] = 0;
        obj->unkF0 = 1.0f;
        obj->unk1A8 = (s32)D_006E7C30[obj->unkB98];
        p = *D_006E7C50[obj->unkB98];
        obj->unk1AC[0] = p[0];
        obj->unk1AC[1] = p[1];
        obj->unk1B4[0] = p[2];
        obj->unk1B4[1] = p[3];
        obj->unk1BC[0] = obj->unk1AC[0];
        obj->unk1BC[1] = obj->unk1AC[1];
        obj->unk1C4[0] = obj->unk1B4[0];
        obj->unk1C4[1] = obj->unk1B4[1];
        obj->unkCB8 = (s32)*D_006E7C50[obj->unkB98];
        obj->unkAB0 = D_0023AE88;
        obj->unk1D8 = *D_006E7C70[obj->unkB98];
        obj->unk1DC = obj->unkAEC;
        obj->unkD90 = 0;
        func_005A5FC0(obj);
        obj->unk199 = select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(obj);
    } else if (D_00306590.unk18 == 0) {
        func_005A5FC0(obj);
        if (obj->unkD94[0] != 0.0f || obj->unkD94[1] != 0.0f || obj->unkD94[2] != 0.0f || obj->unkDA0 != 0) {
            ((f32 *)obj->unk38)[0] = obj->unkD94[0];
            ((f32 *)obj->unk38)[1] = obj->unkD94[1];
            ((f32 *)obj->unk38)[2] = obj->unkD94[2];
            obj->unk92 = obj->unkDA0;
        }
    }
    obj->unkBA4 |= 2;
    obj->unkBA4 &= ~0xC000;
    obj->unkCEC = 0;
    obj->unkCF0 = 0;
    obj->unkCE8 = -1;
}
#endif

s32 refresh_actor_b9b_class_from_flags_and_percentage_candidate(DrawObjFull *obj) {
    u8 i;
    f32 r;

    if (obj->type > 1) {
        return 0;
    }
    if (obj->unkBA0 & 8) {
        obj->unkB9B = 3;
        return 0;
    }
    if (obj->unkBA0 & 2) {
        obj->unkB9B = 2;
        return 0;
    }
    r = 100.0f * obj->unk544 / obj->unk546;
    for (i = 0; i < 2; i++) {
        if (!(r < D_006E6EE0[i])) {
            obj->unkB9B = i;
            return 0;
        }
    }
    obj->unkB9B = 2;
    return 0;
}

u8 select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(DrawObjFull *obj) {
    Bytes8 t = D_0023B280;
    u8 r = 0;

    switch (obj->type) {
    case 0:
        if (obj->isNpc == 0) {
            r = 10;
        } else {
            r = t.b[obj->unkB98];
        }
        break;
    case 1:
        r = VER(30, 0x5A);
        break;
    case 2:
        if (is_idle() == 1) {
            r = D_00700040[obj->kind];
        } else {
            r = D_006FFFF0[obj->kind];
        }
        break;
    }
    return r;
}

#ifdef NON_MATCHING /* the original keeps the base and slot*2 apart and adds them again after the call (36 vs 42) */
void release_actor_model_resource_slot_candidate(s32 slot, DrawObjFull *obj) {
    u8 *base = (u8 *)&D_0070E4D0;
    s32 o = slot * 2;
    u8 *high;
    u8 *kind;
    s32 t;

    if (D_0070E4D4[o] != 0xFF) {
        high = &(o + base)[5];
        if (*high != 0xFF) {
            if (*high == 1) {
                t = 0x1100;
            } else {
                t = 0x1000;
            }
            release_actor_model_and_group_candidate(slot, obj, t);
            kind = (u8 *)(o + (s32)base) + 4;
            release_character_resource_record_tail_adapter_candidate(*kind);
            *kind = 0xFF;
            *high = 0xFF;
        } else {
            return;
        }
    }
}
#endif

/* With a 1 and b 1 or -1, release_model_and_conditionally_release_node_ownership_candidate for every thing's model; then release_six_motion_store_pairs_and_reset_id_map_candidate between two
   func_00687E90. */
void conditionally_release_linked_actor_models_then_reset_pools_candidate(s32 a, s32 b) {
    DrawObjFull *o = D_0023BDF4;

    if (a == 1 && (b == 1 || b == -1)) {
        for (; o != NULL; o = o->next) {
            if (o->model != NULL) {
                release_model_and_conditionally_release_node_ownership_candidate(o->model);
            }
        }
    }
    func_00687E90();
    release_six_motion_store_pairs_and_reset_id_map_candidate();
    func_00687E90();
}

/* conditionally_release_linked_actor_models_then_reset_pools_candidate (1, -1), then func_005BB110 with 4 (a 0) or 1. */
void release_linked_scene_models_and_select_primary_resource_range_candidate(s32 a) {
    conditionally_release_linked_actor_models_then_reset_pools_candidate(1, -1);
    if (a == 0) {
        func_005BB110(4, 1);
    } else {
        func_005BB110(1, 1);
    }
}
