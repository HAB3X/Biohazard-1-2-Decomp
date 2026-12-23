/* FILE 2 ONLY | include > held_and_taken_away_f2.h */
#ifndef HELD_AND_TAKEN_AWAY_F2_H
#define HELD_AND_TAKEN_AWAY_F2_H

#include "motion_ref.h"
#include "object.h"

/* The character's motions, four for each motion group: caught, two of being hurt, let go. */
extern MotRef gHeldAndTakenMotions[8];

/* Where a character that is taken away is drawn to, from the enemy. */
extern Vec3 gTakenAwaySpot;

void Vec3_BlendSpeedingUp(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void request_random_actor_sound_variant(DrawObjFull *o);

#endif
