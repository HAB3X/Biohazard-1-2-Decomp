/* FILE 1 ONLY | include > zone_set_flag_for_item_f1_decls.h */
#ifndef ZONE_SET_FLAG_FOR_ITEM_F1_DECLS_H
#define ZONE_SET_FLAG_FOR_ITEM_F1_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    s32 corner[4][2];
    s32 unk20[2];
    void *prev;
    void *next;
    u8 type;
    u8 unk31[3];
    DrawObjFull *who;
    u8 unk38[8];
    s32 flag;
    s32 unk44;
    u16 item1;
    u16 unk4A;
    s32 action;
    s32 unk50;
    u16 item2;
    u16 unk56;
    s32 filter;
    s32 filterArg;
    s32 filterNot;
    s32 flagMode;
    s32 msg;
} ZoneItemCheck;

void EvFlag_PutAsOurs(s32 id, s32 val);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void send_item_operation_if_held(DrawObjFull *o, u16 item);
void TimedText_ShowMode0Delayed(u16 msg, s32 a, s32 b, s32 c);
s32 Char_FindItemSlot(DrawObjFull *o, u16 item);
void Char_ConsumeItemById(DrawObjFull *o, u16 item);
#endif
