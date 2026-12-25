/* FILE 1 ONLY | game > enemies > licker > licker_steps_f1.c */
/* The licker (enemy type 0), File 1: its steps for moving to another surface, walking to a goal and resting there,
   holding its target, being knocked off a wall or ceiling, coming back from hiding and dropping in; then how it builds
   its pose and position each frame and how it reacts to its target. licker.c's file top lists every action and step.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "vu0.h"
#include "actor_step.h"
#include "gamma_hunter_f1.h"
#include "actor_motion_step.h"
#include "game_enemies_licker_decls.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "gamma_hunter.h"
#include "avatar_scene_f1_decls.h"
#include "enums/act_licker.h"
#include "enums/scenario.h"
#include "game_enemies_licker_types.h"

/* The licker's own fields, which thing.h does not have yet. */

typedef struct {
    f32 speed;
    f32 unk4;
    f32 unk8;
} SpeedRow;

/* A scene relocation record: where an enemy comes back. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u16 yaw;
    s32 pos[3];
} RelocRecord;

/* The bones of a model that object.h and model.h do not name yet. */

extern f32 D_00239E14;
extern u8 gFrameStep; /* frames per game frame */
extern SpeedRow gEnemySpeeds[];
extern EnemySet gEnemySets[];

void Quat_AlignToAxis(f32 *q, f32 *v, s8 mode);
void Enemy_SendChangedMessage(Thing *t, s32 a);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
RelocRecord *Epp_LookUpRespawnPoint(u16 a, u16 b, u16 slot);
void Char_BounceHeadingOffWall(Actor *t, f32 *v);
void Licker_StartFall(Thing *t, f32 height, f32 speed);

void Quat_FromDirections(f32 *a, f32 *b, f32 *q);
void PointToPoint(f32 *out, f32 *a, f32 *b);
s32 get_first_room_owner(s32 room);
s16 Licker_GetFacingAngle(Thing *t);
s32 Licker_PickResponseAction(Thing *t);
void flQuatMul(f32 *a, f32 *b, f32 *out);
void Licker_SetMotion(Thing *t, s32 motion,
                                                                                     f32 start);
s16 S16_ClampAbs(s16 v, s16 limit);
void Licker_PickIdleStep(Thing *t);
void Task_CopyMatricesScaledByFrame();
void Licker_LeaveRestingPoseStep(Thing *t);
void Licker_ChangeAction(Thing *t, s32 act, s32 step);

/* Answers whether one yes/no mark (bit number `bit`, 0 to 31) of a number holding 32 such marks (word) is set. The
   licker's goal steps use it on the story's event flags.
   Code note: passing the number in as a parameter makes the compiler test it in the original's order, so the rebuilt
   code is the same.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
static inline s32 IsBitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

/* Code note: the original reads each goal's depth through its own name (D_006DB674[i].z), so this file does too; the
   rebuilt code is the same. */
s8 Nav_NextPoint(f32 *out, f32 *to, f32 *from);

void Licker_SnapToSurface(Thing *t);
void Licker_RestoreStepMotion(Thing *t, s8 kind);

/* Action 1 (moving about), step 15 (File 2: step 12): the licker crawls from one surface onto another without
   stopping, so you see it climb from floor to wall, wall to ceiling or round a corner. Nothing can hit it meanwhile.
   The code that finds the new surface (Licker_FollowSurfaceEdge, Licker_StepOntoWallAhead) picks the first piece
   (act[2]); the step it came from waits in act[3].
   Pieces:
     0  a wall straight ahead: the turning motion 8, or 14 or 15 when it was crawling sideways (motions 10 and 11);
        then piece 4
     1  round the edge of the surface it is on: motion 9, or 16 or 17 when sideways; then piece 4
     2  between floor and wall: as piece 0, remembering the motion it had; then piece 5
     3  between wall and ceiling: as piece 0; then piece 6
     4  when the motion ends: back to the step it came from, lined up with and stuck to the new surface
     5  the same, its posture swapped between floor (0) and wall (1)
     6  the same, its posture swapped between wall (1) and ceiling (2)
   Runs every frame it is in action 1 (Licker_RunMovingAction), step 15.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_ChangeSurfaceStep(Thing *t) {
    t->noFloor = 1; /* it is not put on the floor */
    t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0: /* a wall ahead: motion 14 or 15 after a sideways crawl (10 or 11), else 8; then piece 4 */
        t->act[2] = 4;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        if (t->motion == 10) {
            Licker_SetMotion(t, 0xE, 0.0f);
        } else if (t->motion == 11) {
            Licker_SetMotion(t, 0xF, 0.0f);
        } else {
            Licker_SetMotion(t, 8, 0.0f);
        }
        break;
    case 1: /* round an edge: motion 16 or 17 after a sideways crawl (10 or 11), else 9; then piece 4 */
        t->act[2] = 4;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        if (t->motion == 10) {
            Licker_SetMotion(t, 0x10, 0.0f);
        } else if (t->motion == 11) {
            Licker_SetMotion(t, 0x11, 0.0f);
        } else {
            Licker_SetMotion(t, 9, 0.0f);
        }
        break;
    case 2: /* start a change between floor and wall, keeping the motion it had; then piece 5 */
        t->act[2] = 5;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        ((Licker *)t)->unkD30 = t->motion; /* remember the motion it had (at 0xD30) */
        if (t->motion == 10) {
            Licker_SetMotion(t, 0xE, 0.0f);
        } else if (t->motion == 11) {
            Licker_SetMotion(t, 0xF, 0.0f);
        } else {
            Licker_SetMotion(t, 8, 0.0f);
        }
        break;
    case 3: /* start a change between wall and ceiling; then piece 6 */
        t->act[2] = 6;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        if (t->motion == 10) {
            Licker_SetMotion(t, 0xE, 0.0f);
        } else if (t->motion == 11) {
            Licker_SetMotion(t, 0xF, 0.0f);
        } else {
            Licker_SetMotion(t, 8, 0.0f);
        }
        break;
    case 4: /* the motion has ended: go back to the step it came from (kept in act[3]), stuck to the new surface */
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->skipRootMotion = 1; /* its animation does not move it this frame */
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            Licker_RestoreStepMotion(t, t->act[1]);
            Quat_AlignToAxis(((Licker *)t)->tilt, ((Licker *)t)->normal,
                                                                          (s8)t->posture);
            Licker_SnapToSurface(t);
            t->tellOthers = 7; /* online: message 7 sends its actions, timers, place and the wall it is on */
        }
        break;
    case 5: /* the motion has ended: swap floor and wall, then back to the step it came from */
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->skipRootMotion = 1; /* its animation does not move it this frame */
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            if (t->posture == 1) {
                t->posture = 0;
            } else {
                t->posture = 1;
            }
            Licker_RestoreStepMotion(t, t->act[1]);
            Quat_AlignToAxis(((Licker *)t)->tilt, ((Licker *)t)->normal,
                                                                          (s8)t->posture);
            t->tellOthers = 7; /* online: message 7 (as above) */
        }
        break;
    case 6: /* the motion has ended: swap wall and ceiling, then back to the step it came from */
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->skipRootMotion = 1; /* its animation does not move it this frame */
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            if (t->posture == 1) {
                t->posture = 2;
            } else {
                t->posture = 1;
            }
            Licker_RestoreStepMotion(t, t->act[1]);
            Quat_AlignToAxis(((Licker *)t)->tilt, ((Licker *)t)->normal,
                                                                          (s8)t->posture);
            t->tellOthers = 7; /* online: message 7 (as above) */
        }
        break;
    }
    /* Put its new position into its matrix (the position part, entries 12 to 14). */
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
}

/* Action 1 (moving about), step 18: in one Hellfire room the story's event flags 0x85 to 0x87 each send the licker
   to a goal point (Licker_StartEventAction). It runs every frame of the walk; you see it crawl (motion 7) to that
   spot. It follows a route: a chain of nodes (points on the paths enemies walk) toward the goal, turning toward each
   node, and heads straight for the goal once the route runs out. Within 200 game units, or 300 once it has been off
   the route for 120 frames (4 seconds at 30 a second), it turns to face the goal and, once facing it, rests there
   (step 19). It gives up and idles when the flag goes down.
   The goal's number is its event flag's number: 0x85 to 0x87 pick the three points in D_006DBCB0 (the goal list)
   and the matching entry of D_006DB674 / D_006DB67C (the same points as the route code reads them).
   Runs every frame it is in action 1 (Licker_RunMovingAction), step 18.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_WalkToGoalStep(Thing *t) {
    f32 dist;
    f32 dx;
    f32 dz;
    s16 d;

    switch (t->act[2]) {
    case 0: /* start walking; act[3] is the goal's number (also the event flag it watches), kept in pickup */
        t->act[2]++; /* on to the next piece */
        Licker_SetMotion(t, 7, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->pickup = t->act[3];
        t->node = 0xFF;
        t->nextNode = Nav_NextPoint(t->goalPos, (f32 *)(D_006DBCB0 + (t->pickup - 0x85) * 12), t->pos);
        if (t->nextNode != 0xFF) {
            Enemy_SendChangedMessage(t, 0x38); /* online: message 0x38 sends its next route node */
        }
        t->timer1 = 0; /* counts the frames it heads straight for the goal */
        break;
    case 1:
        /* Play the animation on at its walking speed (its row of gEnemySpeeds); the animation moves it. */
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow].speed);
        dx = D_006DB674[t->pickup].x - t->pos[0];
        dz = D_006DB67C[t->pickup][0] - t->pos[2];
        dist = Math_SafeSqrt(dx * dx + dz * dz);
        /* Near the goal: turn to face it; once within about 11 degrees (0x800), rest there (step 19). */
        if (dist < 200.0f || (dist < 300.0f && t->timer1 > 0x78)) {
            d = (s16)Geom_HeadingTo(t->pos, (f32 *)(D_006DBCB0 + (t->pickup - 0x85) * 12)) - t->rot[1];
            if (d < 0x800 && d > -0x800) {
                Licker_ChangeAction(t, 1, 0x13);
                t->act[3] = t->pickup;
            } else {
                t->rot[1] += S16_ClampAbs(d, t->turnSpeed2);
            }
            break;
        }
        /* On the route: within 50 game units of a node, head for the next. Past the route's end: head for the goal. */
        if (t->nextNode != 0xFF && t->node != t->nextNode) {
            dx = t->goalPos[0] - t->pos[0];
            dz = t->goalPos[2] - t->pos[2];
            if (Math_SafeSqrt(dx * dx + dz * dz) < 50.0f) {
                t->node = t->nextNode;
                t->nextNode = Nav_NextPoint(t->goalPos, (f32 *)(D_006DBCB0 + (t->pickup - 0x85) * 12), t->pos);
                if (t->nextNode != 0xFF) {
                    Enemy_SendChangedMessage(t, 0x38); /* online: its next route node */
                }
            }
        } else {
            *(Vec3 *)t->goalPos = D_006DB674[t->pickup];
            t->timer1++;
        }
        t->rot[1] += S16_ClampAbs((s16)Geom_HeadingTo(t->pos, t->goalPos) - t->rot[1], t->turnSpeed2);
        /* The goal's event flag went down: give up and idle. */
        if (!IsBitSet(gWorldState.flagBanks[6][t->pickup >> 5], t->pickup & 0x1F)) {
            Licker_PickIdleStep(t);
        }
        break;
    case 10:
    case 11:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 1 (moving about), step 19: the licker rests in its crouch (motion 4, or 5 on the ceiling) at the goal the
   story sent it to. Each time its wait (timer1) runs out it looks again: on the console that runs the room (the
   room's owner), one time in 2 it reaches for the goal (step 20); otherwise it waits 3 more seconds. If the goal's
   event flag has gone down by then, it idles instead.
   Runs every frame it is in action 1 (Licker_RunMovingAction), step 19.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_RestWhileFlagStep(Thing *t) {
    f32 start;

    switch (t->act[2]) {
    case 0: /* crouch; coming back from reaching (step 20) it starts at the crouch's animation frame 22 */
        t->act[2]++; /* on to the next piece */
        if (t->prevAct[1] == 0x14) {
            start = 22.0f;
        } else {
            start = 0.0f;
        }
        switch (t->posture) {
        case 0:
        case 1:
            Licker_SetMotion(t, 4, start);
            break;
        case 2:
            Licker_SetMotion(t, 5, start);
            break;
        }
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->pickup = t->act[3];
        return;
    case 1: /* rest; when the wait is over, the room's owner may send it to reach (step 20), else wait 3 s more */
        if (--t->timer1 < 0) {
            if (gGame.playerNo == get_first_room_owner(t->room) && (random_number(1) & 1)) {
                Licker_ChangeAction(t, 1, 0x14);
                t->act[3] = t->pickup;
            } else {
                t->timer1 = 180 / gFrameStep; /* 180 60ths of a second: 3 seconds */
            }
            if (!IsBitSet(gWorldState.flagBanks[6][t->pickup >> 5], t->pickup & 0x1F)) {
                Licker_PickIdleStep(t);
            }
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        return;
    case 10: /* piece 10 (asked for from the resting crouch): start the step again at piece 0 */
        t->act[2] = 0;
        break;
    }
}

/* Code note: the original was built with other compiler settings here (match: built as -O4,s; the lower level keeps
   the Mat44 address in another place); the pragma lines below switch to them so the rebuilt code is the same. */
#pragma push
#pragma optimization_level 4
#pragma optimize_for_size on

/* Action 2 (attacking), step 3: the licker holds the character it caught. You see it pin them and strike (its holding
   motion, 0x1D) up to four times, its body stretched to the height between the two, until they break free. Then it
   lets go (motion 0x1E) and crouches, or falls (action 3 step 4, Licker_FallFromSurfaceStep) when it has no health.
   Runs every frame it is in action 2 (Licker_RunAttackAction), step 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_HoldTargetStep(Thing *t) {
    Licker *licker = (Licker *)t;
    DrawObjFull *target = t->target;
    Vec3 off = D_006DBCD8;
    void *task;
    f32 factor;

    if (target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0: /* start the hold (motion 0x1D, four loops at most), placed beside the target by its facing */
        t->act[2]++; /* on to the next piece */
        Licker_SetMotion(t, 0x1D, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->timer1 = 4;
        flvecRotY(&off.x, kTwoPi * (f32)(Licker_GetFacingAngle(t) & 0xFFFF) / 65536.0f);
        t->pos[0] = target->pos[0] + off.x;
        t->pos[2] = target->pos[2] + off.z;
        licker->unkD32 = 1; /* a mark at 0xD32: 1 now, 0 once the carrying job starts (use not known yet) */
        break;
    case 1: /* hold until the target breaks free (grabAnswer 4), is no longer held (motionKind 0xB0), or 4 loops pass */
        if (t->grabAnswer == 4 || target->motionKind != 0xB0) {
            t->act[2]++; /* on to the next piece */
            Licker_SetMotion(t, 0x1E, 0.0f);
        } else if (Actor_AdvanceMotionTracks(t, 1.0f) == 2) {
            if (--t->timer1 <= 0) {
                t->act[2]++; /* on to the next piece */
                target->unkB1C[2] = 0x63; /* the held character's grab answer (0xB1E): 0x63 (99), the hold is over,
                                             as the zombies' grabs also set it */
                Licker_SetMotion(t, 0x1E, 0.0f);
            }
        }
        /* At animation frame 18: start a job (a small task the game runs each frame) that copies the held
           character's place onto the licker's model (Task_CopyMatricesScaledByFrame); 0x24 goes in the job's
           fourth byte (use not known yet). */
        if (t->layers[0].frame == 18.0f) {
            task = create_callback_task(t, Task_CopyMatricesScaledByFrame);
            if (task != NULL) {
                licker->unkD32 = 0;
                ((u8 *)task)[3] = 0x24;
            }
        }
        /* Stretch one bone of its body (the second in its model's list at 0x890) along its length so it reaches the
           target: unkC40 is the height between a bone of the licker (at 0x860) and one of the target (at 0x870),
           over 50 game units, over the licker's height scale. */
        t->unkC40 =
            (((ModelBones *)t->model)->unk860->m[3][1] - ((ModelBones *)target->model)->unk870->m[3][1]) / 50.0f /
            t->scale[1];
        flmatScaleFactor33(((ModelBones *)t->model)->unk890 + 1, 1.0f, 1.0f, t->unkC40);
        break;
    case 2: /* let go (motion 0x1E), shrinking the stretch back; then crouch (step 13), or fall with no health */
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp > 0) {
                Licker_ChangeAction(t, 1, 0xD);
                t->act[2] = 2;
            } else {
                Licker_ChangeAction(t, 3, 4); /* to Licker_FallFromSurfaceStep */
            }
        }
        if (10.0f == t->layers[0].frame) {
            licker->unkD32 = 1; /* animation frame 10: the mark at 0xD32 back to 1 */
        }
        /* The stretch shrinks back to its own size over the let-go motion (unk1E8: its length in animation frames). */
        factor = t->unkC40 - (t->unkC40 - 1.0f) / licker->unk1E8 * t->layers[0].frame;
        factor /= t->scale[2];
        flmatScaleFactor33(((ModelBones *)t->model)->unk890 + 1, 1.0f, 1.0f, factor);
        break;
    case 12: /* piece 12 (asked for from another pose): start the step again at piece 0 */
        t->act[2] = 0;
        break;
    }
}
#pragma pop

/* Action 3 (hurt), step 3: a hit knocks the licker off the wall or ceiling it holds on to. You see it jerk (motion
   0x24), fly off the surface turning face down, then drop (motion 0x25) to the floor, where it is down.
   Runs every frame it is in action 3 (Licker_RunHurtAction), step 3.
   Code note: this copy is not yet the same as the original (one machine instruction more: the original loads 5.0
   before it counts act[2] up), so the build uses the original code here; the game plays the same.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING /* 192 instructions, not 191: the original loads 5.0 before it counts act[2] up */
void Licker_KnockedOffSurfaceStep(Thing *t) {
    Licker *licker = (Licker *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Licker_SetMotion(t, 0x24, 0.0f);
        break;
    case 1: /* at frame 8 it is pushed off, straight out from the surface */
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame < 8.0f)) {
            t->act[2]++; /* on to the next piece */
            /* For 16 60ths of a second (a quarter of a second; a count at 0xC, divided by gFrameStep) it flies
               straight out from the surface at 5 game units a 60th; gravity (unkD0) pulls gFrameStep units a frame
               more each frame. */
            *(s16 *)t->unkC = 16 / gFrameStep;
            Vec3_Scale(licker->fall, licker->normal, 5.0f * (f32)(u32)gFrameStep);
            licker->fall[1] = 0.0f;
            t->unkD0 = (f32)(u32)gFrameStep;
        }
        break;
    case 2: /* flies off, turning to face down, then starts falling to the floor (motion 0x25) */
        licker->fall[1] -= t->unkD0;
        Vec3_Add(t->pos, t->pos, licker->fall);
        /* While the count runs: tip its up direction down a little each frame (by the constant D_00239CF0), turning it
           face down; when it ends: stop flying sideways and face fully down. */
        if (--*(s16 *)t->unkC > 0) {
            licker->normal[1] -= D_00239CF0;
            flvecNormalize(licker->normal);
            Quat_AlignToAxis(licker->tilt, licker->normal, 1);
        } else if (*(s16 *)t->unkC == 0) {
            licker->fall[2] = 0;
            licker->fall[0] = 0;
            licker->normal[1] = -2.0f;
            flvecNormalize(licker->normal);
            Quat_AlignToAxis(licker->tilt, licker->normal, 1);
        }
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->noFloor = 1; /* it is not put on the floor */
            Licker_SetMotion(t, 0x25, 0.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            /* The height to fall (unkC40): down to a little above the floor (the constant D_00239E80); never 0
               (then the tiny constant D_00239E14). */
            t->unkC40 = t->pos[1] - (D_00239E80 + licker->floorY);
            if (t->unkC40 == 0.0f) {
                t->unkC40 = D_00239E14;
            }
            t->posture = 0;
            Char_BounceHeadingOffWall(&t->actor, licker->normal);
            Licker_StartFall(t, t->unkC40, -10.0f); /* falling at 10 game units a frame to start */
        }
        break;
    case 3: /* falls until it reaches the floor, then is down (action 4, step 0) */
        t->noFloor = 1; /* it is not put on the floor */
        licker->fall[1] -= t->unkD0;
        t->pos[1] += licker->fall[1];
        if (--t->timer1 < 0 || t->pos[1] <= D_00239E80 + licker->floorY) {
            Licker_ChangeAction(t, 4, 0); /* to Licker_FallDownStep */
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}
#endif

/* Action 5 (hidden), step 1: a licker that died and comes back later. It stays hidden, with its health back, until its
   enemy set's timer has run out; you then see it walk in at the room's respawn point for it (step 3), or drop in from
   400 game units above the floor where it died (step 2).
   Runs every frame it is in action 5 (Licker_RunHiddenAction), step 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_ReturnFromHidingStep(Thing *t) {
    Licker *licker = (Licker *)t;
    RelocRecord *record;
    s8 step;

    t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    switch (t->act[2]) {
    case 0: /* hide, with full health, and start its set's timer */
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        t->color[3] = t->color[0] = t->color[1] = t->color[2] = 0xFF;
        t->hp = t->maxHp;
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        Enemy_StartReactionTimer(t);
        break;
    case 1: /* the timer has run out: come back at the room's place for it, or drop in from above */
        if (gEnemySetTimer[t->set] == 0xFF) { /* 0xFF: the set's timer has run out (stopped) */
            /* Its respawn point from the room's .epp file (the room's list of enemy places), found by two keys its set
               gave it (unkB99 and params[9]). */
            record = Epp_LookUpRespawnPoint(
                t->room, licker->unkB99, t->params[9]);
            if (record != NULL) {
                t->pos[0] = record->pos[0];
                t->pos[1] = record->pos[1];
                t->pos[2] = record->pos[2];
                t->rot[1] = record->yaw;
                Licker_ChangeAction(t, 5, 3); /* to Licker_WalkInStep */
            } else {
                t->pos[1] = 400.0f + licker->floorY;
                Licker_ChangeAction(t, 5, 2); /* to Licker_DropInStep */
            }
            /* Note the hidden step (+1) in its enemy set and tell the other players (message 0x32). */
            step = t->act[1] + 1;
            t->unkC2B = step; /* and in a byte of its own (0xC2B) */
            gEnemySets[t->set].hiddenStep = step;
            Enemy_SendChangedMessage(t, 0x32);
        }
        break;
    }
}

/* Action 5 (hidden), step 2: the licker comes back by dropping from the ceiling. You see it appear above, fall and
   land, then it starts moving about (action 1). Its falling motion's 20 animation frames are stretched to last as long
   as the fall.
   Runs every frame it is in action 5 (Licker_RunHiddenAction), step 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_DropInStep(Thing *t) {
    Licker *licker = (Licker *)t;
    f32 height;

    t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    switch (t->act[2]) {
    case 0: /* appear on the ceiling and start the drop (motion 0x13), timed to the fall */
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        t->posture = 2;
        Licker_SetMotion(t, 0x13, 0.0f);
        /* The height to fall (unkC40), never 0 (then the tiny constant D_00239E14). timer1 gets the fall's frames,
           times gFrameStep: 60ths of a second. */
        height = t->pos[1] - licker->floorY;
        t->unkC40 = height;
        if (height == 0.0f) {
            t->unkC40 = D_00239E14;
        }
        Licker_StartFall(t, t->unkC40, 0.0f);
        t->timer1 *= gFrameStep;
        break;
    case 1: /* fall; the motion plays its 20 frames over the fall's length; land on the floor (motion 0x14) */
        t->noFloor = 1; /* it is not put on the floor */
        licker->fall[1] -= t->unkD0; /* gravity (unkD0): faster each frame */
        t->pos[1] += licker->fall[1];
        if (Actor_AdvanceMotionTracks(t, 20.0f / (f32)t->timer1) > 0) {
            t->act[2]++; /* on to the next piece */
            t->posture = 0;
            Char_BounceHeadingOffWall(&t->actor, licker->normal);
            t->pos[1] = licker->floorY;
            Licker_SetMotion(t, 0x14, 0.0f);
        }
        if (t->pos[1] < licker->floorY) {
            t->pos[1] = licker->floorY;
        }
        break;
    case 2: /* landed: no longer hidden (tell the other players), then move about (action 1) */
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->unkC2B = 0;
            gEnemySets[t->set].hiddenStep = 0;
            Enemy_SendChangedMessage(t, 0x32);
            Licker_ChangeAction(t, 1, 0); /* to Licker_IdleStep */
        }
        break;
    }
}

/* Places and turns the licker for drawing each frame, so you see it where it is, turned the right way and flat on its
   wall or ceiling. It builds its matrix (the table of 16 numbers the game draws a model with: its turn and its place)
   from its rotation and the tilt of the surface it holds, moves it by its own movement and the outside push stored
   for this frame, and clears both. In Hellfire's room 0x1B it keeps a ceiling licker from going past a set point.
   Called by Licker_AlignAndMove, Licker_ApplyTiltAndMove, Licker_FollowSurfaceEdge and Licker_StepOntoWallAhead.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_BuildMatrixAndMove(Thing *t) {
    Licker *licker = (Licker *)t;
    f32 move[3];
    f32 rot[16];
    f32 limit;
    f32 *mtx = t->mtx;

    /* Its turn, then the tilt of the wall or ceiling it clings to. */
    flmatInit(mtx);
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)mtx);
    if (t->posture != 0) {
        flQuatCnv(licker->tilt, rot);
        flmatMul33_2(mtx, rot);
    }
    /* Move by its own movement (turned the way it faces) and this frame's push, then clear both. */
    flvecApplyMat33(move, licker->move, mtx);
    t->pos[0] += move[0] + licker->push[0];
    t->pos[1] += move[1] + licker->push[1];
    t->pos[2] += move[2] + licker->push[2];
    licker->move[2] = 0;
    licker->move[1] = 0;
    licker->move[0] = 0;
    licker->push[2] = 0.0f;
    licker->push[1] = 0.0f;
    licker->push[0] = 0.0f;
    /* Hellfire, room 0x1B: a licker on the ceiling may not go further than 11,640 game units (0x2D78) along the
       room's depth (z, the third of its three place numbers). */
    if (gOptions.scenario == SCENARIO_HELLFIRE && gOptions.room == 0x1B && t->posture == 2) {
        limit = (f32)0x2D78;
        if (!(t->pos[2] <= limit)) {
            t->pos[2] = limit;
        }
    }
    /* Its place goes in the matrix's place slots (12 to 14). */
    mtx[12] = t->pos[0];
    mtx[13] = t->pos[1];
    mtx[14] = t->pos[2];
}

/* After the licker has crawled onto another surface, starts again the animation of the step it was in (kind, an
   action 1 step), so you see it carry on as before:
   - route walk and walking chase (steps 1 and 5): the walk (motion 6);
   - running chase, back away and walk onto the ceiling (6, 11 and 17): the run (motion 7);
   - the side-steps (7, 9 and 12): the sideways crawl that matches the turn it made (motion 10 after 14 or 16, 11 after
     15 or 17);
   - any other: the idle (motion 0; 1 on the ceiling).
   Called by Licker_ChangeSurfaceStep.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_RestoreStepMotion(Thing *t, s8 kind) {
    switch (kind) {
    case 1:
    case 5:
        Licker_SetMotion(t, 6, 0.0f);
        break;
    case 6:
    case 11:
    case 17:
        Licker_SetMotion(t, 7, 0.0f);
        break;
    case 7:
    case 9:
    case 12:
        if (t->motion == 14 || t->motion == 16) {
            Licker_SetMotion(t, 0xA, 0.0f);
        } else if (t->motion == 15 || t->motion == 17) {
            Licker_SetMotion(t, 0xB, 0.0f);
        }
        break;
    default:
        switch (t->posture) {
        case 0:
            Licker_SetMotion(t, 0, 0.0f);
            break;
        case 1:
            Licker_SetMotion(t, 0, 0.0f);
            break;
        case 2:
            Licker_SetMotion(t, 1, 0.0f);
            break;
        }
        break;
    }
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Returns the direction (0x10000 a full turn) from the licker to a point, as the licker sees it on the surface it
   holds on to, so it can turn toward where it is going on a wall or ceiling too.
   Called by Licker_SteerOffSurface and Licker_Update (both still in machine code, not decompiled yet).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s16 Licker_GetHeadingToPoint(Thing *t, f32 *target) {
    Licker *licker = (Licker *)t;
    Vec3 rel;
    Vec3 origin = {0};
    Vec3 b = D_006DBD80; /* straight up: 0, 1, 0 */
    Vec3 a = D_006DBD90; /* straight down: 0, -1, 0 */
    f32 m[16];
    f32 q2[4];
    f32 q1[4];
    f32 q0[4];
    s16 r;

    switch (t->posture) {
    case 0: /* on the floor: the plain heading */
        r = Geom_HeadingTo(t->pos, target);
        break;
    case 1: /* on a wall: turn the target's offset as if the wall were the floor, then take the heading */
        Quat_FromDirections(licker->normal, &b.x, q0);
        flQuatCnv(q0, m);
        PointToPoint(&rel.x, target, t->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = Geom_HeadingTo(&origin.x, &rel.x);
        break;
    case 2: /* on the ceiling: the same, with one more turn for upside down */
        Quat_FromDirections(&a.x, licker->normal, q2);
        Quat_FromDirections(licker->normal, &b.x, q1);
        flQuatMul(q2, q1, q0);
        flQuatCnv(q0, m);
        PointToPoint(&rel.x, target, t->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = Geom_HeadingTo(&origin.x, &rel.x);
        break;
    }
    return r;
}

/* The licker picks its next move toward its target, unless the Hellfire event (Licker_StartEventAction) sends it to a
   goal first. You see it start a chase, an attack or a turn. A target that interests it little (interest below 250;
   interest is a score that builds while it senses you, 4000 is strong) sends it back to idling; a target well to
   the side gets a turn to face it first.
   Called by Licker_IdleStep, Licker_LookAroundStep, Licker_WalkRouteStep and tick_spin_in_place.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_ReactToTarget(Thing *t) {
    s8 pick;

    /* A scenario event may send it somewhere first. */
    if (Licker_StartEventAction(t) != 0) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    /* Too little interest in its target (below 250): idle. */
    if (t->interest[(u8)t->targetIsNpc][t->targetIndex] < 250) {
        Licker_PickIdleStep(t);
        return;
    }
    pick = Licker_PickResponseAction(t);
    if (pick < 0) {
        return; /* it stays in the step it is in */
    }
    /* A chase or close answer with the target more than about 11 degrees to the side: turn to face it first (step 4),
       keeping the chosen step in act[3] for after. */
    if (t->act[0] == LICKER_ACT_RUN_MOVING_ACTION && (pick == 1 || pick == 3) &&
        (t->targetAngle < -0x800 || t->targetAngle > 0x800)) {
        t->act[3] = t->act[1];
        t->act[1] = 4;
    }
    /* Crouched (motion 4 or 5) and starting a move other than looking round (2) or crouching (13): start by leaving
       the crouch (piece 10). A reach or pounce (action 2, steps 1 and 2) from any other motion starts at piece 12. */
    if (t->act[0] == LICKER_ACT_RUN_MOVING_ACTION && t->act[1] != 2 && t->act[1] != 13 &&
        (t->motion == 4 || t->motion == 5)) {
        t->act[2] = 10;
    } else if (t->act[0] == LICKER_ACT_RUN_ATTACK_ACTION && (t->act[1] == 1 || t->act[1] == 2) && t->motion != 4 &&
               t->motion != 5) {
        t->act[2] = 12;
    }
    Licker_SetStepTimers(t);
    t->tellOthers = 7; /* online: message 7 sends its actions, timers, place and the wall it is on */
}
