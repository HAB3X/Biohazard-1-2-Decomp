// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* File 2 versions of two shared functions: the floor test ahead of a character and the end of room loading. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "vu0.h"
#include "gamedecl.h"

extern f32 D_00239CB0;

typedef struct {
    u16 v;
    u8 unk2[2];
} PoseEntry;

DrawObjFull *func_00651300(s32 i);
s32 ItemSlot_TestFlags(u8 item, s32 flag);
s32 Char_FindItemSlot(DrawObjFull *o, u16 id);
void initialize_scene_stream_stage_once_using_flag43fe_candidate(void);
void compact_resource_heap_around_two_resource_setup_stages_candidate(void);
void func_005BEF00(void);
void func_001AFBB0(void);
void reset_actor_progression_modifiers_for_configured_actor_count_candidate(void);
void func_00565A20(void);
void func_00688BC0(void);
void decode_nested_npc_set_file_into_at_most_sixty_four_spawn_records_candidate(void);
void load_scenario_emd_records_and_expand_selected_spawn_group_candidate(void);
void load_asset_with_callback(void);
void Script_RunRoomRoutine1(void);
void load_single_mode_navigation_resource_and_initialize_owned_overlay_consumers_candidate(void);
void cache_ten_localized_resource_strings_in_bounded_slots_candidate(void);
void load_scenario_message_binary_with_optional_u_variant_candidate(void);
void load_current_scenario_rtp_file_into_shared_route_buffer_candidate(void);
void load_scenario_enemy_placement_epp_or_write_minus_one_marker_candidate(void);
void func_1D8EC0(void);
void func_006BAD50(void);
void func_006C9550(void);
void func_1B9C10(s32 slot, s32 n);
void set_rgb_palette_entry_and_publish_opaque_color(s32 n);
void release_first_matching_asset_for_each_key_in_range_candidate(s32 key, s32 n);
void load_costume_asset_31b0(DrawObjFull *o);
void load_stage_asset_variant(DrawObjFull *o);

extern u32 D_0023BE14;

f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
void func_005AE270(f32 radius, f32 *pos, DrawObjFull *o, s32 kind);
void dispatch_first_active_kind83_proxy_when_point_is_outside_polygon_candidate(f32 *p, DrawObjFull *o, u8 area);
void read_shared_vblank_counter_without_advancing_game_state(void);

void func_006BA8C0(void);
void flCompact(void);

extern DrawObjFull D_00476DD0[];

/* Checks the floor 50 units ahead of the character (30 forward, 50 up): 1 when it is a kind-1 floor within 50 of the character's own height, 0xFF otherwise. */
u8 Char_IsFloorKind1Ahead(DrawObjFull *o, f32 *out) {
    f32 floorY;
    u8 kind = 0;
    u8 found = 0xFF;

    out[0] = 0.0f;
    out[1] = 50.0f;
    out[2] = 30.0f;
    if (!(*(f32 *)&o->unk4E4[2] < 0.0f)) {
        flvecRotY(out, D_00239CB0 * (s32)(u16)o->unk92 / 65536.0f);
    } else {
        flvecRotY(out, D_00239CB0 * (s32)((o->unk92 + 0x7FFF + 1) & 0xFFFF) / 65536.0f);
    }
    out[0] += o->unk38[0];
    out[1] += o->unk38[1];
    out[2] += o->unk38[2];
    floorY = Coll_GetFloorHeight(out, &kind, 1);
    if (kind == 1) {
        if (flAbs(o->unk38[1] - floorY) < 50.0f) {
            found = 1;
        }
    }
    Coll_GetFloorHeight(out, &kind, 0xFF);
    return found;
}

/* Triggers the zones around a character: what 0 at its feet, 1 in front (further for kind 6), 2 the polygon-exit proxy in front, 3 close in front. */
void Char_TouchZones(DrawObjFull *o, u8 what, s32 kind) {
    f32 pos[3];
    f32 reach;

    switch (what) {
    case 0:
        pos[0] = o->unk38[0];
        pos[1] = o->unk38[1];
        pos[2] = o->unk38[2];
        func_005AE270(50.0f, pos, o, kind);
        break;
    case 1:
        reach = 46.0f;
        if ((u8)kind == 6) {
            reach += 7.0f;
        }
        pos[0] = o->unk38[0] + (reach + o->unk1B4[0]) * func_003400C0(o->unk92);
        pos[2] = o->unk38[2] + (reach + o->unk1B4[0]) * func_00340100(o->unk92);
        pos[1] = o->unk38[1];
        func_005AE270(50.0f, pos, o, kind);
        break;
    case 2:
        pos[0] = o->unk38[0] + 46.0f * func_003400C0(o->unk92);
        pos[2] = o->unk38[2] + 46.0f * func_00340100(o->unk92);
        pos[1] = o->unk38[1];
        dispatch_first_active_kind83_proxy_when_point_is_outside_polygon_candidate(pos, o, o->unkCB0);
        break;
    case 3:
        pos[0] = o->unk38[0] + o->unk1B4[0] * func_003400C0(o->unk92);
        pos[2] = o->unk38[2] + o->unk1B4[0] * func_00340100(o->unk92);
        pos[1] = o->unk38[1];
        func_005AE270(60.0f, pos, o, kind);
        break;
    }
}

/* Loads everything a scenario room needs: character assets and voices, the scenario records, messages, routes and enemy placements. */
void func_005BA9D0(void) {
    s32 i;
    s32 model;
    DrawObjFull *obj;

    D_00306590.unk10[2] = 2;
    read_shared_vblank_counter_without_advancing_game_state();
    set_rgb_palette_entry_and_publish_opaque_color(0);
    initialize_scene_stream_stage_once_using_flag43fe_candidate();
    for (obj = D_00476DD0, i = 0; i < (s32)D_0023BE14; i++, obj++) {
        obj->kind = i;
    }
    compact_resource_heap_around_two_resource_setup_stages_candidate();
    func_005BEF00();
    for (obj = D_00476DD0, i = 0; i < (s32)D_0023BE14; i++, obj++) {
        load_costume_asset_31b0(obj);
        load_stage_asset_variant(obj);
    }
    func_001AFBB0();
    reset_actor_progression_modifiers_for_configured_actor_count_candidate();
    func_00565A20();
    func_00688BC0();
    decode_nested_npc_set_file_into_at_most_sixty_four_spawn_records_candidate();
    load_scenario_emd_records_and_expand_selected_spawn_group_candidate();
    load_asset_with_callback();
    Script_RunRoomRoutine1();
    load_single_mode_navigation_resource_and_initialize_owned_overlay_consumers_candidate();
    cache_ten_localized_resource_strings_in_bounded_slots_candidate();
    load_scenario_message_binary_with_optional_u_variant_candidate();
    load_current_scenario_rtp_file_into_shared_route_buffer_candidate();
    load_scenario_enemy_placement_epp_or_write_minus_one_marker_candidate();
    release_first_matching_asset_for_each_key_in_range_candidate(0x2600, 2);
    func_1D8EC0();
    flCompact();
    func_006BA8C0();
    func_006BAD50();
    func_006C9550();
    for (obj = D_00476DD0, i = 0; i < (s32)D_0023BE14; i++, obj++) {
        model = obj->unkBB4;
        if (model != 0) {
            if ((u16)model == 0x5B) {
                func_1B9C10(i, 6);
            } else {
                func_1B9C10(i, obj->unkB98);
            }
        } else {
            func_1B9C10(i, obj->unkB98);
        }
    }
    func_1B9C10(4, 8);
    read_shared_vblank_counter_without_advancing_game_state();
    D_00306590.unk10[2] = 0;
    D_00306590.unk3E = 0;
}

/* Tells whether player or NPC `who` may pick up the item slot: the slot must be in use, the holder must not already carry a flagged copy, and the scene's mutually exclusive items (the 0x296B group and the 0x2971 pair in scene 6, the 0x2CEE pair in scene 15) must not already be held. */
s32 Item_CanTake(u16 who, u8 item) {
    ItemSlot *it = &D_003967D0[item];
    DrawObjFull *o;

    if (*(s8 *)it == 0) {
        return 0;
    }
    if (who < 4) {
        o = &D_00476DD0[who];
    } else {
        o = func_00651300(who - 4);
    }
    if (o == NULL) {
        return 0;
    }
    if (ItemSlot_TestFlags(item, 0x8000000) && (u8)Char_FindItemSlot(o, it->unk6)) {
        return 0;
    }
    if (D_00306590.unk1A == 6) {
        switch (it->unk6) {
        case 0x2971:
            if ((u8)Char_FindItemSlot(o, 0x2972)) {
                return 0;
            }
            break;
        case 0x2972:
            if ((u8)Char_FindItemSlot(o, 0x2971)) {
                return 0;
            }
            break;
        case 0x296B:
            if ((u8)Char_FindItemSlot(o, 0x296C) || (u8)Char_FindItemSlot(o, 0x296D)) {
                return 0;
            }
            break;
        case 0x296C:
            if ((u8)Char_FindItemSlot(o, 0x296B) || (u8)Char_FindItemSlot(o, 0x296D)) {
                return 0;
            }
            break;
        case 0x296D:
            if ((u8)Char_FindItemSlot(o, 0x296B) || (u8)Char_FindItemSlot(o, 0x296C)) {
                return 0;
            }
            break;
        }
    } else if (D_00306590.unk1A == 0xF) {
        switch (it->unk6) {
        case 0x2CEE:
            if ((u8)Char_FindItemSlot(o, 0x2D1E)) {
                return 0;
            }
            break;
        case 0x2D1E:
            if ((u8)Char_FindItemSlot(o, 0x2CEE)) {
                return 0;
            }
            break;
        }
    }
    return 1;
}

