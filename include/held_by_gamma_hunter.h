/* BOTH GAMES | include > held_by_gamma_hunter.h */
#ifndef HELD_BY_GAMMA_HUNTER_H
#define HELD_BY_GAMMA_HUNTER_H

#include "motion_ref.h"

#ifdef VERSION_F2
#define PLAY_SPLASH(o) Actor_PlayKindSound(o, 2, 0)
#else
#define PLAY_SPLASH(o) play_footstep_sound(o, 2)
#endif

/* The character's motions, six for each motion group: caught, bitten, swallowed, let go, landing, landing in water. */
extern MotRef gHeldInJawsMotions[12];
extern MotRef gHeldInLeapingJawsMotions[12];
/* Where it hangs in the jaws. */
extern Vec3 gJawsCatchOffset;
extern Vec3 gJawsHoldOffset;
extern Vec3 gLeapingJawsCatchOffset;
extern Vec3 gLeapingJawsHoldOffset;

#endif
