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
    f32 v[3];
} ItemVec3;

typedef struct {
    u16 v;
    u8 unk2[2];
} PoseEntry;

extern PoseEntry D_00730390[][4];
extern u8 D_007175A0[0x200];
extern u8 D_00716770[0x204];
ItemInfo *ItemSlot_GetInfo(u8 i);
void ItemSlot_MakeArea(ItemSlot *e);
s32 ItemObj_Free(ItemObj *o);
ItemObj *ItemObj_New(s32 id, s32 a);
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
extern u16 D_0038AE12[];
extern u32 D_0023BE14;
u32 append_eligible_owned_resources_and_regroup_auxiliary_list_candidate(s8 who, u8 *items, s32 n);
void *memset(void *p, s32 c, u32 n);
void func_00631CE0(void);
void ItemSlot_Release(u8 slot, u8 owner);
s32 is_locally_controlled_actor_candidate(void *o);
void func_0034B7D0(s32 a, s32 b, s32 c);

/* A character's held item slots (0x10AC) and the spare one (0x10B6). */
typedef struct {
    u8 pad0[0x10AC];
    u8 held[3];         /* 0x10AC */
    u8 pad10AF[0x10B6 - 0x10AF];
    u8 extra;           /* 0x10B6 */
} HeldView;

/* A character's hit record (0x148: who hit it) and its current target (0xB3C). */
typedef struct {
    u8 pad0[0x148];
    u8 attackerKind;    /* 0x148 */
    u8 attackerSlot;    /* 0x149 */
    u8 attackerKind2;   /* 0x14A */
    u8 attackerSlot2;   /* 0x14B */
    u8 pad14C[0xB3C - 0x14C];
    DrawObjFull *target; /* 0xB3C */
} ReportView;

/* Who a player's hit links to: the bytes the two players of a hit store about each other. */
typedef struct {
    u8 pad0[0x1096];
    u8 hitBy;           /* 0x1096 */
    u8 hitTo;           /* 0x1097 */
} HitLinkView;
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
void func_005AE270(f32 radius, f32 *pos, DrawObjFull *o, s32 kind);
void dispatch_first_active_kind83_proxy_when_point_is_outside_polygon_candidate(f32 *p, DrawObjFull *o, u8 area);
void read_shared_vblank_counter_without_advancing_game_state(void);
void reload_common_and_character_motion_banks_when_room_selector_changes(void);
void func_1B2B20(void);
void reconcile_mode_one_asset_caches_against_two_requested_room_lists_candidate(void);
void func_006965E0(void);
void broadcast_state2_members(void);
void func_00662DC0(void);
void rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate(void);
void clear_contact_registry_and_auxiliary_collision_boundary_candidate(void);
void func_006897A0(void);
void load_relocate_and_dispatch_room_sections_through_owned_callback_table_candidate(void);
void apply_pending_actor_bound_scene_transition_control_candidate(void);
void func_006402B0(void);
void ItemObj_RemakeRoom(void);
void func_00688AE0(void);
void func_00651340(void);
void Players_Update(void);
void func_00346810(void);
void func_00346900(void);
void func_00346990(void);
void postprocess_eight_actor_slots_room_motion_state_and_authority_statistics_candidate(void);
void func_00651660(void);
void func_34AC40(void);
void initialize_scene_texture_color_and_render_program_workers_candidate(void);
void func_1B8E30(void);
void invoke_overlay_810F40_only_in_session_mode1(void);
void func_006BA8C0(void);
void flCompact(void);
void admit_map_room_and_mark_its_door_record_groups_candidate(u16 room);
void func_006AB4E0(s32 n);
void func_1DABC0(DrawObjFull *o);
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

/* The last steps of loading a room: compacts memory, sets up the actors, items, room objects and players, then starts the room's sound and map records. */
void finalize_room_loading_and_recreate_actor_resource_instances_candidate(void) {
    DrawObjFull *p;
    s32 i;

    read_shared_vblank_counter_without_advancing_game_state();
    flCompact();
    reload_common_and_character_motion_banks_when_room_selector_changes();
    flCompact();
    func_1B2B20();
    reconcile_mode_one_asset_caches_against_two_requested_room_lists_candidate();
    func_006965E0();
    flCompact();
    broadcast_state2_members();
    func_00662DC0();
    flCompact();
    rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate();
    clear_contact_registry_and_auxiliary_collision_boundary_candidate();
    func_006897A0();
    load_relocate_and_dispatch_room_sections_through_owned_callback_table_candidate();
    apply_pending_actor_bound_scene_transition_control_candidate();
    flCompact();
    func_006402B0();
    ItemObj_RemakeRoom();
    func_00688AE0();
    func_00651340();
    Players_Update();
    func_00346810();
    func_00346900();
    func_00346990();
    postprocess_eight_actor_slots_room_motion_state_and_authority_statistics_candidate();
    func_00651660();
    func_34AC40();
    initialize_scene_texture_color_and_render_program_workers_candidate();
    func_1B8E30();
    for (i = 0, p = D_00476DD0; i < 8; i++, p++) {
        if (p->active != 0) {
            func_1DABC0(p);
        }
    }
    read_shared_vblank_counter_without_advancing_game_state();
    invoke_overlay_810F40_only_in_session_mode1();
    func_006BA8C0();
    admit_map_room_and_mark_its_door_record_groups_candidate(D_00306590.unk1C);
    func_006AB4E0(-1);
    D_00306590.unk3E = 0;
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

/* Drops what the character holds into the shared list when it is knocked out (mode 0: the local player only, mode 1: the others), returning how many items. */
s32 Char_DropHeldItems(DrawObjFull *o, s32 a) {
    HeldView *view = (HeldView *)o;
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
        func_00631CE0();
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
    memset(o->unkC84, 0, 4);
    memset(o->unkC88, 0, 0x20);
    if (m == 1) {
        return n;
    }
    o->unkD92 |= 0x2000;
    return n;
}

/* Tells the two players of a hit about each other: counts the hit for the local attacker and sends the hit messages, then links their records. */
void Net_ReportHit(DrawObjFull *o) {
    DrawObjFull *q;
    DrawObjFull *p = ((ReportView *)o)->target;

    if (((ReportView *)o)->attackerKind != 0) {
        if (((ReportView *)o)->attackerKind2 != 0) {
            return;
        }
        if (((ReportView *)o)->attackerSlot2 >= D_0023BE14) {
            return;
        }
        q = &D_00476DD0[((ReportView *)o)->attackerSlot2];
    } else {
        if (((ReportView *)o)->attackerSlot >= D_0023BE14) {
            return;
        }
        q = &D_00476DD0[((ReportView *)o)->attackerSlot];
    }
    if (p == NULL || p->active == 0 || p->visible == 0) {
        return;
    }
    if (p->type == 0 && q->kind == p->kind) {
        return;
    }
    if (is_locally_controlled_actor_candidate(q) == 1) {
        D_0038AE12[0]++;
        if (p->type == 0) {
            func_0034B7D0(7, (u16)(((p->unkB98 & 0xF) << 12) | (p->unkBB4 & 0xFFF)), 0);
        }
    }
    if (is_locally_controlled_actor_candidate(p) == 1 && p->type == 0) {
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
        }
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

/* Makes the object of an item slot: places it, poses it (resting angle and height by item type) and, for the item kinds that sit on the floor, drops it to the floor height. File 2 floor-snaps three item types. */
void *ItemSlot_MakeObj(ItemSlot *e) {
    s8 posed = 0;
    ItemObj *o;
    s8 col;
    s8 k;
    u16 v;

    if (e->obj != NULL) {
        ItemObj_Free(e->obj);
        e->obj = NULL;
    }
    o = ItemObj_New(e->unk6, 0);
    if (o == NULL) {
        return NULL;
    }
    *(ItemVec3 *)o->pos = *(ItemVec3 *)e->pos;
    o->rot[2] = e->unk14;
    o->rot[1] = e->unk16;
    o->flags = e->flags;
    o->index = e->index;
    e->obj = o;
    if (e->unk6 == 0x2CF7 || e->unk6 == 0x2B01 || e->unk6 == 0xA1) {
        query_floor_height_and_return_class_with_local_scratch_candidate(o->pos, o->unk241, 0xFF);
    } else if ((u16)e->owner == 0) {
        o->flags |= 0x80000;
        col = ItemSlot_GetInfo(e->index)->unkC;
        k = ItemSlot_GetInfo(e->index)->unkD;
        if (e->unk3 == 0) {
            v = D_00730390[(s8)e->unk2D][col].v;
            if (v != 0) {
                o->rot[2] = v;
                posed = 1;
                o->unk218 = ((f32 *)D_007175A0)[k];
            }
        }
        if (posed == 0) {
            o->pos[1] += ((f32 *)D_00716770)[e->type];
            o->unk218 = 0.0f;
        }
        if (e->unk3 == 0) {
            e->flags &= ~0x200000;
            o->flags &= ~0x200000;
        }
        if (!(e->flags & 0x200000)) {
            ItemSlot_MakeArea(e);
        }
        if (o->flags & 0x800) {
            o->unkE = (s16)(func_001ADEF0(1) & 0x1F) + 0x3C;
            o->unk12 = 0;
        }
        query_floor_height_and_return_class_with_local_scratch_candidate(o->pos, o->unk241, 0xFF);
    }
    return o;
}
