/* FILE 1 ONLY | game > enemies > giant bee > giant_bee_f1.c */
/* Giant bee (type 6), File 1: GiantBee_Move (action 1, moving; it calls the step from D_006FC130), GiantBee_Hidden
 * (action 5, hidden; it calls the step from D_006FC1C0) and the steps that go with them. The steps of all actions are
 * listed in giant_bee.c. */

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

/* The bee's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xD00];
    f32 normal[3];           /* 0xD00: the wall's normal */
    f32 point[3];            /* 0xD0C: the point on the wall */
    f32 tilt[4];             /* 0xD18: the quaternion that turns it to the surface it holds on to */
    f32 floorY;              /* 0xD28: the height of the floor below it */
} GiantGiantBee;

extern f32 D_00239E5C;

void GiantBee_StartApproach(Thing *t);

/* Action 1, moving about: updates how interested the bee is in each player, then runs the step it is in.
   File 1 only. */
void GiantBee_Move(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x18);
    D_006FC130[t->act[1]](t);
}

/* Action 1, step 12: lets itself down, 10 a frame, until its wait is over and it sees a target. Then plays motion 0x17
   and goes for the target, or picks an idle action when that is gone.
   File 1 only. */
void GiantBee_DescendAndWatchStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 0, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        t->pos[1] -= 10.0f;
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            if (Enemy_PickTarget(t, 250)) {
                t->act[2]++; /* on to the next piece */
                GiantBee_PlayMotion(t, 0x17, 0.0f);
            }
        }
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (Enemy_PickTarget(t, 250)) {
                GiantBee_StartApproach(t);
            } else {
                GiantBee_ChooseIdle(t);
            }
        }
        break;
    }
}

/* The giant bee sinks to the floor and lands, or waits briefly when there is no floor below it.
   File 1 only. */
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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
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
        t->noFloor = 0;
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            GiantBee_StartAction(t, 4, 1);
        }
        break;
    case 4:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            GiantBee_PlayMotion(t, 0xE, 16.0f);
        }
        break;
    case 5:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            GiantBee_ChooseIdle(t);
        }
        break;
    }
}

/* Action 3, step 7: is hit on a wall: lets go of it (motion 0x11), drops to the floor and lands (motion 0x13), then
   goes to action 4: step 1 alive, else step 0, or step 2 when unk43[1] of its enemy set is 1 (not known what it is
   for).
   File 1 only. */
void GiantBee_FallFromWallStep(Thing *t) {
    GiantGiantBee *bee = (GiantGiantBee *)t;

    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 3;
        GiantBee_PlayMotion(t, 0x11, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            GiantBee_PlayMotion(t, 0x10, 18.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (!(D_00239E5C + bee->floorY < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = D_00239E5C + bee->floorY;
            t->posture = 0;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
        }
        if (!(bee->floorY < t->pos[1])) {
            t->pos[1] = bee->floorY;
        }
        break;
    case 3:
        t->noFloor = 0;
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp > 0) {
                GiantBee_StartAction(t, 4, 1);
                break;
            }
            if (gEnemySets[t->set].unk43[1] == 1) {
                GiantBee_StartAction(t, 4, 2);
                break;
            }
            GiantBee_StartAction(t, 4, 0);
        }
        break;
    }
}

/* Action 3, step 8: is hit on the ceiling: lets go (motion 4), turns over, drops to the floor and lands (motion 0x13),
   then goes to action 4 as after step 7.
   File 1 only. */
void GiantBee_FallFromCeilingStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 4, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->noFloor = 1; /* it is not put on the floor */
            t->posture = 3;
            Char_BounceHeadingOffWall(&t->actor, ((GiantGiantBee *)t)->normal);
            t->unkD0 = -5.0f;
            GiantBee_PlayMotion(t, 0x10, 18.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (t->pos[1] <= t->floorY) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = t->floorY;
            t->posture = 0;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp > 0) {
                GiantBee_StartAction(t, 4, 1);
                break;
            }
            if (gEnemySets[t->set].unk43[1] == 1) {
                GiantBee_StartAction(t, 4, 2);
                break;
            }
            GiantBee_StartAction(t, 4, 0);
        }
        break;
    }
}

/* Action 3, step 9: dies on the floor: plays motions 0x12, 0x13 and 0x16, then goes to action 4, step 0, or step 2 when
   unk43[1] of its enemy set is 1 (not known what it is for).
   File 1 only. */
void GiantBee_DieOnFloorStep(Thing *t) {
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 1;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 0x12, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            GiantBee_PlayMotion(t, 0x13, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            GiantBee_PlayMotion(t, 0x16, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            if (gEnemySets[t->set].unk43[1] == 1) {
                GiantBee_StartAction(t, 4, 2);
                break;
            }
            GiantBee_StartAction(t, 4, 0);
        }
        break;
    }
}

/* Action 4, step 1: gets up with one motion, then picks an idle action.
   File 1 only. */
void GiantBee_GetUpStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantBee_PlayMotion(t, 0x15, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            GiantBee_ChooseIdle(t);
        }
        break;
    }
}

/* Action 5, hidden until its set releases it: runs the step it is in, then sets bit 0x100 of its enemy flags
   (not known what it is for).
   File 1 only. */
void GiantBee_Hidden(Thing *t) {
    D_006FC1C0[t->act[1]](t);
    t->enemyFlags |= 0x100;
}

/* Action 5, steps 0 and 1. Keeps the bee hidden and out of play.
   File 1 only. */
void GiantBee_StayHidden(Thing *t) {
    t->visible = 0; /* not drawn */
    t->moveFlags = 0x1F;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 0x8;
}

/* Action 5, step 3: stays hidden until its set releases it, then appears on the nearest wall and goes to action 1,
   step 10; with no wall near, to action 1, step 0.
   File 1 only. */
void GiantBee_AppearOnWallNowStep(Thing *t) {
    GiantGiantBee *bee = (GiantGiantBee *)t;
    s16 delay;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        t->posture = 1;
        if (gEnemySets[t->set].released != 0) {
            t->visible = 1; /* drawn */
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = delay * 60 / gFrameStep;
            if (GiantBee_FindWall(&t->actor, bee->normal,
                                                                                        bee->point) != 0) {
                t->act[0] = GIANT_BEE_ACT_MOVE;
                t->act[1] = 0xA;
                t->act[2] = 0;
                t->act[3] = 0;
                Quat_AlignToAxis(bee->tilt, bee->normal, (s8)t->posture);
                Vec3_Add(t->pos, bee->point, bee->normal);
            } else {
                t->act[0] = GIANT_BEE_ACT_MOVE;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                t->posture = 0;
            }
            t->unkC2B = 0;
            Enemy_SendChangedMessage(t, 0x32);
        }
        break;
    }
}

/* Action 5, step 4: stays hidden until its set releases it and the set's wait is over, then appears on the nearest
   wall and goes to action 1, step 12; with no wall near, to action 1, step 0.
   File 1 only. */
void GiantBee_AppearOnWallStep(Thing *t) {
    GiantGiantBee *bee = (GiantGiantBee *)t;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 1;
        t->visible = 0; /* not drawn */
        /* fall through */
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
        }
        break;
    case 2:
        if (--t->timer1 <= 0) {
            t->visible = 1; /* drawn */
            if (GiantBee_FindWall(&t->actor, bee->normal,
                                                                                        bee->point) != 0) {
                t->act[0] = GIANT_BEE_ACT_MOVE;
                t->act[1] = 0xC;
                t->act[2] = 0;
                t->act[3] = 0;
                Quat_AlignToAxis(bee->tilt, bee->normal, (s8)t->posture);
                Vec3_Add(t->pos, bee->point, bee->normal);
            } else {
                t->act[0] = GIANT_BEE_ACT_MOVE;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                t->posture = 0;
            }
            t->unkC2B = 0;
            Enemy_SendChangedMessage(t, 0x32);
        }
        break;
    }
}

/* Starts the way to its target: action 1, step 3 from a wall, otherwise step 2; idles instead when the target holds
   too little of its interest.
   File 1 only. */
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
        t->tellOthers = 1; /* (online) tell the other players' machines */
    }
}

/* Chooses what to do once its target is in reach: keep moving, or attack in one of two ways; keeps moving when the
   target holds too little of its interest.
   File 1 only. */
void GiantBee_PickAttackOrMove(Thing *t) {
    DrawObjFull *target = t->target;
    s8 response;

    if (t->interest[(u8)t->targetIsNpc][t->targetIndex] < 250) {
        t->act[0] = GIANT_BEE_ACT_MOVE;
        t->act[1] = 0x10;
    } else {
        response = select_interaction_response_code_from_actor_policy_and_contact_candidate(t, 0x10000, 24, 400.0f);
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
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Does nothing: all that is left of it is a read of the bee's step.
   File 1 only. */
void GiantBee_ReadStepOnly(Thing *t) {
    if (t->target != NULL && t->act[0] == GIANT_BEE_ACT_MOVE) {
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: a switch on the step
           whose one case returns: only the step's load is left */
        switch (t->act[2]) {
        case 0:
            return;
        }
    }
}

/* Starts action 3 at the step for a hit it survives, by what the bee clings to and, on the floor or in the air, by
   how hard the hit was.
   File 1 only. */
void GiantBee_StartHitReaction(Thing *t) {
    t->act[0] = GIANT_BEE_ACT_HURT;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->posture) {
    case 0:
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
