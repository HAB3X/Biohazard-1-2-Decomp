// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > game flow > game setup > event_message_cues.c */
/* What an event message (cutscene) shows by time: its captions, room part changes and controller vibrations.
   Msg_RunFrame runs them for the message shown as a scenario starts; the MsgPlay_ versions sit in the per-frame step
   table of a message played in a room.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"
#include "src/game/game_flow/game_setup/event_messages.h"
#include "event_message_cues_decls.h"

/* The start of the room cameras' state (gRoomCameras): the two words a message's action sets. */
typedef struct {
    u8 unk0[0x1C];
    s32 unk1C;
    s32 unk20;
    u8 unk24[0x198 - 0x24];
} RoomCamsHead;
extern RoomCamsHead gRoomCameras[];


extern u8 D_00470090[];
void Msg_StartDueCues(void);
void Msg_RunDueActions(void);
void Msg_StartDueVibrations(void);

/* Runs one frame of the event message (cutscene) shown as a scenario starts (GamePhase_ScenarioIntro calls it):
   shows the captions, room part changes and vibrations whose time has come, moves the backdrop colour on, counts the
   caption down and moves the message clock on. The clock counts in 60ths of a second: 2 a frame at half rate (30
   frames a second, normal play), else 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Msg_RunFrame(void) {
    Msg_StartDueCues();
    Msg_RunDueActions();
    Msg_StartDueVibrations();
    Backdrop_UpdateColour();
    Msg_TickCue();
    if (gOptions.halfRate != 0) {
        gMsgWork.frames += 2;
    } else {
        gMsgWork.frames += 1;
    }
}

/* Returns its number unchanged. The caption code passes the caption time through it.
   Code note: match: this makes the caption time get read first, as in the original.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline s32 Identity_S32(s32 v) {
    return v;
}

/* Shows the next caption of the scenario-start message when the message clock reaches its time (Msg_RunFrame, once a
   frame): its lines appear for the caption's time. Then it moves on to the next caption; 0xFFFF as the next time
   ends the list.
   The message clock counts in 60ths of a second; at half rate (normal play, 30 frames a second) both times are
   halved before they are compared.
   Name: worked out from what it does.
   How the games differ: File 2 halves the caption time only at half rate; File 1 always halves it.
   Games: Both games.
   Versions: Japanese. */
void Msg_StartDueCues(void) {
    MsgCue *e = gNextMsgCue;
    u16 now;
    u16 t;
    s32 n;
    s32 i;
    u8 **pp;
    u8 *base;
    s32 *tab;

    if (e == NULL) {
        return;
    }
    now = gMsgWork.frames;
    t = e->time;
    if (gOptions.halfRate != 0) {
        t >>= 1;
        now >>= 1;
    }
    if (t == now) {
        /* The captions: each is a count of lines and their texts. A small table (D_0023A950) gives the first line's
           height on screen for that many lines; each further line is 22 pixels lower. */
        base = (u8 *)((s32)gOptions.unk6C + 0x10000);
        tab = (s32 *)(base + 4);
        memset(&gMsgCueFx, 0, sizeof(gMsgCueFx));
        if (*tab != 0) {
#ifdef VERSION_F2
            if (gOptions.halfRate != 0) {
                gMsgCueFx.dur = e->dur / 2;
            } else {
                gMsgCueFx.dur = e->dur;
            }
#else
            gMsgCueFx.dur = e->dur / 2;
#endif
            gMsgCueFx.index = e->fx;
            gMsgCueFx.data = (s32 *)(base + tab[gMsgCueFx.index * 2]);
            n = tab[gMsgCueFx.index * 2 + 1];
            pp = D_0023A950 + n - 1;
            for (i = 0; i < n; i++) {
                create_text_message_unless_suppressed(0, 0, *pp + i * 0x16, Identity_S32(gMsgCueFx.dur), 0x18,
                        base + gMsgCueFx.data[i]);
            }
        }
        /* Move on to the next caption; 0xFFFF ends the list. */
        e++;
        if (e->time == 0xFFFF) {
            e = NULL;
        }
    }
    gNextMsgCue = e;
}

/* Does each action of the scenario-start message whose time has come, once (Msg_RunFrame, once a frame). Kind 0 only
   marks it done. Kind 1 sets which of the room's 128 parts show (one on/off byte per part in the room's scene data,
   D_00470090 from byte 0x8A0) and two settings of the current room camera (its words unk1C and unk20, not known yet).
   Kind 2 starts a backdrop colour change; it is not marked done. You see parts of the room appear or vanish as the
   message plays.
   The message clock counts in 60ths of a second; at half rate (normal play, 30 frames a second) both times are
   halved before they are compared.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Msg_RunDueActions(void) {
    MsgAction *e = D_0023BD6C;
    u16 t;
    u16 now;
    s32 i;
    s32 j;
    s32 k;
    u16 bits;

    if (e == NULL) {
        return;
    }
    for (i = 0; i < gMsgWork.n2; i++, e++) {
        now = gMsgWork.frames;
        t = e->time;
        if (gOptions.halfRate != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            if (e->kind == 0) {
                e->time = 0xFFFF;
            /* Kind 1: show or hide each of the room's 128 parts, then set the camera words. */
            } else if (e->kind == 1) {
                for (j = 0; j < 8; j++) {
                    bits = e->bits[j];
                    for (k = 0; k < 16; k++) {
                        D_00470090[0x8A0 + j * 0x10 + k] = (bits & (1 << k)) != 0;
                    }
                }
                gRoomCameras[0].unk1C = e->a[0];
                gRoomCameras[0].unk1C |= e->a[1] << 16;
                gRoomCameras[0].unk20 = e->b[0];
                gRoomCameras[0].unk20 |= e->b[1] << 16;
                e->time = 0xFFFF;
            } else if (e->kind == 2) {
                Backdrop_RememberColourKey(e);
            }
        }
    }
}

/* The same as Msg_RunDueActions for a message (cutscene) played in a room: timed by the clock of the message being
   played (gMsgWorkPtr), though the count of actions still comes from the scenario-start message's work (gMsgWork). It
   is one of the jobs Msg_Play runs in turn once a frame while a cutscene plays (a list of sixteen in each game).
   The message clock counts in 60ths of a second; at half rate (normal play, 30 frames a second) both times are
   halved before they are compared.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void MsgPlay_RunDueActions(void) {
    MsgAction *e = D_0023BD6C;
    u16 t;
    u16 now;
    s32 i;
    s32 j;
    s32 k;
    u16 bits;

    if (e == NULL) {
        return;
    }
    for (i = 0; i < gMsgWork.n2; i++, e++) {
        now = gMsgWorkPtr->frames;
        t = e->time;
        if (gOptions.halfRate != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            if (e->kind == 0) {
                e->time = 0xFFFF;
            /* Kind 1: show or hide each of the room's 128 parts, then set the camera words. */
            } else if (e->kind == 1) {
                for (j = 0; j < 8; j++) {
                    bits = e->bits[j];
                    for (k = 0; k < 16; k++) {
                        D_00470090[0x8A0 + j * 0x10 + k] = (bits & (1 << k)) != 0;
                    }
                }
                gRoomCameras[0].unk1C = e->a[0];
                gRoomCameras[0].unk1C |= e->a[1] << 16;
                gRoomCameras[0].unk20 = e->b[0];
                gRoomCameras[0].unk20 |= e->b[1] << 16;
                e->time = 0xFFFF;
            } else if (e->kind == 2) {
                Backdrop_RememberColourKey(e);
            }
        }
    }
}

/* The same as Msg_StartDueCues for a message (cutscene) played in a room: timed by the clock of the message being
   played (gMsgWorkPtr), with the caption text read from the room's speech data. It is one of the jobs Msg_Play runs
   in turn once a frame while a cutscene plays.
   The message clock counts in 60ths of a second; at half rate (normal play, 30 frames a second) both times are
   halved before they are compared.
   Name: worked out from what it does.
   How the games differ: File 2 halves the caption time only at half rate; File 1 always halves it.
   Games: Both games.
   Versions: Japanese. */
void MsgPlay_StartDueCues(void) {
    MsgCue *e = gNextMsgCue;
    u16 t;
    u16 now;
    s32 n;
    s32 i;
    u8 **pp;
    u8 *base;
    s32 *tab;

    if (e == NULL) {
        return;
    }
    now = gMsgWorkPtr->frames;
    t = e->time;
    if (gOptions.halfRate != 0) {
        t >>= 1;
        now >>= 1;
    }
    if (t == now) {
        /* The captions: each is a count of lines and their texts. A small table (D_0023A948) gives the first line's
           height on screen for that many lines; each further line is 22 pixels lower. */
        base = gOptions.speech;
        tab = (s32 *)(base + 4);
        memset(&gMsgCueFx, 0, sizeof(gMsgCueFx));
#ifdef VERSION_F1_PAL
        if (tab[gMsgCueFx.index * 2] != 0) {    /* SLES_515.89 reads the entry through the index it has just cleared */
#else
        if (*tab != 0) {
#endif
#ifdef VERSION_F2
            /* File 2 halves the duration only at the half frame rate. */
            if (gOptions.halfRate != 0) {
                gMsgCueFx.dur = e->dur / 2;
            } else {
                gMsgCueFx.dur = e->dur;
            }
#else
            gMsgCueFx.dur = e->dur / 2;
#endif
            gMsgCueFx.index = e->fx;
            gMsgCueFx.data = (s32 *)(base + tab[gMsgCueFx.index * 2]);
            n = tab[gMsgCueFx.index * 2 + 1];
#ifdef VERSION_F1_PAL
            if (n != 0 && n < 4) {    /* SLES_515.89 shows one to three lines only */
                pp = D_0023A948 + n - 1;
                for (i = 0; i < n; i++) {
                    create_text_message_unless_suppressed(0, 0, *pp + i * 0x16, Identity_S32(gMsgCueFx.dur), 0x18,
                            base + gMsgCueFx.data[i]);
                }
            }
#else
            pp = D_0023A948 + n - 1;
            for (i = 0; i < n; i++) {
                create_text_message_unless_suppressed(0, 0, *pp + i * 0x16, Identity_S32(gMsgCueFx.dur), 0x18,
                        base + gMsgCueFx.data[i]);
            }
#endif
        }
        /* Move on to the next caption; 0xFFFF ends the list. */
        e++;
        if (e->time == 0xFFFF) {
            e = NULL;
        }
    }
    gNextMsgCue = e;
}

/* Starts the controller vibration of each vibration entry of the scenario-start message whose time has come, once
   (Msg_RunFrame, once a frame).
   The message clock counts in 60ths of a second; at half rate (normal play, 30 frames a second) both times are
   halved before they are compared.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Msg_StartDueVibrations(void) {
    MsgCall *e = gMsgCallList;
    u16 t;
    u16 now;
    s32 i;

    if (e == NULL) {
        return;
    }
    for (i = 0; i < gMsgWork.n3; i++, e++) {
        now = gMsgWork.frames;
        t = e->time;
        if (gOptions.halfRate != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            start_pad0_vibration(e->arg);
            e->time = 0xFFFF;
        }
    }
}

/* The same as Msg_StartDueVibrations for a message (cutscene) played in a room: timed by the clock of the message
   being played (gMsgWorkPtr). It is one of the jobs Msg_Play runs in turn once a frame while a cutscene plays; you
   feel the controller shake at the moments the cutscene sets.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void MsgPlay_StartDueVibrations(void) {
    MsgCall *e = gMsgCallList;
    u16 t;
    u16 now;
    s32 i;

    if (e == NULL) {
        return;
    }
    for (i = 0; i < gMsgWork.n3; i++, e++) {
        now = gMsgWorkPtr->frames;
        t = e->time;
        if (gOptions.halfRate != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            start_pad0_vibration(e->arg);
            e->time = 0xFFFF;
        }
    }
}

/* Counts the caption on screen down by one frame and clears it when its time runs out. Msg_RunFrame and Msg_Play
   call it once a frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Msg_TickCue(void) {
    MsgFx *fx = &gMsgCueFx;
    s16 d;

    if (gMsgCueFx.dur != 0) {
        d = fx->dur - 1;
        fx->dur = d;
        if (d <= 0) {
            fx->dur = 0;
            fx->data = NULL;
        }
    }
}
