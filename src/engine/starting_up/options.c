// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | engine > starting up > options.c */
/* The game's options and its sound streams. The options block (gOptions, options.h) holds the settings the player picks
   in the OPTIONS menu (sound, volumes, buttons, vibration, the screen's place) and the running game's session mode
   (offline or online). The game keeps three ADX streams (ADX: CRI's compressed sound files read from the disc as they
   play): stream 0 plays the music, streams 1 and 2 the voices and other long sounds. The session functions ask the
   loaded game mode program (SINGLE.BIN offline, NETAQ.BIN online) about the players and rooms.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/render_state.h"
#include "cri.h"
#include "sce.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "actor_step.h"
#include "engine_controllers_and_keyboard_decls.h"
#include "engine_sound_decls.h"
#include "engine_starting_up_decls.h"
#include "offline_mode_decls.h"
#include "online_game_session_decls.h"
#include "cri/adx_ps2.h"
#include "game_setup.h"
#include "scissortail.h"
#include "engine_starting_up_types.h"
#include "enums/actor_type.h"

s32 ADXT_GetNumFiles(void *adxt);
void ADXT_SetSeamlessLp(void *adxt, s32 n);
void ADXT_StartSeamless(void *adxt);

s32 get_session_mode_byte(void);
s32 set_stream_channel_level(s32 n, s32 vol);

s32 disabled_feature_query_zero(s32 id);
s32 ADXT_EntryAfs(void *adxt, s32 pt, s32 fid);

extern u8 D_48C001[], D_48C002[], D_48C003[], D_48C004[], D_48C005[]; /* (SUBMAIN.BIN) */

extern s8 gSavedOptions[0x10];        /* options as saved */
#if defined(VERSION_F2_PAL)
#define LOAD_REGIONAL_OPTIONS() (gOptions.unkEC = gSavedOptions[8], gOptions.language = gSavedOptions[9])
#elif defined(VERSION_F2_US)
#define LOAD_REGIONAL_OPTIONS() (gOptions.unkEC = gSavedOptions[8])
#elif defined(VERSION_F1_PAL)
#define LOAD_REGIONAL_OPTIONS() (gOptions.language = gSavedOptions[8])
#else
#define LOAD_REGIONAL_OPTIONS() ((void)0)
#endif
s8 D_00231B30[16] = { 0, 7, 7, 0, 1, -128, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

void func_001B6970(void);

extern void *gAdxt[3];      /* ADXT handles */
s32 gStreamVolumeLevels[128] = {
    -10000, -3612, -3260, -3010, -2816, -2658, -2524, -2408,
    -2305, -2214, -2131, -2056, -1986, -1922, -1862, -1806,
    -1753, -1703, -1656, -1612, -1569, -1529, -1490, -1453,
    -1418, -1384, -1351, -1320, -1289, -1260, -1231, -1204,
    -1177, -1151, -1126, -1101, -1078, -1054, -1032, -1010,
    -988, -967, -947, -927, -907, -888, -870, -851,
    -834, -816, -799, -782, -765, -749, -733, -718,
    -702, -687, -672, -658, -643, -629, -615, -602,
    -588, -575, -562, -549, -536, -524, -511, -499,
    -487, -475, -464, -452, -441, -430, -419, -408,
    -397, -386, -376, -365, -355, -345, -335, -325,
    -315, -305, -296, -286, -277, -268, -258, -249,
    -240, -231, -223, -214, -205, -197, -188, -180,
    -172, -163, -155, -147, -139, -131, -123, -115,
    -108, -100, -93, -85, -78, -70, -63, -56,
    -48, -41, -34, -27, -20, -13, -6, 0,
};
void clear_all_four_room_sound_work_records(void);
extern u8 gRoomSounds[0xF0];
void ADXT_SetAutoRcvr(void *adxt, s32 n);

/* CRI's work size for one stream played from disc (ADXT_CALC_WORK in cri_adxt.h): the input buffer, rounded up to whole
   2 KB disc sectors, plus the output buffer. */
#define ADXT_IBUF_BYTES(nch, nstm, sfreq)                                                                              \
    ((25000 * (nch) * ((sfreq) / 1000) / 44 * ((nstm) + 1) + 2048) / 2048 * 2048 + 0x24)
#define ADXT_OBUF_BYTES(nch) (0x2060 * (nch) * sizeof(s16))
#define ADXT_WORK_BYTES(nch, nstm, sfreq) (ADXT_IBUF_BYTES(nch, nstm, sfreq) * 1 + ADXT_OBUF_BYTES(nch) + 64)

s32 disabled_feature_query_zero(s32 slot);

#ifdef VERSION_F2
typedef struct {
    s8 started;
    u8 unk1[0x18 - 1];
} AdxStreamStarted;             /* AdxStream from its started field */
extern AdxStreamStarted D_0029B063[3];
#endif

extern u8 D_00470090[];

typedef struct {
    u8 unk0[0x6D35];
    u8 pend;
} PendAt;

void func_00540750(DrawObjFull *o);
void func_008201D0(s32 a);    /* SINGLE.BIN */
void func_00821D60(void);     /* NETAQ.BIN */
s32 func_00820F20(void);      /* NETAQ.BIN */
s32 func_00821570(s32 i);     /* NETAQ.BIN */
void func_00821170(s32 to, void *msg, s32 kind, s32 a3);  /* SINGLE.BIN */
void func_00821950(u8 player, s32 a, s32 b);  /* SINGLE.BIN */
void func_00821130(u8 player, s32 a, s32 b);  /* NETAQ.BIN */
extern u16 gRandomSeed; /* random seed (game) */
s32 start_ADXT_archive_member(s32 n, s32 fid, s32 ptid);
s32 ADXT_GetOutPan(ADXT adxt, s32 a);
s32 ADXT_GetErrCode(ADXT adxt);
s32 restore_channel_level_and_unpause(s32 n);
s32 request_stream_or_prior_transition(s32 n, s32 bgm, s32 c);
s32 compute_placed_sound_volume_pan(f32 *pos, s32 *tbl, s32 *vol, s32 *pan);
extern s8 gCharacterPads[8]; /* per character: its pad */

/* A sound at a place (an SE on bank 2, or music on stream 1): its volume and pan follow the
   listener (compute_placed_sound_volume_pan), eased over 4 frames. */
typedef struct {
    s8 unk0;
    s8 kind; /* 0x01: 0 an SE, else music */
#ifdef VERSION_F2
    u8 id; /* 0x02: unsigned in File 2 */
#else
    s8 id; /* 0x02 */
#endif
    s8 unk3;
    s8 state; /* 0x04 */
    u8 unk5[3];
    s16 tVol; /* 0x08: frames of easing left */
    s16 tPan; /* 0x0A */
    s32 curVol; /* 0x0C */
    s32 curPan; /* 0x10 */
    s32 vol; /* 0x14: what it eases to */
    s32 pan; /* 0x18 */
    f32 stepVol; /* 0x1C */
    f32 stepPan; /* 0x20 */
    u8 unk24[0x2C - 0x24];
    f32 pos[3]; /* 0x2C */
    s16 unk38; /* 0x38: D_00239F90 entry */
} PlacedSound;

#ifdef VERSION_F2
#define D_00239F90 D_00249428
#endif
extern s8 D_00239F90[8];
extern s32 *gSoundFalloffTables[];
extern f32 gViewMatrix[16]; /* the camera's view matrix */

/* Puts each saved option back in range, so a damaged save cannot break the game. start_session_options runs it when a
   game's options are set up. A button layout past 5 goes back to layout 0; a volume past 7 becomes 7, the loudest; a
   screen shift more than 10 steps either way goes back to 0; a brightness outside 56 to 164 (0x38 to 0xA4) goes back to
   the normal 128 (0x80). Vibration and stereo/mono keep only on or off (1 or 0).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void clamp_saved_options(void) {
    Options *o = &gOptions;

    if (o->buttonType > 5) {
        o->buttonType = 0;
    }
    o->vibration &= 1;
    o->sound &= 1;
    if (o->bgmVol > 7) {
        o->bgmVol = 7;
    }
    if (o->seVol > 7) {
        o->seVol = 7;
    }
#if defined(VERSION_F1_PAL) || defined(VERSION_F2_PAL)
#define ADJUST_MAX 16
#else
#define ADJUST_MAX 10
#endif
    if (o->adjustX < -ADJUST_MAX || o->adjustX > ADJUST_MAX) {
        o->adjustX = 0;
    }
    if (o->adjustY < -ADJUST_MAX || o->adjustY > ADJUST_MAX) {
        o->adjustY = 0;
    }
    if (o->brightness < 0x38 || o->brightness > 0xA4) {
        o->brightness = 0x80;
    }
}

/* Puts the settings the save keeps back to their defaults: stereo, both volumes 7 (the loudest), button layout 0,
   vibration on, normal brightness (128, 0x80) and no screen shift (the 16-byte default list D_00231B30). Then it calls
   an empty step (func_001B6970). reset_game_start_state runs it once at start-up, before a save is loaded.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void reset_saved_settings(void) {
    memset(gSavedOptions, 0, sizeof(gSavedOptions));
    memcpy(gSavedOptions, D_00231B30, sizeof(gSavedOptions));
    func_001B6970();
}

/* Does nothing (left empty in the release). reset_saved_settings calls it last; the call stays because the original
   makes it.
   Games: Both games.
   Versions: Japanese. */
void func_001B6970(void) {
}

#ifdef VERSION_F2
#define func_001B6990 func_001B7A80
void func_001B7A80(s32 id);
#else
/* Does nothing (left empty in the release). start_session_options calls it four times when a game's options are set up;
   the calls stay because the original makes them. File 2's copy, func_001B7A80, sits with File 2's other empty
   functions.
   Games: File 1 only.
   Versions: Japanese. */
void func_001B6990(s32 id) {
}
#endif

/* Keeps the screen shift from the OPTIONS menu where the display set-up reads it: x as given, y rounded down to an even
   number (the code does not say why). The display set-up (gs_setup.c) moves the picture by x picture pixels across and
   y TV lines down. set_screen_adjust calls it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void store_screen_adjust(s32 x, s32 y) {
    D_0028216C[0] = x;
    D_00282170[0] = y & ~1;
}

/* Moves the picture on the TV by the screen shift (x across, y down, each -10 to 10 steps; see store_screen_adjust for
   the units). It runs when the OPTIONS or screen position screen changes the shift, and when the options are applied at
   the start of a game.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_screen_adjust(s32 x, s32 y) {
    store_screen_adjust(x, y);
}

/* Sets the sound effects' volume through the sound driver (Tamsoft's TSNDDRV, which plays the sound effects): ch -1
   sets the volume of every effect, another number one channel's. vol runs from 0 (silent) to 256 (full). Volume 0 also
   mutes all sound; a later volume above 0 unmutes it. The volume settings in the OPTIONS menu reach it through
   apply_se_volume, apply_bgm_volume and apply_saved_effect_gain. Out: the sound driver's answer, -1 when it failed.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 set_sound_effect_volume(s32 ch, s32 vol) {
    /* 0: mute everything (once). */
    if (vol == 0) {
        if (SdrAllMute(1) < 0) {
            return -1;
        }
        gSoundMuted = 1;
    } else if (gSoundMuted != 0) {
        /* Above 0 after a mute: unmute. */
        if (SdrAllMute(0) < 0) {
            return -1;
        }
        gSoundMuted = 0;
    }
    /* Then the master volume, or the one channel's. */
    if (ch == -1) {
        return SdrSeMasterVol(vol);
    }
    return SdrMasterVol(ch, vol);
}

/* Sets the sound effects to stereo (mono 0) or mono (mono 1). The sound driver (Tamsoft's TSNDDRV, which plays the
   sound effects) takes 1 for stereo and 0 for mono, so the number is flipped. apply_stereo_mono_option calls it when
   the player picks STEREO or MONO.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void queue_sdr_toggle_command_42(s32 mono) {
    SdrSetOutputMode(mono ^ 1);
}

/* Sets the music and voice streams to mono (1) or stereo (0) in CRI's sound library. apply_stereo_mono_option calls it
   when the player picks STEREO or MONO. It always answers 0, which no caller uses.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 forward_stream_parameter_and_return_zero(s32 mono) {
    ADXT_SetOutputMono(mono);
    return 0;
}

/* Applies the OPTIONS menu's stereo or mono setting to the sound effects and to the streams (sound 0 stereo, 1 mono).
   It runs when the player changes the setting and when the options are applied at the start of a game; from then on
   everything plays in stereo or mono.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void apply_stereo_mono_option(s32 sound) {
    queue_sdr_toggle_command_42(sound);
    forward_stream_parameter_and_return_zero(sound);
}

/* Sets the loudest level of stream n (0 music, 1 and 2 voices and long sounds). vol is 0 to 127. The table
   gStreamVolumeLevels turns it into a loudness in hundredths of a decibel (-10000 silent to 0 full); divided by 10 that
   is the tenths of a decibel CRI's library takes. When the stream's current level is above the new loudest level, it is
   lowered to it. The volume settings call it (apply_se_volume, apply_bgm_volume). Always answers 0, which no caller
   uses.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 set_stream_channel_max_level(s32 n, s32 vol) {
    vol &= 0x7F;
    ADXT_SetOutVol(gAdxt[n], gStreamVolumeLevels[vol] / 10);
    gAdxStreams[n].target = vol;
    if (vol < gAdxStreams[n].vol) {
        gAdxStreams[n].vol = vol;
    }
    if (gAdxStreams[n].fvol > vol) {
        gAdxStreams[n].fvol = vol;
    }
    return 0;
}

#ifdef VERSION_F2
/* Sets the voice and sound streams (1 and 2) to the sound effect volume (0 to 7) from the OPTIONS menu. It runs when
   the player changes that volume and when the options are applied at the start of a game.
   Name: worked out from what it does.

   How the games differ: File 1 also sets the sound effects' master volume here; File 2 does that in apply_bgm_volume.

   Games: File 2 only.
   Versions: Japanese. */
void apply_se_volume(s32 vol) {
    s32 i;

    for (i = 1; i < 3; i++) {
        set_stream_channel_max_level(i, (s32)(127.0f * ((f32)vol / 7.0f)));
    }
}

/* Sets the music volume (0 to 7) from the OPTIONS menu: the music stream (0) and the sound effects' master volume. It
   runs when the player changes the music volume and when the options are applied at the start of a game.
   Name: worked out from what it does.

   How the games differ: File 1 sets only the music stream here; its sound effects' master volume is set in
   apply_se_volume.

   Games: File 2 only.
   Versions: Japanese. */
void apply_bgm_volume(s32 vol) {
    f32 f = (f32)vol / 7.0f;

    set_sound_effect_volume(-1, (s32)(256.0f * f));
    set_stream_channel_max_level(0, (s32)(127.0f * f));
}
#else
/* Sets the sound effect volume (0 to 7) from the OPTIONS menu: the sound effects' master volume and the voice and sound
   streams (1 and 2). It runs when the player changes that volume and when the options are applied at the start of a
   game.
   Name: worked out from what it does.

   How the games differ: File 2 sets the master volume in apply_bgm_volume instead.

   Games: File 1 only.
   Versions: Japanese. */
void apply_se_volume(s32 vol) {
    f32 f = (f32)vol / 7.0f;
    s32 i;

    set_sound_effect_volume(-1, (s32)(256.0f * f));
    for (i = 1; i < 3; i++) {
        set_stream_channel_max_level(i, (s32)(127.0f * ((f32)vol / 7.0f)));
    }
}

/* Sets the music stream (0) to the music volume (0 to 7) from the OPTIONS menu. It runs when the player changes the
   music volume and when the options are applied at the start of a game.
   Name: worked out from what it does.

   How the games differ: File 2 also sets the sound effects' master volume here.

   Games: File 1 only.
   Versions: Japanese. */
void apply_bgm_volume(s32 vol) {
    set_stream_channel_max_level(0, (s32)(127.0f * ((f32)vol / 7.0f)));
}
#endif

/* Sets the sound effects' master volume ("gain", how loud they play) from the effect volume in the options, and clears
   the room sound records. reset_game_start_state runs it once at start-up.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void apply_saved_effect_gain(void) {
    set_sound_effect_volume(-1, (s32)(256.0f * (gOptions.seVol / 7.0f)));
    clear_all_four_room_sound_work_records();
}

/* Clears the four room sound records (gRoomSounds: each one is a sound placed somewhere in the room, whose volume
   follows the camera; see service_room_sound_spatial), so no old room's sound carries on. Game_ClearAllSubsystems runs
   it when a game is cleared away, and apply_saved_effect_gain at start-up.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void clear_all_four_room_sound_work_records(void) {
    memset(gRoomSounds, 0, sizeof(gRoomSounds));
}
#ifdef VERSION_F2_PAL   /* in the language of the setup screen, else English */
/* Sets up the running options for a new game, as the copy below does for the other releases; the language is the one
   saved from the setup screen.
   Games: File 2 only.
   Versions: The PAL release only. */
void start_session_options(void) {
    Options *o;

    gOptions.language = gSavedOptions[9];
    gOptions.unkF = 1;
    gOptions.halfRate = 1;
    gOptions.unkB5 = 1;
    o = &gOptions;
    if (gOptions.language == 0) {
        o->language = 1;
    }
    o->unk3 = 2;
    o->unk4 = 1;
    o->unk7 = 0;
    o->unk8 = 0;
    o->unk2 = 1;
    o->unk1 = 0;
    o->unk6 = 1;
    o->sound = gSavedOptions[0];
    o->bgmVol = gSavedOptions[1];
    o->seVol = gSavedOptions[2];
    o->buttonType = gSavedOptions[3];
    o->vibration = gSavedOptions[4];
    o->adjustX = gSavedOptions[6];
    o->adjustY = gSavedOptions[7];
    o->brightness = gSavedOptions[5];
    o->unkB = 1;
    clamp_saved_options();
    o->online = 0;
    o->unk18 = 0;
    o->unk19 = 0;
    o->scenario = 0;
    o->room = 0;
    o->roomVariant = 0;
    o->unk20 = 0;
    o->nextRoom = 0;
    o->unk24 = 0;
    o->unk26 = 0;
    o->unk28 = 0;
    o->unk29 = 0;
    o->unk2A = 0;
    o->sessionReady = 0;
    o->unk3B = 0;
    o->scenario = 0xFFFF;
    func_001B6990(0x1B);
    func_001B6990(0x50);
    func_001B6990(0x51);
    func_001B6990(0x54);
    set_screen_adjust(o->adjustX, o->adjustY);
    apply_stereo_mono_option(gOptions.sound);
    apply_se_volume(gOptions.seVol);
    apply_bgm_volume(gOptions.bgmVol);
}
#else

/* Sets up the running options for a new game. It runs at start-up (the boot sequence and reset_game_start_state) and
   when the game's scene is released (release_scene_subsystems). It sets the options the player cannot change (language
   0, half rate on: 30 frames a second, and other values whose uses are not known yet), copies the saved settings in and
   puts them in range, and marks the game offline with no scenario or room yet. Then it applies the screen shift, stereo
   or mono and both volumes.
   Name: worked out from what it does.

   How the games differ: File 2 sets the first six values in another order and sets unkB5 to 1 (File 1: 0).

   Games: Both games.
   Versions: Japanese; not in File 2's PAL release. */
void start_session_options(void) {
#ifdef VERSION_F2_US
    gOptions.unkF = 1;
    gOptions.halfRate = 1;
    gOptions.unkB5 = 1;
    gOptions.language = 1;
    gOptions.unk3 = 1;
    gOptions.unk4 = 1;
#elif defined(VERSION_F1_US)
    gOptions.unkB5 = 0;
    gOptions.unkF = 1;
    gOptions.halfRate = 1;
#ifndef VERSION_F1_US_V2_00
    gOptions.language = 1;
#endif
    gOptions.unk3 = 1;
    gOptions.unk4 = 1;
#elif defined(VERSION_F1_PAL)
    gOptions.unkB5 = 0;
    gOptions.unkF = 1;
    gOptions.unk3 = 2;
    gOptions.halfRate = 1;
    gOptions.unk4 = 1;
#elif defined(VERSION_F2)
    gOptions.language = 0;
    gOptions.unk3 = 0;
    gOptions.unkF = 1;
    gOptions.halfRate = 1;
    gOptions.unkB5 = 1;
    gOptions.unk4 = 1;
#else
    gOptions.unkB5 = 0;
    gOptions.language = 0;
    gOptions.unkF = 1;
    gOptions.halfRate = 1;
    gOptions.unk3 = 0;
    gOptions.unk4 = 1;
#endif
    /* The other fixed values (their uses are not known yet). */
    gOptions.unk7 = 0;
    gOptions.unk8 = 0;
    gOptions.unk2 = 1;
    gOptions.unk1 = 0;
    gOptions.unk6 = 1;
#ifdef VERSION_F1_US_V2_00
    gOptions.language = 1;
#endif
    gOptions.unkB = 1;
    /* The saved settings, put in range. */
    gOptions.sound = gSavedOptions[0];
    gOptions.bgmVol = gSavedOptions[1];
    gOptions.seVol = gSavedOptions[2];
    gOptions.buttonType = gSavedOptions[3];
    gOptions.vibration = gSavedOptions[4];
    gOptions.adjustX = gSavedOptions[6];
    gOptions.adjustY = gSavedOptions[7];
    gOptions.brightness = gSavedOptions[5];
    clamp_saved_options();
    /* Offline, no scenario (0xFFFF, a number no scenario has), room 0, the session not up. */
    gOptions.online = 0;
    gOptions.scenario = 0xFFFF;
    gOptions.unk18 = 0;
    gOptions.unk19 = 0;
    gOptions.room = 0;
    gOptions.roomVariant = 0;
    gOptions.unk20 = 0;
    gOptions.nextRoom = 0;
    gOptions.unk24 = 0;
    gOptions.unk26 = 0;
    gOptions.unk28 = 0;
    gOptions.unk29 = 0;
    gOptions.unk2A = 0;
    gOptions.sessionReady = 0;
    gOptions.unk3B = 0;
    /* Four calls to an empty function (the numbers 27, 80, 81 and 84 go nowhere). */
    func_001B6990(0x1B);
    func_001B6990(0x50);
    func_001B6990(0x51);
#ifndef VERSION_F1_PAL
    func_001B6990(0x54);
#endif
    /* Apply the screen shift, stereo or mono and the volumes. */
    set_screen_adjust(gOptions.adjustX, gOptions.adjustY);
    apply_stereo_mono_option(gOptions.sound);
    apply_se_volume(gOptions.seVol);
    apply_bgm_volume(gOptions.bgmVol);
}
#endif

/* Takes the saved settings into the running options and applies the screen shift, stereo or mono and both volumes. When
   the game runs it: after the OPTIONS menu or a load changes them.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void apply_saved_options(void) {
    gOptions.sound = gSavedOptions[0];
    gOptions.bgmVol = gSavedOptions[1];
    gOptions.seVol = gSavedOptions[2];
    gOptions.buttonType = gSavedOptions[3];
    gOptions.vibration = gSavedOptions[4];
    gOptions.adjustX = gSavedOptions[6];
    gOptions.adjustY = gSavedOptions[7];
    gOptions.brightness = gSavedOptions[5];
    set_screen_adjust(gOptions.adjustX, gOptions.adjustY);
    apply_stereo_mono_option(gOptions.sound);
    apply_se_volume(gOptions.seVol);
    apply_bgm_volume(gOptions.bgmVol);
}

/* Stops the three sound streams (music, voices, other long sounds). The title screen, the COLLECTION, the movies and
   the online front end call it when they leave, so no music carries on into the next screen.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 1 stops only the streams that are playing (status 3); File 2 stops every one that exists
   and also clears its "started" mark.

   Games: Both games.
   Versions: Japanese. */
void stop_three_stream_channels(void) {
#ifdef VERSION_F2
    void **h;
    s32 i = 0;
    void *s;
#else
    s32 i = 0;
    void **h;
#endif

    do {
        h = &gAdxt[i];
#ifdef VERSION_F2
        /* File 2 stops every stream, playing or not */
        if ((s = *h) != NULL) {
            gAdxStreams[i].paused = 0;
            gAdxStreams[i].started = 0;
            ADXT_Pause(s, 0);
            ADXT_Stop(*h);
        }
#else
        if (*h != NULL && ADXT_GetStat(*h) == 3) {
            gAdxStreams[i].paused = 0;
            ADXT_Pause(*h, 0);
            ADXT_Stop(*h);
        }
#endif
        i++;
    } while (i < 3);
}

/* Sets up the three ADX sound streams (stream 0 music, 1 and 2 voices and long sounds). reset_game_start_state runs it
   once at start-up. Each stream gets its volume from the options, its channel count (from the table D_00239F50: 2 for
   stereo streams 0 and 1, 1 for mono stream 2), a work area (memory CRI's library reads the file into) and a handle
   (the number CRI's library knows the stream by). Out: 0; -1 when they were already set up (they are then only
   stopped).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 init_audio_streams(void) {
    s32 i;
    s32 size;
    void **work;
    s8 *nch;
    void **handle;

    /* Already set up: only stop them. */
    if (D_0023BB10 != 0) {
        stop_three_stream_channels();
        return -1;
    }
    for (i = 2; i >= 0; i--) {
        D_0029B050[i] = 0;
    }
    memset(gAdxStreams, 0, sizeof(gAdxStreams));
    /* Mark the memory's current end (so it can be given back later), then set up each stream. */
    push_front_arena_checkpoint(D_0023BB18);
    for (i = 0; i < 3; i++) {
        gAdxStreams[i].paused = 0;
        /* Stream 0 (music) takes the music volume, the others the effect volume. */
        if (i == 0) {
            gAdxStreams[i].vol = gAdxStreams[i].target = gOptions.bgmVol * 127 / 100;
            gAdxStreams[i].fvol = (f32)(gOptions.bgmVol * 127) / 100.0f;
        } else {
            gAdxStreams[i].vol = gAdxStreams[i].target = gOptions.seVol * 127 / 100;
            gAdxStreams[i].fvol = (f32)(gOptions.seVol * 127) / 100.0f;
        }
        gAdxStreams[i].speed = 0;
        /* Code note: the channel count, work area and handle are reached through stored places, as in the original. */
        nch = &gAdxStreams[i].nch;
        *nch = D_00239F50[i];
        /* A stereo stream at 48,000 sound samples a second needs more room than a mono one at 24,000. */
        if (*nch == 2) {
            size = ADXT_WORK_BYTES(*nch, 4, 48000);
        } else {
            size = ADXT_WORK_BYTES(*nch, 3, 24000);
        }
        work = &D_0029B0A8[i];
        *work = (void *)alloc_front_arena_bytes(size);
        handle = (void **)&gAdxt[i];
        /* Make the stream's handle (try until it works); stereo streams read 25 disc sectors (2 KB each) at a time. */
        while ((*handle = ADXT_Create(*nch, *work, size)) == NULL) {
        }
        if (*nch == 2) {
            ADXT_SetReloadSct(*handle, 25);
        }
        /* Recover from read errors by itself; serve the stream 30 times a second. */
        ADXT_SetAutoRcvr(*handle, 2);
        ADXT_SetSvrFreq(*handle, 30);
    }
    D_0023BB10 = 1;
    return 0;
}

/* Pauses stream n (0 music, 1 and 2 voices and long sounds; ADXT is CRI's name for a stream player). The music pauses
   while a message plays, while the room changes and while a cut scene's own sound plays. Always answers 0, which no
   caller uses.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 pause_ADXT_channel(s32 n) {
    gAdxStreams[n].paused = 1;
    ADXT_Pause(gAdxt[n], 1);
    return 0;
}

/* Stops stream n (0 music, 1 and 2 voices and long sounds) and clears its paused mark (File 2 also its "started" mark).
   Messages, the demo scenes and the online front end call it when their sound ends. Always answers 0, which no caller
   uses.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 stop_stream_channel(s32 n) {
    gAdxStreams[n].paused = 0;
#ifdef VERSION_F2
    D_0029B063[n].started = 0;
#endif
    ADXT_Stop(gAdxt[n]);
    return 0;
}

/* Stops stream n and ends its seamless playlist (a list of files CRI's library plays one after another with no gap,
   used for the demo scenes' sound). Messages and the title and demo screens call it when their sound is cut off. The
   check on debug switch 14 (0xE, "streams off") is always passed: that switch is always off in the released game.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Stream_StopChannel(s32 n) {
    if (disabled_feature_query_zero(0xE) == 0) {
        if (gAdxt[n] != NULL) {
            ADXT_ReleaseSeamless(gAdxt[n]);
            ADXT_Stop(gAdxt[n]);
        }
    }
}

/* Sets stream n's volume now and stops any fade. vol is 0 to 127, a share of the stream's loudest level: with a loudest
   level of 100, vol 127 plays at 100 and vol 64 at about 50. The stream starts and fades in this file call it. Always
   answers 0, which no caller uses.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 set_stream_channel_level(s32 n, s32 vol) {
    s32 v;

    v = (s32)(((f32)vol / 127.0f) * (f32)gAdxStreams[n].target) & 0x7F;
    ADXT_SetOutVol(gAdxt[n], gStreamVolumeLevels[v] / 10);
    gAdxStreams[n].vol = v;
    gAdxStreams[n].fvol = v;
    gAdxStreams[n].speed = 0.0f;
    return 0;
}

/* Makes the next start of stream n wait: the file loads but does not play until release_stream_start_wait. The stream
   starts in this file use it so a scene's sound starts at the same moment as its picture.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void arm_stream_start_wait(s32 n) {
    gAdxStreams[n].wait = 1;
    ADXT_SetWaitPlayStart(gAdxt[n], gAdxStreams[n].wait);
    gAdxStreams[n].started = 0;
}

/* Lets stream n play, at loudest x loudest / 127: it gives set_stream_channel_level the stream's loudest level (0 to
   127), and that function reads its number as a share of 127 of that same level, so only volume 7 plays at full.
   conditionally_release_stream_start_wait calls it when a scene is ready to start its sound.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void release_stream_start_wait(s32 n) {
    gAdxStreams[n].wait = 0;
    ADXT_SetWaitPlayStart(gAdxt[n], gAdxStreams[n].wait);
    set_stream_channel_level(n, gAdxStreams[n].target);
    gAdxStreams[n].started = 0;
}

/* Loads an ADX sound file on stream n and holds it until conditionally_release_stream_start_wait lets it play. The
   scenario intro's music, the demo scenes and the movies use it. In: byId 0: file is a file name in the sound archive
   (the AFS file: one big file that holds many sound files; part 3 of the disc's archives); byId 1: file is a file
   number in archive part ptid (part 0 when ptid is negative). Nothing happens when the name is not found or the stream
   is not set up. The check on debug switch 14 (0xE, "streams off") is always passed: that switch is always off.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void prepare_stream_channel_afs_start(s32 n, s32 byId, s32 file, s32 ptid) {
    s32 fid;
    ADXT *h;

    /* By name: find its number. */
    if (byId == 0) {
        fid = lookup_sound_archive_name((const char *)file);
        if (fid < 0) {
            return;
        }
    }
    h = &gAdxt[n];
    /* Set the level, hold the start, then start the file. */
    if (*h != NULL && disabled_feature_query_zero(0xE) == 0) {
        set_stream_channel_level(n, gAdxStreams[n].target);
        arm_stream_start_wait(n);
        if (byId == 1) {
            if (ptid < 0) {
                ADXT_StartAfs(*h, 0, file);
            } else {
                ADXT_StartAfs(*h, ptid, file);
            }
        } else {
            ADXT_StartAfs(*h, 3, fid);
        }
        gAdxStreams[n].started = 1;
        ADXT_Pause(*h, 0);
    }
}

/* Says whether stream n has loaded enough to start: 1 yes, or nothing to wait for; 0 not yet (CRI's answer). The
   scenario intro, messages and demo scenes ask it each frame before they let their sound play.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 query_stream_channel_start_ready(s32 n) {
    if (disabled_feature_query_zero(0xE) != 0) {
        return 1;
    }
    if (gAdxt[n] == NULL) {
        return 1;
    }
    if (gAdxStreams[n].started == 0) {
        return 1;
    }
    return ADXT_IsReadyPlayStart(gAdxt[n]);
}

/* Lets stream n play when it exists (see release_stream_start_wait). The scenario intro, messages and title movies call
   it once the stream is ready. The check on debug switch 14 (0xE, "streams off") is always passed: that switch is
   always off.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void conditionally_release_stream_start_wait(s32 n) {
    if (disabled_feature_query_zero(0xE) == 0 && gAdxt[n] != NULL) {
        release_stream_start_wait(n);
    }
}

/* Adds a sound file, by name, to the end of stream slot's seamless playlist (a list of files CRI's library plays one
   after another with no gap). The file comes from the sound archive (part 3 of the disc's archives; AFS is CRI's
   archive format). select_demo_streams_for_messages uses it to line up a scene's sound. Nothing happens when the name
   is not found. The check on debug switch 14 (0xE, "streams off") is always passed: that switch is always off.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void select_stream_backend_afs_entry_by_name(s32 slot, const char *name) {
    void **h;
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        h = &gAdxt[slot];
        if (*h != NULL) {
            fid = lookup_sound_archive_name(name);
            if (fid >= 0) {
                ADXT_EntryAfs(*h, 3, fid);
            }
        }
    }
}

/* Starts a fade ("ramp") of stream n's volume to limit (at most its loudest level) over the given number of frames (30
   a second: 60 frames is 2 seconds). service_stream_volume_ramps runs the fade each frame. Menus and scenes use it to
   fade their music in or out.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void configure_stream_channel_level_ramp(s32 n, s32 limit, s32 frames) {
    if (gAdxStreams[n].target < limit) {
        limit = gAdxStreams[n].target;
    }
    gAdxStreams[n].speed = ((f32)limit - gAdxStreams[n].fvol) / (f32)frames;
    gAdxStreams[n].limit = limit;
}

/* Says whether stream n is fading: 1 yes, 0 no. service_room_sound_spatial asks it so a room sound does not fight a
   fade.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 test_stream_channel_ramp_nonzero(s32 n) {
    if (gAdxStreams[n].speed == 0.0f) {
        return 0;
    }
    return 1;
}

/* Gives the game's session mode, a number kept in the options: 0 offline, 1 online. The session functions in this file
   also check for 2 and 3, but no code we know sets them. Nearly every part of the game asks it to choose between the
   offline and online ways of doing a thing.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 get_session_mode_byte(void) {
    return gOptions.online;
}

/* Says whether a game session is running: 1 yes, 0 no. It reads gOptions.unk3B, which the game mode program sets: the
   offline program sets 2 when its session starts and 0 when it ends (1 is not set by any code we have read). The player
   actions and the online messages ask it before they act.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 is_session_submode_1_or_2(void) {
    s8 x = gOptions.unk3B;

    if (x == 1 || x == 2) {
        return 1;
    }
    return 0;
}

// src: PAL-SERVER 0x001A8730 GUESS (confidence: medium)
/* Says whether the game is offline (SINGLE.BIN loaded): 1 offline, 0 online. Nearly every part of the game asks it to
   choose between the offline and online ways of doing a thing.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
s32 is_session_offline(void) {
    return get_session_mode_byte() == 0;
}

/* Says whether character o is played on this console: offline the first character (the others are computer partners),
   online our own player. 1 yes, 0 no; 0 for anything not a player. The player actions call it so only this console's
   own player reacts to the controller and sends updates.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 is_locally_controlled_actor(DrawObjFull *o) {
    if (o->type != ACTOR_TYPE_PLAYER) {
        return 0;
    }
    if (is_session_offline() == 1) {
        if (o->kind == 0) {
            return 1;
        }
    } else if (gGame.playerNo == o->kind) {
        return 1;
    }
    return 0;
}

/* Says whether character o is an offline partner (a player character other than the first, while offline; mode 0 is
   offline). 1 yes, 0 no. The game program's collision code asks it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 is_secondary_actor_in_mode_zero(DrawObjFull *o) {
    if (o->type != ACTOR_TYPE_PLAYER) {
        return 0;
    }
    if (is_session_offline() == 1) {
        if (o->kind != 0) {
            return 1;
        }
    }
    return 0;
}

/* Frees the doors characters were waiting at. A byte for each character in the room record (D_00470090, byte 0x6D35 on)
   says a door release is waiting; for each one set, it calls the game program's Door_ReleaseForPlayer (func_00540750),
   so that door is no longer marked in use, then clears the byte. Offline it does this for every character, online only
   for our own player. GamePhase_PlayMessage runs it when a message or scene starts.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void run_pending_player_resets(void) {
    u32 i;
    u8 k;

    if (is_session_offline() == 1) {
        for (i = 0; i < gCharacterCount; i++) {
            if (((PendAt *)(D_00470090 + i))->pend != 0) {
                func_00540750(&gPlayers[i]);
                ((PendAt *)(D_00470090 + i))->pend = 0;
            }
        }
        return;
    }
    k = gGame.playerNo;
    if (D_00476DC5[k] != 0) {
        func_00540750(&gPlayers[k]);
        D_00476DC5[gGame.playerNo] = 0;
    }
}

/* Sends a message to the other players through the loaded game mode program: SINGLE.BIN offline, NETAQ.BIN online.
   Session modes 2 and 3 (no code we know sets them) send nothing. The characters, enemies and items call it to keep
   every console in step.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Session_SendMessage(s32 to, void *msg, s32 kind, s32 a3) {
    switch (get_session_mode_byte()) {
    case 0:
        func_00821170(to, msg, kind, a3);
        break;
    case 1:
#ifndef VERSION_F1_PAL
        func_00820860(to, msg, kind, a3);
#endif
        break;
    case 2:
    case 3:
        break;
    }
}

/* Tells the game mode program that this console's player is leaving its room. It passes the player number and two zeros
   to the program's leave-room function (offline func_00821B10, online func_008212F0). The door actions and the player
   dying or collapsing call it. Session modes 2 and 3 (no code we know sets them) do nothing.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void announce_own_player_left_room(s32 player) {
    switch (get_session_mode_byte()) {
    case 0:
        func_00821B10(player, 0, 0);
        break;
    case 1:
#ifndef VERSION_F1_PAL
        func_008212F0(player, 0, 0);
#endif
        break;
    case 2:
    case 3:
        break;
    }
}

/* Says whether the session is running, from the game mode program: 1 yes, 0 no. Session modes 2 and 3 (no code we know
   sets them) always say yes. The online messages ask it before they send.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 is_session_up(void) {
    switch (get_session_mode_byte()) {
    case 0:
        return func_00821750();
    case 1:
#ifdef VERSION_F1_PAL
        return 1;
#else
        return func_00820F20();
#endif
    case 2:
    case 3:
        break;
    }
    return 1;
}

/* Says whether player i is still in the session, from the game mode program: 1 yes, 0 no. Session modes 2 and 3 (no
   code we know sets them) answer yes only for player 0. The online code asks it to free what a player who left was
   holding.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 is_player_in_session(s32 i) {
    switch (get_session_mode_byte()) {
    case 0:
        return func_00821D00(i);
    case 1:
#ifdef VERSION_F1_PAL
        return 1;
#else
        return func_00821570(i);
#endif
    case 2:
    case 3:
        break;
    }
    return i == 0;
}

/* Gives the first player who is in the given room, or -1 when nobody is, from the game mode program. Session modes 2
   and 3 (no code we know sets them) give player 0 when it is our room, else -1. The enemies ask it so one console runs
   a room's enemies.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 get_first_room_owner(s32 room) {
    switch (get_session_mode_byte()) {
    case 0:
        return func_00821D20(room);
    case 1:
#ifdef VERSION_F1_PAL
        return 0;
#else
        return func_00821590(room);
#endif
    case 2:
    case 3:
        break;
    }
    return gOptions.room == room ? 0 : -1;
}

/* Starts the game mode program's session (offline func_008201D0, online func_00821B50; the name's addresses are where
   the two functions were in an earlier layout). GameTask_Init calls it when a game starts. Session modes 2 and 3 (no
   code we know sets them) do nothing.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void route_session_op_8101D0_or_811BB0(s32 a) {
    switch (get_session_mode_byte()) {
    case 0:
        func_008201D0(a);
        break;
    case 1:
#ifndef VERSION_F1_PAL
        func_00821B50(a);
#endif
        break;
    case 2:
    case 3:
        break;
    }
}

/* Runs the game mode program's start-of-frame step before the game's own (offline func_00820200, not while the map is
   open; online func_00821D60, which reads the other players' messages). GameTask_RunPhase calls it once a frame, once
   the session is up (sessionReady). The name's addresses are where the two functions were in an earlier layout.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void route_session_op_810200_or_811DE0(void) {
    if (gOptions.sessionReady == 0) {
        return;
    }
    switch (get_session_mode_byte()) {
    case 0:
        if (gGame.mapOpen == 0) {
            func_00820200();
        }
        break;
    case 1:
#ifndef VERSION_F1_PAL
        func_00821D60();
#endif
        break;
    case 2:
    case 3:
        break;
    }
}

/* Runs the game mode program's end-of-frame step after the game's own (offline func_00820820, not while the map is
   open; online func_00822760, which sends what the frame collected). GameTask_RunPhase calls it once a frame, once the
   session is up (sessionReady). The name's addresses are where the two functions were in an earlier layout.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void route_session_op_810840_or_812920(void) {
    if (gOptions.sessionReady == 0) {
        return;
    }
    switch (get_session_mode_byte()) {
    case 0:
        if (gGame.mapOpen == 0) {
            func_00820820();
        }
        break;
    case 1:
#ifndef VERSION_F1_PAL
        func_00822760();
#endif
        break;
    case 2:
    case 3:
        break;
    }
}

/* Runs once a room has finished loading (Room_FinishLoading calls it). Online, it calls the online program's
   (NETAQ.BIN) room-loaded step, func_00820F30, which is empty, so nothing happens; offline it does nothing either.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void invoke_overlay_810F40_in_mode1(void) {
#ifdef VERSION_F1_PAL
    get_session_mode_byte();
#else
    if (get_session_mode_byte() == 1) {
        func_00820F30();
    }
#endif
}

/* Tells the game mode program that a player is in the room now (the enter message: the player number and two zeros;
   offline func_00821950, online func_00821130). The player's room start, a character appearing and a received update
   call it. Session modes 2 and 3 (no code we know sets them) do nothing.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void route_session_op_two_zero_args(u8 player) {
    switch (get_session_mode_byte()) {
    case 0:
        func_00821950(player, 0, 0);
        break;
    case 1:
#ifndef VERSION_F1_PAL
        func_00821130(player, 0, 0);
#endif
        break;
    case 2:
    case 3:
        break;
    }
}

/* Ends the session as the scenario ends: the game phases call it just before the scenario's end (time up, a session
   error, a request to leave, or the scenario finishing). Offline it runs the offline program's SaveNetFile_init (its
   name in SINGLE.BIN's symbols, func_00820AA0); online it leaves the session through the network library's plain exit
   and clears the "session ready" marks (func_008229C0). The two other session modes (2 and 3) do nothing.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void route_session_op_810AC0_or_812B80(void) {
    switch (get_session_mode_byte()) {
    case 0:
        func_00820AA0();
        break;
    case 1:
#ifndef VERSION_F1_PAL
        func_008229C0();
#endif
        break;
    case 2:
    case 3:
        break;
    }
}

/* Unpauses every stream that is set up ("nonnull": it has a handle). The opening movie and Movie_StopAndSilence call it
   when a movie ends, so the music carries on.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void unpause_three_nonnull_stream_channels(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (gAdxt[i] != NULL) {
            ADXT_Pause(gAdxt[i], 0);
        }
    }
}

/* Runs the streams' volume fades, one frame of each. service_after_frame runs it once a frame (30 a second). It also
   notes whether any stream is still getting a file ready (gOptions.adxBusy) and then lets CRI's library do its own work
   for the frame (reading the files from the disc and decoding them).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void service_stream_volume_ramps(void) {
    s32 i;
    s32 j;
    void **h;
    f32 v;
    s32 stat;
    s32 vol;
    f32 *speed;
    f32 *fvol;
    AdxStream *s;

    /* Busy when a stream's status is 1 or 2 (CRI's numbers: reading the file's header, getting ready to play). */
    gOptions.adxBusy = 0;
    i = 0;
    if (disabled_feature_query_zero(0xE) == 0) {
        for (j = 0, h = gAdxt; j < 3; j++, h++) {
            if (h != NULL) {
                stat = ADXT_GetStat(*h);
                if (stat == 1 || stat == 2) {
                    gOptions.adxBusy = 1;
                    break;
                }
            }
        }
        i = 0;
    }
    /* Each stream that is fading and not paused. */
    for (i = 0; i < 3; i++) {
        s = &gAdxStreams[i];
        /* Code note: the speed and volume are written through stored places set here, as in the original. */
        if (s->paused == 0 && *(speed = &s->speed) != 0.0f) {
            /* One frame of the fade, not below 0 and not above the loudest level. */
            v = s->fvol + s->speed;
            fvol = &s->fvol;
            if (v < 0.0f) {
                v = 0.0f;
            }
            vol = (v / 127.0f) * s->target;
            if (s->target < vol) {
                vol = s->target;
                v = s->target;
            }
            /* Send a changed level to the stream. */
            if (vol != s->vol) {
                ADXT_SetOutVol(gAdxt[i], gStreamVolumeLevels[vol & 0x7F] / 10);
            }
            s->vol = vol;
            *fvol = v;
            /* The fade has reached its end: stop it. */
            if ((s->vol >= s->limit && *speed > 0.0f) || (s->vol <= s->limit && *speed < 0.0f)) {
                *speed = 0.0f;
            }
        }
    }
    /* Let CRI's library do its work for the frame. */
    ADXM_ExecMain();
}

/* Gives a random number (0 to 65,362). In: which: 0 the game's seed as it is, 1 the next number from the second
   generator, 2 the random byte the game keeps (gRandomByte), 3 the next number from the game's generator. A generator
   is a stored number (its seed) that is changed into the next one each time: x * 176, kept below 65,363 (0 counts as
   1). The enemies, items and mini-games call it to vary what they do.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u16 random_number(s32 which) {
    u32 x;

    switch (which) {
    case 0:
        return gRandomSeed;
    case 1:
        x = gRandomSeed2;
        if (x == 0) {
            x = 1;
        }
        x = (x * 176) % 0xFF53u;
        gRandomSeed2 = x;
        return x;
    case 2:
        return gRandomByte;
    case 3:
        x = gRandomSeed;
        if (x == 0) {
            x = 1;
        }
        x = (x * 176) % 0xFF53u;
        gRandomSeed = x;
        return x;
    }
    return 0;
}

/* Tells what stream n is doing. In: what: 0 its status (CRI's numbers: 0 stopped, 1 and 2 getting ready, 3 playing, 5
   finished), 1 its volume (0 to 127), 2 its pan (how far left or right it plays), 3 CRI's error number, 4 whether it is
   paused (1 yes). The music and voice starts ask it before they start a stream.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 query_stream_channel(s32 n, s32 what) {
    s32 r = 0;

    switch (what) {
    case 0:
        r = ADXT_GetStat(gAdxt[n]);
        break;
    case 1:
        r = gAdxStreams[n].vol;
        break;
    case 2:
        r = ADXT_GetOutPan(gAdxt[n], 0);
        break;
    case 3:
        r = ADXT_GetErrCode(gAdxt[n]);
        break;
    case 4:
        r = gAdxStreams[n].paused;
        break;
    }
    return r;
}

#ifdef VERSION_F2   /* File 2's callers go through its wrapper (not_sorted_yet/stubs_f2.c) */
s32 func_001B98E0(s32 n, s32 fid, s32 ptid);
#define start_ADXT_archive_member func_001B98E0
#endif

/* Plays music bgm on stream n. When it is already the stream's music and paused, it fades it back in over 60 frames (2
   seconds) instead of starting it again. In: c, the part of the disc's archives the music file is in. Out: 1 when it
   faded the music back in, else 0. The menus, the lobby and the room sounds call it to start their music.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 request_stream_or_prior_transition(s32 n, s32 bgm, s32 c) {
    s32 r;
    /* Code note: the music number is read into a local first, as in the original. */
    s32 cur = D_0048BFB4[n];

    /* New music: start it. */
    if (cur != bgm) {
        D_0048BFB4[n] = bgm;
        start_ADXT_archive_member(n, bgm, c);
    } else if (query_stream_channel(n, 4) != 0) {
        /* The same music, paused: start it again when it stopped (status 0 or 5), else unpause it and fade it in. */
        r = query_stream_channel(n, 0);
        if (r == 0 || r == 5) {
            start_ADXT_archive_member(n, bgm, c);
        } else {
            /* Paused but not stopped: unpause it and fade it in over 60 frames (2 seconds). */
            restore_channel_level_and_unpause(n);
            configure_stream_channel_level_ramp(n, 0x7F, 0x3C);
            return 1;
        }
    } else {
        /* The same music, not paused: start it again. */
        start_ADXT_archive_member(n, bgm, c);
    }
    return 0;
}

#ifdef VERSION_F2   /* the function itself; File 2's name for it */
#undef start_ADXT_archive_member
#define start_ADXT_archive_member f2_func_001AD420
#endif

/* Starts file fid of archive part ptid (part 0 when negative) on stream n, at loudest x loudest / 127: it gives
   set_stream_channel_level the stream's loudest level (0 to 127), and that function reads its number as a share of 127
   of that same level, so only volume 7 plays at full. The COLLECTION, the results screen and the online lobby use it to
   start their music. It would do nothing while debug switch 14 (0xE, streams off) is on, or for stream 0 while switch
   10 (0xA, music off) is; both switches are always off. Always answers 0, which no caller uses.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 start_ADXT_archive_member(s32 n, s32 fid, s32 ptid) {
    ADXT *h;

    if (disabled_feature_query_zero(0xE) != 0) {
        return 0;
    }
    if (disabled_feature_query_zero(0xA) != 0 && n == 0) {
        return 0;
    }
    set_stream_channel_level(n, gAdxStreams[n].target);
    if (ptid < 0) {
        h = &gAdxt[n];
        ADXT_StartAfs(*h, 0, fid);
    } else {
        h = &gAdxt[n];
        ADXT_StartAfs(*h, ptid, fid);
    }
    ADXT_Pause(*h, 0);
    gAdxStreams[n].paused = 0;
    return 0;
}

/* Starts stream n on the named file from the sound archive (an AFS file, CRI's archive format; part 3 of the disc's
   archives), at loudest x loudest / 127: it gives set_stream_channel_level the stream's loudest level (0 to 127), and
   that function reads its number as a share of 127 of that same level, so only volume 7 plays at full. The message
   commands and the movies use it. Nothing happens when the name is not found. It would do nothing while debug switch 14
   (0xE, streams off) is on, or for stream 0 while switch 10 (0xA, music off) is; both are always off. Always answers 0,
   which no caller uses.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 start_named_AFS_member(s32 n, const char *name) {
    s32 fid = lookup_sound_archive_name(name);
    ADXT *h;

    if (fid < 0) {
        return 0;
    }
    if (disabled_feature_query_zero(0xE) != 0) {
        return 0;
    }
    if (disabled_feature_query_zero(0xA) != 0 && n == 0) {
        return 0;
    }
    set_stream_channel_level(n, gStreamChannelTargets[n].target);
    h = &gAdxt[n];
    ADXT_StartAfs(*h, 3, fid);
    ADXT_Pause(*h, 0);
    return 0;
}

/* Plays voice clip id for character o on stream 2, at the volume its distance from the camera gives (the second of the
   sound falloff tables, D_00217084, which says how a sound fades with distance). Players use their own voice archive
   (archive part 5 + the character's number in the call below), others archive 5. The second argument is not used.
   Speech_Update and the character voice calls run it when a character speaks. Out: 0, or -1 when there is no clip, no
   archive loaded or the stream is still getting ready.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 request_actor_voice_stream(DrawObjFull *o, s32 unused, s32 id) {
    s32 vol;
    s32 pan;
    s32 c;
    s32 c2;

    if (id < 0) {
        return -1;
    }
    /* The voice archive: the player's own, else 5; none loaded: no voice. */
    c = 5;
    if (o->type == ACTOR_TYPE_PLAYER) {
        c = o->kind;
    }
    if (gGame.unkA1[c] == 0) {
        return -1;
    }
    /* Stream 2 still getting ready: no voice. */
    c2 = query_stream_channel(2, 0);
    if (c2 == 1 || c2 == 2) {
        return -1;
    }
    /* Start it; out of hearing range: silent. */
    if (request_stream_or_prior_transition(2, id, c + 5) == 0) {
        if (compute_placed_sound_volume_pan(o->pos, D_00217084[0], &vol, &pan) == 0) {
            set_stream_channel_level(2, 0);
            return 0;
        }
        set_stream_channel_level(2, vol);
    }
    return 0;
}

/* Clears the five marks that say which voice archives are loaded (one byte each, in SUBMAIN.BIN), so the next scene
   loads its own. The COLLECTION clears them when it starts.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void clear_voice_archive_slot_bytes(void) {
    D_48C001[0] = 0;
    D_48C002[0] = 0;
    D_48C003[0] = 0;
    D_48C004[0] = 0;
    D_48C005[0] = 0;
}

/* Starts the music file "E3-Bio_Mix.adx" (D_00231B18: a mix made for the E3 trade show, by its name) on the music
   stream, held until conditionally_release_stream_start_wait lets it play. GamePhase_ScenarioIntro calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void start_owned_e3_mix_adx_on_channel_zero(void) {
    s32 fid;

    if (gAdxt[0] == NULL) {
        return;
    }
    set_stream_channel_level(0, gAdxStreams[0].target);
    arm_stream_start_wait(0);
    gAdxStreams[0].started = 1;
    ADXT_Pause(gAdxt[0], 0);
    fid = lookup_sound_archive_name(D_00231B18);
    if (fid != -1) {
        ADXT_StartAfs(gAdxt[0], 3, fid);
    }
}

/* Loads player's voice archive: kind is the character's voice set (the archive "vo001<kind>.afs"); it notes kind + 1
   for the player when it loaded, else 0. Only players 0 to 4. The name it builds is not used. Scenario_LoadAllResources
   runs it when a scenario loads.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void load_voice_archive_slot(s32 player, s32 kind) {
    char name[256];

    if (player < 5) {
        sprintf(name, D_00231FB0, kind);
        if (request_voice_archive_member(player, kind) != 0) {
            gGame.unkA1[player] = kind + 1;
            return;
        }
        gGame.unkA1[player] = 0;
    }
}

/* Gives character obj the controller (pad) number pad. Players_AssignPads and the lobby's avatar set-up call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_object_pad(DrawObjFull *obj, s8 pad) {
    gCharacterPads[obj->kind] = pad;
}

/* Gives each active character a controller, in order, from the connected pads. Scenario_LoadAllResources runs it when a
   scenario loads.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Players_AssignPads(void) {
    s8 pad;
    s8 n;
    DrawObjFull *obj;

    for (pad = 0, n = 0; pad < gPlayerCount; pad++) {
        if (is_pad_connected(pad) == 1) {
            obj = &gPlayers[n];
            if (obj->active != 0) {
                n++;
                set_object_pad(obj, pad);
            }
        }
    }
}

/* Works out how a sound at pos sounds from the camera. It writes vol, from tbl (one entry for each 300 game units of
   distance, eased between), and pan (0 far left to 127 far right, 63, 0x3F, the middle) from where pos is across the
   screen. It answers 1, or 0 when the sound is 4800 game units or more away or silent. The room sounds, the voices and
   the moving sounds call it each frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 compute_placed_sound_volume_pan(f32 *pos, s32 *tbl, s32 *vol, s32 *pan) {
    f32 d;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 p;
    s32 i;
    s32 v;
    f32 scr[4];
    Mat44 m;
    f32 inv[16];

    /* The camera's place, and the distance to the sound. */
    flmatInvert(inv, gViewMatrix);
    dx = pos[0] - inv[12];
    dy = pos[1] - inv[13];
    dz = pos[2] - inv[14];
    d = Math_SafeSqrt(dx * dx + dy * dy + dz * dz);
    p = 0x3F;
    *pan = p;
    *vol = 0;
    if (!(d < 4800.0f)) {
        return 0;
    }
    /* Very close: full volume (table entry 0), pan in the middle. */
    if (d <= 100.0f) {
        v = tbl[0];
    } else {
        /* Else find where the sound is on screen (0 to 640 across; behind the camera: mirrored). */
        flmatInit((f32 *)&m);
        flSetRenderState(RS_MTX_SLOT(0), (u32)&m);
        flvecrRotTransPers(scr, pos);
        if (scr[0] < 0.0f) {
            scr[0] = 0.0f;
        }
        if (!(scr[0] <= 640.0f)) {
            scr[0] = 640.0f;
        }
        if (scr[3] < 0.0f) {
            scr[0] = 640.0f - scr[0];
        }
        p = scr[0] / D_00239CFC;
        /* The volume eased between the table's two entries around the distance. */
        i = flFloor(d / 300.0f);
        v = tbl[i] - (s32)((d - 300.0f * i) / 300.0f * (tbl[i] - tbl[i + 1]));
        if (v == 0) {
            return 0;
        }
    }
    *vol = v;
    *pan = p;
    return 1;
}

#ifdef VERSION_F2   /* the stream that positioned sounds play on, and File 2's names */
#define ROOM_SOUND_STREAM 0
#define service_room_sound_spatial f2_func_001B9240
#else
#define ROOM_SOUND_STREAM 1
#endif

/* Runs one sound placed in the room: starts it, then each frame follows the camera's distance and side, easing the
   volume and pan over 4 frames (about an eighth of a second). A sound effect plays through sound bank 2 (a set of sound
   effects loaded together), music on the room sound stream. Step 0 starts it; step 1 runs every frame after. The
   sound's kind (unk38) picks its falloff table, through the list D_00239F90. The room sound list runs it each frame
   (reserve_room_sound_record sets it up; a table entry in cri_sdk_tables_f1.c names it).
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: the room sound stream is stream 1 in File 1 and stream 0 in File 2.

   Games: Both games.
   Versions: Japanese. */
void service_room_sound_spatial(PlacedSound *s) {
    s32 k = D_00239F90[s->unk38];
    s32 r;
    s32 changed;
    s32 vol;
    s32 pan;

    switch (s->state) {
    case 0:
        /* Step 0: start the sound at its volume and pan. */
        s->state++;
        r = compute_placed_sound_volume_pan(s->pos, gSoundFalloffTables[k], &s->vol, &s->pan);
        s->curVol = s->vol;
        s->curPan = s->pan;
        if (s->kind == 0) {
            play_bank_sound(2, s->id, 0, s->vol, s->pan, -1, 0);
            change_bank_sound(2, s->id, 0, s->vol, s->pan, 0x2000);
        } else if (request_stream_or_prior_transition(ROOM_SOUND_STREAM, s->id, 4) == 0) {
            if (r == 0) {
                set_stream_channel_level(ROOM_SOUND_STREAM, 0);
            } else {
                set_stream_channel_level(ROOM_SOUND_STREAM, s->vol);
            }
        }
        /* Runs on into step 1. */
        s->tVol = 4;
    case 1:
        /* Step 1, every frame: a new volume or pan starts a 4-frame ease. */
        compute_placed_sound_volume_pan(s->pos, gSoundFalloffTables[k], &vol, &pan);
        if (s->vol != vol) {
            s->stepVol = (vol - s->curVol) / 4.0f;
            s->vol = vol;
            s->tVol = 4;
        }
        if (s->pan != pan) {
            s->stepPan = (pan - s->curPan) / 4.0f;
            s->pan = pan;
            s->tPan = 4;
        }
        /* One frame of each ease. */
        changed = 0;
        if (s->tVol != 0) {
            if (--s->tVol == 0) {
                s->curVol = s->vol;
            } else {
                s->curVol = s->curVol + s->stepVol;
            }
            changed = 1;
        }
        if (s->tPan != 0) {
            if (--s->tPan == 0) {
                s->curPan = s->pan;
            } else {
                s->curPan = s->curPan + s->stepPan;
            }
            changed = 1;
        }
        /* Send the change (not while the stream is fading). */
        if (changed) {
            if (s->kind == 0) {
                change_bank_sound(2, s->id, 0, s->curVol, s->curPan, 0x2000);
            } else if (test_stream_channel_ramp_nonzero(ROOM_SOUND_STREAM) == 0) {
                set_stream_channel_level(ROOM_SOUND_STREAM, s->curVol);
            }
        }
        break;
    }
}

/* Sets stream n to its current level again (passed as a share of 127 of its loudest level, so it can come out quieter)
   and unpauses it. Messages and scenes call it to let paused music carry on. Always answers 0, which no caller uses.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 restore_channel_level_and_unpause(s32 n) {
    set_stream_channel_level(n, D_0029B064[n].vol);
    gAdxStreams[n].paused = 0;
    ADXT_Pause(gAdxt[n], 0);
    return 0;
}

/* Tells the game mode program that a player (0 to 3) is leaving its room. Offline it calls the same function as
   announce_own_player_left_room (func_00821B10); online it calls another one (func_00821400) that takes any player, not
   just our own. Player_BecomeZombie calls it when a player turns into a zombie. Session modes 2 and 3 (no code we know
   sets them) do nothing.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void announce_player_left_room(s32 player) {
    switch (get_session_mode_byte()) {
    case 0:
        func_00821B10(player, 0, 0);
        break;
    case 1:
#ifndef VERSION_F1_PAL
        func_00821400(player, 0, 0);
#endif
        break;
    case 2:
    case 3:
        break;
    }
}

/* Says whether player is the first player in their room (the room's owner, whose console runs the room), from the game
   mode program: 1 yes, 0 no. Session modes 2 and 3 (no code we know sets them) answer 1. Hits and health changes ask it
   so only one console applies them.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 test_first_room_owner_by_session_mode(s32 player) {
    switch (get_session_mode_byte()) {
    case 0:
        return func_00821C30(player);
    case 1:
#ifdef VERSION_F1_PAL
        return 1;
#else
        return func_008214A0(player);
#endif
    case 2:
    case 3:
    default:
        return 1;
    }
}

/* Says whether player is in the current room, from the game mode program: 1 yes, 0 no. Session modes 2 and 3 (no code
   we know sets them) answer 1. The inventory screen and the player list ask it. (The name says "owner"; the code only
   checks the room.)
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 test_any_room_owner_by_session_mode(s32 player) {
    switch (get_session_mode_byte()) {
    case 0:
        return func_00821C80(player);
    case 1:
#ifdef VERSION_F1_PAL
        return 0;
#else
        return func_008214F0(player);
#endif
    case 2:
    case 3:
    default:
        return 1;
    }
}

/* Copies the settings the save keeps (sound, volumes, buttons, vibration, brightness, screen shift) from the running
   options into gSavedOptions, ready to be saved. update_options_screen calls it when the player leaves the OPTIONS
   screen.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Options_CopyToSave(void) {
    u8 a = gOptions.sound;
    u8 b = gOptions.bgmVol;
    u8 c = gOptions.seVol;
    u8 d = gOptions.buttonType;
    u8 e = gOptions.vibration;
    s8 f = gOptions.adjustX;

    gSavedOptions[0] = a;
    gSavedOptions[1] = b;
    gSavedOptions[2] = c;
    gSavedOptions[3] = d;
    gSavedOptions[4] = e;
    gSavedOptions[6] = f;
    gSavedOptions[7] = gOptions.adjustY;
    gSavedOptions[5] = gOptions.brightness;
#ifdef VERSION_F1_PAL
    gSavedOptions[8] = gOptions.language;
#endif
}

/* Starts stream n's seamless playlist (a list of files CRI's library plays one after another with no gap) from its
   first file, at loudest x loudest / 127: it gives set_stream_channel_level the stream's loudest level (0 to 127), and
   that function reads its number as a share of 127 of that same level, so only volume 7 plays at full. The demo scenes
   and messages call it once their files are lined up. The check on debug switch 14 (0xE, streams off) is always passed:
   that switch is always off.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void restart_stream_backend(s32 n) {
    void **h;

    if (disabled_feature_query_zero(0xE) == 0) {
        h = &gAdxt[n];
        if (*h != NULL) {
            ADXT_GetNumFiles(*h);
            ADXT_SetSeamlessLp(*h, 0);
            ADXT_StartSeamless(*h);
            set_stream_channel_level(n, gStreamChannelTargets[n].target);
        }
    }
}
