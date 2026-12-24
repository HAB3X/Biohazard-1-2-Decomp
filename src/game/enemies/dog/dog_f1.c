/* FILE 1 ONLY | game > enemies > dog > dog_f1.c */
/* Cerberus, the zombie dog (enemy type 2), File 1: its set-up (action 0), chase, ledge fall, ambush rest and return
   steps, and its movement and wall tests. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "thing.h"
#include "vu0.h"
#include "dog.h"
#include "enemy_update.h"
#include "collection_f2.h"
#include "gamma_hunter_f1.h"
#include "actor_motion_step.h"
#include "shared_decls.h"
#include "gamedecl.h"
#include "gamma_hunter.h"
#include "game_enemies_dog_file_types.h"
#include "game_enemies_dog_decls.h"
#include "avatar_scene_f1_decls.h"
#include "enums/act_dog.h"

/* The dog's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xC0];
    Vec3 vel;                /* 0xC0: how far it moved this frame */
    u8 padCC[0xB99 - 0xCC];
    u8 unkB99;               /* 0xB99: part of the key of the place it comes back at */
    u8 padB9A[0xCE8 - 0xB9A];
    s8 unkCE8;               /* 0xCE8 */
    u8 padCE9[0xCFC - 0xCE9];
    s8 unkCFC;               /* 0xCFC */
    u8 padCFD[0xD0C - 0xCFD];
    f32 unkD0C[3];           /* 0xD0C */
} Dog;


/* A scene relocation record: where an enemy comes back. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u16 yaw;
    s32 pos[3];
} RelocRecord;

extern u8 gFrameStep; /* frames per game frame */
extern DogSpeedRow gEnemySpeeds[];
extern EnemySet gEnemySets[];

void Char_FindFloor(Actor *t, f32 *p, s32 want);
void Dog_StartStepTimers(Thing *t);
s32 Coll_IsBlockedOnGrid0(f32 *from, f32 *to, s32 mask, s32 flags, s32 *hit);
void Enemy_SendChangedMessage(Thing *t, s32 a);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
s32 get_first_room_owner(s32 room);
RelocRecord *Epp_LookUpRespawnPoint(u16 a, u16 b, u16 slot);
s16 S16_ClampAbs(s16 v, s16 limit);
void Dog_StartAction(Thing *t, s32 act, s32 step);
void Dog_StartDown(Thing *t);
s32 Grid_ShortenSegment(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void Dog_ChangeMotion(Thing *t, s32 motion, f32 start);
u8 Enemy_IsPlayerHidden(Thing *t, s8 player);

/* Returns its argument; it exists only so the compiler adds the vertical and depth positions in the original order.
   Written this way so it rebuilds the original exactly; the game plays the same. match: the identity wrapper keeps
   the compiler's operand order of the vertical and depth position adds. File 1 only.
   Games: File 1 only.
   Versions: Japanese. */
static inline f32 Identity_F32(f32 v) {
    return v;
}

/* Action 0: sets a new dog up and starts the action its set asks for: hidden or asleep (action 5), down (action 4,
   step 1) or up and about (action 1).
   File 1 only. */
void Dog_Setup(Thing *t) {
    Dog *dog = (Dog *)t;

    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1; /* drawn */
    t->shadow = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->shadowDef = D_0023AC98[0];
    t->hitShape = D_0023AC9C[0];
    t->postureQuat = *D_0023ACA0[0];
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 4;
    t->lookBone = 0x11;
    dog->unkCE8 = 0;
    dog->unkCFC = 0;
    Dog_StraightenUpperBody(t);
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8);
    if (t->unkC2B != 0) {
        t->act[0] = DOG_ACT_RUN_HIDDEN_ACTION;
        t->act[1] = t->unkC2B - 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0; /* not drawn */
    } else if (gEnemySets[t->set].dead & 3) {
        t->act[0] = DOG_ACT_RUN_DOWN_ACTION;
        t->act[1] = 1;
        t->act[2] = 5;
        t->act[3] = 0;
    } else {
        t->act[0] = DOG_ACT_RUN_MOVE_ACTION;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        Dog_StartStepTimers(t);
    }
    t->tellOthers = 1; /* (online) tell the other players' machines */
    Dog_StartSetupMotion(t);
}

/* Action 1, step 4: runs at its target, turning a little each frame. Picks its next action when the timer runs out,
   when the target is close, ahead and not hidden, or when it is more than 800 units away.
   File 1 only. */
void Dog_ChaseStep(Thing *t) {
    Thing *target = t->target;
    s32 frames;

    if (target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++; /* on to the next piece */
            Dog_ChangeMotion(t, 6, 0.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            break;
        case 1:
            frames = t->timer1 - 1;
            t->timer1 = frames;
            if ((s16)frames < 0) {
                Dog_ChooseNextAction(t);
            } else if (!(Enemy_IsPlayerHidden(t, target->kind) & 0xFF) && t->targetAngle < 0x2000
                    && t->targetAngle > -0x2000 &&
                       t->targetDist < 300.0f) {
                Dog_ChooseNextAction(t);
            } else if (!(t->targetDist <= 800.0f)) {
                Dog_ChooseNextAction(t);
            } else {
                t->rot[1] += S16_ClampAbs(t->targetAngle, 0x5B);
            }
            Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow].speed); /* move the animation on by one frame */
            break;
        }
        Dog_UpdateHeadTrack(t, 1);
    }
}

/* Action 3, step 5: falls over an edge in the target's direction, if there is one: rolls down along the floor with
   motion 0x24 until the floor ahead is level or a wall stops it, then comes to rest with motion 0x25 and goes to
   action 4.
   File 1 only. */
void Dog_TumbleOffLedgeStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (Dog_IsDropAheadTowardTarget(t) == 0) {
            Dog_StartDown(t);
            break;
        }
        if (t->motion == 0x23) {
            t->rot[1] += 0x4000;
        }
        Dog_ChangeMotion(t, 0x24, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        t->noFloor = 1; /* it is not put on the floor */
        Char_FindFloor(&t->actor, t->pos, 0xFF);
        t->pos[1] = t->floorY;
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1 &&
            (Dog_ClassifyFloorAhead(t) == 0 ||
             Dog_IsPathBlocked(t, 60.0f) != 0)) {
            t->act[2]++; /* on to the next piece */
            t->skipRootMotion = 1; /* its animation does not move it this frame */
            Dog_ChangeMotion(t, 0x25, 0.0f);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Dog_StartDown(t);
        }
        break;
    }
}

/* Action 5, step 4: rests, with motions 0x14 and 0x15 in turn, until its set may start. The machine that runs the room
   then has it get up with motion 0x12 and go to action 1.
   File 1 only. */
void Dog_AmbushRestStep(Thing *t) {
    f32 blend;
    s32 frames;

    t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2] = 2;
        t->visible = 1; /* drawn */
        Dog_ChangeMotion(t, 0x14, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->timer3 = random_number(1) & 3;
        t->act[3] = 0;
        break;
    case 1:
        t->act[2]++; /* on to the next piece */
        t->act[3] ^= 1;
        if (t->act[3] != 0) {
            blend = 0.0f;
            t->timer1 = 1;
        } else {
            blend = 30.0f;
            t->timer1 = random_number(1) & 3;
        }
        Dog_ChangeMotion(t, t->act[3] + 0x14, blend);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 2) {
            frames = t->timer1 - 1;
            t->timer1 = frames;
            if ((s16)frames <= 0) {
                t->act[2]--;
            }
        }
        if (gGame.playerNo == get_first_room_owner(t->room) && t->act[3] == 0
                && gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            Dog_ChangeMotion(t, 0x12, 0.0f);
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->unkC2B = 0;
            gEnemySets[t->set].hiddenStep = 0;
            Enemy_SendChangedMessage(t, 0x32);
            Dog_StartAction(t, 1, 0);
        }
        break;
    }
}

/* Action 5, step 5: stays hidden after it died, with its health back, until its set's timer has run out; then it comes
   back at the room's place for it, resting (action 5, step 3), or where it was, in action 1.
   File 1 only. */
void Dog_HiddenReturnStep(Thing *t) {
    Dog *dog = (Dog *)t;
    RelocRecord *record;
    s8 step;

    t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        t->color[3] = t->color[0] = t->color[1] = t->color[2] = 0xFF;
        t->hp = t->maxHp;
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        Enemy_StartReactionTimer(t);
        break;
    case 1:
        if (gEnemySetTimer[t->set] == 0xFF) {
            record = Epp_LookUpRespawnPoint(
                t->room, dog->unkB99, t->params[9]);
            if (record != NULL) {
                t->pos[0] = record->pos[0];
                t->pos[1] = record->pos[1];
                t->pos[2] = record->pos[2];
                t->rot[1] = record->yaw;
                Dog_StartAction(t, 5, 3);
            } else {
                Dog_StartAction(t, 1, 0);
            }
            if (t->act[0] == DOG_ACT_RUN_HIDDEN_ACTION) {
                step = t->act[1] + 1;
                t->unkC2B = step;
                gEnemySets[t->set].hiddenStep = step;
            } else {
                t->unkC2B = 0;
                gEnemySets[t->set].hiddenStep = 0;
            }
            Enemy_SendChangedMessage(t, 0x32);
        }
        break;
    }
}

/* Moves the dog by what its motion moves it this frame, turned and scaled as the dog is.
   File 1 only. */
void Dog_MoveByMotionStep(Thing *t) {
    Dog *dog = (Dog *)t;
    f32 rot[16];
    f32 scale[16];

    flmatInit(rot);
    if (t->act[0] == DOG_ACT_RUN_HURT_ACTION && t->act[1] == 5) {
        Mtx_SetAngles(0, t->rot[1], 0, (Mat44 *)rot);
    } else {
        Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)rot);
    }
    if (t->act[0] == DOG_ACT_RUN_HIDDEN_ACTION && t->act[1] == 3) {
        flmatMakeScale(scale, t->unkC40, 1.0f, t->unkC40);
        flmatMul33_2(rot, scale);
    } else if (!(t->moveFlags & 8)) {
        flmatMakeScale(scale, t->scale[0], 1.0f, t->scale[2]);
        flmatMul33_2(rot, scale);
    }
    t->moveFlags &= ~8;
    flvecApplyMat33(&dog->vel.x, t->rootMove, rot);
    dog->vel.x *= t->moveScale;
    dog->vel.y *= t->moveScale;
    dog->vel.z *= t->moveScale;
    t->pos[0] += dog->vel.x;
    t->pos[1] = Identity_F32(t->pos[1] + dog->vel.y);
    t->pos[2] = Identity_F32(t->pos[2] + dog->vel.z);
}

/* Tells whether a wall is within the given distance of the dog in the direction it moves.
   File 1 only. */
s32 Dog_IsPathBlocked(Thing *t, f32 length) {
    Dog *dog = (Dog *)t;
    Vec3 end;
    Vec3 dir;
    s32 hit;
    f32 len;

    if (length == 0.0f) {
        return 0;
    }
    if (t->act[0] == DOG_ACT_ATTACK && t->act[1] == 0 && t->act[2] == 5) {
        dir.x = dog->unkD0C[0];
        dir.y = 0.0f;
        dir.z = dog->unkD0C[2];
    } else if (t->act[0] == DOG_ACT_RUN_HURT_ACTION && t->act[1] == 5 && t->act[2] == 1) {
        dir.x = dog->vel.x;
        dir.y = 0.0f;
        dir.z = dog->vel.z;
    } else {
        dir = dog->vel;
    }
    len = flvecCalcLength(&dir.x);
    if (len <= 0.0f) {
        return 0;
    }
    Vec3_Scale(&dir.x, &dir.x, length / len);
    Vec3_Add(&end.x, &dir.x, t->pos);
    return Coll_IsBlockedOnGrid0(t->pos, &end.x, 0x20FFFF, 0, &hit) != 0;
}

/* Looks 120 units ahead for a wall. When there is one, returns for how many frames to turn and gives the turn per
   frame, away from the wall; returns 0 when the way is clear.
   File 1 only. */
s16 Dog_CountWallTurnFrames(Thing *t, s16 *turnStep) {
    Dog *dog = (Dog *)t;
    s16 steps = 0;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 step;
    Vec3 origin = {0};
    s16 diff;
    s16 wallAngle;
    s16 speed;
    f32 len;

    len = flvecCalcLength(&dog->vel.x);
    if (len <= 0.0f) {
        return 0;
    }
    Vec3_Scale(&step.x, &dog->vel.x, 120.0f / len);
    Vec3_Add(&end.x, &step.x, t->pos);
    if (Grid_ShortenSegment(
            t->pos, &end.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind) != 0) {
        wallAngle = Geom_HeadingTo(&normal.x, &origin.x);
        diff = Geom_HeadingTo(t->pos, &hit.x) - wallAngle;
        speed = gFrameStep * 0x50;
        if (diff < 0) {
            steps = (diff + 0x4000) / speed + 10;
            *turnStep = -speed;
        } else {
            steps = (0x4000 - diff) / speed + 10;
            *turnStep = speed;
        }
    }
    return steps;
}

/* Looks 150 units ahead for a wall. When there is one and the target is in front, starts a turn away from the wall
   (motion 0xA or 9) and returns 2; with the target behind it returns 1; 0 when the way is clear.
   File 1 only. */
s32 Dog_StartWallTurn(Thing *t, s16 *turnStep) {
    Dog *dog = (Dog *)t;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 step;
    Vec3 origin = {0};
    s16 wallAngle;
    s16 diff;
    s16 speed;
    f32 len;

    len = flvecCalcLength(&dog->vel.x);
    if (len <= 0.0f) {
        return 0;
    }
    Vec3_Scale(&step.x, &dog->vel.x, 150.0f / len);
    Vec3_Add(&end.x, &step.x, t->pos);
    if (Grid_ShortenSegment(
            t->pos, &end.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind) != 0) {
        if (t->targetAngle < 0x4000 && t->targetAngle > -0x4000) {
            wallAngle = Geom_HeadingTo(&normal.x, &origin.x);
            diff = Geom_HeadingTo(t->pos, &hit.x) - wallAngle;
            speed = gFrameStep * 0x139;
            if (diff < 0) {
                Dog_ChangeMotion(t, 0xA, 0.0f);
                t->timer3 = (diff + 0x4000) / speed + 10;
                *turnStep = -speed;
            } else {
                Dog_ChangeMotion(t, 9, 0.0f);
                t->timer3 = (0x4000 - diff) / speed + 10;
                *turnStep = speed;
            }
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            return 2;
        }
        return 1;
    }
    return 0;
}

s32 Enemy_PickTarget(Thing *t, s32 range);

/* Action 1, step 1: walks with motion 5 (half the wait and then the rest, each lengthened by the motion's unk8 when
   it was not already playing). It idles once the wait is over at frame 70, chases a target in range, turns away from a
   wall ahead (step 3), and halfway through the wait turns 180 frames left or right (step 4).
   File 1 only. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the motion length is added
   as a short.
   Games: File 1 only.
   Versions: Japanese. */
void Dog_MoveStep1(Thing *t) {
    s16 turn;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(t, 5, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        if (t->motion != 5) {
            t->timer2 = t->timer1 / 2;
            t->timer1 += (s16)t->motionTracks[0].unk8;
            t->timer2 += (s16)t->motionTracks[0].unk8;
        } else {
            t->timer2 = t->timer1 / 2;
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow].speed); /* move the animation on by one frame */
        if (--t->timer1 < 0 && t->motionTracks[0].frame == 70.0f) {
            Dog_PickIdleStep(t);
        } else if (Enemy_PickTarget(t, 0xFA)) {
            Dog_StartMoveStep3(t);
        } else {
            t->timer3 = Dog_CountWallTurnFrames(t, &turn);
            if (t->timer3 > 0) {
                t->act[2] = 3;
                t->turnStep = turn;
            } else if (t->timer1 == t->timer2) {
                t->act[2] = 4;
            t->timer3 = 180 / gFrameStep;
            if (t->timer2 & 1) {
                t->turnStep = gFrameStep * 80;
            } else {
                t->turnStep = gFrameStep * -80;
            }
            }
        }
        break;
    case 3:
    case 4:
        if (--t->timer3 < 0) {
            t->act[2] = 1;
        } else {
            t->rot[1] += t->turnStep;
        }
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow].speed); /* move the animation on by one frame */
        break;
    }
    if (t->act[2] == 3 || t->act[2] == 4) {
        if (t->turnStep > 0) {
            Dog_UpdateHeadTrack(t, 2);
        } else if (t->turnStep < 0) {
            Dog_UpdateHeadTrack(t, 3);
        } else {
            Dog_UpdateHeadTrack(t, 0);
        }
    } else {
        Dog_UpdateHeadTrack(t, 0);
    }
}


#define CONV(x) (u16)(s16)(s32)(0.5f + 65536.0f * (x) / 6.2831855f)
void flCalcTransSISub(FlBone *b, f32 *parent, f32 sx, f32 sy, f32 sz);

/* Clamps the head-track angles to about 34 degrees, steps the current angles toward them over the remaining
   frames, then turns neck bone 16 by half of them and head bone 17 by all of them on top of their posed rotations.
   File 1 only. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: 2 pi as a literal here, not
   kTwoPi, for the original's float registers.
   Games: File 1 only.
   Versions: Japanese. */
void Dog_StepHeadTrack(Thing *t, s16 *angles) {
    DogTrackView *v = (DogTrackView *)t;
    FlBone **bones;

    if (angles[1] >= 0x1800) {
        angles[1] = 0x17FF;
    }
    if (angles[1] < -0x17FF) {
        angles[1] = -0x17FF;
    }
    if (angles[0] >= 0x1800) {
        angles[0] = 0x17FF;
    }
    if (angles[0] < -0x17FF) {
        angles[0] = -0x17FF;
    }
    if (v->trackTimer == 0) {
        v->trackTimer = 1;
    }
    v->stepX = (angles[0] - v->curX) / v->trackTimer;
    v->stepY = (angles[1] - v->curY) / v->trackTimer;
    v->trackTimer--;
    v->curX += v->stepX;
    v->curY += v->stepY;
    angles[0] = v->curX;
    angles[1] = v->curY;
    angles[0] = 0;
    bones = (FlBone **)((Slot1468 *)t->model)->blockTable;
    Mtx_SetAngles(angles[0] / 2 + CONV(bones[16]->cur[1][0]), angles[1] / 2 + CONV(bones[16]->cur[1][1]),
                  CONV(bones[16]->cur[1][2]), (Mat44 *)bones[16]->local);
    flCalcTransSISub(bones[16], (f32 *)bones[5], bones[5]->cur[0][0], bones[5]->cur[0][1], bones[5]->cur[0][2]);
    Mtx_SetAngles(angles[0] + CONV(bones[17]->cur[1][0]), angles[1] + CONV(bones[17]->cur[1][1]),
                  CONV(bones[17]->cur[1][2]), (Mat44 *)bones[17]->local);
    flCalcTransSISub(bones[17], (f32 *)bones[16], bones[16]->cur[0][0], bones[16]->cur[0][1], bones[16]->cur[0][2]);
}
#undef CONV

f32 Coll_GetFloorHeight(f32 *pos, u8 *kind, s32 mask);

/* Pitches rot[0] to the floor's slope 60 units ahead while the dog moves. On a floor of kind 1 (here or ahead)
   it always measures the slope; otherwise only for a height difference over 5 and under 99, and it levels out
   for any other.
   File 1 only. */
void Dog_PitchToSlope(Thing *t) {
    Vec3 base;
    Vec3 pt;
    Vec3 flat;
    Vec3 ahead;
    Vec3 ofs = D_006DA9B0;
    u8 kind;
    u8 kindAhead;
    f32 here;
    f32 diff;
    f32 horiz;
    f32 hyp;
    f32 angle;

    if (t->noFloor == 1 && t->act[0] != DOG_ACT_ATTACK) {
        return;
    }
    if (flvecCalcLength(t->vel) <= 0.0f) {
        return;
    }
    here = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
    flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
    Vec3_Add(&ahead.x, &ofs.x, t->pos);
    ahead.y = Coll_GetFloorHeight(&ahead.x, &kindAhead, 0xFF);
    if (kind == 0xFF || kindAhead == 0xFF) {
        return;
    }
    if (ahead.y > here) {
        diff = ahead.y - here;
    } else {
        diff = here - ahead.y;
    }
    if (kind == 1 || kindAhead == 1) {
        pt.y = ahead.y;
        pt.x = ahead.x;
        pt.z = ahead.z;
        base.x = t->pos[0];
        base.y = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        base.z = t->pos[2];
    } else if (diff > 5.0f && diff < 99.0f) {
        pt = ahead;
        base = *(Vec3 *)t->pos;
    } else {
        t->rot[0] = 0;
        return;
    }
    flat.x = pt.x;
    flat.y = base.y;
    flat.z = pt.z;
    horiz = flvecCalcDistance(&base.x, &flat.x);
    hyp = flvecCalcDistance(&base.x, &pt.x);
    if (hyp == 0.0f) {
        hyp = kTinyX;
    }
    angle = flArcCos(horiz / hyp);
    if (base.y <= pt.y) {
        t->rot[0] = -(s16)(u16)(s16)(s32)(0.5f + 65536.0f * angle / kTwoPi);
    } else {
        t->rot[0] = (s16)(s32)(0.5f + 65536.0f * angle / kTwoPi);
    }
}
