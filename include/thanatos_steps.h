/* BOTH GAMES | include > thanatos_steps.h */
#ifndef THANATOS_STEPS_H
#define THANATOS_STEPS_H

/* The thanatos actions and the steps they dispatch. */
#include "enemy_step.h"
#include "thanatos.h"
#ifdef VERSION_F2
#include "actor_f2.h"
#endif

/* Actions. */
void Thanatos_Hurt(Thing *t);

/* After a hit. */
void Thanatos_Flinch(Thing *t);
void Thanatos_ReactToHit(Thing *t);
void Thanatos_FlinchMotion10(Thing *t);

#ifdef VERSION_F1

/* Actions. */
void Thanatos_SetUp(Thing *t);
void Thanatos_Roam(Thing *t);
void Thanatos_Attack(Thing *t);
void Thanatos_SlideToSavedSpot(Thing *t);
void Thanatos_Wait(Thing *t);
void Thanatos_Chase(Thing *t);
void Thanatos_RunTargetAction(Thing *t);
void Thanatos_GoToNextRoom(Thing *t);
void Thanatos_ComeIntoRoom(Thing *t);
void Thanatos_Hidden(Thing *t);

/* Roaming. */
void Thanatos_WanderStep(Thing *t);
void Thanatos_TurnAndWaitStep(Thing *t);
void Thanatos_StepWalkAbout(Thing *t);
void Thanatos_StepGoToSpot(Thing *t);

/* Attacks. */
void Thanatos_StrikeStep(Thing *t);
#else

/* Actions. */
void func_006CECE0(Thing *t);
void func_006CF640(Thing *t);
void Thanatos_RunAction(Thing *t);
void func_006D4680(Thing *t);
void Thanatos_StepMain(Thing *t);
void Thanatos_FollowTarget(ActorF2 *a);
void Thanatos_RunSpottedAction(Thing *t);
void func_006D2F00(Thing *t);
void Thanatos_RunUntouchableAction(Thing *t);
void Thanatos_Hidden(ActorF2 *a);
void Enemy_StepReturnToPost(ActorF2 *a);

/* Roaming. */
void Thanatos_WanderStep(Thing *t);
void Thanatos_StepTurnAround(Thing *t);
void Thanatos_StepWalkAbout();
void Thanatos_StepGoToSpot();

/* Attacks. */
void Thanatos_StrikeStepF2(Thing *t);
#endif

/* Waiting and entering the room. */
#ifdef VERSION_F1
void Thanatos_WaitStep(Thing *t);
void Thanatos_BurstIntoRoom(Thing *t);
void Thanatos_PauseAfterEntryStep(Thing *t);
#else
void Thanatos_StepStand();
void Thanatos_StepDoorBreakthroughF2();
void Thanatos_StepBreakIn();
void Thanatos_WaitThenChooseNext(Thing *t);
#endif

#endif
