/* FILE 2 ONLY | engine > not sorted yet > own1_f2.c */
/* File 2's own functions of the engine section (no File 1 twin). The symbol list marks the names that are
   guesses; a function whose role is unknown keeps its address name.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/render_state.h"
#include "drawlist.h"
#include "options.h"
#include "pad.h"
#include "kernel.h"
#include "engine_decls.h"
#include "engine_files_and_disc_decls.h"
#include "engine_models_and_animation_decls.h"
#include "engine_movies_decls.h"
#include "engine_text_decls.h"
#include "online_connection_decls.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "engine_not_sorted_yet_f2_decls.h"
#include "enemy.h"
#include "enemy_hit.h"
s32 flReloadTexture(s32, s32 *);

s32 ADXF_OpenAfs(s32, s32);
extern s32 D_0021C000[];
extern void *gRoomPartition;
extern void *gRoomArchive;
extern s32 gSystemSave[];
extern s32 gSavedOptions[];
extern s32 gMessageTable[];
extern char gMessageText[];
extern s32 gCurrentUpdatePatch[];
extern s32 gCurrentUpdatePatchWork[];
extern s32 gCurrentUpdatePatchInfo[];
extern s32 D_003160B0[];
extern s32 flFMS[];
s32 fmsAllocMemory(s32 *, s32, s32);
s32 find_archive_member_index_by_name(void *, s32);
s32 Sprite2D_DrawTexRectScreen();
s32 set_bits_from_byte_list(s32 *, s32 *, s32);
s32 decode_ff_xor_message_string(s32, char *);
s32 load_update_patches_from_block(s32);
s32 step_dnas_data_check(s32, s32, s32);
void update_movie();
s32 memcpy(s32 *, s32, s32);
void *memset(void *, int, u32);
s32 tarPADFixedAnalogSelectSwitch(s32);

/* Allocates memory of the given size from the file memory system.
   Runs at start-up, when the game's work memory is set up (system_work_init).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 2 only.
   Versions: Japanese. */
void flAllocMemoryS(s32 arg0) {
    fmsAllocMemory(flFMS, arg0, 1);
}

/* Stores the setting that fixes the analog mode (calls tarPADFixedAnalogSelectSwitch).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void forward_analog_select_switch(s32 on) {
    tarPADFixedAnalogSelectSwitch(on);
}

/* Signals a semaphore from an interrupt callback.
   The sound code's requests to the sound chip's processor call it (SdrSendReq, cb_sifRpc); a semaphore is a counter
   that lets a waiting job go on.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void signal_semaphore_from_interrupt(s32 sema) {
    iSignalSema(sema);
}

/* Asks for the display swap (D_00281E10), or, while the delay D_0024AC1C runs, counts that down instead.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void tick_sync_counter(void) {
    if (D_0024AC1C == 0) {
        D_00281E10[0] = 1;
        return;
    }
    D_0024AC1C -= 1;
}

/* Opens an archive member by name in one of two archives and returns its handle, or 0 when it is not found.
   The COLLECTION calls it to load a picture or model (Collection_PumpFileRequest).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 open_archive_member_by_name(s32 arg0, s32 arg1) {
    s32 fid;
    void *part;

    /* arg1 0: ROMDATA.AFS (the default archive); else the scenario's room archive. */
    if (arg1 == 0) {
        part = gRoomPartition;
    } else {
        part = gRoomArchive;
    }
    fid = find_archive_member_index_by_name(part, arg0);
    if (fid == -1) {
        return 0;
    }
    return ADXF_OpenAfs(*(s32 *)((u8 *)part + 0x20), fid);
}

/* Clears the options and session state (0x100 bytes from gOptions) and the heap checkpoints.
   Runs when the game's memory is set up and when a new game starts.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void reset_session_state(void) {
    memset(&gOptions, 0, 0x100);
    clear_heap_checkpoints();
}

/* Releases the room's models, motions and cached resources, including overlay 2's groups when it is loaded.
   Runs when the player leaves a game (GamePhase_LeaveGame).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void release_room_resources(void) {
    /* With overlay 2 loaded, let go of its groups and the enemies' motions first. */
    if (is_overlay_loaded(2, 0) != 0) {
        func_5BF7B0(2, -1);
        release_all_enemy_motion_slots();
    }
    /* Free the textures, models and motions. */
    TexCache_FreeAll();
    release_cached_models();
    release_all_motion_resources();
    release_all_motion_cache_tokens();
    if (is_overlay_loaded(2, 0) != 0) {
        func_5BE900();
    }
    /* Stop every sound and the three music streams, then clear the fades, the film and the text on screen. */
    flSndAllStop();
    stop_three_stream_channels();
    func_344AD0();
    TexCache_FreeAll();
    LevelFade_Stop();
    Movie_FreeGsMemory();
    clear_text_queue_and_unregister();
    Fade_ResetAll();
}

/* Sets the game's frame rate and keeps it in the options (gOptions.halfRate): 0 is 60 frames a second, 1 is 30.
   Start-up sets 1, so the game runs at 30; only the COLLECTION menu sets 0 while it is open. The TV shows 60 pictures
   a second (a v-blank each); the picture on screen swaps only after more v-blanks than this number have gone by
   (flPS2VSyncCallback), so 1 shows each frame for two of them. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Options_SetFrameWait(s32 frames) {
    set_frame_wait(frames);
    gOptions.halfRate = frames;
}

/* Sets the flag bits listed in three byte lists.
   Runs when a new game starts (start_new_game_state).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void set_starting_flag_bits(void) {
    set_bits_from_byte_list(D_0021C000, D_003130EC, 0x1F);
    set_bits_from_byte_list(&D_0024AD34, D_00313100, 1);
    set_bits_from_byte_list(D_0021C0B0, D_003130D8, 0x2D);
}

/* pad0_is_dualshock2: controller 0 is dualshock 2.
   Whether pad 0 is a DualShock 2 (analog with pressure: flags 0x73).
   Called at start-up and before the map opens, and when a new game sets its flags.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 pad0_is_dualshock2(void) {
    if ((gPadInputPorts->type == 1) && (gPadInputPorts->flags == 0x73)) {
        return 1;
    }
    return 0;
}

/* Forgets the area each enemy group's kinds were collected for and the first two models, and fills gRoomEnemyKinds
   with 0xFF.
   Nothing in the C or the asm calls it by name.
   Games: File 2 only.
   Versions: Japanese. */
void func_001B2A80(void) {
    gWorldState.prevArea[0] = 0;
    gWorldState.prevArea[1] = 0;
    gWorldState.prevArea[2] = 0;
    memset(D_490C24, 0, 4);
    memset(&gRoomEnemyKinds, 0xFF, 0x600);
}

/* The enemy kinds (and their models) group `group` (1 to 3) of the room's enemy sets has now: File 2's
   RoomEnemies_CollectKinds runs this for each group. The lists before are kept in prevKinds and prevModels, and
   D_0024AF3C says the group's area changed.
   match: (1) the room's area goes through the local `cur` before the test (File 1's RoomEnemies_CollectKinds has the
   same local): the compiler then makes the previous-area address before the area row's, and masks group in $a0;
   written inside the test, the row comes first and group is copied to $a1. (2) The enemy loop's first part sets e,
   then i, then the pointer to the group's type: the pointer is the last value made before the loop and is the one
   kept on the stack. (3) The area table is reached two ways, as the original does: by its own name D_00490810 for
   this room's area at the top and the end, and through gWorldState for the sets' rooms in the loop. (4) The area
   of this room through a pointer in the model search. (5) Enemy_IsTypeAllowed returns s8.
   File 2 only. */
#pragma push
/* match: level 4 (level 3 keeps group's row address out of a saved register: 46 words differ) */
#pragma optimization_level 4
/* Collects the enemy kinds and models one enemy group of the room's enemy sets has now.
   Called three times, once per enemy group, by func_001B2B20.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void f2_func_001B2B50(u8 group) {
    u8 g = group - 1;
    s32 nk;
    s32 nm;
    EnemySet *e;
    s32 i;
    s32 j;
    s32 found;
    u16 *area;
    u16 cur;
    u16 *type;

    /* Note when the room's area for this group changed since last time. */
    cur = D_00490810[group][gOptions.room];
    if (cur != gWorldState.prevArea[group - 1]) {
        D_0024AF3C[g] = 1;
    }
    /* Keep the old lists (32 places each) and empty the new ones (-1 is an empty place). */
    for (i = 0; i < 32; i++) {
        gRoomEnemyKinds.prevKinds[g][i] = gRoomEnemyKinds.kinds[g][i];
        gRoomEnemyKinds.prevModels[g][i] = gRoomEnemyKinds.models[g][i];
        gRoomEnemyKinds.kinds[g][i] = -1;
        gRoomEnemyKinds.models[g][i] = -1;
    }
    /* Go through every enemy set; skip one that is not allowed, of another type, in another area, in another room
       (unless it is always there) or whose flag is not set. */
    nk = 0;
    nm = 0;
    for (e = gEnemySets, i = 0, type = &gWorldState.type[g]; i < gGame.enemySetCount; i++, e++) {
        if (Enemy_IsTypeAllowed(e->type) == 0 || e->type != *type) {
            continue;
        }
        if (gWorldState.area[group][e->room] != gWorldState.area[group][gOptions.room]) {
            continue;
        }
        if (e->always == 0 && e->room != gOptions.room) {
            continue;
        }
        if (!(gWorldState.setFlags[(u32)e->flag >> 5] & (1 << (e->flag & 0x1F)))) {
            continue;
        }
        /* Add the set's kind to the list unless it is in it already. */
        if (nk == 0) {
            gRoomEnemyKinds.kinds[g][nk++] = e->variant;
        } else {
            found = 0;
            for (j = 0; j < nk; j++) {
                if (gRoomEnemyKinds.kinds[g][j] == e->variant) {
                    found = 1;
                }
            }
            if (found == 0) {
                gRoomEnemyKinds.kinds[g][nk++] = e->variant;
            }
        }
        /* Add the area's model to the list unless it is in it already. */
        if (nm == 0) {
            gRoomEnemyKinds.models[g][nm++] = gWorldState.model[g][gWorldState.area[group][gOptions.room]];
        } else {
            area = &gWorldState.area[group][gOptions.room];
            found = 0;
            for (j = 0; j < nm; j++) {
                if (gRoomEnemyKinds.models[g][j] == gWorldState.model[g][*area]) {
                    found = 1;
                }
            }
            if (found == 0) {
                gRoomEnemyKinds.models[g][nm++] = gWorldState.model[g][*area];
            }
        }
    }
    /* Remember this area for next time. */
    gWorldState.prevArea[group - 1] = D_00490810[group][gOptions.room];
}
#pragma pop

/* File 2's RoomEnemies_CollectKinds: the enemy kinds and models the room's enemy sets use, for each of the three
   enemy groups. f2_func_001B2B50 does one group.
   Nothing in the C or the asm calls it by name.
   Games: File 2 only.
   Versions: Japanese. */
void func_001B2B20(void) {
    f2_func_001B2B50(1);
    f2_func_001B2B50(2);
    f2_func_001B2B50(3);
}

/* Frees the image buffer, if there is one.
   Called when the game start screens open and when a font is loaded into its own block.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void free_image_buffer(void) {
    if (D_0024AD48 != 0) {
        flPS2ReleaseSystemMemory(D_0024AD48);
        D_0024AD48 = 0;
        gOptions.fontLoaded = 0;
    }
}

/* Turns the shadow of the current draw list's text off (nonzero) or on.
   Called by the records screen and other text pages each frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void set_text_no_shadow(s32 noShadow) {
    gTextDrawList->noShadow = noShadow;
}

/* Whether the full-screen fade with a float level (LevelFade in fade.c) has reached its end (0x63).
   Nothing in the C or the asm calls it by name.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_001BB080(void) {
    return D_002F8894[0] == 0x63;
}

/* Once, builds the snapshot buffers and records their addresses.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void build_update_patch_buffers_once(void) {
    if (D_0024ADC0 == 0) {
        D_0024ADC0 = step_dnas_data_check(gCurrentUpdatePatch[0], gCurrentUpdatePatchWork[0],
                                          gCurrentUpdatePatchInfo[0]);
        if (D_0024ADC0 != 0) {
            reset_update_patch_pointers();
        }
    }
}

/* Draws the transition panel texture for cache slot 10.
   Called every frame of the start-up warning, the shop as it closes, and other screen pieces.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_transition_panel_10(void) {
    s32 tex;

    /* Only when that picture is loaded: set the drawing switches and draw it at its place (D_0021CC40). */
    tex = rescache_lookup_current(0xA);
    if (tex != 0) {
        begin_render_pass_once();
        flSetRenderState(RS_BLEND_OP, 0);
        flSetRenderState(RS_ALPHA_TEST, 5);
        flSetRenderState(RS_ALPHA_REF, 0);
        flSetRenderState(RS_TEX_FILTER, 0);
        flSetRenderState(RS_ZWRITE, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(RS_TEXTURE, tex);
        set_blend_mode(4, 5);
        Sprite2D_DrawTexRectScreen(D_0021CC40);
    }
}

/* Releases the list screen's assets (calls release_list_channels_and_flush).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void release_list_screen_assets(void) {
    release_list_channels_and_flush();
}

/* Returns the first message string of entry n of the message table, decoded, or NULL when there is no table.
   Called when an item's text, a file's title or the select screen's texts are shown.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char *get_message_table_entry_text(s32 arg0) {
    if (gMessageTable[0] == 0) {
        return NULL;
    }
    decode_ff_xor_message_string(gMessageTable[0] + (arg0 * 0x108) + 4, gMessageText);
    return gMessageText;
}

/* Returns the second message string of entry n of the message table, decoded, or NULL when there is no table.
   Called when a file's description is shown.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char *get_message_string_second(s32 arg0) {
    if (gMessageTable[0] == 0) {
        return NULL;
    }
    decode_ff_xor_message_string(gMessageTable[0] + (arg0 * 0x108) + 0x18, gMessageText);
    return gMessageText;
}

/* Sets the first word of the menu list entry to 1.
   Called every frame while a movie's subtitles run (MovieSubtitles_RunFrame).
   Games: File 2 only.
   Versions: Japanese. */
void func_001C2920(void) {
    D_003160B0[0] = 1;
}

/* Returns the address of the save screen work's first 0x40000-byte buffer (SaveScreenWork.buf1 in save_screens.c).
   Called when the player saves over a memory card save (SaveScreen_Overwrite).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 get_card_job_save_block(void *work) {
    return *(s32 *)((u8 *)work + 0xE8);
}

/* Restores the saved option settings from a block.
   Called when a save is loaded (verify_and_restore_save_sections).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void restore_saved_options_from_block(s32 arg0) {
    memcpy(gSavedOptions, arg0, 0x10);
    apply_saved_options();
}

/* Copies the 0x1474-byte game state from a block.
   Called when a save is loaded (verify_and_restore_save_sections).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void copy_game_state_from_block(s32 arg0) {
    memcpy(gSystemSave, arg0, 0x1474);
}

/* Verifies the 0x84D0-byte save in the save screen work's second buffer (SaveScreenWork.buf2 and its mode);
   returns -1 when the check fails and 0 when it passes.
   Called when the player loads or saves a game on the memory card.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 verify_save_block_84d0(void *work) {
    return -(Profile_DecodeInPlace(*(s32 *)((u8 *)work + 0xEC), 0x84D0, *(s32 *)((u8 *)work + 0x20)) < 0);
}

/* Verifies a 0x10050-byte save block and, when valid, restores the snapshot buffers from it; returns -1 on
   failure.
   Called when the memory card is checked or a save loads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 verify_and_restore_update_patch_block(void *work) {
    s32 base;

    base = *(s32 *)((u8 *)work + 0xEC);
    if (Profile_DecodeInPlace(base, 0x10050, *(s32 *)((u8 *)work + 0x20)) < 0) {
        return -1;
    }
    load_update_patches_from_block(base);
    return 0;
}

/* Verifies a 0x3FCC8-byte save block and, when valid, restores the flag sets from it; returns -1 on failure.
   Called when the save's flags are loaded (SaveScreen_LoadFlags).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 verify_and_restore_flag_block(void *work) {
    s32 base;

    base = *(s32 *)((u8 *)work + 0xEC);
    if (Profile_DecodeInPlace(base, 0x3FCC8, *(s32 *)((u8 *)work + 0x20)) < 0) {
        return -1;
    }
    merge_save_flags_into_game_state(base + 0x108);
    return 0;
}

/* Returns the session's error or status code, offset by 0x64 when the second code is set, or 0 when neither is
   set.
   Called when the result of an online game is reported (BattleResult_RecordF2).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 get_session_status_code(void) {
    if (D_00318334[0] != 0 || D_00325930[0] != 0) {
        if (D_00318334[0] != 0) {
            return D_00318334[0] + 0x64;
        }
        return D_00325930[0];
    }
    return 0;
}

/* CngExitSession_online: in-game network library, exit session online.
   Shuts the online network library down.
   Runs when an online game session ends (CngExitSession, CngNetAQSessionExit_online).
   Name: from Monster Hunter 1's symbols.
   Games: File 2 only.
   Versions: Japanese. */
void CngExitSession_online(void) {
    CnInetNetworkCleanup_online();
}

/* Runs a movie step when the movie mode is 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void run_movie_step_if_mode_one(void) {
    if (gOptions.unk15 == 1) {
        update_movie(gOptions.unk15);
    }
}
