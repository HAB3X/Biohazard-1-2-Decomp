/* BOTH GAMES | include > weapons_decls.h */
#ifndef WEAPONS_DECLS_H
#define WEAPONS_DECLS_H

#include "common.h"
#include "partner_ai.h"

extern u8 D_006E594B[][0x44]; /* (gWeapons + 0xB) a weapon's reach, in hundreds */
extern PartnerOdds D_00839530[]; /* (D_00839500 + 0x30) */
#ifdef VERSION_F2
/* match: declared with a byte for the slot, though the function takes an int, so that the call passes the byte as
it is. */
u8 Partner_RankCapsuleShooter(DrawObjFull *obj, u8 item);
#endif

#endif
