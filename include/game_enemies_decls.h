/* BOTH GAMES | include > game_enemies_decls.h */
#ifndef GAME_ENEMIES_DECLS_H
#define GAME_ENEMIES_DECLS_H

#include "common.h"
#include "thing.h"

extern void *gHitEffects[];

void Licker_ApplyTiltAndMove(Thing *t);
void GiantBee_ApplyTiltAndMove(Thing *t);
void GiantSpider_ApplyTiltAndMove(Thing *t);
extern void (*gZombieGrabPieces[])(Thing *);
extern u8 D_00760632[];

#endif
