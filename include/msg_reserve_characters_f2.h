/* FILE 2 ONLY | include > msg_reserve_characters_f2.h */
#ifndef MSG_RESERVE_CHARACTERS_F2_H
#define MSG_RESERVE_CHARACTERS_F2_H

#include "common.h"
#include "thing.h"
#include "object.h"
#include "message.h"

/* Someone who plays in a message. */
typedef struct {
    u8 active;          /* 0x00 */
    u8 visible;         /* 0x01 */
    u8 unk2;
    u8 kind;            /* 0x03 */
    u8 unk4[4];
    u8 act[4];          /* 0x08 */
    u8 unkC[0x1E2-0xC];
    u16 room;           /* 0x1E2 */
    u8 unk1E4[0x549-0x1E4];
    u8 form;            /* 0x549 */
    u8 unk54A[0xB50-0x54A];
    u8 unkB50;
    u8 unkB51[3];
    u8 unkB54[0x50];
    u8 unkBA4[12];
    s8 character;       /* 0xBB0 */
    u8 unkBB1[0xBC8-0xBB1];
    u16 npcModel;       /* 0xBC8 */
    u8 unkBCA[0x1100-0xBCA];
} MessagePlayer;

/* The place of a character in a message. */
typedef struct {
    s8 state;           /* 0x00 */
    s8 index;           /* 0x01 */
    s8 how;             /* 0x02 */
    s8 kind;            /* 0x03 */
    MessagePlayer *actor; /* 0x04 */
} MessagePlace;

/* A step of a message. */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    s16 kind;           /* 0x04 */
    s16 param;          /* 0x06 */
    u8 unk8[2];
    s16 flag;           /* 0x0A */
} MessageCue;

extern MessageCue *D_00360E80[16][8];
extern s8 gMsgNamedCharacters[];     /* the characters a message names */
extern s8 gMsgTakenCharacters[];     /* the characters it has taken besides */
extern s8 gMsgNamedCount;       /* how many there are in each */
extern s8 gMsgTakenCount;

void configure_scene_actor();
void Msg_SetCharacterLists(void *src, s8 n);
DrawObjFull *Msg_FindFreeCharacter();

void Msg_ReserveCharacters(void);

#endif
