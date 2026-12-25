/* BOTH GAMES | include > game_enemies_severed_arms_decls.h */
#ifndef GAME_ENEMIES_SEVERED_ARMS_DECLS_H
#define GAME_ENEMIES_SEVERED_ARMS_DECLS_H

#include "common.h"
#include "actor_f2.h"
#include "thing.h"

extern void (*gSeveredArmsWaitSteps[2])(Thing *t);
void SeveredArms_SetStepTimers(Thing *t);
extern void (*gSeveredArmsGrabPieces[])(Thing *);
extern void (*gSeveredArmsGrabPiecesF2[])(ActorF2 *);
extern void *gSeveredArmsHitShape;
extern u8 gSeveredArmsDeadMotions[8];
extern u8 gSeveredArmsPutAwayMotions[8];

#endif
