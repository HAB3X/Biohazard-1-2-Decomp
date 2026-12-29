/* BOTH GAMES | include > player_25_f1_decls.h */
#ifndef PLAYER_25_F1_DECLS_H
#define PLAYER_25_F1_DECLS_H

#include "common.h"
#include "game_types.h"
#include "item.h"
#include "npc.h"

extern ActionWeaponRow gWeapons[];
extern s16 D_0023BF0C;
void Grid_ResetRequest(u8 id);
void Grid_DecrementCount(u8 id);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void Zone_CheckFloorSwitches(DrawObjFull *o);
void Char_RemapStep(DrawObjFull *o);
void Char_UpdateHeldItem(DrawObjFull *o);
void Char_UpdateHeadLook();
void Char_UpdateFace(DrawObjFull *o);
s32 Motion_PassesFrame(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s8 Char_UseItem(DrawObjFull *o, u8 mode, u8 item, u8 other, s16 holder);
ItemInfo *ItemSlot_GetInfo(u8 i);
void Session_SendMessage(s32 kind, void *buf, s32 a, s32 size);
void actor_command_post_update_original_noop(Npc *n);
void queue_actor_message_with_zero_payload(u8 id);
void Npc_SendActionToOthers(Npc *o, u8 kind);
typedef struct {
    u16 id;
    u8 pad2;
    u8 healthBand;
    u8 healthFraction;
    u8 virus;
    u8 speed;
    u8 pad7;
    f32 damage;
} CustomRecord;
typedef struct {
    s16 lo;
    s16 hi;
} HealthBand;
/* An NPC model id's row of gNpcModelTable (0x14 bytes); initialize_custom_actor reads these four. */
typedef struct {
    u8 pad0[2];
    u8 byte2;           /* 0x02 */
    u8 byte3;           /* 0x03 */
    u8 pad4[4];
    f32 size;           /* 0x08: the NPC's size, the same on all three axes */
    f32 value;          /* 0x0C */
    u8 pad10[4];
} CustomIdRow;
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
    u16 v;
    u8 pad[CHARACTER_SIZE - 2];
} SlotHalf;
typedef struct {
    u8 v;
    u8 pad[CHARACTER_SIZE - 1];
} SlotByte;
typedef struct {
    s32 v;
    u8 pad[CHARACTER_SIZE - 4];
} SlotValue;
extern CustomRecord gNpcIdRecords[];
extern HealthBand D_006E6C10[];
extern CustomIdRow gNpcModelTable[];
extern PlayRecord gScoreRecords;
extern SlotHalf D_00476FB2[];
extern SlotByte D_00477DC0[];
extern SlotHalf D_00477E5A[];
extern SlotValue D_00477E5C[];

void *mflRetrieve(u16 handle);
#endif
