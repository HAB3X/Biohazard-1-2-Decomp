/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_steps_f2.c */
/* The alpha hunter, MA-124 (enemy type 22): File 2's own versions of its steps and of what they share. The steps of
   action 1 are in its move table, those of action 4 in its down table.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count frames, 30 a second in play (gFrameStep is 2 at 30 frames a second). Distances are game units;
   angles are 65536 to a full turn.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "actor_f2.h"
#include "job.h"
#include "rwork.h"
#include "gamecond.h"
#include "sce.h"
#include "alpha_hunter.h"
#include "actor_step.h"
#include "enemy_update.h"
#include "gamma_hunter_f1.h"
#include "enemy_splash.h"
#include "gamma_hunter.h"
#include "regis_licker.h"
#include "game_enemies_alpha_hunter_decls.h"
#include "avatar_scene_f1_decls.h"
#include "enums/act_alpha_hunter.h"

void Enemy_UpdateChaseGoal(Thing *t, s32 a);
void AlphaHunter_ChangeMotionF2(Thing *t, s32 motion);


f32 Angle_Sin16(s16 a);
f32 Angle_Cos16(s16 a);
s16 Enemy_GetRandomLongWait();
void Enemy_SetFullColour();


/* Two turns the hunter's work block holds: three angles and the model node they turn. */
typedef struct AngleBlock {
    s16 angle[3]; /* 0x00 */
    u8 pad6[0x11 - 6];
    u8 node; /* 0x11 */
} AngleBlock;

typedef struct AngleBlocks {
    u8 pad0[0x60];
    AngleBlock blk[2]; /* 0x60 */
} AngleBlocks;
extern AngleBlocks *gHunterWork;
void Model_SetPartRotation(ActorD *a, u8 node, s16 *angle);

s32 Enemy_IsRunByThisMachine(Thing *t);

s32 Grid_ShortenSegment(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

s8 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(f32 *route, u8 node);

/* Action 1 (moving), File 2: notes it has told the other players' machines (toldOthers 1), updates how interested
   the hunter is in each player and NPC from what it sees (how far it sees, how wide its view is, and how near someone
   must be to be sensed outside the view; 24, 0x18, is passed on as well), then runs its moving step, so the player sees
   it idle, roam, chase or hop.
   Runs every frame it is in action 1.
   Steps (gAlphaHunterMoveSteps): 0 AlphaHunter_IdleF2, 1 AlphaHunter_Roam, 2 AlphaHunter_StandAndAimF2, 3
   AlphaHunter_ChaseTarget, 4 AlphaHunter_ApproachTarget, 5 AlphaHunter_RunAfterTargetF2, 6 and 7 not in C yet (File
   1's are the hop forward and the hop back), 8 AlphaHunter_BackAwayStep, 9 AlphaHunter_PlayMotion6ThenChoose, 10
   AlphaHunter_WaitAndWatch, 11 AlphaHunter_GlideToSentPose.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_RunMoveActionF2(Thing *t) {
    t->toldOthers = 1;
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x18);
    gAlphaHunterMoveSteps[t->act[1]](t);
}

/* Action 1, step 0. Idles for a while in one of its two idle motions (0 or 0x18), picked at random, watching for a
   target (AlphaHunter_IdleWatchForTarget: a target within 250 game units makes it give chase after a short reaction
   wait) and dripping blood now and then. Each frame it is put on the floor (noFloor 0).
   Where it sits: action 1 (AlphaHunter_RunMoveActionF2), step 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_IdleF2(Thing *t) {
    t->noFloor = 0;
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer1 = Enemy_RandomWaitFrames();
        AlphaHunter_ChangeMotionF2(t,
            (random_number(1) & 1) ? 0U : 0x18U);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        AlphaHunter_IdleWatchForTarget(t);
        Enemy_DripBlood(t, &t->pickup);
        break;
    }
}

/* Action 1, step 5. Runs after its target: keeps up motion 2 and its route to the target, dripping blood now and
   then. Each frame it is put on the floor (noFloor 0). Nothing here ends the step; another step's choice takes it on.
   Where it sits: action 1 (AlphaHunter_RunMoveActionF2), step 5.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_RunAfterTargetF2(Thing *t) {
    t->noFloor = 0;
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->act[2]++; /* on to the next piece */
        Enemy_UpdateChaseGoal(t, 0);
        AlphaHunter_ChangeMotionF2(t, 2);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Enemy_UpdateChaseGoal(t, 1);
        Enemy_DripBlood(t, &t->pickup);
        break;
    }
}

/* Action 1, step 8. Walks backwards, 5 game units a frame (motion 1), turning to keep facing its target (at most
   0x600, about 8 degrees, a frame), and drips blood now and then. Its first piece also sets a long random wait in
   timer1, which nothing in this step reads.
   Where it sits: action 1 (AlphaHunter_RunMoveActionF2), step 8.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_BackAwayStep(Thing *t) {
    Thing *tgt = t->target;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        /* Code note: the original passes a left-over value (22, 0x16) to a function that takes nothing; it is kept so
           the code rebuilds exactly. */
        t->timer1 = Enemy_GetRandomLongWait(0x16);
        AlphaHunter_ChangeMotionF2(t, 1);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        t->pos[0] -= 5.0f * Angle_Sin16(t->rot[1]);
        t->pos[2] -= 5.0f * Angle_Cos16(t->rot[1]);
        AlphaHunter_TurnTowardPoint(t, tgt->pos, 0x600);
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Enemy_DripBlood(t, &t->pickup);
        break;
    }
}

/* How far the hunter must turn to face target (65536 a full turn; 0 without a target). File 2's attack steps ask it at
   the start of a swing.
   Called by AlphaHunter_AttackUnarmedTarget, AlphaHunter_AttackWeakTargetF2, AlphaHunter_CloseAttack and 2 others.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s16 AlphaHunter_GetTurnToTarget(ActorD *a, void *target) {
    if (target == NULL) {
        return 0;
    }
    return Geom_HeadingTo(a->pos, ((ActorD *)target)->pos) - a->rot[1];
}

/* Action 3 (hurt), step 8: the hunter recoils, then dies or goes back to the chase. The recoil motion depends on what
   AlphaHunter_StaggerFromHit noted in timer2 (written here as unk10): motion 0xA when it was 1 (a wall ahead), else
   0xB. When the motion ends: with no health left it lies dead (action 4, step 0, whatever its pose), else it chases
   its target again (action 1, step 3).
   Runs every frame it is in action 3 (AlphaHunter_RunHurtActionF2), step 8.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_RecoilThenRecoverOrDie(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        AlphaHunter_ChangeMotionF2(
            t, *(s16 *)t->unk10 == 1 ? 0xA : 0xB);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            if (t->hp <= 0) {
                AlphaHunter_ChangeAction(t, 4, 0); /* to AlphaHunter_LieDownPosture2F2 */
            } else {
                AlphaHunter_StartChase(t);
            }
        }
        break;
    }
}

/* Goes back to its target: action 1 step 3 (AlphaHunter_ChaseTarget).
   Runs every frame it is in action 3 (AlphaHunter_RunHurtActionF2), step 9.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_ResumeChaseF2(Thing *t) {
    AlphaHunter_StartChase(t);
}

/* Action 4 (down), File 2: clears the hunter's state byte (set to 1 while it attacks; what reads it is not known yet)
   and runs its down step; the player sees it lie on the floor, get up, or fade away to come back elsewhere.
   Runs every frame it is in action 4.
   Steps (gAlphaHunterDownStepsF2): 0 AlphaHunter_LieDownPosture2F2, 1 AlphaHunter_GetUpPosture2F2, 2
   AlphaHunter_LieDownPosture1F2, 3 AlphaHunter_GetUpPosture1F2, 4 AlphaHunter_FadeOutAndRelocate.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_RunDownActionF2(ActorD *a) {
    a->unkC4A = 0;
    gAlphaHunterDownStepsF2[a->act[1]](a);
}

/* Action 7 (coming in), step 2, in File 2. Does nothing: that way of coming into the room has no code, so a hunter
   sent here simply stays as it is.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_EntranceStep2F2(void) {
}

/* Action 10 (reset), step 1, in File 2: the hunter appears where it stands. It is shown at full colour and walks on
   the spot (motion 1) for 30 to 37 frames (1 to 1.2 seconds; the game's table D_0071CFD0 holds eight times, picked by
   its enemy set's start delay kept to 0-7), then chooses to idle or roam. While it does, walls do not stop it, nothing
   can hit it and its motion's move is unscaled (move switches 0xD), and players' aim and partners skip it
   (enemyFlags 1 and 0x200; 8 not known yet). AlphaHunter_FadeOutAndRelocate sends it here when its respawn point says
   so.
   Runs every frame it is in that step.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_AppearStep(Thing *t) {
    t->moveFlags = 0xD;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        t->timer1 = D_0071CFD0[gEnemySets[t->set].startDelay & 7];
        AlphaHunter_ChangeMotionNoBlendF2(t, 1);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        Enemy_SetFullColour(t);
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            AlphaHunter_StartIdleOrRoam(t);
        }
        break;
    }
}

/* Puts the hunter in the hurt action (action 3) for a hit, in File 2.
     - when it is not put on the floor (noFloor, kept at 0xBBD of File 2's record: in the air, or hidden): step 7 (hop
       then knocked down) for a hit of strength 2 or more, else step 3 (hop away)
     - else by the hit's strength: 0 step 0, flinch; 1 step 1, stagger; 2 step 2, fall then get up, with posture 2,
       or 1 when the hit landed in the one special place the game marks (hitWhere, 0xB37; the posture byte is at
       0xBBB)
   Returns 1 for that last case (strength 2 on the floor), else 0.
   No C code calls it; it is called only from game code not turned into C yet (File 2's answer to a hit).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 AlphaHunter_StartHurtF2(ActorD *a) {
    s32 ret = 0;

    a->act[0] = ALPHA_HUNTER_ACT_RUN_HURT_ACTION_F2;
    a->act[2] = 0;
    a->act[3] = 0;
    if (a->unkBBC.byte[1] != 0) {
        if (a->hitStrength >= 2) {
            a->act[1] = 7;
        } else {
            a->act[1] = 3;
        }
    } else {
        switch (a->hitStrength) {
        case 0:
            a->act[1] = 0;
            break;
        case 1:
            a->act[1] = 1;
            break;
        case 2:
            a->act[1] = 2;
            if (a->unkB37 == 0) {
                a->unkBB8.byte[3] = 2;
            } else {
                a->unkBB8.byte[3] = 1;
            }
            ret = 1;
            break;
        }
    }
    return ret;
}

/* Answers whether a new hit is stronger than the one the hunter is reacting to: in the hurt action at step 0 (a
   flinch, strength 0) or step 1 (a stagger, strength 1), a hit of greater strength answers 1, so it can take over;
   anything else answers 0.
   No C code calls it; it is called only from game code not turned into C yet (File 2's answer to a hit).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 AlphaHunter_IsStrongerHit(ActorD *a) {
    u8 n;

    if (a->act[0] != ALPHA_HUNTER_ACT_RUN_HURT_ACTION_F2) {
        return 0;
    }
    switch (a->act[1]) {
    case 0:
        n = 0;
        break;
    case 1:
        n = 1;
        break;
    default:
        return 0;
    }
    if (a->hitStrength > n) {
        return 1;
    }
    return 0;
}

/* Goes for its target: action 1, step 3 (the chase), with fresh step timers, and tells the other players' machines;
   the player sees the hunter come at them. An enemy that another machine runs idles instead (step 0).
   Called by AlphaHunter_IdleWatchForTarget, AlphaHunter_RecoilThenRecoverOrDie, AlphaHunter_ResumeChase and 2 others.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_StartChase(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (!Enemy_IsRunByThisMachine(t)) {
        t->act[0] = ALPHA_HUNTER_ACT_RUN_MOVE_ACTION_F2;
        t->act[1] = 0;
        AlphaHunter_SetStepTimers(t);
    } else {
        t->act[0] = ALPHA_HUNTER_ACT_RUN_MOVE_ACTION_F2;
        t->act[1] = 3;
        AlphaHunter_SetStepTimers(t);
        t->tellOthers = 1; /* (online) tell the other players' machines */
    }
}

/* Starts a new motion for the hunter, easing from the old one into it so the player sees a smooth change between
   moves; when it is already in that motion, the motion just runs on one frame. The easing (blend) lasts 10 ×
   gFrameStep (20 in normal play). In action 0 (being set up) there is no easing: blend 0, it snaps straight in. In
   action 1 (moving, which includes idling: its step 0) the blend is 5 × gFrameStep.
   Called by AlphaHunter_AttackUnarmedTarget, AlphaHunter_AttackWeakTargetF2, AlphaHunter_BackAwayStep and 20 others.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_ChangeMotionF2(Thing *t, s32 motion) {
    f32 blend = 10.0f * (f32)(u32)gFrameStep;
    s16 cur = t->motion;

    if (cur != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        } else if (t->act[0] == ALPHA_HUNTER_ACT_RUN_MOVE_ACTION_F2) {
            blend = 5.0f * (f32)(u32)gFrameStep;
        }
        Enemy_StartMotionLayers(t, motion, 0.0f, blend);
    } else {
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    }
}

/* Looks for a wall within reach (game units) of the hunter along a line yawOffset off its heading (-0x8000 looks
   straight behind). When there is one, gives the direction the wall faces (its normal) and the point hit, and returns
   1; else 0. What counts as a wall is set by the collision switches 0x20FFFF (what each switch stands for is not known
   yet).
   Called by AlphaHunter_StaggerFromHit.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 AlphaHunter_ProbeForWall(DrawObjFull *a, f32 *normalOut, f32 *hitOut, s16 yawOffset, f32 reach) {
    s16 yaw;
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];

    yaw = ((ActorD *)a)->rot[1] + yawOffset;
    to[0] = reach * Angle_Sin16(yaw);
    to[2] = reach * Angle_Cos16(yaw);
    to[1] = 0.0f;
    Vec3_Add(to, to, a->pos);
    if (Grid_ShortenSegment(a->pos, to, hit, normal,
                                                                                               0x20FFFF, 0, &kind)) {
        *(Vec3 *)normalOut = *(Vec3 *)normal;
        *(Vec3 *)hitOut = *(Vec3 *)hit;
        return 1;
    }
    return 0;
}

/* Actions 6, 8 and 9. Do nothing.
   Runs every frame it is in actions 6, 8 and 9.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_UnusedActionF2(void) {
}

/* Clears the hidden step the hunter and its enemy set keep (it is no longer waiting to make an entrance) and tells the
   other players' machines (online), so their copy of the hunter does the same. With flag 0 it sends message 0x32;
   with flag 1 it first finds its nearest route point and sends message 0x1E, which carries where it is. What each
   message number stands for is not known beyond that.
   Called by AlphaHunter_WaitForSetThenIdle.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_SendHiddenStep(Thing *t, s32 flag) {
    t->unkC2B = 0;
    gEnemySets[t->set].hiddenStep = 0;
    if (flag == 0) {
        Enemy_SendChangedMessage(t, 0x32);
    } else {
        Nav_GetNodePos(t->goalPos, flGetHierarchySI(t->pos, -1));
        Enemy_SendChangedMessage(t, 0x1E);
    }
}

/* Puts the hunter's two extra joint turns on its model: the hunter's work record (gHunterWork) holds two of them (three
   angles and the joint each turns), and each one that is not 0 turns its joint, so the player sees the hunter's body
   twist. Then both are cleared, unless the hunter's floorKind value is 1: in File 2 that value is a switch that keeps
   the turns from frame to frame (the lying steps set it). AlphaHunter_Update calls it every frame. Called by
   AlphaHunter_Update.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_ApplyAimTurns(ActorD *a) {
    if (gHunterWork->blk[0].angle[0] != 0) {
        Model_SetPartRotation(a, gHunterWork->blk[0].node,
                                                                            gHunterWork->blk[0].angle);
    }
    if (gHunterWork->blk[1].angle[0] != 0) {
        Model_SetPartRotation(a, gHunterWork->blk[1].node,
                                                                            gHunterWork->blk[1].angle);
    }
    if (a->floorKind != 1) {
        gHunterWork->blk[0].angle[0] = 0;
        gHunterWork->blk[1].angle[0] = 0;
    }
}

/* Brings the first angle of both extra joint turns back toward 0, by 0x200 (about 3 degrees) a frame, so the player
   sees the hunter's body swing back straight as it gets up.
   Called by AlphaHunter_GetUpPosture1F2 and AlphaHunter_GetUpPosture2F2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_EaseAimBack(ActorD *a) {
    s16 v = gHunterWork->blk[0].angle[0];

    if (v > 0) {
        gHunterWork->blk[0].angle[0] = v - 0x200;
        if (gHunterWork->blk[0].angle[0] < 0) {
            gHunterWork->blk[0].angle[0] = 0;
        }
    } else if (v < 0) {
        gHunterWork->blk[0].angle[0] = v + 0x200;
        if (gHunterWork->blk[0].angle[0] > 0) {
            gHunterWork->blk[0].angle[0] = 0;
        }
    }
    v = gHunterWork->blk[1].angle[0];
    if (v > 0) {
        gHunterWork->blk[1].angle[0] = v - 0x200;
        if (gHunterWork->blk[1].angle[0] < 0) {
            gHunterWork->blk[1].angle[0] = 0;
        }
    } else if (v < 0) {
        gHunterWork->blk[1].angle[0] = v + 0x200;
        if (gHunterWork->blk[1].angle[0] > 0) {
            gHunterWork->blk[1].angle[0] = 0;
        }
    }
}
