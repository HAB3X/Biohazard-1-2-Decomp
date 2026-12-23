/* BOTH GAMES | include > hurt_terminal_step.h */
#ifndef HURT_TERMINAL_STEP_H
#define HURT_TERMINAL_STEP_H

/* Shared bone view and helper prototypes for Char_StepTerminalMotion
   in hurt_die_without_motion.c. */

#include "common.h"
#include "character.h"
#include "object.h"

typedef struct {
    u8 pad0[0x30];
    f32 trans[3];
} TerminalBoneTrans;

typedef struct {
    u8 pad0[0x874];
    TerminalBoneTrans *bone21;
} TerminalModelView;

void or_primary_motion_track_flags_82(DrawObjFull *o);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
void Char_StepTerminalMotion(Character *o);

#endif
