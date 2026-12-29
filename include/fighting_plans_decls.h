/* BOTH GAMES | include > fighting_plans_decls.h */
#ifndef FIGHTING_PLANS_DECLS_H
#define FIGHTING_PLANS_DECLS_H

#include "common.h"
#include "partner_ai.h"

extern PartnerOdds D_0083952C[];
#ifdef VERSION_F2
s32 func_007E3A20(DrawObjFull *o);
#else
void mark_policy_target_changed(DrawObjFull *obj);
#endif
#ifdef VERSION_F2
/* File 2: the odds are 30% when gHelpWhenHeld[unk1077] is set or player 0's unk1075 is 5 while unk1084 runs, else
none. */
extern s8 gHelpWhenHeld[];
#endif

#endif
