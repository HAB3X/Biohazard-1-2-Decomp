/* FILE 2 ONLY | game > enemies > alpha hunter > action_data_f2.c */
/* The alpha hunter's numbers in File 2: when its body meets the ground, how it moves at a door, and its waits. */
#include "common.h"

/* The frames of a fall at which its body meets the ground, for a fall backward and forward (timer2): when it is
   knocked back (AlphaHunter_KnockBackStepF2) and when it is thrown (AlphaHunter_StepThrown). */
f32 gHunterKnockBackLandings[2][2] = { { 38.0f, 52.0f }, { 44.0f, 60.0f } };
f32 gHunterThrownLandings[2][2] = { { 38.0f, 52.0f }, { 44.0f, 60.0f } };

/* In the hunter's own directions: its leap into the room from above, where it waits before a door, and its step through
   the door. */
Vec3 D_0071CF90 = { 0.0f, 0.0f, 10.0f };
Vec3 gHunterDoorWaitOffset = { 0.0f, 0.0f, -25.0f };
Vec3 gHunterDoorStep = { 0.0f, 0.0f, 4.0f };

/* AlphaHunter_AppearStep uses the low three bits of the set's start delay. */
s16 gHunterAppearTimes[8] = { 30, 32, 32, 33, 34, 36, 36, 37 };
