/* FILE 1 ONLY | include > player_27_f1_decls.h */
#ifndef PLAYER_27_F1_DECLS_H
#define PLAYER_27_F1_DECLS_H

#include "common.h"
#include "item.h"

void Session_SendMessage(s32 kind, void *buf, s32 a, s32 size);
void Msg_MarkPlayerAcknowledged(u8 slot, u16 *ack);
s32 Motion_PassesFrame(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
ItemInfo *ItemSlot_GetInfo(u8 i);
extern Thing *gNpcList;
extern Thing *gEnemyList;
extern u16 gOptionsRoom[];
typedef struct {
    u8 pad0[4];
    u16 id;
    u8 pad6[0x78 - 6];
} Actor78;
extern Actor78 gNpcRecords[];

#endif
