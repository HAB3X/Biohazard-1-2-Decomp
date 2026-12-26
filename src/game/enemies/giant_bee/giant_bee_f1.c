/* FILE 1 ONLY | game > enemies > giant bee > giant_bee_f1.c */
/* The giant bee (enemy type 6), File 1's own: GiantBee_Move (action 1, moving), GiantBee_Hidden (action 5, hidden
   until its set lets it appear), and the steps of those actions and of being hurt that File 1 writes its own way.
   The steps of every action are listed at the top of giant_bee.c.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "gamedecl.h"
#include "enemy_ai.h"
#include "giant_spider_decls.h"
#include "game_enemies_giant_bee_decls.h"
#include "enums/act_giant_bee.h"
#include "enums/floor_kind.h"

extern f32 D_00239E5C; /* about 45 units: the height above the floor where a falling bee starts its landing */

void GiantBee_StartApproach(Thing *t);

/* Action 1, moving about: brings up to date how interested the bee is in each player (sight range, view, the near range
   in unkBD0 where it senses players outside its view, and 0x18, passed on, not known yet), then runs the step of action
   1 it is in (the table gGiantBeeMoveSteps).

   When the game runs it: every frame of action 1. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantBee_Move(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x18);
    gGiantBeeMoveSteps[t->act[1]](t);
}

/* Action 1, step 12: the bee lets itself down 10 game units a frame. Each time its idle motion ends it goes for whoever
   catches its interest, or picks another idle step. Once its wait is over and someone catches its interest, it plays
   its settling motion (0x17) and then goes for them. Its wait is its enemy set's start delay, set when it appears.

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.
   Pieces: 0 start the idle motion; 1 sink and watch, running on into piece 2 each frame; 2 wait for the motion's end.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantBee_DescendAndWatchStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 0, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        /* Sink; after the wait, someone with 250 interest or more starts motion 0x17. */
        t->pos[1] -= 10.0f;
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            if (Enemy_PickTarget(t, 250)) {
                t->act[2]++; /* on to the next piece */
                GiantBee_PlayMotion(t, 0x17, 0.0f);
            }
        }
        /* fall through: piece 1 runs on into piece 2 in the same frame */
    case 2:
        /* When the motion ends: go for the target, or idle. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (Enemy_PickTarget(t, 250)) {
                GiantBee_StartApproach(t);
            } else {
                GiantBee_ChooseIdle(t);
            }
        }
        break;
    }
}

/* Action 3, steps 4 and 5: a hit bee drops. Over a floor it falls (its fall motion, 0x10), lands (its landing motion,
   0x13) and gets up (action 4, step 1). With no floor below it, it waits 2 frames, flinches (its flinch motion, 0xE,
   from animation frame 16) and picks an idle step.

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.
   Pieces: 0 start the fall; 1 until frame 18; 2 drop; 3 land; 4 short pause (no floor); 5 flinch (no floor).

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantBee_SinkToFloor(Thing *t) {
    BeeTail *v = (BeeTail *)t;

    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 0x10, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        /* At frame 18: drop to a floor, or pause when there is none. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!(t->motionTracks[0].frame < 18.0f)) {
            if (t->floorKind == FLOOR_KIND_NONE) {
                t->act[2] = 4;
                t->timer1 = 2;
            } else {
                t->act[2]++; /* on to the next piece */
            }
        }
        break;
    case 2:
        /* Near the floor: it stands on it and lands. Never below the floor. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!(D_00239E5C + v->lowerHeight < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = D_00239E5C + v->lowerHeight;
            t->posture = 0;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
        }
        if (!(v->lowerHeight < t->pos[1])) {
            t->pos[1] = v->lowerHeight;
        }
        break;
    case 3:
        /* Landing: back on the floor; when it ends, get up. */
        t->noFloor = 0;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GiantBee_StartAction(t, 4, 1);
        }
        break;
    case 4:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            GiantBee_PlayMotion(t, 0xE, 16.0f);
        }
        break;
    case 5:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GiantBee_ChooseIdle(t);
        }
        break;
    }
}

/* Action 3, step 7: the bee is hit on a wall. It lets go (motion 0x11), falls (its fall motion, 0x10, from animation
   frame 18), lands on the floor (motion 0x13), then goes to action 4: step 1 (get up) when alive; when dead, step 2
   (respawn) when its enemy set's respawn setting is 1 (it comes back), else step 0 (fade away).

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantBee_FallFromWallStep(Thing *t) {
    BeeTail *v = (BeeTail *)t;

    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        /* Let go: it is in the air now. */
        t->act[2]++; /* on to the next piece */
        t->posture = 3;
        GiantBee_PlayMotion(t, 0x11, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            GiantBee_PlayMotion(t, 0x10, 18.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        /* Near the floor: it stands on it and lands. Never below the floor. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!(D_00239E5C + v->lowerHeight < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = D_00239E5C + v->lowerHeight;
            t->posture = 0;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
        }
        if (!(v->lowerHeight < t->pos[1])) {
            t->pos[1] = v->lowerHeight;
        }
        break;
    case 3:
        /* Landed: get up, respawn or fade away. */
        t->noFloor = 0;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                GiantBee_StartAction(t, 4, 1);
                break;
            }
            if (gEnemySets[t->set].respawn == 1) {
                GiantBee_StartAction(t, 4, 2);
                break;
            }
            GiantBee_StartAction(t, 4, 0);
        }
        break;
    }
}

/* Action 3, step 8: the bee is hit on the ceiling. It lets go (motion 4), turns its heading away from the ceiling
   (Char_BounceHeadingOffWall, as a ball bounces off a wall), it falls (its fall motion, 0x10, from animation frame 18)
   to the floor and lands (motion 0x13), then goes to action 4 as after step 7.

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantBee_FallFromCeilingStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 4, 0.0f);
        break;
    case 1:
        /* Let-go done: in the air, sinking 5 a frame (accel[1]), and falling. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->noFloor = 1; /* it is not put on the floor */
            t->posture = 3;
            Char_BounceHeadingOffWall(&t->actor, &((BeeTail *)t)->refVec.x);
            t->accel[1] = -5.0f;
            GiantBee_PlayMotion(t, 0x10, 18.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        /* At the floor: stand on it and land. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (t->pos[1] <= t->floorY) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = t->floorY;
            t->posture = 0;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
        }
        break;
    case 3:
        /* Landed: get up, respawn or fade away. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                GiantBee_StartAction(t, 4, 1);
                break;
            }
            if (gEnemySets[t->set].respawn == 1) {
                GiantBee_StartAction(t, 4, 2);
                break;
            }
            GiantBee_StartAction(t, 4, 0);
        }
        break;
    }
}

/* Action 3, step 9: the bee dies on the floor. It plays its fall (0x12), landing (0x13) and death (0x16) motions in
   turn, then goes to action 4: step 2 (respawn) when its enemy set's respawn setting is 1 (it comes back), else step 0
   (fade away). Nothing can hit it, players' aim skips it, and its animation does not move it.

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantBee_DieOnFloorStep(Thing *t) {
    t->moveFlags |= MOVE_NO_HITS; /* for this frame */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 1; /* players' aim skips it */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 0x12, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            GiantBee_PlayMotion(t, 0x13, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            GiantBee_PlayMotion(t, 0x16, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            if (gEnemySets[t->set].respawn == 1) {
                GiantBee_StartAction(t, 4, 2);
                break;
            }
            GiantBee_StartAction(t, 4, 0);
        }
        break;
    }
}

/* Action 4, step 1: the bee gets up (motion 0x15) and picks an idle step.

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantBee_GetUpStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 0x15, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GiantBee_ChooseIdle(t);
        }
        break;
    }
}

/* Action 5, hidden until its enemy set lets it appear: runs the hidden step it is in (the table gGiantBeeHiddenSteps),
   then sets enemy flag 0x100 (what it does is not known yet).

   When the game runs it: every frame of action 5. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantBee_Hidden(Thing *t) {
    gGiantBeeHiddenSteps[t->act[1]](t);
    t->enemyFlags |= 0x100;
}

/* Action 5, steps 0 and 1: the bee stays hidden and out of play. It is not drawn, nothing can hit it, and players'
   and partners' aim skips it.

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantBee_StayHidden(Thing *t) {
    t->visible = 0; /* not drawn */
    t->moveFlags = 0x1F; /* all five move flags: walls do not stop it, nothing hits it, and the rest */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 0x8; /* flag 8 (not known yet) */
}

/* Action 5, step 3: the bee stays hidden until its enemy set is released, then appears at once. With a wall near, it
   clings to the nearest one and stands still (action 1, step 10) for the set's start delay; with none, it idles on
   the floor (action 1, step 0). The other players' machines are told it has appeared (message 0x32).

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantBee_AppearOnWallNowStep(Thing *t) {
    BeeTail *v = (BeeTail *)t;
    s16 delay;

    t->moveFlags = MOVE_NO_WALLS | MOVE_NO_HITS;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        t->posture = 1; /* on a wall */
        if (gEnemySets[t->set].released != 0) {
            /* Shown; the set's delay, in seconds, turned into frames (30 a second in play). */
            t->visible = 1; /* drawn */
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = delay * 60 / gFrameStep;
            if (GiantBee_FindWall(&t->actor, &v->refVec.x, &v->contact.x) != 0) {
                /* Line up with the wall and stand on it, one unit off along its facing. */
                t->act[0] = GIANT_BEE_ACT_MOVE;
                t->act[1] = 0xA;
                t->act[2] = 0;
                t->act[3] = 0;
                Quat_AlignToAxis(v->alignQuat, &v->refVec.x, (s8)t->posture);
                Vec3_Add(t->pos, &v->contact.x, &v->refVec.x);
            } else {
                t->act[0] = GIANT_BEE_ACT_MOVE;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                t->posture = 0;
            }
            t->unkC2B = 0; /* clears its hidden step (unkC2B) */
            Enemy_SendChangedMessage(t, 0x32);
        }
        break;
    }
}

/* Action 5, step 4: the bee stays hidden until its enemy set is released and the set's start delay has passed. Then
   it appears: with a wall near, it clings to the nearest one and lets itself down (action 1, step 12); with none, it
   idles on the floor (action 1, step 0). The other players' machines are told it has appeared (message 0x32).

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.
   Pieces: 0 hide; 1 wait for the release; 2 wait the delay, then appear.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantBee_AppearOnWallStep(Thing *t) {
    BeeTail *v = (BeeTail *)t;

    t->moveFlags = MOVE_NO_WALLS | MOVE_NO_HITS;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x209; /* players' aim skips it (1), partners too (0x200); flag 8 is not known yet */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 1; /* on a wall */
        t->visible = 0; /* not drawn */
        /* fall through: piece 0 runs on into piece 1 in the same frame */
    case 1:
        /* Released: the set's delay, in seconds, turned into frames (30 a second in play). */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
        }
        break;
    case 2:
        if (--t->timer1 <= 0) {
            t->visible = 1; /* drawn */
            if (GiantBee_FindWall(&t->actor, &v->refVec.x, &v->contact.x) != 0) {
                /* Line up with the wall and stand on it, one unit off along its facing. */
                t->act[0] = GIANT_BEE_ACT_MOVE;
                t->act[1] = 0xC;
                t->act[2] = 0;
                t->act[3] = 0;
                Quat_AlignToAxis(v->alignQuat, &v->refVec.x, (s8)t->posture);
                Vec3_Add(t->pos, &v->contact.x, &v->refVec.x);
            } else {
                t->act[0] = GIANT_BEE_ACT_MOVE;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                t->posture = 0;
            }
            t->unkC2B = 0; /* clears its hidden step (unkC2B) */
            Enemy_SendChangedMessage(t, 0x32);
        }
        break;
    }
}

/* The bee sets off toward its target: from a wall it pushes off (action 1, step 3), elsewhere it takes off (step 2).
   When the target holds under 250 of its interest it picks an idle step instead. It tells the other players.

   When the game runs it: when an idle or wait step finds a target. In: t, the bee. Out: nothing (nothing happens
   with no target).

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantBee_StartApproach(Thing *t) {
    if (t->target != NULL) {
        t->prevAct[0] = t->act[0];
        t->prevAct[1] = t->act[1];
        if (t->interest[(u8)t->targetIsNpc][t->targetIndex] < 250) {
            GiantBee_ChooseIdle(t);
            return;
        }
        if (t->posture == 1) {
            t->nextStep = 3;
        } else {
            t->nextStep = 2;
        }
        t->act[0] = GIANT_BEE_ACT_MOVE;
        t->act[1] = t->nextStep;
        t->act[2] = 0;
        t->act[3] = 0;
        GiantBee_SetStepTimers(t);
        t->tellOthers = 1; /* online: send where it is and what it does */
    }
}

/* A bee of kind 0 picks its next move at the end of a chase. Under 250 interest in its target: glide (action 1,
   step 16). Close to the target (the game's shared reaction test,
   Enemy_ChooseAnswerToTarget, answers 3 or 4): attack with a dart (action
   2, step 0) or a sting dive (step 1), even odds, unless the target is in a state the bee leaves alone (status bits
   0x02000178, or the target's action 5): then it chases on. Otherwise it swoops past (action 1, step 15) when it was
   chasing, else it chases (step 4). It tells the other players.

   When the game runs it: through GiantBee_ChooseAttack. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantBee_PickAttackOrMove(Thing *t) {
    DrawObjFull *target = t->target;
    s8 response;

    if (t->interest[(u8)t->targetIsNpc][t->targetIndex] < 250) {
        t->act[0] = GIANT_BEE_ACT_MOVE;
        t->act[1] = 0x10;
    } else {
        /* How the target stands toward the bee (a helper still in assembly; 3 and 4 lead to an attack). */
        response = Enemy_ChooseAnswerToTarget(t, 0x10000, 24, 400.0f);
        switch (response) {
        case 3:
        case 4:
            if ((target->status & 0x02000178) || target->act[0] == 5) {
                t->act[0] = GIANT_BEE_ACT_MOVE;
                t->act[1] = 4;
            } else {
                t->act[0] = GIANT_BEE_ACT_ATTACK;
                if (random_number(1) & 1) {
                    t->act[1] = 0;
                } else {
                    t->act[1] = 1;
                }
            }
            break;
        case 1:
        case 2:
        default:
            if (t->prevAct[0] == 1 && t->prevAct[1] == 4) {
                t->act[0] = GIANT_BEE_ACT_MOVE;
                t->act[1] = 0xF;
            } else {
                t->act[0] = GIANT_BEE_ACT_MOVE;
                t->act[1] = 4;
            }
            break;
        }
    }
    GiantBee_SetStepTimers(t);
    t->tellOthers = 1; /* online: send where it is and what it does */
}

/* Does nothing in the game. In the original it reads the bee's piece and returns; only that read is left.

   When the game runs it: at the end of GiantBee_SetStepTimers. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantBee_ReadStepOnly(Thing *t) {
    if (t->target != NULL && t->act[0] == GIANT_BEE_ACT_MOVE) {
        /* Code note: an empty test of the piece, kept so it rebuilds exactly. */
        switch (t->act[2]) {
        case 0:
            return;
        }
    }
}

/* Starts the hurt action (action 3) for a hit the bee lives through. On the floor the step is the hit's strength (0
   light, 1 medium, 2 hardest) (0, 1 or 2: the fall-and-land steps); on a wall step 7, on the ceiling step 8; in the air
   3, 4 or 5 by strength (flinch, or drop).

   When the game runs it: when a hit lands and the bee is still alive. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantBee_StartHitReaction(Thing *t) {
    t->act[0] = GIANT_BEE_ACT_HURT;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->posture) {
    case 0:
        /* on the floor */
        switch (t->hitStrength) {
        case 0:
            t->act[1] = 0;
            break;
        case 1:
            t->act[1] = 1;
            break;
        case 2:
            t->act[1] = 2;
            break;
        }
        break;
    case 1:
        /* on a wall */
        switch (t->hitStrength) {
        case 0:
            t->act[1] = 7;
            break;
        case 1:
            t->act[1] = 7;
            break;
        case 2:
            t->act[1] = 7;
            break;
        }
        break;
    case 2:
        /* on the ceiling */
        switch (t->hitStrength) {
        case 0:
            t->act[1] = 8;
            break;
        case 1:
            t->act[1] = 8;
            break;
        case 2:
            t->act[1] = 8;
            break;
        }
        break;
    case 3:
        /* in the air */
        switch (t->hitStrength) {
        case 0:
            t->act[1] = 3;
            break;
        case 1:
            t->act[1] = 4;
            break;
        case 2:
            t->act[1] = 5;
            break;
        }
        break;
    }
}
