/* BOTH GAMES | include > held_by_zombie.h */
#ifndef HELD_BY_ZOMBIE_H
#define HELD_BY_ZOMBIE_H

#include "motion_ref.h"
#include "object.h"

/* Which of two bites comes after which: how many, then 0 or 1 for each. */
extern u8 gZombieBiteOrder[];
/* The character's motions, six for each motion group, held from the front and from behind: caught, two bites, breaking
   free, pushing it off, falling. */
extern MotRef gZombieFrontMotions[12];
extern MotRef gZombieBehindMotions[12];
/* On the floor, for each motion group: two bites, breaking free, pushing it off, dying. */
extern MotRef gZombieFloorMotions[VER(14, 10)];
extern MotRef gKickOffMotions[];

/* What the zombie is told (grabKind). */
enum { GRAB_KIND_FRONT = 0, GRAB_KIND_BEHIND = 1 };

s32 Char_IsInFrontOf(DrawObjFull *o, DrawObjFull *p, s8 how);
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
s32 is_session_offline(void);
s32 is_session_submode_1_or_2(void);

#endif
