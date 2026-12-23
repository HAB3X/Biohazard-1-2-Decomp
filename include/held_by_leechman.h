/* BOTH GAMES | include > held_by_leechman.h */
#ifndef HELD_BY_LEECHMAN_H
#define HELD_BY_LEECHMAN_H

#include "motion_ref.h"
#include "object.h"

/* The character's motions, four for each motion group, held from the front and from behind: caught, held, let go,
   falling. */
extern MotRef gLeechmanFrontMotions[8];
extern MotRef gLeechmanBehindMotions[8];
/* Where the character stands from the Leechman: when it is caught, and when it falls. */
extern Vec3 gLeechmanCatchOffset;
extern Vec3 gLeechmanFallOffset;

s32 Char_IsInFrontOf(DrawObjFull *o, DrawObjFull *p, s8 how);
s32 is_session_offline(void);

#endif
