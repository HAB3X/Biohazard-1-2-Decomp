/* FILE 1 ONLY | game > enemies > scissortail > scissortail_chase_f1.c */
/* Scissortail (type 36).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "gamedecl.h"
#include "regis_licker.h"
#include "game_enemies_scissortail_file_types.h"
#include "avatar_scene_f1_decls.h"
#include "enums/act_scissortail.h"


extern ChaseSpeedRow gEnemySpeeds[];
void Actor_SetTrackRestartMarks(void *o);   /* a DrawObjFull or a Thing */
void Scissortail_SteerOffSurface(Thing *t);
void Enemy_UpdateChaseGoal(Thing *t, s32 a);
void Scissortail_PlayMotion6(Thing *t);
void Scissortail_ReactToTarget(Thing *t);
void Scissortail_StartMotion(Thing *t, s32 motion);
s8 Actor_AdvanceMotionTracks(void *o, f32 speed);   /* a DrawObjFull or a Thing */
s32 get_first_room_owner(s32 room);
void Scissortail_SetAction(Thing *t, s32 act, s32 step);

/* Action 1 (moving about), step 6: the scissortail walks after its target. You see it crawl toward you (its walking
   motion, 8), heading for the next point of its chase route (points the game lays between it and the target; straight
   at the target where the room has no route nodes), turning at most its turn speed a frame. When its time (timer1)
   runs out or the target is nearer than its chase range (chaseRange) it reacts to the target again. Each frame it
   also runs Scissortail_SteerOffSurface (it turns it square to an edge it is about to
   cross). Pieces 10 and 11 first play its getting-ready motion (6).
   Name: worked out from what it does (first given by a fan's label list; an early name, still in lower case).
   Games: File 1 only.
   Versions: Japanese. */
void chase_target_using_motion8_route_goal(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(o, 8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        if (gNavNodeCount > 0) {
            if (o->prevAct[0] != 1 || o->prevAct[1] != 6) {
                Enemy_UpdateChaseGoal(o, 0);
            } else {
                Enemy_UpdateChaseGoal(o, 1);
            }
        }
        break;
    case 1:
        t = o->timer1 - 1;
        o->timer1 = t;
        if (t < 0) {
            Scissortail_ReactToTarget(o);
        } else if (o->targetDist < o->chaseRange) {
            Scissortail_ReactToTarget(o);
        } else {
            if (gNavNodeCount > 0) {
                o->rot[1] += S16_ClampAbs((s16)Geom_HeadingTo(o->pos, o->goalPos) - o->rot[1], o->turnSpeed);
                Enemy_UpdateChaseGoal(o, 1);
            } else {
                o->rot[1] += S16_ClampAbs(o->targetAngle, o->turnSpeed);
            }
            Scissortail_SteerOffSurface(o);
        }
        /* Play the animation on at its walking speed (the first number of its gEnemySpeeds row). */
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[o->speedRow].col0);
        break;
    case 0xA:
    case 0xB:
        Scissortail_PlayMotion6(o);
        break;
    }
}

/* Action 1 (moving about), step 7: the scissortail runs after its target. As the walking chase (step 6,
   chase_target_using_motion8_route_goal): it heads along its chase route until its time runs out or the target is
   within its chase range, but in its running motion (9), with its running turn speed (turnSpeed2) and running speed.
   Name: worked out from what it does (first given by a fan's label list; an early name, still in lower case).
   Games: File 1 only.
   Versions: Japanese. */
void chase_target_using_motion9_route_goal(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(o, 9);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        if (gNavNodeCount > 0) {
            if (o->prevAct[0] != 1 || o->prevAct[1] != 7) {
                Enemy_UpdateChaseGoal(o, 0);
            } else {
                Enemy_UpdateChaseGoal(o, 1);
            }
        }
        break;
    case 1:
        t = o->timer1 - 1;
        o->timer1 = t;
        if (t < 0) {
            Scissortail_ReactToTarget(o);
        } else if (o->targetDist < o->chaseRange) {
            Scissortail_ReactToTarget(o);
        } else {
            if (gNavNodeCount > 0) {
                o->rot[1] += S16_ClampAbs((s16)Geom_HeadingTo(o->pos, o->goalPos) - o->rot[1], o->turnSpeed2);
                Enemy_UpdateChaseGoal(o, 1);
            } else {
                o->rot[1] += S16_ClampAbs(o->targetAngle, o->turnSpeed2);
            }
            Scissortail_SteerOffSurface(o);
        }
        /* Play the animation on at its running speed (the second number of its gEnemySpeeds row). */
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[o->speedRow].col1);
        break;
    case 0xA:
    case 0xB:
        Scissortail_PlayMotion6(o);
        break;
    }
}

/* Action 1 (moving about), step 10: the scissortail walks away from its target. You see it crawl (its walking motion,
   8) turning so the target stays behind it (0x8000: half a turn), at most its turn speed a frame, until its time
   (timer1) runs out; then it reacts to the target again. Each frame it also runs
   Scissortail_SteerOffSurface (it turns it square to an edge it is about to cross). Piece 10 starts the step again at
   piece 0.
   Name: worked out from what it does (first given by a fan's label list; an early name, still in lower case).
   Games: File 1 only.
   Versions: Japanese. */
void retreat_with_motion8_opposite_target(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(o, 8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 1:
        t = o->timer1 - 1;
        o->timer1 = t;
        if (t < 0) {
            Scissortail_ReactToTarget(o);
        } else {
            o->rot[1] += S16_ClampAbs(o->targetAngle + 0x8000, o->turnSpeed);
            Scissortail_SteerOffSurface(o);
        }
        /* Play the animation on at its walking speed (the first number of its gEnemySpeeds row). */
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[o->speedRow].col0);
        break;
    case 0xA:
        o->act[2] = 0;
        break;
    }
}

/* Action 1 (moving about), step 11: the scissortail runs away from its target: as step 10
   (retreat_with_motion8_opposite_target), in its running motion (9), with its running turn speed and running speed.
   Name: worked out from what it does (first given by a fan's label list; an early name, still in lower case).
   Games: File 1 only.
   Versions: Japanese. */
void retreat_with_motion9_opposite_target(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(o, 9);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 1:
        t = o->timer1 - 1;
        o->timer1 = t;
        if (t < 0) {
            Scissortail_ReactToTarget(o);
        } else {
            o->rot[1] += S16_ClampAbs(o->targetAngle + 0x8000, o->turnSpeed2);
            Scissortail_SteerOffSurface(o);
        }
        /* Play the animation on at its running speed (the second number of its gEnemySpeeds row). */
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[o->speedRow].col1);
        break;
    case 0xA:
        o->act[2] = 0;
        break;
    }
}

/* Keeps a hiding scissortail hidden: Scissortail_Update runs it every frame. While its hiding mark (unkC37, its byte
   at 0xC37) is on, outside its going-into-hiding step (action 1, step 13), it is not drawn and nothing can hit it. On
   the console that runs the room, each time its 10-second timer (timer3: 600 60ths, halved by gFrameStep) runs out,
   one time in two it comes out of hiding (step 14), but only when nothing waits to be sent online (tellOthers 0);
   otherwise the timer starts again.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_KeepHidden(Thing *t) {
    s16 n;

    if (t->unkC37 != 0) {
        if (!(t->act[0] == SCISSORTAIL_ACT_RUN_MOVE_ACTION && t->act[1] == 0xD)) {
            t->visible = 0; /* not drawn */
            t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
            if (gGamePlayerNo[0] == get_first_room_owner(t->room)) {
                n = t->timer3 - 1;
                t->timer3 = n;
                if (n < 0) {
                    if ((random_number(1) & 1) && (u8)t->tellOthers == 0) {
                        Scissortail_SetAction(t, 1, 0xE);
                    } else {
                        t->timer3 = 600 / gFrameStep;
                    }
                }
            }
        }
    }
}

/* Looks for a target, for its waiting and coming-back steps. Only the console that runs the room looks, and only once
   the room's script has released its enemy set (the group of enemies it was placed with). Someone holding at least
   250 interest (a score that builds while it senses them; 4000 is strong) becomes its target. Returns 1 when it has
   one, else 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Scissortail_FindTarget(Thing *t) {
    u8 mine = gGamePlayerNo[0];
    s32 r = 0;

    if (mine != get_first_room_owner(t->room)) {
        return 0;
    }
    if (gEnemySets[t->set].released == 0) {
        return 0;
    }
    if (Enemy_PickTarget(t, 0xFA) != 0) {
        r = 1;
    }
    return r;
}
