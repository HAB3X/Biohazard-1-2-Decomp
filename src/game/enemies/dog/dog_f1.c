/* FILE 1 ONLY | game > enemies > dog > dog_f1.c */
/* Cerberus, the zombie dog (enemy type 2), File 1: its set-up (action 0), chasing, tumbling off a ledge, resting in
   ambush and coming back after dying; moving it by its animation; looking ahead for walls; roaming; aiming its head;
   tilting it to the slope of the floor.

   The action and step lists are in dog.c's file top.

   Games: File 1 only.
   Versions: Japanese. */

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

/* Gives back the number it is given. It changes nothing in the game.

   Why it is here: Dog_MoveByMotionStep passes its up-and-down and its forward move through it, so the rebuilt game
   adds them in the same order as the original and matches it byte for byte. The game plays the same.
   Called by Dog_MoveByMotionStep every frame the dog moves.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
static inline f32 Identity_F32(f32 v) {
    return v;
}

/* Action 0: sets up a dog that has just been placed in the room, then starts it.

   When the game runs it: once, on the dog's first frame. In: t, the dog. Out: nothing.

   It gets its shadow, hit shape and pose, players' and partners' aim skips it for now, and its head looks straight.
   Then:
   - a dog that was hidden (a hidden step is kept for it) goes back to that hidden step (action 5), unseen;
   - a dog whose set is marked down lies there (action 4, step 1, piece 5);
   - any other starts idling (action 1, step 0) with full health if it had none. The other players are told, and its
     first animation starts.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Action 1, step 4: the dog chases its target (animation 6), turning to it by up to 91 (0x5B) 65536ths of a turn a
   frame (about half a degree), its head looking at it.

   It chooses again when its timer runs out; when the target is not hidden, within an eighth of a turn ahead and nearer
   than 300 game units; or when the target is more than 800 game units away. Without a target it does nothing.
   Runs every frame of the step; you see the dog run after you. Distances are game units; angles 0x10000 to a full turn.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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
            /* move the animation on by one frame */
            Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
            break;
        }
        Dog_UpdateHeadTrack(t, 1);
    }
}

/* Action 3, step 5: a dog knocked over on a slope tumbles down it.

   What the player sees: the dog rolls down the slope until the floor levels out or a wall stops it, then lies down.
   In: t, the dog. Out: nothing.

   Pieces:
     0  no drop toward the target (Dog_IsDropAheadTowardTarget): go down at once. Else start the roll (animation 0x24);
        a dog that landed with animation 0x23 (landing from a knock) turns a quarter first
     1  the roll keeps it on the floor. When the roll animation reaches its end and the floor ahead is level or a wall
        is within 60 game units, start coming to rest (animation 0x25), held in place
     2  when that ends, go down (Dog_StartDown)
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1 &&
            (Dog_ClassifyFloorAhead(t) == 0 ||
             Dog_IsPathBlocked(t, 60.0f) != 0)) {
            t->act[2]++; /* on to the next piece */
            t->skipRootMotion = 1; /* its animation does not move it this frame */
            Dog_ChangeMotion(t, 0x25, 0.0f);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Dog_StartDown(t);
        }
        break;
    }
}

/* Action 5, step 4: the dog lies in wait until its set is let loose.

   What the player sees: a dog resting on the ground, shifting now and then, that gets up and joins the fight. In: t,
   the dog. Out: nothing.

   Pieces:
     0  show it, start the rest animation 0x14 and go to piece 2
     1  swap between animations 0x14 (resting) and 0x15 (shifting; the step keeps which): 0x15 from its first frame
        for one round, 0x14 from its frame 30 for 0 to 3 rounds
     2  count the rounds; when they are done, back to piece 1. On the machine that runs the room, once the dog is in
        animation 0x14 and its set is released, it starts getting up (animation 0x12)
     3  when that ends: no longer hidden (hidden step 0), the other players are told (message 50), and it idles
        (action 1, step 0)
   Each frame walls do not stop it, nothing can hit it, it is not put on the floor and its animation does not move it.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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
        Dog_ChangeMotion(t, t->act[3] + 0x14, blend); /* "blend" here is the frame the animation starts from */
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->unkC2B = 0;
            gEnemySets[t->set].hiddenStep = 0;
            Enemy_SendChangedMessage(t, 0x32);
            Dog_StartAction(t, 1, 0);
        }
        break;
    }
}

/* Action 5, step 5: a dog that died waits, unseen, to come back.

   Pieces:
     0  hide it; give it full health and full colour, clear its knock-down count and its set's "down" mark, and start
        its reaction wait
     1  when its set's wait timer has stopped (it reads 255, "off"): look up the room's place for it to come back
        (Epp_LookUpRespawnPoint, by the room, one of the dog's values whose use is not known yet, and its tenth set-up
        value; File 2 passes the room's version in that place). With one, it moves there and drops in (action 5, step
        3); without one, it idles where it is (action 1, step 0). Its hidden step is kept for the set and the other
        players are told (message 50)
   Each frame walls do not stop it, nothing can hit it, it is not put on the floor and its animation does not move it.
   Runs every frame of the step; you see nothing until the dog comes back.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Moves the dog by the distance its animation moves it this frame, turned the way the dog faces and stretched by its
   size. The move is kept as the dog's speed, so wall tests can use it.

   A dog tumbling off a ledge (action 3, step 5) is turned by its heading only; a dog dropping in (action 5, step 3) is
   stretched by its drop-in reach; one move mark (mark 8, "unscaled") skips the stretching for one frame.
   Runs every frame from Dog_Update; you see the dog move as its legs do.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Answers 1 when a wall is within the given distance in the direction the dog moves, else 0 (also for no distance or
   no movement). While tumbling it looks only along the floor; during the leap's flight (attack step 0, piece 5) it
   looks along the leap's own direction.
   Called by the leap, the tumble and the bite to stop at walls; you see the dog stop short of a wall instead of going
   through it. Distances are game units.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Looks 120 game units ahead for a wall. With a wall, it answers how many frames the dog should turn to move along it,
   and gives the turn per frame: 80 (0x50) 65536ths of a turn times the frame step, about 0.9 degrees a frame at the
   normal 30 frames a second, away from the wall. With no wall, or no movement, it answers 0.
   Called while the dog roams; you see it turn away from walls. Distances are game units; angles 0x10000 to a full turn.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Looks 150 game units ahead for a wall. With a wall and the target ahead (within a quarter turn), the dog starts to
   turn along the wall: animation 0xA or 9 for the side, a turn of 313 (0x139) 65536ths of a turn times the frame step
   each frame (about 3.4 degrees a frame at the normal 30 frames a second), its turn timer set to the frames that takes
   plus 10, and it answers 2. With a wall and the target behind it answers 1; with no wall, 0.
   Called while the dog rushes; you see it turn along walls. Distances are game units.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Action 1, step 1: the dog roams about.

   What the player sees: the dog walks around (animation 5), turning away from walls and now and then turning aside,
   until it spots someone or gets bored. In: t, the dog. Out: nothing.

   Pieces:
     0  start walking. Its second timer is the halfway point of its walk time; when the walk was not already playing,
        both get the animation's start-up length added
     1  walk. In order: walk time used up and the walk at frame 70, pick a calm step again; once its interest in
        someone reaches 250 (of 8191; Enemy_PickTarget's interest limit, not a distance), react to them; a wall ahead,
        turn along it (piece 3); at the halfway point, turn aside for 3 seconds (piece 4: left or right, picked by
        whether the halfway time is odd or even, 80 65536ths of a turn times the frame step a frame, about 0.9 degrees)
     3, 4  turn until the turn timer runs out, then walk on (piece 1)
   Its head looks the way it turns, else straight ahead.
   Runs every frame of the step; you see the dog wander and turn away from walls.

   Code note: the animation's start-up length is added as a small whole number, as the original did, so the rebuilt
   game matches byte for byte; the game plays the same.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_RoamStep(Thing *t) {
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
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
        if (--t->timer1 < 0 && t->motionTracks[0].frame == 70.0f) {
            Dog_PickIdleStep(t);
        } else if (Enemy_PickTarget(t, 0xFA)) {
            Dog_StartReactToTarget(t);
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
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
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

/* Turns the dog's neck and head a step toward the angles asked for.

   The angles are kept within about 34 degrees (0x17FF, 6143 65536ths of a turn) each way. The current angles move
   toward them, spread over the frames left on its head-turn timer. The up-and-down angle is then dropped, so only the
   sideways turn is used. The neck (bone 16 of its skeleton) turns by half the angle and the head (bone 17) by all of
   it, on top of the pose the animation gives them. In: t, the dog; angles, the up-and-down and sideways angles
   wanted. Out: nothing (angles is changed).

   Code note: 2 pi (the number that turns a part of a turn into the angle unit the maths uses) is written out here,
   not taken from kTwoPi, as the original did, so the rebuilt game matches byte for byte. The game plays the same.
   Runs every frame from Dog_UpdateHeadTrack; you see the dog's head turn. Angles: 0x10000 is a full turn.
   Name: worked out from what it does.

   How the games differ: File 2 has its own copy in dog_motion_and_actions.c.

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

/* Tilts the dog nose up or down to match the slope of the floor 60 game units ahead, while it moves.
On a sloped floor (floor kind 1, here or ahead) it always follows the slope. On other floors it follows a height
   difference over 5 and under 99, and stands level for any other. A dog in the air (not put on the floor) is left
   alone, except
   while attacking. Nothing changes when it does not move or there is no floor.
   Runs every frame from Dog_Update; you see the dog tilt on slopes. Distances are game units.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_PitchToSlope(Thing *t) {
    Vec3 base;
    Vec3 pt;
    Vec3 flat;
    Vec3 ahead;
    Vec3 ofs = gDogSlopeProbe;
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
