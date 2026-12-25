/* BOTH GAMES | game > enemies > giant spider > giant_spider.c */
/* The giant spider (enemy type 7): its steps for idling, turning, attacking, spitting, leaping and dropping, and the
   helpers that keep it on a surface.

   It clings to a surface: its posture is 0 on the floor, 1 on a wall, 2 on the ceiling. Every enemy keeps what it is
   doing in act[0..3] (docs/GLOSSARY.md, "action"): act[0] its action, act[1] the step, act[2] the piece of the step.
   The tables (step_tables_f1.c; File 2 numbers them the same):
     action 1  moving: 0 idle, 1 walk about, 2 turn on the spot, 3 stand, 4 chase, 5 turn to the target, 6 drop to
               the floor, 7 turn onto another surface, 8 slide back to a sent pose (online)
     action 2  attacking: 0 spit, 1 leap at the target, 2 spit (slower), 3 bite
     action 3  hurt: 0 flinch, 1 jump off the surface, 2 drop off it
     action 4  down: 0 fall over, 1 get up, 2 die, 3 stagger, 4 get up from its back, 5 die on its back

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "script.h"
#include "vu0.h"
#include "gamedecl.h"
#include "enemy_ai.h"
#include "giant_spider.h"
#include "giant_spider_decls.h"
#include "game_enemies_types.h"
#include "enums/act_giant_spider.h"
#include "enums/floor_kind.h"




extern Speed12 gEnemySpeedsColumn2[];



void GiantSpider_RollTurnSide(Thing *t);

/* Plays its idle motion and counts down its wait; when a target appears or the wait ends it picks its next action.
   Action 1, step 0. Runs every frame of the step; you see the spider sit still on its wall, floor or ceiling.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantSpider_IdleStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantSpider_PlayMotion(t, 0, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 2) {
            if (--t->timer1 <= 0) {
                GiantSpider_StartRandomIdle(t);
            }
        } else {
            if (t->timer3 == 0 && Enemy_PickTarget(t, 0xFA) != 0) {
                GiantSpider_ChooseAction(t);
            }
        }
        break;
    }
}

/* Plays a turning motion and turns the spider on the spot, to the side its variant says, until the wait ends; then
   it chooses its next action.
   Action 1, step 2. Runs every frame of the step; you see the spider turn on the spot.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantSpider_TurnInPlaceStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->act[3] != 0) {
            t->turnStep = gFrameStep * -0xCC;
            GiantSpider_PlayMotion(t, 7, 0.0f);
        } else {
            t->turnStep = gFrameStep * 0xCC;
            GiantSpider_PlayMotion(t, 8, 0.0f);
        }
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        t->rot[1] += t->turnStep;
        if (--t->timer1 < 0) {
            GiantSpider_StartRandomIdle(t);
        } else if (t->timer3 == 0 && Enemy_PickTarget(t, 0xFA) != 0) {
            GiantSpider_ChooseAction(t);
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* The spider falls from the surface it clings to to the floor and lands, then chooses what to do next, or goes to
   its death action when it has no health left.
   Action 1, step 6. Runs every frame of the step; you see the spider drop off its wall or ceiling to the floor.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantSpider_DropToFloor(Thing *t) {
    SpiderTail *v = (SpiderTail *)t;
    f32 height;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantSpider_PlayMotion(t, 4, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->noFloor = 1; /* it is not put on the floor */
            height = t->pos[1] - (166.0f + v->lowerHeight);
            t->unkC40 = height;
            if (height == 0.0f) {
                t->unkC40 = D_00239E14;
            }
            GiantSpider_SetFallTimer(t, t->unkC40, -10.0f);
            t->timer1 *= gFrameStep;
            GiantSpider_PlayMotion(t, 5, 0.0f);
        }
        break;
    case 2:
        t->noFloor = 1; /* it is not put on the floor */
        t->forward[1] -= t->accel[1];
        t->pos[1] += t->forward[1];
        if (Actor_AdvanceMotionTracks(t, 20.0f / t->timer1) > 0 || t->pos[1] < 166.0f + v->lowerHeight) {
            t->act[2]++; /* on to the next piece */
            t->noFloor = 0;
            t->posture = 0;
            Char_BounceHeadingOffWall(&t->actor, &v->refVec.x);
            t->pos[1] = v->lowerHeight;
            GiantSpider_PlayMotion(t, 6, 0.0f);
            t->tellOthers = 7;
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp > 0) {
                GiantSpider_ChooseAction(t);
            } else {
                GiantSpider_StartAction(t, 4, 5);
            }
        }
        break;
    }
}

/* Gets the spider back to the action it was in before a turn onto another surface: restores the saved step and the
   motion for the new surface. File 1 also limits the timer in one scenario.
   Called at the end of a turn onto another surface.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void restore_surface_action(Thing *t) {
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[1] = t->act[3];
    t->act[2] = 1;
    t->act[3] = 0;
#ifdef VERSION_F1
    if (gOptionsScenario[0] == 0x29 && gOptionsRoom[0] == 0x25) {
        t->timer1 &= 0xF;
    }
#endif
    GiantSpider_PlayWalkOrStandMotion(t, (s8)t->act[1]);
}

/* Plays the turn onto another surface, then goes back to what the spider was doing, now standing on the new surface.
   Action 1, step 7. Runs every frame of the step; you see the spider climb round onto another surface.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantSpider_TurnOntoSurface(Thing *t) {
    SpiderTail *v = (SpiderTail *)t;

    t->noFloor = 1; /* it is not put on the floor */
    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    t->moveFlags |= 0xD;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2] = 4;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        GiantSpider_PlayMotion(t, 2, 0.0f);
        break;
    case 1:
        t->act[2] = 4;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        GiantSpider_PlayMotion(t, 3, 0.0f);
        break;
    case 2:
        t->act[2] = 5;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        GiantSpider_PlayMotion(t, 2, 0.0f);
        break;
    case 3:
        t->act[2] = 6;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        GiantSpider_PlayMotion(t, 2, 0.0f);
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            restore_surface_action(t);
            Quat_AlignToAxis(v->alignQuat, &v->refVec.x, (s8)t->posture);
            GiantSpider_SnapToWall(t);
            t->tellOthers = 7;
        }
        break;
    case 5:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            restore_surface_action(t);
            if (t->posture == 1) {
                t->posture = 0;
            } else {
                t->posture = 1;
            }
            Quat_AlignToAxis(v->alignQuat, &v->refVec.x, (s8)t->posture);
            t->tellOthers = 7;
        }
        break;
    case 6:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            restore_surface_action(t);
            if (t->posture == 1) {
                t->posture = 2;
            } else {
                t->posture = 1;
            }
            Quat_AlignToAxis(v->alignQuat, &v->refVec.x, (s8)t->posture);
            t->tellOthers = 7;
        }
        break;
    }
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
}

/* Slides the spider back to the position and heading it saved, over 20 frames, while it plays its walking motion;
   then goes back to its saved action.
   Action 1, step 8. Runs every frame of the step, online; you see the spider glide back to where it was. 20 frames at
   60 a second.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantSpider_SlideBackStep(Thing *t) {

    t->moveFlags = 5;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->slideTime = 0x14;
        t->slideStep[0] /= (f32)t->slideTime;
        t->slideStep[1] /= (f32)t->slideTime;
        t->slideStep[2] /= (f32)t->slideTime;
        t->slideTurn /= t->slideTime;
        GiantSpider_PlayMotion(t, 1, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->slideStep, t->pos);
        t->rot[1] += t->slideTurn;
        if (--t->slideTime <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->slideEnd;
            t->rot[1] = t->slideHeading;
            t->act[0] = t->slideAct[0];
            t->act[1] = t->slideAct[1];
            t->act[2] = t->slideAct[2];
            t->act[3] = t->slideAct[3];
            t->timer0 = t->slideTimer0;
            t->timer1 = t->slideTimer1;
        }
        break;
    }
}

/* Action 2, attacking: runs the attack step the spider is in.
   Runs every frame while the spider attacks.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantSpider_Attack(Thing *t) {
    jtbl_006FD110[t->act[1]](t);
}

/* While it has a target, plays one motion and at frame 16 spits a shot at the target; then chooses its next action.
   Action 2, step 0. Runs every frame of the step; you see the spider spit at you (at animation frame 16).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantSpider_SpitStep(Thing *t) {
    Vec3 v;

    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++; /* on to the next piece */
            GiantSpider_PlayMotion(t, 9, 0.0f);
            t->parts[33] &= 0xFE;
            break;
        case 1:
            if (Actor_AdvanceMotionTracks(t, gEnemySpeedsColumn2[t->speedRow].speed) > 0) {
                GiantSpider_ChooseAction(t);
                t->timer3 = 0x12C / gFrameStep;
            }
            if (t->layers[0].frame == 16.0f) {
                v = D_006FD158;
                flvecApplyMat33_2(&v.x, t->mtx);
                Vec3_Add(&v.x, &v.x, (f32 *)(FIELD(t->model, s32, 0x860) + 0x30));
                Shot_Create((DrawObjFull *)t, t->mtx, &v.x, t->rot, VER(0xC, 7), 0);
            }
            break;
        }
    }
}

/* Leaps at its target: plays the jump motion with a hit zone, falls under its own weight when high above the floor,
   and chooses its next move when it lands.
   Action 2, step 1. Runs every frame of the step; you see the spider leap at you.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantSpider_LeapAtTargetStep(Thing *t) {
    f32 floor = t->floorY;

    if (!t->target) {
        return;
    }
    t->moveFlags |= 8; /* for this frame: it moves as far as its animation does */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantSpider_PlayMotion(t, 10, 0.0f);
        t->contactFlags &= ~1;
        Sound_StartFromBank(t, 0x51, 1);
        break;
    case 2:
        t->forward[1] -= t->accel[1];
        t->pos[1] += t->forward[1];
        if (t->pos[1] < floor) {
            t->act[2] = 1;
        }
        /* fall through */
    case 1:
        floor = t->floorY;
        if (Actor_AdvanceMotionTracks(t, gEnemySpeedsColumn2[t->speedRow].speed) > 0) {
            t->noFloor = 0;
            t->pos[1] = floor;
            GiantSpider_ChooseAction(t);
            t->timer3 = 300 / gFrameStep;
        }
        if (t->floorKind != FLOOR_KIND_NONE) {
            if (t->pos[1] < floor) {
                t->noFloor = 0;
            }
            if (t->act[2] == 1 && t->pos[1] > floor + 50.0f) {
                t->act[2]++; /* on to the next piece */
                t->forward[1] = 0.0f;
                t->accel[1] = gFrameStep;
            }
        }
        break;
    }
}

/* While it has a target, plays one motion and at frame 30 spits a shot at the target; then chooses its next action.
   Action 2, step 2. Runs every frame of the step; you see the spider spit at you (at animation frame 30).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantSpider_SpitSlowStep(Thing *t) {
    Vec3 v;

    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++; /* on to the next piece */
            GiantSpider_PlayMotion(t, 0xB, 0.0f);
            t->parts[33] &= 0xFE;
            break;
        case 1:
            if (Actor_AdvanceMotionTracks(t, gEnemySpeedsColumn2[t->speedRow].speed) > 0) {
                GiantSpider_ChooseAction(t);
                t->timer3 = 0x12C / gFrameStep;
            }
            if (t->layers[0].frame == 30.0f) {
                v = D_006FD168;
                flvecApplyMat33_2(&v.x, t->mtx);
                Vec3_Add(&v.x, &v.x, (f32 *)(FIELD(t->model, s32, 0x860) + 0x30));
                Shot_Create((DrawObjFull *)t, t->mtx, &v.x, t->rot, VER(0xC, 7), 0);
            }
            break;
        }
    }
}

/* Starts the fall of a drop from a surface: it is falling, so no floor holds it, and it turns to face along the
   surface it left. unkC40 is the height it falls.
   Called when a drop starts.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void prepare_drop(Thing *t) {
    SpiderTail *v = (SpiderTail *)t;
    f32 height;

    t->act[2]++; /* on to the next piece */
    t->noFloor = 1; /* it is not put on the floor */
    height = t->pos[1] - (D_00239E58 + v->lowerHeight);
    t->unkC40 = height;
    if (height == 0.0f) {
        t->unkC40 = D_00239E14;
    }
    t->posture = 0;
    Char_BounceHeadingOffWall(&t->actor, &v->refVec.x);
}

/* The fall of a drop: both start differently, then run the falling motion until the timer ends, then land.
   Runs every frame of a drop.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void tick_drop(Thing *t, s32 landingMotion) {
    SpiderTail *v = (SpiderTail *)t;

    t->noFloor = 1; /* it is not put on the floor */
    t->forward[1] -= t->accel[1];
    t->pos[1] += t->forward[1];
    if (--t->timer1 < 0) {
        t->act[2]++; /* on to the next piece */
        t->noFloor = 0;
        t->pos[1] = v->lowerHeight;
        GiantSpider_PlayMotion(t, landingMotion, 0.0f);
    }
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
}

/* The end of a drop: when the landing motion ends it goes to action 4, step 1 alive, else step 2.
   Runs every frame at the end of a drop.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void finish_drop(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        if (t->hp > 0) {
            GiantSpider_StartAction(t, 4, 1);
        } else {
            GiantSpider_StartAction(t, 4, 2);
        }
    }
}

/* Jumps off the surface it clings to in an arc, hangs for a moment, then falls.
   Action 3, step 1. Runs every frame of the step; you see the spider jump off its wall or ceiling.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantSpider_JumpOffSurfaceStep(Thing *t) {
    SpiderTail *v = (SpiderTail *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantSpider_PlayMotion(t, 25, 0.0f);
        t->timer0 = 20 / gFrameStep;
        Vec3_Scale(t->forward, &v->refVec.x, 5.0f * gFrameStep);
        t->forward[1] = 0.0f;
        t->accel[1] = gFrameStep;
        break;
    case 1:
        t->forward[1] -= t->accel[1];
        Vec3_Add(t->pos, t->pos, t->forward);
        if (--t->timer0 > 0) {
            v->refVec.y -= D_00239D7C;
            flvecNormalize(&v->refVec.x);
            Quat_AlignToAxis(v->alignQuat, &v->refVec.x, 1);
        } else if (t->timer0 == 0) {
            t->forward[0] = t->forward[2] = 0.0f;
            v->refVec.y = -2.0f;
            flvecNormalize(&v->refVec.x);
            Quat_AlignToAxis(v->alignQuat, &v->refVec.x, 1);
        }
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            prepare_drop(t);
            GiantSpider_SetFallTimer(t, t->unkC40, t->forward[1]);
            GiantSpider_PlayMotion(t, 26, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        tick_drop(t, 27);
        break;
    case 3:
        finish_drop(t);
        break;
    }
}

/* Drops from the surface the spider clings to and falls, faster every frame.
   Action 3, step 2. Runs every frame of the step; you see the spider fall off its wall or ceiling.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantSpider_Drop(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantSpider_PlayMotion(t, 22, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            prepare_drop(t);
            GiantSpider_SetFallTimer(t, t->unkC40, -10.0f);
            GiantSpider_PlayMotion(t, 23, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        tick_drop(t, 24);
        break;
    case 3:
        finish_drop(t);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/giant_spider/giant_spider_f2.c. */
/* Saves its state and starts action 1 at a random step (0 to 2; only 0 or 1 after step 2).
   Called when the spider calms down.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in giant_spider_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_StartRandomIdle(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == GIANT_SPIDER_ACT_MOVE && t->act[1] == 2) {
        t->nextStep = random_number(1) & 1;
    } else {
        t->nextStep = random_number(1) % 3;
    }
    t->act[0] = GIANT_SPIDER_ACT_MOVE;
    t->act[1] = t->nextStep;
    GiantSpider_SetStepTimers(t);
    t->tellOthers = 7;
}

/* The giant spider picks its next move from the distance and angle of its target and the surface it clings to:
   chase, bite, lunge, or turn to face it first.
   Called when a step ends and the spider has a target; you see it chase, bite, lunge or turn. Distances are game units.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantSpider_ChooseAction(Thing *t) {
    DrawObjFull *target = t->target;
    s32 angle;

    if (target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->interest[(u8)t->targetIsNpc][t->targetIndex] < 250 || t->timer3 > 0) {
        GiantSpider_StartRandomIdle(t);
        return;
    }
    switch (t->posture) {
    case 0:
        angle = 0x3FFC;
        t->chaseRange = 600.0f;
        break;
    case 1:
        angle = 0x3FFC;
        t->chaseRange = 250.0f;
        break;
    case 2:
        angle = 0x10000;
        t->chaseRange = 100.0f;
        break;
    }
    switch ((s8)select_interaction_response_code_from_actor_policy_and_contact_candidate(t, angle, 3, t->chaseRange)) {
    case 1:
        t->act[0] = GIANT_SPIDER_ACT_MOVE;
        t->act[1] = 4;
        break;
    case 2:
        t->act[0] = GIANT_SPIDER_ACT_MOVE;
        t->act[1] = 3;
        break;
    case 3:
        if (t->posture == 0 && t->targetDist < 200.0f && (t->targetAngle >= 0x4000 || t->targetAngle <= -0x4000) &&
            !(target->status & VER(0x2000000, 0x8DC8)) && t->prevAct[0] != 2) {
            t->act[0] = GIANT_SPIDER_ACT_ATTACK;
            t->act[1] = 3;
        } else if (t->targetDist < t->chaseRange) {
            t->act[0] = GIANT_SPIDER_ACT_MOVE;
            t->act[1] = 3;
        } else if (t->posture == 2 && t->targetDist < 200.0f && !(random_number(1) & 3)) {
            t->act[0] = GIANT_SPIDER_ACT_MOVE;
            t->act[1] = 6;
        } else {
            t->act[0] = GIANT_SPIDER_ACT_MOVE;
            t->act[1] = 4;
        }
        break;
    case 4:
        if (!(target->status & VER(0x2000000, 0x8DC8))) {
            switch (t->posture) {
            case 0:
                if (t->targetDist < 250.0f) {
                    t->act[0] = GIANT_SPIDER_ACT_ATTACK;
                    t->act[1] = 0;
                } else if (t->targetDist < 600.0f) {
                    t->act[0] = GIANT_SPIDER_ACT_ATTACK;
                    t->act[1] = 1;
                } else {
                    t->act[0] = GIANT_SPIDER_ACT_MOVE;
                    t->act[1] = 4;
                }
                break;
            case 1:
                if (t->targetDist < 250.0f) {
                    Vec3 forward = D_006FD178;

                    flvecApplyMat33_2(&forward.x, t->mtx);
                    if (forward.y <= 0.5f) {
                        t->act[0] = GIANT_SPIDER_ACT_ATTACK;
                        t->act[1] = 0;
                    } else {
                        t->act[0] = GIANT_SPIDER_ACT_MOVE;
                        t->act[1] = 3;
                    }
                } else {
                    t->act[0] = GIANT_SPIDER_ACT_MOVE;
                    t->act[1] = 4;
                }
                break;
            case 2:
                if (t->targetDist < 100.0f) {
                    t->act[0] = GIANT_SPIDER_ACT_ATTACK;
                    t->act[1] = 2;
                } else {
                    t->act[0] = GIANT_SPIDER_ACT_MOVE;
                    t->act[1] = 4;
                }
                break;
            }
        } else {
            t->act[0] = GIANT_SPIDER_ACT_MOVE;
            t->act[1] = 3;
        }
        break;
    default:
        t->act[0] = GIANT_SPIDER_ACT_MOVE;
        t->act[1] = 3;
        break;
    }
    if (t->act[0] == GIANT_SPIDER_ACT_MOVE && (t->targetAngle > 0x2000 || t->targetAngle < -0x2000)) {
        t->act[3] = t->act[1];
        t->act[0] = GIANT_SPIDER_ACT_MOVE;
        t->act[1] = 5;
    }
    GiantSpider_SetStepTimers(t);
    t->tellOthers = 7;
}

/* NOT USED BY FILE 2: its own is in game/enemies/giant_spider/giant_spider_f2.c. */
/* In action 1, step 2, picks at random which way it turns (0 or 1).
   Called when the spider starts to turn on the spot.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in giant_spider_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_RollTurnSide(Thing *t) {
    if (t->act[0] == GIANT_SPIDER_ACT_MOVE) {
        switch (t->act[1]) {
        default:
            return;
        case 2:
            t->act[3] = random_number(1) & 1;
            break;
        }
    }
}

/* Clears the spider's timers, arms the wait of the step it starts (a random time for some steps) and rolls its turn
   side.
   Called each time the spider starts a step.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantSpider_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    t->timer0 = 0;
    switch (t->act[0]) {
    case GIANT_SPIDER_ACT_MOVE:
        switch (t->act[1]) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames(1);
            break;
        case 4:
            t->timer1 = (random_number(1) % 180 + 0x78) / gFrameStep;
            break;
        case 2:
        case 3:
            t->timer1 = (random_number(1) % 60 + 0x3C) / gFrameStep;
            break;
        case 1:
        case 5:
            t->timer1 = (random_number(1) % 120 + 0x3C) / gFrameStep;
            break;
        }
        break;
    }
    GiantSpider_RollTurnSide(t);
}

/* Puts the spider on the surface it met: turns it to face along it (turned half way round when it hangs on a ceiling
   and the surface runs across its normal), stands it off the surface by its radius and takes the surface's normal as
   its own.
   Called when the spider meets a new surface; you see it stick to it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void turn_onto_surface(Thing *t, Vec3 *hit, Vec3 *normal, Vec3 *origin) {
    SpiderTail *v = (SpiderTail *)t;
    s32 reverse;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    v->savedMotion = t->motion;
    t->act[3] = t->act[1];
    t->act[1] = 7;
    reverse = 0;
    if (!t->posture) {
        t->act[2] = 2;
    } else {
        t->act[2] = 3;
    }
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
    t->moveFlags |= 1; /* for this frame: walls do not stop it */
    t->pos[0] = hit->x + 131.0f * normal->x;
    t->pos[1] = hit->y + 131.0f * normal->y;
    t->pos[2] = hit->z + 131.0f * normal->z;
    GiantSpider_ApplyMovement(t);
    if (reverse) {
        t->rot[1] += 0x8000;
    }
    t->tellOthers = 7;
    v->contact = *hit;
    v->refVec = *normal;
}

/* The giant spider looks a short way ahead along its path and turns onto a surface it can climb.
   Called while the spider crawls; you see it climb onto a wall ahead.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantSpider_TurnOntoWall(Thing *t) {
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 step;
    Vec3 origin = {0};
    f32 length;
    s16 angle;

    if (!VER(t->hasGoal, t->unk_4)) {
        length = flvecCalcLength(t->vel);
        if (length > 0.0f) {
            Vec3_Scale(&step.x, t->vel, 130.0f / length);
            Vec3_Add(&end.x, &step.x, t->pos);
            if (Grid_ShortenSegment(
                    t->pos, &end.x, &hit.x, &normal.x, -1, 0, &kind)) {
                angle = GiantSpider_GetYawToPoint(t, &hit.x) - t->rot[1];
                if ((kind & 1) && (kind & 0x100000) && angle > -0x1000 && angle < 0x1000) {
                    turn_onto_surface(t, &hit, &normal, &origin);
                }
            }
        }
    }
}

/* Remembers what the spider was doing and starts action 1, step 7 (turning onto another surface) at the given
   sub-step.
   Called when the spider finds a surface to climb onto.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void start_surface_turn(Thing *t, s32 step) {
    SpiderTail *v = (SpiderTail *)t;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    v->savedMotion = t->motion;
    t->act[3] = t->act[1];
    t->act[1] = 7;
    t->act[2] = step;
}

/* The giant spider follows the surface it clings to round a corner, or goes back to the last place that held it.
   Called while the spider crawls; you see it go round corners.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantSpider_FollowSurfaceEdge(Thing *t) {
    SpiderTail *v = (SpiderTail *)t;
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
    f32 radius = 131.0f;
    f32 inset = 20.0f;
    s16 angle;
    u8 side;

    if (VER(t->hasGoal, t->unk_4)) {
        return;
    }
    length = flvecCalcLength(t->vel);
    if (length <= 0.0f) {
        return;
    }
    end = *(Vec3 *)t->vel;
    Vec3_Scale(&step.x, &end.x, 130.0f / length);
    end.x += step.x + (t->pos[0] + v->refVec.x);
    end.y += step.y + (t->pos[1] + v->refVec.y);
    end.z += step.z + (t->pos[2] + v->refVec.z);
    if (end.y < v->lowerHeight && !(t->pos[1] - end.y <= 125.0f)) {
        start_surface_turn(t, 2);
        t->rot[1] = Geom_HeadingTo(&origin.x, &v->refVec.x);
        t->pos[1] = v->lowerHeight + radius;
        GiantSpider_ApplyMovement(t);
        t->tellOthers = 7;
        return;
    }
    if (!(end.y <= v->upperHeight) && !(end.y - t->pos[1] <= 125.0f)) {
        start_surface_turn(t, 3);
        t->rot[1] = Geom_HeadingTo(&v->refVec.x, &origin.x);
        t->pos[1] = v->upperHeight - radius;
        GiantSpider_ApplyMovement(t);
        t->tellOthers = 7;
        return;
    }
    innerEnd.x = end.x - v->refVec.x * inset;
    innerEnd.y = end.y - v->refVec.y * inset;
    innerEnd.z = end.z - v->refVec.z * inset;
    Vec3_Add(&start.x, t->prevPos, &v->refVec.x);
    innerStart.x = start.x - v->refVec.x * inset;
    innerStart.y = start.y - v->refVec.y * inset;
    innerStart.z = start.z - v->refVec.z * inset;

    if (Grid_ShortenSegment(
            &start.x, &end.x, &hit.x, &normal.x, -1, 0, &kind)) {
        angle = GiantSpider_GetYawToPoint(t, &hit.x) - t->rot[1];
        if ((kind & 1) && (kind & 0x100000) && angle > -0x1000 && angle < 0x1000) {
            start_surface_turn(t, 0);
            side = 2;
            goto align;
        }
    }
    if (Grid_ShortenSegment(
            &end.x, &innerEnd.x, &hit.x, &normal.x, -1, 0, &kind)) {
        angle = GiantSpider_GetYawToPoint(t, &hit.x) - t->rot[1];
        if ((kind & 1) && (kind & 0x100000) && angle > -0x1000 && angle < 0x1000) {
            side = 1;
            goto align;
        }
    }
    if (Grid_ShortenSegment(
            &innerEnd.x, &innerStart.x, &hit.x, &normal.x, -1, 0, &kind)) {
        angle = GiantSpider_GetYawToPoint(t, &hit.x) - t->rot[1];
        if ((kind & 1) && (kind & 0x100000) && angle > -0x1000 && angle < 0x1000) {
            start_surface_turn(t, 1);
            side = 3;
            goto align;
        }
    }
    *(Vec3 *)t->pos = *(Vec3 *)t->prevPos;
    Enemy_ForgetTargets(t);
    GiantSpider_SnapToWall(t);
    GiantSpider_StartAction(t, 1, 3);
    return;

align:
    if (side == 1) {
        Vec3_Sub(&v->contact.x, &hit.x, &step.x);
        v->refVec = normal;
        Quat_AlignToAxis(v->alignQuat, &v->refVec.x, (s8)t->posture);
        return;
    }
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
    GiantSpider_ApplyMovement(t);
    Quat_FromDirections(&v->refVec.x, &normal.x, q);
    flQuatCnv(q, matrix);
    if (matrix[8] == 1.0f) {
        matrix[8] = kAlmostOne;
    }
    angle = (s16)(0.5f + 65536.0f * flArcSin(matrix[8]) / kTwoPi);
    t->rot[1] += (s16)(angle & 0xFFFF);
    v->contact = hit;
    v->refVec = normal;
    t->tellOthers = 7;
}

/* The giant spider looks ahead along its path and turns away from the floor or ceiling limit or a surface in its
   way, and returns 1 when it turned.
   Called while the spider crawls; you see it turn back from edges.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 GiantSpider_SteerOffSurface(Thing *t) {
    SpiderTail *v = (SpiderTail *)t;
    s32 kind;
    Vec3 target;
    Vec3 hit;
    Vec3 normal;
    Vec3 from;
    Vec3 to;
    f32 length;
    f32 reach = 262.0f;
    f32 offset = 20.0f;
    s16 turn = 0;

    if (VER(t->hasGoal, t->unk_4)) {
        return 0;
    }
    length = flvecCalcLength(t->vel);
    if (length <= 0.0f) {
        return 0;
    }
    Vec3_Scale(&target.x, t->vel, reach / length);
    Vec3_Add(&target.x, &target.x, t->pos);

    from.x = t->pos[0] - v->refVec.x * offset;
    from.y = t->pos[1];
    from.z = t->pos[2] - v->refVec.z * offset;
    to.x = target.x - v->refVec.x * offset;
    to.y = target.y;
    to.z = target.z - v->refVec.z * offset;
    if (t->posture == 1 && target.y < v->lowerHeight) {
        target = *(Vec3 *)t->pos;
        target.y -= reach;
        turn = 1;
    } else if (t->posture == 1 && !(target.y <= v->upperHeight)) {
        target = *(Vec3 *)t->pos;
        target.y += reach;
        turn = 1;
    } else if (Grid_ShortenSegment(
                   t->pos, &target.x, &hit.x, &normal.x, -1, 0, &kind) &&
               (kind & 1) && (kind & 0x100000)) {
        Vec3_Scale(&target.x, &normal.x, -reach);
        Vec3_Add(&target.x, &target.x, t->pos);
        turn = 1;
    } else if (Grid_ShortenSegment(
                   &to.x, &from.x, &hit.x, &normal.x, -1, 0, &kind) &&
               (kind & 1) && (kind & 0x100000)) {
        Vec3_Scale(&target.x, &normal.x, reach);
        Vec3_Add(&target.x, &target.x, t->pos);
        turn = 1;
    }
    if (turn) {
        t->rot[1] += S16_ClampAbs(GiantSpider_GetYawToPoint(t, &target.x) - t->rot[1], 0x800);
    }
    return (s8)turn;
}

/* Returns the heading from the spider to a point: in the world on the floor, otherwise in the frame turned to the
   surface it clings to.
   Called by steps that turn the spider toward something. Angles: 0x10000 is a full turn.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s16 GiantSpider_GetYawToPoint(Thing *t, f32 *target) {
    SpiderTail *v = (SpiderTail *)t;
    Vec3 rel;
    Vec3 origin = {0};
    Vec3 b = D_006FD210;
    Vec3 a = D_006FD220;
    f32 m[16];
    f32 q2[4];
    f32 q1[4];
    f32 q0[4];
    s16 r;

    switch (t->posture) {
    case 0:
        r = Geom_HeadingTo(t->pos, target);
        break;
    case 1:
        Quat_FromDirections(&v->refVec.x, &b.x, q0);
        flQuatCnv(q0, m);
        PointToPoint(&rel.x, target, t->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = Geom_HeadingTo(&origin.x, &rel.x);
        break;
    case 2:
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

#ifdef VERSION_F1
/* Resolves hit damage on the giant spider, releases an active grab, plays sound 6, updates the enemy-set status, and
   picks the reaction or knockdown.
   Runs when the spider is hit; you see it flinch, fall or die.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Spider_TakeHit(Thing *t) {
    DrawObjFull *attacker;
    s8 death;

    attacker = Enemy_FindAttacker(t);
    t->partner = attacker;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        ((Thing *)attacker)->grabAnswer = 6;
    }
    t->hitWhere = (((Enemy_GetPlayerAngleFromFacing(t, attacker->kind) + 0x4000) & 0xFFFFU) >> 15);
    gHitEffects[t->hitKind](t, 7);
    request_spatial_actor_sound_bank12(t, 6, 0);
    if (t->damage > 0) {
        Player_ClearFrameCounterD2C(attacker);
    }
    death = Enemy_ApplyHitDamage(t, attacker, 1000);
    if (death == 1) {
        gEnemySets[t->set].dead = 1;
    } else if (death == 2) {
        gEnemySets[t->set].dead = 2;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->act[0] == GIANT_SPIDER_ACT_ATTACK) {
        t->contactFlags |= 1;
        if (t->act[1] == 1) {
            t->act[0] = GIANT_SPIDER_ACT_DOWN;
            t->act[1] = 0;
        } else if (death != 0) {
            GiantSpider_StartDownAfterHit(t);
        } else {
            GiantSpider_StartHitReaction(t);
        }
    } else if (t->act[0] == GIANT_SPIDER_ACT_HURT) {
        if (death != 0 && t->act[1] == 0) {
            GiantSpider_StartDownAfterHit(t);
        } else {
            Knockback_StartRandomPair(
                D_0023B0E0, (Knock *)((SpiderKnocks *)t)->hitSlots);
            return 2;
        }
    } else if (t->act[0] == GIANT_SPIDER_ACT_DOWN) {
        if (death == 1 && (t->act[1] == 0 || t->act[1] == 3)) {
            t->act[0] = GIANT_SPIDER_ACT_DOWN;
            t->act[1] += 2;
        } else {
            Knockback_StartRandomPair(
                D_0023B0E0, (Knock *)((SpiderKnocks *)t)->hitSlots);
            return 2;
        }
    } else if (t->act[1] == 7) {
        Knockback_StartRandomPair(
            D_0023B0E0, (Knock *)((SpiderKnocks *)t)->hitSlots);
        return 2;
    } else if (t->act[1] == 6) {
        Knockback_StartRandomPair(
            D_0023B0E0, (Knock *)((SpiderKnocks *)t)->hitSlots);
        return 2;
    } else if (death != 0) {
        GiantSpider_StartDownAfterHit(t);
    } else {
        GiantSpider_StartHitReaction(t);
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
#endif
