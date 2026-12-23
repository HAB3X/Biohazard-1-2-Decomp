/* FILE 1 ONLY | include > held_by_neptune_f1.h */
#ifndef HELD_BY_NEPTUNE_F1_H
#define HELD_BY_NEPTUNE_F1_H

#include "motion_ref.h"
#include "object.h"

/* The character's motions, five for each motion group: caught, bitten, dying, let go, pushing the shark off. */
extern MotRef gHeldByNeptuneMotions[10];

void Char_KnockDown(DrawObjFull *o);

#endif
