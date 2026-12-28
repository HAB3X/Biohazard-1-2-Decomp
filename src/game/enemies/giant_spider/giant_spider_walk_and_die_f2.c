/* FILE 2 ONLY | game > enemies > giant spider > giant_spider_walk_and_die_f2.c */
/* Giant spider (type 7), File 2: walking about, chasing, flinching and dying.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "vu0.h"
#include "gamma_hunter_f1.h"
#include "giant_spider.h"
#include "hit_shapes_decls.h"
#include "game_enemies_giant_spider_decls.h"
#include "game_enemies_giant_spider_file_types.h"
#include "enums/act_giant_spider.h"

/* The spider's own fields, which thing.h does not have yet or has in another place for File 2. */
typedef struct {
    u8 thing[0xC0];
    f32 vel[3];              /* 0xC0: how far it moved this frame */
    u8 padCC[0x16C - 0xCC];
    u8 unk16C;               /* 0x16C */
    u8 pad16D[0xBD4 - 0x16D];
    f32 stopRange;           /* 0xBD4: the distance at which it stops chasing (File 1's unkBBC) */
    u8 padBD8[0xC60 - 0xBD8];
    f32 route[3];            /* 0xC60: the route point it heads for: enemy.h's goalPos */
    u8 padC6C[0xD30 - 0xC6C];
    f32 tilt[4];             /* 0xD30: the quaternion that turns it to the surface it holds on to */
} WalkGiantSpider;


extern u8 gFrameStep; /* frames per game frame */
extern WalkSpeedRow gEnemySpeeds[];

void GiantSpider_ChooseAction(Thing *t);
void GiantSpider_StartRandomIdle(Thing *t);
s32 get_first_room_owner(s32 room);
void Enemy_UpdateChaseGoal(Thing *t, s32 restart);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
s16 S16_ClampAbs(s16 v, s16 limit);
void GiantSpider_StartAction(Thing *t, s32 act, s32 step);
void GiantSpider_PlayMotion(Thing *t, s32 motion, f32 start);
s32 Enemy_PickTarget(Thing *t, s32 range);

/* Returns v unchanged; it does nothing in the game.
   Called by GiantSpider_ApplyMotionMovement. Code note: it keeps the original's order of steps so it rebuilds exactly.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline f32 Identity_F32(f32 v) {
    return v;
}

/* Action 1, step 1: the spider walks about until its wait is over (then it picks a new step) or, rested after its last
   attack, it sees someone with an interest of at least 250. In a room with route points it follows its route (its route
   group in unkB9D; a fresh route when it has just come from another step), turning toward the next point at most 0x16C
   a frame (about 2 degrees), and steers off edges first. Without route points it walks on, steering off edges; on the
   floor, once its first 10 60ths of a second (5 frames) have passed, it turns on the spot (step 2) when unk16C (a byte
   not named yet) is set.
   Runs every frame of the step; you see the spider crawl about.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_WalkAboutStep(Thing *t) {
    s16 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantSpider_PlayMotion(t, 1, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        /* A route: head for its route goal (0 a fresh route, 1 carry on). No route: 5 frames before it may turn. */
        if (gNavNodeCount > 0) {
            if (t->prevAct[0] != 1 || t->prevAct[1] != 1) {
                Enemy_UpdateRouteGoal(t, 0, t->unkB9D);
            } else {
                Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
            }
        } else {
            *(s16 *)t->unkC = 10 / gFrameStep;
        }
        break;
    case 1:
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left < 0) {
            GiantSpider_StartRandomIdle(t);
        } else if (t->timer3 == 0 && Enemy_PickTarget(t, 250) != 0) {
            GiantSpider_ChooseAction(t);
        /* On a route: steer off edges, else turn toward the next route point, at most 0x16C a frame. */
        } else if (gNavNodeCount > 0) {
            if ((s8)GiantSpider_SteerOffSurface(t) == 0) {
                Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
                t->rot[1] += S16_ClampAbs((s16)Geom_HeadingTo(t->pos, ((WalkGiantSpider *)t)->route) - t->rot[1],
                                          0x16C);
            }
        } else if (t->posture == 0 && --*(s16 *)t->unkC < 0 && ((WalkGiantSpider *)t)->unk16C != 0) {
            GiantSpider_StartAction(t, 1, 2);
        } else {
            GiantSpider_SteerOffSurface(t);
        }
        /* the animation at its row's walking speed */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
        break;
    }
}

/* Action 1, step 4: the spider chases its target until its wait is over or it is within its stop range (stopRange, the
   distance set when it chose to chase); then it picks its next action. It steers off edges first; otherwise it turns at
   most 0x16C a frame (about 2 degrees) toward the next route point, in a room with route points (a fresh chase route,
   0, when it has just come from another step; carrying on, 1), or straight toward the target.
   Runs every frame of the step; you see the spider come after you.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_ChaseStep(Thing *t) {
    s16 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantSpider_PlayMotion(t, 1, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        if (gNavNodeCount > 0) {
            if (t->prevAct[0] != 1 || t->prevAct[1] != 4) {
                Enemy_UpdateChaseGoal(t, 0);
            } else {
                Enemy_UpdateChaseGoal(t, 1);
            }
        }
        break;
    case 1:
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left < 0) {
            GiantSpider_ChooseAction(t);
        } else if (t->targetDist < ((WalkGiantSpider *)t)->stopRange) {
            GiantSpider_ChooseAction(t);
        } else if ((s8)GiantSpider_SteerOffSurface(t) == 0) {
            if (gNavNodeCount > 0) {
                t->rot[1] += S16_ClampAbs((s16)Geom_HeadingTo(t->pos, ((WalkGiantSpider *)t)->route) - t->rot[1],
                                          0x16C);
                Enemy_UpdateChaseGoal(t, 1);
            } else {
                t->rot[1] += S16_ClampAbs(t->targetAngle, 0x16C);
            }
        }
        /* the animation at its row's walking speed */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
        break;
    }
}

/* Action 3, step 0: flinches from a hit (its flinch motion, 0xD). Then without health it goes down; with it, it attacks
   (action 2, step 1) one time in 3 when it stands on the floor, the target is ahead, and our machine runs its room, or
   picks its next action.
   Action 3, step 0. Runs every frame of the step; you see the spider flinch when you hit it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_Flinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantSpider_PlayMotion(t, 0xD, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp <= 0) {
                GiantSpider_StartDownAfterHit(t);
            } else if (gGame.playerNo == get_first_room_owner(t->room)
                       && t->posture == 0 && t->targetAngle < 0x2000 && t->targetAngle > -0x2000
                       && random_number(1) % 3 == 0) {
                GiantSpider_StartAction(t, 2, 1);
            } else {
                GiantSpider_ChooseAction(t);
            }
        }
        break;
    }
}

/* Action 4, step 2: the spider dies: health 0, nothing can hit it and nobody aims at it (enemy flags 0x301: players'
   aim 1, partners 0x200, and 0x100, not known yet; File 1 sets 0x201). It plays its death fall (0x13), then lies dead
   (0x15); its set is marked dead.
   Piece 5 starts its lying-dead motion straight away, for a spider set up already dead.
   Runs every frame of the step; you see the spider die.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_DieStep(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x301;
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->hp = 0; /* no health left */
        GiantSpider_PlayMotion(t, 0x13, 0.0f);
        gEnemySets[t->set].dead = 1;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            GiantSpider_PlayMotion(t, 0x15, 0.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 5:
        t->act[2] = 2;
        GiantSpider_PlayMotion(t, 0x15, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    }
}

/* Action 4, step 5: the spider dies on its back: health 0, nothing can hit it and nobody aims at it (enemy flags 0x301,
   as in step 2). It plays its death fall (0x12), then lies dead (0x14); its set is marked dead.
   Piece 5 starts its lying-dead motion straight away, for a spider set up already dead.
   Runs every frame of the step; you see the spider die on its back.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_DieOtherSideStep(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x301;
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->hp = 0; /* no health left */
        GiantSpider_PlayMotion(t, 0x12, 0.0f);
        gEnemySets[t->set].dead = 1;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            GiantSpider_PlayMotion(t, 0x14, 0.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 5:
        t->act[2] = 2;
        GiantSpider_PlayMotion(t, 0x14, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    }
}

/* Moves the giant spider by the movement its animation gives this frame (root motion), turned to its heading and tilted
   to the wall or ceiling it holds on to, scaled by its width and depth unless move flag 8 is on this frame (cleared
   here), and by its move scale (a speed factor). While it climbs round onto another surface (action 1, step 7) it uses
   its turn as it is (its matrix).
   Called every frame from File 2's spider update (GiantSpider_UpdateF2); you see it move as its
   legs do.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_ApplyMotionMovement(Thing *t) {
    WalkGiantSpider *spider = (WalkGiantSpider *)t;
    f32 rot[16];
    f32 quat[16];
    f32 scale[16];

    /* Its turn: by its heading on the floor; as it is while it climbs round; by its heading and its surface on a wall
       or ceiling. */
    if (t->posture == 0) {
        flmatInit(rot);
        Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], rot);
    } else if (t->act[0] == GIANT_SPIDER_ACT_MOVE && t->act[1] == 7) {
        flmatCopy(rot, t->mtx);
    } else if (t->posture == 1) {
        flmatInit(rot);
        Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], rot);
        flQuatCnv(spider->tilt, quat);
        flmatMul33_2(rot, quat);
    } else if (t->posture == 2) {
        flmatInit(rot);
        Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], rot);
        flQuatCnv(spider->tilt, quat);
        flmatMul33_2(rot, quat);
    }
    /* Scaled by its size unless move flag 8 is on this frame. */
    if (!(t->moveFlags & 8)) {
        flmatMakeScale(scale, t->scale[0], 1.0f, t->scale[2]);
        flmatMul33_2(rot, scale);
    }
    t->moveFlags &= ~8;
    /* The animation's move, turned, times its move scale, added to its place. */
    flvecApplyMat33(spider->vel, t->rootMove, rot);
    spider->vel[0] *= t->moveScale;
    spider->vel[1] *= t->moveScale;
    spider->vel[2] *= t->moveScale;
    t->pos[0] += spider->vel[0];
    t->pos[1] = Identity_F32(t->pos[1] + spider->vel[1]);
    t->pos[2] = Identity_F32(t->pos[2] + spider->vel[2]);
}
