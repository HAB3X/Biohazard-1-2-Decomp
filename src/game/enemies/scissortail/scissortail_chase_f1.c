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
void func_0062A8A0(Thing *t);
void Enemy_UpdateChaseGoal(Thing *t, s32 a);
void Scissortail_PlayMotion6(Thing *t);
void Scissortail_ReactToTarget(Thing *t);
void Scissortail_StartMotion(Thing *t, s32 motion);
s8 Actor_AdvanceMotionTracks(void *o, f32 speed);   /* a DrawObjFull or a Thing */
s32 get_first_room_owner(s32 room);
void Scissortail_SetAction(Thing *t, s32 act, s32 step);

/* Starts motion 8 and turns the actor towards its route's goal (its target where the room has no route nodes) while its
   wait runs; picks its next response when the wait ends or the target is within unkBBC. Steps 0xA and 0xB play motion
   6 first.
   Name: from a community label, not checked against the game.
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
            func_0062A8A0(o);
        }
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[o->speedRow].col0); /* move the animation on by one frame */
        break;
    case 0xA:
    case 0xB:
        Scissortail_PlayMotion6(o);
        break;
    }
}

/* As chase_target_using_motion8_route_goal, with motion 9 and its turn and animation speeds.
   Name: from a community label, not checked against the game.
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
            func_0062A8A0(o);
        }
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[o->speedRow].col1); /* move the animation on by one frame */
        break;
    case 0xA:
    case 0xB:
        Scissortail_PlayMotion6(o);
        break;
    }
}

/* Starts motion 8, turns the actor away from its target while its wait runs, then picks its next response.
   Name: from a community label, not checked against the game.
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
            func_0062A8A0(o);
        }
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[o->speedRow].col0); /* move the animation on by one frame */
        break;
    case 0xA:
        o->act[2] = 0;
        break;
    }
}

/* Starts motion 9, turns the actor away from its target while its wait runs, then picks its next response.
   Name: from a community label, not checked against the game.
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
            func_0062A8A0(o);
        }
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[o->speedRow].col1); /* move the animation on by one frame */
        break;
    case 0xA:
        o->act[2] = 0;
        break;
    }
}

/* Keeps an enemy with byte 0xC37 set hidden, outside action 1, step 13; in our own room it tries every 10 seconds,
   with one chance in two, to go to step 14.
   Name: from a community label, not checked against the game.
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

/* Looks for a target for an enemy in our own room whose set is triggered; returns 1 when it has one.
   Name: from a community label, not checked against the game.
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
