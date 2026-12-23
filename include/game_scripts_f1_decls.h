/* BOTH GAMES | include > game_scripts_f1_decls.h */
#ifndef GAME_SCRIPTS_F1_DECLS_H
#define GAME_SCRIPTS_F1_DECLS_H

#include "common.h"
#include "roomslot.h"

extern RoomExtraSlot gRoomObjects[32];
s32 Char_GetHitterIndex(DrawObjFull *t);
extern s8 D_0048C01E[]; /* how many set records there are */
void func_00836C40(DrawObjFull *obj, u8 item, s16 count);

#endif
