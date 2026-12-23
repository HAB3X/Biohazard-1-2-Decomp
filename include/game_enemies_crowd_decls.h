/* BOTH GAMES | include > game_enemies_crowd_decls.h */
#ifndef GAME_ENEMIES_CROWD_DECLS_H
#define GAME_ENEMIES_CROWD_DECLS_H

#include "common.h"
#include "low_detail_zombie.h"

void Crowd_ClearFigures(void);
void Crowd_SwayFigures(u8 *t);
CrowdPart * Crowd_TakeFigure(s8 type);

#endif
