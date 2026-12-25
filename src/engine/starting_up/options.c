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

/* Puts each option back in range after loading a save, so a damaged save cannot break the game: a button layout past 5,
   a volume past 7, a screen shift past 10 either way or a brightness outside 0x38 to 0xA4 goes back to its default.
   Vibration and sound keep only their lowest bit.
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
    if (o->adjustX < -10 || o->adjustX > 10) {
        o->adjustX = 0;
    }
    if (o->adjustY < -10 || o->adjustY > 10) {
        o->adjustY = 0;
    }
    if (o->brightness < 0x38 || o->brightness > 0xA4) {
        o->brightness = 0x80;
    }
}

/* Puts the settings the save keeps back to their defaults (D_00231B30: stereo, both volumes 7, button layout 0,
   vibration on, brightness 0x80, no screen shift).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void reset_saved_settings(void) {
    memset(gSavedOptions, 0, sizeof(gSavedOptions));
    memcpy(gSavedOptions, D_00231B30, sizeof(gSavedOptions));
    func_001B6970();
}

/* Does nothing (left empty in the release).
   Games: Both games.
   Versions: Japanese. */
void func_001B6970(void) {
}

#ifdef VERSION_F2
#define func_001B6990 func_001B7A80
void func_001B7A80(s32 id);
#else
/* Does nothing (File 1's copy; File 2 has it in not_sorted_yet/stubs_f2.c as func_001B7A80).
   Games: File 1 only.
   Versions: Japanese. */
void func_001B6990(s32 id) {
}
#endif

/* Keeps the screen shift for the display: x as given, y made even (its lowest bit cleared).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void store_screen_adjust(s32 x, s32 y) {
    D_0028216C[0] = x;
    D_00282170[0] = y & ~1;
}

/* Moves the picture by the screen shift from the OPTIONS menu (x, y); it passes them to store_screen_adjust.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_screen_adjust(s32 x, s32 y) {
    store_screen_adjust(x, y);
}

/* Sets the sound effects' volume: the master volume (ch -1) or one channel's. Volume 0 mutes all sound; a later volume
   above 0 unmutes it. Out: the sound driver's answer, -1 when it failed.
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

/* Sets the sound driver to stereo (mono 0) or mono (mono 1).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void queue_sdr_toggle_command_42(s32 mono) {
    SdrSetOutputMode(mono ^ 1);
}

/* Sets the music streams to mono (1) or stereo (0). Out: 0. The original never touches the argument before the call, so
   the switch does reach the library.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 forward_stream_parameter_and_return_zero(s32 mono) {
    ADXT_SetOutputMono(mono);
    return 0;
}

/* Applies the OPTIONS menu's stereo or mono setting to the sound effects and to the streams.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void apply_stereo_mono_option(s32 sound) {
    queue_sdr_toggle_command_42(sound);
    forward_stream_parameter_and_return_zero(sound);
}

/* Sets stream n's loudest level (vol 0 to 127, through the volume table gStreamVolumeLevels, in tenths of a decibel)
   and lowers its current level to it when it is above. Out: 0.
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
/* Sets the voice and sound streams (1 and 2) to the sound effect volume (0 to 7) from the OPTIONS menu.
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

/* Sets the music volume (0 to 7) from the OPTIONS menu: the music stream (0) and the sound effects' master volume.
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
   streams (1 and 2).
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

/* Sets the music stream (0) to the music volume (0 to 7) from the OPTIONS menu.
   Name: worked out from what it does.

   How the games differ: File 2 also sets the sound effects' master volume here.

   Games: File 1 only.
   Versions: Japanese. */
void apply_bgm_volume(s32 vol) {
    set_stream_channel_max_level(0, (s32)(127.0f * ((f32)vol / 7.0f)));
}
#endif

/* Sets the sound effects' master volume from the effect volume in the options, and clears the room sound records.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void apply_saved_effect_gain(void) {
    set_sound_effect_volume(-1, (s32)(256.0f * (gOptions.seVol / 7.0f)));
    clear_all_four_room_sound_work_records();
}

/* Clears the four room sound records (the sounds placed in the room, gRoomSounds).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void clear_all_four_room_sound_work_records(void) {
    memset(gRoomSounds, 0, sizeof(gRoomSounds));
}

/* Sets up the running options for a new game. When the game runs it: at the start of a game. It sets the fixed values,
   copies the saved settings in, puts them in range, and marks the game offline with no scenario or room yet. Then it
   applies the screen shift, stereo or mono and both volumes.
   Name: worked out from what it does.

   How the games differ: File 2 sets the first six values in another order and sets unkB5 to 1 (File 1: 0).

   Games: Both games.
   Versions: Japanese. */
void start_session_options(void) {
#ifdef VERSION_F2   /* match: File 2 sets these in another order */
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
    /* The other fixed values. */
    gOptions.unk7 = 0;
    gOptions.unk8 = 0;
    gOptions.unk2 = 1;
    gOptions.unk1 = 0;
    gOptions.unk6 = 1;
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
    /* Offline, no scenario (0xFFFF), room 0, the session not up. */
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
    /* Four calls that do nothing. */
    func_001B6990(0x1B);
    func_001B6990(0x50);
    func_001B6990(0x51);
    func_001B6990(0x54);
    /* Apply the screen shift, stereo or mono and the volumes. */
    set_screen_adjust(gOptions.adjustX, gOptions.adjustY);
    apply_stereo_mono_option(gOptions.sound);
    apply_se_volume(gOptions.seVol);
    apply_bgm_volume(gOptions.bgmVol);
}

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

/* Stops the three sound streams (music, voices, sounds).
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

/* Sets up the three ADX sound streams. When the game runs it: at start-up and when a game starts. Each stream gets its
   volume from the options, its channel count (D_00239F50: 2 stereo, 1 mono), a work area and a handle from CRI's
   library. Out: 0; -1 when they were already set up (they are then only stopped).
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
    /* Mark the memory, then set up each stream. */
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
        /* match: the channel count, work area and handle are read through pointers, as the original keeps them */
        nch = &gAdxStreams[i].nch;
        *nch = D_00239F50[i];
        /* A stereo stream at 48,000 a second needs more room than a mono one at 24,000. */
        if (*nch == 2) {
            size = ADXT_WORK_BYTES(*nch, 4, 48000);
        } else {
            size = ADXT_WORK_BYTES(*nch, 3, 24000);
        }
        work = &D_0029B0A8[i];
        *work = (void *)alloc_front_arena_bytes(size);
        handle = (void **)&gAdxt[i];
        /* Make the stream's handle (try until it works); stereo streams read 25 sectors at a time. */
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

/* Pauses stream n. Out: 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 pause_ADXT_channel(s32 n) {
    gAdxStreams[n].paused = 1;
    ADXT_Pause(gAdxt[n], 1);
    return 0;
}

/* Stops stream n and clears its paused mark (File 2 also its "started" mark). Out: 0.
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

/* Ends stream n's seamless playlist and stops it (not while debug switch 0xE, streams off, is on; always off).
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

/* Sets stream n's volume now and stops any fade. In: vol, 0 to 127, a share of the stream's loudest level. Out: 0.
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

/* Makes the next start of stream n wait (it loads but does not play) until release_stream_start_wait.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void arm_stream_start_wait(s32 n) {
    gAdxStreams[n].wait = 1;
    ADXT_SetWaitPlayStart(gAdxt[n], gAdxStreams[n].wait);
    gAdxStreams[n].started = 0;
}

/* Lets stream n play, at loudest x loudest / 127: it gives set_stream_channel_level the stream's loudest level
   (0 to 127), and that function reads its number as a share of 127 of that same level, so only volume 7 plays at full.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void release_stream_start_wait(s32 n) {
    gAdxStreams[n].wait = 0;
    ADXT_SetWaitPlayStart(gAdxt[n], gAdxStreams[n].wait);
    set_stream_channel_level(n, gAdxStreams[n].target);
    gAdxStreams[n].started = 0;
}

/* Starts an ADX file on stream n, held until conditionally_release_stream_start_wait. In: byId 0: file is a name in the
   sound archive (partition 3); byId 1: file is a file number in partition ptid (0 when negative). Nothing when the name
   is not found or the stream is not set up.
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

/* Says whether stream n is ready to play: 1 ready or nothing to wait for, else CRI's answer.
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

/* Lets stream n play, when it exists.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void conditionally_release_stream_start_wait(s32 n) {
    if (disabled_feature_query_zero(0xE) == 0 && gAdxt[n] != NULL) {
        release_stream_start_wait(n);
    }
}

/* Adds the file name (from the sound archive, partition 3) to stream slot's seamless playlist. Nothing when the name is
   not found.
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

/* Starts a fade of stream n's volume to limit (at most its loudest level) over the given frames.
   service_stream_volume_ramps runs the fade.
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

/* Says whether stream n is fading: 1 yes, 0 no.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 test_stream_channel_ramp_nonzero(s32 n) {
    if (gAdxStreams[n].speed == 0.0f) {
        return 0;
    }
    return 1;
}

/* Gives the game's session mode: 0 offline, 1 online (2 and 3 are other modes).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 get_session_mode_byte(void) {
    return gOptions.online;
}

/* Says whether the session's sub-mode (gOptions.unk3B) is 1 or 2: 1 yes, 0 no.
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
/* Says whether the game is offline (SINGLE.BIN loaded): 1 offline, 0 online.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
s32 is_session_offline(void) {
    return get_session_mode_byte() == 0;
}

/* Says whether player o is played on this console: offline the first character (the others are partners), online our
   own. 1 yes, 0 no; 0 for anything not a player.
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

/* Says whether o is an offline partner: a player character other than the first while offline. 1 yes, 0 no.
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

/* Runs the player resets that are waiting: offline every character's, online only ours.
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
   Modes 2 and 3 send nothing.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Session_SendMessage(s32 to, void *msg, s32 kind, s32 a3) {
    switch (get_session_mode_byte()) {
    case 0:
        func_00821170(to, msg, kind, a3);
        break;
    case 1:
        func_00820860(to, msg, kind, a3);
        break;
    case 2:
    case 3:
        break;
    }
}

/* Tells the other consoles that this console's player is leaving its room (message 4, sub-type 1), through the game
   mode program. Online it sends only for our own player; announce_player_left_room sends for any player. Modes 2 and 3
   do nothing.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void announce_own_player_left_room(s32 player) {
    switch (get_session_mode_byte()) {
    case 0:
        func_00821B10(player, 0, 0);
        break;
    case 1:
        func_008212F0(player, 0, 0);
        break;
    case 2:
    case 3:
        break;
    }
}

/* Says whether the session is running, from the game mode program. Modes 2 and 3 always say yes (1).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 is_session_up(void) {
    switch (get_session_mode_byte()) {
    case 0:
        return func_00821750();
    case 1:
        return func_00820F20();
    case 2:
    case 3:
        break;
    }
    return 1;
}

/* Says whether player i is in the session, from the game mode program. In modes 2 and 3 only player 0 is.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 is_player_in_session(s32 i) {
    switch (get_session_mode_byte()) {
    case 0:
        return func_00821D00(i);
    case 1:
        return func_00821570(i);
    case 2:
    case 3:
        break;
    }
    return i == 0;
}

/* Gives the player who is in room (its first player), or -1 when nobody is, from the game mode program. In modes 2 and
   3: player 0 when it is our room, else -1.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 get_first_room_owner(s32 room) {
    switch (get_session_mode_byte()) {
    case 0:
        return func_00821D20(room);
    case 1:
        return func_00821590(room);
    case 2:
    case 3:
        break;
    }
    return gOptions.room == room ? 0 : -1;
}

/* Starts the game mode program's session (offline: func_008201D0; online: func_00821B50). Modes 2 and 3 do nothing.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void route_session_op_8101D0_or_811BB0(s32 a) {
    switch (get_session_mode_byte()) {
    case 0:
        func_008201D0(a);
        break;
    case 1:
        func_00821B50(a);
        break;
    case 2:
    case 3:
        break;
    }
}

/* Runs the game mode program's frame work before the game's (offline: not while the map is open). When the game runs
   it: once a frame, once the session is up.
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
        func_00821D60();
        break;
    case 2:
    case 3:
        break;
    }
}

/* Runs the game mode program's frame work after the game's (offline: not while the map is open; it sends what the frame
   collected). When the game runs it: once a frame, once the session is up.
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
        func_00822760();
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
    if (get_session_mode_byte() == 1) {
        func_00820F30();
    }
}

/* Tells the game mode program that player is in the room now (the enter message). Modes 2 and 3 do nothing.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void route_session_op_two_zero_args(u8 player) {
    switch (get_session_mode_byte()) {
    case 0:
        func_00821950(player, 0, 0);
        break;
    case 1:
        func_00821130(player, 0, 0);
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
        func_008229C0();
        break;
    case 2:
    case 3:
        break;
    }
}

/* Unpauses every stream that exists.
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

/* Runs the streams' volume fades. When the game runs it: once a frame. It also notes whether any stream is still
   loading (gOptions.adxBusy) and serves CRI's library.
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

    /* Busy when a stream's status is 1 or 2 (getting ready). */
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
        /* match: the speed and volume are written through pointers set here, as the original does */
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

/* Gives a random number. In: which: 0 the game's seed as it is, 1 the next number from the second generator, 2 a byte
   the game keeps, 3 the next number from the game's generator. Each generator's next number is x * 176, kept below
   65,363 (0 counts as 1).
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

/* Tells what stream n is doing. In: what: 0 its status (CRI's), 1 its volume, 2 its pan, 3 its error code, 4 whether it
   is paused.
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

/* Plays music bgm on stream n. When it is already the stream's music and paused, it fades it back in (over 60
   frames, 2 seconds) instead of starting it again. In: c, the part of the archive the music is in. Out: 1 when it
   faded the music back in, else 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 request_stream_or_prior_transition(s32 n, s32 bgm, s32 c) {
    s32 r;
    /* match: the id on the stream read into a local first gives the original's operand order in the compare. */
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

/* Starts file fid of partition ptid (0 when negative) on stream n, at loudest x loudest / 127: it gives
   set_stream_channel_level the stream's loudest level (0 to 127), and that function reads its number as a share of 127
   of that same level, so only volume 7 plays at full. Nothing while debug switch 0xE (streams off) is on, or for stream
   0 while switch 0xA (music off) is; both are always off. Out: 0.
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

/* Starts stream n on the named file from the sound archive (partition 3), at loudest x loudest / 127: it gives
   set_stream_channel_level the stream's loudest level (0 to 127), and that function reads its number as a share of 127
   of that same level, so only volume 7 plays at full. Nothing when the name is not found, while debug switch 0xE is on,
   or for stream 0 while switch 0xA is. Out: 0.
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

/* Plays voice clip id for character o on stream 2, at the volume its distance gives (falloff table 1). Players use
   their own voice archive, others archive 5. Out: 0, or -1 when there is no clip, no archive loaded or the stream is
   still getting ready.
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

/* Clears the five bytes that say which voice archives are loaded.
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

/* Starts the event music file (D_00231B18) on the music stream, held until it is let go
   (conditionally_release_stream_start_wait).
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

/* Loads player's voice archive kind; notes kind + 1 for the player when it loaded, else 0. Only players 0 to 4. The
   name it builds is not used.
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

/* Gives character obj the controller (pad) number pad.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_object_pad(DrawObjFull *obj, s8 pad) {
    gCharacterPads[obj->kind] = pad;
}

/* Gives each active character a controller, in order, from the connected pads.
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

/* Works out how a sound at pos sounds to the camera. Out: vol, from tbl (one entry for each 300 units of distance,
   eased between); pan, from where pos is across the screen (0x3F middle). Answer: 1, or 0 when the sound is out of
   range (4800 or more) or silent.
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
   volume and pan over 4 frames. A sound effect plays on bank 2, music on the room sound stream.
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
        /* State 0: start the sound at its volume and pan. */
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
        /* Runs on into state 1. */
        s->tVol = 4;
    case 1:
        /* State 1: a new volume or pan starts a 4-frame ease. */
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

/* Puts stream n's volume back to its kept level and unpauses it. Out: 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 restore_channel_level_and_unpause(s32 n) {
    set_stream_channel_level(n, D_0029B064[n].vol);
    gAdxStreams[n].paused = 0;
    ADXT_Pause(gAdxt[n], 0);
    return 0;
}

/* Tells the other consoles that a player (0 to 3) is leaving its room (the same message as
   announce_own_player_left_room, but for any player), through the game mode program. Modes 2 and 3 do nothing.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void announce_player_left_room(s32 player) {
    switch (get_session_mode_byte()) {
    case 0:
        func_00821B10(player, 0, 0);
        break;
    case 1:
        func_00821400(player, 0, 0);
        break;
    case 2:
    case 3:
        break;
    }
}

/* Says whether player is the first player in their room, from the game mode program. Modes 2 and 3 answer 1.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 test_first_room_owner_by_session_mode(s32 player) {
    switch (get_session_mode_byte()) {
    case 0:
        return func_00821C30(player);
    case 1:
        return func_008214A0(player);
    case 2:
    case 3:
    default:
        return 1;
    }
}

/* Says whether player is in the current room, from the game mode program. Modes 2 and 3 answer 1.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 test_any_room_owner_by_session_mode(s32 player) {
    switch (get_session_mode_byte()) {
    case 0:
        return func_00821C80(player);
    case 1:
        return func_008214F0(player);
    case 2:
    case 3:
    default:
        return 1;
    }
}

/* Copies the settings the save keeps (sound, volumes, buttons, vibration, brightness, screen shift) from the running
   options into gSavedOptions, ready to be saved.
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
}

/* Starts stream n's seamless playlist from its first file, at loudest x loudest / 127: it gives
   set_stream_channel_level the stream's loudest level (0 to 127), and that function reads its number as a share of 127
   of that same level, so only volume 7 plays at full. Nothing while debug switch 0xE is on.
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
