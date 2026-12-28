/* FILE 2 ONLY | include > zone_set_flag_for_item_f2.h */
#ifndef ZONE_SET_FLAG_FOR_ITEM_F2_H
#define ZONE_SET_FLAG_FOR_ITEM_F2_H

#include "common.h"
#include "ver.h"
#include "enums/actor_type.h"
#include "zone_flag_and_reaction_f2.h"

/* A zone that sets a flag for an item. */
typedef struct {
    u8 unk0[0x34];
    DrawObjFull *who;   /* 0x34 */
    u8 unk38[8];
    s32 flag;           /* 0x40 */
    u8 unk44[4];
    u16 item;           /* 0x48 */
    u8 unk4A[2];
    s32 mode;           /* 0x4C */
    u8 unk50[4];
    u16 item2;          /* 0x54 */
    u8 unk56[2];
    s32 test;           /* 0x58 */
    s32 val;            /* 0x5C */
    s32 not;            /* 0x60 */
    s32 flagKind;       /* 0x64 */
    s32 msg;            /* 0x68 */
} ZoneItemFlag;



s32 is_session_offline(void);
s32 is_locally_controlled_actor(DrawObjFull *o);
void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void send_item_operation_if_held(DrawObjFull *o, u16 id);
void ItemMenu_CloseStatus(void);
void TimedText_ShowMode0Delayed(s32 text, s32 delay, s32 life, s32 prio);
u8 Char_FindItemSlot(DrawObjFull *obj, u16 a);
void Char_ConsumeItemById(DrawObjFull *o, u16 id);

void Zone_SetFlagForItem(void *a);

#endif
