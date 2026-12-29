/* FILE 1 ONLY | include > speech_update_f1_decls.h */
#ifndef SPEECH_UPDATE_F1_DECLS_H
#define SPEECH_UPDATE_F1_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    u8 unk0[0xA8];
    u16 unkA8;          /* 0xA8: (the speech playing on channel 0) its talkEntry */
    u16 unkAA;          /* 0xAA: (channel 1) */
    u8 unkAC[0xB4 - 0xAC];
    DrawObjFull *unkB4; /* 0xB4: the last to talk to us */
    DrawObjFull *unkB8; /* 0xB8 */
    u8 unkBC[0xC4 - 0xBC];
    s32 unkC4[8];       /* 0xC4: per kind */
    s32 unkE4[0x20];    /* 0xE4 */
    u8 unk164[4];
    u32 timerRunning[16]; /* 0x168: a bit per script timer: it runs (the same words as gTimerRunningBits) */
    s32 timerFrames[512]; /* 0x1A8: per script timer, the frames it has run (the same words as gTimerFrames) */
} TalkWork;

typedef struct {
    s16 active;         /* 0x00 */
    s16 unk2;           /* 0x02 */
    s16 unk4;           /* 0x04 */
    s16 unk6;           /* 0x06 */
    s16 timer;          /* 0x08 */
    s8 fade;            /* 0x0A: steps left of the fade in/out */
    s8 wait;            /* 0x0B: frames to the next letter */
    u8 alpha;           /* 0x0C */
    s8 unkD;            /* 0x0D: our own player's */
    s16 shown;          /* 0x0E: bytes of the line shown */
    s16 len;            /* 0x10: bytes of the line */
    u8 unk12[2];
    u8 *text;           /* 0x14 */
    u8 buf[0x40];       /* 0x18: what's drawn (name, then the line) */
    s16 unk58;          /* 0x58 */
    s16 x;              /* 0x5A */
    DrawObjFull *who;   /* 0x5C */
    u16 unk60;          /* 0x60: the talk entry */
    s16 chars;          /* 0x62: letters of the line */
    u8 unk64;
    s8 unk65;           /* 0x65: letters garbled */
    s8 at;              /* 0x66: the letter being shown */
    s8 unk67;           /* 0x67: shown whole, not garbled */
    s8 line;            /* 0x68 */
    s8 lines;           /* 0x69 */
    char name[8];       /* 0x6A */
    s8 garbled[0x20];   /* 0x72 */
    s8 unk92;           /* 0x92: the speaker's colour */
    u8 unk93[0x98 - 0x93];
} Speech;

extern TalkWork gTalkWork;
extern f32 D_00239CF0;
extern u8 *D_0023AFB8;
extern s16 gSpeechQueued[2];
extern Speech *D_00718AC0[2][0x10];
s32 request_actor_voice_stream(DrawObjFull *who, s32 a, s32 b);
void deactivate_queued_messages_by_text(u8 *buf);
void create_priority1_text_message_alpha(s32 x, s32 y, s32 timer, s32 size, u8 *text, u8 alpha);
s32 Talk_GetLineLength();
u8 *Talk_FindLine();
s32 check_code();
#endif
