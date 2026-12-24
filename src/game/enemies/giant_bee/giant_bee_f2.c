/* FILE 2 ONLY | game > enemies > giant bee > giant_bee_f2.c */
/* Giant bee (type 6), File 2: GiantBee_Hidden (action 5, hidden; it calls the step from D_0073CC90) and the steps that
 * go with it; GiantBee_Move (action 1) is in giant_bee_move_f2.c. The steps of all actions are listed in
 * giant_bee.c. */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "gamedecl.h"
#include "object.h"
#include "enemy_ai.h"
#include "game_enemies_giant_bee_decls.h"
#include "giant_spider_decls.h"
#include "enums/act_giant_bee.h"
#include "enums/floor_kind.h"

/* The bee's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xD18];
    f32 normal[3];           /* 0xD18: the wall's normal */
    f32 point[3];            /* 0xD24: the point on the wall */
    f32 tilt[4];             /* 0xD30: the quaternion that turns it to the surface it holds on to */
    u8 padD40[0xD60 - 0xD40];
    f32 floor81Y;            /* 0xD60: the height of the kind 0x81 floor below it */
} GiantBeeGiantBee;


void GiantBee_NoteWaterBelow(Thing *t);
void GiantBee_PlaySplashSound(Thing *t);

void GiantBee_StartApproach(Thing *t);

/* Action 1, step 12: lets itself down, 10 a frame, until its wait is over and it sees a target. Then plays motion 0x17
   and goes for the target, or picks an idle action when that is gone.
   File 2 only. */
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

/* The giant bee sinks to the floor and lands, or waits briefly when there is no floor below it; File 2 also notes
   the floor it lands on, for the landing sound.
   File 2 only. */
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
            GiantBee_NoteWaterBelow(t);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (!(D_2492F8 + v->lowerHeight < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = D_2492F8 + v->lowerHeight;
            t->posture = 0;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
        }
        GiantBee_PlaySplashSound(t);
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
        GiantBee_PlaySplashSound(t);
        break;
    case 5:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            GiantBee_StartAction(t, 1, 4);
        }
        break;
    }
}

/* Remembers the height of the water below a falling bee, and whether there is any, for the landing sound.
   File 2 only. */
void GiantBee_NoteWaterBelow(Thing *t) {
    u8 kind;
    Vec3 pos;

    *(s16 *)t->unkC = 0;
    pos = *(Vec3 *)t->pos;
    pos.y += 500.0f;
    ((GiantBeeGiantBee *)t)->floor81Y = Coll_GetFloorHeight(&pos.x, &kind, 0x81);
    if (kind == 0x81) {
        *(s16 *)t->unkC = 1;
    }
}

/* Plays a sound once when the falling bee reaches the water level found by GiantBee_NoteWaterBelow.
   File 2 only. */
void GiantBee_PlaySplashSound(Thing *t) {
    if (*(s16 *)t->unkC != 0 && t->pos[1] <= ((GiantBeeGiantBee *)t)->floor81Y) {
        request_spatial_actor_sound_bank12((DrawObjFull *)t, 0xD, 0);
        *(s16 *)t->unkC = 0;
    }
}

/* Action 3, step 9: dies on the floor: plays motions 0x12, 0x13 and 0x16, then goes to action 4, step 0, or step 2 when
   unk43[1] of its enemy set is 1 (not known what it is for).
   File 2 only. */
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

/* Action 4, step 1: gets up with motion 0x15, then picks an idle action.
   File 2 only. */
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
   File 2 only. */
void GiantBee_Hidden(Thing *t) {
    D_0073CC90[t->act[1]](t);
    t->enemyFlags |= 0x100;
}

/* Action 5, steps 0 and 1. Hides the enemy and takes it out of play.
   File 2 only. */
void GiantBee_StayHidden(Thing *t) {
    t->visible = 0; /* not drawn */
    t->moveFlags = 0x1F;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
}

/* Action 5, step 4: hidden until its set may start and the set's wait is over. Then it appears on the nearest wall and
   goes to action 1, step 12, or to step 0 when there is no wall.
   File 2 only. */
void GiantBee_AppearOnWallStep(Thing *t) {
    GiantBeeGiantBee *bee = (GiantBeeGiantBee *)t;
    s16 left;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 1;
        t->visible = 0; /* not drawn */
    case 1:
        t->visible = 0; /* not drawn */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
        }
        break;
    case 2:
        t->visible = 0; /* not drawn */
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left <= 0) {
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
            FIELD(t, u8, 0xC48) = 0;
            Enemy_SendChangedMessage(t, 0x32);
        }
        break;
    }
}

/* Starts the way to its target: action 1, step 3 from a wall, otherwise step 2; idles instead when the target holds
   too little of its interest.
   File 2 only. */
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

/* Chooses what to do once its target is in reach: keep moving, or attack in one of two ways; File 2 judges the
   target by its flags alone.
   File 2 only. */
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
            if (target->status & 0x8DC8) {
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
   File 2 only. */
static void GiantBee_ReadStepOnly(Thing *t) {
    if (t->target != NULL) {
        if (t->act[0] == GIANT_BEE_ACT_MOVE) {
            /* Written this way so it rebuilds the original exactly; the game plays the same. match: a switch on the
               step whose one case returns: only the step's load is left */
            switch (t->act[2]) {
            case 0:
                return;
            }
        }
    }
}

/* Builds its tilt from the surface it holds on to and moves it for this frame. While it changes surface (action 1, step
   7) its matrix takes its new place first.
   File 2 only. */
void GiantBee_ApplyTiltAndMove(Thing *t) {
    GiantBeeGiantBee *bee = (GiantBeeGiantBee *)t;

    if (t->act[0] == GIANT_BEE_ACT_MOVE && t->act[1] == 7) {
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    Quat_AlignToAxis(bee->tilt, bee->normal, t->posture);
    GiantBee_CommitMovement(t);
}
