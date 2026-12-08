/* Game start-up, called once from the main loop's first frame (frame.c): sound driver, file
   system and archives, ADX streams, options, the movie player, clocks and timers. */
#include "task.h"
#include "cri.h"
#include "sce.h"

extern char *D_00216C20[];
extern s32 D_003065DC[];
void func_001B3DB0(s32 n, u8 *buf, s32 size, s32 vram);
void reset_default_font_state(void);
void set_active_font_control_word_a0(s32 n);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 byNumber);

/* Sofdec (CRI movie player) start-up parameters: mwPlyInitSfdFx's MwsfdInitPrm */
typedef struct {
    f32 vhz;           /* display refresh rate */
    s32 dispCycle;
    s32 dispLatency;
    s8 decSvr;
    s8 pad[0x20 - 0x0D];
} MwsfdInitPrm;

void mwPlyInitSfdFx(MwsfdInitPrm *prm);

extern u8 D_003209B0[0x98];
extern void *D_0023BC70;
extern f32 D_00239C88;    /* 59.94 Hz */

extern u8 D_00321590[0x1000];
extern s32 D_0023A0C4;
extern s32 D_0023BC7C;
extern s32 D_0023BC80;
extern s32 D_003065DC[];
extern s32 D_0023BB2C;
extern s32 D_0023BB30;
extern s32 D_0029B0D0[8];

/* sceCdCLOCK: the console's real-time clock, BCD */
typedef struct {
    u8 stat;
    u8 second;
    u8 minute;
    u8 hour;
    u8 pad;
    u8 day;
    u8 month;
    u8 year;
} sceCdCLOCK;

s32 sceCdReadClock(sceCdCLOCK *clock);
extern s32 D_00239F98;          /* frames until the next clock read */
extern sceCdCLOCK D_0023BB88;
extern u8 D_0023BB28;
extern u16 D_0023BB9C;
extern u16 D_0023BBA0;
s32 init_audio_streams(void);
void apply_saved_effect_gain(void);
void reset_saved_settings(void);
void start_session_options(void);
extern s32 D_0023BB80;
extern void *D_0023BB50;
extern u8 D_00217080[];
u32 Vram_AllocBlock(u32 size);    /* GS memory block (vram.c) */
extern u16 D_003065E4[];
extern u8 D_002F8800[0x20];
extern u8 D_002F8820[0x18];
void init_engine_audio_and_banks(void);
void init_dvd_fs_movie_error_callback(void);

/* Sets up the movie player (display timing and refresh rate) and clears its work area. */
void init_movie_player(void) {
    MwsfdInitPrm prm;

    D_0023BC70 = D_003209B0;
    memset(D_0023BC70, 0, 0x98);
    memset(&prm, 0, sizeof(prm));
    prm.dispCycle = 1;
    prm.dispLatency = 1;
    prm.decSvr = 0;
    prm.vhz = D_00239C88;
    mwPlyInitSfdFx(&prm);
}

/* Empty function. */
void Loading_Request(void) {
}

/* Clears the resource table, resets the asset registry key and sets the load buffer pointers. */
void reset_resource_table(void) {
    memset(D_00321590, 0, sizeof(D_00321590));
    D_0023A0C4 = -1;
    D_0023BC80 = D_003065DC[0];
    D_0023BC7C = D_003065DC[0] + 0x10000;
}

/* Clears the effect work counters and the eight effect slots. */
void clr_eft_work(void) {
    s32 i;

    D_0023BB30 = 0;
    i = 7;
    D_0023BB2C = 0;
    do {
        D_0029B0D0[i] = 0;
        i--;
    } while (i >= 0);
}

/* Read the clock every 20 calls. */
void poll_cd_clock(void) {
    if (--D_00239F98 == 0) {
        D_00239F98 = 20;
        sceCdReadClock(&D_0023BB88);
    }
}

/* Resets the effect timer and the two seconds counters that follow the clock. */
void reset_effect_timers(void) {
    D_0023BB28 = 0;
    D_0023BBA0 = D_0023BB88.second;
    D_0023BB9C = D_0023BB88.second;
}

/* Clears the task control blocks. */
// src: MH1-SYM 0x00125060
void SchedulerInit(void) {
    memset(tcb_w, 0, sizeof(tcb_w));
}

/* Resets the game's per-start state: options, effects, resources and timers. */
void reset_game_start_state(void) {
    init_audio_streams();
    apply_saved_effect_gain();
    reset_saved_settings();
    start_session_options();
    Loading_Request();
    reset_resource_table();
    clr_eft_work();
    D_00239F98 = 1;
    poll_cd_clock();
    reset_effect_timers();
    SchedulerInit();
    D_0023BB80 = 0;
}

/* Sets the default value of the display setting at D_0023BB50. */
void func_001B6E70(s32 unused) {
    D_0023BB50 = D_00217080;
}

/* Reserves 0x2000 blocks of video memory for the font texture. */
void alloc_font_texture_resource(void) {
    D_003065E4[0] = Vram_AllocBlock(0x2000);
}

/* Empty function. */
void func_001B28B0(s32 unused) {
}

/* Empty function. */
void func_001B28A0(void) {
}

/* Clears the pause menu's work area. */
void clear_pause_work__Fv(void) {
    memset(D_002F8800, 0, sizeof(D_002F8800));
}

/* Clears the work area of the snapshot module and the pause menu. */
// src: PAL-SERVER 0x001B3720 GUESS (confidence: low)
void snap_submodule_init_0x337d40(void) {
    memset(D_002F8820, 0, sizeof(D_002F8820));
    clear_pause_work__Fv();
}

/* Starts the game's systems at boot: audio, disc error handling, resources, fonts and the pause work. */
void start_boot_systems(void) {
    init_engine_audio_and_banks();
    init_dvd_fs_movie_error_callback();
    func_001B6E70(0);
    reset_game_start_state();
    alloc_font_texture_resource();
    func_001B28B0(0);
    func_001B28A0();
    snap_submodule_init_0x337d40();
}

/* Reads picture n (list D_00216C20) into the work area and puts it on screen. */
void show_picture_from_list(u32 n) {
    u32 id = n & 0x7FFFFFFF;
    u8 *buf = (u8 *)(D_003065DC[0] + 0xA0000);

    if (gfx_decode_image_dispatch(D_00216C20[id], buf, 1, 0) > 0) {
        func_001B3DB0(id, buf, 0x400, D_003065E4[0]);
        reset_default_font_state();
        set_active_font_control_word_a0(0);
    }
}
