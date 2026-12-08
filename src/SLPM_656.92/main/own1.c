/* File 2's own functions of the engine section (no File 1 twin). Names marked as guesses in the symbol list; the rest
   keep their address names until someone works out what they do. */
#include "common.h"
#include "pad.h"
#include "cngnet.h"

s32 ADXF_OpenAfs(s32, s32);
s32 Ave_SifCallRpc(s32, s32, s32);
s32 Ave_SifCallRpcSemaSignal();
s32 Ave_SifCallRpcSemaWait();
s32 CnInetNetworkCleanup_online();
s32 CngNet_MSG_ReadFloat32();
s32 CngNet_MSG_ReadU8();
extern s32 D_0021C000[];
extern s32 D_0021C0B0[];
extern s32 D_0021CC40[];
extern void *D_00239F80;
extern void *D_0023BAFC;
extern void *D_0023BB00;
extern s32 D_0024AC1C;
extern s32 D_0024AD34;
extern s32 D_0024AD48;
extern s32 D_0024ADC0;
extern s32 D_00281E10[];
extern s32 D_002F8894[];
extern s32 D_00301D60[];
extern s32 D_00306390[];
extern s32 D_00306590[];
extern s8 D_0030659C[];
extern u8 D_003065A5[];
extern s8 D_003065BB[];
extern s32 D_00306654[];
extern s32 D_00308E30[];
extern s16 D_0030909C[];
extern s32 D_003130D8[];
extern s32 D_003130EC[];
extern s32 D_00313100[];
extern s32 D_00313890[];
extern s32 D_00313894[];
extern s32 D_00313898[];
extern s32 D_003160B0[];
extern s32 D_00318334[];
extern s32 D_00325930[];
extern s32 D_0048A810[];
extern u8 D_004948D0[];
extern s32 D_490C24[];
s32 f2_func_001B2B50(s32);
extern s32 flFMS[];
s32 flPS2ReleaseSystemMemory(s32);
s32 flSetRenderState(s32, s32);
s32 fmsAllocMemory(s32 *, s32, s32);
s32 admit_texture_palette_residency(s32, s32 *);
s32 set_frame_wait();
s32 is_overlay_loaded(s32, s32);
s32 find_archive_member_index_by_name(void *, s32);
s32 emit_textured_sprite_from_desc(s32 *);
s32 flSndAllStop();
s32 stop_three_stream_channels();
s32 clear_heap_checkpoints();
s32 initialize_render_state_if_flag_clear();
s32 publish_combined_render_mode(s32, s32);
s32 set_bits_from_byte_list(s32 *, s32 *, s32);
s32 func_001AFF60(s32);
s32 release_cached_models();
s32 release_all_motion_cache_tokens();
s32 release_char_motion_record(void *);
s32 release_all_motion_resources();
s32 clear_text_queue_and_unregister();
s32 apply_saved_options();
s32 clear_float_overlay_state_and_status();
s32 cancel_profile_fade_clear_fullscreen();
s32 decode_ff_xor_message_string(s32, s32 *);
s32 reset_snapshot_buffer_pointers();
s32 load_snapshot_buffers_from_block(s32);
s32 func_001C7230(s32, s32, s32);
s32 func_001CFC50();
s32 func_001DD9C0(s32, s32, s32);
s32 func_344AD0();
s32 func_34ACC0();
s32 func_34D600(u8);
s32 func_5BE900();
s32 func_5BF7B0(s32, s32);
s32 group_table_free_all();
s32 iSignalSema();
s32 memcpy(s32 *, s32, s32);
s32 memset(s32 *, s32, s32);
s32 plmemRelease(s32 *, s32);
s32 release_list_channels_and_flush();
s32 rescache_lookup_current(s32);
extern s32 sysmemmgr[];
s32 tarPADFixedAnalogSelectSwitch();

/* Allocates memory of the given size from the file memory system. */
void flAllocMemoryS(s32 arg0) {
    fmsAllocMemory(flFMS, arg0, 1);
}

/* Frees a block of the system allocator. */
void release_system_block(s32 arg0) {
    plmemRelease(sysmemmgr, arg0);
}

/* Stores the setting that fixes the analog mode (calls tarPADFixedAnalogSelectSwitch). */
void forward_analog_select_switch(void) {
    tarPADFixedAnalogSelectSwitch();
}

/* Signals a semaphore from an interrupt callback. */
void signal_semaphore_from_interrupt(void) {
    iSignalSema();
}

/* Counts a delay down and sets a flag when it reaches zero. */
void tick_sync_counter(void) {
    if (D_0024AC1C == 0) {
        D_00281E10[0] = 1;
        return;
    }
    D_0024AC1C -= 1;
}

/* Opens an archive member by name in one of two archives and returns its handle, or 0 when it is not found. */
s32 open_archive_member_by_name(s32 arg0, s32 arg1) {
    s32 fid;
    void *part;

    if (arg1 == 0) {
        part = D_0023BAFC;
    } else {
        part = D_0023BB00;
    }
    fid = find_archive_member_index_by_name(part, arg0);
    if (fid == -1) {
        return 0;
    }
    return ADXF_OpenAfs(*(s32 *)((u8 *)part + 0x20), fid);
}

/* Clears the session settings and the heap checkpoints (File 2's version). */
void func_001AE540(void) {
    memset(D_00306590, 0, 0x100);
    clear_heap_checkpoints();
}

/* Releases the room's models, motions and cached resources, including overlay 2's groups when it is loaded. */
void release_room_resources(void) {
    if (is_overlay_loaded(2, 0) != 0) {
        func_5BF7B0(2, -1);
        group_table_free_all();
    }
    func_001CFC50();
    release_cached_models();
    release_all_motion_resources();
    release_all_motion_cache_tokens();
    if (is_overlay_loaded(2, 0) != 0) {
        func_5BE900();
    }
    flSndAllStop();
    stop_three_stream_channels();
    func_344AD0();
    func_001CFC50();
    clear_float_overlay_state_and_status();
    func_34ACC0();
    clear_text_queue_and_unregister();
    cancel_profile_fade_clear_fullscreen();
}

/* Sets a session byte after a reset call. */
void func_001AEFE0(s8 arg0) {
    set_frame_wait();
    D_0030659C[0] = arg0;
}

/* Sets the flag bits listed in three byte lists. */
void set_starting_flag_bits(void) {
    set_bits_from_byte_list(D_0021C000, D_003130EC, 0x1F);
    set_bits_from_byte_list(&D_0024AD34, D_00313100, 1);
    set_bits_from_byte_list(D_0021C0B0, D_003130D8, 0x2D);
}

/* Whether pad 0 is a DualShock 2 (analog with pressure: flags 0x73). */
s32 pad0_is_dualshock2(void) {
    if ((D_0023BAB8->type == 1) && (D_0023BAB8->flags == 0x73)) {
        return 1;
    }
    return 0;
}

/* Clears five session values and fills a 0x600-byte table with 0xFF. */
void func_001B2A80(void) {
    *(s16 *)0x490C1E = 0;
    *(s16 *)0x490C20 = 0;
    *(s16 *)0x490C22 = 0;
    memset(D_490C24, 0, 4);
    memset(D_0048A810, 0xFF, 0x600);
}

/* Runs a setup step for each of the three groups 1, 2 and 3. */
void func_001B2B20(void) {
    f2_func_001B2B50(1);
    f2_func_001B2B50(2);
    f2_func_001B2B50(3);
}

/* Frees the image buffer, if there is one. */
void free_image_buffer(void) {
    if (D_0024AD48 != 0) {
        flPS2ReleaseSystemMemory(D_0024AD48);
        D_0024AD48 = 0;
        D_003065BB[0] = 0;
    }
}

/* Stores a value in the second font entry. */
void func_001B5030(s32 arg0) {
    *(s32 *)((u8 *)D_00239F80 + 0xA4) = arg0;
}

/* Tells whether the fade state is 0x63. */
s32 func_001BB080(void) {
    return D_002F8894[0] == 0x63;
}

/* Once, builds the snapshot buffers and records their addresses. */
void build_snapshot_buffers_once(void) {
    if (D_0024ADC0 == 0) {
        D_0024ADC0 = func_001DD9C0(D_00313890[0], D_00313894[0], D_00313898[0]);
        if (D_0024ADC0 != 0) {
            reset_snapshot_buffer_pointers();
        }
    }
}

/* Draws the transition panel texture for cache slot 10. */
void draw_transition_panel_10(void) {
    s32 tex;

    tex = rescache_lookup_current(0xA);
    if (tex != 0) {
        initialize_render_state_if_flag_clear();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        admit_texture_palette_residency(1, &tex);
        flSetRenderState(4, tex);
        publish_combined_render_mode(4, 5);
        emit_textured_sprite_from_desc(D_0021CC40);
    }
}

/* Releases the list screen's assets (calls release_list_channels_and_flush). */
void release_list_screen_assets(void) {
    release_list_channels_and_flush();
}

/* Returns the first message string of entry n of the message table, decoded, or NULL when there is no table. */
s32 *get_message_table_entry_text(s32 arg0) {
    if (D_00306654[0] == 0) {
        return NULL;
    }
    decode_ff_xor_message_string(D_00306654[0] + (arg0 * 0x108) + 4, D_00308E30);
    return D_00308E30;
}

/* Returns the second message string of entry n of the message table, decoded, or NULL when there is no table. */
s32 *get_message_string_second(s32 arg0) {
    if (D_00306654[0] == 0) {
        return NULL;
    }
    decode_ff_xor_message_string(D_00306654[0] + (arg0 * 0x108) + 0x18, D_00308E30);
    return D_00308E30;
}

/* Sets the first word of the menu list entry to 1. */
void func_001C2920(void) {
    D_003160B0[0] = 1;
}

/* Returns the save block address held by a card job. */
s32 get_card_job_save_block(void *arg0) {
    return *(s32 *)((u8 *)arg0 + 0xE8);
}

/* Restores the saved option settings from a block. */
void restore_saved_options_from_block(s32 arg0) {
    memcpy(D_00306390, arg0, 0x10);
    apply_saved_options();
}

/* Copies the 0x1474-byte game state from a block. */
void copy_game_state_from_block(s32 arg0) {
    memcpy(D_00301D60, arg0, 0x1474);
}

/* Verifies a 0x84D0-byte save block; returns -1 when the check fails and 0 when it passes. */
s32 verify_save_block_84d0(void *arg0) {
    return -(func_001C7230(*(s32 *)((u8 *)arg0 + 0xEC), 0x84D0, *(s32 *)((u8 *)arg0 + 0x20)) < 0);
}

/* Verifies a 0x10050-byte save block and, when valid, restores the snapshot buffers from it; returns -1 on
   failure. */
s32 verify_and_restore_snapshot_block(void *arg0) {
    s32 base;

    base = *(s32 *)((u8 *)arg0 + 0xEC);
    if (func_001C7230(base, 0x10050, *(s32 *)((u8 *)arg0 + 0x20)) < 0) {
        return -1;
    }
    load_snapshot_buffers_from_block(base);
    return 0;
}

/* Verifies a 0x3FCC8-byte save block and, when valid, restores the flag sets from it; returns -1 on failure. */
s32 verify_and_restore_flag_block(void *arg0) {
    s32 base;

    base = *(s32 *)((u8 *)arg0 + 0xEC);
    if (func_001C7230(base, 0x3FCC8, *(s32 *)((u8 *)arg0 + 0x20)) < 0) {
        return -1;
    }
    func_001AFF60(base + 0x108);
    return 0;
}

/* Returns the session's error or status code, offset by 0x64 when the second code is set, or 0 when neither is
   set. */
s32 get_session_status_code(void) {
    if (D_00318334[0] != 0 || D_00325930[0] != 0) {
        if (D_00318334[0] != 0) {
            return D_00318334[0] + 0x64;
        }
        return D_00325930[0];
    }
    return 0;
}

/* Shuts the online network library down. */
void shut_down_online_network(void) {
    CnInetNetworkCleanup_online();
}

/* Runs a movie step when the movie mode is 1. */
void run_movie_step_if_mode_one(void) {
    if (D_003065A5[0] == 1) {
        func_34D600(D_003065A5[0]);
    }
}
