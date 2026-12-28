/* BOTH GAMES | include > player_helper_actor_decls.h */
#ifndef PLAYER_HELPER_ACTOR_DECLS_H
#define PLAYER_HELPER_ACTOR_DECLS_H

#include "common.h"
#include "npc.h"

extern u8 D_0048D990[];
#ifdef VERSION_F2
extern u8 gCharacterMotionSets[][0x1F48];
#else
extern u8 gCharacterMotionSets[][0x1F44];
#endif
u8 Npc_ClaimAttachmentSlot(void);
Npc *Npc_Alloc(s32 back);
void reset_player_frame_and_step(void *o);

Npc *Npc_NewWithOptionalAttachment(u16 model, u8 form);

#endif
