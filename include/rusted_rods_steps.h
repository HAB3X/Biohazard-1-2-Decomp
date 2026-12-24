/* BOTH GAMES | include > rusted_rods_steps.h */
#ifndef RUSTED_RODS_STEPS_H
#define RUSTED_RODS_STEPS_H

/* The rusted rods actions and the steps they dispatch. */
#include "enemy_step.h"
#include "rusted_rods.h"

/* Actions. */
void RustedRods_SetUp(DrawObjFull *o);
void RustedRods_FollowQueenLeech(DrawObjFull *o);
void RustedRods_HoldMotion(Thing *t);
void RustedRods_Hide(DrawObjFull *o);

#ifdef VERSION_F1

/* Actions. */
void RustedRods_RunFallAction(DrawObjFull *o);
#else

/* Actions. */
void RustedRods_RunFallAction(DrawObjFull *o);
#endif

#endif
