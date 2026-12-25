/* BOTH GAMES | game > enemies > dog > action_offsets.c */
/* The dog's fixed places and sizes: where it is put against a character it bounces off or bites, how far its drop-in
   carries it, and how far ahead it measures the slope.

   The names are worked out from what each holds.

   Games: Both games.
   Versions: Japanese. */
#include "common.h"

/* Where a leaping dog that hits a character is put: 130 game units short of them (Dog_LeapAttackStep). */
Vec3 gDogBounceOffset __attribute__((aligned(8))) = { 0.0f, 0.0f, -130.0f };
/* Where a biting dog is put: 170 game units in front of the character it holds (Dog_BiteHeldTarget). */
Vec3 gDogBiteOffset __attribute__((aligned(8))) = { 0.0f, 0.0f, -170.0f };
/* How far a dropping-in dog is carried: its animation's sideways move is scaled by this over 400. Picked by its
   seventh set parameter (Dog_DropInStep). */
f32 gDogDropInReach[4] = { 150.0f, 100.0f, 200.0f, 300.0f };

#ifdef VERSION_F1
/* How far ahead the dog measures the slope of the floor: 60 game units (Dog_PitchToSlope). File 1 only.
   Games: File 1 only.
   Versions: Japanese. */
Vec3 gDogSlopeProbe = { 0.0f, 0.0f, 60.0f };
#endif
