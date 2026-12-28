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

   Frames are game frames, 30 a second in play; a count written N / gFrameStep is in 60ths of a second (gFrameStep is
   2 in play). Distances are game units; angles use 0x10000 for a full turn. A surface it can climb is one whose
   surface kind has bits 1 and 0x100000.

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



/* What it spits, as Shot_Create numbers its shots. */
#define GIANT_SPIDER_SPIT_SHOT VER(12, 7)

void GiantSpider_RollTurnSide(Thing *t);

/* Action 1, step 0: the spider sits still in its idle motion (motion 0). Each time the motion loops it uses up one of
   its idle loops; when they run out it picks another idle step (GiantSpider_StartRandomIdle). Once its rest after an
   attack is over (timer3 0) and someone holds an interest of at least 250 (0xFA, out of 8191), it chooses an action.
   Runs every frame of the step; you see the spider sit still on its wall, floor or ceiling.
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
        /* The idle motion looped (answer 2): one loop used up. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            if (--t->timer1 <= 0) {
                GiantSpider_StartRandomIdle(t);
            }
        } else {
            /* Rested after its last attack, and someone holds 250 of its interest: act. */
            if (t->timer3 == 0 && Enemy_PickTarget(t, 0xFA) != 0) {
                GiantSpider_ChooseAction(t);
            }
        }
        break;
    }
}

/* Action 1, step 2: the spider turns on the spot to the side picked at random (act[3], see GiantSpider_RollTurnSide),
   0xCC a 60th of a second (about 1.1 degrees), with the turning motion for that side (7 or 8), until its wait ends
   (then it picks another idle step) or, rested after its last attack, it spots someone with an interest of at least 250
   (then it chooses an action).
   Runs every frame of the step; you see the spider turn on the spot.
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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, step 6: the spider lets go of the ceiling or wall and drops to the floor, then chooses what to do next, or
   dies (action 4, step 5) when it has no health left.
   It plays its let-go motion (4), then falls (motion 5) from its height to 166 game units above the floor, starting at
   10 game units a frame downward and faster each frame; GiantSpider_SetFallTimer works out how many frames that takes,
   and the falling motion is played out over that time. It lands (motion 6), turned away from the surface it left
   (Char_BounceHeadingOffWall, as a ball bounces off a wall), and online it sends where it is, what it does and the
   surface it holds (tellOthers 7).
   Runs every frame of the step; you see the spider drop off the ceiling to the floor.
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->noFloor = 1; /* it is not put on the floor */
            /* How far it falls: to 166 game units above the floor (0.001 when that is nothing, D_00239E14, so the sum
               below never divides by 0). */
            height = t->pos[1] - (166.0f + v->lowerHeight);
            t->unkC40 = height;
            if (height == 0.0f) {
                t->unkC40 = D_00239E14;
            }
            /* The frames the fall takes, from a start of 10 game units a frame downward. */
            GiantSpider_SetFallTimer(t, t->unkC40, -10.0f);
            t->timer1 *= gFrameStep;
            GiantSpider_PlayMotion(t, 5, 0.0f);
        }
        break;
    case 2:
        t->noFloor = 1; /* it is not put on the floor */
        /* Fall faster each frame; the falling motion is spread over the fall's time. */
        t->forward[1] -= t->accel[1];
        t->pos[1] += t->forward[1];
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 20.0f / t->timer1) > 0 || t->pos[1] < 166.0f + v->lowerHeight) {
            /* Down: on the floor, turned away from the surface it left, in its landing motion. */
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                GiantSpider_ChooseAction(t);
            } else {
                GiantSpider_StartAction(t, 4, 5);
            }
        }
        break;
    }
}

/* Gets the spider back to the step it was in before a turn onto another surface: restores the saved step (from act[3])
   at its piece 1, with the walking or standing motion for it. Its animation does not move it this frame.
   File 1 only: in scenario 0x29 (Decisions, Decisions), room 0x25, it caps the step's wait at 15 frames (timer1 & 0xF
   keeps the lowest four bits), so the spider soon moves on there.
   Called by GiantSpider_TurnOntoSurface when the turn ends.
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

/* Action 1, step 7: the spider climbs round onto another surface, then goes back to what it was doing, now on the new
   surface. Walls do not stop it and nothing can hit it meanwhile.
   Pieces (the first is set by whoever starts the step): 0 a corner on the same surface (motion 2), then 4; 1 an outside
   corner (motion 3), then 4; 2 from the floor onto a wall or back (motion 2), then 5; 3 from a wall onto the ceiling or
   back (motion 2), then 6. Pieces 4, 5 and 6 wait for the motion to end, then restore its step
   (restore_surface_action), line its body up with the surface and send its state online; 5 and 6 also change where it
   holds on (posture: floor and wall, or wall and ceiling), and 4 puts it back against its wall
   (GiantSpider_SnapToWall).
   Runs every frame of the step; you see the spider climb round onto another surface.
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            restore_surface_action(t);
            Quat_AlignToAxis(v->alignQuat, &v->refVec.x, (s8)t->posture);
            GiantSpider_SnapToWall(t);
            t->tellOthers = 7;
        }
        break;
    case 5:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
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
    /* Every frame: its drawing matrix's place (the last column of the grid of numbers that places it) follows its
       position. */
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
}

/* Action 1, step 8: online, the spider glides to the position and heading another player's machine sent for it, over 20
   frames (0x14: two thirds of a second at 30 a second), in its walking motion; then it takes on the action, step and
   timers it was sent. Walls do not stop it and nothing can hit it while it glides (moveFlags 5).
   Runs every frame of the step, online; you see the spider glide to where the other machine has it.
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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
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

/* Action 2, attacking: runs the attack step the spider is in, from jtbl_006FD110 (its list of attack steps): 0 spit
   (GiantSpider_SpitStep), 1 leap at the target (GiantSpider_LeapAtTargetStep), 2 spit more slowly from the ceiling
   (GiantSpider_SpitSlowStep), 3 bite (GiantSpider_BiteStep).
   Runs every frame while the spider attacks; you see it spit, leap or bite.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantSpider_Attack(Thing *t) {
    jtbl_006FD110[t->act[1]](t);
}

/* Action 2, step 0: while it has a target, the spider plays its spit motion (9) and at animation frame 16 spits a shot
   at the target; when the motion ends it chooses its next action and rests 5 seconds before it may act again (timer3 =
   300 / gFrameStep: 300 60ths).
   The shot starts at an offset (D_006FD158: 0, 20, 20) turned with the spider, from the place of bone 16 of its
   model.
   Runs every frame of the step; you see the spider spit at you.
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
            /* Its attack can hurt (bit 0 of its contact byte off). */
            t->contactFlags &= ~1;
            break;
        case 1:
            if (Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeedsColumn2[t->speedRow].speed) > 0) {
                GiantSpider_ChooseAction(t);
                /* A 5-second rest before it may act again. */
                t->timer3 = 300 / gFrameStep;
            }
            /* At animation frame 16: the shot. */
            if (t->layers[0].frame == 16.0f) {
                v = D_006FD158;
                flvecApplyMat33_2(&v.x, t->mtx);
                Vec3_Add(&v.x, &v.x, ((FlBone **)t->model->blockTable)[16]->world[3]);
                Shot_Create((DrawObjFull *)t, t->mtx, &v.x, t->rot, GIANT_SPIDER_SPIT_SHOT, 0);
            }
            break;
        }
    }
}

/* Action 2, step 1: the spider leaps at its target. It plays its leap motion (10) with its leap sound (0x51); its body
   can hurt meanwhile. When the motion ends it lands on its floor, chooses its next action and rests 5 seconds (timer3 =
   300 / gFrameStep). If it is more than 50 game units above the floor during the leap it falls (piece 2): faster each
   frame (by gFrameStep, 2 game units a frame each frame in play) until it is down at its floor, then back in piece 1.
   Runs every frame of the step; you see the spider leap at you.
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
        /* Its body can hurt during the leap. */
        t->contactFlags &= ~1;
        Sound_StartFromBank(t, 0x51, 1);
        break;
    case 2:
        /* Piece 2, falling: faster each frame; at its floor, back to piece 1 (and it runs on into piece 1 in the same
           frame). */
        t->forward[1] -= t->accel[1];
        t->pos[1] += t->forward[1];
        if (t->pos[1] < floor) {
            t->act[2] = 1;
        }
        /* fall through */
    case 1:
        floor = t->floorY;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeedsColumn2[t->speedRow].speed) > 0) {
            t->noFloor = 0;
            t->pos[1] = floor;
            GiantSpider_ChooseAction(t);
            t->timer3 = 300 / gFrameStep;
        }
        if (t->floorKind != FLOOR_KIND_NONE) {
            if (t->pos[1] < floor) {
                t->noFloor = 0;
            }
            /* More than 50 game units above its floor: start falling (piece 2). */
            if (t->act[2] == 1 && t->pos[1] > floor + 50.0f) {
                t->act[2]++; /* on to the next piece */
                t->forward[1] = 0.0f;
                t->accel[1] = gFrameStep;
            }
        }
        break;
    }
}

/* Action 2, step 2: the spider's slower spit, from the ceiling: its other spit motion (0xB), the shot at animation
   frame 30 from the offset D_006FD168 (0, 20, 20) from bone 16; then it chooses its next action and rests 5
   seconds (timer3 = 300 / gFrameStep).
   Runs every frame of the step; you see the spider spit down at you.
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
            /* Its attack can hurt (bit 0 of its contact byte off). */
            t->contactFlags &= ~1;
            break;
        case 1:
            if (Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeedsColumn2[t->speedRow].speed) > 0) {
                GiantSpider_ChooseAction(t);
                /* A 5-second rest before it may act again. */
                t->timer3 = 300 / gFrameStep;
            }
            if (t->layers[0].frame == 30.0f) {
                v = D_006FD168;
                flvecApplyMat33_2(&v.x, t->mtx);
                Vec3_Add(&v.x, &v.x, ((FlBone **)t->model->blockTable)[16]->world[3]);
                Shot_Create((DrawObjFull *)t, t->mtx, &v.x, t->rot, GIANT_SPIDER_SPIT_SHOT, 0);
            }
            break;
        }
    }
}

/* Starts the fall of a drop from a surface: no floor holds it, it now counts as on the floor (posture 0) and it turns
   away from the surface it left (Char_BounceHeadingOffWall). The drop height (unkC40) is its height above 22.8 game
   units over the floor (D_00239E58), or 0.001 (D_00239E14) when that is nothing.
   Called by GiantSpider_JumpOffSurfaceStep and GiantSpider_Drop when their let-go motion ends.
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

/* One frame of a drop's fall: it falls faster each frame until the time GiantSpider_SetFallTimer worked out runs out,
   then it is on its floor and plays the landing motion it is given.
   Called every frame of the falling piece of GiantSpider_JumpOffSurfaceStep and GiantSpider_Drop, the two that share
   it.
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
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
}

/* The end of a drop: when the landing motion ends it goes to action 4, step 1 (get up) alive, else step 2 (die).
   Called every frame of the last piece of GiantSpider_JumpOffSurfaceStep and GiantSpider_Drop.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void finish_drop(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        if (t->hp > 0) {
            GiantSpider_StartAction(t, 4, 1);
        } else {
            GiantSpider_StartAction(t, 4, 2);
        }
    }
}

/* Action 3, step 1: the spider is knocked off its wall or ceiling: it jumps off in an arc (motion 25), hangs for a
   moment, falls (motion 26) and lands (motion 27), then gets up or dies.
   For 20 60ths of a second (10 frames) it springs away from the surface, 5 x gFrameStep game units a frame (10 in
   play), falling faster each frame (by gFrameStep), while its body tips over (its up direction leans 0.2 more downward
   each frame, D_00239D7C); then it stops moving sideways and its up direction points down (-2, then made one unit
   long). When the jump motion ends it falls (prepare_drop, GiantSpider_SetFallTimer, tick_drop) and lands
   (finish_drop).
   Runs every frame of the step; you see the spider jump off its wall or ceiling.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantSpider_JumpOffSurfaceStep(Thing *t) {
    SpiderTail *v = (SpiderTail *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantSpider_PlayMotion(t, 25, 0.0f);
        /* The spring away from the surface: 10 frames, 10 game units a frame in play, pulled down a little more each
           frame. */
        t->timer0 = 20 / gFrameStep;
        Vec3_Scale(t->forward, &v->refVec.x, 5.0f * gFrameStep);
        t->forward[1] = 0.0f;
        t->accel[1] = gFrameStep;
        break;
    case 1:
        t->forward[1] -= t->accel[1];
        Vec3_Add(t->pos, t->pos, t->forward);
        /* While it springs: tip its body over a little each frame. */
        if (--t->timer0 > 0) {
            v->refVec.y -= D_00239D7C;
            flvecNormalize(&v->refVec.x);
            Quat_AlignToAxis(v->alignQuat, &v->refVec.x, 1);
        /* The spring is over: no more sideways move; its body points down. */
        } else if (t->timer0 == 0) {
            t->forward[0] = t->forward[2] = 0.0f;
            v->refVec.y = -2.0f;
            flvecNormalize(&v->refVec.x);
            Quat_AlignToAxis(v->alignQuat, &v->refVec.x, 1);
        }
        /* The jump motion has ended: the fall. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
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

/* Action 3, step 2: the spider drops off its wall or ceiling: it lets go (motion 22), falls from a start of 10 game
   units a frame downward, faster each frame (motion 23), lands (motion 24), then gets up or dies.
   Runs every frame of the step; you see the spider fall off its wall or ceiling.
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
        /* The let-go motion has ended: the fall, from 10 game units a frame downward. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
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
/* Starts action 1 at a random step: 0 idle, 1 walk about or 2 turn on the spot (only 0 or 1 straight after turning),
   with its timers, and sends its state online (tellOthers 7: where it is, what it does and the surface it holds).
   Called when the spider calms down: an idle, turn or walk runs out, or it has too little interest in its target.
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

/* The giant spider picks its next move from the distance and angle of its target and the surface it clings to.
   With too little interest in the target (under 250 of 8191) or its rest after an attack still running (timer3), it
   picks an idle step instead. Its view and reach depend on where it is: floor and wall a view of 0x3FFC (about a
   quarter turn) and reach 600 or 250 game units, ceiling a full turn and 100. The game's shared reaction test
   (Enemy_ChooseAnswerToTarget, rule set 3) answers:
     1 chase (step 4); 2 stand (step 3);
     3 on the floor, a target within 200 behind or to its side (a quarter turn or more away), not leaving it alone and
       not straight after an attack: bite (action 2, step 3); else within reach: stand; else on the ceiling, within 200,
       one time in four: drop to the floor (step 6); else chase;
     4 attack, unless the target is in a state it leaves alone (File 1 status bit 0x2000000, File 2 bits 0x8DC8; not
       known yet): on the floor, spit within 250 (action 2, step 0), leap within 600 (step 1), else chase; on a wall,
       spit within 250 when it faces down or across the wall (its front's height part 0.5 or less, about 30 degrees up
       at most), else stand; else chase; on the ceiling, the slow spit within 100 (step 2), else chase;
     anything else: stand.
   A move toward a target more than an eighth of a turn (0x2000) to the side turns first (step 5, keeping the chosen
   step in act[3]).
   Called when a step ends and the spider has a target; you see it chase, bite, spit, leap, drop or turn.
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
    switch ((s8)Enemy_ChooseAnswerToTarget(t, angle, 3, t->chaseRange)) {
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
/* In action 1, step 2, picks at random which way it turns (act[3]: 0 one way, 1 the other; which is left is not known
   yet).
   Called by GiantSpider_SetStepTimers when the spider starts to turn on the spot.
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

/* Clears the spider's timers, sets the wait of the step it starts and rolls its turn side (GiantSpider_RollTurnSide).
   Action 1: step 0 a short random count of idle loops (Enemy_RandomWaitFrames, the random wait enemies share: 2 to 6);
   step 4 (chase) 2 to 5 seconds ((120 to 299) / gFrameStep); steps 2 and 3 (turn, stand) 1 to 2 seconds ((60 to 119) /
   gFrameStep); steps 1 and 5 (walk about, turn to the target) 1 to 3 seconds ((60 to 179) / gFrameStep).
   Called each time the spider starts a step (GiantSpider_ChooseAction, GiantSpider_StartRandomIdle,
   GiantSpider_StartAction, GiantSpider_Update).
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

/* Puts the spider on the surface it met and starts action 1, step 7 (piece 2 from the floor, else 3). It faces away
   from the surface; on a ceiling, when the new surface stands square to the ceiling (it runs across the ceiling's
   normal: the direction the ceiling faces), it faces the surface and then turns half way round. It stands 131 game
   units off the surface (its radius) and takes the surface's normal as its own, and sends its state online.
   Called by GiantSpider_TurnOntoWall when the spider meets a new surface; you see it stick to it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void turn_onto_surface(Thing *t, Vec3 *hit, Vec3 *normal, Vec3 *origin) {
    SpiderTail *v = (SpiderTail *)t;
    s32 reverse;

    /* Remember its step and motion, and start step 7 (piece 2 from the floor, 3 from a wall or ceiling). */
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
    /* Its heading along the new surface. */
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
    /* Stand 131 game units off the surface. */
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

/* The giant spider looks 130 game units ahead along its path and, when a surface it can climb lies there within a 16th
   of a turn (0x1000) of its heading, turns onto it (turn_onto_surface). It skips this while it heads for a route goal
   in File 1 (hasGoal), or when its kind (unk_4) is not 0 in File 2.
   Called every frame from the spider's update while it crawls; you see it climb onto a wall ahead.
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

/* Remembers what the spider was doing (its step and motion) and starts action 1, step 7 (turning onto another surface)
   at the given piece.
   Called by GiantSpider_FollowSurfaceEdge when the spider meets a corner. In: step, the piece to start at (the corner's
   kind; see GiantSpider_TurnOntoSurface).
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

/* Keeps a clinging spider on its surface as it crawls: it follows the surface round a corner, or, with nothing to hold
   on to, goes back to where it was.
   Step map: 1 skip it (heading for a route goal in File 1, a kind other than 0 in File 2, or not moving); 2 a point 130
   game units ahead, on its surface's face; 3 past the floor or ceiling by more than 125: turn onto it; 4 three line
   tests round the edge: along the face (an inside corner ahead), down into the surface (the same surface bending), back
   along the inner line (an outside corner); 5 nothing found: go back, forget its targets, stand; 6 line up with what it
   found.
   Called every frame from the spider's update while it crawls on a wall or ceiling; you see it go round corners.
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

    /* 1: heading for a route goal (File 1), or a kind other than 0 (File 2): skip. */
    if (VER(t->hasGoal, t->unk_4)) {
        return;
    }
    /* Not moving: skip. */
    length = flvecCalcLength(t->vel);
    if (length <= 0.0f) {
        return;
    }
    /* 2: the point 130 game units ahead along its move, on its surface's face. */
    end = *(Vec3 *)t->vel;
    Vec3_Scale(&step.x, &end.x, 130.0f / length);
    end.x += step.x + (t->pos[0] + v->refVec.x);
    end.y += step.y + (t->pos[1] + v->refVec.y);
    end.z += step.z + (t->pos[2] + v->refVec.z);
    /* 3: more than 125 below and past the floor: turn down onto the floor (piece 2), standing its radius (131) above
       it. */
    if (end.y < v->lowerHeight && !(t->pos[1] - end.y <= 125.0f)) {
        start_surface_turn(t, 2);
        t->rot[1] = Geom_HeadingTo(&origin.x, &v->refVec.x);
        t->pos[1] = v->lowerHeight + radius;
        GiantSpider_ApplyMovement(t);
        t->tellOthers = 7;
        return;
    }
    /* 3: more than 125 above and past the ceiling: turn up onto the ceiling (piece 3), its radius below it. */
    if (!(end.y <= v->upperHeight) && !(end.y - t->pos[1] <= 125.0f)) {
        start_surface_turn(t, 3);
        t->rot[1] = Geom_HeadingTo(&v->refVec.x, &origin.x);
        t->pos[1] = v->upperHeight - radius;
        GiantSpider_ApplyMovement(t);
        t->tellOthers = 7;
        return;
    }
    /* The same points pushed 20 game units into the surface, from where it was last frame. */
    innerEnd.x = end.x - v->refVec.x * inset;
    innerEnd.y = end.y - v->refVec.y * inset;
    innerEnd.z = end.z - v->refVec.z * inset;
    Vec3_Add(&start.x, t->prevPos, &v->refVec.x);
    innerStart.x = start.x - v->refVec.x * inset;
    innerStart.y = start.y - v->refVec.y * inset;
    innerStart.z = start.z - v->refVec.z * inset;

    /* 4a: along the face ahead: a climbable surface there, within a 16th of a turn, is an inside corner (piece 0, side
       2). */
    if (Grid_ShortenSegment(
            &start.x, &end.x, &hit.x, &normal.x, -1, 0, &kind)) {
        angle = GiantSpider_GetYawToPoint(t, &hit.x) - t->rot[1];
        if ((kind & 1) && (kind & 0x100000) && angle > -0x1000 && angle < 0x1000) {
            start_surface_turn(t, 0);
            side = 2;
            goto align;
        }
    }
    /* 4b: down into the surface ahead: the same surface bending (side 1). */
    if (Grid_ShortenSegment(
            &end.x, &innerEnd.x, &hit.x, &normal.x, -1, 0, &kind)) {
        angle = GiantSpider_GetYawToPoint(t, &hit.x) - t->rot[1];
        if ((kind & 1) && (kind & 0x100000) && angle > -0x1000 && angle < 0x1000) {
            side = 1;
            goto align;
        }
    }
    /* 4c: back along the inner line: an outside corner (piece 1, side 3). */
    if (Grid_ShortenSegment(
            &innerEnd.x, &innerStart.x, &hit.x, &normal.x, -1, 0, &kind)) {
        angle = GiantSpider_GetYawToPoint(t, &hit.x) - t->rot[1];
        if ((kind & 1) && (kind & 0x100000) && angle > -0x1000 && angle < 0x1000) {
            start_surface_turn(t, 1);
            side = 3;
            goto align;
        }
    }
    /* 5: nothing to hold on to: back to last frame's place, forget its targets, against its wall, stand (action 1,
       step 3). */
    *(Vec3 *)t->pos = *(Vec3 *)t->prevPos;
    Enemy_ForgetTargets(t);
    GiantSpider_SnapToWall(t);
    GiantSpider_StartAction(t, 1, 3);
    return;

align:
    /* 6, side 1: the same surface: take its new normal (the direction it faces) and line the body up with it. */
    if (side == 1) {
        Vec3_Sub(&v->contact.x, &hit.x, &step.x);
        v->refVec = normal;
        Quat_AlignToAxis(v->alignQuat, &v->refVec.x, (s8)t->posture);
        return;
    }
    /* 6, sides 2 and 3: a corner: stand its radius off the new surface and face along it. */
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
    /* Turn its heading by the angle between the old and new surfaces: the turn as a matrix, whose item 8 is that
       angle's sine (kept just under 1 so it can be turned back into an angle); 65536 / two pi turns the angle into the
       game's units. */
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

/* The giant spider looks 262 game units ahead along its path and turns away from trouble, by at most 0x800 a frame
   (about 11 degrees): on a wall, from the floor or ceiling limit; from a climbable surface in its way; or along a
   surface on the line 20 game units inside its own. Returns 1 when it turned.
   It skips this while it heads for a route goal (File 1) or when its kind (unk_4) is not 0 (File 2).
   Called every frame while the spider walks about or chases; you see it turn back from edges.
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
    /* The point 262 game units ahead along its move. */
    Vec3_Scale(&target.x, t->vel, reach / length);
    Vec3_Add(&target.x, &target.x, t->pos);

    /* The same line pushed 20 game units into the surface it holds, for a second test. */
    from.x = t->pos[0] - v->refVec.x * offset;
    from.y = t->pos[1];
    from.z = t->pos[2] - v->refVec.z * offset;
    to.x = target.x - v->refVec.x * offset;
    to.y = target.y;
    to.z = target.z - v->refVec.z * offset;
    /* On a wall, below the floor: aim down; above the ceiling: aim up; a climbable surface ahead: aim away from it; one
       on the inner line: aim along it. */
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
    /* Turn toward it, by at most 0x800 a frame. */
    if (turn) {
        t->rot[1] += S16_ClampAbs(GiantSpider_GetYawToPoint(t, &target.x) - t->rot[1], 0x800);
    }
    return (s8)turn;
}

/* Returns the heading from the spider to a point (0x10000 a full turn). On the floor it is the plain heading. On a wall
   or ceiling the point is first turned as if the spider's surface were the floor, so the heading runs along the
   surface: on a wall by one turn, from the wall's facing to straight up (D_006FD210, a fixed direction); on the ceiling
   by two turns put together, through a sideways direction (D_006FD220).
   Called by steps that turn the spider toward something, and by its update.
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
/* Works out what a hit does to the giant spider: who hit it, from which half (hitWhere 0 in front, 1 behind), the hit
   effect for its type (7) and its hurt sound (sound 6 of the shared bank 12), the damage, and which step it goes to. A
   player struggling in its grab (answer 1) is told it is free (6).
   Damage uses 1000 as the knock-down limit: the answer is 1 when the hit kills it, 2 when it knocks it down, else 0;
   its enemy set notes a kill or knock-down.
   What it starts: hit while leaping (action 2, step 1): it falls over (action 4, step 0); hit while attacking
   otherwise: its attack stops hurting, then a death or knock-down step (GiantSpider_StartDownAfterHit) or a hurt step
   (GiantSpider_StartHitReaction). Hurt and flinching (step 0): a big hit knocks it down; otherwise, hurt, it only
   shakes (a random knockback pair from D_0023B0E0; answer 2). Down: a killing hit while lying (steps 0 and 3) kills it
   there (2 steps on); otherwise it shakes. Turning onto a surface or dropping (action 1, steps 7 and 6): it shakes.
   Anything else: a death or knock-down step, or a hurt step.
   Runs from the spider's update when a hit lands; you see it flinch, fall or die. Out: 1 when it changed step, 2 when
   it only shook.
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
