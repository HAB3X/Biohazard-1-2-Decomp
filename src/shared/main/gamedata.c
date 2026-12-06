/* The game's object pools, cleared for each game: model blocks, materials, the packet groups and memory
   handles in use and the motion sets; loading a model's materials and parts, and freeing models. */
#ifdef VERSION_F2   /* File 2's names for these */
#define func_341B20 func_00341B20
#endif
#include "common.h"
#include "game.h"
#include "options.h"
#include "model.h"
#include "motion.h"

/* A motion set's size (File 2's is 4 bytes bigger). */
#ifdef VERSION_F2
#define MOTION_SET 0x1F48
#else
#define MOTION_SET 0x1F44
#endif

void *memset(void *dst, s32 c, u32 n);
void release_and_clear_character_motion_resource_record_candidate(MotionSet *set);
void release_motion_family_zero_and_clear_global_flag_candidate(void);
void release_motion_families_one_and_two_candidate(void);

extern u8 D_48BF9F[];                               /* (SUBMAIN.BIN) */
extern u16 D_48B9B8[], D_48B9BA[], D_48B9BC[], D_48B9BE[];
extern u8 D_0048A810[];

/* In the movie picture state (D_003209B0 + 0x84, ipu.c).
   match: volatile makes both reads load from memory. */
extern volatile s32 D_00320A34[];
extern s32 D_0053AA10[0x2BC];   /* packet groups in use (-1: free) */
extern s32 D_0053A910[0x40];    /* memory handles in use (-1: free) */

extern u8 D_004BBA40[MOTION_SET];
extern u8 D_004B9AF0[MOTION_SET];
extern u8 D_004B7BA0[MOTION_SET];
extern u8 D_004A8180[8][MOTION_SET];
extern u8 D_004948D0[10][MOTION_SET];
extern u8 D_0048FDB0[6][0xC84];
extern u8 D_0048E620[6][0x3EC];
extern u8 D_0048C030[0x3E];

/* (File 2 has four more entries) */
#ifdef VERSION_F2
#define ROSTER_FLAGS 0x42
#else
#define ROSTER_FLAGS 0x3E
#endif

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[2];
    u16 anims[0x640];   /* 0x4 */
} RosterMotions;        /* 0xC84 */

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[2];
    u16 anims[0x1F4];   /* 0x4 */
} RosterMotions2;       /* 0x3EC */

s32 member_id_present_in_any_group_roster(u16 id);
void zero_init_block_0x640(u16 *anims);
void release_500_motion_token_halfwords_tail_adapter(u16 *anims);
extern s8 D_48BF88[];
extern u8 *D_360104[];
extern u16 D_48D994[], D_48CD04[], D_48C074[];
#ifdef VERSION_F2   /* File 2's names for these */
#define D_48C070 D_0048C070
#define D_48CD00 D_0048CD00
#define D_48D990 D_0048D990
#endif
extern u8 D_48D990[], D_48CD00[], D_48C070[];

/* 0x480 blocks of 0x190 bytes, handed out from a stack of pointers. */
extern u8 D_004CA110[0x480][0x190];

extern u8 *D_004BEEF0[];        /* the stack's end (it grows down) */
extern u8 **D_0023BE20;         /* top */
extern s16 D_0023BE24;          /* free */
extern u8 D_004BDA90[0x258];
extern u8 D_0048AC10[0x1254];
s32 func_001A8AD0(s32 id, s32 flag);
void func_005BB110(s32 a, s32 b);
void group_table_free_all(void);
void func_001CFC50(void);
void release_cached_model_pointers_and_reset_pools_candidate(void);
void release_all_motion_cache_tokens_candidate(void);
void release_global_character_additional_and_scene_motion_stores_candidate(void);
void func_001B1DF0(void);
void func_005BA2B0(void);
void func_00548CD0(void);
void flSndAllStop(void);
void stop_three_stream_channels_in_status_three_candidate(void);
void func_003419C0(void);
void func_001B9240(void);
void clear_float_overlay_state_and_status_candidate(void);
void func_00347950(void);
void clear_text_queue_and_unregister_message_draw_callback_candidate(void);
void cancel_profile_fade_and_clear_fullscreen_fade_candidate(void);
extern s16 D_0048B9BC[];
extern s16 D_0048B9BE[];
extern u8 D_0048B9C0[];
extern u8 D_0048A810[0x400];
extern s32 D_004BDCF0[0x480];   /* blocks that aren't the pool's */
s32 func_0018BF70(u32 n);
s32 flReleaseInitMotionSetHandle(s32 handle);
void release_and_clear_model_part_record_arena_candidate(void);
s32 flReleaseMotionSetHandle(s32 handle);
extern MotionRange D_00216910[];
s32 plAMOGetMaterialNum(void *p);
void *tlv_entryA_payload_ptr(void *p, u32 n);
void *plAMOGetTextureData(void *p, u32 n);
s32 find_asset_handle_at_offset_from_normalized_current_key_candidate(s32 n);
s32 rescache_lookup_current(s32 id);
s32 rescache_lookup_by_index_array(s16 *tex, s32 n);
extern u32 D_00218E30[];        /* packet layouts, by mode */
s32 plAMOGetModelNum(void *p);
s32 plAMOGetMaterialListNum(void *p, u32 n);
s32 plAMOGetMaterialList(void *p, u32 n, s32 *out);
s32 plAMOGetModelAttribute(u32 *out, void *p, u32 n);
s32 resource_entry_lookup_typed(void *out, void *p, u32 n);
s32 ModelFile_GetPartList(s16 *out, void *p, u32 n);
s32 allocate_clay_render_resource_copy_optional_source_and_initialize_candidate(void *mesh, u32 layout);
void handle_table700_add(s32 group);
void func_001D5B40(u32 *b, ModelPart *part);
s32 flGetFrame(u32 *mark);
void flReleaseFrame(u32 *mark);
void flSetRenderState(s32 cmd, u32 arg);
extern s32 D_0023A0D0[2];
extern s32 D_0023A0D8[2];
extern s32 D_0023A0E0[2];
extern s32 D_0023A0E8[2];
extern s32 D_0023A0F0[2];
extern u32 D_00218EC0[];
extern u32 D_00218EF0[];
extern u32 D_00218F10[];

void initialize_seven_hundred_model_pointer_cache_slots_to_minus_one(void) {
    s32 *p = D_0053AA10;
    s32 i;

    for (i = 0; i < 0x2BC; i++) {
        *p++ = -1;
    }
}

void initialize_sixty_four_motion_token_cache_slots_to_minus_one(void) {
    s32 *p = D_0053A910;
    s32 i;

    for (i = 0; i < 0x40; i++) {
        *p++ = -1;
    }
}

void zero_motion_store_c84_tail_adapter(void *p) {
    memset(p, 0, 0xC84);
}

void zero_character_motion_store_1f44_tail_adapter(void *p) {
#ifdef VERSION_F2
    memset(p, 0, 0x1F48);       /* File 2's motion set is 4 bytes bigger */
#else
    memset(p, 0, 0x1F44);
#endif
}

void zero_motion_store_3ec_tail_adapter(void *p) {
    memset(p, 0, 0x3EC);
}

void zero_global_motion_resource_stores_and_reset_id_map_candidate(void) {
    s32 i;

    zero_character_motion_store_1f44_tail_adapter(D_004BBA40);
    zero_character_motion_store_1f44_tail_adapter(D_004B9AF0);
    zero_character_motion_store_1f44_tail_adapter(D_004B7BA0);
    for (i = 0; i < 8; i++) {
        zero_character_motion_store_1f44_tail_adapter(D_004A8180[i]);
    }
    for (i = 0; i < 10; i++) {
        zero_character_motion_store_1f44_tail_adapter(D_004948D0[i]);
    }
    for (i = 0; i < 6; i++) {
        zero_motion_store_c84_tail_adapter(D_0048FDB0[i]);
    }
    for (i = 0; i < 6; i++) {
        zero_motion_store_3ec_tail_adapter(D_0048E620[i]);
    }
#ifdef VERSION_F2
    for (i = 0x41; i >= 0; i--) {
#else
    for (i = 0x3D; i >= 0; i--) {
#endif
        D_0048C030[i] = 0xFF;
    }
}

void func_001B0230(void) {
    u8 *p;
    s16 i;

    memset(D_004CA110, 0, sizeof(D_004CA110));
    p = D_004CA110[0x47F];
    D_0023BE20 = D_004BEEF0;
    for (i = 0; i < 0x480; i++) {
        *--D_0023BE20 = p;
        p -= 0x190;
    }
    D_0023BE24 = 0x480;
}

/* A free 0x190-byte block from the stack (NULL: none left). */
u8 *func_001B0330(void) {
    u8 *p;

    if (D_0023BE24 == 0) {
        return NULL;
    }
    p = *D_0023BE20;
    *D_0023BE20 = NULL;
    D_0023BE20++;
    D_0023BE24--;
    return p;
}

void func_001B02B0(void) {
    s16 i;

    for (i = 0; i < 0x258; i++) {
        memset((u8 *)D_004BEEF0 + i * 0x4C, 0, 0x4C);
        D_004BDA90[i] = 0;
    }
}

/* A free material id (0 if none). */
// src: PAL-SERVER 0x001A9D30 GUESS (confidence: high)
u16 slot_alloc_bitmap600(void) {
    u16 i;

    for (i = 0; i < 0x258; i++) {
        if (D_004BDA90[i] == 0) {
            D_004BDA90[i] = 1;
            return i;
        }
    }
    return 0;
}

/* Resets the sound, options, textures, fades and the rest of the shell's own state. */
void release_scene_auxiliary_subsystems_in_fixed_order_candidate(void) {
    flSndAllStop();
    stop_three_stream_channels_in_status_three_candidate();
    func_003419C0();
    func_001CFC50();
    func_001B9240();
    clear_float_overlay_state_and_status_candidate();
    func_00347950();
    clear_text_queue_and_unregister_message_draw_callback_candidate();
    cancel_profile_fade_and_clear_fullscreen_fade_candidate();
}

/* Clears the game's work when leaving it: the overlays' own (when overlay 2 or 3 is loaded, func_001A8AD0),
   textures, packet groups and memory handles, then the shell's (release_scene_auxiliary_subsystems_in_fixed_order_candidate). */
// src: MH1 (the name)
void clr_shell_work(void) {
    if (func_001A8AD0(2, 0)) {
        func_005BB110(2, -1);
        group_table_free_all();
    }
    func_001CFC50();
    release_cached_model_pointers_and_reset_pools_candidate();
#ifdef VERSION_F2
    func_001B1DF0();    /* File 2's own function here */
#else
    release_global_character_additional_and_scene_motion_stores_candidate();
#endif
    release_all_motion_cache_tokens_candidate();
    if (func_001A8AD0(2, 0)) {
        func_005BA2B0();
    }
#ifndef VERSION_F2
    if (func_001A8AD0(3, 0)) {
        func_00548CD0();
    }
#endif
    release_scene_auxiliary_subsystems_in_fixed_order_candidate();
}

void clear_two_scene_state_blocks(void) {
#ifdef VERSION_F2
    memset(&D_0048BF60, 0, 0xD4);
    memset(D_0048AC10, 0, 0x1324);
#else
    memset(&D_0048BF60, 0, sizeof(D_0048BF60));
    memset(D_0048AC10, 0, sizeof(D_0048AC10));
#endif
}

void clear_session_byte_3243CD(void) {
    D_00306590.unkD = 0;
}

/* Left empty in the release (it took arguments). */
void func_001B69A0(void) {
}

void set_session_byte_3243CD(void) {
    D_00306590.unkD = 1;
}

/* Left empty in the release. */
void func_001CF590(void) {
}

void func_001CF5A0(s16 *p) {
    p[1] = D_00320A34[0];
    flSetRenderState(4, D_00320A34[0]);
}

void clear_scene_resource_group_trackers_and_all_four_current_previous_id_arrays(void) {
    D_0048B9BC[0] = 0;
    D_0048B9BE[0] = 0;
    memset(D_0048B9C0, 0, 4);
    memset(D_0048A810, 0xFF, 0x400);
}

void clear_motion_and_scene_resource_selectors_and_reset_id_arrays(void) {
#ifdef VERSION_F2
    D_48B9BA[0] = 0;
    D_48B9BC[0] = 0;
    D_48B9BE[0] = 0;
    D_48B9B8[0] = 0;
    memset(D_0048A810, 0xFF, 0x600);
#else
    D_48B9BC[0] = 0;
    D_48B9BE[0] = 0;
    D_48B9B8[0] = 0;
    D_48B9BA[0] = 0;
    memset(D_0048A810, 0xFF, 0x400);
#endif
}

/* Freeing a model. */

/* Frees every packet group in use, then resets the other tables (func_001B02B0, func_001B0230, release_and_clear_model_part_record_arena_candidate). */
void release_cached_model_pointers_and_reset_pools_candidate(void) {
    s32 *p = D_0053AA10;
    s32 i;

    for (i = 0; i < 0x2BC; i++, p++) {
        if (*p != -1 && *p != 0) {
            func_0018BF70(*p);
            *p = -1;
        }
    }
    func_001B02B0();
    func_001B0230();
    release_and_clear_model_part_record_arena_candidate();
}

/* Frees every memory handle in use. */
void release_all_motion_cache_tokens_candidate(void) {
    s32 *p = D_0053A910;
    s32 i;

    for (i = 0; i < 0x40; i++, p++) {
        if (*p != -1) {
            flReleaseInitMotionSetHandle(*p);
            *p = -1;
        }
    }
}

/* Note a packet group as in use (in the first free entry). */
// src: PAL-SERVER 0x001A99C0 GUESS (confidence: high)
void handle_table700_add(s32 group) {
    s32 *p = D_0053AA10;
    s32 i;

    for (i = 0; i < 0x2BC; i++, p++) {
        if (*p == -1) {
            *p = group;
            return;
        }
    }
}

void invalidate_model_pointer_cache_matches(s32 group) {
    s32 *p = D_0053AA10;
    s32 i;

    for (i = 0; i < 0x2BC; i++, p++) {
        if (*p == group) {
            *p = -1;
        }
    }
}

/* Note a memory handle as in use (in the first free entry). */
// src: PAL-SERVER 0x001A9A90 GUESS (confidence: high)
void handle_table64_add(s32 handle) {
    s32 *p = D_0053A910;
    s32 i;

    for (i = 0; i < 0x40; i++, p++) {
        if (*p == -1) {
            *p = handle;
            return;
        }
    }
}

// src: PAL-SERVER 0x001A9AE0 GUESS (confidence: high)
void handle_table64_remove(s32 handle) {
    s32 *p = D_0053A910;
    s32 i;

    for (i = 0; i < 0x40; i++, p++) {
        if (*p == handle) {
            *p = -1;
        }
    }
}

static s32 func_001B0370(u8 *block) {
    s32 *p = D_004BDCF0;
    s32 i;

    for (i = 0; i < 0x480; i++, p++) {
        if (*p == (s32)block) {
            return 1;
        }
    }
    return 0;
}

/* Gives a block back to the pool. */
void func_001B03B0(u8 *block) {
    if (func_001B0370(block) != 1) {
        D_0023BE24++;
        *--D_0023BE20 = block;
        memset(block, 0, 0x190);
    }
}

void recycle_model_node_arrays_with_secondary_ownership_flag_candidate(Slot1468 *m) {
    u32 *p;
    s32 i;
    u32 *q;
    s32 k;

    for (i = 0, p = m->unk0; i < m->nblocks; i++, p++) {
        func_001B03B0((u8 *)*p);
        *p = 0;
    }
    m->unk0 = NULL;
    q = m->unk4;
    if (q != NULL && m->unk81C != 1) {
        for (k = 0; k < m->nblocks; k++, q++) {
            if (*q != 0) {
                func_001B03B0((u8 *)*q);
            }
            *q = 0;
        }
    }
    m->unk4 = NULL;
    m->nblocks = 0;
}

void release_model_auxiliary_record_indices(Slot1468 *m) {
    s32 i;

    for (i = 0; i < m->nids; i++) {
        D_004BDA90[m->ids[i]] = 0;
        memset((u8 *)D_004BEEF0 + m->ids[i] * 0x4C, 0, 0x4C);
        m->ids[i] = 0;
    }
    m->nids = 0;
}

void clear_and_deactivate_model_part_record_span_candidate(u8 *buf) {
    GameWork *w = &D_0029B140;
    s32 i;

    for (i = 0; i < 100; i++) {
        if (w->bufs[i] == buf) {
            break;
        }
    }
    if (i != 100) {
        if (w->counts[i] != 0) {
            memset(w->bufs[i], 0, w->counts[i] * 0x98);
            w->owner[i] = 0;
        }
    }
}

s32 roster_id_present_in_any_group(Slot1468 *m);

s32 func_001A8AD0(s32 module, s32 b);



void release_cached_model_pointers_and_reset_pools_candidate(void);
void release_global_character_additional_and_scene_motion_stores_candidate(void);
void release_all_motion_cache_tokens_candidate(void);
void func_005BA2B0(void);
void func_00548CD0(void);
void flSndAllStop(void);
void stop_three_stream_channels_in_status_three_candidate(void);
void func_003419C0(void);
void clear_float_overlay_state_and_status_candidate(void);
void func_00347950(void);
void clear_text_queue_and_unregister_message_draw_callback_candidate(void);
void cancel_profile_fade_and_clear_fullscreen_fade_candidate(void);
void func_341B20(void);
void func_001B9140(s32 a);
void stop_port_zero_controller_vibration_candidate(void);
void cleanup_and_clear_first_twelve_resident_callback_slots_candidate(void);
void clear_two_scene_state_blocks(void);
void clr_shell_work(void);
void release_scene_auxiliary_subsystems_in_fixed_order_candidate(void);
void func_001A96D0(void);
void func_001B69B0(void);
void func_001BB190(void);
void initialize_slot_four_with_external57f1f0_then_request_primary_one_candidate(void);
extern s16 D_0023BB94, D_0023BB98;

/* Releases what the game loaded: the scenario's models (when module 2 is loaded), textures and the sounds. */
void release_scene_caches_and_auxiliary_services_variant_candidate(void) {
    if (func_001A8AD0(2, 0)) {
        func_005BB110(2, -1);
        group_table_free_all();
    }
    func_001CFC50();
    release_cached_model_pointers_and_reset_pools_candidate();
    release_global_character_additional_and_scene_motion_stores_candidate();
    release_all_motion_cache_tokens_candidate();
    if (func_001A8AD0(2, 0)) {
        func_005BA2B0();
    }
    if (func_001A8AD0(3, 0)) {
        func_00548CD0();
    }
    flSndAllStop();
    stop_three_stream_channels_in_status_three_candidate();
    func_003419C0();
    func_001CFC50();
    clear_float_overlay_state_and_status_candidate();
    func_00347950();
    clear_text_queue_and_unregister_message_draw_callback_candidate();
    cancel_profile_fade_and_clear_fullscreen_fade_candidate();
}

/* Ends a game: stops sound and effects, clears the tasks and the game's work. */
void transition_to_lightweight_render_and_release_scene_services_candidate(void) {
    D_0023BB94 = 0;
    func_341B20();
    stop_three_stream_channels_in_status_three_candidate();
    flSndAllStop();
    func_001B9140(3);
    stop_port_zero_controller_vibration_candidate();
    cleanup_and_clear_first_twelve_resident_callback_slots_candidate();
    if (func_001A8AD0(2, 0)) {
        if (D_00306590.unk0 != 0 || D_0023BB98 == 1) {
            clear_two_scene_state_blocks();
            clr_shell_work();
        }
    }
    if (func_001A8AD0(3, 0)) {
        clr_shell_work();
    }
    release_scene_auxiliary_subsystems_in_fixed_order_candidate();
    D_0023BB98 = 0;
    func_001A96D0();
    func_001B69B0();
    func_001BB190();
    initialize_slot_four_with_external57f1f0_then_request_primary_one_candidate();
}

void destroy_model_resources_nodes_and_part_array_candidate(Slot1468 *m) {
    s32 i;
    s32 g;
    s32 off;

    if (m->buf == NULL) {
        return;
    }
    for (i = 0; i < m->nparts; i++) {
        off = i * 0x98;
        g = ((ModelPart *)(m->buf + off))->group;
        if (g != -1 && g != 0) {
            func_0018BF70(g);
            invalidate_model_pointer_cache_matches(((ModelPart *)(m->buf + off))->group);
            ((ModelPart *)(m->buf + off))->group = 0;
        }
    }
    release_model_auxiliary_record_indices(m);
    recycle_model_node_arrays_with_secondary_ownership_flag_candidate(m);
    if (m->unk80C != 0) {
        flReleaseInitMotionSetHandle(m->unk80C);
        handle_table64_remove(m->unk80C);
        m->unk80C = 0;
    }
    clear_and_deactivate_model_part_record_span_candidate(m->buf);
    m->buf = NULL;
    m->nparts = 0;
}

/* Releases a model's part groups, texture ids and motion handle, keeping its parts. */
void release_model_parts_and_motion_keep_node_and_part_storage_candidate(Slot1468 *m) {
    s32 i;
    s32 g;
    s32 off;

    if (m->buf == NULL) {
        return;
    }
    for (i = 0; i < m->nparts; i++) {
        off = i * 0x98;
        g = ((ModelPart *)(m->buf + off))->group;
        if (g != -1 && g != 0) {
            func_0018BF70(g);
            invalidate_model_pointer_cache_matches(((ModelPart *)(m->buf + off))->group);
            ((ModelPart *)(m->buf + off))->group = 0;
        }
    }
    release_model_auxiliary_record_indices(m);
    if (m->unk80C != 0) {
        flReleaseInitMotionSetHandle(m->unk80C);
        handle_table64_remove(m->unk80C);
        m->unk80C = 0;
    }
    m->nparts = 0;
}

/* Releases a model's parts: their groups only when no scenario model shares them (returned: 1 when one does, or
   when there are no parts). */
s32 release_model_storage_conditioned_by_resource_status_candidate(Slot1468 *m) {
    s32 i;
    s32 g;
    s32 shared;
    s32 off;

    if (m->buf == NULL) {
        return 1;
    }
    shared = roster_id_present_in_any_group(m) == 1;
    for (i = 0; i < m->nparts; i++) {
        off = i * 0x98;
        g = ((ModelPart *)(m->buf + off))->group;
        if (g != -1 && g != 0) {
            if (!shared) {
                func_0018BF70(g);
                invalidate_model_pointer_cache_matches(((ModelPart *)(m->buf + off))->group);
            }
            ((ModelPart *)(m->buf + off))->group = 0;
        }
    }
    if (m->unk80C != 0) {
        flReleaseInitMotionSetHandle(m->unk80C);
        handle_table64_remove(m->unk80C);
        m->unk80C = 0;
    }
    clear_and_deactivate_model_part_record_span_candidate(m->buf);
    m->buf = NULL;
    m->nparts = 0;
    return shared;
}


void release_model_and_conditionally_release_node_ownership_candidate(Slot1468 *m) {
    if (release_model_storage_conditioned_by_resource_status_candidate(m) != 1) {
        release_model_auxiliary_record_indices(m);
    }
    recycle_model_node_arrays_with_secondary_ownership_flag_candidate(m);
}

s32 member_list_intersects_active_group_dup(Slot1468 *m);

/* As release_model_storage_conditioned_by_resource_status_candidate, with the model's group shared when member_list_intersects_active_group_dup says so; then frees
   what release_model_and_conditionally_release_node_ownership_candidate frees. */
void release_model_using_alternate_resource_status_gate_candidate(Slot1468 *m) {
    s32 i;
    s32 g;
    s32 shared;
    s32 off;

    if (m->buf == NULL) {
        shared = 1;
    } else {
        if (member_list_intersects_active_group_dup(m) == 1) {
            shared = 1;
        } else {
            shared = 0;
        }
        for (i = 0; i < m->nparts; i++) {
            off = i * 0x98;
            g = ((ModelPart *)(m->buf + off))->group;
            if (g != -1 && g != 0) {
                if (!shared) {
                    func_0018BF70(g);
                    invalidate_model_pointer_cache_matches(((ModelPart *)(m->buf + off))->group);
                }
                ((ModelPart *)(m->buf + off))->group = 0;
            }
        }
        if (m->unk80C != 0) {
            flReleaseInitMotionSetHandle(m->unk80C);
            handle_table64_remove(m->unk80C);
            m->unk80C = 0;
        }
        clear_and_deactivate_model_part_record_span_candidate(m->buf);
        m->buf = NULL;
        m->nparts = 0;
    }
    if (shared != 1) {
        release_model_auxiliary_record_indices(m);
    }
    recycle_model_node_arrays_with_secondary_ownership_flag_candidate(m);
}

void release_model_parts_auxiliary_and_part_array_keep_motion_candidate(Slot1468 *m) {
    s32 i;
    s32 g;
    s32 off;

    if (m->buf == NULL) {
        return;
    }
    for (i = 0; i < m->nparts; i++) {
        off = i * 0x98;
        g = ((ModelPart *)(m->buf + off))->group;
        if (g != -1 && g != 0) {
            func_0018BF70(g);
            invalidate_model_pointer_cache_matches(((ModelPart *)(m->buf + off))->group);
            ((ModelPart *)(m->buf + off))->group = 0;
        }
    }
    release_model_auxiliary_record_indices(m);
    clear_and_deactivate_model_part_record_span_candidate(m->buf);
    m->buf = NULL;
    m->nparts = 0;
}

/* What a character holds: frees its model when there's one. */
void release_active_model_record_and_clear_active_flag_candidate(s8 *held) {
    if (*held != 0) {
        release_model_parts_auxiliary_and_part_array_keep_motion_candidate((Slot1468 *)(held + 4));
    }
    *held = 0;
}

/* Motion sets: per character D_004A8180[8], the player's D_004B9AF0 and the shared D_004B7BA0. */

/* Frees anims first..first+n-1. */
void release_motion_token_halfword_range_candidate(u16 *anims, s32 first, s32 n) {
    s32 end = first + n;

    for (; first < end; first++) {
        if (anims[first] != 0) {
            flReleaseMotionSetHandle(anims[first]);
            anims[first] = 0;
        }
    }
}

#ifdef VERSION_F2
/* A motion set, let go: its 2000 anims freed and its table cleared. */
void release_and_clear_character_motion_resource_record_candidate(MotionSet *set) {
    release_motion_token_halfword_range_candidate(set->anims, 0, 2000);
    memset(set->index, 0, sizeof(set->index));
    set->unk1F46 = 0;
    set->count = set->per = set->unk1F44 = 0;
}
#else
/* A motion set, let go: its 2000 anims freed and its table cleared. */
void release_and_clear_character_motion_resource_record_candidate(MotionSet *set) {
    release_motion_token_halfword_range_candidate(set->anims, 0, 2000);
    memset(set->index, 0, sizeof(set->index));
    set->per = 0;
    set->count = 0;
}
#endif

/* The whole motion list of a set: 500 entries. */
void release_500_motion_token_halfwords_tail_adapter(u16 *anims) {
    release_motion_token_halfword_range_candidate(anims, 0, 0x1F4);
}

#ifdef VERSION_F2
/* Lets go of the three sets (D_004BBA40, D_004B9AF0, D_004B7BA0) and the eight characters'. */
void func_001B1A60(void) {
    s32 i;

    release_and_clear_character_motion_resource_record_candidate((MotionSet *)D_004BBA40);
    release_and_clear_character_motion_resource_record_candidate((MotionSet *)D_004B9AF0);
    release_and_clear_character_motion_resource_record_candidate((MotionSet *)D_004B7BA0);
    for (i = 0; i < 8; i++) {
        release_and_clear_character_motion_resource_record_candidate((MotionSet *)D_004A8180[i]);
    }
    D_48BF9F[0] = 0;
}
#else
/* Lets go of the three sets (D_004BBA40, D_004B9AF0, D_004B7BA0). */
void release_three_global_motion_resource_stores_candidate(void) {
    release_and_clear_character_motion_resource_record_candidate((MotionSet *)D_004BBA40);
    release_and_clear_character_motion_resource_record_candidate((MotionSet *)D_004B9AF0);
    release_and_clear_character_motion_resource_record_candidate((MotionSet *)D_004B7BA0);
    D_48BF9F[0] = 0;
}
#endif

#ifdef VERSION_F2
/* Lets go of character i's motion set. */
void func_001B1B20(s32 i) {
    release_and_clear_character_motion_resource_record_candidate((MotionSet *)D_004A8180[i]);
}
#else
void release_eight_character_motion_resource_stores_candidate(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        release_and_clear_character_motion_resource_record_candidate((MotionSet *)D_004A8180[i]);
    }
}
#endif

void release_ten_additional_motion_resource_stores_candidate(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        release_and_clear_character_motion_resource_record_candidate((MotionSet *)D_004948D0[i]);
    }
}

/* Drops the roster motion sets: a set whose motions nobody on the roster uses is freed, else only cleared. */
void release_six_motion_store_pairs_and_reset_id_map_candidate(void) {
    RosterMotions2 *set2;
    s32 i;
    s32 j;
    RosterMotions *set;

    for (i = 0; i < 6; i++) {
        for (j = 0, set = &((RosterMotions *)D_0048FDB0)[i]; j < 0x640; j++) {
            if (member_id_present_in_any_group_roster(set->anims[j]) == 1) {
                break;
            }
        }
        if (j == 0x640) {
            zero_init_block_0x640(set->anims);
        } else {
            memset(set->anims, 0, sizeof(set->anims));
        }
        set->unk0 = 0;
        set->unk1 = 0;
        set2 = &((RosterMotions2 *)D_0048E620)[i];
        release_500_motion_token_halfwords_tail_adapter(set2->anims);
        set2->unk0 = 0;
        set2->unk1 = 0;
    }
    for (i = ROSTER_FLAGS - 1; i >= 0; i--) {
        D_0048C030[i] = 0xFF;
    }
}

/* When D_0048BF88 is set: frees the 16 characters' motion sets and the three roster motion tables. */
void release_scene_motion_resources_when_special_mode_active_candidate(void) {
    s32 i;
    u8 *c;

    if (D_48BF88[0] != 0) {
        c = D_360104[0];
        if (c != NULL) {
            for (i = 0; i < 16; i++, c += 0x11A0) {
                s32 h = *(u16 *)(c + 0x1170);

                if (h != 0) {
                    flReleaseMotionSetHandle((u16)h);
                }
            }
        }
        zero_init_block_0x640(D_48D994);
        D_48D990[0] = 0;
        D_48D990[1] = 0;
        zero_init_block_0x640(D_48CD04);
        D_48CD00[0] = 0;
        D_48CD00[1] = 0;
        zero_init_block_0x640(D_48C074);
        D_48C070[0] = 0;
        D_48C070[1] = 0;
    }
}

// src: PAL-SERVER 0x001AA580 GUESS (confidence: high)
void zero_init_block_0x640(u16 *anims) {
    release_motion_token_halfword_range_candidate(anims, 0, 0x640);
}

#ifdef VERSION_F2
/* Frees one end of a motion set: mode 1 the motions marked 0x8000 stay and the anims at the end go;
   any other mode drops the marked ones and the anims from 5. */
void func_001B1960(MotionSet *set, u8 mode) {
    u32 i;

    if (mode != 1) {
        for (i = 0; i < 2000; i++) {
            if (set->index[i] & 0x8000) {
                set->index[i] = 0;
            }
        }
        release_motion_token_halfword_range_candidate(set->anims, 5, set->unk1F44);
    } else {
        for (i = 0; i < 2000; i++) {
            if (!(set->index[i] & 0x8000)) {
                set->index[i] = 0;
            }
        }
        release_motion_token_halfword_range_candidate(set->anims, 2000 - set->unk1F46, set->unk1F46);
    }
}
#else
void release_character_motion_resource_subranges_candidate(MotionSet *set, u8 mode) {
    memset(&set->index[D_00216910[mode].index], 0, D_00216910[mode].nindex * 2);
    release_motion_token_halfword_range_candidate(set->anims, D_00216910[mode].anim, D_00216910[mode].nanim);
}
#endif

#ifdef VERSION_F2
void release_motion_resource_family_in_global_character_stores_candidate(u8 mode) {
    func_001B1960((MotionSet *)D_004B9AF0, mode);
    func_001B1960((MotionSet *)D_004B7BA0, mode);
}
#else
void release_motion_resource_family_in_global_character_stores_candidate(u8 mode) {
    MotionSet *set;
    s32 i;

    release_character_motion_resource_subranges_candidate((MotionSet *)D_004B9AF0, mode);
    release_character_motion_resource_subranges_candidate((MotionSet *)D_004B7BA0, mode);
    for (i = 0; i < 8; i++) {
        set = (MotionSet *)D_004A8180[i];
        release_character_motion_resource_subranges_candidate(set, mode);
        if (mode == 1) {
            release_character_motion_resource_subranges_candidate(set, 0);
        }
    }
}
#endif

void release_motion_family_zero_and_clear_global_flag_candidate(void) {
    release_motion_resource_family_in_global_character_stores_candidate(0);
    D_0048BF60.unk3F = 0;
}

#ifdef VERSION_F2
void release_motion_families_one_and_two_candidate(void) {
    release_motion_resource_family_in_global_character_stores_candidate(1);
}
#else
void release_motion_families_one_and_two_candidate(void) {
    release_motion_resource_family_in_global_character_stores_candidate(1);
    release_motion_resource_family_in_global_character_stores_candidate(2);
}
#endif

#ifdef VERSION_F2
void release_all_character_motion_families_and_deactivate_stores_candidate(void) {
    u32 i;

    release_motion_family_zero_and_clear_global_flag_candidate();
    release_motion_families_one_and_two_candidate();
    /* match: one chain across both sets gives the original's store order and widths */
    ((MotionSet *)D_004B7BA0)->unk1F46 = 0;
    ((MotionSet *)D_004B9AF0)->count = ((MotionSet *)D_004B9AF0)->per = ((MotionSet *)D_004B9AF0)->unk1F44 =
        ((MotionSet *)D_004B9AF0)->unk1F46 = ((MotionSet *)D_004B7BA0)->count = ((MotionSet *)D_004B7BA0)->per =
        ((MotionSet *)D_004B7BA0)->unk1F44 = 0;
    for (i = 0; i < 8; i++) {
        func_001B1B20(i);
    }
}
#else
void release_all_character_motion_families_and_deactivate_stores_candidate(void) {
    u32 i;

    release_motion_family_zero_and_clear_global_flag_candidate();
    release_motion_families_one_and_two_candidate();
    D_004B7BA0[1] = 0;
    D_004B7BA0[0] = 0;
    D_004B9AF0[1] = 0;
    D_004B9AF0[0] = 0;
    for (i = 0; i < 8; i++) {
        D_004A8180[i][0] = 0;
        D_004A8180[i][1] = 0;
    }
}
#endif

/* The model's materials, each given a material id; their textures by the model's own texture list
   (tex) or by number from the texture base (D_0023A0C4), else texture 0xFF0. */
// src: PAL-SERVER 0x001D1740 GUESS (confidence: high)
void load_character_stat_table(Slot1468 *m, void *model, s16 *tex) {
    FileMaterial *fm;
    Material *mt;
    u16 *id;
    s32 i;

    m->nids = plAMOGetMaterialNum(model);
    for (i = 0; i < m->nids; i++) {
        fm = tlv_entryA_payload_ptr(model, i);
        id = &m->ids[i];
        *id = slot_alloc_bitmap600();
        mt = (Material *)((u8 *)D_004BEEF0 + *id * 0x4C);
        if (fm->textured != 0) {
            s32 n = *(s32 *)plAMOGetTextureData(model, fm->tex);

            if (tex == NULL) {
                mt->tex = find_asset_handle_at_offset_from_normalized_current_key_candidate(n);
                if (mt->tex == 0) {
                    mt->tex = rescache_lookup_current(0xFF0);
                }
            } else {
                mt->tex = rescache_lookup_by_index_array(tex, n);
            }
            mt->col2[0] = fm->col2[0];
            mt->col2[1] = fm->col2[1];
            mt->col2[2] = fm->col2[2];
            mt->col2[3] = fm->col2[3];
            mt->col1[0] = fm->col1[0];
            mt->col1[1] = fm->col1[1];
            mt->col1[2] = fm->col1[2];
            mt->col1[3] = fm->col1[3];
            mt->col3[0] = fm->col3[0];
            mt->col3[1] = fm->col3[1];
            mt->col3[2] = fm->col3[2];
            mt->col3[3] = fm->col3[3];
            mt->unk34[3] = 0;
            mt->unk34[2] = 0;
            mt->unk34[1] = 0;
            mt->unk34[0] = 0;
            mt->power = fm->power;
        } else {
            mt->col2[0] = fm->col2[0];
            mt->col2[1] = fm->col2[1];
            mt->col2[2] = fm->col2[2];
            mt->col2[3] = fm->col2[3];
            mt->col1[0] = fm->col1[0];
            mt->col1[1] = fm->col1[1];
            mt->col1[2] = fm->col1[2];
            mt->col1[3] = fm->col1[3];
            mt->col3[0] = fm->col3[0];
            mt->col3[1] = fm->col3[1];
            mt->col3[2] = fm->col3[2];
            mt->col3[3] = fm->col3[3];
            mt->unk34[3] = 0;
            mt->unk34[2] = 0;
            mt->unk34[1] = 0;
            mt->unk34[0] = 0;
            mt->power = fm->power;
            mt->tex = 0;
        }
    }
}

/* The model's parts: their materials (state commands 0x3A on), lighting blocks and packets. */
// src: PAL-SERVER 0x001D1960 GUESS (confidence: high)
void load_room_object_table(Slot1468 *m, void *model, u8 mode) {
    u32 mark[2];
    u8 mesh[0x28];
    u32 light[0x14];
    s32 i;
    s32 j;
    u32 *layout;
    s32 off;

    m->nparts = plAMOGetModelNum(model);
    layout = &D_00218E30[mode];
    for (i = 0; i < m->nparts; i++) {
        off = i * sizeof(ModelPart);
        ((ModelPart *)(m->buf + off))->nmats = plAMOGetMaterialListNum(model, i);
        plAMOGetMaterialList(model, i, ((ModelPart *)(m->buf + off))->mats);
        for (j = 0; j < ((ModelPart *)(off + (s32)m->buf))->nmats; j++) {
            flSetRenderState((j + 0x3A) & 0xFF,
                             (u32)((u8 *)D_004BEEF0 + m->ids[((ModelPart *)(off + (s32)m->buf))->mats[j]] * 0x4C));
        }
        if (plAMOGetModelAttribute(light, model, i) >= 0) {
            func_001D5B40(light, (ModelPart *)(m->buf + off));
            ((ModelPart *)(m->buf + off))->lit = 1;
        } else {
            ((ModelPart *)(m->buf + off))->lit = 0;
        }
        flGetFrame(mark);
        if (resource_entry_lookup_typed(mesh, model, i) != 0) {
            ((ModelPart *)(m->buf + off))->group = allocate_clay_render_resource_copy_optional_source_and_initialize_candidate(mesh, *layout);
            if (((ModelPart *)(m->buf + off))->group != 0) {
                handle_table700_add(((ModelPart *)(m->buf + off))->group);
            }
        } else {
            ((ModelPart *)(m->buf + off))->group = -1;
        }
        if (m->unk818 != NULL) {
            ModelFile_GetPartList((s16 *)(m->unk818 + i * 0x42), model, i);
        }
        flReleaseFrame(mark);
    }
}

/* A part's render block (a mesh's 0x48 bytes, plAMOGetModelAttribute) as drawing state commands. */
void func_001D5B40(u32 *b, ModelPart *part) {
    flSetRenderState(0x15, D_0023A0D0[b[1]]);
    if (D_0023A0D0[b[1]] == 2) {
        flSetRenderState(2, D_00218EF0[b[2]]);
        part->unk8D = 0;
        part->unk90 = b[5];
    } else {
        flSetRenderState(2, 0);
        part->unk90 = 0;
        if (b[2] & 1) {
            part->unk8D = 1;
        } else {
            part->unk8D = 0;
        }
    }
    flSetRenderState(0x12, D_0023A0D8[b[8]]);
    flSetRenderState(1, D_00218EC0[b[5]]);
    flSetRenderState(0x66, D_0023A0E0[b[9]]);
    flSetRenderState(0x62, D_0023A0E8[b[7]]);
    flSetRenderState(0xC, D_0023A0F0[b[4]]);
    flSetRenderState(0, D_00218F10[b[3]]);
    switch (b[10]) {
    case 6:
        flSetRenderState(0x5D, 0x06000000);
        break;
    case 5:
        flSetRenderState(0x5D, 0x05000000);
        break;
    default:
    case 0:
        flSetRenderState(0x5D, 0);
        break;
    }
    part->unk89 = b[11];
    part->unk8A = b[12];
    part->unk8B = b[13];
    part->unk8C = (s32)b[16] >> 16;
    part->unk8F = b[15];
}
