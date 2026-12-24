/* BOTH GAMES | include > tentacle_tip_steps.h */
#ifndef TENTACLE_TIP_STEPS_H
#define TENTACLE_TIP_STEPS_H

/* The tentacle tip actions and the steps they dispatch. */
#include "enemy_step.h"
#include "tentacle_tip.h"

/* Actions. */
void TentacleTip_RunAttackAction(Thing *t);
void dispatch_variant_f_terminal_action_four(Thing *t);
void dispatch_variant_f_persistent_hidden(Thing *t);

/* Movement. */
void TentacleTip_IdleLoops(Thing *o);
void TentacleTip_IdleTimed(Thing *o);
void TentacleTip_TurnInPlace(DrawObjFull *o);
void TentacleTip_WaitStep(Thing *t);
void TentacleTip_WalkToTarget(Thing *t);
void TentacleTip_WalkToTargetB(Thing *t);
void TentacleTip_TurnToTarget(Thing *t);

void TentacleTip_Hide(Thing *t);

#ifdef VERSION_F1

/* Actions. */
void TentacleTip_RunMoveAction(Thing *t);

/* Movement. */
void TentacleTip_HeadForItem(Thing *t);
void TentacleTip_GlideToSentPose(Thing *t);

/* Death. */
void TentacleTip_DieA(Thing *o);
void TentacleTip_DieB(Thing *o);
void TentacleTip_FadeOut(Thing *t);

/* Hidden. */
void TentacleTip_HideUntilOurs(Thing *o);
void TentacleTip_HideThenDrop(Thing *o);
void TentacleTip_WaitForItem(Thing *t);
void TentacleTip_WaitHiddenForTarget(Thing *t);
void TentacleTip_Respawn(Thing *t);
#else

/* Actions. */
void TentacleTip_Init(Thing *t);
void Enemy_StepWithInterest4(Thing *t);

/* Movement. */
void TentacleTip_GlideToSentPose(Thing *t);

/* Death. */
void TentacleTip_DieMotionA(Thing *t);
void TentacleTip_DieMotionB(Thing *t);
void func_005BBE30(Thing *t);
#endif

/* Hidden. */
#ifdef VERSION_F2
void TentacleTip_RespawnF2(Thing *t);
void TentacleTip_DropAndEnterRoom(Thing *t);
#endif

#endif
