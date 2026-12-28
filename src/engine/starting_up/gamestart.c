/* BOTH GAMES | engine > starting up > gamestart.c */
/* The game's start-up, run once in the main loop's first frame (run_system_frame_step, frame.c), before the player sees
   anything: the sound driver, the file system and archives, the streamed sound, the options, the movie player, the
   clock, the random numbers and the task list (the jobs the game runs each frame). Start with start_boot_systems.
   Games: Both games.
   Versions: Japanese. */
#include "task.h"
#include "cri.h"
#include "sce.h"
#include "options.h"
#include "collection_f2.h"
#include "game_phases_decls.h"
#include "engine_files_and_disc_decls.h"
#include "engine_sound_decls.h"
#include "engine_starting_up_decls.h"
#include "engine_text_decls.h"
#include "offline_mode_decls.h"
#include "geom_decls.h"

/* Used by the US and PAL code below only. */
extern s32 gBigFontMemory;
void release_big_font(void);

/* Sofdec (CRI movie player) start-up parameters: mwPlyInitSfdFx's MwsfdInitPrm */
typedef struct {
    f32 vhz;           /* display refresh rate */
    s32 dispCycle;
    s32 dispLatency;
    s8 decSvr;
    s8 pad[0x20 - 0x0D];
} MwsfdInitPrm;

void mwPlyInitSfdFx(MwsfdInitPrm *prm);

extern void *gMovie;

extern u8 gTextureCache[0x1000];
extern s32 gTextureLoadBuffer;
extern s32 gTextureListBuffer;
extern void (*gFrameCallbacks[8])(void);

s32 sceCdReadClock(sceCdCLOCK *clock);
extern u8 gSoundFalloffTables[];
u32 Vram_AllocBlock(u32 size);    /* GS memory block (vram.c) */
extern u8 gFullscreenFade[0x20];
extern u8 gAlphaFade[0x18];

/* Gets the movie player (CRI's Sofdec) ready: clears its 0x98-byte work area and tells it the TV shows 59.94 pictures a
   second. Runs once at start-up, from set_up_files_and_sound.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void init_movie_player(void) {
    MwsfdInitPrm prm;

    gMovie = gMovieWork;
    memset(gMovie, 0, 0x98);
    memset(&prm, 0, sizeof(prm));
    prm.dispCycle = 1;
    prm.dispLatency = 1;
    prm.decSvr = 0;
    prm.vhz = D_00239C88;
    mwPlyInitSfdFx(&prm);
}

/* Does nothing; the player sees nothing from it. Several screens call it while they load or fade. What it did before
   the game was finished is not known.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
void Loading_Request(void) {
}

/* Empties the texture cache (0x1000 bytes), sets gAssetKeyBase to -1 (none) and points the texture list at the start of
   the work memory and the texture loading area 0x10000 bytes (64 KB) after it. Runs once at start-up.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void reset_resource_table(void) {
    memset(gTextureCache, 0, sizeof(gTextureCache));
    gAssetKeyBase = -1;
    gTextureListBuffer = gOptions.workMemory;
    gTextureLoadBuffer = gOptions.workMemory + 0x10000;
}

/* Forgets the jobs other code asked to run every frame (up to eight) and their count, and clears D_0023BB2C (a value
   kept beside them; what it holds is not worked out yet). Runs at start-up and when
   the online screens open or close (the lobby, the collection, the lost-connection screen).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void clear_frame_callbacks(void) {
    s32 i;

    gFrameCallbackCount = 0;
    D_0023BB2C = 0;
#ifdef VERSION_F2_PAL
    for (i = 0; i < 8; i++) {
#else
    for (i = 7; i >= 0; i--) {
#endif
        gFrameCallbacks[i] = NULL;
    }
}

/* Reads the PlayStation 2's clock (date and time) once every 20 calls, counting down gCdClockCountdown. At start-up the
   count is set to 1 first, so the clock is read at once.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void poll_cd_clock(void) {
    if (--gCdClockCountdown == 0) {
        gCdClockCountdown = 20;
        sceCdReadClock(&gCdClock);
    }
}

/* Starts the game's and the sound's random numbers from the clock's seconds, so each start gives different ones. Runs
   once at start-up, just after the clock is read.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void seed_random_numbers(void) {
    gRandomByte = 0;
    gRandomSeed = gCdClock.second;
    gRandomSeed2 = gCdClock.second;
}

/* Empties the task list (tcb_w), the jobs the game runs each frame. Runs once at start-up.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00125060
void SchedulerInit(void) {
    memset(tcb_w, 0, sizeof(tcb_w));
}

/* Puts the game in its starting state: the streamed sound, the sound volume, the saved and the session settings, the
   texture cache, the per-frame jobs, the clock, the random numbers and the task list. Runs once at start-up, from
   start_boot_systems.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void reset_game_start_state(void) {
    init_audio_streams();
    apply_saved_effect_gain();
    reset_saved_settings();
    start_session_options();
    Loading_Request();
    reset_resource_table();
    clear_frame_callbacks();
    /* Read the clock now (a count of 1 runs out on this call), then seed the random numbers from it. */
    gCdClockCountdown = 1;
    poll_cd_clock();
    seed_random_numbers();
    SchedulerInit();
    gRenderPassOpen = 0;
}

/* Points D_0023BB50 (a pointer kept for the sound code; its readers are not worked out yet) at the sound's fall-off
   tables (gSoundFalloffTables: how a sound gets quieter with distance). Runs once at start-up; the value passed is
   not used.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Sound_SetFalloffTable(s32 unused) {
    D_0023BB50 = gSoundFalloffTables;
}

/* Reserves 0x2000 bytes (8 KB) of the graphics chip's memory for the font's letters. Runs once at start-up.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void alloc_font_texture_resource(void) {
    gOptions.fontTbp = Vram_AllocBlock(0x2000);
}

/* Does nothing (its name is still its address, as it holds nothing to name it by). Runs once at start-up; the value
   passed is not used.
   Games: Both games.
   Versions: Japanese. */
void func_001B28B0(s32 unused) {
}

/* Does nothing (its name is still its address, as it holds nothing to name it by). Runs at start-up and after every
   frame (service_after_frame).
   Games: Both games.
   Versions: Japanese. */
void func_001B28A0(void) {
}

/* Clears the full-screen fade (gFullscreenFade, 0x20 bytes), so no fade to or from black is under way. The fade code
   and the network screens run it when they stop a fade.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void clear_fullscreen_fade(void) {
    memset(gFullscreenFade, 0, sizeof(gFullscreenFade));
}

/* Clears both fades: the fade over part of the screen (gAlphaFade) and the full-screen one. Runs at start-up and when
   the online screens reset their fade (FrontEnd_ClearFade).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001B3720 GUESS (confidence: low)
void clear_fade_work(void) {
    memset(gAlphaFade, 0, sizeof(gAlphaFade));
    clear_fullscreen_fade();
}

/* Starts the game's systems at power-on: the sound and its sound banks, the files and the streamed sound, the starting
   state (reset_game_start_state), room for the font in the graphics chip's memory, two empty steps (func_001B28B0,
   func_001B28A0), and the fades. Runs once, in the main loop's first frame (run_system_frame_step), before the first
   picture.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void start_boot_systems(void) {
    init_engine_audio_and_banks();
    set_up_files_and_sound();
    Sound_SetFalloffTable(0);
    reset_game_start_state();
    alloc_font_texture_resource();
    func_001B28B0(0);
    func_001B28A0();
    clear_fade_work();
}
/* match: US File 1 keeps load_font_file's n in one register only with opt_propagation off. */
#pragma push
#ifdef VERSION_F1_US
#pragma opt_propagation off
#endif

/* Reads font file n into the work memory, 0xA0000 bytes (640 KB) in, makes it the font the text is drawn with and
   resets the text settings. n's highest bit is ignored (only its value without that bit picks the file). The file
   names are in the list D_00216C20 (the font files in ROMDATA.AFS). The web browser runs it when it opens and on its
   first page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_font_file(u32 n) {
#ifdef VERSION_F1_US
    u8 *buf;

    if (gBigFontMemory != 0) {
        release_big_font();
    }
    buf = (u8 *)(gOptions.workMemory + 0xA0000);
    n &= 0x7FFFFFFF;
#else
#ifndef VERSION_F2_PAL
    u32 id = n & 0x7FFFFFFF;
#endif
    u8 *buf = (u8 *)(gOptions.workMemory + 0xA0000);
#endif

#ifdef VERSION_F1_US
    if (gfx_decode_image_dispatch(D_00216C20[n], buf, 1, 0) > 0) {
        set_up_main_list_in_own_memory(n, buf, 0x400, gOptions.fontTbp);
#elif defined(VERSION_F2_PAL)
    if (gfx_decode_image_dispatch(D_00216C20[0], buf, 1, 0) > 0) {
        set_up_main_list_in_own_memory(0, buf, 0x400, gOptions.fontTbp);
#else

    /* Only when the file was read: give the font 0x400 bytes of letter list and its place in the graphics chip's
       memory. */
    if (gfx_decode_image_dispatch(D_00216C20[id], buf, 1, 0) > 0) {
        set_up_main_list_in_own_memory(id, buf, 0x400, gOptions.fontTbp);
#endif
        begin_immediate_text_list();
        set_active_font_render_flag(0);
    }
}
#pragma pop
