/* FILE 2 ONLY | game > enemies > type 30 > type_30_falls_f2.c */
/* GAME.BIN, File 2 only: functions that File 1 has once, and File 2 has again at other
   addresses under its own names (same code, other data addresses and offsets). */

#include "common.h"
#include "object.h"
#include "game.h"
#include "thing.h"
#include "actor_steps_f2.h"
void switch_motion_with_action_blend(Thing *t, s32 motion);
void spawn_linked_effects_72_73_74(void *o);
void set_action_and_step_keeping_previous(Thing *t, s32 act, s32 step);

/* Starts motion 0x10 with linked effects, then moves the actor to action 4, substate 3 when the animation ends.
   File 2 only. */
void Enemy30_FallWithEffectsStep(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(t, 0x10);
        spawn_linked_effects_72_73_74(t);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            set_action_and_step_keeping_previous(t, 4, 3);
        }
        break;
    }
}

/* Starts motion 0x13 with linked effects, then moves the actor to action 4, substate 7 when the animation ends.
   File 2 only. */
void Enemy30_FallOtherWayStep(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(t, 0x13);
        spawn_linked_effects_72_73_74(t);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            set_action_and_step_keeping_previous(t, 4, 7);
        }
        break;
    }
}
