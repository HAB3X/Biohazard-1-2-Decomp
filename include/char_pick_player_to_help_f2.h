/* FILE 2 ONLY | include > char_pick_player_to_help_f2.h */
#ifndef CHAR_PICK_PLAYER_TO_HELP_F2_H
#define CHAR_PICK_PLAYER_TO_HELP_F2_H

#include "actord.h"
#include "common.h"

/* A character, as far as whether it needs help. */
typedef struct {
    u8 unk0[2];
    u8 type;            /* 0x02 */
    u8 unk3[0x54B - 3];
    u8 motionKind;      /* 0x54B */
    u8 unk54C[0xBB0 - 0x54C];
    u8 chr;             /* 0xBB0 */
    u8 unkBB1;
    u8 condition;       /* 0xBB2 */
    u8 unkBB3[5];
    s32 flags;          /* 0xBB8 */
    s32 state;          /* 0xBBC */
    u8 unkBC0[8];
    u16 data;           /* 0xBC8 */
    u8 unkBCA[0xBE8 - 0xBCA];
    u8 unkBE8;
} HelpingCharacter;

extern s8 D_4912C8[];
extern u16 D_38AE0A[];

s32 func_0063A750(ActorD *, s32, f32);
s32 is_locally_controlled_actor();
void Log_EventRecordWithValues();

HelpingCharacter *Char_PickPlayerToHelp(HelpingCharacter *o);

#endif
