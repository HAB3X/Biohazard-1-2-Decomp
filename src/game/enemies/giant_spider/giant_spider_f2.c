/* FILE 2 ONLY | game > enemies > giant spider > giant_spider_f2.c */
/* Giant spider (type 7), File 2: GiantSpider_Move (action 1; D_0073E050), GiantSpider_Hurt (action 3;
   jtbl_0073E090) and
   GiantSpider_Down (action 4; jtbl_0073E0A0) and the steps that go with them. The steps of all actions are listed in
   giant_spider.c.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "vu0.h"
#include "enemy_ai.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "enemy_update.h"
#include "giant_spider_decls.h"
#include "game_enemies_giant_spider_decls.h"
#include "enums/act_giant_spider.h"

/* The spider's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xAC];
    f32 fallSpeed;           /* 0xAC */
    u8 padB0[0xD18 - 0xB0];
    f32 normal[3];           /* 0xD18: the wall's normal */
    u8 padD24[0xD30 - 0xD24];
    f32 tilt[4];             /* 0xD30: the quaternion that turns it to the surface it holds on to */
} GiantGiantSpider;



/* Action 1, moving about: updates how interested the spider is in each player (sight range, view, the near range in
   unkBD0 where it senses players outside its view, and 3, passed on, not known yet), keeps its choice of target up to
   date in steps 3 to 6 (standing, chasing, turning to the target, dropping: the steps where it already has someone in
   mind), and runs the step it is in from D_0073E050 (File 2's list of its moving steps; the list is at the top of
   giant_spider.c).
   Runs every frame while the spider moves about; you see it idle, crawl, chase and turn.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_Move(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 3);
    if (t->act[1] >= 3 && t->act[1] < 7) {
        Enemy_PickTarget(t, 250);
    }
    D_0073E050[t->act[1]](t);
}

/* Action 1, step 3: the spider stands still (motion 0) until its wait (1 to 2 seconds, from GiantSpider_SetStepTimers)
   is over, then picks its next action.
   Runs every frame of the step; you see the spider stand still.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_StandStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantSpider_PlayMotion(t, 0, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        if (--t->timer1 < 0) {
            GiantSpider_ChooseAction(t);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, step 5: the spider turns on the spot toward its target, with the turning motion for that side (7 or 8), at
   most 0xCC a 60th of a second (about 1.1 degrees), until it nearly faces it (within 0x800 either side, about 11
   degrees) or its wait ends; then it chooses its next action.
   Runs every frame of the step; you see the spider turn to face you.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_TurnToTargetStep(Thing *t) {
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->targetAngle < 0) {
            GiantSpider_PlayMotion(t, 7, 0.0f);
        } else {
            GiantSpider_PlayMotion(t, 8, 0.0f);
        }
        t->turnStep = gFrameStep * 0xCC;
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        if (--t->timer1 < 0 || (t->targetAngle < 0x800 && t->targetAngle > -0x800)) {
            GiantSpider_ChooseAction(t);
        } else {
            t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnStep);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 3, being hurt: marks its enemy set as hurt this frame and runs the hurt step it is in, from jtbl_0073E090 (0
   Flinch, 1 JumpOffSurfaceStep, 2 Drop). With no health left nothing can hit it.
   The mark is bit 0x10 of the set's dead byte: the game clears it before every enemy's update, and the computer
   partners' fighting plans read it to see the enemy reeling.
   Runs every frame while the spider is hurt; you see it flinch or fall off its wall.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_Hurt(Thing *t) {
    if (t->hp <= 0) {
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    gEnemySets[t->set].dead |= 0x10;
    jtbl_0073E090[t->act[1]](t);
}

/* Action 4, being down: lets go of what it held on to (posture 0, on the floor) and runs the step it is in, from
   jtbl_0073E0A0 (0 fall over, 1 get up, 2 die, 3 stagger, 4 get up from its back, 5 die on its back). With no health
   left nothing can hit it.
   Runs every frame while the spider is down or dead; you see it lie, get up or die.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_Down(Thing *t) {
    if (t->hp <= 0) {
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    if (t->act[2] == 0) {
        t->posture = 0;
    }
    jtbl_0073E0A0[t->act[1]](t);
}

/* Action 4, step 0: goes down with its fall-over motion (0xF), then lies there (step 1) or is dead (step 2).
   Action 4, step 0. Runs every frame of the step; you see the spider fall over.
   Name: worked out from what it does.
   Games: File 2 only.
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                GiantSpider_StartAction(t, 4, 1);
            } else {
                GiantSpider_StartAction(t, 4, 2);
            }
        }
        break;
    }
}

/* Action 4, step 1: the spider gets up (motion 0x11), then picks its next action. Its knock-down count is reset and its
   set is no longer marked down or dead. Unlike File 1 it does not refill its health or turn its set's timer off, so a
   spider with no health falls over again (action 4, step 0).
   Runs every frame of the step; you see the spider get back up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_GetUpStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantSpider_PlayMotion(t, 0x11, 0.0f);
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp <= 0) {
                GiantSpider_StartAction(t, 4, 0);
            } else {
                GiantSpider_ChooseAction(t);
            }
        }
        break;
    }
}

/* Action 4, step 4: the spider, on its back, turns over and gets up (motion 0x10), then picks its next action. Its
   knock-down count is reset and its set is no longer marked down or dead; unlike File 1 it does not refill its health.
   Runs every frame of the step; you see the spider turn over and get up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_GetUpOtherSideStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantSpider_PlayMotion(t, 0x10, 0.0f);
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp <= 0) {
                GiantSpider_StartAction(t, 4, 0);
            } else {
                GiantSpider_ChooseAction(t);
            }
        }
        break;
    }
}

/* Starts action 1 at a random step: 0 idle, 1 walk about or 2 turn on the spot (only 0 or 1 straight after turning),
   with its timers, and sends its state online.
   Called when the spider calms down: an idle, turn or walk runs out, or it has too little interest in its target.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_StartRandomIdle(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = GIANT_SPIDER_ACT_MOVE;
    t->act[2] = 0;
    t->act[3] = 0;
    /* @bug: act[0] was set to 1 just above, so this test only looks at the step; File 1 tests the action it had
       before. */
    if (t->act[0] == GIANT_SPIDER_ACT_MOVE && t->act[1] == 2) {
        t->act[1] = random_number(1) & 1;
    } else {
        t->act[1] = random_number(1) % 3;
    }
    GiantSpider_SetStepTimers(t);
    t->tellOthers = 7;
}

/* In action 1, step 2, picks at random which way it turns (act[3]: 0 one way, 1 the other; which is left is not known
   yet).
   Called by GiantSpider_SetStepTimers when the spider starts to turn on the spot.
   Code note: the original's layout of the test is kept so it rebuilds exactly.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_RollTurnSide(Thing *t) {
    if (t->act[0] == GIANT_SPIDER_ACT_MOVE) {
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: a one-case switch
           gives the original's beq-over-jump layout; an if gives a short branch. */
        switch (t->act[1]) {
        case 2:
            t->act[3] = (u16)random_number(1) & 1;
            break;
        }
    }
}

/* Settles the spider's move for this frame: builds its drawing matrix (a grid of numbers that turns and places it) from
   its heading and, off the floor, the tilt to its surface; adds its two moves for this frame (one along its own
   directions, one in the room's), clears them, and puts its new place in the matrix. A spider whose kind (unk_4, from
   its enemy set) is not 0 skips all of this.
   Runs every frame from the spider's update, and when it settles on a new surface.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_ApplyMovement(Thing *t) {
    SpiderTail *v = (SpiderTail *)t;
    f32 w[3];
    f32 q[16];
    f32 *m = t->mtx;

    if (t->unk_4) {
        return;
    }
    flmatInit(m);
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)m);
    if (t->posture != 0) {
        flQuatCnv(v->alignQuat, q);
        flmatMul33_2(m, q);
    }
    flvecApplyMat33(w, t->pushLocal, m);
    t->pos[0] = t->pos[0] + (w[0] + t->pushWorld[0]);
    t->pos[1] = t->pos[1] + (w[1] + t->pushWorld[1]);
    t->pos[2] = t->pos[2] + (w[2] + t->pushWorld[2]);
    t->pushLocal[2] = 0.0f;
    t->pushLocal[1] = 0.0f;
    t->pushLocal[0] = 0.0f;
    t->pushWorld[2] = 0.0f;
    t->pushWorld[1] = 0.0f;
    t->pushWorld[0] = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}

/* Keeps the spider on its wall: looks 100 game units into the wall (against the wall's facing) and, when a climbable
   surface is there (surface kind bits 1 and 0x100000), moves it onto the point hit, one unit off. Only while it is on a
   wall.
   Called when the spider settles on a wall.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_SnapToWall(Thing *t) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    GiantGiantSpider *spider = (GiantGiantSpider *)t;

    if (t->posture == 1) {
        to[0] = t->pos[0] - 100.0f * spider->normal[0];
        to[1] = t->pos[1] - spider->normal[1]; /* @bug: not scaled by 100 as x and z are */
        to[2] = t->pos[2] - 100.0f * spider->normal[2];
        if (Grid_ShortenSegment(
                t->pos, to, hit, normal, -1, 0, &kind) != 0 && (kind & 1) && (kind & 0x100000)) {
            Vec3_Add(t->pos, hit, spider->normal);
            *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
        }
    }
}

/* Starts one of the spider's motions (animations). In action 1 the old motion fades into the new over 5 x gFrameStep
   animation frames (5 frames in play), except after some motions (its corner and let-go motions). Leaving a motion that
   ends with the spider facing the other way turns it half round. A motion that is already playing plays on.
   Called whenever a step starts an animation; you see one movement flow into the next.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_PlayMotion(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (cur == 0x11) {
            t->rot[1] += 0x8000;
        } else if (cur == 0x18) {
            t->rot[1] += 0x8000;
        } else if (cur == 0x1B) {
            t->rot[1] += 0x8000;
        } else if (cur == 0xC) {
            t->rot[1] += 0x8000;
        }
        if (t->act[0] == GIANT_SPIDER_ACT_MOVE && cur != 2 && cur != 3 && cur != 0x11 && cur != 0x16 && cur != 5 &&
            cur != 0xC) {
            blend = 5.0f * gFrameStep;
        }
        Enemy_StartMotionF2(t, motion, start, blend);
    } else {
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    }
}

/* Starts a jump or fall: keeps its start speed v (game units a frame, minus is down) and its pull down, gravity:
   gFrameStep, so 2 game units a frame faster each frame in play (unkD0). Its timer becomes the number of frames it
   takes to come down the height h: (v + the square root of (v squared + 2 x gravity x h)) / gravity, the usual sum for
   a fall, at least 1.
   Called when the spider starts to fall.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_SetFallTimer(Thing *t, f32 h, f32 v) {
    f32 g;

    g = (f32)(u32)gFrameStep;
    ((GiantGiantSpider *)t)->fallSpeed = v;
    t->unkD0 = g;
    t->timer1 = (v + Math_SafeSqrt(v * v + 2.0f * g * h)) / g;
    if (t->timer1 == 0) {
        t->timer1 = 1;
    }
}

/* Lines the spider's body up with the surface it holds on to (its tilt) and moves it by this frame's moves
   (GiantSpider_ApplyMovement). While it climbs round onto another surface (action 1, step 7) its drawing matrix first
   gets its new position.
   Called through Enemy_ApplyTiltAndMoveByType when a message from another player's machine moves the spider (online).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_ApplyTiltAndMove(Thing *t) {
    GiantGiantSpider *spider = (GiantGiantSpider *)t;

    if (t->act[0] == GIANT_SPIDER_ACT_MOVE && t->act[1] == 7) {
        /* The matrix's place (its last column) is the spider's position. */
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    Quat_AlignToAxis(spider->tilt, spider->normal, t->posture);
    GiantSpider_ApplyMovement(t);
}

/* Starts the motion a spider should show when it is set up as you enter the room: lying dead (0x15) in action 4, step
   2; lying on its back (0x14) in the rest of action 4; otherwise its idle (0).
   Called by the spider's set-up (GiantSpider_StartF2, still in assembly); you see it already standing or lying.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_SetRestingMotion(Thing *t) {
    f32 z = 0.0f;

    if (t->act[0] == GIANT_SPIDER_ACT_DOWN) {
        if (t->act[1] == 2) {
            Enemy_StartMotionF2(t, 0x15, z, z);
        } else {
            Enemy_StartMotionF2(t, 0x14, z, z);
        }
    } else {
        Enemy_StartMotionF2(t, 0, z, z);
    }
    Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
}
