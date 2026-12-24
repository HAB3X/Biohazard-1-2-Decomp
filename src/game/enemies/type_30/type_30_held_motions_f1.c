/* FILE 1 ONLY | game > enemies > type 30 > type_30_held_motions_f1.c */
/* GAME.BIN: more action states: the players' played and held motions (actions 0x25, 0x30, 0x31, 0x34, 0xA0) and the
   interrupts on control loss, and the enemies' motion steps, chases, retreats and hidden waits. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "actor_steps_f2.h"
void set_action_and_step_keeping_previous(Thing *t, s32 act, s32 step);
void spawn_linked_effects_72_73_74(Thing *t);
void switch_motion_with_action_blend(Thing *t, s32 motion);

/* Starts motion 0x10 with linked effects, then moves the actor to action 4, substate 3 when the animation ends.
   File 1 only. */
void tick_actor_60bd20_primary_four_effect(Thing *o) {
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(o, 0x10);
        spawn_linked_effects_72_73_74(o);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            set_action_and_step_keeping_previous(o, 4, 3);
        }
        break;
    }
}

/* Starts motion 0x13 with linked effects, then moves the actor to action 4, substate 7 when the animation ends.
   File 1 only. */
void tick_actor_60bd20_primary_effect(Thing *o) {
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(o, 0x13);
        spawn_linked_effects_72_73_74(o);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            set_action_and_step_keeping_previous(o, 4, 7);
        }
        break;
    }
}
