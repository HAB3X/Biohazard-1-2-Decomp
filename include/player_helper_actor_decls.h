/* BOTH GAMES | include > player_helper_actor_decls.h */
#ifndef PLAYER_HELPER_ACTOR_DECLS_H
#define PLAYER_HELPER_ACTOR_DECLS_H

#include "common.h"

extern s32 D_006E2480[];
extern s32 D_006E7C30[];
extern u8 D_003F3090[][0x1468];
extern u8 D_0048D990[];
#ifdef VERSION_F2
extern u8 gCharacterMotionSets[][0x1F48];
#else
extern u8 gCharacterMotionSets[][0x1F44];
#endif
u8 Npc_ClaimAttachmentSlot(void);
typedef struct {
    u8 unk0[2];
    u8 unk2;
    u8 unk3;
    u8 tableIndex;
    u8 unk5;
    u16 health;
    f32 scale;
    f32 unkC;
    u8 unk10[4];
} AuxKind;
extern AuxKind gNpcModelTable[];

#endif
