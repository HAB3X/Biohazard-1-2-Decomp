/* BOTH GAMES | game > enemies > caterpillar > caterpillar_flinch_back.c */
/* The giant caterpillar (enemy type 10), File 1: dropping in from hiding, taking a hit, flinching, dying, and the
   wait-crawl-rest step of moving about.

   In File 1 the caterpillar dies from any hit its own machine takes: Caterpillar_TakeHit always starts action 4. No
   code in this file starts action 3 (the flinch).

   File 2 builds none of these functions: it has its own in the _f2 files.

   Times written as N / gFrameStep are N 60ths of a second (gFrameStep is 2 at the game's 30 frames a second), so
   2 / gFrameStep is one frame. Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"
#include "caterpillar.h"
#include "player_movement.h"
#include "game_enemies_caterpillar_decls.h"
#include "game_enemies_caterpillar_file_types.h"

/* The function takes (t, motion, start, blend); this declaration adds an unused number after motion. Written this
   way so it rebuilds the original exactly: each call then passes a 0 in that place, as the original does. */
void Caterpillar_SetMotion(Thing *t, s32 motion, s32 unused, f32 start, f32 blend);

s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);


s32 Enemy_IsRunByThisMachine(Thing *t);

/* Action 6: the caterpillar hangs hidden until its set is let loose, waits out its delay, then drops to the floor,
   lands (motion 15) and starts moving about.

   When the game runs it: every frame of the action. In: t, the caterpillar. Out: nothing. While it hangs, walls do
   not stop it, it keeps off the floor and nothing can hit it.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_WaitAndDropIn(Thing *t) {
    CatView *v = (CatView *)t;

    t->moveFlags = MOVE_NO_WALLS | MOVE_KEEP_FLOOR | MOVE_NO_HITS;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        /* Wait until its set is let loose; then it is no longer hidden, and the other players are told (message
           0x32: its hidden step changed). */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            gEnemySets[t->set].hiddenStep = 0;
            t->unkC2B = 0;
            t->tellOthers = 0x32;
            return;
        }
        break;
    case 1:
        /* Wait out the delay (Caterpillar_Init set it from the set's start delay); then start falling at 10 game
           units a frame, 0.5 game units a frame faster each frame. */
        if (--t->timer0 <= 0) {
            t->act[2]++; /* on to the next piece */
            v->slip[1] = -10.0f;
            t->accel[1] = -0.5f;
            return;
        }
        break;
    case 2:
        /* Fall; on reaching the floor, stand on it and play the landing motion. */
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        t->pos[1] += v->slip[1];
        v->slip[1] += t->accel[1];
        if (t->pos[1] < t->floorY) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = t->floorY;
            Caterpillar_SetMotion(t, 15, 0, 0.0f, 0.0f);
            Actor_ClearTrackRestartMarks(&t->actor);
            return;
        }
        break;
    case 3:
        /* When the landing motion's first layer reports its end mark (event 0x40, the mark the other caterpillar
           steps also wait for at a motion's end), pick the first move. */
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (t->motionTracks[0].event & 0x40) {
            Caterpillar_ChooseNext(t);
        }
        break;
    }
}

/* Action 3: the caterpillar flinches from a hit (motion 6) and slides back from the blow, then picks what to do
   next. The slide starts at 5 game units a frame, slows by 0.8 each frame and lasts 6 60ths of a second (3 frames at
   the game's 30 a second), after a pause of 2 60ths (1 frame).

   When the game runs it: every frame of the action. In: t, the caterpillar. Out: nothing. Piece 0 answers the hit
   first; a start at piece 0xFF only tells the other players (message 0x1D: place, health, hit direction and
   hitter).

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_FlinchBack(Thing *t) {
    CatView *v = (CatView *)t;

    gEnemySets[t->set].dead |= 0x10; /* its room record's "dead" byte gets its 0x10 part: hurt, its set's timer runs */
    D_0023BE60 = t->attacker;
    switch (t->act[2]) {
    case 0:
        Enemy_RunHitReaction(t, t->kind); /* the hit's own reaction */
        /* runs straight on into piece 0xFF */
    case 0xFF:
        /* Set up the slide back (along the caterpillar's own z, turned by Caterpillar_ApplyLocalDisplacement) and
           start the flinch motion. */
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x1D;
        }
        t->act[2] = 1;
        t->timer2 = 2 / gFrameStep;
        v->slip[0] = 0.0f;
        v->slip[1] = 0.0f;
        v->slip[2] = 5.0f;
        t->accel[0] = 0.0f;
        t->accel[1] = 0.0f;
        t->accel[2] = kMinusPointEight;
        Caterpillar_SetMotion(t, 6, 0, 0.0f, 10.0f);
        break;
    case 1:
        /* A short pause (2 60ths of a second, 1 frame) before the slide. */
        if (--t->timer2 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->timer2 = 6 / gFrameStep;
        }
        break;
    case 2:
        /* Slide back, slowing, for 6 60ths of a second (3 frames). */
        if (--t->timer2 > 0) {
            Caterpillar_ApplyLocalDisplacement((DrawObjFull *)t);
            v->slip[2] += t->accel[2];
        } else {
            t->act[2]++; /* on to the next piece */
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    case 3:
        /* When the flinch motion ends, pick the next move. */
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            Caterpillar_ChooseNext(t);
        }
        break;
    }
}

extern CatSetHealth D_0071A04C[]; /* the health in each enemy's room record */
extern f32 kMinusOnePointEight;
void spawn_yaw_effects_72_73_74(Thing *t);

/* Action 4: the caterpillar dies. It plays the fall motion of its death row (which side it was hit from), slides
   back from the blow, plays its dead motion, then shrinks flat and is hidden for good (piece 0x63).

   When the game runs it: every frame of the action. In: t, the caterpillar. Out: nothing.

   Step map (act[2]):
     0     answer the hit and count it for the attacker; runs on into 0xFF
     0xFF  tell the other players (message 0x42: it died), mark it dead in its room record, set up the slide (6 game
           units a frame, slowing by 1.8), start the fall motion and three effects at its feet (effects 114 to 116,
           0x72 to 0x74; what they look like is not known yet)
     1     a pause of 2 60ths of a second (1 frame)
     2     slide back for 2 60ths of a second (1 frame)
     3     when the fall motion ends, start the dead motion and a timer of 20 60ths of a second (10 frames, a third of
           a second)
     4     wait out the timer
     5     shrink its height by 0.04 a frame (about 25 frames); at 0, hide it with nothing to hit
     6     bring it back at full size (no code in this file starts this piece)
     0x63  finished: it stays hidden

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_DieAndShrink(Thing *t) {
    CatView *v = (CatView *)t;

    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    D_0023BE60 = t->attacker;
    switch (t->act[2]) {
    default:
        return;
    case 0:
        Enemy_RunHitReaction(t, t->kind); /* the hit's own reaction */
        Player_CountHit(D_0023BE60);      /* counted for whoever hit it */
        /* runs straight on into piece 0xFF */
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x42;
        }
        t->act[2] = 1;
        t->timer2 = 2 / gFrameStep;
        t->hp = -1;
        D_0071A04C[t->set].hp = -1; /* dead in its room record too */
        v->slip[0] = 0.0f;
        v->slip[1] = 0.0f;
        v->slip[2] = 6.0f;
        t->accel[0] = 0.0f;
        t->accel[1] = 0.0f;
        t->accel[2] = kMinusOnePointEight;
        Caterpillar_SetMotion(t, D_006D7540[v->deathRow].fallMotion, 0, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        spawn_yaw_effects_72_73_74(t);
        break;
    case 1:
        if (--t->timer2 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->timer2 = 2 / gFrameStep;
        }
        return;
    case 2:
        if (--t->timer2 <= 0) {
            t->act[2]++; /* on to the next piece */
        } else {
            Caterpillar_ApplyLocalDisplacement((DrawObjFull *)t);
            v->slip[2] += t->accel[2];
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            t->act[2]++; /* on to the next piece */
            t->timer2 = 20 / gFrameStep;
            Caterpillar_SetMotion(t, D_006D7540[v->deathRow].deadMotion, 0, 0.0f, 5.0f);
        }
        break;
    case 4:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer2 <= 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 5:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        t->scale[1] -= D_00239E4C; /* 0.04 */
        if (t->scale[1] <= 0.0f) {
            t->act[2] = 0x63;
            t->visible = 0; /* not drawn */
            t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
            t->hitShape = D_0023A840[1]; /* the empty hit list */
        }
        break;
    case 6:
        if (--t->timer2 <= 0) {
            t->visible = 1; /* drawn */
            t->noHitTimer = 0;
            t->scale[1] = 1.0f;
            Caterpillar_ChooseNext(t);
        }
        break;
    case 0x63:
        t->moveFlags = MOVE_NO_WALLS | MOVE_KEEP_FLOOR | MOVE_NO_HITS | MOVE_UNSCALED;
        break;
    }
}

/* Takes a hit that landed on the caterpillar: it loses the hit's damage and starts dying (action 4).

   When the game runs it: from Caterpillar_Update when a hit is waiting. In: t, the caterpillar. Out: 1 when it took
   the hit; 0 on a machine that does not run it (the machine that does sends the result).

   Steps: find who hit it; work out from which quarter (front, one side, behind, the other side) and the direction
   of the blow, for the slide back; nothing can hit it any more; start action 4; take the damage (health 0x7FFF never
   drops); play the hit kind's effect. A hit of strength 0 picks death row 4; strength 1 or 2 picks the row of the
   quarter it came from; both count the hit for the attacker.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Caterpillar_TakeHit(Thing *t) {
    CatView *v = (CatView *)t;
    u8 *sidePtr;

    if (!(u8)Enemy_IsRunByThisMachine(t)) {
        return 0;
    }
    D_0023BE60 = Enemy_FindAttacker(t);
    t->attacker = D_0023BE60;
    /* The quarter the attacker stands in (front, one side, behind, the other side: the direction to it, cut into four
       quarters of a turn) picks a row of the caterpillar's table of death rows (D_006D7540, three bytes a row); the
       row's third byte, its side, is noted (D_006D7542 is row 0's side byte). */
    sidePtr = &D_006D7542[
        (u16)((u32)(u16)(return_cached_target_bearing_relative((DrawObjFull *)t, D_0023BE60) & 0xC000) >> 14) * 3];
    t->hitWhere = *sidePtr;
    v->hitAngle = Enemy_BearingFromTarget(t, D_0023BE60); /* the way the blow pushes it */
    t->contactFlags |= 1;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->act[0] = 4;
    t->act[1] = 0;
    t->act[2] = 0xFF; /* a new step: the other players are still to be told */
    t->act[3] = 0;
    if (t->hp != 0x7FFF) {
        t->hp -= t->damage;
    }
    /* The effect for this kind of hit, from the game's table of hit effects (gHitEffects, one for each kind of hit;
       10 is this enemy type). */
    gHitEffects[t->hitKind](t, 10);
    Player_ClearFrameCounterD2C(D_0023BE60);
    switch (t->hitStrength) {
    case 0:
        t->hp = -1;
        t->hitShape = D_0023A840[1]; /* the empty hit list */
        v->deathRow = D_006D7540[4].side;
        Player_CountHit(D_0023BE60);
        break;
    case 1:
    case 2:
        t->hp = -2;
        v->deathRow = *sidePtr;
        t->hitShape = D_0023A840[1]; /* the empty hit list */
        Player_CountHit(D_0023BE60);
        break;
    }
    return 1;
}

/* Action 1, step 3: the caterpillar idles for a while, crawls along its route toward its goal, and rests again
   when it gets within 30 of its target. Then it picks what to do next.

   When the game runs it: every frame of the step. In: t, the caterpillar. Out: nothing. act[3] is 1 once it is near
   the target and the crawl motion is playing out its last loop.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_WaitCrawlAndRest(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        /* First frame: a timer of 2, 3 or 5 seconds (from a small table of times in the game's data, D_0023A8D8), the
           next route point toward its goal, and tell the other players (message 0x3B: place, heading, timer, action,
           step, route point and interest). */
        t->timer1 = D_0023A8D8[random_number(1) & 3];
        t->timer1 /= gFrameStep; /* frames at the game's speed */
        t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, t->routeGroup, t->rot[1]);
        t->tellOthers = 0x3B;
        /* runs straight on into piece 0 */
    case 0:
        /* The idle motion. */
        t->act[2] = 1;
        if (D_006D6434[0] != t->motionTracks[0].motion) {
            Caterpillar_SetMotion(t, 0, 0, 0.0f, 10.0f);
        } else {
            Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        }
        break;
    case 1:
        /* Idle until the timer runs out; then start the crawl motion (motion 4). */
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            if (D_006D644C[0] != t->motionTracks[0].motion) {
                Caterpillar_SetMotion(t, 4, 0, 0.0f, 10.0f);
            }
        }
        break;
    case 2:
        /* Crawl. Within 30 of the target, rest as soon as the crawl motion ends (at once if it just ended). */
        if (t->act[3] == 0) {
            /* D_0023BE6C: a word of the game's data used here only to keep the answer "the motion ended" for a moment.
               */
            D_0023BE6C = Actor_AdvanceMotionTracks(t, 1.0f);
            if (t->targetDist <= 30.0f) {
                if (D_0023BE6C != 0) {
                    t->act[2]++; /* on to the next piece */
                    Caterpillar_StartIdle(t);
                } else {
                    t->act[3] = 1;
                }
            }
            /* Turn toward the goal: as in Caterpillar_CrawlToTarget (20 degrees when the goal was out of view, else
               150 degrees). */
            if (t->targetHidden != 0) {
                t->rot[1] = t->rot[1] + Enemy_TurnTowardPos(
                                            t, (SeePos *)t->goalPos, t->turnSpeed, 0xE38, 0);
            } else {
                t->rot[1] = t->rot[1] + Enemy_TurnTowardPos(
                                            t, (SeePos *)t->goalPos, t->turnSpeed, 0x6AA4, t->unkC84);
            }
        } else if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            t->act[2]++; /* on to the next piece */
            Caterpillar_StartIdle(t);
        }
        break;
    case 3:
        /* Rest until the timer runs out; then pick the next move. */
        if (--t->timer1 <= 0) {
            Caterpillar_ChooseNext(t);
        }
        break;
    }
}
