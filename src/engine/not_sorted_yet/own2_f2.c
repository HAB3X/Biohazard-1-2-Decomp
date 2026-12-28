/* FILE 2 ONLY | engine > not sorted yet > own2_f2.c */
/* File 2's own engine functions that have no File 1 twin, gathered here until each finds its place. Most are about the
   memory card save, the online update patch and sounds.
     - The save on the memory card has three parts. Part 0 (0x2030 bytes) holds the options and the system save
       (what the player has unlocked and their records). Part 1 (0x84D0 bytes) holds a suspended game and a
       0x140-byte extra block with the save's summary text. Part 2 (0x10050 bytes) holds the update patch. Each part
       is scrambled and given a check number when written ("encoded"), and checked and unscrambled when read
       ("decoded"), so a damaged save is caught.
     - The update patch is a block of game code the server can send to fix the game. DNAS (Sony's online disc check)
       checks it before the game uses it.
     - A bit array is a row of on/off switches, 32 to each 4-byte word. The system save keeps what is unlocked in them.
   Names the symbol list marks as guesses are our best reading of the code.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "world_state.h"
#include "vu0.h"
#include "model.h"
#include "options.h"
#include "collection_f2.h"
#include "crow_actions.h"
#include "gamedecl.h"
#include "engine_files_and_disc_decls.h"
#include "engine_sound_decls.h"
#include "engine_text_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "shared_decls.h"
#include "engine_starting_up_decls.h"
#include "sce.h"
#include "tentacle_tip.h"
#include "engine_not_sorted_yet_f2_decls.h"


extern s32 *gCurrentUpdatePatch[];
extern s32 *gCurrentUpdatePatchWork[];
extern s32 *gCurrentUpdatePatchInfo[];
extern s32 gUpdatePatch[];
extern s32 gUpdatePatchInfo[];

/* Frees every loaded set of character motions (the stored animations): the characters' own, the extra and paired
   stores, and the event scenes' motions. Runs when a room's or scenario's models and motions are let go (File 2's
   release_room_resources, release_models_and_motion_caches, clr_shell_work).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void release_all_motion_resources(void) {
    CharMotions_ReleaseAll();
    release_extra_motion_stores();
    release_motion_store_pairs();
    release_scene_motion_resources();
}

/* Makes the game use its own three areas again for the current update patch, its work copy and its record. Runs at
   start-up once the patch check has answered (build_update_patch_buffers_once) and on the data screen
   (step_data_screen).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void reset_update_patch_pointers(void) {
    gCurrentUpdatePatch[0] = gUpdatePatch;
    gCurrentUpdatePatchWork[0] = gUpdatePatchWork;
    gCurrentUpdatePatchInfo[0] = gUpdatePatchInfo;
}

/* Checks part 0 of a save just read from the memory card and, when it is sound, puts its options and its system save
   back into the game. In: the card screen's work (+0xEC: the read data, +0x20: the encoding mode). Returns 0 when done,
   -1 when the check fails (the save is damaged). Runs when the memory card is checked for a save to load
   (SaveScreen_CheckMemoryCard). The name says sections, but it checks only part 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 verify_and_restore_save_sections(void *arg0) {
    s32 base;

    base = *(s32 *)((u8 *)arg0 + 0xEC);
    /* Unscramble part 0 and check it; a damaged save stops here. */
    if (Profile_DecodeInPlace(base, 0x2030, *(s32 *)((u8 *)arg0 + 0x20)) < 0) {
        return -1;
    }
    /* Put back the options (at +0x10) and the system save (at +0x30). */
    restore_saved_options_from_block(base + 0x10);
    copy_game_state_from_block(base + 0x30);
    return 0;
}

/* Turns on switch n of a bit array.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static void set_bit_in_array(u32 *bits, s32 n) {
    bits[n >> 5] |= 1 << (n & 0x1F);
}

/* Returns text n of the save screens in the language the options choose. The save screens' messages, lists and
   summary panel ask it each frame they are drawn.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char **get_save_screen_text(s32 n) {
    return D_0021EC60[gOptionsLanguage[0]][n];
}
#ifdef VERSION_F2_PAL
#define TEXT_LIST_LEFT 0x3C
#define TEXT_LIST_TOP 0x28
#define TEXT_LIST_LINE 0x12
#else
#define TEXT_LIST_LEFT 0x1E
#define TEXT_LIST_TOP 0xB4
#define TEXT_LIST_LINE 0x14
#endif

/* Draws the notice the game shows at start-up when no DualShock 2 is in the first controller port: the lines of the
   list D_0021F0A0, one under the other (20 pixels apart, from x 30, y 180), until the list ends.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_text_list_fixed_lines(void) {
    char **p;
    s32 y;

    /* Letters 20 pixels high, white, no shadow. */
    set_font_square_size(TEXT_LIST_LINE);
    set_active_font_packed_rgba(0x80808080);
    set_text_no_shadow(1);
    p = D_0021F0A0;
    y = TEXT_LIST_TOP;
    /* One line of text per entry; the list ends with an empty entry. */
    while (*p != NULL) {
        set_active_font_cursor_xy(TEXT_LIST_LEFT, y);
        draw_text_at_cursor(*p);
        p++;
        y += TEXT_LIST_LINE;
    }
    /* Shadows back on for the next text drawn. */
    set_text_no_shadow(0);
}
#ifdef VERSION_F2_PAL
#define SAVE_FLAGS_1 0x235C
#define SAVE_FLAGS_2 0x237C
#else
#define SAVE_FLAGS_1 0x4094
#define SAVE_FLAGS_2 0x40F4
#endif

extern s32 flSystemRenderOperation;
void merge_save_flags_into_game_state(s32 p);
void load_overlay_4_or_6(s32 a);

/* Sends the drawing's blend setting (how a picture mixes with what is behind it, the ALPHA setting) number 2 to the
   graphics chip. Runs every frame from draw_screen_effects_f2, before it draws the screen's covers; which mix
   setting 2 gives is not known yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void set_alpha_render_state_two(void) {
    flPS2SendRenderState_ALPHA(flSystemRenderOperation, 2);
}

/* Adds what a save just read has unlocked to the game's system save. In: the card screen's work (+0xEC: the read data;
   its unlocks start 264 bytes, 0x108, in). Runs when a save's unlocks are loaded (SaveScreen_LoadFlags).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void restore_flag_sets_from_save(s32 base) {
    merge_save_flags_into_game_state(*(s32 *)(base + 0xEC) + 0x108);
}

/* Empties the extra save block (the 320 bytes, 0x140, with the save's summary text). Two GAME.BIN functions not
   identified yet call it (at 0x005CEB70 and 0x006CA2D0).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void clear_extra_save_block(void) {
    memset(gExtraSaveBlock, 0, 0x140);
}

/* Starts the online game itself once every player is ready: sets how full the send queue may get before the connection
   counts as stuck (to the byte count D_00249564), clears the switch D_00325921 (not identified yet) and moves the
   session to its running state (5; the online library's name for it is MCSLS_ST_GAME, "in a game"). It is the step
   of state 4 in the online session's table of state steps (_jump_tbl), which mcsls_move runs each frame.
   Games: File 2 only.
   Versions: Japanese. */
void func_001CCAF0(void) {
    D_0024AE18 = D_00249564;
    D_00325921[0] = 0;
    mcsls_set_status(5);
}

/* Gets ready to check the update patch again: clears step_dnas_data_check's step, its two counters and its answer, then
   loads the INSDNAS program part (overlay 6) that does the checking. The Collection's data option runs it after loading
   the options from the memory card.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void reset_data_check_state(void) {
    D_0024AEF4 = 0;
    D_0024AEF0 = 0;
    D_0024AEEC = 0;
    D_0024AEE8 = 0;
    load_overlay_4_or_6(1);
}

s32 func_006AF1D0(s8 *step, s8 *count, u8 *data, s32 size, s32 limit);

/* Runs one step of checking the update patch with DNAS (File 2's twin of File 1's UpdatePatch_LoadStep). The
   Collection's data option calls it once a frame until it answers. When the patch passes and is newer than the one the
   game has, the game copies it in and applies it. In: src, the patch; work, the area to check it in; desc, its record
   (0x18 bytes: a version stamp, then the size at +0x14). Returns 0 while it is still running, 1 when there is no patch
   to check, 2 when it passed, -1 when it failed.

   Steps (kept in D_0024AEF4): 0 starts (or answers 1 when there is nothing to check), copying the 32 KB (0x8000
   bytes) patch into the work area, and runs on through 1 and 2 in the same frame; from the next frame, 3 checks a
   piece each frame until it answers.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 step_dnas_data_check(u8 *src, u8 *work, s32 desc) {
    s32 r;
    u8 *info = (u8 *)desc;

    /* Already answered: give the same answer again. */
    if (D_0024AEE8 != 0) {
        return (s8)(s32)D_0024AEE8;
    }
    switch (D_0024AEF4) {
    case 0:
        /* Step 0: answer 1 when anything is missing or the patch is empty. */
        if (src == NULL || work == NULL || desc == 0) {
            D_0024AEE8 = 1;
            break;
        }
        if (*(s32 *)(info + 0x14) == 0) {
            D_0024AEE8 = 1;
            break;
        }
        /* Otherwise start: clear the counters and copy the patch into the work area. */
        D_0024AEF4++;
        D_0024AEF0 = 0;
        D_0024AEEC = 0;
        memcpy(work, src, 0x8000);
    case 1:
        /* Steps 1 and 2 only move on. Step 0 runs on into 1, and 1 into 2 (no break). */
        D_0024AEF4++;
    case 2:
        D_0024AEF4++;
        break;
    case 3:
        /* Step 3: check the next piece. */
        r = func_006AF1D0(&D_0024AEF0, &D_0024AEEC, work, *(s32 *)(info + 0x14), 0x8000);
        /* Passed: use the patch when its version stamp is newer than the game's. */
        if (r > 0) {
            if (strncmp(gVersionStamp, (char *)info, 8) < 0) {
                /* Keep the patch, its work copy, its record and its stamp, then apply it. */
                memcpy(gUpdatePatch, src, 0x8000);
                memcpy(gUpdatePatchWork, work, 0x8000);
                memcpy(gUpdatePatchInfo, info, 0x18);
                memcpy(gVersionStamp, info, 0xA);
                apply_overlay_patch(0);
            }
            /* Answer 2 (passed) and start from step 0 next time. */
            D_0024AEF4 = 0;
            D_0024AEE8 = 2;
            D_0024AEF0 = 0;
            D_0024AEEC = 0;
        } else if (r < 0) {
            /* Failed: answer -1. */
            D_0024AEF4 = 0;
            D_0024AEE8 = -1;
            D_0024AEF0 = 0;
            D_0024AEEC = 0;
        }
        break;
    }
    return D_0024AEE8;
}

/* Answers 1 when switch n of a bit array is on, 0 when it is off.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static s32 test_bit_in_array(u32 *bits, s32 n) {
    return (bits[n >> 5] & (1 << (n & 0x1F))) != 0;
}

/* Turns on the switches of a bit array whose numbers are listed in n bytes at src.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static void set_bits_from_byte_list(u8 *src, u32 *bits, s32 n) {
    s32 i;
    s32 c;

    for (i = 0; i < n; i++) {
        c = *src++;
        bits[c >> 5] |= 1 << (c & 0x1F);
    }
}

/* Answers 1 when part 1 of a save has summary text (its extra block, 33,680 bytes, 0x8390, into the part, is not
   empty), 0 when it does not. Runs when the player saves, saves over a save, or takes over a saved game.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 save_block_has_extra_text(char *base) {
    return strlen(base + 0x8390) != 0;
}

typedef struct OptionsTail {
    char pad0[0xE0];
    u8 unkE0[4];
    u16 unkE4[4];
} OptionsTail;

typedef struct Slot8C {
    s16 unk0;
    char pad2[9];
    u8 unkB;
    char padC[0x80];
} Slot8C;

extern Slot8C D_002F7450[32];
extern char gSuspendedGame[];
extern char app_send_que[];
extern char tcp_send_buff[];
s32 CCnNetMsg_CnGetReadSize(void *q);

/* Clears four pairs of option values (four 1-byte values 224 bytes, 0xE0, into gOptions and four 2-byte values after
   them) when the game starts up (Boot_SequenceStep). What they hold is not known yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void clear_four_option_pairs(void) {
    OptionsTail *o = (OptionsTail *)&gOptions;
    s32 i;

    for (i = 0; i < 4; i++) {
        o->unkE0[i] = 0;
        o->unkE4[i] = 0;
    }
}

/* Empties each of the 32 records of the table D_002F7450 (140 bytes each) in use (first 2-byte value not 0) whose
   number 11 bytes in is above limit. What the records are is not known yet, so what this changes in the game is not
   known either; a GAME.BIN function not identified yet calls it (Job_AskToResetSetCounter).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void clear_slots_over_limit(s32 limit) {
    Slot8C *e = D_002F7450;
    s32 i;

    for (i = 0; i < 32; i++, e++) {
        if (e->unk0 != 0 && limit < e->unkB) {
            e->unk0 = 0;
        }
    }
}

/* Copies part 1 of a save just read into the game: the suspended game (30 KB, 0x7800 bytes) and the extra block.
   Runs when the player takes over a saved game (SaveScreen_LoadTakeOver).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void load_save_sections_from_block(char *base) {
    memcpy(gSuspendedGame, base + 0x10, 0x7800);
    memcpy(gExtraSaveBlock, base + 0x8390, 0x140);
}

/* Loads the sound set (bank) of the scenario being played into sound slot 13. The file name comes from the scenario
   number. A GAME.BIN function not identified yet calls it (Npc_PlaceFromScenario); you then hear the scenario's sounds.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void load_scenario_sound_bank(void) {
    char name[128];

    sprintf(name, D_002479B8, gOptionsScenario[0]);
    read_snd_file_and_install_bank(name, 0xD);
}

/* Loads one program part (overlay) for the online check: NETDNAS (4) when a is 0, INSDNAS (6) otherwise. It records
   which one is loaded so the game can come back to it. Runs when the title starts (init_title_task), when the network
   screens open or close, and before the update patch is checked again (reset_data_check_state).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void load_overlay_4_or_6(s32 a) {
    if (a == 0) {
        load_overlay(4);
        gLastNetOverlay[0] = 4;
    } else {
        load_overlay(6);
        gLastNetOverlay[0] = 6;
    }
}

/* Frees the list screen's pictures and sounds (the assets numbered 1 to 4 and 10: the name's "channels") and packs the
   free memory together. Its only caller, release_list_screen_assets, has no caller we know of, so which list screen
   is not known yet.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
void release_list_channels_and_flush(void) {
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    release_assets_by_key_range(1, 7);
#else
    release_assets_by_key_range(1, 4);
#endif
    release_assets_by_key_range(10, 1);
    flCompact();
}

/* Frees the lobby's pictures (the assets numbered 0x4000 to 0x401C and 0x4100) and packs the free memory together.
   Despite its name it registers nothing. Runs when a lobby page reloads (LobbyPage_Reload), before its pictures
   load again.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
void register_lobby_texture_slots(void) {
    release_assets_by_key_range(0x4000, 0x18);
    release_assets_by_key_range(0x4019, 4);
    release_assets_by_key_range(0x4018, 1);
    release_assets_by_key_range(0x4100, 1);
    flCompact();
}

/* Answers how many bytes are still waiting to be sent in the online game's two send queues, or 0 when the connection
   state D_003181D6 is 7 (what 7 is not known yet). A GAME.BIN function not identified yet asks it (at 0x005D06A0).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 count_pending_send_bytes(void) {
    s32 n;

    if (D_003181D6[0] == 7) {
        return 0;
    }
    n = 0;
    n += CCnNetMsg_CnGetReadSize(app_send_que);
    n += CCnNetMsg_CnGetReadSize(tcp_send_buff);
    return n;
}

/* Answers a sound number offset for a character: when it wears another model (its other-model number, kept 3,016
   bytes, 0xBC8, into it, is not 0) from the GAME.BIN table D_73DED1 by that model, else from the GAME.BIN table
   D_73E000 by its character number and its costume (kept 0xBB0 and 0xBD0 bytes in). Actor_PlayKindSound adds it so
   each character sounds like themselves.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_001B87B0(u8 *obj) {
    u16 k = *(u16 *)(obj + 0xBC8);
    s32 i;

    if (k) {
        i = (k - 1) * 2;
        return D_73DED1[i];
    }
    return D_73E000[obj[0xBB0] * 5 + obj[0xBD0]];
}

typedef struct {
    f32 x, y, z;
} SoundPos;

extern f32 gViewMatrix[4][4];

/* Plays one of a character's motion sounds (footstep-like sounds for kinds 0 and 1, picked at random from two; one
   sound for kinds 2 and 3; two at random for kind 4) at the character or at one of its bones. File 1's
   play_footstep_sound (engine/sound/sebank.c) is its relative. In: obj, the character; kind; part, the bone (0: the
   character's own place). Runs when a motion reaches the frame that has a sound (Actor_SoundAtFrame and the players',
   other characters' and enemies' motion events); you hear the step or grunt.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Actor_PlayKindSound(u8 *obj, s32 kind, s32 part) {
    f32 inverse[4][4];
    SoundPos from;
    SoundPos at;
    u16 sound;
    u16 id;
    u16 channels;
    u16 inverted;
    f32 *p;
    s32 style;

    /* Where the sound starts: the character, or the bone's place in its bone list. */
    if (part == 0) {
        p = (f32 *)(obj + 0x38);
    } else {
        p = ((f32 (**)[4])(*(u8 **)(obj + 0x34) + 0x820))[part][3];
    }
    at = *(SoundPos *)p;
    /* Pick the sound for this kind. */
    style = (s8)kind;
    switch (style) {
    case 0:
    case 1:
        sound = style * 2 + (random_number(1) & 1);
        break;
    case 2:
        sound = 4;
        break;
    case 3:
        sound = 5;
        break;
    case 4:
        sound = (random_number(1) & 1) + 6;
        break;
    }
    /* A player character (byte 2 is 0) adds its own sound offset. One case hears it from the camera: byte 0x54B
       holds 43 (0x2B) and the action step (byte 9) is 109 (0x6D); which motion that is is not known yet. */
    inverted = 0;
    if (obj[2] == 0) {
        id = sound + (s8)func_001B87B0(obj);
        if (obj[0x54B] == 0x2B && obj[9] == 0x6D) {
            inverted = 1;
        }
    } else {
        id = sound;
    }
    /* Find the room's sound settings at that place (one or two channels). */
    channels = func_005445D0(&at.x);
    /* The camera's place: undo the view to find where the camera is. */
    if (inverted) {
        flmatInvert(inverse, gViewMatrix);
        from.x = inverse[3][0];
        from.y = inverse[3][1];
        from.z = inverse[3][2];
    } else {
        from = at;
    }
    /* Play it, quieter with distance; again on the second channel if there is one. */
    attenuate_spatial_sound_and_request(3, id, obj[3], &from.x, 1, 0, channels & 0xFF);
    if ((u16)(channels >> 8)) {
        attenuate_spatial_sound_and_request(3, id, obj[3], &from.x, 1, 0, (u16)(channels >> 8));
    }
}

extern char gSuspendedGame[];
extern char gSystemSave[][20];
extern u8 D_002493F8[5];
#ifdef VERSION_F2_PAL
extern s32 *gTimedTextTimes[];   /* per language */
extern s32 **gTimedTexts[];      /* per language */
#endif
typedef struct F2Menu {
    s32 unk0;
    s32 unk4;
    s32 *unk8;
    s32 *unkC;
#ifdef VERSION_F2_PAL
    char pad10[0x314];
#else
    char pad10[0x210];
#endif
} F2Menu;
extern F2Menu D_003160B0;
void load_next_timed_text(F2Menu *m);
void f2_func_001AD420(s32 a, s32 b, s32 c);
void request_voice_member(s32 id, s32 n);

/* Fills part 1 of a save about to be written: the suspended game (0x7800 bytes at +0x10) and the extra block (0x140
   bytes at +0x8390), each cleared first. Runs when the player saves (fill_and_sign_save_image,
   write_and_sign_save_part).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void store_save_sections_to_block(char *base) {
    memset(base + 0x10, 0, 0x7800);
    memcpy(base + 0x10, gSuspendedGame, 0x7800);
    memset(base + 0x8390, 0, 0x140);
    memcpy(base + 0x8390, gExtraSaveBlock, 0x140);
}

/* Fills part 2 of a save about to be written: the update patch (0x8000 bytes at +0x10) and its record (0x40 bytes at
   +0x10010). When no patch is in use yet, the game's own areas are used first. Runs when the player saves.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void store_update_patches_to_block(char *base) {
    if (gCurrentUpdatePatch[0] == NULL || gCurrentUpdatePatchInfo[0] == NULL) {
        gCurrentUpdatePatch[0] = gUpdatePatch;
        gCurrentUpdatePatchWork[0] = gUpdatePatchWork;
        gCurrentUpdatePatchInfo[0] = gUpdatePatchInfo;
    }
    memcpy(base + 0x10, gCurrentUpdatePatch[0], 0x8000);
    memcpy(base + 0x10010, gCurrentUpdatePatchInfo[0], 0x40);
}

/* Starts the lines of speech for movie n that time their text without a file (see collection_subtitles_f2.c): clears
   the timed text work (D_003160B0, 544 bytes) and loads the movie's first line, from the list D_0021EA20 and the
   movie's own start D_0021E9F0[n]. Runs when a COLLECTION movie's subtitles start (MovieSubtitles_Start) and when an
   ending movie's sound starts (play_movie_sound); you see the lines of speech under the movie.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void start_timed_text(s32 n) {
#ifdef VERSION_F2_PAL
    memset(&D_003160B0, 0, sizeof(D_003160B0));
    D_003160B0.unk8 = gTimedTextTimes[gOptions.language];
    D_003160B0.unkC = gTimedTexts[gOptions.language][n];
#else
    memset(&D_003160B0, 0, 0x220);
    D_003160B0.unk8 = D_0021EA20;
    D_003160B0.unkC = D_0021E9F0[n];
#endif
    load_next_timed_text(&D_003160B0);
}

extern u8 D_0021C000[];

/* One entry of the numbered item table; the list ends at id 999. */
typedef struct {
    u16 id;
    u16 unk2[5];
} NumberedItem;

extern NumberedItem D_35A080[];

/* Adds what a save just read has unlocked to the game's system save (fill_save_flag_sets does the opposite), then marks
   each group of items the player now has in full. In: block, the save's unlocks.

   Step map: 1. the eight unlock bytes and four unlock words, masked by tables (D_002493E8 and its neighbours: which
   switches a save may carry); 2. the 16 item groups; 3. the 31 listed unlocks; 4. one fixed switch. Runs when a save's
   unlocks are loaded (restore_flag_sets_from_save, verify_and_restore_flag_block).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void merge_save_flags_into_game_state(s32 block) {
    u8 *obj = (u8 *)block;
    u8 *g = (u8 *)gSystemSave;
    u8 v;
    s32 i;
    s32 k;
    s32 n;
    s32 all;
    u8 id;
    u8 index;
    NumberedItem *item;

    /* 1. Add the save's unlock bytes and words (only the switches the tables allow). */
    for (i = 0; i < 8; i++) {
        v = obj[4 + i];
        g[8 + i] |= v & D_002493E8[i];
    }
    for (i = 0; i < 4; i++) {
        *(u32 *)(g + 0x10 + i * 4) |= *(u32 *)(obj + 0xC + i * 4) & D_0021C100[i];
    }
    /* 2. For each of the 16 item groups (up to 5 items each, 0xFF ends a group early): */
    for (k = 0; k < 16; k++) {
        all = 1;
        for (n = 0; n < 5; n++) {
            id = D_0021C110[k * 5 + n];
            if (id == 0xFF) {
                break;
            }
            /* Find the item's place in the item table (the table ends at id 999). */
            for (item = D_35A080, index = 0; item->id != 999; index++, item++) {
                if (item->id == (u16)id) {
                    break;
                }
            }
            if (item->id != 999) {
                /* An item the player does not have: the group is not full. */
                if (!(*(u32 *)(g + 0x10 + (index >> 5) * 4) & (1 << (index % 32)))) {
                    all = 0;
                    break;
                }
            }
        }
        /* Full group: turn its switch on in both unlock lists. */
        if (all) {
            set_bit_in_array((u32 *)(g + 0x13BC), k + 0x16);
            set_bit_in_array((u32 *)(g + 0x1420), k + 0x16);
        }
    }
    /* Code note: the cast keeps the loop's test where the original has it (as in fill_save_flag_sets). */
    /* 3. Each of the 31 unlocks the save has on is turned on in both lists. */
    for (k = 0; (u8)((u32)k < 31); k++) {
        if (test_bit_in_array((u32 *)(obj + SAVE_FLAGS_2), D_0021BFE0[k])) {
            set_bit_in_array((u32 *)(g + 0x13BC), D_0021C000[k]);
            set_bit_in_array((u32 *)(g + 0x1420), D_0021C000[k]);
        }
    }
    /* 4. Turn on one fixed switch: switch 0x100 of the 4-byte number 5,112 bytes (0x13F8) into the system save. What
       it unlocks is not known yet. */
    *(u32 *)(g + 0x13F8) |= 0x100;
}

/* Fills a save's unlock lists from the game's system save before it is written (merge_save_flags_into_game_state does
   the opposite). In: obj, the save's unlocks. It first turns on the switches five fixed lists name (D_0021BFE0,
   D_0021C020, D_0021C060, D_0021C0A0, D_002493E0: 31, 62, 59, 16 and 4 switch numbers); which unlocks those are is not
   known yet. Runs when a save is checked and written again (verify_and_restore_save_block).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void fill_save_flag_sets(u8 *obj) {
    u8 *g = (u8 *)gSystemSave;
    s32 i;
    u32 j;
    u8 v;

    /* Turn on the switches the five fixed lists name. */
    set_bits_from_byte_list(D_0021BFE0, (u32 *)(obj + SAVE_FLAGS_1), 0x1F);
    set_bits_from_byte_list(D_0021C020, (u32 *)(obj + SAVE_FLAGS_1), 0x3E);
    set_bits_from_byte_list(D_0021C060, (u32 *)(obj + SAVE_FLAGS_1), 0x3B);
    set_bits_from_byte_list(D_0021C0A0, (u32 *)(obj + SAVE_FLAGS_1), 0x10);
    set_bits_from_byte_list(D_002493E0, (u32 *)(obj + SAVE_FLAGS_1), 4);
    /* Copy the unlock bytes and words (only the switches the tables allow). */
    for (i = 0; i < 8; i++) {
        v = g[8 + i];
        obj[4 + i] |= v & D_002493E8[i];
    }
    for (i = 0; i < 4; i++) {
        *(u32 *)(obj + 0xC + i * 4) |= *(u32 *)(g + 0x10 + i * 4) & D_0021C100[i];
    }
    /* Code note: the cast keeps the loop's test where the original has it. */
    /* Each of the 31 listed unlocks the player has is turned on in the save. */
    for (j = 0; (u8)(j < 31); j++) {
        if (test_bit_in_array((u32 *)(g + 0x1420), D_0021C000[j])) {
            set_bit_in_array((u32 *)(obj + SAVE_FLAGS_2), D_0021BFE0[j]);
        }
    }
}

/* Turns on the first switches of each of the five unlock lists that start 5,032 bytes (0x13A8) into the system save:
   how many in each comes from the table D_002493F8. Runs when the secret button code gives the starting unlocks
   (set_new_game_flags).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void set_default_flag_bits(void) {
    char (*q)[20] = gSystemSave;
    s32 i;
    s32 j;
    u32 *e;

    for (i = 0; i < 5; i++) {
#ifdef VERSION_F2_PAL
        e = (u32 *)q[i];
        for (j = 0; j < D_002493F8[i]; j++) {
            set_bit_in_array(e + 0x13A8 / 4, j);
        }
#else
        e = (u32 *)(q[i] + 0x13A8);
        for (j = 0; j < D_002493F8[i]; j++) {
            set_bit_in_array(e, j);
        }
#endif
    }
}

/* Gives the system save the starting unlocks: the first switches of both sets of five unlock lists, the starting
   unlock bytes and words, and four fixed values. Its one caller is the title screen's secret button code
   (Title_CheckButtonCode, once the player has over 800,000 points); you hear a sound and the unlocks are there.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void set_new_game_flags(void) {
    char (*q)[20] = gSystemSave;
    u8 *g;
    s32 i;
    s32 j;
    u32 *e;

    /* The first set of lists, then the second (at +0x140C) the same way. */
    set_default_flag_bits();
    for (i = 0; i < 5; i++) {
#ifdef VERSION_F2_PAL
        e = (u32 *)q[i];
        for (j = 0; j < D_002493F8[i]; j++) {
            set_bit_in_array(e + 0x140C / 4, j);
        }
#else
        e = (u32 *)(q[i] + 0x140C);
        for (j = 0; j < D_002493F8[i]; j++) {
            set_bit_in_array(e, j);
        }
#endif
    }
    g = (u8 *)q;
    /* The starting unlock bytes and words from their tables. */
    for (i = 0; i < 8; i++) {
        g[8 + i] = D_002493F0[i];
    }
    for (i = 0; i < 4; i++) {
        *(u32 *)(g + 0x10 + i * 4) |= D_0021C0E0[i] | D_0021C0F0[i];
    }
    /* Four fixed values; what each unlocks is not known yet: 4,095 (0xFFF) 5,004 bytes in, 4,094 (0xFFE) 2,600
       bytes in, 15 (0xF) 37 bytes in, and switches 1, 4 and 8 (0xD) of D_00311D53. */
    *(s32 *)(g + 0x138C) = 0xFFF;
    *(s32 *)(g + 0xA28) = 0xFFE;
    g[0x25] = 0xF;
    D_00311D53[0] |= 0xD;
}

/* Loads voice n from the voice archive into voice slot id (0 to 4) and records which one is there (n plus 1), or 0 when
   loading fails. The name it writes into buf is never used. Runs when a scenario loads its sounds, when a character's
   motion sound or a sound table entry needs a voice, and for the sound screen's voice.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void request_voice_member(s32 id, s32 n) {
    char buf[256];

    if (id < 5) {
        sprintf(buf, D_0023DDB0, 2, n);
        if (request_voice_archive_member(id, n) != 0) {
            D_48C001[id] = n + 1;
        } else {
            D_48C001[id] = 0;
        }
    }
}

/* Plays voice 5 on sound stream 1 unless the stream is already playing. When a is 0 it first makes sure voice 5 is
   loaded in voice slot 0 (the byte at 0x491341 says which voice slot 0 holds; it is not named yet). In: b, passed to
   the stream's start. Runs on the sound settings screen (step_sound_screen). Which voice line 5 is is not known yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void start_voice_member_5_stream(s32 a, s32 b) {
    s32 r;

    /* Load voice 5 into slot 0 when it is not there. */
    if (a == 0) {
        s32 v = *(u8 *)0x491341;

        if (v == 0 || v != 5) {
            request_voice_member(0, 5);
        }
    }
    /* Stream already starting or playing: nothing to do. */
    r = query_stream_channel(1, 0);
    if (r == 1 || r == 2) {
        return;
    }
    f2_func_001AD420(1, b, 5);
}

s32 encode_profile_container();
void fill_save_flag_sets();

/* Fills all three parts of a save about to be written and encodes each (see the top of this file). In: obj, the card
   screen's work (+0xE8: the save image, +0x20: the encoding mode). Runs when the player saves (SaveScreen_SavingF2,
   SaveScreen_Overwrite, SaveScreen_CheckedSave).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void fill_and_sign_save_image(char *obj) {
    char *p = *(char **)(obj + 0xE8);
    char *a = p + 0x2030;
    char *b = a + 0x84D0;

    /* Part 0: the options and the system save. */
    copy_saved_option_bytes(p + 0x10);
    SystemSave_CopyTo(p + 0x30, *(s32 *)(obj + 0x20));
    encode_profile_container(p, 0x2030, *(s32 *)(obj + 0x20));
    /* Part 1: the suspended game and the extra block. */
    store_save_sections_to_block(a);
    encode_profile_container(a, 0x84D0, *(s32 *)(obj + 0x20));
    /* Part 2: the update patch. */
    store_update_patches_to_block(b);
    encode_profile_container(b, 0x10050, *(s32 *)(obj + 0x20));
}

/* Puts the update patch of a save just read in place: lays out the patch (32 KB, 0x8000 bytes), its record (256
   bytes, 0x100) and its work area in the patch memory (D_0031383C points at it), then copies the patch and its record
   in from part 2. Runs when part 2 of a save is loaded (verify_and_restore_update_patch_block).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void load_update_patches_from_block(char *base) {
    u8 *p = D_0031383C[0];

    memset(p, 0, 0x10040);
    gCurrentUpdatePatch[0] = (s32 *)p;
    gCurrentUpdatePatchInfo[0] = (s32 *)((s32)gCurrentUpdatePatch[0] + 0x8000);
    gCurrentUpdatePatchWork[0] = (s32 *)((s32)gCurrentUpdatePatchInfo[0] + 0x100);
    memcpy(gCurrentUpdatePatch[0], base + 0x10, 0x8000);
    memcpy(gCurrentUpdatePatchInfo[0], base + 0x10010, 0x40);
}

/* Checks a whole save just read and, when it is sound, keeps a copy, fills its unlock lists from the system save and
   encodes the copy again. Returns 0 when done, -1 when the check fails (the save is damaged). Runs when the player
   saves over a save with the same game (SaveScreen_Rewrite).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 verify_and_restore_save_block(char *obj) {
    char *p;
#ifdef VERSION_F2_PAL
    char *image;

    if (Profile_DecodeInPlace(*(s32 *)(obj + 0xEC), 0x248A, *(s32 *)(obj + 0x20)) < 0) {
        return -1;
    }
    /* the records start at 0x4A: they are copied to an aligned place and back */
    image = *(char **)(obj + 0xEC);
    p = *(char **)(obj + 0xE8);
    memcpy(p, image + 0x4A, 0x2440);
    fill_save_flag_sets(p);
    memcpy(image + 0x4A, p, 0x2440);
    memcpy(p, image, 0x248A);
    encode_profile_container(p, 0x248A, *(s32 *)(obj + 0x20));
#else

    /* Unscramble the save and check it; a damaged save stops here. */
    if (Profile_DecodeInPlace(*(s32 *)(obj + 0xEC), 0x3FCC8, *(s32 *)(obj + 0x20)) < 0) {
        return -1;
    }
    p = *(char **)(obj + 0xE8);
    /* Copy it, add the unlocks, and scramble the copy again. */
    memcpy(p, *(char **)(obj + 0xEC), 0x3FCC8);
    fill_save_flag_sets(p + 0x108);
    encode_profile_container(p, 0x3FCC8, *(s32 *)(obj + 0x20));
#endif
    return 0;
}

/* Fills one part of a save about to be written and encodes it: the part the card screen's mode names (0, 1 or 2; kept
   248 bytes, 0xF8, into the card screen's work; see the top of this file). Runs when the player saves.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void write_and_sign_save_part(char *obj) {
    char *p = *(char **)(obj + 0xE8);
    char *a = p + 0x2030;
    char *b = a + 0x84D0;

    switch (*(s32 *)(obj + 0xF8)) {
    case 0:
        copy_saved_option_bytes(p + 0x10);
        SystemSave_CopyTo(p + 0x30, *(s32 *)(obj + 0x20));
        encode_profile_container(p, 0x2030, *(s32 *)(obj + 0x20));
        break;
    case 1:
        store_save_sections_to_block(a);
        encode_profile_container(a, 0x84D0, *(s32 *)(obj + 0x20));
        break;
    case 2:
        store_update_patches_to_block(b);
        encode_profile_container(b, 0x10050, *(s32 *)(obj + 0x20));
        break;
    }
}

extern s32 D_00312758[];

/* Empties the system save and sets what a brand-new one starts with (File 2's version). The name's "game state" is
   that system save. Steps: clear its 5,236 bytes (0x1474); set four starting values (D_003130BC to 31, D_00312758 to
   30, D_00311D51 to 1, switches 1 and 2 of D_00311D55; what each is is not known yet); turn on the starting save
   switches (set_starting_flag_bits); count the list D_0021BF00 (it ends at 0xFF) into D_00311D54. Runs when the game's
   memory is set up and when a new game starts (allocate_game_system_memory, init_new_game_state).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void start_new_game_state(void) {
    s32 i;

    memset(gSystemSave, 0, 0x1474);
    /* Fixed starting values. */
    D_003130BC[0] = 0x1F;
    D_00312758[0] = 0x1E;
    D_00311D51[0] = 1;
    D_00311D55[0] |= 3;
    set_starting_flag_bits();
    /* Count the entries of the list D_0021BF00 (it ends at 0xFF) and keep the count. */
    for (i = 0; D_0021BF00[i] != 0xFF; i++) {
    }
    D_00311D54[0] = i;
}

char *strcpy();
extern u8 gPlayers[];

/* Writes the summary a save shows on the card screen into the extra block: the scenario's name, the room's name and the
   player's character (or the other model they wear). Only while overlay 2 is loaded (an overlay is a GAME.BIN part
   loaded only when needed; overlay 2 is not identified yet). A GAME.BIN function not identified yet calls it
   (at 0x006CA2D0).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void build_save_summary_text(void) {
    char *p = gExtraSaveBlock;
    u8 *o;
    s32 r;

    if (is_overlay_loaded(2, 0) != 0) {
        /* The scenario's name, then the room's name. */
        strcpy(p, func_001C1EC0(func_34E4B0(gOptionsScenario[0])));
        copy_map_room_name(p + 0x80);
        o = gPlayers;
        /* The character's name: their own, or the name of the model they wear (none when not found). */
        if (*(u16 *)0x47C8F8 == 0) {
            strcpy(p + 0x100, get_default_character_name_unchecked(o[0xBB0]));
        } else {
            r = find_npc_model_name_index(*(u16 *)(o + 0xBC8) - 1);
            if (r >= 0) {
                strcpy(p + 0x100, get_alternate_character_name(r));
            } else {
                p[0x100] = 0;
            }
        }
    }
}

extern u8 *gPadInputPorts;

/* Checks the controller in the first port at start-up. Returns -1 while the port's state is 2 (the boot step asks again
   next frame), -2 when no DualShock 2 in analog mode is there (the game shows a notice), else what
   is_known_pad_in_port0 answers. The analog kind is 115 (0x73), the number a DualShock 2 reports with its sticks on.
   Runs at start-up (Boot_SequenceStep) until the controller is ready.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 check_first_pad_ready(void) {
    u8 i;
    u8 *t = gPadInputPorts;
    u8 *q;

    /* Port state 2: ask again next frame. */
    for (i = 0; i <= 0; i++) {
        if (t[(u8)i * 120] == 2) {
            return -1;
        }
    }
    /* Fix the controller in analog mode. */
    forward_analog_select_switch(1);
    q = gPadInputPorts;
    /* No controller, or not in analog mode (kind 0x73): -2. */
    if (*(u16 *)(q + 2) == 0) {
        return -2;
    }
    if (*(u16 *)(q + 2) != 1 || q[1] != 0x73) {
        return -2;
    }
    return (s8)is_known_pad_in_port0();
}

typedef struct FadeRect {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u32 color;
} FadeRect;

typedef struct F2Overlay {
    u8 enabled;     /* 0x00 */
    char pad1[0xB];
    u32 unkC;
    u8 unk10;
} F2Overlay;

extern F2Overlay gFullscreenFade;
s32 Sprite2D_DrawRectScreen();

/* Draws the full-screen fade (a 640 by 448 cover of one colour that black-outs use) when it is on, in its colour and
   see-through amount. Debug switch 0x58 turns it off. Runs every frame from draw_screen_effects_f2; you see the
   screen go dark or come back.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_fullscreen_fade_rect(void) {
    FadeRect r;
    F2Overlay *o = &gFullscreenFade;

    if (disabled_feature_query_zero(0x58) == 0 && o->enabled != 0) {
        r.x = 0;
        r.w = 0x280;
        r.y = 0;
        r.h = 0x1C0;
        r.color = (o->unkC & 0xFFFFFF) | (o->unk10 << 24);
        Sprite2D_DrawRectScreen(&r);
    }
}

typedef struct McFile {
    char pad0[0x54];
    s32 unk54;
} McFile;

extern McFile *mc_file_tbl[];
extern s32 MemcardWork[];

/* Starts memory card job 2 for the current save file: sets the job number (D_00308E18 = 2), clears its state
   (D_00308DA4, MemcardWork, D_00308D84), keeps its two values a and b (D_00308D94, D_00308E1C; what they are is not
   known yet), writes the file's path (D_00308DC4) and takes its size from the card's file table. The card screens
   call it after a save checks sound (SaveScreen_CheckMemoryCard, SaveScreen_Loading, CnfWork_RunCardSteps).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void start_card_job_two(s32 a, s32 b) {
    McFile *mc = mc_file_tbl[D_00316094[0]];

    D_00308E18[0] = 2;
    D_00308DA4[0] = -1;
    MemcardWork[0] = 0;
    D_00308D84[0] = 0;
    D_00308D94[0] = a;
    D_00308E1C[0] = b;
    sprintf(D_00308DC4, gCardPathFmt, D_00316010, D_00316010);
    D_0031607C[0] = mc->unk54;
}

/* Queues the sounds (sound bank "weapon%02d") of the item in the character's hand to load into the character's weapon
   sound slot (its number plus 8), and tells the sound code which weapon it is. Nothing when the hand is empty (0xFF) or
   the item has no sounds. Two GAME.BIN functions not identified yet give the item's weapon sound number
   (func_5895C0) and pass it to the sound code (func_6905D0). WeaponSound_LoadBank loads it at once instead. Runs when
   an item is put in the hand, when a room finishes loading and when a launcher's rounds change.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void WeaponSound_QueueBank(u8 *obj) {
    char buf[128];
    s32 v;
    s32 c = obj[0xC8C];

    if (c != 0xFF) {
        v = (s8)func_5895C0(c);
        if (v != -1) {
            func_6905D0(obj[3], v);
            sprintf(buf, D_00247948, v);
            enqueue_sound_bank_load(buf, obj[3] + 8);
        }
    }
}

/* Answers 1 when the actor belongs to one of the room's three enemy groups (its type byte matches that group's type
   in gWorldState.type) and its room is in the same area as the room in view, by that group's area table (D_490910,
   D_490A10, D_490B10: rows 1 to 3 of the area table D_00490810), else 0. Runs when a room's enemies are put in place
   (File 2's Placement_CreateRoomEnemies).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Actor_InViewRoomGroup(u8 *actor) {
    if (actor[2] == gWorldState.type[0] && D_490910[gOptionsRoom[0]] == D_490910[actor[0x22]]) {
        return 1;
    }
    if (actor[2] == gWorldState.type[1] && D_490A10[gOptionsRoom[0]] == D_490A10[actor[0x22]]) {
        return 1;
    }
    if (actor[2] == gWorldState.type[2] && D_490B10[gOptionsRoom[0]] == D_490B10[actor[0x22]]) {
        return 1;
    }
    return 0;
}

/* Copies the system save (5,236 bytes, 0x1474) to p. Runs when the player saves (fill_and_sign_save_image,
   write_and_sign_save_part).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void SystemSave_CopyTo(p)
char *p;
{
    memset(p, 0, 4);
    memcpy(p, gSystemSave, 0x1474);
}

/* Loads the sounds (sound bank "weapon%02d") of the item in the character's hand into the character's weapon sound slot
   (its number plus 8) at once. Like WeaponSound_QueueBank, which queues the load instead. Runs when a scenario loads
   its sounds (Scenario_LoadAllResources).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void WeaponSound_LoadBank(u8 *obj) {
    char buf[128];
    s32 v;
    s32 c = obj[0xC8C];

    if (c != 0xFF) {
        v = (s8)func_5895C0(c);
        if (v != -1) {
            func_6905D0(obj[3], v);
            sprintf(buf, D_00247948, v);
            read_snd_file_and_install_bank(buf, obj[3] + 8);
        }
    }
}

/* Loads a character's voice sounds into its voice slot (its number plus 4): the file is named by the character, or by
   the other model it wears (one fixed name for model number 91, 0x5B, not identified yet). Runs when a scenario loads
   its sounds (Scenario_LoadAllResources); you then hear each character's voice.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void load_character_voice_bank(u8 *obj) {
    char buf[128];
    s32 k = *(u16 *)(obj + 0xBC8);

    if (k == 0) {
        sprintf(buf, D_00247988, obj[0xBB0]);
    } else if ((u16)k == 0x5B) {
        sprintf(buf, D_00247998);
    } else {
        sprintf(buf, D_002479A8, obj[0xBB0]);
    }
    read_snd_file_and_install_bank(buf, obj[3] + 4);
}

void *flFindGroupRoot(void *g);

/* Blends one animation layer of a model's bones between its current pose (weight t) and the pose kept before (1 minus
   t). Always 1. Char_StartAimPose and Char_StepDirectionalPose call it; you
   see a character's motion change smoothly instead of jumping.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 blend_layer_motion(void *g, s32 a, f32 t) {
    void *root = flFindGroupRoot(g);

    if (root != NULL) {
        blend_layer_pose(root, t, 1.0f - t, a);
    }
    return 1;
}

/* Blends every bone of layer id, from bone n on, between its current pose (weight t) and the pose save_layer_pose kept
   (weight inv): its size, its turn (the first two rows of its matrix, set back to right angles and one unit long
   after the blend) and its place. A matrix is the table of numbers that turns and places a bone. Always 1.
   blend_layer_motion calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 blend_layer_pose(FlBone *n, f32 t, f32 inv, s32 id) {
    f32 y[3];
    f32 x[3];

    /* A bone of this layer: blend its size, its two axes and its place, then its children. */
    if (n->layer == (u16)id) {
        n->cur[0][0] = n->cur[0][0] * t + n->savedScale[0] * inv;
        n->cur[0][1] = n->cur[0][1] * t + n->savedScale[1] * inv;
        n->cur[0][2] = n->cur[0][2] * t + n->savedScale[2] * inv;
        x[0] = n->local[0][0] * t + n->savedAxisX[0] * inv;
        x[1] = n->local[0][1] * t + n->savedAxisX[1] * inv;
        x[2] = n->local[0][2] * t + n->savedAxisX[2] * inv;
        y[0] = n->local[1][0] * t + n->savedAxisY[0] * inv;
        y[1] = n->local[1][1] * t + n->savedAxisY[1] * inv;
        y[2] = n->local[1][2] * t + n->savedAxisY[2] * inv;
        Mat_MakeBasisXAxisXY(n->local, x, y);
        n->local[3][0] = n->local[3][0] * t + n->savedPos[0] * inv;
        n->local[3][1] = n->local[3][1] * t + n->savedPos[1] * inv;
        n->local[3][2] = n->local[3][2] * t + n->savedPos[2] * inv;
        if (n->child != NULL) {
            blend_layer_pose(n->child, t, inv, id);
        }
    }
    /* Then the bones beside it. */
    if (n->next != NULL) {
        blend_layer_pose(n->next, t, inv, id);
    }
    return 1;
}

/* Forgets which player motion set is loaded (gWorldState.playerMotions = 0), so the next room loads its own set again.
   Runs after the shared player motions load (load_common_player_motion_once).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void f2_func_001B29F0(void) {
    gWorldState.playerMotions = 0;
}

/* Empties one COLLECTION model slot (2,080 bytes, 0x820) and marks it unused (0xFFFF in its number, 2,064 bytes,
   0x810, in). Runs when the COLLECTION frees its models (Collection_FreeModels).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionSlot_Clear(char *p) {
    memset(p, 0, 0x820);
    *(u16 *)(p + 0x810) = 0xFFFF;
}

