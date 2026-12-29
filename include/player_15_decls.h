/* BOTH GAMES | include > player_15_decls.h */
#ifndef PLAYER_15_DECLS_H
#define PLAYER_15_DECLS_H

#include "common.h"
#include "model.h"

extern DrawObjFull *gNpcList; /* the NPCs in use */
void Character_QueueHeldItemParts(s8 *held, void *tbl, void *obj);
#ifdef VERSION_F2
void Player_ResetProgressF2(DrawObjFull *obj);
#endif
extern SpecialParts D_00355A40[]; /* (SUBMAIN.BIN) */

#endif
