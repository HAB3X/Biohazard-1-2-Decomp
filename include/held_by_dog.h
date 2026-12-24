/* BOTH GAMES | include > held_by_dog.h */
#ifndef HELD_BY_DOG_H
#define HELD_BY_DOG_H

#include "motion_ref.h"
#include "object.h"

/* The character's motions, six for each motion group: knocked on its back, bitten, getting up, dying, kicking the dog
   off, knocked on its face. */
extern MotRef gHeldByDogMotions[12];

s32 Char_IsInFrontOf(DrawObjFull *o, DrawObjFull *p, s8 how);

#endif
