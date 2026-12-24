/* BOTH GAMES | engine > starting up > gamestart.c */
/* Game start-up, called once in the main loop's first frame (frame.c): sound driver, file
   system and archives, ADX streams, options, the movie player, clocks and timers. */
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

/* Sets up the movie player (display timing and refresh rate) and clears its work area.
   Both games. */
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

/* Loading_Request: does nothing; the player sees nothing from it. Several screens call it while they load or fade.
   What it did before the game was finished is not known (the name is our guess).
   Games: Both games.
   Versions: Japanese. */
void Loading_Request(void) {
}

/* Clears the resource table, resets the asset registry key and sets the load buffer pointers.
   Both games. */
void reset_resource_table(void) {
    memset(gTextureCache, 0, sizeof(gTextureCache));
    gAssetKeyBase = -1;
    gTextureListBuffer = gOptions.workMemory;
    gTextureLoadBuffer = gOptions.workMemory + 0x10000;
}

/* clear_frame_callbacks: clear effect work.
   Forgets the per-frame callbacks (up to eight) and clears D_0023BB2C.
   Both games. */
void clear_frame_callbacks(void) {
    s32 i;

    gFrameCallbackCount = 0;
    D_0023BB2C = 0;
    for (i = 7; i >= 0; i--) {
        gFrameCallbacks[i] = NULL;
    }
}

/* Read the clock every 20 calls.
   Both games. */
void poll_cd_clock(void) {
    if (--gCdClockCountdown == 0) {
        gCdClockCountdown = 20;
        sceCdReadClock(&gCdClock);
    }
}

/* Seeds the game's and the sound's random number generators from the clock's seconds.
   Both games. */
void seed_random_numbers(void) {
    gRandomByte = 0;
    gRandomSeed = gCdClock.second;
    gRandomSeed2 = gCdClock.second;
}

/* Clears the task control blocks.
   Both games. */
// src: MH1-SYM 0x00125060
void SchedulerInit(void) {
    memset(tcb_w, 0, sizeof(tcb_w));
}

/* Resets the game's per-start state: audio, options, per-frame callbacks, resources, timers and tasks.
   Both games. */
void reset_game_start_state(void) {
    init_audio_streams();
    apply_saved_effect_gain();
    reset_saved_settings();
    start_session_options();
    Loading_Request();
    reset_resource_table();
    clear_frame_callbacks();
    gCdClockCountdown = 1;
    poll_cd_clock();
    seed_random_numbers();
    SchedulerInit();
    gRenderPassOpen = 0;
}

/* Points D_0023BB50 at the sound fall-off tables (gSoundFalloffTables).
   Both games. */
void Sound_SetFalloffTable(s32 unused) {
    D_0023BB50 = gSoundFalloffTables;
}

/* Reserves 0x2000 bytes of GS memory for the font's glyphs.
   Both games. */
void alloc_font_texture_resource(void) {
    gOptions.fontTbp = Vram_AllocBlock(0x2000);
}

/* Empty function.
   Both games. */
void func_001B28B0(s32 unused) {
}

/* Empty function.
   Both games. */
void func_001B28A0(void) {
}

/* Clears the full-screen fade's state (gFullscreenFade) to zero.
   Both games. */
void clear_fullscreen_fade(void) {
    memset(gFullscreenFade, 0, sizeof(gFullscreenFade));
}

/* Clears both fades: the area fade (gAlphaFade) and the full-screen fade (clear_fullscreen_fade).
   Both games. */
// src: PAL-SERVER 0x001B3720 GUESS (confidence: low)
void clear_fade_work(void) {
    memset(gAlphaFade, 0, sizeof(gAlphaFade));
    clear_fullscreen_fade();
}

/* Starts the game's systems at boot: audio, disc error handling, resources, fonts and the fades (clear_fade_work).
   Both games. */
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

/* Reads font file n (the top bit is dropped) into the work area, makes it the font and resets the text settings.
   Both games. */
void load_font_file(u32 n) {
    u32 id = n & 0x7FFFFFFF;
    u8 *buf = (u8 *)(gOptions.workMemory + 0xA0000);

    if (gfx_decode_image_dispatch(D_00216C20[id], buf, 1, 0) > 0) {
        set_up_main_list_in_own_memory(id, buf, 0x400, gOptions.fontTbp);
        begin_immediate_text_list();
        set_active_font_render_flag(0);
    }
}
