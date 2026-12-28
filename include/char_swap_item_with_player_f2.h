/* FILE 2 ONLY | include > char_swap_item_with_player_f2.h */
#ifndef CHAR_SWAP_ITEM_WITH_PLAYER_F2_H
#define CHAR_SWAP_ITEM_WITH_PLAYER_F2_H

#include "common.h"

/* A player, as far as the items. */
typedef struct {
    u8 unk0[2];
    u8 type;            /* 0x02 */
    u8 kind;            /* 0x03 */
    u8 unk4[0x54B - 4];
    u8 motionKind;      /* 0x54B */
    u8 unk54C[0xBB0 - 0x54C];
    u8 character;       /* 0xBB0 */
    u8 unkBB1[0xBC8 - 0xBB1];
    u16 npcModel;       /* 0xBC8 */
    u8 uBCA[0xC8C - 0xBCA];/* 0xBCA */
    u8 inHand;          /* 0xC8C */
    u8 uC8D[0xCB8 - 0xC8D];/* 0xC8D */
    u16 weapon;         /* 0xCB8 */
    u8 uCBA[0xD96 - 0xCBA];/* 0xCBA */
    u16 told;           /* 0xD96 */
    u8 uD98[0xDA6 - 0xD98];/* 0xD98 */
    u8 swapA;           /* 0xDA6 */
    u8 swapB;           /* 0xDA7 */
    u8 swapWho;         /* 0xDA8 */
    u8 uDA9[0x1100 - 0xDA9];/* 0xDA9 */
} SwappingPlayer;

/* Whether each player is there. */
typedef struct {
    s32 status;
    u8 unk4[0x10FC];
} PlayerLinkRow;

extern SwappingPlayer gPlayers[];
extern PlayerLinkRow D_00476890[];
extern u16 gRoomItemId[][30];
extern u8 gGamePlayerNo[];
extern u16 D_0038AE0E[];
extern u16 D_0038AE10[];

void ItemSlot_PutAway();
s32 ItemSlot_SwapContents(s32 item, s32 at);
s32 is_session_up(void);
s32 is_session_offline(void);
void ItemSlot_Release();
void reserve_item_slot_for_player();
s32 Item_RegroupBankList(s8);
void Char_TidyItems();
void show_local_player_obtained_item_text();
s32 is_locally_controlled_actor();
void Log_EventRecordWithValues(u16, u16, u16);
void clear_answer_and_send_item_message();

s8 Char_SwapItemWithPlayer(SwappingPlayer *o, u8 mode, s32 who, s32 a, s32 b);

#endif
