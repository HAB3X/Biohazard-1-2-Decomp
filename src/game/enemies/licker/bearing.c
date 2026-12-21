/* BOTH GAMES | game > enemies > licker > bearing.c */
/* Licker. Select a motion by the bearing to the target. */

#include "common.h"
#include "enemy.h"
#include "ver.h"

#ifdef VERSION_F2
#define Licker_PickResponseAction Licker_PickResponseAction
#define Licker_SetStepTimers Licker_SetStepTimersF2
#else
#endif
s32 Licker_PickResponseAction(Enemy *o);
void Licker_SetStepTimers(Enemy *o);
