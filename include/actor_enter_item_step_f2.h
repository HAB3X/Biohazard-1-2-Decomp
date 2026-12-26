/* FILE 2 ONLY | include > actor_enter_item_step_f2.h */
#ifndef ACTOR_ENTER_ITEM_STEP_F2_H
#define ACTOR_ENTER_ITEM_STEP_F2_H

#include "common.h"
#include "vu0.h"

/* A move of a message. */
typedef struct {
    u8 unk0[2];
    u16 id;             /* 0x02 */
    u8 unk4[2];
    s16 kind;           /* 0x06 */
    s32 what;           /* 0x08 */
    u8 unkC[0x24-0xC];
} MessageMove;

/* The moves of a set. */
typedef struct {
    s32 count;          /* 0x00 */
    s32 kind[16];       /* 0x04 */
    s32 what[18];       /* 0x44 */
} MoveSlot;

/* The same, from the start of the work. */
typedef struct {
    u8 unk0[0x140];
    s32 count;          /* 0x140 */
    s32 kind[16];       /* 0x144 */
    s32 what[18];       /* 0x184 */
} MoveSlotFar;

/* Where the moves of a set come from. */
typedef struct {
    MessageMove *recs;
    u8 unk4[0x1C];
} MoveSource;

/* The messages, as far as their moves. */
typedef struct {
    u8 unk0[0x140];
    MoveSlot slot[1];       /* 0x1A4 */
    u8 unk1CC[0xEBC-0x1CC];
    MoveSource src[1];         /* 0xF20 */
} MessageMovesWork;

extern MessageMovesWork gMsgWork;



void MsgSet_LoadMoves(s32 n);

#endif
