/* BOTH GAMES | include > player_room_start_decls.h */
#ifndef PLAYER_ROOM_START_DECLS_H
#define PLAYER_ROOM_START_DECLS_H

#include "common.h"

extern s16 D_0023BF0C;
void Partner_EnterOrLeaveRoom(DrawObjFull *p, s32 a);
void Char_SendUpdate(DrawObjFull *o, u8 kind);
s32 Char_DropHeldItems(DrawObjFull *p, s32 a);
void Char_StartMotion(DrawObjFull *p, s16 id, f32 a, f32 b);
void Effect_NewBleedingEffect(DrawObjFull *p);
void Partner_StepFrame(DrawObjFull *p);
void Char_LinkFace(Person *o);
void Char_StepCollSphere(DrawObjFull *o);
void Actor_QueueTagged(Actor *o);
void Zone_CheckFloorSwitches(DrawObjFull *o);
void VER(Char_RemapStep, Char_SwapWadingWalkF2)(DrawObjFull *o);
void Char_UpdateHeldItem(DrawObjFull *o);
void Char_UpdateHeadLook(DrawObjFull *p, u8 mode);
void Char_UpdateFace(DrawObjFull *o);
#ifdef VERSION_F2
s32 Player_StepBeingMoved(DrawObjFull *p);
#endif
#ifdef VERSION_F2
s32 Grid_FindOccupantUnder(s8 *area, f32 *pos);
void clear_answer_and_send_item_message(DrawObjFull *o, u8 kind, u8 item);
void func_0063E070(DrawObjFull *p, s32 a);
#endif
typedef struct {
    s32 dist;
    u8 unk4[0x18 - 4];
    s32 fine;
    s32 caution;
    s32 danger;
    s32 poisoned;       /* frames */
    s32 bleeding;       /* frames */
} PlayRecord;
typedef struct {
    s32 x;
    s32 z;
    s32 angle;
    s32 unkC[2];
    s32 y;
    s32 unk18[2];
} StartPoint;
extern PlayRecord gScoreRecords;
extern StartPoint gStartPoints[];

void Player_ForceDeadF2(s32 a);

void Grid_ClearPushes(void);

void Partner_SetModesForRoom(void);

#endif
