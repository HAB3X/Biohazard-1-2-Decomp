/* FILE 2 ONLY | include > msg_place_cast_f2.h */
#ifndef MSG_PLACE_CAST_F2_H
#define MSG_PLACE_CAST_F2_H

#include "thing.h"
#include "common.h"
#include "object.h"
#include "message.h"

/* One of the cast: when it comes, and what shows of it. */
typedef struct {
    u16 unk0;
    u16 time;
    union {
        struct {
            s16 kind;
            s16 param;
        } m;
        s32 a;
    } u;
    union {
        struct {
            u8 unk8[2];
            s16 flag;
        } m;
        s32 b;
    } v;
    u8 unkC[8];
    s32 hidden;
    s32 partsOn;
    u8 unk1C[8];
} CastCue;

/* A character of a scene, as far as what the cast sets. */
typedef struct {
    u8 unk0[3];
    u8 kind;
    u8 unk4[0x34 - 4];
    struct {
        u8 unk0[0x812];
        u16 nparts;
    } *model;
    u8 unk38[0xB4 - 0x38];
    f32 sx, sy, sz;
    u8 unkC0[0xF4 - 0xC0];
    u8 parts[0x40];
    u8 unk134[0x1E2 - 0x134];
    u16 room;
    u8 unk1E4[0x549 - 0x1E4];
    u8 costume;
    u8 unk54A[0xBA3 - 0x54A];
    u8 hidden;
    u8 unkBA4[0xBB0 - 0xBA4];
    u8 chr;
    u8 unkBB1[0xBBE - 0xBB1];
    u8 unkBBE;
    u8 unkBBF[0xBC8 - 0xBBF];
    u16 data;
} CastCharacter;

/* The model of one of the cast. */
typedef struct {
    u8 unk0[3];
    u8 on;              /* 0x03 */
    u8 unk4[0x117C - 4];
    s32 a;              /* 0x117C */
    s32 b;              /* 0x1180 */
} CastSlot;

extern CastCue *D_00360E80[16][8];
extern MsgThingMove *D_00360AE0[][7];
extern char D_00320F50[][0x40];
extern char D_00320B50[][0x40];
extern const char D_0070A270[];
extern const char D_0070A2B0[];
extern u16 D_3137BC[];
extern s8 D_3137B7[];
extern u16 D_3137BA[];

typedef struct AuxActor AuxActor;      /* a helper character of a message */

void Msg_ReserveCharacters(void);
void Msg_ReleasePlayerModels(void);
void Char_SetFormAndCostume();
void CharModel_EnsureSlot();
void Char_SetupLegIk();
void MsgSet_LoadMoves(s32);
AuxActor *Npc_NewWithOptionalAttachment(u16, u8);
s32 Character_LoadDataBlock();
void Char_DataLoadHook();
Thing *Enemy_AllocModelNode(u8, u8, u8, u8);
void *Msg_ClaimActorSlot(void);
int sprintf(char *, const char *, ...);

void Msg_PlaceCast(void);

#endif
