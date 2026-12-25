/* FILE 1 ONLY | game > enemies > giant spider > giant_spider_f1.c */
/* Giant spider (type 7), File 1: GiantSpider_Move (action 1; it calls the step from D_006FD0E0), GiantSpider_Hurt
   (action 3;
   jtbl_006FD120) and GiantSpider_Down (action 4; jtbl_006FD130) and the steps that go with them. The steps of all
   actions are listed in giant_spider.c.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "options.h"
#include "vu0.h"
#include "enemy_ai.h"
#include "giant_spider.h"
#include "giant_spider_f1_decls.h"
#include "game_enemies_giant_spider_decls.h"
#include "enums/act_giant_spider.h"
#include "enums/scenario.h"

/* The spider's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xAC];
    f32 fallSpeed;           /* 0xAC */
    u8 padB0[0xC0 - 0xB0];
    f32 vel[3];              /* 0xC0: how far it moved this frame */
    u8 padCC[0xD8 - 0xCC];
    f32 move[3];             /* 0xD8: how far to move it this frame, as it is turned */
    f32 push[3];             /* 0xE4: the same, in the room's directions */
    u8 padF0[0x16C - 0xF0];
    u8 unk16C;               /* 0x16C */
    u8 pad16D[0xD00 - 0x16D];
    f32 normal[3];           /* 0xD00: the wall's normal */
    u8 padD0C[0xD18 - 0xD0C];
    f32 tilt[4];             /* 0xD18: the quaternion that turns it to the surface it holds on to */
} GiantSpider;


s32 GiantSpider_IsBlockedByUnclimbableWall(Thing *t);

/* Action 1, moving about: updates how interested the spider is in each player (sight range, view, the near range in
   unkBD0 where it senses players outside its view, and 3, passed on, not known yet), keeps its choice of target up to
   date in steps 3 to 6 (standing, chasing, turning to the target, dropping: the steps where it already has someone in
   mind), and runs the step it is in from D_006FD0E0 (its list of moving steps; the list is at the top of
   giant_spider.c).
   Runs every frame while the spider moves about; you see it idle, crawl, chase and turn.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_Move(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 3);
    if (t->act[1] >= 3 && t->act[1] < 7) {
        Enemy_PickTarget(t, 250);
    }
    D_006FD0E0[t->act[1]](t);
}

/* Action 1, step 1: the spider walks about, steering clear of edges, until its wait is over (then it picks a new step)
   or, rested after its last attack, it sees a target. On the floor, once its first 10 60ths of a second (5 frames) have
   passed, it turns on the spot (step 2) when unk16C (a byte of the spider not named yet) is set; on the ceiling a wall
   it cannot climb ahead makes it drop to the floor (step 6, GiantSpider_IsBlockedByUnclimbableWall).
   Runs every frame of the step; you see the spider crawl about.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_WalkAboutStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantSpider_PlayMotion(t, 1, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        /* Its first 10 60ths of a second (5 frames) it does not turn. */
        *(s16 *)t->unkC = 10 / gFrameStep;
        break;
    case 1:
        /* Time up: a new step. A target: act. Otherwise turn, drop, or steer off edges. */
        if (--t->timer1 < 0) {
            GiantSpider_StartRandomIdle(t);
        } else if (t->timer3 == 0 && Enemy_PickTarget(t, 250) != 0) {
            GiantSpider_ChooseAction(t);
        } else if (t->posture == 0 && --*(s16 *)t->unkC < 0 && ((GiantSpider *)t)->unk16C != 0) {
            GiantSpider_StartAction(t, 1, 2);
        } else if (GiantSpider_IsBlockedByUnclimbableWall(t) != 0) {
            GiantSpider_StartAction(t, 1, 6);
        } else {
            GiantSpider_SteerOffSurface(t);
        }
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][0]); /* the animation at its row's walking speed */
        break;
    }
}

/* Action 3, being hurt: marks its enemy set as hurt this frame and runs the hurt step it is in, from jtbl_006FD120 (0
   Flinch, 1 JumpOffSurfaceStep, 2 Drop).
   The mark is bit 0x10 of the set's dead byte: the game clears it before every enemy's update, and the computer
   partners' fighting plans read it to see the enemy reeling.
   Runs every frame while the spider is hurt; you see it flinch or fall off its wall.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_Hurt(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    jtbl_006FD120[t->act[1]](t);
}

/* Action 3, step 0: flinches from a hit (its flinch motion, 0xD). Then without health it goes down; with it, it attacks
   (action 2, step 1) one time in 3 when it stands on the floor, the target is ahead, and our machine runs its room, or
   picks its next action.
   Action 3, step 0. Runs every frame of the step; you see the spider flinch when you hit it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_Flinch(Thing *t) {
    s16 turn;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantSpider_PlayMotion(t, 0xD, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                GiantSpider_StartDownAfterHit(t);
                break;
            }
            if (gGame.playerNo == get_first_room_owner(t->room)) {
                if (t->posture == 0) {
                    turn = t->targetAngle;
                    if (turn < 0x2000 && turn > -0x2000 && random_number(1) % 3 == 0) {
                        GiantSpider_StartAction(t, 2, 1);
                        break;
                    }
                }
            }
            GiantSpider_ChooseAction(t);
        }
        break;
    }
}

/* Action 4, being down: lets go of what it held on to (posture 0, on the floor, on the first piece) and runs the step
   it is in, from jtbl_006FD130 (0 fall over, 1 get up, 2 die, 3 stagger, 4 get up from its back, 5 die on its back).
   Runs every frame while the spider is down or dead; you see it lie, get up or die.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_Down(Thing *t) {
    if (t->act[2] == 0) {
        t->posture = 0;
    }
    jtbl_006FD130[t->act[1]](t);
}

/* Action 4, step 0: goes down with its fall-over motion (0xF), then lies there (step 1) or is dead (step 2).
   Action 4, step 0. Runs every frame of the step; you see the spider fall over.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_FallDownStep(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantSpider_PlayMotion(t, 0xF, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp > 0) {
                GiantSpider_StartAction(t, 4, 1);
            } else {
                GiantSpider_StartAction(t, 4, 2);
            }
        }
        break;
    }
}

/* Action 4, step 1: the spider gets up (motion 0x11), with its health full again if it had none, then picks its next
   action. Its set's restart timer is turned off (0xFF), its knock-down count reset and its set no longer marked down or
   dead. (If it still had no health after that it would fall over again, action 4, step 0; the refill above makes that
   never happen.)
   Runs every frame of the step; you see the spider get back up.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_GetUpStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantSpider_PlayMotion(t, 0x11, 0.0f);
        gEnemySetTimer[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                GiantSpider_StartAction(t, 4, 0);
            } else {
                GiantSpider_ChooseAction(t);
            }
        }
        break;
    }
}

/* Action 4, step 2: the spider dies: health 0, nothing can hit it and nobody aims at it. It plays its death fall
   (0x13), then lies dead (0x15). Its set's reaction timer starts (Enemy_StartReactionTimer) and its set is marked dead.
   Piece 5 starts its lying-dead motion straight away, for a spider set up already dead.
   Runs every frame of the step; you see the spider die.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_DieStep(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->hp = 0; /* no health left */
        GiantSpider_PlayMotion(t, 0x13, 0.0f);
        Enemy_StartReactionTimer(t);
        gEnemySets[t->set].dead = 1;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            GiantSpider_PlayMotion(t, 0x15, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    case 5:
        t->act[2] = 2;
        GiantSpider_PlayMotion(t, 0x15, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    }
}

/* Action 4, step 4: the spider, on its back, turns over and gets up (motion 0x10), with its health full again if it had
   none, then picks its next action. Its set's restart timer is turned off (0xFF), its knock-down count reset and its
   set no longer marked down or dead.
   Runs every frame of the step; you see the spider turn over and get up.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_GetUpOtherSideStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantSpider_PlayMotion(t, 0x10, 0.0f);
        gEnemySetTimer[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                GiantSpider_StartAction(t, 4, 0);
            } else {
                GiantSpider_ChooseAction(t);
            }
        }
        break;
    }
}

/* Action 4, step 5: the spider dies on its back: health 0, nothing can hit it and nobody aims at it. It plays its death
   fall (0x12), then lies dead (0x14). Its set's reaction timer starts and its set is marked dead.
   Piece 5 starts its lying-dead motion straight away, for a spider set up already dead.
   Runs every frame of the step; you see the spider die on its back.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_DieOtherSideStep(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->hp = 0; /* no health left */
        GiantSpider_PlayMotion(t, 0x12, 0.0f);
        Enemy_StartReactionTimer(t);
        gEnemySets[t->set].dead = 1;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            GiantSpider_PlayMotion(t, 0x14, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    case 5:
        t->act[2] = 2;
        GiantSpider_PlayMotion(t, 0x14, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    }
}

/* Keeps the spider on its wall: looks 100 game units into the wall (against the wall's facing, its normal) and, when a
   climbable surface is there (surface kind bits 1 and 0x100000), moves it onto the point hit, one unit off, and makes
   that its last place too.
   Called by GiantSpider_TurnOntoSurface and GiantSpider_FollowSurfaceEdge when the spider settles on a wall.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_SnapToWall(Thing *t) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    GiantSpider *spider = (GiantSpider *)t;

    to[0] = t->pos[0] - 100.0f * spider->normal[0];
    to[1] = t->pos[1] - spider->normal[1]; /* @bug: not scaled by 100 as x and z are */
    to[2] = t->pos[2] - 100.0f * spider->normal[2];
    if (Grid_ShortenSegment(
            t->pos, to, hit, normal, -1, 0, &kind) != 0 && (kind & 1) && (kind & 0x100000)) {
        Vec3_Add(t->pos, hit, spider->normal);
        *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    }
}

/* In scenario 0x29 (Decisions, Decisions) only: tells whether a spider on the ceiling, not heading for a route goal
   (hasGoal 0), meets a surface it cannot climb within 130 game units ahead (a solid surface, kind bit 1, without the
   climbable bit 0x100000). Out: 1 when it does, so the spider drops to the floor.
   Called every frame while the spider walks about or chases (GiantSpider_WalkAboutStep, GiantSpider_ChaseStep).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 GiantSpider_IsBlockedByUnclimbableWall(Thing *t) {
    f32 normal[4];
    f32 end[4];
    f32 dir[4];
    f32 hit[3];
    s32 kind;
    GiantSpider *spider = (GiantSpider *)t;
    f32 len;

    if (gOptions.scenario != SCENARIO_DECISIONS_DECISIONS) {
        return 0;
    }
    if (t->hasGoal != 0) {
        return 0;
    }
    if (t->posture != 2) {
        return 0;
    }
    len = flvecCalcLength(spider->vel);
    if (len <= 0.0f) {
        return 0;
    }
    Vec3_Scale(dir, spider->vel, 130.0f / len);
    Vec3_Add(end, dir, t->pos);
    if (Grid_ShortenSegment(
            t->pos, end, hit, normal, -1, 0, &kind) != 0) {
        if (kind & 1) {
            if (!(kind & 0x100000)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Starts the motion a spider should show when it is set up as you enter the room: lying dead (0x15) in action 4, step
   2; lying on its back (0x14) in the rest of action 4; otherwise its idle (0).
   Called by the spider's set-up (GiantSpider_Init, still in assembly); you see it already standing or lying.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_SetRestingMotion(Thing *t) {
    if (t->act[0] == GIANT_SPIDER_ACT_DOWN) {
        if (t->act[1] == 2) {
            Enemy_StartMotion(t, 0x15, 0.0f, 0.0f);
        } else {
            Enemy_StartMotion(t, 0x14, 0.0f, 0.0f);
        }
    } else {
        Enemy_StartMotion(t, 0, 0.0f, 0.0f);
    }
    Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
}

/* Starts a jump or fall: keeps its start speed v (game units a frame, minus is down) and its pull down, gravity:
   gFrameStep, so 2 game units a frame faster each frame in play (unkD0). Its timer becomes the number of frames it
   takes to come down the height h: (v + the square root of (v squared + 2 x gravity x h)) / gravity, the usual sum for
   a fall, at least 1.
   Called when the spider starts to fall (GiantSpider_DropToFloor, GiantSpider_JumpOffSurfaceStep, GiantSpider_Drop).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_SetFallTimer(Thing *t, f32 h, f32 v) {
    f32 g;

    g = (f32)(u32)gFrameStep;
    ((GiantSpider *)t)->fallSpeed = v;
    t->unkD0 = g;
    t->timer1 = (v + Math_SafeSqrt(v * v + 2.0f * g * h)) / g;
    if (t->timer1 == 0) {
        t->timer1 = 1;
    }
}

/* Tilts the spider to the slope of the floor under it, while it stands on the floor and is held by it (or attacks). It
   reads the floor height 60 game units in front of it and 60 behind (D_006FD1F0, D_006FD200, turned to its heading). It
   stays level when either reading misses the floor (kind 0xFF), or when the front reading is less than 5 or more than
   99 game units from its own height and neither floor is a slope (floor kind 1).
   Runs every frame from the spider's update; you see it lie along a slope.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Spider_TiltToFloor(Thing *t) {
    u8 kindA;
    u8 kindB;
    Vec3 ptB;
    Vec3 ptA;
    Vec3 flat;
    Vec3 probeB;
    Vec3 probeA;
    Vec3 offA = D_006FD1F0;
    Vec3 offB = D_006FD200;

    /* On the floor, held by it (or attacking): read the floor in front and behind. */
    if ((t->noFloor != 1 || t->act[0] == GIANT_SPIDER_ACT_ATTACK) && t->posture == 0) {
        flvecRotY(&offA.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        Vec3_Add(&probeA.x, &offA.x, t->pos);
        probeA.y = Coll_GetFloorHeight(&probeA.x, &kindA, 0xFF);
        flvecRotY(&offB.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        Vec3_Add(&probeB.x, &offB.x, t->pos);
        probeB.y = Coll_GetFloorHeight(&probeB.x, &kindB, 0xFF);
        /* A reading missed the floor: leave its tilt. */
        if (kindA == 0xFF || kindB == 0xFF) {
            return;
        }
        {
            f32 diff = flAbs(probeA.y - t->pos[1]);

            /* A slope (floor kind 1), or a step of 5 to 99 game units: tilt to it; else level. */
            if (kindA == 1 || kindB == 1) {
                ptA = probeA;
                ptB = probeB;
            } else if (diff > 5.0f && diff < 99.0f) {
                ptA = probeA;
                ptB = probeB;
            } else {
                t->rot[0] = 0;
                return;
            }
            flat.x = ptA.x;
            flat.y = ptB.y;
            flat.z = ptA.z;
            {
                /* The slope's angle from the two heights, turned into the game's angle units (0x10000 a full turn). */
                f32 horiz = flvecCalcDistance(&ptB.x, &flat.x);
                f32 hyp = flvecCalcDistance(&ptB.x, &ptA.x);
                f32 angle;

                if (hyp == 0.0f) {
                    hyp = kTinyX;
                }
                angle = flArcCos(horiz / hyp);
                if (ptB.y <= ptA.y) {
                    t->rot[0] = -(s16)((s16)(0.5f + 65536.0f * angle / kTwoPi) & 0xFFFF);
                } else {
                    t->rot[0] = (s16)(0.5f + 65536.0f * angle / kTwoPi);
                }
            }
        }
    }
}

/* Returns v unchanged; it does nothing in the game.
   Called by GiantSpider_MoveByMotion. Code note: it keeps the original's order of steps so it rebuilds exactly.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline f32 Identity_F32(f32 v) {
    return v;
}

/* Moves the giant spider by the movement its animation gives this frame (root motion), turned to its heading and tilted
   to the wall or ceiling it holds on to (its alignQuat), scaled by its width and depth unless move flag 8 is on this
   frame (cleared here), and by its move scale (a speed factor). While it climbs round onto another surface (action 1,
   step 7) it uses its turn as it is (its matrix).
   Runs every frame from the spider's update; you see it move as its legs do.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_MoveByMotion(Thing *t) {
    SpiderTail *v = (SpiderTail *)t;
    f32 rot[16];
    f32 quat[16];
    f32 scale[16];

    /* Its turn: by its heading on the floor; as it is while it climbs round; by its heading and its surface on a wall
       or ceiling. */
    if (t->posture == 0) {
        flmatInit(rot);
        Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)rot);
    } else if (t->act[0] == GIANT_SPIDER_ACT_MOVE && t->act[1] == 7) {
        flmatCopy(rot, t->mtx);
    } else if (t->posture == 1) {
        flmatInit(rot);
        Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)rot);
        flQuatCnv(v->alignQuat, quat);
        flmatMul33_2(rot, quat);
    } else if (t->posture == 2) {
        flmatInit(rot);
        Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)rot);
        flQuatCnv(v->alignQuat, quat);
        flmatMul33_2(rot, quat);
    }
    /* Scaled by its size unless move flag 8 is on this frame. */
    if (!(t->moveFlags & 8)) {
        flmatMakeScale(scale, t->scale[0], 1.0f, t->scale[2]);
        flmatMul33_2(rot, scale);
    }
    t->moveFlags &= ~8;
    /* The animation's move, turned, times its move scale, added to its place. */
    flvecApplyMat33(t->vel, t->rootMove, rot);
    t->vel[0] *= t->moveScale;
    t->vel[1] *= t->moveScale;
    t->vel[2] *= t->moveScale;
    t->pos[0] += t->vel[0];
    t->pos[1] = Identity_F32(t->pos[1] + t->vel[1]);
    t->pos[2] = Identity_F32(t->pos[2] + t->vel[2]);
}

/* Settles the spider's move for this frame: builds its drawing matrix (a grid of numbers that turns and places it) from
   its heading and, off the floor, the tilt to its surface; adds its two moves for this frame (one along its own
   directions, turned by that matrix, and one in the room's directions, push), clears them, and puts its new place in
   the matrix.
   Runs every frame from the spider's update, and when it settles on a new surface.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_ApplyMovement(Thing *t) {
    f32 w[3];
    f32 q[16];
    f32 *m = t->mtx;
    GiantSpider *spider = (GiantSpider *)t;

    flmatInit(m);
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)m);
    if (t->posture != 0) {
        flQuatCnv(spider->tilt, q);
        flmatMul33_2(m, q);
    }
    flvecApplyMat33(w, spider->move, m);
    t->pos[0] = t->pos[0] + (w[0] + spider->push[0]);
    t->pos[1] = t->pos[1] + (w[1] + spider->push[1]);
    t->pos[2] = t->pos[2] + (w[2] + spider->push[2]);
    spider->move[2] = 0.0f;
    spider->move[1] = 0.0f;
    spider->move[0] = 0.0f;
    spider->push[2] = 0.0f;
    spider->push[1] = 0.0f;
    spider->push[0] = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}
