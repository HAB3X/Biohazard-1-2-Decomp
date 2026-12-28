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

/* Turns on or off the lock on the controller's ANALOG button (Sony's pad library, tarPADFixedAnalogSelectSwitch):
   while it is on, pressing ANALOG cannot switch the stick off. Runs when the first controller is checked ready
   (check_first_pad_ready).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void forward_analog_select_switch(s32 on) {
    tarPADFixedAnalogSelectSwitch(on);
}

/* Signals a semaphore (a counter that lets a waiting job go on) from an interrupt callback (a short job the console
   runs the moment a piece of hardware calls for it, in between the game's other work).
   The sound code's requests to the sound chip's processor call it (SdrSendReq, cb_sifRpc).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void signal_semaphore_from_interrupt(s32 sema) {
    iSignalSema(sema);
}

/* Asks for the next finished picture to be shown on the TV (sets the switch D_00281E10), or, while the delay
   D_0024AC1C runs, counts that down by one instead. The delay counts calls: the drawing code sets it to 2, so two
   swaps are skipped. Runs at each picture swap (flmwFlip) and from the sound code's v-blank job (service_adx_vblank,
   once every TV picture, 60 a second).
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

/* Opens a file inside one of two archives (the disc's big files of game data) by name and returns its handle (the
   number that names the open file), or 0 when it is not found. arg1 picks the archive: 0 ROMDATA.AFS, else the
   scenario's room archive. The archive's own file handle is kept 32 bytes (0x20) into its record.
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

/* Clears the options and session state (256 bytes, 0x100, from gOptions) and the memory marks (the saved places the
   game frees memory back to).
   Runs when the game's memory is set up and when a new game starts.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void reset_session_state(void) {
#ifdef VERSION_F2_PAL
    memset(&gOptions, 0, 0x108);
#else
    memset(&gOptions, 0, 0x100);
#endif
    clear_heap_checkpoints();
}

/* Releases the room's models, motions and cached resources, including overlay 2's groups when it is loaded (an
   overlay is a part of the game's program loaded only when needed; overlay 2 is a GAME.BIN part not identified yet).
   Steps: overlay 2's groups and the enemies' motions (func_5BF7B0, a GAME.BIN function not identified yet), the
   textures, models and motions, overlay 2's last clean-up (func_5BE900, not identified yet), then every sound and
   the three music streams, a SUBMAIN function not identified yet (func_344AD0), the fades, the shared picture memory
   and the text on screen.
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
        func_5BE900();      /* overlay 2's clean-up (not identified yet) */
    }
    /* Stop every sound and the three music streams, then clear the fades, the film and the text on screen. */
    flSndAllStop();
    stop_three_stream_channels();
    func_344AD0();          /* not identified yet */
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

/* Turns on the save switches a new game starts with: three lists of switch numbers (D_0021C000, D_0024AD34,
   D_0021C0B0) into three switch rows (D_003130EC, D_00313100, D_003130D8), 31 (0x1F), 1 and 45 (0x2D) switches
   long. What each switch unlocks is not known yet.
   Runs when a new game starts (start_new_game_state).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void set_starting_flag_bits(void) {
    set_bits_from_byte_list(D_0021C000, D_003130EC, 0x1F);
    set_bits_from_byte_list(&D_0024AD34, D_00313100, 1);
    set_bits_from_byte_list(D_0021C0B0, D_003130D8, 0x2D);
}

/* Answers 1 when the first controller is a DualShock 2: the port is in use as a controller (type 1) and reports the
   analog kind 0x73 (sticks on, buttons that sense how hard they are pressed); else 0.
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

/* Forgets the area each enemy group's kinds were collected for and the first two models (the 4 bytes at D_490C24),
   and fills gRoomEnemyKinds with 0xFF (none) so the next room collects them again.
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

#pragma push
#ifdef VERSION_F2_PAL
#define TYPE_WANTED gWorldState.type[g]
#define AREA_HERE gWorldState.area[group][gOptions.room]
#else
#define TYPE_WANTED (*type)
#define AREA_HERE (*area)
#endif
/* match: built at optimisation level 4; the normal level gives a different program. */
#pragma optimization_level 4
/* Collects the enemy kinds and models one enemy group (1 to 3) of the room's enemy sets has now, so the room loads
   what its enemies need. The lists before are kept in prevKinds and prevModels, and D_0024AF3C (one switch a group)
   notes that the group's area changed. Called three times, once per enemy group, by func_001B2B20 (File 2's
   RoomEnemies_CollectKinds).
   Name: worked out from what it does.

   Code note: the local cur, the order of the loop's first values, the area table read both by its own name
   (D_00490810) and through gWorldState, and Enemy_IsTypeAllowed answering s8 are all as the original needs them.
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
#ifndef VERSION_F2_PAL
    u16 *area;
#endif
    u16 cur;
#ifndef VERSION_F2_PAL
    u16 *type;
#endif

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
#ifdef VERSION_F2_PAL
    for (e = gEnemySets, i = 0; i < gGame.enemySetCount; i++, e++) {
#else
    for (e = gEnemySets, i = 0, type = &gWorldState.type[g]; i < gGame.enemySetCount; i++, e++) {
#endif
        if (Enemy_IsTypeAllowed(e->type) == 0 || e->type != TYPE_WANTED) {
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
#ifndef VERSION_F2_PAL
            area = &gWorldState.area[group][gOptions.room];
#endif
            found = 0;
            for (j = 0; j < nm; j++) {
                if (gRoomEnemyKinds.models[g][j] == gWorldState.model[g][AREA_HERE]) {
                    found = 1;
                }
            }
            if (found == 0) {
                gRoomEnemyKinds.models[g][nm++] = gWorldState.model[g][AREA_HERE];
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

/* Frees the second font's memory (D_0024AD48, its memory handle), if there is one, and marks the font not loaded
   (gOptions.fontLoaded = 0), so the next screen loads its own. The name's "image buffer" is that font memory.
   Called when the game start screens open and when a font is loaded into its own block.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void free_image_buffer(void) {
#ifdef VERSION_F2_PAL
    if (gOptions.fontBlock != 0) {
        flPS2ReleaseSystemMemory(gOptions.fontBlock);
#else
    if (D_0024AD48 != 0) {
        flPS2ReleaseSystemMemory(D_0024AD48);
#endif
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        flCompact();
#endif
#ifndef VERSION_F2_PAL
        D_0024AD48 = 0;
        gOptions.fontLoaded = 0;
#endif
    }
#ifdef VERSION_F2_PAL
    gOptions.fontBlock = 0;
    gOptions.unkF4 = 0;
#endif
}

/* Turns the shadow of the current draw list's text off (nonzero) or on.
   Called by the records screen and other text pages each frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void set_text_no_shadow(s32 noShadow) {
    gTextDrawList->noShadow = noShadow;
}

/* Answers 1 when the full-screen fade that steps by a level number (LevelFade in fade.c) has reached its last step,
   99 (0x63), else 0.
   Nothing in the C or the asm calls it by name.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_001BB080(void) {
    return D_002F8894[0] == 0x63;
}

/* Checks the update patch with DNAS once (step_dnas_data_check; the update patch is game code the server can send to
   fix the game). The answer is kept in D_0024ADC0, so later calls do nothing. Once the check has answered, it points
   the current update patch, its work copy and its record back at the game's own areas (reset_update_patch_pointers).
   The name's "build ... buffers" does not fit what the code does. Runs during start-up (Boot_SequenceStep).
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

/* Draws the transition panel picture (the start-up cache's picture 10), when it is loaded, at its place on screen
   (the rectangle D_0021CC40). The drawing switches it sets first: blend family 0, see-through test 5 against 0,
   smooth (bilinear) texture filtering, no depth writes, and blend mode 4, 5.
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

/* Releases the list screen's pictures and sounds (it only calls release_list_channels_and_flush). No code we have
   calls it by name yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void release_list_screen_assets(void) {
    release_list_channels_and_flush();
}
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
#define MESSAGE_SIZE 0x100
#define MESSAGE_SECOND 0x2E
#else
#define MESSAGE_SIZE 0x108
#define MESSAGE_SECOND 0x18
#endif

/* Returns the first message string of entry n of the message table, decoded, or NULL when there is no table.
   Called when an item's text, a file's title or the select screen's texts are shown.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char *get_message_table_entry_text(s32 arg0) {
    if (gMessageTable[0] == 0) {
        return NULL;
    }
    decode_ff_xor_message_string(gMessageTable[0] + (arg0 * MESSAGE_SIZE) + 4, gMessageText);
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
    decode_ff_xor_message_string(gMessageTable[0] + (arg0 * MESSAGE_SIZE) + MESSAGE_SECOND, gMessageText);
    return gMessageText;
}

/* Sets the first 4-byte number of the timed text work (D_003160B0, the lines of speech under a movie, which
   start_timed_text fills) to 1. Called every frame while a movie's subtitles run (MovieSubtitles_RunFrame). What that
   first number does is not known yet.
   Games: File 2 only.
   Versions: Japanese. */
void func_001C2920(void) {
    D_003160B0[0] = 1;
}

/* Returns the address of the save screen work's first buffer (256 KB, 0x40000 bytes; SaveScreenWork.buf1 in
   save_screens.c).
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
#ifdef VERSION_F2_PAL
    load_overlay(gOptions.language + 9);   /* the language's overlay */
#endif
}

/* Copies the system save (gSystemSave: the records and unlocks, 5,236 bytes, 0x1474) from a block of a save just
   read. The name's "game state" is that system save. Called when part 0 of a memory card save is loaded
   (verify_and_restore_save_sections).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void copy_game_state_from_block(s32 arg0) {
    memcpy(gSystemSave, arg0, 0x1474);
}

/* Verifies part 1 of the save (34,000 bytes, 0x84D0: the suspended game and the summary) in the save screen work's
   second buffer (SaveScreenWork.buf2 and its mode);
   returns -1 when the check fails and 0 when it passes.
   Called when the player loads or saves a game on the memory card.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 SaveData_VerifyScenarioPart(void *work) {
    return -(Profile_DecodeInPlace(*(s32 *)((u8 *)work + 0xEC), 0x84D0, *(s32 *)((u8 *)work + 0x20)) < 0);
}

/* Verifies part 2 of the save (65,616 bytes, 0x10050: the update patch) and, when valid, restores the update patch
   from it; returns -1 on failure.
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

/* Verifies a save block of 261,320 bytes (0x3FCC8) and, when valid, restores the save switches (the flag sets) from
   it, which start 264 bytes (0x108) into the block; returns -1 on failure.
   Called when the save's flags are loaded (SaveScreen_LoadFlags).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 verify_and_restore_flag_block(void *work) {
    s32 base;
#ifdef VERSION_F2_PAL
    s32 records;
#endif

    base = *(s32 *)((u8 *)work + 0xEC);
#ifdef VERSION_F2_PAL
    /* the records start at 0x4A: they are copied to an aligned place and back */
    if (Profile_DecodeInPlace(base, 0x248A, *(s32 *)((u8 *)work + 0x20)) < 0) {
        return -1;
    }
    records = *(s32 *)((u8 *)work + 0xE8);
    memcpy((s32 *)records, base + 0x4A, 0x2440);
    merge_save_flags_into_game_state(records);
    memcpy((s32 *)(base + 0x4A), records, 0x2440);
#else
    if (Profile_DecodeInPlace(base, 0x3FCC8, *(s32 *)((u8 *)work + 0x20)) < 0) {
        return -1;
    }
    merge_save_flags_into_game_state(base + 0x108);
#endif
    return 0;
}

/* Returns the online session's code: D_00318334 plus 100 (0x64) when that is set, else D_00325930, else 0 when
   neither is set. Which of the two is the error and which the status is not known yet.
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

/* Shuts the online network library down (CngExitSession_online: Cng is the in-game network library; it only calls
   CnInetNetworkCleanup_online).
   Runs when an online game session ends (CngExitSession, CngNetAQSessionExit_online).
   Name: from Monster Hunter 1's symbols.
   Games: File 2 only.
   Versions: Japanese. */
void CngExitSession_online(void) {
    CnInetNetworkCleanup_online();
}

/* Runs the movie player's frame step (update_movie) when the switch gOptions.unk15 is 1 (the switch that says the
   movie player is in use). Reached from File 2's asm (no C caller yet), once a frame while a movie may play.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void run_movie_step_if_mode_one(void) {
    if (gOptions.unk15 == 1) {
        update_movie(gOptions.unk15);
    }
}
