/* BOTH GAMES | include > severed_arms_steps.h */
#ifndef SEVERED_ARMS_STEPS_H
#define SEVERED_ARMS_STEPS_H

/* The severed arms actions and the steps they dispatch. */
#include "enemy_step.h"
#ifdef VERSION_F2
#include "actor_f2.h"

typedef void (*SeveredArmStep)(ActorF2 *a);
#endif

/* Actions. */
void SeveredArms_Init(Thing *t);
void SeveredArms_RunAttackAction(Thing *t);
void SeveredArms_Hurt(Thing *t);
void SeveredArms_RunDeadAction(Thing *t);
void SeveredArms_RunPutAwayAction(Thing *t);

/* Holding a victim. */
void SeveredArms_StartGrabWait(Thing *t);
void SeveredArms_PlayHoldEntry(Thing *t);
void SeveredArms_HoldVictim(Thing *t);

#ifdef VERSION_F1

/* Actions. */
void SeveredArms_RunWaitAction(Thing *t);

/* Holding a victim. */
void SeveredArms_WaitForHold(Thing *t);
void SeveredArms_FinishGrab(Thing *t);
#else

/* Actions. */
void SeveredArms_RunWaitAction(Thing *t);

/* Holding a victim. */
void SeveredArms_WaitForHoldStep(ActorF2 *a);
void SeveredArms_LetGoStep(Thing *t);
#endif

/* Reaching out. */
void SeveredArms_AppearPhase(Thing *t);
void SeveredArms_SettlePhase(Thing *t);
#ifdef VERSION_F1
void SeveredArms_ReachUntilTouch(Thing *t);
#else
void SeveredArms_ReachUntilTouch(Thing *t);
#endif

#endif
