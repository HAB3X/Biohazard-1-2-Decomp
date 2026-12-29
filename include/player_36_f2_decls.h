/* FILE 2 ONLY | include > player_36_f2_decls.h */
#ifndef PLAYER_36_F2_DECLS_H
#define PLAYER_36_F2_DECLS_H

#include "common.h"
#include "actor_f2.h"
#include "actord.h"
#include "enemy.h"
#include "npc.h"
#include "thing.h"

extern EnemySet gEnemySets[];
s32 get_first_room_owner(s32 room);
void Scissortail_SetAction();
void Scissortail_PickNextStep(ActorD *a);
extern Npc gNpcPool[];
void Char_SendUpdate(DrawObjFull *o, u8 kind);
void Enemy_ChangeShape(ActorF2 *o, u8 shape);
extern NpcRecord gNpcRecords[];
extern ActorFlagsF2 *gNpcList;
void Thanatos_PickAttackSecondCopy(ActorF2 *a);
void Enemy44_SetAction(ActorF2 *a, u8 x, u8 y);
s32 Enemy44_HurtSecondPart();
void Enemy_PickRoutePoint(void *out, s32 node, s32 scen);
extern ActorF2 *gEnemyList;
void Npc_StartConversation(ActorF2 *t);
void Npc_SetUpConversation(ActorF2 *t);
void func_00703A00(ActorF2 *t);
s32 Enemy_NoticeBrainTargetB(ActorF2 *a, s32 x, f32 y);
void Enemy41_PickSpottedActionB(ActorF2 *a);
/* match: Crow_ChooseActionOnTarget reads the answer as an int (as the crow's Crow_ChooseActionF2 does). */
s32 Enemy_Notices(Thing *t, void *p, s32 range, s32 b, f32 far);
void Enemy_InitStepTimer(Thing *t);
/* match: Enemy41_ShouldDropTargetB uses the result unmasked, as Caterpillar_ShouldDropTarget does in File 2. */
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);
typedef struct {
    u8 pad[0xDB0];
} ThingSlot;
extern ThingSlot gEnemyPool[];

/* The two copies of Thanatos_PickSpottedAction (Enemy41_PickSpottedAction, Enemy41_PickSpottedActionB): their tables
   and waits. */
extern u8 gEnemy41Roll;
extern s16 gEnemy41Loop;
extern u8 D_24B2F0;
extern s16 D_24B2F8;
extern u8 D_00750050[][4];
extern u8 D_00750053[];
extern s16 D_24A598[4];
extern u8 D_00750240[][4];
extern u8 D_00750243[];
extern s16 D_24A5D0[4];

u16 Enemy_GetBearingToPlayer(Thing *t, s8 player);

#endif
