/* FILE 2 ONLY | include > msg_place_cast_f2.h */
#ifndef MSG_PLACE_CAST_F2_H
#define MSG_PLACE_CAST_F2_H

#include "common.h"
#include "thing.h"
#include "object.h"
#include "message.h"
#include "message_cue.h"

typedef struct AuxActor AuxActor;      /* a helper character of a message */

extern CastEntry *D_00360E80[16][8];     /* per cast member, its lists; [7] is what it is */
extern MsgThingMove *D_00360AE0[16][7];  /* per thing, its lists of moves */
extern char D_00320F50[][0x40];          /* per thing, its texture's file name */
extern char D_00320B50[][0x40];          /* ... and its model's */
extern char D_0070A270[];                /* how the texture's name is made: obj%02d_%02d_%c_%02d.tex */
extern char D_0070A2B0[];                /* ... and the model's */
void Msg_ReserveCharacters(void);
void Msg_ReleasePlayerModels(void);
void Char_SetFormAndCostume(DrawObjFull *o, u8 model, u8 variant);
void CharModel_EnsureSlot(s32 slot, DrawObjFull *obj);
void Char_SetupLegIk(DrawObjFull *obj);
void MsgSet_LoadMoves(s32 slot);
Npc *Npc_NewWithOptionalAttachment(u16 model, u8 form);
s32 Character_LoadDataBlock(DrawObjFull *o, s8 table, s32 index);
void Char_DataLoadHook();
Thing *Enemy_CreateForMessage(u8 slot, u8 kind, u8 def, u8 form);
void *Msg_ClaimActorSlot(void);
int sprintf(char *, const char *, ...);

void Msg_SetUpCast(void);

#endif
