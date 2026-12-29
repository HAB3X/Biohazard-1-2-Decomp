/* BOTH GAMES | include > player_model_slots_decls.h */
#ifndef PLAYER_MODEL_SLOTS_DECLS_H
#define PLAYER_MODEL_SLOTS_DECLS_H

#include "common.h"
#include "model.h"

extern Slot1468 gCharacterModelSlots[];
extern u8 *D_006E7C30[];
extern f32 **D_006E7C50[];
extern s32 *D_006E7C70[];
void Actor_DrawByKind(void *obj);
s16 Char_GetHeldWeaponKind(DrawObjFull *obj);
void Char_SetupLegIk(DrawObjFull *obj);
#ifdef VERSION_F2
extern u8 gCharacterMotionSets[][0x1F48];
#else
extern u8 gCharacterMotionSets[][0x1F44];
#endif
#ifdef VERSION_F2
extern f32 gDifficultyHealthScale[]; /* File 2: the health scale by difficulty */
#endif
typedef struct {
    u8 unk0[0x10];
    u32 hidden;
} NpcModelInfo;
typedef struct {
    u8 unk0[0xA];
    s16 hp;             /* 0x0A */
    u8 unkC;
    u8 condition;       /* 0x0D */
    u8 unkE[0x2E - 0xE];
    u8 handItem;        /* 0x2E */
    u8 unk2F[0x10C - 0x2F];
} SavedChar;
extern NpcModelInfo gNpcModelTable[];
extern SavedChar D_002FC4D0[];

#endif
