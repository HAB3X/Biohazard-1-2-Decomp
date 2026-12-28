/* BOTH GAMES | game > enemies > giant bee > giant_bee.c */
/* The giant bee (enemy type 6): the steps it shares in both games for idling, walking about, flying, being hurt and
   being down, and the helpers they use to cling to walls and ceilings.

   Where it holds on: t->posture is 0 on the floor, 1 on a wall, 2 on the ceiling, 3 in the air (flying).
   Its actions (act[0]): 1 moving, 2 attacking, 3 hurt, 4 down or dead, 5 hidden until its enemy set lets it appear,
   10 respawned. Each action has one function that runs the step in act[1] from a table (step_tables_f1.c,
   step_tables_f2.c):
     Action 1 (GiantBee_Move): 0 IdleStep, 1 WalkAboutStep, 2 TakeOffStep, 3 TakeOffFromWallStep, 4 ChaseTarget,
       5 Descend, 6 EmergeOntoWallStep, 7 ChangeSurfaceStep, 8 TurnInPlaceStep, 9 WaitUnhittableStep, 10 StandStep,
       11 WanderInAir, 12 DescendAndWatchStep, 13 FlyToPointHeightStep, 14 HoverNearPointStep, 15 SwoopAndBob,
       16 GlideStopAndGo.
     Action 2 (GiantBee_Attack): 0 DartAttackStep (giant_bee_dart_and_swoop_f1.c, giant_bee_dart_and_swoop_f2.c),
       1 StingDive (flight.c).
     Action 3 (GiantBee_Hurt): 0 FallAndLandStep, 1 and 2 FallAndLandStepCopy, 3 FlinchInAirStep, 4 and 5 SinkToFloor,
       6 StaggerStep, 7 FallFromWallStep, 8 FallFromCeilingStep, 9 DieOnFloorStep, 10 DieInAir.
     Action 4 (GiantBee_Down): 0 FadeAwayStep, 1 GetUpStep, 2 Respawn.
     Action 5 (GiantBee_Hidden): 0 and 1 StayHidden, 2 WaitToAppearStep, 3 AppearOnWallNowStep, 4 AppearOnWallStep.
   Each step runs once a frame (30 a second in play). act[2] is the piece of the step it is in; a step starts at piece
   0. Its kind (unk_4, from its enemy set): kind 0 roams and chases; kind 1 stays near one point
   (gGiantBeeHoverPoint).

   How the games differ: each game writes the moving and hidden actions in its own file (giant_bee_f1.c,
   giant_bee_f2.c); File 2's hurt step 10 is still in assembly.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "thing.h"
#include "ver.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"
#include "enemy_ai.h"
#include "enemy_update.h"
#include "giant_spider_decls.h"
#include "game_enemies_giant_bee_decls.h"
#include "enums/act_giant_bee.h"
#include "enums/floor_kind.h"

void GiantBee_ChooseIdle(Thing *t);

/* A record that points at a turn (a quaternion: four numbers that hold a rotation). GiantBee_EmergeOntoWallStep
   copies the first record's turn onto the bee. */
typedef struct {
    u8 pad0[4];
    Vec4f *src; /* 0x04 */
} GiantPoseSource;

extern GiantPoseSource *D_006F4C98[];

void GiantBee_SteerOffSurface(Thing *t);

/* gGiantBeeHoverPoint is the point the bees of kind 1 (t->unk4 == 1) stay near; gGiantBeeHoverHeight[0] is its
   height. */
extern f32 gGiantBeeHoverHeight[];

s16 Geom_HeadingTo(const f32 *a, const f32 *b);
void GiantBee_SteerTowardPoint(Thing *t, s16 a, f32 *to);

#ifdef VERSION_F2
extern void (*jtbl_006FC180[])(Thing *);
#endif

s8 flGetHierarchySI(const f32 *pos, s8 group);

/* Action 1, step 0: the bee idles in place. When a player or partner catches its interest it waits a short random
   time (Enemy_RollWaitFrames, by its set's wait row) and then goes for them; when its idle cycles run out (1 or more
   plays of the idle) it picks another idle step. You see it sit and twitch.

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.
   Pieces: 0 start the idle motion; 1 idle and watch; 2 wait, then go for the target.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_IdleStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        /* Start the idle motion (motion 0). */
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 0, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        /* timer1 counts idle cycles: each time the motion ends, one is used up. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            if (--t->timer1 < 0) {
                GiantBee_ChooseIdle(t);
            }
        } else {
            /* 250 is how much interest someone must hold for the bee to pick them. */
            if (Enemy_PickTarget(t, 0xFA) != 0) {
                t->act[2]++; /* on to the next piece */
                t->timer0 = Enemy_RollWaitFrames(t->waitRow); /* a short random pause first */
            }
        }
        break;
    case 2:
        /* After the pause: go for the target if it is still there, else idle on. */
        if (--t->timer0 < 0) {
            if (Enemy_PickTarget(t, 0xFA) != 0) {
                GiantBee_StartApproach(t);
            } else {
                t->act[2] = 1;
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, step 1: the bee walks about on its surface and turns away from edges and walls. When its time (5 to 15
   seconds) runs out it picks another idle step; when someone catches its interest it goes for them.

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_WalkAboutStep(Thing *t) {
    u8 profile;

    switch (t->act[2]) {
    case 0:
        /* Start the walking motion (motion 1). */
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 1, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        /* Time up: idle again. A target: go for it. Otherwise keep clear of edges and walls. */
        if (--t->timer1 <= 0) {
            GiantBee_ChooseIdle(t);
        } else if (Enemy_PickTarget(t, 0xFA) != 0) {
            GiantBee_StartApproach(t);
        } else {
            GiantBee_SteerOffSurface(t);
        }
        profile = t->speedRow; /* (read and not used) */
        /* walk at the speed of its row in the speed table */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow][0]);
        break;
    }
}

/* Action 1, step 2: the bee takes off from the floor. It plays the take-off motion and, from animation frame 48 of it,
   flies after its target (action 1, step 4).

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_TakeOffStep(Thing *t) {
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        /* Start the flying motion (motion 2) from its first frame: the take-off. */
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 2, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        /* Frame 48 on is the bee in the air: start the chase. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame < 48.0f)) {
            GiantBee_StartAction(t, 1, 4);
        }
        break;
    }
}

/* Action 1, step 3: the bee lets go of a wall. It plays its push-off motion, turns half way round and flies after its
   target (action 1, step 4).

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_TakeOffFromWallStep(Thing *t) {
    t->moveFlags |= MOVE_NO_WALLS; /* for this frame */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        /* Count it as flying and start the push-off motion (motion 3). */
        t->act[2]++; /* on to the next piece */
        t->posture = 3;
        GiantBee_PlayMotion(t, 3, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        /* When it ends: turn half way round (0x8000 is 180 degrees), fly from frame 48 and chase. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x8000;
            GiantBee_PlayMotion(t, 2, 48.0f);
            GiantBee_StartAction(t, 1, 4);
        }
        break;
    }
}

/* Moves a chasing bee up or down 10 or 5 game units a frame to keep a good height. A bee that keeps under the ceiling
   (unkBA7 set, a byte not named yet) stays 20 to 100 game units below it. Over a floor it stays at least 150 above the
   floor and 200 above its target, and comes down when 250 above the floor. With no floor it stays 200 to 300 above its
   target.
   When the game runs it: each frame of the chase (GiantBee_ChaseTarget). In: t, the bee; target, whom it chases (may be
   none). Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline void adjust_pursuit_height(Thing *t, Thing *target) {
    BeeTail *v = (BeeTail *)t;

    if (t->unkBA7) {
        /* Under the ceiling. */
        if (!(v->upperHeight - 100.0f <= t->pos[1])) {
            t->pos[1] += 10.0f;
        } else if (v->upperHeight - 20.0f < t->pos[1]) {
            t->pos[1] -= 10.0f;
        }
    } else if (t->floorKind != FLOOR_KIND_NONE) {
        /* Over a floor; with no target the floor counts as the target's height. */
        f32 height = target == NULL ? v->lowerHeight : target->pos[1];

        if (!(150.0f + v->lowerHeight <= t->pos[1]) || !(200.0f + height < t->pos[1])) {
            t->pos[1] += 5.0f;
        } else if (250.0f + v->lowerHeight <= t->pos[1]) {
            t->pos[1] -= 5.0f;
        }
    } else if (target) {
        /* No floor below: keep above the target. */
        if (!(200.0f + target->pos[1] < t->pos[1])) {
            t->pos[1] += 5.0f;
        } else if (300.0f + target->pos[1] <= t->pos[1]) {
            t->pos[1] -= 5.0f;
        }
    }
}

/* Action 1, step 4: the bee flies after its target, turning toward them and bobbing up and down. When it loses the
   target it goes to step 16 (GiantBee_GlideStopAndGo); when its time runs out it picks an attack.

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_ChaseTarget(Thing *t) {
    Thing *target = t->target;
    s16 turn;

    t->noFloor = 1; /* it is not put on the floor */
    t->posture = 3; /* in the air */
    switch (t->act[2]) {
    case 0:
        /* Its flight heading starts as GiantBee_SetStepTimers left it; start bobbing (kind 0's or kind 1's bob) and
           fly. */
        t->act[2]++; /* on to the next piece */
        t->spin[1] = t->timer0;
        GiantBee_Bob(t, 0, (s8)t->unk_4);
        GiantBee_PlayMotion(t, 2, 48.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        /* A chase that does not follow on from another chase starts its wobble afresh. */
        if (t->prevAct[0] != 1 || t->prevAct[1] != 4) {
            t->spin[2] = 0;
            ((BeeTail *)t)->swoopTimer = 0;
        }
        /* fall through: piece 0 runs on into piece 1 in the same frame */
    case 1:
        /* Turn, steer and bob toward the target, and keep at the right height. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        GiantBee_TurnBy(t, t->targetAngle);
        turn = (s16)Geom_HeadingTo(t->pos, target->pos) - t->spin[1];
        GiantBee_SteerTowardPoint(t, turn, target->pos);
        GiantBee_Bob(t, 1, (s8)t->unk_4);
        adjust_pursuit_height(t, target);
        /* Lost interest (under 250): step 16. Time up: attack. */
        if (!Enemy_PickTarget(t, 250)) {
            GiantBee_StartAction(t, 1, 0x10);
        } else if (--t->timer1 <= 0) {
            GiantBee_ChooseAttack(t);
        }
        break;
    }
}

/* Lowers the bee 5 game units, never below the floor under it (lowerHeight).
   When the game runs it: each frame of GiantBee_Descend. In: t, the bee; v, the same bee seen through its
   wall-and-height fields. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline void descend_to_floor(Thing *t, BeeTail *v) {
    if ((t->pos[1] -= 5.0f) <= v->lowerHeight) {
        t->pos[1] = v->lowerHeight;
    }
}

/* Action 1, step 5: the bee flies forward while sinking. Near the floor it lands; when it meets a wall on the way it
   turns onto it (action 1, step 6).

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.
   Pieces: 0 start; 1 sink forward; 2 land.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_Descend(Thing *t) {
    BeeTail *v = (BeeTail *)t;
    Vec3 origin = {0};

    t->posture = 3; /* in the air */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        /* Forward 5 and down 5 a frame, flying from frame 48. */
        t->act[2]++; /* on to the next piece */
        t->accel[0] = 0.0f;
        t->accel[1] = -5.0f;
        t->accel[2] = 5.0f;
        GiantBee_PlayMotion(t, 2, 48.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        t->rootMove[2] = t->accel[2];
        descend_to_floor(t, v);
        /* About 45 game units above the floor (D_00239E64): start the landing motion (motion 4). */
        if (t->pos[1] <= D_00239E64 + v->lowerHeight) {
            t->act[2]++; /* on to the next piece */
            GiantBee_PlayMotion(t, 4, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        /* A wall within about 107 game units ahead (D_00239E60): face it and climb onto it. */
        } else if (GiantBee_FindWallAhead(t, &v->refVec, &v->contact, 0, D_00239E60)) {
            t->rot[1] = Geom_HeadingTo(&v->refVec.x, &origin.x);
            GiantBee_StartAction(t, 1, 6);
        }
        break;
    case 2:
        /* Landed: it stands on the floor and idles. Up to frame 18 it still moves forward. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->posture = 0;
            GiantBee_StartAction(t, 1, 0);
        }
        if (t->motionTracks[0].frame < 18.0f) {
            t->rootMove[2] = t->accel[2];
        }
        descend_to_floor(t, v);
        break;
    }
}

/* Action 1, step 6: the bee lands on a wall. It plays its landing motion (5) held upright (the fixed turn in the first
   record of D_006F4C98, a table not named yet), then clings to the wall, lines its body up with it and idles (action 1,
   step 0), and tells the other players' machines (online).
   When the game runs it: every frame of the step; you see it land on the wall. In: t, the bee. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GiantBee_EmergeOntoWallStep(Thing *t) {
    t->posture = 3; /* in the air until it holds on */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 5, 0.0f);
        t->postureQuat = *D_006F4C98[0]->src;
        t->quat = t->postureQuat;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            /* The motion has ended: it is on the wall. Remember the old step and go to action 1, step 0. */
            t->posture = 1;
            t->skipRootMotion = 1; /* its animation does not move it this frame */
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[0] = GIANT_BEE_ACT_MOVE;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            GiantBee_PlayMotion(t, 0, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            /* line its body up with the wall */
            Quat_AlignToAxis(((BeeTail *)t)->alignQuat, &((BeeTail *)t)->refVec.x, t->posture);
            t->tellOthers = 7; /* online: send where it is, what it does and the wall it holds */
            return;
        }
        /* Still landing: keep the record's turn. */
        t->postureQuat = *D_006F4C98[0]->src;
        t->quat = t->postureQuat;
        break;
    }
}

/* Action 1, step 8: the bee walks on the spot and turns 0x100 a frame (about 1.4 degrees; 0x10000 is a full turn), to
   the side GiantBee_SetStepTimers picked at random (timer0: 1 one way, 0 the other), for 1 or 2 seconds. When its time
   runs out it picks another idle step.
   When the game runs it: every frame of the step; you see it turn round on the spot. In: t, the bee. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GiantBee_TurnInPlaceStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        /* Pick the side and start the walking motion (motion 1). */
        t->act[2]++; /* on to the next piece */
        if (t->timer0 != 0) {
            t->turnStep = 0x100;
        } else {
            t->turnStep = -0x100;
        }
        GiantBee_PlayMotion(t, 1, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        /* Turn; time up: idle again. */
        t->rot[1] += t->turnStep;
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            GiantBee_ChooseIdle(t);
        }
        break;
    }
}

/* Action 1, step 9: the bee hangs still in the air and nothing can hit it, while its enemy set's start delay runs. Once
   the wait is over and someone holds 250 of its interest, it flaps for 10 frames for each unit of its set's wait
   setting (params[5], a third of a second each) and picks an idle step.
   When the game runs it: every frame of the step, after the bee appears (GiantBee_WaitToAppearStep); you see it hover,
   waiting. In: t, the bee. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GiantBee_WaitUnhittableStep(Thing *t) {
    t->moveFlags = MOVE_NO_WALLS | MOVE_NO_HITS;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209; /* players' aim skips it (1), partners too (0x200); flag 8 is not known yet */
    switch (t->act[2]) {
    case 0:
        /* Show it in its flying pose (motion 2 from frame 48). */
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        GiantBee_PlayMotion(t, 2, 48.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        /* Hold still (the animation does not move on) until the wait is over and someone is in reach. */
        if (--t->timer1 <= 0) {
            t->timer1 = 0;
            if (Enemy_PickTarget(t, 0xFA) != 0) {
                t->act[2]++; /* on to the next piece */
                t->timer1 = t->params[5] * 0xA;
            }
        }
        break;
    case 2:
        /* Flap for the second wait, then idle. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            GiantBee_ChooseIdle(t);
        }
        break;
    }
}

/* Action 1, step 10: the bee stands in its idle motion while its enemy set's start delay runs (set when it appears on a
   wall). Once the wait is over and someone holds 250 of its interest, it goes for them.
   When the game runs it: every frame of the step; you see it sit on the wall. In: t, the bee. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GiantBee_StandStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        /* Start the idle motion (motion 0). */
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 0, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0 && Enemy_PickTarget(t, 0xFA) != 0) {
            GiantBee_StartApproach(t);
        }
        break;
    }
}

/* Action 1, step 13: the bee flies straight up or down, 8 game units a frame, to 150 game units above the point that
   bees of kind 1 stay near. Then it plays its settling motion (0x17) once and picks its next idle step. Walls do not
   stop it and nothing can hit it on the way.

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.
   Pieces: 0 pick up or down; 1 fly to the height; 2 the last motion.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_FlyToPointHeightStep(Thing *t) {
    f32 a;
    f32 b;

    t->moveFlags |= MOVE_NO_WALLS | MOVE_NO_HITS; /* for this frame */
    t->noFloor = 1; /* it is not put on the floor */
    t->posture = 3; /* in the air */
    switch (t->act[2]) {
    case 0:
        /* accel[1] is its climb a frame: down 8, or up 8 when it is more than 200 units below the point. */
        t->act[2]++; /* on to the next piece */
        if (!(200.0f + t->pos[1] < gGiantBeeHoverHeight[0])) {
            t->accel[1] = -8.0f;
        } else {
            t->accel[1] = 8.0f;
        }
        GiantBee_PlayMotion(t, 8, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        /* Climb or sink until it reaches 150 above the point. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        t->pos[1] = t->pos[1] + t->accel[1];
        if (t->accel[1] < 0.0f) {
            a = t->pos[1];
            b = 150.0f + gGiantBeeHoverHeight[0];
        } else {
            a = 150.0f + gGiantBeeHoverHeight[0];
            b = t->pos[1];
        }
        if (a <= b) {
            t->act[2]++; /* on to the next piece */
            GiantBee_PlayMotion(t, 0x17, 0.0f);
        }
        break;
    case 2:
        /* When the motion ends: idle. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GiantBee_ChooseIdle(t);
        }
        break;
    }
}

/* Action 1, step 14: a bee of kind 1 hovers near its point (gGiantBeeHoverPoint). It turns toward the point, steers
   along its flight heading (kept in turnStep, from GiantBee_SetStepTimers), keeps 200 to 250 game units above the
   point, and picks an attack when its wait (1.5 to 4 seconds) runs out.
   When the game runs it: every frame of the step; you see it circle near one spot. In: t, the bee. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GiantBee_HoverNearPointStep(Thing *t) {
    s16 yaw;

    t->noFloor = 1; /* it is not put on the floor */
    t->posture = 3; /* in the air */
    switch (t->act[2]) {
    case 0:
        /* Its flight heading, as GiantBee_SetStepTimers left it; start bobbing and fly. */
        t->act[2]++; /* on to the next piece */
        t->turnStep = t->timer0;
        GiantBee_Bob(t, 0, t->unk4);
        GiantBee_PlayMotion(t, 2, 48.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Enemy_PickTarget(t, 0xFA); /* keep its choice of target up to date */
        /* Face the point and steer toward it. */
        yaw = Geom_HeadingTo(t->pos, gGiantBeeHoverPoint);
        GiantBee_TurnBy(t, yaw - t->rot[1]);
        GiantBee_SteerTowardPoint(t, yaw - t->turnStep, gGiantBeeHoverPoint);
        /* Keep 200 to 250 units above the point. */
        if (250.0f + gGiantBeeHoverHeight[0] < t->pos[1]) {
            t->pos[1] -= 5.0f;
        } else if (!(200.0f + gGiantBeeHoverHeight[0] <= t->pos[1])) {
            t->pos[1] += 5.0f;
        }
        if (--t->timer1 <= 0) {
            GiantBee_ChooseAttack(t);
        }
        break;
    }
}

/* Action 2, attacking: runs the attack step the bee is in, from gGiantBeeAttackSteps: 0 the dart
   (GiantBee_DartAttackStep), 1 the sting dive (GiantBee_StingDive).
   Runs every frame the bee is in action 2; you see it dart or dive at you.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_Attack(Thing *t) {
    gGiantBeeAttackSteps[t->act[1]](t);
}

/* Action 3, being hurt: marks its enemy set as hurt this frame and runs the hurt step it is in, from its table of hurt
   steps (D_006FC180 in File 1, jtbl_006FC180 in File 2; the list is at the top of this file).
   The mark is bit 0x10 of the set's dead byte: the game clears it before every enemy's update, and the computer
   partners' fighting plans read it to see the enemy reeling.
   Runs every frame the bee is in action 3; you see it flinch, fall or die.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_Hurt(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
#ifdef VERSION_F2
    jtbl_006FC180[t->act[1]](t);
#else
    D_006FC180[t->act[1]](t);
#endif
}

/* Action 3, step 0: the bee is knocked down. It plays its fall motion (0x12) and its landing motion (0x13), then
   staggers (action 3, step 6).

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_FallAndLandStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 0x12, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        /* the fall has ended: land */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            GiantBee_PlayMotion(t, 0x13, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        /* the landing has ended: stagger */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            GiantBee_StartAction(t, 3, 6);
        }
        break;
    }
}

/* Action 3, steps 1 and 2: the same as GiantBee_FallAndLandStep, line for line; the original has two copies.

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_FallAndLandStepCopy(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 0x12, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        /* the fall has ended: land */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            GiantBee_PlayMotion(t, 0x13, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        /* the landing has ended: stagger */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            GiantBee_StartAction(t, 3, 6);
        }
        break;
    }
}

/* Action 3, step 3: the bee flinches in the air (its flinch motion, 0xE) and flies on after its target (action 1, step
   4). It never drops below the floor height while it flinches.

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_FlinchInAirStep(Thing *t) {
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 0xE, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        /* the flinch has ended: chase again */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            GiantBee_StartAction(t, 1, 4);
        }
        /* not below the lowest height it may go to */
        if (!(((BeeTail *)t)->lowerHeight <= t->pos[1])) {
            t->pos[1] = ((BeeTail *)t)->lowerHeight;
        }
        break;
    case 2:
        /* nothing in this step leads here; it ends as piece 1 does, without the floor check */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            GiantBee_StartAction(t, 1, 4);
        }
        break;
    }
}

/* Action 3, step 6: the bee staggers (its stagger motion, 0x15), then flies after its target again (action 1, step 4).

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_StaggerStep(Thing *t) {
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 0x15, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            GiantBee_StartAction(t, 1, 4);
        }
        break;
    }
}

/* Action 4, down or dead: nothing can hit the bee and players' aim skips it; runs the step it is in, from jtbl_006FC1B0
   (0 FadeAwayStep, 1 GetUpStep, 2 Respawn).
   Runs every frame the bee is in action 4; you see it fade away, get up or come back.
   Name: worked out from what it does.

   How the games differ: File 2 also sets enemy flag 0x200, so the computer partners do not aim at it either.

   Games: Both games.
   Versions: Japanese. */
void GiantBee_Down(Thing *t) {
    t->moveFlags |= MOVE_NO_HITS; /* for this frame */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= VER(1, 0x201);
    jtbl_006FC1B0[t->act[1]](t);
}

/* Action 4, step 0: the dead bee fades away. It holds its death pose (motion 0x14) for 20 frames (two thirds of a
   second), darkens by 8 a frame (from full colour, 255, it takes 32 frames) until it is black, then is no longer drawn.
   When the game runs it: every frame of the step; you see the dead bee fade out. In: t, the bee. Out: nothing.
   Pieces: 0 start; 1 hold the pose; 2 darken; 3 gone; 5 go straight to gone in the death pose (GiantBee_Init starts a
   bee that was already dead there).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GiantBee_FadeAwayStep(Thing *t) {
    u8 level;

    t->moveFlags = MOVE_NO_HITS;
    t->enemyFlags |= 0x209; /* players' aim skips it (1), partners too (0x200); flag 8 is not known yet */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        /* 20 frames in the death pose; it stops wanting anyone. */
        t->act[2]++; /* on to the next piece */
        t->timer1 = 0x14;
        Enemy_ForgetTargets(t);
        GiantBee_PlayMotion(t, 0x14, 0.0f);
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        /* Darken its colour by 8 a frame; at black, hide it and set the colour back to full. */
        if (t->color[0] < 8) {
            t->color[0] = 0;
            t->act[2]++; /* on to the next piece */
            t->visible = 0; /* not drawn */
            t->color[0] = 0xFF;
        } else {
            t->color[0] -= 8;
        }
        level = t->color[0];
        t->color[2] = level;
        t->color[1] = level;
        t->color[3] = level;
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 3:
        t->visible = 0; /* not drawn */
        break;
    case 5:
        t->act[2] = 3;
        GiantBee_PlayMotion(t, 0x14, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    }
}

/* Action 4, step 2: a dead bee that comes back. It fades away as in GiantBee_FadeAwayStep, waits hidden until its enemy
   set's timer is off (0xFF) and the room's respawn point file (the .epp file: the places enemies come back at) has a
   place for it, then comes back at full health at that place, in action 10 at the step the file gives.
   When the game runs it: every frame of the step; you see the bee fade out and later a new one fly in. In: t, the bee.
   Out: nothing.
   Pieces: 0 start; 1 hold the pose; 2 darken; 3 wait hidden, then come back; 5 jump straight to 3.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GiantBee_Respawn(Thing *t) {
    RelocRecord *r;
    u8 shade;

    t->moveFlags = MOVE_NO_HITS;
    t->enemyFlags |= 0x209; /* players' aim skips it (1), partners too (0x200); flag 8 is not known yet */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        /* 20 frames in the death pose; it stops wanting anyone. */
        t->act[2]++; /* on to the next piece */
        t->timer1 = 20;
        Enemy_ForgetTargets(t);
        GiantBee_PlayMotion(t, 0x14, 0.0f);
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        /* Darken its colour by 8 a frame; at black, hide it and set the colour back to full. */
        if (t->color[0] < 8) {
            t->color[0] = 0;
            t->act[2]++; /* on to the next piece */
            t->visible = 0; /* not drawn */
            t->color[0] = 0xFF;
        } else {
            t->color[0] -= 8;
        }
        shade = t->color[0];
        t->color[2] = shade;
        t->color[1] = shade;
        t->color[3] = shade;
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 3:
        t->moveFlags |= MOVE_NO_WALLS; /* for this frame */
        t->visible = 0; /* not drawn */
        /* When its set's timer is off (0xFF), look up its respawn point: by room, room variant and its set's respawn
           number (params[9]). */
        if (gEnemySetTimer[t->set] == 0xFF) {
            r = (RelocRecord *)Epp_LookUpRespawnPoint(
                t->room, gWorldState.roomVariant[t->room], t->params[9]);
            if (r != NULL) {
                /* Alive again. Scenario 0x29 (Decisions, Decisions), room 0x3E keeps the bee where it was; elsewhere it
                   moves to the point. */
                gEnemySets[t->set].dead = 0;
                gEnemySets[t->set].unk43a = r->unk1; /* a byte the point gives its set (not known yet) */
                if (gOptionsScenario[0] != 0x29 || gOptionsRoom[0] != 0x3E) {
                    t->pos[0] = r->pos[0];
                    t->pos[1] = r->pos[1];
                    t->pos[2] = r->pos[2];
                    t->rot[1] = r->yaw;
                }
                t->hp = t->maxHp;
                t->noFloor = 1; /* it is not put on the floor */
                GiantBee_StartAction(t, 0xA, r->state);
            }
        }
        break;
    case 5:
        t->act[2] = 3;
        t->visible = 0; /* not drawn */
        GiantBee_PlayMotion(t, 0x14, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    }
}

/* Action 5, step 2: the bee stays hidden until its enemy set is released (gEnemySets[].released). Then it waits the
   set's start delay in action 1, step 9: the delay is in seconds, turned into frames (seconds x 60 / gFrameStep: 30
   frames a second in play). Its goal becomes the middle of the route area (navigation node: one piece of the room's
   walking map) it is in, and the other players' machines are told (message 0x1E).
   When the game runs it: every frame of the step; you see nothing until the bee appears. In: t, the bee. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GiantBee_WaitToAppearStep(Thing *t) {
    s16 secs;

    t->moveFlags = MOVE_NO_WALLS | MOVE_NO_HITS;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->visible = 0; /* not drawn */
        t->posture = 3; /* in the air */
        if (gEnemySets[t->set].released != 0) {
            /* Action 1, step 9, with the set's delay turned from seconds into frames (30 a second in play). */
            t->act[0] = GIANT_BEE_ACT_MOVE;
            t->act[1] = 9;
            t->act[2] = 0;
            t->act[3] = 0;
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            t->unkC2B = 0; /* clears its hidden step (unkC2B), which message 0x1E sends */
            /* its goal: the middle of the route area it is in */
            Nav_GetNodePos(t->goalPos, (u8)flGetHierarchySI(t->pos, -1));
            Enemy_SendChangedMessage(t, 0x1E);
        }
        break;
    }
}

/* Action 10, respawned: runs the step the respawn point gave the bee, from gGiantBeeRespawnedSteps (0
   GiantBee_ReturnFromAboveStep).
   Runs every frame the bee is in action 10, right after GiantBee_Respawn brings it back; you see it fly in.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_Respawned(Thing *t) {
    gGiantBeeRespawnedSteps[t->act[1]](t);
}

/* A respawned bee comes back from above: shown at full colour, 400 game units above the point bees of kind 1 stay near,
   then flies down to it (action 1, step 13). Walls do not stop it and nothing can hit it.

   When the game runs it: once, as action 10, step 0. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_ReturnFromAboveStep(Thing *t) {
    t->moveFlags = MOVE_NO_WALLS | MOVE_NO_HITS;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209; /* players' aim skips it (1), partners too (0x200); flag 8 is not known yet */
    t->visible = 1; /* drawn */
    t->posture = 3; /* in the air */
    /* full colour */
    t->color[1] = 0xFF;
    t->color[2] = 0xFF;
    t->color[0] = 0xFF;
    t->color[3] = 0xFF;
    t->pos[1] = 400.0f + gGiantBeeHoverHeight[0];
    t->act[0] = GIANT_BEE_ACT_MOVE;
    t->act[1] = 0xD;
    t->act[2] = 0;
    t->act[3] = 0;
}

/* Remembers the step the bee was in and picks its next idle step, by its kind (unk_4): kind 0 uses
   GiantBee_PickNextMove, kind 1 GiantBee_StartHover (gGiantBeeIdleChoosers).
   When the game runs it: when an idle or wait step ends. In: t, the bee. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GiantBee_ChooseIdle(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    gGiantBeeIdleChoosers[t->unk4](t);
}

/* Picks the next idle step of a bee of kind 0. On a wall or ceiling it always idles (step 0). Elsewhere: idle half
   the time, walk about three times in eight, turn on the spot (step 8) once in eight. Then it starts that step of
   action 1 with its timers and tells the other players.

   When the game runs it: through GiantBee_ChooseIdle. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_PickNextMove(Thing *t) {
    if (t->posture == 1 || t->posture == 2) {
        t->nextStep = 0;
    } else if (random_number(1) & 1) {
        t->nextStep = 0;
    } else if (random_number(1) & 3) {
        t->nextStep = 1;
    } else {
        t->nextStep = 8;
    }
    t->act[0] = GIANT_BEE_ACT_MOVE;
    t->act[1] = t->nextStep;
    GiantBee_SetStepTimers(t);
    t->tellOthers = 1; /* online: send where it is and what it does */
}

/* The next idle step of a bee of kind 1: hover near its point (action 1, step 14), with its timers; tells the other
   players.

   When the game runs it: through GiantBee_ChooseIdle. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_StartHover(Thing *t) {
    t->nextStep = 0xE;
    t->act[0] = GIANT_BEE_ACT_MOVE;
    t->act[1] = t->nextStep;
    GiantBee_SetStepTimers(t);
    t->tellOthers = 1; /* online: send where it is and what it does */
}

/* Starts one of the bee's motions (animations) at once, with no blend (no fading from the old motion into the new),
   when it is not already playing, then moves the animation on one frame.
   When the game runs it: from the bee's steps. In: t, the bee; motion, which one; start, the animation frame to start
   on. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 2 starts it with Enemy_StartMotionLayers, File 1 with Enemy_StartMotion.

   Games: Both games.
   Versions: Japanese. */
void GiantBee_PlayMotionNoBlend(Thing *t, s32 motion, f32 start) {
    if (t->motion != motion) {
#ifdef VERSION_F2
        Enemy_StartMotionLayers(t, motion, start, 0.0f);
#else
        Enemy_StartMotion(t, motion, start, 0.0f);
#endif
    }
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
}

/* Turns a walking bee away from trouble. It looks ahead twice its body length (74 game units times its size) and turns,
   by at most its turn speed, when that point is below the floor, above the ceiling, or past a wall.

   When the game runs it: each frame the bee walks about (GiantBee_WalkAboutStep). In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_SteerOffSurface(Thing *t) {
    BeeTail *v = (BeeTail *)t;
    s32 kind;
    Vec3 target;
    Vec3 hit;
    Vec3 normal;
    Vec3 from;
    Vec3 to;
    f32 length;
    f32 reach;
    f32 offset = 20.0f;
    s16 turn = 0;

    /* Not moving: nothing to do. */
    length = flvecCalcLength(t->vel);
    if (length <= 0.0f) {
        return;
    }
    /* The point ahead, along its movement. */
    reach = 2.0f * (74.0f * t->scale[2]);
    Vec3_Scale(&target.x, t->vel, reach / length);
    Vec3_Add(&target.x, &target.x, t->pos);

    /* The same line moved 20 units into the surface it holds, for a second test. */
    from.x = t->pos[0] - v->refVec.x * offset;
    from.y = t->pos[1];
    from.z = t->pos[2] - v->refVec.z * offset;
    to.x = target.x - v->refVec.x * offset;
    to.y = target.y;
    to.z = target.z - v->refVec.z * offset;
    /* Pick the point to turn toward: below the floor, aim down; above the ceiling, aim up; a wall ahead, aim
       away from it; a wall on the inner line, aim along its face. A hit counts when it is a surface the bee can
       hold on to (a surface kind with bit 0x100000, the climbable ones, and not kind 2). */
    if (VER(kOneTenth, D_2492C0) + target.y < v->lowerHeight) { /* 0.1 under the floor (D_2492C0 is File 2's 0.1) */
        target = *(Vec3 *)t->pos;
        target.y -= reach;
        turn = 1;
    } else if (!(target.y <= v->upperHeight)) {
        target = *(Vec3 *)t->pos;
        target.y += reach;
        turn = 1;
    } else if (Grid_ShortenSegment(t->pos, &target.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind) && (u8)kind != 2 &&
               (kind & 0x100000)) {
        Vec3_Scale(&target.x, &normal.x, -reach);
        Vec3_Add(&target.x, &target.x, t->pos);
        turn = 1;
    } else if (Grid_ShortenSegment(&to.x, &from.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind) && (u8)kind != 2 &&
               (kind & 0x100000)) {
        Vec3_Scale(&target.x, &normal.x, reach);
        Vec3_Add(&target.x, &target.x, t->pos);
        turn = 1;
    }
    /* Turn toward it, by no more than its turn speed. */
    if (turn) {
        t->rot[1] += S16_ClampAbs(GiantBee_GetYawToPoint(t, &target.x) - t->rot[1], t->turnSpeed2);
    }
}

/* Remembers the step and motion the bee was in and moves it to action 1, step 7 (moving onto another surface); act[3]
   keeps the step to go back to afterwards.
   When the game runs it: through start_surface_turn, when the bee meets a corner or another surface. In: t, the bee.
   Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline void save_surface_turn(Thing *t) {
    BeeTail *v = (BeeTail *)t;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    v->savedMotion = t->motion;
    t->act[3] = t->act[1];
    t->act[1] = 7;
}

/* As save_surface_turn, starting step 7 at the given piece (piece: which corner motion it plays; see
   GiantBee_ChangeSurfaceStep).
   When the game runs it: from GiantBee_FollowSurfaceEdge and turn_onto_wall, when the bee meets a corner or another
   surface. In: t, the bee; step, the piece. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline void start_surface_turn(Thing *t, s32 step) {
    save_surface_turn(t);
    t->act[2] = step;
}

/* Keeps a clinging bee on its surface as it walks. It looks 73 game units ahead: past the floor or ceiling it turns
   onto it; at an edge or a corner it follows the surface round (action 1, step 7). With nothing to hold on to, it goes
   back to where it was last frame, forgets its targets and idles.

   When the game runs it: each frame a bee walks about on a wall (action 1, step 1; from the bee's update). In: t,
   the bee. Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_FollowSurfaceEdge(Thing *t) {
    BeeTail *v = (BeeTail *)t;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 innerEnd;
    Vec3 start;
    Vec3 innerStart;
    Vec3 step;
    Vec3 origin = {0};
    f32 matrix[16];
    f32 q[4];
    f32 length;
    f32 radius = 74.0f;
    f32 inset = 20.0f;
    s16 angle;
    u8 side;

    /* Not moving: nothing to do. */
    length = flvecCalcLength(t->vel);
    if (length <= 0.0f) {
        return;
    }
    /* The point 73 units ahead, lifted off the surface by its normal. */
    end = *(Vec3 *)t->vel;
    Vec3_Scale(&step.x, &end.x, 73.0f / length);
    end.x += step.x + (t->pos[0] + v->refVec.x);
    end.y += step.y + (t->pos[1] + v->refVec.y);
    end.z += step.z + (t->pos[2] + v->refVec.z);
    /* Below the floor: step onto the floor (piece 2), 74 units above it. */
    if (end.y < v->lowerHeight) {
        start_surface_turn(t, 2);
        t->rot[1] = Geom_HeadingTo(&origin.x, &v->refVec.x);
        t->pos[1] = v->lowerHeight + radius;
        GiantBee_CommitMovement(t);
        t->tellOthers = 7; /* online: send where it is, what it does and the surface it holds */
        return;
    }
    /* Above the ceiling: step onto the ceiling (piece 3), 74 units below it. */
    if (!(end.y <= v->upperHeight)) {
        start_surface_turn(t, 3);
        t->rot[1] = Geom_HeadingTo(&v->refVec.x, &origin.x);
        t->pos[1] = v->upperHeight - radius;
        GiantBee_CommitMovement(t);
        t->tellOthers = 7; /* online: send where it is, what it does and the surface it holds */
        return;
    }
    /* The same two points pushed 20 units into the surface. */
    innerEnd.x = end.x - v->refVec.x * inset;
    innerEnd.y = end.y - v->refVec.y * inset;
    innerEnd.z = end.z - v->refVec.z * inset;
    Vec3_Add(&start.x, t->prevPos, &v->refVec.x);
    innerStart.x = start.x - v->refVec.x * inset;
    innerStart.y = start.y - v->refVec.y * inset;
    innerStart.z = start.z - v->refVec.z * inset;

    /* Trace the front edge, then down into the surface, then back along the inner line. The first hit on a surface it
       can hold on to says what kind of corner it is: side 2 an inside corner ahead, 1 the same surface bending, 3 an
       outside corner. */
    if (Grid_ShortenSegment(&start.x, &end.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind)) {
        if ((u8)kind != 2 && (kind & 0x100000)) {
            start_surface_turn(t, 0);
            side = 2;
            goto align;
        }
    }
    if (Grid_ShortenSegment(&end.x, &innerEnd.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind)) {
        if ((u8)kind != 2 && (kind & 0x100000)) {
            side = 1;
            goto align;
        }
    }
    if (Grid_ShortenSegment(&innerEnd.x, &innerStart.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind)) {
        if ((u8)kind != 2 && (kind & 0x100000)) {
            start_surface_turn(t, 1);
            side = 3;
            goto align;
        }
    }
    /* Nothing to hold on to: go back, forget its targets and idle. */
    *(Vec3 *)t->pos = *(Vec3 *)t->prevPos;
    Enemy_ForgetTargets(t);
    GiantBee_StartAction(t, 1, 0);
    return;

align:
    /* The same surface: take its new normal (the direction the surface faces) and line the body up with it. */
    if (side == 1) {
        Vec3_Sub(&v->contact.x, &hit.x, &step.x);
        v->refVec = normal;
        Quat_AlignToAxis(v->alignQuat, &v->refVec.x, (s8)t->posture);
        return;
    }
    /* A corner: stand 74 units off the new surface and face along it. */
    if (side == 2) {
        t->rot[1] = Geom_HeadingTo(&normal.x, &origin.x);
        t->pos[0] = hit.x + normal.x * radius;
        t->pos[1] = hit.y + normal.y * radius;
        t->pos[2] = hit.z + normal.z * radius;
    } else if (side == 3) {
        t->rot[1] = Geom_HeadingTo(&origin.x, &normal.x);
        t->pos[0] = hit.x - (innerEnd.x - end.x) - normal.x * radius;
        t->pos[1] = hit.y - (innerEnd.y - end.y) - normal.y * radius;
        t->pos[2] = hit.z - (innerEnd.z - end.z) - normal.z * radius;
    }
    GiantBee_CommitMovement(t);
    /* Turn its heading by the angle between the old and new surfaces. The turn becomes a matrix (a grid of numbers
       that holds a rotation); matrix[8] is the sine of that angle (kept just under 1 so it can be turned back into
       an angle), and 65536 / two pi turns the angle into the game's units (0x10000 a full turn). */
    Quat_FromDirections(&v->refVec.x, &normal.x, q);
    flQuatCnv(q, matrix);
    if (matrix[8] == 1.0f) {
        matrix[8] = kAlmostOne;
    }
    angle = (s16)(0.5f + 65536.0f * flArcSin(matrix[8]) / kTwoPi);
    t->rot[1] += (s16)(angle & 0xFFFF);
    v->contact = hit;
    v->refVec = normal;
    t->tellOthers = 7; /* online: send where it is, what it does and the surface it holds */
}

/* Puts the bee on the wall it touched and starts action 1, step 7 (piece 2 from the floor, else piece 3). It faces
   away from the wall; on a ceiling, when the wall stands square to the ceiling, it faces the wall and then turns half
   way round. It stands 74 game units off the wall and takes the wall's normal (the direction the wall faces) as its
   own.

   When the game runs it: from GiantBee_TurnOntoWall. In: t, the bee; hit, where it touched; normal, the wall's
   facing; origin, a zero point. Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void turn_onto_wall(Thing *t, Vec3 *hit, Vec3 *normal, Vec3 *origin) {
    BeeTail *v = (BeeTail *)t;
    s32 reverse;
    f32 radius = 74.0f;

    save_surface_turn(t);
    reverse = 0;
    if (!t->posture) {
        t->act[2] = 2;
    } else {
        t->act[2] = 3;
    }
    /* Pick its heading. */
    if (t->posture == 2) {
        if (flvecInnerProduct(&v->refVec.x, &normal->x) == 0.0f) {
            t->rot[1] = Geom_HeadingTo(&normal->x, &origin->x);
            reverse = 1;
        } else {
            t->rot[1] = Geom_HeadingTo(&origin->x, &normal->x);
        }
    } else {
        t->rot[1] = Geom_HeadingTo(&normal->x, &origin->x);
    }
    /* Stand off the wall and settle the move. */
    t->moveFlags |= MOVE_NO_WALLS; /* for this frame */
    t->pos[0] = hit->x + normal->x * radius;
    t->pos[1] = hit->y + normal->y * radius;
    t->pos[2] = hit->z + normal->z * radius;
    GiantBee_CommitMovement(t);
    if (reverse) {
        t->rot[1] += 0x8000; /* half way round */
    }
    t->tellOthers = 7; /* online: send where it is, what it does and the surface it holds */
    v->contact = *hit;
    v->refVec = *normal;
}

/* Looks 73 game units ahead along the bee's movement and, when a surface it can hold on to is there (a surface kind in
   the mask 0x20FFFF with bit 0x100000, the climbable ones), puts it on that wall (turn_onto_wall).
   When the game runs it: each frame a bee walks about on the floor or the ceiling (action 1, step 1; from the bee's
   update); you see it walk up the wall. In: t, the bee. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GiantBee_TurnOntoWall(Thing *t) {
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 step;
    Vec3 origin = {0};
    f32 length;

    length = flvecCalcLength(t->vel);
    if (length <= 0.0f) {
        return;
    }
    Vec3_Scale(&step.x, t->vel, 73.0f / length);
    Vec3_Add(&end.x, &step.x, t->pos);
    if (Grid_ShortenSegment(t->pos, &end.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind) && (u8)kind != 2 &&
        (kind & 0x100000)) {
        turn_onto_wall(t, &hit, &normal, &origin);
    }
}

/* Looks for the nearest wall around the bee. It tests four lines out from the bee (the offsets in gGiantBeeWallProbes)
   and keeps the shortest hit on a surface it can hold on to; the search starts from 10000 game units, further than any
   line.
   When the game runs it: when a bee appears on a wall (its hidden steps, a script's command). In: t, the bee; normal
   and point, where to put the wall's facing and the point hit (either may be NULL). Out: the turn from its heading
   toward that wall, or 0 when there is none.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 GiantBee_FindWall(Actor *t, f32 *normal, f32 *point) {
    s32 kind;
    Vec3 face;
    Vec3 nearest;
    WallProbes probes = gGiantBeeWallProbes;
    Vec3 origin = {0}; /* cleared and never read; the original does the same */
    Vec3 hits[4];
    f32 shortest = 10000;
    f32 distance;
    s8 i;
    s8 closest = -1;
    s32 turn = 0;

    /* Test each line; keep the nearest hit. */
    for (i = 0; i < 4; i++) {
        Vec3 *hit;

        Vec3_Add(&probes.offsets[i].x, &probes.offsets[i].x, t->pos);
        hit = &hits[i];
        if (Grid_ShortenSegment(t->pos, &probes.offsets[i].x, &hit->x, &face.x, 0x20FFFF, 0, &kind) &&
            (u8)kind != 2 && (kind & 0x100000)) {
            distance = flvecCalcDistance(t->pos, &hit->x);
            if (distance < shortest) {
                closest = i;
                shortest = distance;
                nearest = face;
            }
        }
    }
    /* Found one: the turn toward it, and the facing and point when asked. */
    if (closest >= 0) {
        Vec3 *hit = &hits[closest];

        turn = (s16)((s16)Geom_HeadingTo(t->pos, &hit->x) - t->rot[1]);
        if (normal) {
            *(Vec3 *)normal = nearest;
        }
        if (point) {
            *(Vec3 *)point = *hit;
        }
    }
    return turn;
}

/* Builds the bee's turn matrix m (a grid of numbers that holds a rotation): first its heading, then the tilt that lays
   it flat on the surface it holds on to (its wall or ceiling). q is room for the second matrix.
   When the game runs it: from GiantBee_MoveByMotion, every frame the bee clings to a wall or ceiling; you see it walk
   along the wall the right way up for it. Out: m.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline void surface_rotation(Thing *t, f32 *m, f32 *q) {
    BeeTail *v = (BeeTail *)t;

    flmatInit(m);
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)m);
    flQuatCnv(v->alignQuat, q);
    flmatMul33_2(m, q);
}

/* Returns v as it is; it does nothing in the game.
   When the game runs it: from apply_root_motion. Code note: it keeps the original's order of two adds so it rebuilds
   exactly.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline f32 Identity_F32(f32 v) {
    return v;
}

/* Moves the bee by its animation's own movement this frame (the root motion), turned by m. Unless the step switched it
   off for this frame (MOVE_UNSCALED in its move flags), the move is scaled by the bee's size; then by its move scale
   (moveScale, a speed factor).
   When the game runs it: from GiantBee_MoveByMotion, every frame; you see its wing beats and steps carry it along. Out:
   nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline void apply_root_motion(Thing *t, f32 *m, f32 *scale) {
    if (!(t->moveFlags & MOVE_UNSCALED)) {
        flmatMakeScale(scale, t->scale[0], 1.0f, t->scale[2]);
        flmatMul33_2(m, scale);
    }
    t->moveFlags &= ~MOVE_UNSCALED;
    flvecApplyMat33(t->vel, t->rootMove, m);
    t->vel[0] *= t->moveScale;
    t->vel[1] *= t->moveScale;
    t->vel[2] *= t->moveScale;
    t->pos[0] += t->vel[0];
    t->pos[1] = Identity_F32(t->pos[1] + t->vel[1]);
    t->pos[2] = Identity_F32(t->pos[2] + t->vel[2]);
}

/* Moves the bee by the movement its animation gives this frame, tilted to the surface it clings to.

   When the game runs it: every frame, after its step (from the bee's update). In: t, the bee. Out: nothing.
   Which turn it uses: on the floor its heading; while it lands on or moves onto a wall (action 1, steps 6 and 7) its
   turn as it is (its matrix); on a wall or ceiling its heading and its surface; in the air its heading alone.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_MoveByMotion(Thing *t) {
    f32 m[16];
    f32 scale[16];
    f32 q[16];
    s32 mode = t->posture;

    if (!mode) {
        flmatInit(m);
        Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)m);
    } else if (t->act[0] == GIANT_BEE_ACT_MOVE && (t->act[1] == 7 || t->act[1] == 6)) {
        flmatCopy(m, t->mtx);
    } else if (mode == 1) {
        surface_rotation(t, m, q);
    } else if (mode == 2) {
        surface_rotation(t, m, q);
    } else {
        flmatInit(m);
        Mtx_SetAngles(0, t->rot[1], 0, (Mat44 *)m);
    }
    apply_root_motion(t, m, scale);
}

/* Returns the heading from the bee to a point. On the floor it is the plain heading. On a wall or ceiling the point is
   first turned as if the bee's surface were the floor, so the heading runs along the surface.
   When the game runs it: when the bee turns toward something. In: t, the bee; target, the point. Out: the heading
   (0x10000 is a full turn). In the air (posture 3) the answer is not set.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s16 GiantBee_GetYawToPoint(Thing *t, f32 *target) {
    BeeTail *v = (BeeTail *)t;
    Vec3 rel;
    Vec3 origin = {0};
    Vec3 b = D_006FC280;
    Vec3 a = D_006FC290;
    f32 m[16];
    f32 q2[4];
    f32 q1[4];
    f32 q0[4];
    s16 r;

    switch (t->posture) {
    case 0:
        /* on the floor */
        r = Geom_HeadingTo(t->pos, target);
        break;
    case 1:
        /* on a wall: one turn, from the wall's facing to straight up (D_006FC290, a fixed direction) */
        Quat_FromDirections(&v->refVec.x, &b.x, q0);
        flQuatCnv(q0, m);
        PointToPoint(&rel.x, target, t->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = Geom_HeadingTo(&origin.x, &rel.x);
        break;
    case 2:
        /* on the ceiling: two turns, through a sideways direction (D_006FC280), put together */
        Quat_FromDirections(&a.x, &v->refVec.x, q2);
        Quat_FromDirections(&v->refVec.x, &b.x, q1);
        flQuatMul(q2, q1, q0);
        flQuatCnv(q0, m);
        PointToPoint(&rel.x, target, t->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = Geom_HeadingTo(&origin.x, &rel.x);
        break;
    }
    return r;
}
