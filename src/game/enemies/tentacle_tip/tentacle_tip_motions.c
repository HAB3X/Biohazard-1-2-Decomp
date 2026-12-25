/* BOTH GAMES | game > enemies > tentacle tip > tentacle_tip_motions.c */
/* The tentacle tip (enemy type 55): its idle steps, two dying steps, two hiding steps, and the check for an item on the
   floor.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "job.h"
#include "regis_licker.h"
#include "game_enemies_tentacle_tip_file_types.h"
#include "game_enemies_tentacle_tip_decls.h"

/* Data and functions from other files. */
extern MotionsSpeedRow gEnemySpeeds[];
void Actor_SetTrackRestartMarks(void *o);   /* a DrawObjFull or a Thing */
void Enemy_StartRandomAction1Step(Thing *t);
void TentacleTip_ChooseAction(Thing *t);
void Enemy_SendChangedMessage(Thing *t, s32 a);
s32 get_first_room_owner(s32 room);
void Variant_KeepOrPickMotion(Thing *t, s32 motion, f32 start);
void TentacleTip_StartActionSavingOld(Thing *t, s32 act, s32 step);
s8 Actor_AdvanceMotionTracks(void *o, f32 speed);   /* a DrawObjFull or a Thing */
u8 ItemActor_FindNearestToPos(f32 *pos, f32 *out);
void Enemy_ForgetTargets(Thing *o);
void request_spatial_actor_sound_bank12(Thing *o, s32 a, s32 b);
void spawn_linked_effects_72_73_74(Thing *o);

/* Action 1, step 0: the tentacle tip idles (animation 0) for a number of loops, then idles another way at random. If it
   finds a target first, it chooses its action for it.

    Runs every frame it is in action 1, step 0; you see it sway in place. In: o, the tentacle tip; timer1 is how many
   more times the animation may go round. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void TentacleTip_IdleLoops(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Variant_KeepOrPickMotion(o, 0, 0.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 1:
        /* each time the animation reports it went round and started over (it answers 2), one time fewer */
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            t = o->timer1 - 1;
            o->timer1 = t;
            if (t < 0) {
                Enemy_StartRandomAction1Step(o);
            }
        } else if (TentacleTip_PickTarget(o)) {
            TentacleTip_ChooseAction(o);
        }
        break;
    }
}

/* Action 1, step 1: the tentacle tip idles another way (animation 1) until its wait runs out, then idles at random. If
   it finds a target first, it chooses its action for it.

    Runs every frame it is in action 1, step 1; you see it idle. In: o, the tentacle tip; timer1 is the wait, in frames
   (5 to 10 seconds, set by TentacleTip_SetStepTimers). Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void TentacleTip_IdleTimed(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Variant_KeepOrPickMotion(o, 1, 0.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 1:
        t = o->timer1 - 1;
        o->timer1 = t;
        if (t < 0) {
            Enemy_StartRandomAction1Step(o);
        } else if (TentacleTip_PickTarget(o)) {
            TentacleTip_ChooseAction(o);
        }
        /* at its idle speed */
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[o->speedRow].col0); /* move the animation on by one frame */
        break;
    }
}

/* Action 4, step 0: the tentacle tip dies from a strong hit. It plays animation 0xA with its death effects and sound
    0xC, then fades out (step 3).

   Runs every frame it is in action 4, step 0; you see it thrash and die. In: o, the tentacle tip. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_DieA(Thing *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Variant_KeepOrPickMotion(o, 0xA, 0.0f);
        Enemy_ForgetTargets(o);
        spawn_linked_effects_72_73_74(o);
        request_spatial_actor_sound_bank12(o, 0xC, 0);
        o->hp = 0; /* no health left */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            TentacleTip_StartActionSavingOld(o, 4, 3);
        }
        break;
    }
}

/* Action 4, step 1: the tentacle tip dies from a weaker hit. As TentacleTip_DieA, with animation 0xB.

   Runs every frame it is in action 4, step 1; you see it die. In: o, the tentacle tip. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_DieB(Thing *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Variant_KeepOrPickMotion(o, 0xB, 0.0f);
        Enemy_ForgetTargets(o);
        spawn_linked_effects_72_73_74(o);
        request_spatial_actor_sound_bank12(o, 0xC, 0);
        o->hp = 0; /* no health left */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            TentacleTip_StartActionSavingOld(o, 4, 3);
        }
        break;
    }
}

/* Action 5, step 0: the tentacle tip stays hidden until its set is let loose, on the machine that runs the room's
   enemies (the first player to enter the room). Then it climbs out (step 1) and tells the other players' machines.

   Runs every frame it is in action 5, step 0; you see nothing until it climbs out. In: o, the tentacle tip. Out:
   nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_HideUntilOurs(Thing *o) {
    o->moveFlags |= 1; /* for this frame: walls do not stop it */
    o->noFloor = 1; /* it is not put on the floor */
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->visible = 0; /* not drawn */
        break;
    case 1:
        if (gGame.playerNo == get_first_room_owner(o->room)) {
            if (gEnemySets[o->set].released != 0) {
                /* Note the new hidden step for it (unkC2B) and its set (step 1, written plus one as 2), send the
                   change (message 0x32: its hidden step) and start step 1. */
                o->unkC2B = 2;
                gEnemySets[o->set].hiddenStep = 2;
                Enemy_SendChangedMessage(o, 0x32);
                TentacleTip_StartActionSavingOld(o, 5, 1);
            }
        }
        break;
    }
}

/* Action 5, step 2: as TentacleTip_HideUntilOurs, but it then drops from the ceiling (step 3).

    Runs every frame it is in action 5, step 2; you see nothing until it drops from the ceiling. In: o, the tentacle
   tip. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_HideThenDrop(Thing *o) {
    o->moveFlags |= 1; /* for this frame: walls do not stop it */
    o->noFloor = 1; /* it is not put on the floor */
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->visible = 0; /* not drawn */
        break;
    case 1:
        if (gGame.playerNo == get_first_room_owner(o->room)) {
            if (gEnemySets[o->set].released != 0) {
                /* Note the new hidden step for it (unkC2B) and its set (step 3, written plus one as 4), send the
                   change (message 0x32: its hidden step) and start step 3. */
                o->unkC2B = 4;
                gEnemySets[o->set].hiddenStep = 4;
                Enemy_SendChangedMessage(o, 0x32);
                TentacleTip_StartActionSavingOld(o, 5, 3);
            }
        }
        break;
    }
}

/* While the tentacle tip is moving and not already after an item (steps under 7), it goes for the nearest item on the
   floor if there is one (action 1, step 7).

    Runs every frame, from TentacleTip_RunMoveAction; you see it break off to crawl to an item. In: o, the tentacle
   tip. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_LookForItem(Thing *o) {
    u8 found;

    if (o->act[1] < 7) {
        /* the item's number, 0 for none; its spot goes in goalPos */
        found = ItemActor_FindNearestToPos(o->pos, o->goalPos);
        if (found != 0) {
            TentacleTip_StartActionSavingOld(o, 1, 7);
            o->act[3] = found;
        }
    }
}
