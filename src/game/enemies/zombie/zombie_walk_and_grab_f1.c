/* FILE 1 ONLY | game > enemies > zombie > zombie_walk_and_grab_f1.c */
/* Zombie (type 1), File 1 only: the script reader (Zombie_ReadScriptCommand), the slope walks and chases (steps 2,
   3, 7, 8), the chase around a wall (Zombie_ChaseAround*), the four grabs (Zombie_GrabA to D: Zombie_GrabA,
   Zombie_GrabB, Zombie_GrabC, Zombie_PlacedGrab), the turning attacks (Zombie_TurnAttack*, Zombie_TurnSwipe*), the
   get-ups (Zombie_GetUpNoBlend, Zombie_GetUpBlend) and the door steps of action 7. Its actions are listed at the top
   of zombie.c.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0. *(s16 *)t->unkC and *(s16 *)t->unk10 are the zombie's first and third timers (timer0 and
   timer2), written by place. slope is the floor it stands on (1 uphill, -1 downhill, 0 flat). unkC37 is its fast-walk
   mark: 1 while it uses its faster walk (motion 8), and the slope chases then pick their faster motion and full turning
   speed. Motion kind 0xB0 is a character's "held by an enemy" kind: a grab ends when its target leaves it (the target
   got free).

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "thing.h"
#include "object.h"
#include "savedtarget.h"
#include "reloc_record.h"
#include "enemy_set_routes.h"
#include "enemy_update.h"
#include "gamma_hunter_f1.h"
#include "npc_door_f1.h"
#include "game_enemies_zombie_decls.h"
#include "shared_decls.h"
#include "game_enemies_types.h"
#include "game_enemies_zombie_types.h"
#include "gamedecl.h"
#include "gamma_hunter.h"
#include "game_enemies_zombie_file_types.h"
#include "game_enemies_licker_decls.h"
#include "enums/act_zombie.h"

typedef struct {
    u8 pad0[0xAD0];
    u8 link;
} WalkLinkView;



/* A halfword of each enemy set. */

typedef struct {
    u8 pad0[0xD5C];
    s16 *cursor;
    s16 op;
    s16 arg0;
    s16 arg1;
    s16 arg2;
    s16 arg3;
} StreamView;

typedef struct {
    u8 pad0[ENM(0xC44)];
    Vec3 nav;
} WalkNavView;


extern EnemySet gEnemySets[];
extern Row60S D_0071A06E[];     /* 0x3E of each enemy set */
extern u8 gFrameStep;
extern f32 gEnemySpeeds[][3];

void Enemy_EnterAction(Thing *t, s32 act,
                                                                                                  s32 step);
void Enemy_EndAction(Thing *t);
void Zombie_FinishRouteToDoor(Thing *t, u8 a, u8 b);
s32 pick_random_available_motion(Thing *t, void *list);
void request_spatial_actor_sound_bank12(Thing *t, s32 a, s32 b);
s32 Switch_GetStatus(s32 id);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(Vec3 *out, Vec3 *a, Vec3 *b);
s32 Geom_HeadingTo(const f32 *a, const f32 *b);
void Zone_Trigger(f32 r, f32 *pos, Thing *o, s32 kind);
s32 Zombie_CanChaseTarget(Thing *t);
s32 Zombie_ChooseActionByTargetHeight(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);
void Enemy_StartAction1ByOnline(Thing *t);
void Zombie_ShowBiteEffect(Thing *t);
void Enemy_SaveOldActionAndEnd(Thing *t);
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the original leaves a second
   pointer in a1 when it calls flvecRotY, so this file declares it with one more argument and keeps its own
   declarations of the maths functions instead of including vu0.h. */
void flvecRotY(f32 angle, f32 *dst, f32 *src);
void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 step);
void Switch_SetUpFromZone(Thing *t, s32 first);
void Enemy_SendChangedMessage(Thing *t, s32 a);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
s32 Enemy_TurnYawLimited(Actor *t, s32 error, s32 step);
void Enemy_ClearAndSendEvent(Thing *t, s32 a);
void Zombie_SetMotionFromFrame(Thing *t, s32 motion, s8 mode, f32 frame);
void Zombie_SetWait();
void Enemy_SetEventCode(Thing *t, s32 a);

/* Hands the number back unchanged. Zombie_SlideBackToSavedPlace divides by it.
   Code note: match: passing the number through this step makes the code read the number to divide by first, as
   the original does.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline s16 Identity_S16(s16 v) {
    return v;
}

/* Kind 1 (scripted zombies): reads the next command of its script and the command's one to four values. Commands 0,
   2, 3, 4 and 7 take one value, 6 two, 5 three and 1 four. Zombie_RunScriptOp (actions_f1.c) then carries them out:
   0 and 5 pick whom it goes for, 1 that and a second value, 2 and 6 a goal point from a table, 3 and 4 a goal at a
   door or pose place, 7 changes its kind.
   Called by Zombie_RunScriptCommand and Zombie_StartScript; you see a scripted zombie walk the path the room sets.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ReadScriptCommand(StreamView *v) {
    v->op = *v->cursor++;
    switch (v->op) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 7:
        v->arg0 = *v->cursor++;
        return;
    case 6:
        v->arg0 = *v->cursor++;
        v->arg1 = *v->cursor++;
        return;
    case 5:
        v->arg0 = *v->cursor++;
        v->arg1 = *v->cursor++;
        v->arg2 = *v->cursor++;
        return;
    case 1:
        v->arg0 = *v->cursor++;
        v->arg1 = *v->cursor++;
        v->arg2 = *v->cursor++;
        v->arg3 = *v->cursor++;
    default:
        return;
    }
}

/* Action 1, step 2, piece 1: walks up a slope and ends the action (to pick its next one) when its wait, counted in
   loops of the motion, runs out or it leaves the slope (slope back to 0); when it has a target (enemy flag 0x800) it
   goes on to piece 2 with a short random wait (Enemy_RollWaitFrames).
   Runs every frame it is in action 1 (Zombie_Move), step 2 (Zombie_WalkSlopePlus), piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WalkSlopePlusLoop(Thing *t) {
    u8 profile = t->speedRow;

    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[profile][0]) == 2) {
        if (--t->timer1 < 0) {
            Enemy_SaveOldActionAndEnd(t);
        }
    } else {
        if (t->enemyFlags & 0x800) {
            t->act[2]++; /* on to the next piece */
            *(s16 *)t->unkC = Enemy_RollWaitFrames(t->waitRow);
            return;
        }
        if (t->slope == 0) {
            Enemy_SaveOldActionAndEnd(t);
        }
    }
}

/* Action 1, step 3, piece 1: walks down a slope and ends the action (to pick its next one) when its wait, counted in
   loops of the motion, runs out or it leaves the slope (slope back to 0); when it has a target (enemy flag 0x800) it
   goes on to piece 2 with a short random wait (Enemy_RollWaitFrames).
   Runs every frame it is in action 1 (Zombie_Move), step 3 (Zombie_WalkSlopeMinus), piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WalkSlopeMinusLoop(Thing *t) {
    u8 profile = t->speedRow;

    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[profile][0]) == 2) {
        if (--t->timer1 < 0) {
            Enemy_SaveOldActionAndEnd(t);
        }
    } else {
        if (t->enemyFlags & 0x800) {
            t->act[2]++; /* on to the next piece */
            *(s16 *)t->unkC = Enemy_RollWaitFrames(t->waitRow);
            return;
        }
        if (t->slope == 0) {
            Enemy_SaveOldActionAndEnd(t);
        }
    }
}

/* Action 1, step 7, piece 0: starts chasing up a slope with the fast walking motion when its fast-walk mark (unkC37)
   is on, else the normal one.
   Runs on the first frame of action 1 (Zombie_Move), step 7 (Zombie_ChaseSlopePlus), piece 0; you see a zombie come
   after you uphill.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChaseSlopePlusStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    if (t->unkC37 != 0) {
        Zombie_SetMotionBlend(t, 0xC, 0);
    } else {
        Zombie_SetMotionBlend(t, 0xB, 0);
    }
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Action 1, step 7, piece 1: turns towards its target as it goes, at half its turning speed unless its fast-walk mark
   is on, until its wait runs out or it is no longer going uphill (slope not 1); then it picks what to do next.
   Runs every frame of action 1 (Zombie_Move), step 7 (Zombie_ChaseSlopePlus), piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChaseSlopePlusLoop(Thing *t) {
    u8 profile = t->speedRow;
    s32 step;

    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[profile][0]) == 2) {
        if (--t->timer1 < 0) {
            Enemy_EndAction(t);
        }
    } else {
        if (t->unkC37 != 0) {
            step = t->turnSpeed;
        } else {
            step = t->turnSpeed / 2;
        }
        t->rot[1] += S16_ClampAbs(t->targetAngle, step);
        if (t->slope != 1) {
            Enemy_EndAction(t);
        }
    }
}

/* Action 1, step 8, piece 0: starts chasing down a slope, in the fast walking motion when its fast-walk mark is on,
   else the normal one.
   Runs on the first frame of action 1 (Zombie_Move), step 8 (Zombie_ChaseSlopeMinus), piece 0; you see a zombie come
   after you downhill.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChaseSlopeMinusStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    if (t->unkC37 != 0) {
        Zombie_SetMotionBlend(t, 0xE, 0);
    } else {
        Zombie_SetMotionBlend(t, 0xD, 0);
    }
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Action 1, step 8, piece 1: turns towards its target as it goes, at half its turning speed unless its fast-walk mark
   is on, until its wait runs out or it is no longer going downhill (slope not -1); then it picks what to do next.
   Runs every frame of action 1 (Zombie_Move), step 8 (Zombie_ChaseSlopeMinus), piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChaseSlopeMinusLoop(Thing *t) {
    u8 profile = t->speedRow;
    s32 step;

    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[profile][0]) == 2) {
        if (--t->timer1 < 0) {
            Enemy_EndAction(t);
        }
    } else {
        if (t->unkC37 != 0) {
            step = t->turnSpeed;
        } else {
            step = t->turnSpeed / 2;
        }
        t->rot[1] += S16_ClampAbs(t->targetAngle, step);
        if (t->slope != -1) {
            Enemy_EndAction(t);
        }
    }
}

/* Action 1, step 10, piece 1: turns to the next point of its route (of its route group) while its first motion plays,
   then starts the motion the patrol's first piece picked for it (chaseMotion); on a slope it starts step 2 or 3
   (Zombie_WalkSlopePlus or Zombie_WalkSlopeMinus) instead.
   Runs every frame it is in action 1 (Zombie_Move), step 10 (Zombie_Patrol), piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_PatrolEntry(Thing *t) {
    Enemy_UpdateRouteGoal(t, 1, t->routeGroup);
    Enemy_TurnTowardPoint(t, t->goalPos, t->turnSpeed);
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, t->chaseMotion, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        return;
    }
    if (t->slope == 1) {
        Enemy_EnterAction(t, 1, 2); /* to Zombie_WalkSlopePlus */
    } else if (t->slope == -1) {
        Enemy_EnterAction(t, 1, 3); /* to Zombie_WalkSlopeMinus */
    }
}

/* Action 1, step 13, piece 0: starts the chase: for its target, or for a route point when a wall blocks the way (the
   test line runs 20 game units above the floor). When the way is clear it heads for its target turned by one of eight
   small offsets (D_006E5330: none or a sixteenth of a turn either way, picked by its chase choice in timer0). When it
   has to turn a quarter turn or more it starts in the normal walk (motion 5, fast-walk mark off), else in the fast
   walk (motion 8, mark on). Its motion plays 1.5 times as fast at first (unkC40, the next piece slows it). Last it
   picks its next chase choice from gZombieChaseMotions, by its home row (unkBA7) and bits 8 to 10 of timer1, and keeps
   only the low byte of timer1 as its wait.
   Runs every frame it is in action 1 (Zombie_Move), step 13 (Zombie_ChaseAround), piece 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChaseAroundStart(Thing *t) {
    Vec3 from;
    Vec3 to;
    s32 hit;
    Thing *p;
    s32 d;
    s16 diff;
    s32 col;
    s32 row;

    p = t->target;
    t->act[2]++; /* on to the next piece */
    t->unkC40 = 1.5f;
    from = *(Vec3 *)t->pos;
    to = *(Vec3 *)p->pos;
    from.y += 20.0f;
    to.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&from.x, &to.x, 0x20FFFF, 0, &hit) == 1) {
        t->hasGoal = 1;
        t->nextNode = Nav_NextPoint(&((WalkNavView *)t)->nav, (Vec3 *)p->pos, (Vec3 *)t->pos);
        d = Geom_HeadingTo(t->pos, t->goalPos);
    } else {
        t->hasGoal = 0;
        d = t->targetAngle + t->rot[1] + D_006E5330[*(s16 *)t->unkC];
    }
    *(s16 *)t->unk10 = d;
    diff = *(s16 *)t->unk10 - t->rot[1];
    if (diff >= 0x4000 || diff < -0x3FFF) {
        Zombie_SetMotionBlend(t, 5, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->unkC37 = 0;
    } else {
        Zombie_SetMotionBlend(t, 8, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->unkC37 = 1;
    }
    col = (t->timer1 >> 8) & 7;
    row = t->unkBA7;
    *(s16 *)t->unkC = gZombieChaseMotions[col + row * 8];
    t->timer1 = (u8)t->timer1;
}

/* Action 1, step 13, piece 4: chases, its motion slowing by a small fixed amount each frame (D_00239E78) down to normal
   speed, and attacks its target when it can; picks what to do next when its wait runs out or it comes onto a slope
   (slope not 0).
   Runs every frame it is in action 1 (Zombie_Move), step 13 (Zombie_ChaseAround), piece 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChaseAroundLoop(Thing *t) {

    t->unkC40 -= D_00239E78;
    if (t->unkC40 <= 1.0f) {
        t->unkC40 = 1.0f;
    }
    if (Zombie_CanChaseTarget(t) == 0 ||
        Zombie_ChooseActionByTargetHeight(t) == 0) {
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, t->unkC40) == 2) {
            if (--t->timer1 <= 0) {
                Enemy_EndAction(t);
            }
        } else if (t->slope != 0) {
            Enemy_EndAction(t);
        }
    }
}

/* Action 1, step 22, piece 2: when its motion ends, starts the next one (motion 0xA), which the next piece repeats.
   You see the zombie act out what it does at its mark.
   Runs every frame it is in action 1 (Zombie_Move), step 22 (Zombie_ActAtMark), piece 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ActAtMarkNext(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0xA, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Action 1, step 22, piece 3: plays its motion as many times as its count (timer1, set when it reached the mark)
   says, then starts the get-up motion.
   Runs every frame it is in action 1 (Zombie_Move), step 22 (Zombie_ActAtMark), piece 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ActAtMarkCycles(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x36, 0);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
    }
}

/* Action 1, step 28, piece 0: starts lying in its waiting motion.
   Runs on the first frame of action 1 (Zombie_Move), step 28 (Zombie_LieAfterGrab), piece 0, after a grab ends; you
   see the zombie drop to the floor.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_LieAfterGrabStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, 0x33, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Action 1, step 29, piece 2: steps to its route point, 10 game units a frame (Zombie_StepTowardPoint), and starts the
   next motion when this one ends. It ends the action when it has no target, or when its target's status mark
   0x20000000 is off.
   Runs every frame it is in action 1 (Zombie_Move), step 29 (Zombie_GoToTargetNode), piece 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GoToTargetNodeLoop(Thing *t) {
    DrawObjFull *p = t->target;

    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        /* @bug: this keeps mark 1 of parts[33] and clears the others; the same step elsewhere
           (Zombie_ApproachObstacleNext) clears mark 1 instead. */
        t->parts[33] &= 1;
        Zombie_SetMotionBlend(t, 0x58, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
    if (p == NULL) {
        Enemy_EndAction(t);
        return;
    }
    if (!(p->status & 0x20000000)) {
        Enemy_EndAction(t);
        return;
    }
    Zombie_StepTowardPoint(t, t->goalPos, 10.0f);
}

/* Action 1, step 36, piece 0: starts lying in its waiting motion.
   Runs on the first frame of action 1 (Zombie_Move), step 36 (Zombie_LieForAWhile), piece 0; you see the zombie lie
   down.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_LieForAWhileStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, 0x33, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Action 1, step 37: slides back to the place it was saved at over 20 frames (two thirds of a second at 30 a second;
   position and heading in equal parts), in the fast walk (motion 8) when it was far, else the normal walk, then goes
   back to the saved action, step and timers. The place and action were saved by the code that sent it here
   (slideEnd, slideAct), so a zombie pulled out of place goes back to what it was doing.
   Runs every frame it is in action 1 (Zombie_Move), step 37.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_SlideBackToSavedPlace(Thing *t) {
    u8 step;
    s16 n;

    t->moveFlags = 5;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    step = t->act[2];
    switch (step) {
    case 0:
        t->act[2] = step + 1;
        t->slideTime = 20;
        t->slideStep[0] /= (f32)t->slideTime;
        t->slideStep[1] /= (f32)t->slideTime;
        t->slideStep[2] /= (f32)t->slideTime;
        t->slideTurn /= Identity_S16(t->slideTime);
        if (((SavedTargetThing *)t)->farBand != 0) {
            Zombie_SetMotionBlend(t, 8, 0);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        } else {
            Zombie_SetMotionBlend(t, 5, 0);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->slideStep, t->pos);
        t->rot[1] += t->slideTurn;
        n = t->slideTime - 1;
        t->slideTime = n;
        if (n <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->slideEnd;
            t->rot[1] = t->slideHeading;
            t->act[0] = t->slideAct[0];
            t->act[1] = t->slideAct[1];
            t->act[2] = t->slideAct[2];
            t->act[3] = t->slideAct[3];
            *(s16 *)t->unkC = t->slideTimer0;
            t->timer1 = t->slideTimer1;
        }
        break;
    }
}

/* Action 2 (grab): runs the function of its current step, which needs a target except for step 11 (Zombie_Swipe).
   Runs every frame it is in action 2.
   Steps: the 13 in gZombieGrabSteps (substeps_f1.c, numbered there).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_RunGrab(Thing *t) {
    void *target;
    s32 state;

    state = t->act[1];
    target = t->target;
    if (state == 0xB || target != NULL) {
        gZombieGrabSteps[(u8)state](t);
    }
}

/* Action 2, step 0 (first kind of hold): runs the function of its current piece, or picks another action when its
   target gets free (leaves motion kind 0xB0, "held") during pieces 2 to 5. Meanwhile nothing can hit it, it moves by
   its motion's own distance and is carried along with its target (moveFlags 0x2C).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 0.
   Pieces (gZombieGrabAPieces): 0 Zombie_GrabAStart, 1 Zombie_GrabAWaitForHold, 2 Zombie_GrabASnapToTarget, 3
   Zombie_GrabAHoldClose, 4 Zombie_GrabAStartBites, 5 Zombie_GrabAHoldFar, 6 Zombie_GrabABite, 7
   Zombie_GrabAFollowTarget.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabA(Thing *t) {
    DrawObjFull *p = t->target;
    u8 phase;

    t->moveFlags = 0x2C;
    if (p->motionKind != 0xB0) {
        phase = t->act[2];
        if (phase > 1 && phase < 6) {
            Enemy_StartAction1ByOnline(t);
            return;
        }
    }
    gZombieGrabAPieces[t->act[2]](t, p);
}

/* Action 2, step 0, piece 4: when its motion ends, starts the biting motion, four times over. You see the zombie bite
   the character it holds.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 0 (Zombie_GrabA), piece 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabAStartBites(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->timer1 = 4;
        Zombie_SetMotionBlend(t, 0x5F, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Action 2, step 0, piece 6: the let-go piece (the name is older: it plays no bite). The hold step comes here when the
   character answers 4, 5 or 6 (got away, pushed it off, it was hurt) and plays the matching let-go motion to its end,
   no longer carried along (moveFlags mark 0x20 off). When the character pushed it off, its timer2 holds frame 108 of
   that motion: at that frame the zombie loses 500 health (but keeps at least 1) and the contact effect shows.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 0 (Zombie_GrabA), piece 6.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabABite(Thing *t) {
    t->moveFlags &= 0xFFDF;
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        Enemy_StartAction1ByOnline(t);
        return;
    }
    if (*(s16 *)t->unk10 != 0 && !(t->layers[0].frame < (f32)*(s16 *)t->unk10)) {
        *(s16 *)t->unk10 = 0;
        t->hp -= 0x1F4;
        if (t->hp <= 0) {
            t->hp = 1;
        }
        Zombie_ShowBiteEffect(t);
    }
}

/* Action 2, step 0, piece 7: stays 14 game units behind its target along its own heading (D_006E5480) and, when its
   motion ends, goes on to piece 6.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 0 (Zombie_GrabA), piece 7.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabAFollowTarget(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off = D_006E5480;

    flvecRotY(kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f, &off.x, &off.x);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x52, 0);
    }
}

/* Action 2, step 1 (second kind of hold): runs the function of its current piece, or picks another action when its
   target gets free (leaves motion kind 0xB0, "held") during pieces 2 to 5. Meanwhile moveFlags 0x2C, as in
   Zombie_GrabA.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 1.
   Pieces (gZombieGrabBPieces): 0 Zombie_GrabBStart, 1 Zombie_GrabBWaitForHold, 2 Zombie_GrabBSnapToTarget, 3
   Zombie_GrabBHoldClose, 4 Zombie_GrabBStartBites, 5 Zombie_GrabBHoldFar, 6 Zombie_GrabBBite, 7
   Zombie_GrabBFollowTarget.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabB(Thing *t) {
    DrawObjFull *p = t->target;
    u8 phase;

    t->moveFlags = 0x2C;
    if (p->motionKind != 0xB0) {
        phase = t->act[2];
        if (phase > 1 && phase < 6) {
            Enemy_StartAction1ByOnline(t);
            return;
        }
    }
    gZombieGrabBPieces[t->act[2]](t, p);
}

/* Action 2, step 1, piece 0: sets a wait of one second (timer2, 0x3C / gFrameStep), which the next piece counts down
   while it waits for its target to be held. Later pieces use timer2 again, for the frame where a push-off hurts it.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 1 (Zombie_GrabB), piece 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabBStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    *(s16 *)t->unk10 = 0x3C / gFrameStep;
}

/* Action 2, step 1, piece 4: when its motion ends, starts the biting motion, four times over. You see the zombie bite
   the character it holds.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 1 (Zombie_GrabB), piece 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabBStartBites(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->timer1 = 4;
        Zombie_SetMotionBlend(t, 0x5F, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Action 2, step 1, piece 6: the let-go piece, as Zombie_GrabABite: it plays the let-go motion to its end; when the
   character pushed it off, at frame 108 (timer2) the zombie loses 500 health (but keeps at least 1) and the contact
   effect shows.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 1 (Zombie_GrabB), piece 6.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabBBite(Thing *t) {
    t->moveFlags &= 0xFFDF;
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        Enemy_StartAction1ByOnline(t);
        return;
    }
    if (*(s16 *)t->unk10 != 0 && !(t->layers[0].frame < (f32)*(s16 *)t->unk10)) {
        *(s16 *)t->unk10 = 0;
        t->hp -= 0x1F4;
        if (t->hp <= 0) {
            t->hp = 1;
        }
        Zombie_ShowBiteEffect(t);
    }
}

/* Action 2, step 1, piece 7: stays 14 game units behind its target along its own heading (D_006E54E0) and, when its
   motion ends, goes on to piece 6.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 1 (Zombie_GrabB), piece 7.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabBFollowTarget(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off = D_006E54E0;

    flvecRotY(kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f, &off.x, &off.x);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x52, 0);
    }
}

/* Action 2, step 2 (third kind of hold): runs the function of its current piece, or goes to action 1 step 28
   (Zombie_LieAfterGrab) when its target gets free (leaves motion kind 0xB0, "held") during pieces 2 to 4. Pieces 4
   and 5 run the same function: Zombie_WaitWhileHolding goes to piece 5 by each of its endings.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 2.
   Pieces (gZombieGrabCPieces): 0 Zombie_GrabCStart, 1 Zombie_GrabCWaitForHold, 2 Zombie_GrabCStartBites, 3
   Zombie_WaitWhileHolding, 4 Zombie_GrabCFinish, 5 Zombie_GrabCFinish.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabC(Thing *t) {
    DrawObjFull *p = t->target;
    u8 step;

    t->moveFlags = 0x2C;
    if (p->motionKind != 0xB0) {
        step = t->act[2];
        if (step > 1 && step <= 4) {
            Enemy_EnterAction(t, 1, 0x1C);
            return;
        }
    }
    gZombieGrabCPieces[t->act[2]](t);
}

/* Action 2, step 2, piece 0: sets a wait of one second (timer2, 0x3C / gFrameStep), which the next piece counts down
   while it waits for its target to be held.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 2 (Zombie_GrabC), piece 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabCStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    *(s16 *)t->unk10 = 0x3C / gFrameStep;
}

/* Action 2, step 2, piece 2: when its motion ends, starts its biting motion, four times over. You see the zombie bite
   the character it holds.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 2 (Zombie_GrabC), piece 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabCStartBites(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->timer1 = 4;
        Zombie_SetMotionBlend(t, 0x63, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Action 2, step 2, pieces 4 and 5: is no longer carried along with its target (moveFlags mark 0x20 off) and, when its
   motion ends, lies for a while (action 1 step 36, Zombie_LieForAWhile).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 2 (Zombie_GrabC), pieces 4 and 5.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GrabCFinish(Thing *t) {
    t->moveFlags &= 0xFFDF;
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        Enemy_EnterAction(t, 1, 0x24);
    }
}

/* Action 2, step 4, piece 0: starts the lunge motion, ready to grab whoever it touches: it clears its grab answer,
   mark 1 of parts[33] (other enemies clear this mark when their attack starts to hurt) and enemy flag 0x20.
   Runs on the first frame of action 2 (Zombie_RunGrab), step 4 (Zombie_Lunge), piece 0; you see the zombie lunge at
   you.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_LungeStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, 0x3D, 0);
    t->grabAnswer = 0;
    t->parts[33] &= 0xFE;
    t->enemyFlags &= ~0x20;
}

/* Action 2, step 4, piece 1: grabs whoever it touches with its grab sound: the first kind of hold for a touch on side
   0 (hitWhere), the second for any other side. It picks another action when its motion ends.
   Runs every frame of action 2 (Zombie_RunGrab), step 4 (Zombie_Lunge), piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_LungeGrab(Thing *t) {
    u8 profile = t->speedRow;

    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeedsColumn2[profile][0]) > 0) {
        Enemy_StartAction1ByOnline(t);
        return;
    }
    if (t->grabAnswer == 1 && Enemy_TakeTouchedAsTarget(t) != 0) {
        request_spatial_actor_sound_bank12(t, 0xE, 0);
        if (t->hitWhere == 0) {
            Enemy_EnterAction(t, 2, 0); /* to Zombie_GrabA */
            return;
        }
        Enemy_EnterAction(t, 2, 1); /* to Zombie_GrabB */
    }
}

/* Action 2, step 5, piece 1: grabs whoever it touches (third kind of hold) with its grab sound, or picks what to
   do next when its motion ends.
   Runs every frame of action 2 (Zombie_RunGrab), step 5 (Zombie_ReachGrab), piece 1; you see it reach out and grab.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ReachGrabCatch(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        Enemy_EndAction(t);
        return;
    }
    if (t->grabAnswer == 1 && Enemy_TakeTouchedAsTarget(t) != 0) {
        Enemy_EnterAction(t, 2, 2); /* to Zombie_GrabC */
        request_spatial_actor_sound_bank12(t, 0xE, 0);
    }
}

/* Action 2, step 6, piece 1: when its motion ends, turns it half round and starts the motion that ends the turn
   (motion 0x72).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 6 (Zombie_HalfTurnGrab), piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_HalfTurnGrabTurn(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->rot[1] += (s16)0x8000;
        Zombie_SetMotion(t, 0x72, 0);
    }
}

/* Action 2, step 6, piece 2: from frame 12 of its turning motion (well under a second in), starts the lunge motion.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 6 (Zombie_HalfTurnGrab), piece 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_HalfTurnGrabLunge(Thing *t) {
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (t->layers[0].frame >= 12.0f) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x3D, 0);
    }
}

/* Action 2, step 6, piece 4: grabs whoever it touches with its grab sound: the first kind of hold for a touch on side
   0 (hitWhere), the second for any other side. It picks another action when its motion ends.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 6 (Zombie_HalfTurnGrab), piece 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_HalfTurnGrabCatch(Thing *t) {
    u8 profile = t->speedRow;

    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeedsColumn2[profile][0]) > 0) {
        Enemy_StartAction1ByOnline(t);
        return;
    }
    if (t->grabAnswer == 1 && Enemy_TakeTouchedAsTarget(t) != 0) {
        request_spatial_actor_sound_bank12(t, 0xE, 0);
        if (t->hitWhere == 0) {
            Enemy_EnterAction(t, 2, 0); /* to Zombie_GrabA */
            return;
        }
        Enemy_EnterAction(t, 2, 1); /* to Zombie_GrabB */
    }
}

/* Action 2, step 8 (grab by a zombie placed beside its target): runs the function of its current piece, or goes
   to step 7 when its target gets free (leaves motion kind 0xB0, "held") during pieces 2 to 4.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 8.
   Pieces (gZombiePlacedGrabPieces): 0 Zombie_PlacedGrabStart, 1 Zombie_PlacedGrabWait, 2 Zombie_PlacedGrabHold, 3
   Zombie_HoldAtPlace, 4 Zombie_PlacedGrabEnd, 5 Zombie_StepBackAndDie.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_PlacedGrab(Thing *t) {
    DrawObjFull *p = t->target;
    u8 step;

    t->moveFlags = 0x2C;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    if (p->motionKind != 0xB0) {
        step = t->act[2];
        if (step > 1 && step <= 4) {
            Enemy_EnterAction(t, 2, 7); /* to Zombie_HopToSetPlace */
            return;
        }
    }
    gZombiePlacedGrabPieces[t->act[2]](t);
}

/* Action 2, step 8, piece 0: sets a wait of one second (timer2, 0x3C / gFrameStep), which the next piece counts down
   while it waits for its target to be held.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 8 (Zombie_PlacedGrab), piece 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_PlacedGrabStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    *(s16 *)t->unk10 = 0x3C / gFrameStep;
}

/* Action 2, step 8, piece 4: when its motion ends, tells its target the hold is over with answer 2 (GRAB_DEAD in
   grabbed.h: "the character is finished") and hides (action 5, step 17, Zombie_HideInPlace). It tells the other
   players: event 0x11 in its event byte (unkC2B) and message 0x32.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 8 (Zombie_PlacedGrab), piece 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_PlacedGrabEnd(Thing *t) {
    DrawObjFull *p = t->target;

    t->skipRootMotion = 0;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
        p->unkB1C[2] = 2;
        Enemy_EnterAction(t, 5, 0x11);
        t->unkC2B = 0x11;
        Enemy_SendChangedMessage(t, 0x32);
    }
}

/* Action 2, step 9, piece 1: when its motion ends, turns it half round and starts the motion that ends the turn
   (motion 0x72).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 9 (Zombie_TurnAttack), piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_TurnAttackTurn(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->rot[1] += (s16)0x8000;
        Zombie_SetMotion(t, 0x72, 0);
    }
}

/* Action 2, step 9, piece 2: from frame 12 of its turning motion (well under a second in), starts its attack motion.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 9 (Zombie_TurnAttack), piece 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_TurnAttackStrike(Thing *t) {
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (t->layers[0].frame >= 12.0f) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x6D, 0);
    }
}

/* Action 2, step 9, piece 3: turns to the heading it noted (timer2), 0x800 a frame (an eighth of a turn, with 0x10000
   a full turn), while its attack motion plays.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 9 (Zombie_TurnAttack), piece 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_TurnAttackFace(Thing *t) {
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (Enemy_TurnYawLimited(&t->actor, (s16)(*(s16 *)t->unk10 - t->rot[1]),
                                                                   0x800) != 0) {
        t->act[2]++; /* on to the next piece */
    }
}

/* Action 2, step 12, piece 1: when its motion ends, turns it half round and starts the motion that ends the turn
   (motion 0x72).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 12 (Zombie_TurnSwipe), piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_TurnSwipeTurn(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->rot[1] += (s16)0x8000;
        Zombie_SetMotion(t, 0x72, 0);
    }
}

/* Action 2, step 12, piece 2: from frame 12 of its turning motion (well under a second in), starts its swipe motion.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 12 (Zombie_TurnSwipe), piece 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_TurnSwipeStrike(Thing *t) {
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (t->layers[0].frame >= 12.0f) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x73, 0);
    }
}

/* Action 2, step 12, piece 3: turns to the heading it noted (timer2), 0x800 a frame (an eighth of a turn), while its
   swipe motion plays at 1.5 times its speed.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 12 (Zombie_TurnSwipe), piece 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_TurnSwipeFace(Thing *t) {
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.5f); /* move the animation on by one and a half frames */
    if (Enemy_TurnYawLimited(&t->actor, (s16)(*(s16 *)t->unk10 - t->rot[1]),
                                                                   0x800) != 0) {
        t->act[2]++; /* on to the next piece */
    }
}

/* Action 3 (hit reaction), step 5: plays its hit motion, then picks what to do next. Its animation does not move it,
   and it sets mark 1 of parts[33] (other enemies clear this mark when their attack starts to hurt).
   Runs every frame it is in action 3 (Zombie_MarkSetAndRunStep), step 5.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_PlayHitMotion(Thing *t) {
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->parts[33] |= 1;
        Zombie_SetMotionBlend(t, 0x1B, 0);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Enemy_EndAction(t);
        }
        break;
    }
}

/* Action 4 (down), step 3: gets up in its get-up motion, starting it at once rather than easing from the last motion
   (Zombie_SetMotion, not Zombie_SetMotionBlend), and goes back to idling (action 1, step 0). It turns its set's
   reaction timer off (0xFF) and clears its knock-down count. On a slope the pushes on it fade once the motion is past
   frame 50. Nothing can hit it meanwhile (moveFlags 4). You see it stand up.
   Runs every frame it is in action 4 (Zombie_Downed), step 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GetUpNoBlend(Thing *t) {

    t->moveFlags = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 1;
        Zombie_SetMotion(t, 0x36, 0);
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->posture = 0;
            Enemy_EnterAction(t, 1, 0); /* to Zombie_Idle */
        } else if (t->slope != 0 && !(t->layers[0].frame <= 50.0f)) {
            Zombie_DecayPushes(t);
        }
        break;
    }
}

/* Action 4, steps 10 and 11, piece 3: stays hidden until its set's reaction timer is off (0xFF); then, if the room
   has a respawn point for it (Epp_LookUpRespawnPoint), it goes there with full health, clears its script try count
   (unkD7B) and starts action 10 (Zombie_ReenterRoom) at the step the point names (r->state, the state it comes back
   in).
   Runs every frame it is in action 4 (Zombie_Downed), step 10 (Zombie_Relocate), piece 3; action 4 (Zombie_Downed),
   step 11 (Zombie_RelocateOtherPose), piece 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_RespawnAtRoomPoint(Thing *t) {
    RelocRecord *r;

    t->moveFlags |= 1; /* for this frame: walls do not stop it */
    t->visible = 0; /* not drawn */
    if (gEnemySetTimer[t->set] == 0xFF) {
        r = (RelocRecord *)Epp_LookUpRespawnPoint(t->room, gWorldState.roomVariant[t->room],
                                                                               t->params[9]);
        if (r != NULL) {
            gEnemySets[t->set].dead = 0;
            gEnemySets[t->set].unk43[0] = r->unk1;
            t->pos[0] = r->pos[0];
            t->pos[1] = r->pos[1];
            t->pos[2] = r->pos[2];
            t->rot[1] = r->yaw;
            t->hp = t->maxHp;
            t->unkD7B = 0;
            t->noFloor = 1; /* it is not put on the floor */
            Enemy_EnterAction(t, 0xA,
                                                                                                         r->state);
        }
    }
}

/* Action 4, step 12: gets up in its get-up motion, easing into it from its last motion (Zombie_SetMotionBlend), and
   goes back to idling (action 1 step 0, Zombie_Idle). It turns its set's reaction timer off (0xFF) and clears its
   knock-down count; on a slope the pushes on it fade once the motion is past frame 50. You see it stand up.
   Runs every frame it is in action 4 (Zombie_Downed), step 12.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GetUpBlend(Thing *t) {

    t->moveFlags = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 1;
        Zombie_SetMotionBlend(t, 0x36, 0);
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->posture = 0;
            Enemy_EnterAction(t, 1, 0); /* to Zombie_Idle */
        } else if (t->slope != 0 && !(t->layers[0].frame <= 50.0f)) {
            Zombie_DecayPushes(t);
        }
        break;
    }
}

/* Action 5, step 26: hidden until its enemy set may start; then it lies in its lying motion, from a random frame
   (0 to 69), for that set's delay, tells the other players (event 0x32) and goes on lying (action 1 step 12,
   Zombie_LieStill). It records its pose as 6, lying. Piece 0 runs on into piece 1.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 26.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WaitHiddenThenLieStill(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 6;
        t->visible = 0; /* not drawn */
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            Zombie_SetMotionFromFrame(t, 0x61, 0, (f32)(random_number(1) % 70));
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_ClearAndSendEvent(t, 0);
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0xC;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Action 7 (door), step 0, piece 3: after a wait, goes through the door into the next room. It reads where its door
   link leads (read_zone_link_endpoint): with no link it starts step 2 (Zombie_DoorDelay); a link of bank 0 makes
   it pick what to do next. Meanwhile walls do not stop it, it keeps to its floor, nothing can hit
   it and it moves by its motion's own distance (moveFlags 0xF).
   Runs every frame it is in action 7 (Zombie_UseDoor), step 0 (Zombie_GoThroughDoor), piece 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_LeaveByDoor(Thing *t) {
    WalkLinkView *v = (WalkLinkView *)t;
    u8 bank;
    u8 id;
    u8 unused;

    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) {
        if (read_zone_link_endpoint(v->link, &bank, &id, &unused) == 0) {
            Enemy_EnterAction(t, 7, 2); /* to Zombie_DoorDelay */
            return;
        }
        if (bank == 0) {
            Enemy_EndAction(t);
            return;
        }
        Zombie_FinishRouteToDoor(t, id, v->link);
    }
}

/* Action 7, step 0, piece 5: after a wait, starts its fast walk (motion 8), sets the door going
   (Switch_SetUpFromZone) and goes back to piece 3 with a wait of 0x3C frames (2 seconds at 30 a second).
   Runs every frame it is in action 7 (Zombie_UseDoor), step 0 (Zombie_GoThroughDoor), piece 5.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_OpenDoorAfterWait(Thing *t) {

    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) {
        t->act[2] = 3;
        t->timer1 = 0x3C;
        Zombie_SetMotionBlend(t, 8, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        Switch_SetUpFromZone(t, (u8)t->doorId);
    }
}

/* Action 7, step 1, piece 2: looks 60 game units ahead for a door zone (zone check of kind 1, 50-unit radius). When it
   finds one whose door action is 7 (the enemies' "locked from this side" action in door_zones.c) it starts a walk
   chosen by the slope, for two seconds (0x78 / gFrameStep), cannot be hit and sets its mark 0xD7A to 1 (not known
   yet); for any other door action it picks what to do next.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 1 (Zombie_OpenDoor), piece 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ProbeZoneAhead(Thing *t) {
    f32 v[3];
    f32 r[3];
    s8 dir;

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 60.0f;
    Actor_RotateVector(t, v, r);
    v[0] = t->pos[0] + r[0];
    v[1] = t->pos[1] + r[1];
    v[2] = t->pos[2] + r[2];
    Zone_Trigger(50.0f, v, t, 1);
    if (t->doorPending != 0) {
        switch (t->doorAction) {
        case 7:
            t->act[2]++; /* on to the next piece */
            dir = t->slope;
            if (dir == 1) {
                t->act[3] = 1;
                Zombie_SetMotionBlend(t, 0xC, 0);
            } else if (dir == -1) {
                t->act[3] = 2;
                Zombie_SetMotionBlend(t, 0xE, 0);
            } else {
                t->act[3] = 0;
                Zombie_SetMotionBlend(t, 8, 0);
            }
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            t->timer1 = 0x78 / gFrameStep;
            FIELD(t, s8, 0xD7A) = 1;
            t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
            break;
        default:
            Enemy_EndAction(t);
            break;
        }
    }
}

/* Action 7, step 3, piece 0: starts its idle motion and clears its fast-walk mark.
   Runs on the first frame of action 7 (Zombie_UseDoor), step 3, piece 0. What "ClearDoorway" stands for, the code
   does not show.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ClearDoorwayStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, 0, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    t->unkC37 = 0;
}

/* Action 7, step 3, piece 1: looks 60 game units ahead for a door (zone check of kind 4, 50-unit radius). A door that
   gives it any door action from 1 to 7 (door_zones.c lists them) makes it go through the door (step 0,
   Zombie_GoThroughDoor); with no door it picks what to do next. At the end of its motion it attacks its target when
   it can.
   Runs every frame of action 7 (Zombie_UseDoor), step 3, piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ProbeBlockedZoneAhead(Thing *t) {
    f32 v[3];
    f32 r[3];

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 60.0f;
    Actor_RotateVector(t, v, r);
    v[0] = t->pos[0] + r[0];
    v[1] = t->pos[1] + r[1];
    v[2] = t->pos[2] + r[2];
    Zone_Trigger(50.0f, v, t, 4);
    if (t->doorPending != 0) {
        switch (t->doorAction) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            Enemy_EnterAction(t, 7, 0); /* to Zombie_GoThroughDoor */
            break;
        }
    } else {
        Enemy_EndAction(t);
        return;
    }
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1 &&
        Zombie_CanChaseTarget(t) != 0) {
        Zombie_ChooseActionByTargetHeight(t);
    }
}

/* Action 7, steps 4 and 6, piece 7: waits on the door its enemy set names (its states are listed at the top of
   zombie_enemy45_f2.c). With the way open (1 or 6) it shows its shadow, starts its fast walk and goes back to piece 1
   to come through, for 2 to 6 seconds (60 to 180 frames, from the table D_006E56E0, row by the halfword at 0x3E of its
   set). Shut (2, 3 or 4) it goes on to piece 4 with motion 0x57. With no such door (0) or a door it waits at (5) it
   keeps waiting.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 4 (Zombie_ComeInDoor), piece 7; action 7 (Zombie_UseDoor),
   step 6 (Zombie_ComeInLinkedDoor), piece 7.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WaitForDoorSwitch(Thing *t) {
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    switch (Switch_GetStatus(gEnemySets[t->set].unk23[1])) { /* the door its set names */
    case 1:
    case 6:
        t->act[2] = 1;
        t->shadow = 1;
        t->cameThrough = 1;
        t->timer1 = D_006E56E0[D_0071A06E[t->set].v];
        Zombie_SetMotionBlend(t, 8, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        return;
    case 2:
    case 3:
    case 4:
        t->act[2] = 4;
        Zombie_SetMotionBlend(t, 0x57, 0);
    /* match: these run on to a return; with a break above and no empty cases the code is 5 instructions too long. */
    case 0:
    case 5:
    default:
        return;
    }
}

/* Kind 5 zombies: picks how to idle: walk its route (step 1) when its word at 0xD60 is not 0 (it is in its zone),
   else patrol (step 10), and tells the other players.
   Runs when a zombie of kind 5 ends a move: Enemy_SaveOldActionAndEnd runs the chooser of its kind
   (gZombieChoosersAfterMove).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChooseIdleStep(Thing *t) {
    if (FIELD(t, s16, 0xD60) != 0) {
        t->nextStep = 1;
    } else {
        t->nextStep = 0xA;
    }
    t->act[0] = ZOMBIE_ACT_MOVE;
    t->act[1] = t->nextStep;
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}

/* Picks the step of action 1 for going to its target: uphill step 7 (Zombie_ChaseSlopePlus), downhill step 8
   (Zombie_ChaseSlopeMinus), else the plain chase (step 4, Zombie_Chase).
   Called by Zombie_ChooseBaseAction.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChooseGoToTargetStep(Thing *t) {
    s8 mode = t->slope;

    if (mode == 1) {
        t->act[1] = 7;
    } else if (mode == -1) {
        t->act[1] = 8;
    } else {
        t->act[1] = 4;
    }
}

/* Action 3, step 0: picks one of the flinch motions at random, from one list for a hit on side 0 (hitWhere) and
   another for any other side. The lists hold motion numbers from 300 (0x12C) up, so taking 300 away gives which
   flinch (Zombie_Flinch adds it to its first flinch motion); 0 when none will do.
   Called by Zombie_EnterHitReactionByKind.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_PickFlinchMotion(Thing *t) {
    List3 a;
    List3 b;
    s32 r;

    if (t->hitWhere == 0) {
        a = D_0023AE48;
        r = pick_random_available_motion(t, &a);
    } else {
        b = D_0023AE50;
        r = pick_random_available_motion(t, &b);
    }
    if (r != 0) {
        r -= 0x12C;
    }
    t->act[1] = 0;
    t->act[3] = r;
}

/* Picks one of the motions for a hit that knocks it down, at random from one of two lists by where the hit landed:
   action 3 step 4 (Zombie_StandUp), with argument 0 for motion 0x140 and 1 for 0x141, or action 1 step 0
   (Zombie_Idle) when none will do. It makes its hit sound (sound 0xA) unless its byte at 0x13E is set (not known
   yet).
   Called by Zombie_EnterHitReaction, Zombie_EnterHitReactionByKind and Zombie_StartHurtStep.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_PickStagger(Thing *t) {
    List2 a;
    List2 b;
    s32 r;
    s32 d;
    s32 v;

    if (t->hitWhere == 0) {
        a = D_0023AE58;
        r = pick_random_available_motion(t, &a);
    } else {
        b = D_0023AE5C;
        r = pick_random_available_motion(t, &b);
    }
    switch (r) {
    case 0x140:
        d = 4;
        v = 0;
        break;
    case 0x141:
        d = 4;
        v = 1;
        break;
    default:
        t->act[0] = ZOMBIE_ACT_MOVE;
        d = 0;
        v = 0;
        break;
    }
    t->act[1] = d;
    t->act[3] = v;
    if (t->pad120[0x13E - 0x120] == 0) {
        request_spatial_actor_sound_bank12(t, 0xA, 0);
    }
}
