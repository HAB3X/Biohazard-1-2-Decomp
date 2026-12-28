/* BOTH GAMES | game > enemies > crow > crow.c */
/* The crow (enemy type 5).

   What it does in the game: crows stand about or fly. A standing crow fidgets; when someone comes near and stays near,
   it takes off and attacks. Hit, it flaps away; hit hard enough, it lies dead.

   How to read it. Everything about one crow is in its record, "t". What it is doing is three numbers: t->act[0] its
   action, t->act[1] the step of that action, and t->act[2] how far through the step it is ("piece" in the comments).
   The game runs the crow once a frame (a frame is one picture on the screen); the action's function calls the step's
   function from a list.

   The actions and steps in this file, and the function for each:
      action 1, moving     Crow_RunMoveAction
                             step 0 Crow_MoveStep0, 1 Crow_MoveStep1, 2 Crow_MoveStep2, 6 Crow_MoveStep6,
                             7 Crow_TakeOffStep, 10 Crow_ClimbAwayStep, 13 Crow_GlideToSentPose
                             (steps 3 and 4 are in crow_idle_steps_and_helpers.c)
      action 2, attacking  Crow_Attack
      action 3, hurt       Crow_RunHurtAction: step 0 Crow_TakeOffAfterHitStep, steps 1 and 2
                           Crow_HurtAndTakeOffStep
      action 4, down       Crow_Down: Crow_LieStep
      action 5, away       Crow_Waiting: steps 0 and 1 Crow_CircleStep, step 3 Crow_HideStep

   How the crow picks its next step and changes motion is in crow_motion_and_next_step.c.

   Words used: a "motion" is an animation, known by its number (written 0x... in hexadecimal, counting in sixteens, as
   the game stores it). "Interest" is a score from 0 to 8191 the crow keeps for each person: it grows while they are
   near or in view, and at 250 the crow is ready to go for them. A "bone" is one joint of a skeleton, known by its
   number. The crow's tables of actions and steps are in step_tables_f1.c and step_tables_f2.c.

   How the games differ: Some functions here are File 1's only; File 2 has its own copies in the files ending _f2.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers: play runs at 30 frames a second. A count written N / gFrameStep (the frame step, 2 in play) lasts N 60ths
   of a second, so 60 / gFrameStep is one second. Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "crow.h"
#include "enemy_update.h"
#include "gamma_hunter_f1.h"
#include "game_setup.h"
#include "gamma_hunter.h"
#include "game_enemies_crow_decls.h"
#include "crow_flight_steps_decls.h"

/* How fast a diving crow gains height: the US and PAL discs read it from memory. */
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
extern f32 D_00239D7C;
#define CROW_DIVE_ACCEL_Y D_00239D7C
#else
#define CROW_DIVE_ACCEL_Y 0.2f
#endif

s8 Enemy_Notices(Thing *t, void *p, s32 range, s32 b, f32 far);

/* Action 1, moving about: updates how interested the crow is in each player (how near they are and whether it can see
   them), then runs the step it is in.

   When the game runs it: once a frame while the crow is in action 1.
   In: t, the crow. Out: nothing.
   Where it sits: action 1 in File 1's crow tables (step_tables_f1.c).
   Steps: the 14 moving steps listed in step_tables_f1.c (File 1).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Crow_RunMoveAction(Thing *t) {
    /* How far and how wide it sees come from its own record; it looks from bone 10 of its skeleton (which body part
       that is is not known yet). */
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 10);
    D_006D7FB0[t->act[1]](t); /* run the step it is in (act[1]), from the list of move steps */
}

/* Action 1, step 0: the crow stands and fidgets (motion 0).

   What the player sees: a crow stands on the spot. If someone comes near it waits a moment, and if they are still near
   it takes off after them. If nobody comes, after a while it does something else.
   When the game runs it: once a frame while the crow is in action 1, step 0.
   In: t, the crow. Out: nothing; the crow itself is changed.

   The pieces, by the number in t->act[2]:
        0  start the motion and a random wait
        1  play the motion and watch for a target
        2  a target was seen: wait a random time, then look again
   Where it sits: action 1, step 0 in File 1's crow tables (step_tables_f1.c).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Crow_MoveStep0(Thing *t) {
    s16 n; /* a counter, one less */

    switch (t->act[2]) {
    case 0:
        /* Piece 0: a random wait, and motion 0 from its first frame. */
        t->act[2]++;
        t->timer1 = Enemy_RandomWaitFrames();
        Crow_SetMotion(t, 0, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        /* Piece 1. timer3 is not zero when something has stirred the crow (what sets it is not known yet): it takes
           off, or picks its next step, at once. */
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(t);
            break;
        }
        /* Move the motion on by one frame. Each time it comes round (the answer 2: the animation has looped), count
           the wait down; when it is over, pick the next step. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            n = t->timer1 - 1;
            t->timer1 = n;
            if (n < 0) {
                Crow_ChooseNextMoveStep(t);
            }
            break;
        }
        /* Otherwise look for a target (interest of 250 or more). With one, wait a random number of frames in piece 2.
           */
        if (Enemy_PickTarget(t, 250)) {
            t->act[2]++; /* on to the next piece */
            *(s16 *)t->unkC = Enemy_RollWaitFrames(t->waitRow);
        }
        break;
    case 2:
        /* Piece 2: a stirred crow acts at once. */
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(t);
        } else {
            /* Count the second wait down. When it is over, look again: with a target still there, take off; if not,
               back to piece 1. */
            n = *(s16 *)t->unkC - 1;
            *(s16 *)t->unkC = n;
            if (n < 0) {
                if (Enemy_PickTarget(t, 250)) {
                    Crow_TakeOffOrChooseNextStep(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* keep the motion going */
        break;
    }
}

/* Action 1, step 1: the same as Crow_MoveStep0 above, with motion 1, and without the first wait: it picks its next step
   as soon as the motion has played once.

   When the game runs it: once a frame while a standing crow is in this step; you see it fidget with motion 1 until
   someone comes near and stays, then it takes off.
   In: t, the crow. Out: nothing; the crow itself is changed.
   Where it sits: action 1, step 1 in File 1's crow tables (step_tables_f1.c).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Crow_MoveStep1(Thing *t) {
    s16 n; /* a counter, one less */

    switch (t->act[2]) {
    case 0:
        /* Piece 0: motion 1 from its first frame. */
        t->act[2]++;
        Crow_SetMotion(t, 1, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        /* Piece 1: a stirred crow acts at once; when the motion has played once, pick the next step; otherwise look for
           a target and, with one, wait in piece 2. */
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(t);
            break;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            Crow_ChooseNextMoveStep(t);
            break;
        }
        if (Enemy_PickTarget(t, 250)) {
            t->act[2]++; /* on to the next piece */
            *(s16 *)t->unkC = Enemy_RollWaitFrames(t->waitRow);
        }
        break;
    case 2:
        /* Piece 2: count the wait down; then take off if the target is still there, or go back to piece 1. */
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(t);
        } else {
            n = *(s16 *)t->unkC - 1;
            *(s16 *)t->unkC = n;
            if (n < 0) {
                if (Enemy_PickTarget(t, 250)) {
                    Crow_TakeOffOrChooseNextStep(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, step 2: the same as Crow_MoveStep1 above, with motion 2.

   When the game runs it: once a frame while a standing crow is in this step; you see it fidget with motion 2 until
   someone comes near and stays, then it takes off.
   In: t, the crow. Out: nothing; the crow itself is changed.
   Where it sits: action 1, step 2 in File 1's crow tables (step_tables_f1.c).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Crow_MoveStep2(Thing *t) {
    s16 n; /* a counter, one less */

    switch (t->act[2]) {
    case 0:
        /* Piece 0: motion 2 from its first frame. */
        t->act[2]++;
        Crow_SetMotion(t, 2, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        /* Piece 1: a stirred crow acts at once; when the motion has played once, pick the next step; otherwise look for
           a target and, with one, wait in piece 2. */
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(t);
            break;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            Crow_ChooseNextMoveStep(t);
            break;
        }
        if (Enemy_PickTarget(t, 250)) {
            t->act[2]++; /* on to the next piece */
            *(s16 *)t->unkC = Enemy_RollWaitFrames(t->waitRow);
        }
        break;
    case 2:
        /* Piece 2: count the wait down; then take off if the target is still there, or go back to piece 1. */
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(t);
        } else {
            n = *(s16 *)t->unkC - 1;
            *(s16 *)t->unkC = n;
            if (n < 0) {
                if (Enemy_PickTarget(t, 250)) {
                    Crow_TakeOffOrChooseNextStep(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, step 6: the same as Crow_MoveStep0 above, with motion 6.

   When the game runs it: once a frame while a standing crow is in this step; you see it fidget with motion 6 for a
   random time, or take off if someone comes near and stays.
   In: t, the crow. Out: nothing; the crow itself is changed.
   Where it sits: action 1, step 6 in File 1's crow tables (step_tables_f1.c).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Crow_MoveStep6(Thing *t) {
    s16 n; /* a counter, one less */

    switch (t->act[2]) {
    case 0:
        /* Piece 0: a random wait, and motion 6. */
        t->act[2]++;
        t->timer1 = Enemy_RandomWaitFrames();
        Crow_SetMotion(t, 6, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        /* Piece 1: a stirred crow acts at once; each time the motion comes round, count the wait down and at its end
           pick the next step; otherwise look for a target and, with one, wait in piece 2. */
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(t);
            break;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            n = t->timer1 - 1;
            t->timer1 = n;
            if (n < 0) {
                Crow_ChooseNextMoveStep(t);
            }
            break;
        }
        if (Enemy_PickTarget(t, 250)) {
            t->act[2]++; /* on to the next piece */
            *(s16 *)t->unkC = Enemy_RollWaitFrames(t->waitRow);
        }
        break;
    case 2:
        /* Piece 2: count the second wait down; then take off if the target is still there, or go back to piece 1. */
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(t);
        } else {
            n = *(s16 *)t->unkC - 1;
            *(s16 *)t->unkC = n;
            if (n < 0) {
                if (Enemy_PickTarget(t, 250)) {
                    Crow_TakeOffOrChooseNextStep(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, step 7: the crow takes off.

   What the player sees: the crow starts to fly; a moment later it is off the ground.
   When the game runs it: once a frame while the crow is in action 1, step 7.
   In: t, the crow. Out: nothing; at frame 20 of the motion it goes on to step 8 (flying).
   Where it sits: action 1, step 7 in File 1's crow tables (step_tables_f1.c).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Crow_TakeOffStep(Thing *t) {
    t->skipRootMotion = 1; /* the motion does not move the crow yet */
    switch (t->act[2]) {
    case 0:
        /* Piece 0: start the take-off motion (7). */
        t->act[2]++;
        Crow_SetMotion(t, 7, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        /* Piece 1: play it. From frame 20 on the crow is in the air: the motion may move it again, and step 8 begins.
           */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (!(t->layers[0].frame < 20.0f)) {
            t->skipRootMotion = 0;
            Crow_StartAction(t, 1, 8);
        }
        break;
    }
}

#ifdef VERSION_F1
/* Action 1, step 8: the crow flies after its target.

   What the player sees: the crow circles after a character, leaning into its turns, swerving away from walls and
   keeping a little above the character's head. Now and then it caws. When its time is up it picks what to do next
   (often a dive).
   When the game runs it: once a frame while the crow is in action 1, step 8.
   In: enemy, the crow. Out: nothing.

   Each frame, in this order: turn (away from a wall, or toward the target, or toward the last place it had a target);
   lean; climb or sink to its flying height; count its timers.
   Where it sits: action 1, step 8 in File 1's crow tables (step_tables_f1.c).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Crow_ChaseFlyStep(Thing *enemy) {
    CrowChaseFlyView *t = (CrowChaseFlyView *)enemy;
    Vec3 hit;
    Vec3 away;
    Vec3 nrm;
    Thing *target = t->e.target;
    s32 flag;
    f32 dist;
    s32 diff;
    s16 step;
    f32 dx;
    f32 dz;

    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    /* Look for a target. On the frame it loses one, remember where the crow was: it flies back there. */
    if (Enemy_PickTarget((Thing *)t, 0xFA)) {
        t->lostTarget = 0;
    } else {
        if (t->lostTarget == 0) {
            *(Vec3 *)t->savedPos = *(Vec3 *)t->e.pos;
        }
        t->lostTarget = 1;
    }
    switch (t->e.act[2]) {
    case 0:
        /* Piece 0: set up the flight: off the floor, a climb of 3.5 game units a frame, 180 frames (6 seconds) to the
           first caw, and the flying animation (7). Coming from another step, forget the last turn. */
        t->e.act[2]++;
        t->noFloor = 1; /* it is not put on the floor */
        t->climbVec[0] = 0.0f;
        t->climbVec[2] = 0.0f;
        t->climbVec[1] = 3.5f;
        t->e.timer2 = 180;
        if (!(t->prevAct0 == 1 && t->prevAct1 == 8)) {
            t->prevTurnStep = 0;
            t->avoidTimer = 0;
        }
        Crow_SetMotion((Thing *)t, 7, 20.0f);
        Actor_SetTrackRestartMarks((Thing *)t); /* mark every animation layer to start over */
        /* Piece 0 runs on into piece 1 in the same frame (there is no break between them). */
    case 1:
        t->pushActive = 1;
        Crow_MoveByMotionStep((Thing *)t);
        t->turnStep = 0;
        flag = 0;
        /* The turn. Still swerving from a wall: keep the same turn. */
        if (t->avoidTimer > 0) {
            if (--t->avoidTimer <= 0) {
                t->avoidTimer = 0;
            }
            t->turnStep = t->prevTurnStep;
        /* A wall within 100 game units ahead: swerve for 4 / frame step frames (2 frames at the normal 30 a second),
           the same way as last frame if it was turning, else toward the side the wall faces. */
        } else if (probe_variant_e_forward((DrawObjFull *)t, &nrm.x, &hit.x, 0, 100.0f) != 0) {
            if ((step = t->prevTurnStep) != 0) {
                if (step >= 0) {
                    t->turnStep = gFrameStep << 10;
                } else {
                    t->turnStep = (-gFrameStep) << 10;
                }
            } else {
                Vec3_Scale(&away.x, &nrm.x, 300.0f);
                Vec3_Add(&away.x, &away.x, &hit.x);
                if ((s16)(Geom_HeadingTo(t->e.pos, &away.x) - t->e.rot[1]) >= 0) {
                    t->turnStep = gFrameStep << 10;
                } else {
                    t->turnStep = (-gFrameStep) << 10;
                }
            }
            t->avoidTimer = 4 / gFrameStep;
        } else {
            /* No wall: steer at the target (or at the remembered place), but only when over 125 game units away and
               more than 5 degrees off. */
            if (t->lostTarget != 0) {
                dx = t->savedPos[0] - t->e.pos[0];
                dz = t->savedPos[2] - t->e.pos[2];
                dist = Math_SafeSqrt(dx * dx + dz * dz);
                diff = (s16)(Geom_HeadingTo(t->e.pos, t->savedPos) - t->e.rot[1]);
            } else {
                dist = t->e.targetDist;
                diff = t->e.targetAngle;
            }
            if (dist > 125.0f && ((s16)diff >= 0x38F || (s16)diff < -0x38E)) {
                t->turnStep = S16_ClampAbs(diff, t->e.turnSpeed2);
            }
            t->avoidTimer = 0;
        }
        /* The lean: up to an eighth of a turn into the turn, and back to level when flying straight. */
        if (t->turnStep > 0) {
            flag = 2;
        } else if (t->turnStep < 0) {
            flag = 1;
        }
        t->e.rot[1] += t->turnStep;
        t->prevTurnStep = t->turnStep;
        if (flag != 0) {
            if ((s8)flag == 1) {
                if ((t->e.rot[2] += 0x400) >= 0x2000) {
                    t->e.rot[2] = 0x2000;
                }
            } else {
                if ((t->e.rot[2] -= 0x400) < -0x1FFF) {
                    t->e.rot[2] = -0x2000;
                }
            }
        } else if (t->e.rot[2] > 0) {
            if ((t->e.rot[2] -= 0x400) <= 0) {
                t->e.rot[2] = 0;
            }
        } else {
            if ((t->e.rot[2] += 0x400) >= 0) {
                t->e.rot[2] = 0;
            }
        }
        /* The height. In a room with a low ceiling (ceilingClamp): stay 20 to 100 game units under it. Otherwise: climb
           until it is 200 over the floor and over the target, and sink once it is 250 over the floor. */
        flag = 0;
        if (t->ceilingClamp != 0) {
            if (D_0047092C[0] - 100.0f > t->e.pos[1]) {
                Vec3_Add(t->e.pos, t->e.pos, t->climbVec);
                flag = 1;
            } else if (D_0047092C[0] - 20.0f < t->e.pos[1]) {
                Vec3_Sub(t->e.pos, t->e.pos, t->climbVec);
            }
        } else if (200.0f + t->groundY > t->e.pos[1] || 200.0f + target->pos[1] >= t->e.pos[1]) {
            Vec3_Add(t->e.pos, t->e.pos, t->climbVec);
            flag = 1;
        } else if (250.0f + t->groundY <= t->e.pos[1]) {
            Vec3_Sub(t->e.pos, t->e.pos, t->climbVec);
        }
        /* Nose up while climbing, level otherwise. */
        if (flag != 0) {
            if ((t->e.rot[0] -= 0x400) < -0xFFF) {
                t->e.rot[0] = -0x1000;
            }
        } else {
            if ((t->e.rot[0] += 0x400) >= 0) {
                t->e.rot[0] = 0;
            }
        }
        /* Every 180 frames (6 seconds), 15 times in 16: the crow's cry (with its effect). */
        if (--t->e.timer2 <= 0) {
            t->e.timer2 = 180;
            if ((random_number(1) & 0xF) != 0) {
                Crow_SpawnFeathers((Thing *)t, 2);
            }
        }
        if (--t->e.timer1 <= 0) { /* time is up: choose the next action */
            Crow_ChooseAction((Thing *)t);
        }
        break;
    }
}
#endif

/* Action 1, step 10: the crow climbs away and is gone.

   What the player sees: the crow flies upwards, nose up, out of sight.
   When the game runs it: once a frame while the crow is in action 1, step 10.
   In: t, the crow. Out: nothing; 1500 game units above its starting height it goes to action 5, step 3 (hidden).
   Where it sits: action 1, step 10 in File 1's crow tables (step_tables_f1.c).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Crow_ClimbAwayStep(Thing *t) {
    s16 n; /* an angle, changed by one step */

    switch (t->act[2]) {
    case 0:
        /* Piece 0: it no longer stands on the floor; it will rise 2.5 game units a frame. */
        t->act[2]++;
        t->noFloor = 1; /* it is not put on the floor */
        t->unkCC = 0.0f;
        t->unkD4 = 0.0f;
        t->unkD0 = 2.5f;
        break;
    case 1:
        /* Piece 1: only this function moves it. High enough (1500 game units above the height it noted when it set
           off): go to action 5, step 3 (hidden), and stop. */
        t->skipRootMotion = 1;
        if (!(t->pos[1] < (f32)1500 + t->pushB.unk6)) {
            t->act[0] = 5;
            t->act[1] = 3;
            t->act[2] = 0;
            t->act[3] = 0;
            return;
        }
        Crow_MoveByMotionStep(t); /* move it forward by what its flying motion gives */
        /* @bug (in the original game): the test below should compare the crow's height with a limit 1700 up. As written
           it only asks "is the limit itself not zero", which is always true. So the crow climbs nose-up all the way and
           the levelling-out part below it never runs. */
        if ((f32)1700 + t->pushB.unk6) {
            /* Climb, and tip the nose up a little more each frame (a 64th of a turn a frame, to at most a sixteenth of
               a turn). */
            t->pos[1] += t->unkD0;
            n = t->rot[0] - 0x400;
            t->rot[0] = n;
            if (n < -0xFFF) {
                t->rot[0] = -0x1000;
            }
        } else {
            /* (Never reached: level the nose again.) */
            n = t->rot[0] + 0x400;
            t->rot[0] = n;
            if (n >= 0) {
                t->rot[0] = 0;
            }
        }
        /* Bring any sideways lean back to level, 0x400 a frame. */
        n = t->rot[2];
        if (n > 0) {
            n -= 0x400;
            t->rot[2] = n;
            if (n <= 0) {
                t->rot[2] = 0;
            }
        } else {
            n += 0x400;
            t->rot[2] = n;
            if (n >= 0) {
                t->rot[2] = 0;
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* keep the motion going */
        break;
    }
}

/* Action 1, step 13: the crow glides to the place another player's machine sent for it.

   What the player sees: online, a crow that has drifted from where the other machine has it glides across in 20 frames
   (two thirds of a second) and carries on.
   When the game runs it: once a frame while the crow is in action 1, step 13.
   In: t, the crow, holding what was sent: the way to go, the turn to make, and the place, heading, action and timers to
   end with (the "slide" fields).
   Out: nothing; after 20 frames the crow is exactly as the other machine has it.
   Where it sits: action 1, step 13 in File 1's crow tables (step_tables_f1.c), and action 1, step 13 in File 2's.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Crow_GlideToSentPose(Thing *t) {
    /* For this frame: walls do not stop it, nothing can hit it, and its motion does not move it. */
    t->moveFlags = 5;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        /* Piece 0: divide the way and the turn by 20, giving one frame's share of each; start the flying motion. */
        t->act[2]++;
        t->slideTime = 20;
        t->slideStep[0] /= t->slideTime;
        t->slideStep[1] /= t->slideTime;
        t->slideStep[2] /= t->slideTime;
        t->slideTurn /= t->slideTime;
        Crow_SetMotion(t, 7, 20.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        /* Piece 1: move and turn by one share a frame. After the last, take the exact place and heading that were sent,
           and the action, step and timers that go with them. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        Vec3_Add(t->pos, t->slideStep, t->pos);
        t->rot[1] += t->slideTurn;
        if (--t->slideTime <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->slideEnd;
            t->rot[1] = t->slideHeading;
            t->act[0] = t->slideAct[0];
            t->act[1] = t->slideAct[1];
            t->act[2] = t->slideAct[2];
            t->act[3] = t->slideAct[3];
            *(s16 *)t->unkC = t->slideTimer0;
            t->timer1 = t->slideTimer1;
        }
        break;
    }
}

/* Action 2, attacking: runs the step it is in (a dive and peck, or a dive that clings on) from the action's list of
   steps.

   When the game runs it: once a frame while the crow is in action 2; you see it dive at someone.
   In: t, the crow. Out: nothing.
   Where it sits: action 2 in File 1's crow tables (step_tables_f1.c).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Crow_Attack(Thing *t) {
    jtbl_006D7FE8[t->act[1]](t);
}

#ifdef VERSION_F1
/* Code note (match:): the #pragma lines below build both dive steps with the settings the original used (optimising
   level 4, for small size); the game plays the same. */
#pragma optimization_level 4
#pragma optimize_for_size on
/* Action 2, step 0: the crow dives and pecks.

   What the player sees: the crow rises, tips over and dives at the character's upper body. If it touches, it pecks and
   pulls up; if it misses or meets a wall, it pulls up too. Then it turns round and goes back to flying after the
   character.
   When the game runs it: once a frame while the crow is in action 2, step 0.
   In: t, the crow. Out: nothing. Without a target, nothing happens.

   The pieces, in the order the step runs them:
        0  level out, set half a second of climbing, start the rising animation (9)
        1  climb 4 game units a frame, turning toward the target; then the tipping-over animation (10)
        2  when tipped over: aim at bone 11 of the target's skeleton (a joint of the upper body; which one is not known
           yet), speed 20 game units a frame, dive animation (11), dive cry
        3  dive; on a touch, or on passing below the target's bone 21 (a lower joint), or at a wall: start to pull out
        4  pull out over 10 / frame step frames (5 frames, a sixth of a second, at the normal 30 a second), levelling
           the nose; then the recovery animation (12)
        5  drift up; when the animation ends, turn half round and go back to flying (action 1, step 8)
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Crow_DivePeckStep(CrowDiveView *t) {
    Vec3 vec;
    s16 ang[4];
    Vec3 nrm;
    Vec3 hit;
    Thing *target = t->e.target;
    f32 floorY;
    f32 d;

    if (target == NULL) {
        return;
    }
    switch (t->e.act[2]) {
    case 0:
        t->e.act[2]++;
        t->e.rot[2] = 0;
        t->e.rot[0] = 0;
        t->e.timer1 = 30 / gFrameStep;
        t->accel[1] = 4.0f;
        Crow_SetMotion((Thing *)t, 9, 0.0f);
        Actor_SetTrackRestartMarks((Thing *)t); /* mark every animation layer to start over */
        break;
    case 1:
        /* Piece 1: climb (not through a low ceiling) and turn toward the target. */
        t->pushActive = 1;
        t->e.pos[1] += t->accel[1];
        if (t->ceilingClamp != 0 && D_0047092C[0] - 20.0f <= t->e.pos[1]) {
            t->e.pos[1] = D_0047092C[0] - 20.0f;
        }
        t->e.rot[1] = t->e.rot[1] + S16_ClampAbs(t->e.targetAngle, t->e.turnSpeed2);
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->e.timer1 < 0) {
            t->e.act[2]++;
            Crow_SetMotion((Thing *)t, 10, 0.0f);
            Actor_SetTrackRestartMarks((Thing *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->e.act[2]++;
            /* The dive's speed: 20 game units a frame along the line to the target's bone 11. Then point the crow down
               that line. */
            PointToPoint(&vec.x, ((FlBone **)((Slot1468 *)target->model)->blockTable)[11]->world[3], t->e.pos);
            d = Math_SafeSqrt(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z);
            Vec3_Scale(t->speed, &vec.x, 20.0f / d);
            vec = *(Vec3 *)((FlBone **)((Slot1468 *)target->model)->blockTable)[11]->world[3];
            Geom_PitchAndHeadingTo(ang, t->e.pos, &vec.x);
            t->e.rot[1] = ang[1];
            if ((t->e.rot[0] = ang[0]) < 0) {
                t->e.rot[0] = 0x10000 - t->e.rot[0];
            }
            Crow_SetMotion((Thing *)t, 11, 0.0f);
            Actor_SetTrackRestartMarks((Thing *)t); /* mark every animation layer to start over */
            t->hitOff &= ~1; /* the crow's beak can hurt now */
            Sound_StartFromBank((Thing *)t, 0x10, 1); /* the dive cry (sound 0x10) */
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->e.pos, t->e.pos, t->speed);
        /* Never below the floor. */
        floorY = Crow_FindFloorBelow((DrawObjFull *)t);
        if (!(floorY < t->e.pos[1])) {
            t->e.pos[1] = floorY;
        }
        /* It touched someone: the beak stops hurting, and the pull-out starts. */
        if (Enemy_HasTouchedCharacter((Thing *)t)) {
            t->e.act[2]++;
            t->hitOff |= 1;
            t->e.timer1 = 10 / gFrameStep;
            /* @bug: scales accel by +1 / (timer1 + 1) instead of -1 / (timer1 + 1), speeding up during the pull-out. */
            Vec3_Scale(t->accel, t->speed, 1.0f / (f32)(t->e.timer1 + 1));
            t->pitchStep = (s16)(s32)((f32)(-t->e.rot[0]) / (f32)t->e.timer1);
        /* It went below the target's bone 21, or a wall is 70 game units ahead: pull out, with the "missed" animation
           (13). */
        } else if (t->e.pos[1] <= ((FlBone **)((Slot1468 *)target->model)->blockTable)[21]->world[3][1] ||
                   probe_variant_e_forward((DrawObjFull *)t, &nrm.x, &hit.x, 0, 70.0f) != 0) {
            t->e.act[2]++;
            t->hitOff |= 1;
            t->e.timer1 = 10 / gFrameStep;
            Vec3_Scale(t->accel, t->speed, 1.0f / (f32)(t->e.timer1 + 1));
            t->pitchStep = (s16)(s32)((f32)(-t->e.rot[0]) / (f32)t->e.timer1);
            Crow_SetMotion((Thing *)t, 13, 0.0f);
            Actor_SetTrackRestartMarks((Thing *)t); /* mark every animation layer to start over */
        }
        break;
    case 4:
        /* Piece 4: carry on along the dive's line while the nose comes level. */
        Vec3_Add(t->e.pos, t->e.pos, t->speed);
        Vec3_Add(t->speed, t->speed, t->accel);
        floorY = Crow_FindFloorBelow((DrawObjFull *)t);
        if (!(floorY < t->e.pos[1])) {
            t->e.pos[1] = floorY;
        }
        t->e.rot[0] += t->pitchStep;
        if (--t->e.timer1 <= 0) {
            t->e.act[2]++;
            t->e.rot[0] = 0;
            SetVector((Vec3 *)t->accel, 0.0f, CROW_DIVE_ACCEL_Y, 0.0f);
            SetVector((Vec3 *)t->speed, 0.0f, 0.0f, 0.0f);
            Crow_SetMotion((Thing *)t, 12, 0.0f);
            Actor_SetTrackRestartMarks((Thing *)t); /* mark every animation layer to start over */
        }
        break;
    case 5:
        /* Piece 5: come to rest in the air and drift upward. */
        Vec3_Add(t->e.pos, t->e.pos, t->speed);
        Vec3_Add(t->speed, t->speed, t->accel);
        floorY = Crow_FindFloorBelow((DrawObjFull *)t);
        if (!(floorY < t->e.pos[1])) {
            t->e.pos[1] = floorY;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->e.rot[1] -= 0x8000;
            Crow_SetMotion((Thing *)t, 7, 20.0f);
            Actor_SetTrackRestartMarks((Thing *)t); /* mark every animation layer to start over */
            Crow_StartAction((Thing *)t, 1, 8);
        }
        break;
    }
}

/* Action 2, step 1: the crow dives and lands on its target.

   What the player sees: the same climb and dive as the peck, but when the crow touches the character it clings on
   (action 2, step 2). If it misses or meets a wall it pulls up and goes back to flying after the character.
   When the game runs it: once a frame while the crow is in action 2, step 1.
   In: t, the crow. Out: nothing. Without a target, nothing happens.
   How it differs from Crow_DivePeckStep: it aims its flight at bone 21 of the target's skeleton (a lower joint than
   the peck's), plays a different cry (sound 0x11), and when the touch takes hold (the crow's grab answer is 1) it
   starts the clinging step instead of pulling out.

   The pieces are numbered as in Crow_DivePeckStep; the pull-out also lasts 10 / frame step frames (5 frames at the
   normal 30 a second).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Crow_DiveLatchStep(CrowDiveView *t) {
    Vec3 vec;
    s16 ang[4];
    Vec3 nrm;
    Vec3 hit;
    Thing *target = t->e.target;
    f32 floorY;
    f32 d;

    if (target == NULL) {
        return;
    }
    switch (t->e.act[2]) {
    case 0:
        t->e.act[2]++;
        t->e.rot[2] = 0;
        t->e.rot[0] = 0;
        t->e.timer1 = 30 / gFrameStep;
        t->accel[1] = 4.0f;
        Crow_SetMotion((Thing *)t, 9, 0.0f);
        Actor_SetTrackRestartMarks((Thing *)t); /* mark every animation layer to start over */
        break;
    case 1:
        /* Piece 1: climb (not through a low ceiling) and turn toward the target. */
        t->pushActive = 1;
        t->e.pos[1] += t->accel[1];
        if (t->ceilingClamp != 0 && D_0047092C[0] - 20.0f <= t->e.pos[1]) {
            t->e.pos[1] = D_0047092C[0] - 20.0f;
        }
        t->e.rot[1] = t->e.rot[1] + S16_ClampAbs(t->e.targetAngle, t->e.turnSpeed2);
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->e.timer1 < 0) {
            t->e.act[2]++;
            Crow_SetMotion((Thing *)t, 10, 0.0f);
            Actor_SetTrackRestartMarks((Thing *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->e.act[2]++;
            /* The dive's speed: 20 game units a frame along the line to the target's bone 21. Then point the crow at
               bone 11. */
            PointToPoint(&vec.x, ((FlBone **)((Slot1468 *)target->model)->blockTable)[21]->world[3], t->e.pos);
            d = Math_SafeSqrt(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z);
            Vec3_Scale(t->speed, &vec.x, 20.0f / d);
            vec = *(Vec3 *)((FlBone **)((Slot1468 *)target->model)->blockTable)[11]->world[3];
            Geom_PitchAndHeadingTo(ang, t->e.pos, &vec.x);
            t->e.rot[1] = ang[1];
            if ((t->e.rot[0] = ang[0]) < 0) {
                t->e.rot[0] = 0x10000 - t->e.rot[0];
            }
            Crow_SetMotion((Thing *)t, 11, 0.0f);
            Actor_SetTrackRestartMarks((Thing *)t); /* mark every animation layer to start over */
            t->e.grabAnswer = 0; /* no touch yet */
            t->hitOff &= ~1;
            Sound_StartFromBank((Thing *)t, 0x11, 1); /* the dive cry (sound 0x11) */
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->e.pos, t->e.pos, t->speed);
        floorY = Crow_FindFloorBelow((DrawObjFull *)t);
        if (!(floorY < t->e.pos[1])) {
            t->e.pos[1] = floorY;
        }
        /* It touched someone who can be its target: cling on (action 2, step 2). */
        if (t->e.grabAnswer == 1) {
            if (Crow_TargetContactActor((Thing *)t)) {
                Crow_StartAction((Thing *)t, 2, 2);
            }
        /* It went below the target's bone 21, or a wall is 70 game units ahead: pull out, with the "missed" animation
           (13). */
        } else if (t->e.pos[1] <= ((FlBone **)((Slot1468 *)target->model)->blockTable)[21]->world[3][1] ||
                   probe_variant_e_forward((DrawObjFull *)t, &nrm.x, &hit.x, 0, 70.0f) != 0) {
            t->e.act[2]++;
            t->hitOff |= 1;
            t->e.timer1 = 10 / gFrameStep;
            /* @bug: scales accel by +1 / (timer1 + 1) instead of -1 / (timer1 + 1), speeding up during the pull-out. */
            Vec3_Scale(t->accel, t->speed, 1.0f / (f32)(t->e.timer1 + 1));
            t->pitchStep = (s16)(s32)((f32)(-t->e.rot[0]) / (f32)t->e.timer1);
            Crow_SetMotion((Thing *)t, 13, 10.0f);
            Actor_SetTrackRestartMarks((Thing *)t); /* mark every animation layer to start over */
        }
        break;
    case 4:
        /* Piece 4: carry on along the dive's line while the nose comes level. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        Vec3_Add(t->e.pos, t->e.pos, t->speed);
        Vec3_Add(t->speed, t->speed, t->accel);
        floorY = Crow_FindFloorBelow((DrawObjFull *)t);
        if (!(floorY < t->e.pos[1])) {
            t->e.pos[1] = floorY;
        }
        t->e.rot[0] += t->pitchStep;
        if (--t->e.timer1 <= 0) {
            t->e.act[2]++;
            t->e.rot[0] = 0;
            SetVector((Vec3 *)t->accel, 0.0f, CROW_DIVE_ACCEL_Y, 0.0f);
            SetVector((Vec3 *)t->speed, 0.0f, 0.0f, 0.0f);
            Crow_SetMotion((Thing *)t, 12, 0.0f);
            Actor_SetTrackRestartMarks((Thing *)t); /* mark every animation layer to start over */
        }
        break;
    case 5:
        /* Piece 5: come to rest in the air and drift upward; then turn half round and go back to flying. */
        Vec3_Add(t->e.pos, t->e.pos, t->speed);
        Vec3_Add(t->speed, t->speed, t->accel);
        floorY = Crow_FindFloorBelow((DrawObjFull *)t);
        if (!(floorY < t->e.pos[1])) {
            t->e.pos[1] = floorY;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->e.rot[1] -= 0x8000;
            Crow_SetMotion((Thing *)t, 7, 20.0f);
            Actor_SetTrackRestartMarks((Thing *)t); /* mark every animation layer to start over */
            Crow_StartAction((Thing *)t, 1, 8);
        }
        break;
    }
}
#pragma optimize_for_size reset
#pragma optimization_level reset
#endif

/* Makes the person the crow has just touched its target.

   When the game runs it: during the crow's attack, when its contact with someone is noted.
   In: o, the crow. It keeps who it touched in two of its numbers: the first is 0 for a player or 1 for a computer-run
   person, the second is their number.
   Out: 1 when that person is now the target; 0 when it names nobody (the crow's grab answer is cleared).

   Called by Crow_DiveLatchStep when the crow's dive touches someone.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 Crow_TargetContactActor(Thing *o) {
    void *p; /* the person touched */

    switch (o->parts[35]) {
    case 0:
        p = &gPlayers[o->parts[36]];
        break;
    case 1:
        p = &gNpcPool[o->parts[36]];
        break;
    default:
        p = NULL;
        break;
    }
    if (p == NULL) {
        o->grabAnswer = 0;
        return 0;
    }
    o->targetIndex = o->foundIndex;
    o->found = p;
    o->target = p;
    return 1;
}

/* Action 3, hurt: marks the crow's enemy set as hurt for this frame (the game clears that mark every frame before the
   enemy runs) and runs the step it is in from the action's list of hurt steps. File 1 and File 2 each have their own
   list (in their step_tables files); only the list differs.

   When the game runs it: once a frame while the crow is hurt; you see it react to the hit and fly off.
   In: t, the crow. Out: nothing.
   Where it sits: action 3 in File 1's crow tables (step_tables_f1.c), and action 3 in File 2's.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Crow_RunHurtAction(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
#ifdef VERSION_F2
    D_0071A1E0[t->act[1]](t);
#else
    jtbl_006D8000[t->act[1]](t);
#endif
}

/* Action 3, step 0: a hit crow flaps up and away.

   What the player sees: the crow reacts to the hit (motion 0x10), then is in the air again.
   When the game runs it: once a frame while the crow is in action 3, step 0.
   In: t, the crow. Out: nothing; when the motion ends it is flying (action 1, step 8).
   Where it sits: action 3, step 0 in File 1's crow tables (step_tables_f1.c).
   Name: worked out from what it does.

   How the games differ: each game calls its own "start an action" function.

   Games: Both games.
   Versions: Japanese. */
void Crow_TakeOffAfterHitStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        /* Piece 0: start the "hit" motion (0x10, its reaction to the hit). */
        t->act[2]++;
        Crow_SetMotion(t, 0x10, 0.0f);
        break;
    case 1:
        /* Piece 1: when it ends, start the flying motion (7) at its frame 20, where the crow is already off the ground,
           and go to flying. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Crow_SetMotion(t, 7, 20.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
#ifdef VERSION_F2
            Crow_StartActionF2(t, 1, 8);
#else
            Crow_StartAction(t, 1, 8);
#endif
        }
        break;
    }
}

/* Action 3, steps 1 and 2: a harder hit. The crow plays three motions one after another (0x18, 0x14, 0x16; three
   reactions to a hit), then flaps up and away as in Crow_TakeOffAfterHitStep above.

   What the player sees: the crow reacts to the hit with three motions in a row, then flies off.
   When the game runs it: once a frame while a crow on the ground is in this step, after a harder hit.
   In: t, the crow. Out: nothing; at the end it is flying (action 1, step 8).
   Where it sits: action 3, steps 1 and 2 in File 1's crow tables (step_tables_f1.c).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Crow_HurtAndTakeOffStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Crow_SetMotion(t, 0x18, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Crow_SetMotion(t, 0x14, 0.0f);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Crow_SetMotion(t, 0x16, 0.0f);
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Crow_SetMotion(t, 7, 20.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            Crow_StartAction(t, 1, 8);
        }
        break;
    }
}

/* Action 4, down: the crow is dead.

   When the game runs it: once a frame while the crow is in action 4.
   In: t, the crow. Out: nothing.

   Each frame: it cannot be hit, players' aim skips it and partners ignore it, and the step's function runs.
   Where it sits: action 4 in File 1's crow tables (step_tables_f1.c), and action 4 in File 2's.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Crow_Down(Thing *t) {
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    (&jtbl_23A930)[t->act[1]](t);
}

/* Action 4: the dead crow lies still (motion 0x15, its lying animation, which repeats).

   What the player sees: the crow's body on the ground.
   When the game runs it: once a frame while the crow is down (from Crow_Down's list of steps).
   In: t, the crow. Out: nothing.

   Piece 0 starts the motion, piece 1 keeps it going. Piece 5 starts it afresh; other code (not found yet) can ask for
   that by setting the piece to 5.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Crow_LieStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Crow_SetMotion(t, 0x15, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 5:
        t->act[2] = 1;
        Crow_SetMotion(t, 0x15, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    }
}

/* Action 5, away: runs the step it is in (waiting hidden, circling, waiting to be let out, or gone) from the action's
   list of waiting steps. File 1 and File 2 each have their own list (in their step_tables files); only the list
   differs.

   When the game runs it: once a frame while the crow is away; you see nothing until it is let out, then it circles.
   In: t, the crow. Out: nothing.
   Where it sits: action 5 in File 1's crow tables (step_tables_f1.c), and action 5 in File 2's.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Crow_Waiting(Thing *t) {
#ifdef VERSION_F2
    D_0071A200[t->act[1]](t);
#else
    jtbl_006D8020[t->act[1]](t);
#endif
}

/* Action 5, steps 0 and 1: a crow waiting out of sight, then circling in the air.

   What the player sees: nothing, until the game lets this crow out; then it appears flying in circles.
   When the game runs it: once a frame while the crow is in action 5, step 0 or 1.
   In: t, the crow. Out: nothing.
   Where it sits: action 5, steps 0 and 1 in File 1's crow tables (step_tables_f1.c).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Crow_CircleStep(Thing *t) {
    /* Each frame: walls do not stop it, it cannot be hit, partners ignore it, it does not stand on the floor. */
    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        /* Piece 0: hidden. When its enemy set has been let loose (by the room's script), show it with the flying
           motion. */
        t->visible = 0;
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            Crow_SetMotion(t, 7, 20.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        /* Piece 1: fly, turning each frame by one of the set-up numbers the room gives it (its sixth), times 256
           (256 is about 1.4 degrees). */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        t->rot[1] += (s16)((s8)t->params[5] << 8);
        break;
    }
}

/* Action 5, step 3: the crow is hidden and out of play.

   What the player sees: the crow is gone.
   When the game runs it: once a frame after the crow has climbed away (Crow_ClimbAwayStep ends here).
   In: o, the crow. Out: nothing.
   Where it sits: action 5, step 3 in File 1's crow tables (step_tables_f1.c).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Crow_HideStep(Thing *o) {
    o->visible = 0; /* not drawn */
    /* Walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation does, and one
       more move mark whose use is not known yet */
    o->moveFlags = 0x1F;
    o->noHitTimer = NO_HIT_FOREVER;
    o->noFloor = 1; /* it is not put on the floor */
    o->enemyFlags |= 0x209; /* players' aim skips it, partners too; one more mark whose use is not known yet */
    /* Note hidden step 3 in the crow and in its group's record. Nothing is sent here; the group's number goes to the
       other players' machines with later updates. */
    o->unkC2B = 3;
    gEnemySets[o->set].hiddenStep = 3;
}

/* Chooses what a flying crow does about its target.

   What the player sees: a circling crow either keeps flying, dives at someone, or (when stirred) climbs away.
   When the game runs it: when a flying crow's wait runs out. Nothing happens without a target.
   In: t, the crow. Out: nothing; the new action and step are set, with their timers, and the others are told.

   How it chooses, in this order:
      it has been stirred (its stir timer is not 0)            climb away (action 1, step 10)
      the target is down or badly off (any of six status
      marks), or is held by an enemy (its action 5)            keep flying (action 1, step 8)
      it does not notice the target within 800 game units           keep flying
      otherwise                                                attack (action 2): step 0 ten times in 16, else step 1
   Called by Crow_ChaseFlyStep.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Crow_ChooseAction(Thing *t) {
    DrawObjFull *target = t->target; /* who it is after */

    if (target != NULL) {
        /* Remember what it was doing, and start the new step from its first piece. */
        t->prevAct[0] = t->act[0];
        t->prevAct[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->timer3 != 0) {
            t->act[0] = 1;
            t->act[1] = 10;
        } else if ((target->status & 0x2000178) || target->act[0] == 5) {
            t->act[0] = 1;
            t->act[1] = 8;
        /* The notice test looks all round (0x10000 is a full turn), from bone 10, out to 800 game units. */
        } else if (!Enemy_Notices(t, target, 0x10000, 10, 800.0f)) {
            t->act[0] = 1;
            t->act[1] = 8;
        } else if ((random_number(1) & 0xF) < 10) {
            t->act[0] = 2;
            t->act[1] = 0;
        } else {
            t->act[0] = 2;
            t->act[1] = 1;
        }
        Crow_StartStepTimers(t); /* the new step's timers */
        t->tellOthers = 1; /* (online) tell the others */
    }
}

/* Looks at how far through its step a moving crow with a target is, and does nothing with the answer. Left over in the
   original game; it changes nothing the player can see.

   In: t, the crow. Out: nothing.
   Called by Crow_StartStepTimers.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
static void Crow_CheckStepDoesNothing(Thing *t) {
    if (t->target != NULL) {
        if (t->act[0] == 1) {
            /* Code note: the look is written as a choice with one case that only returns, because the original was
               built from code like that; the game plays the same. */
            switch (t->act[2]) {
            case 0:
                return;
            }
        }
    }
}

/* Sets the timers of the step the crow is starting.

   What the player sees: a standing crow waits a random time before its next move; a flying one flies for 2 to 10
   seconds before it chooses again.
   When the game runs it: every time the crow starts a step.
   In: t, the crow. Out: nothing; its timers are set.
   Called by Crow_ChooseAction, Crow_ChooseNextMoveStep, Crow_StartAction and 2 others.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Crow_StartStepTimers(Thing *t) {
    /* Both timers start at zero. Only two steps of action 1 get a time: */
    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames(); /* standing (step 0): the random wait every enemy uses */
            break;
        case 8:
            /* Flying (step 8): 2 to 10 seconds. A second is 60 ticks, and gFrameStep is the ticks in one frame. */
            t->timer1 = ((random_number(1) % 9) + 2) * 60 / gFrameStep;
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
        break;
    }
    Crow_CheckStepDoesNothing(t); /* the leftover look that does nothing */
}

/* Puts the crow in the "hurt" action for a hit it survives.

   When the game runs it: when a crow is hit and lives (Crow_TakeHit); you see it react and fly off.
   In: t, the crow; k, how hard the hit was: 0, 1 or 2.
   Out: nothing. The crow is in action 3, at step 0, 1 or 2 if it stands on the ground, or step 3, 4 or 5 if it is in
   the air (it is off the floor while it flies).
   Called by Crow_TakeHit.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Crow_StartHurt(Thing *t, u8 k) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (k) {
    case 0:
        if (t->noFloor != 0) {
            t->act[1] = 3;
        } else {
            t->act[1] = 0;
        }
        break;
    case 1:
        if (t->noFloor != 0) {
            t->act[1] = 4;
        } else {
            t->act[1] = 1;
        }
        break;
    case 2:
        if (t->noFloor != 0) {
            t->act[1] = 5;
        } else {
            t->act[1] = 2;
        }
        break;
    }
}

/* Puts the crow in the "hurt" action at its last two steps: step 6 on the ground, step 7 in the air (step 7 drops it
   to the floor, Crow_DropToFloorAfterHit; step 6 is tick_variant_e_stand_sequence).

   When the game runs it: no C code calls it, and no table in the C code holds it, so who starts it is not known yet.
   In: t, the crow. Out: nothing.
   Name: worked out from what it does ("strong" is a guess; what sets these two steps apart has not been worked out).

   Games: File 1 only.
   Versions: Japanese. */
void Crow_StartStrongHurt(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->noFloor != 0) {
        t->act[1] = 7;
    } else {
        t->act[1] = 6;
    }
}

/* Chooses which of the crow's two body models is drawn.

   What the player sees: nothing by itself. The crow has two model parts (0 and 1) of which one is shown at a time; some
   motions use the second, and three motions change over part-way. Which animations the motion numbers below are is
   not known yet.
   When the game runs it: once a frame, for the crow's drawing.
   In: t, the crow. Out: nothing; the crow's two part marks are set (1 is shown, 0 is hidden).

   By the motion playing on the first layer:
      0x96                  part 1 until frame 10, then part 0
      0x12C, 0x12D          part 1 on the first frame, then part 0
      0x64 to 0x6A          part 1
      any other             part 0
   Called by Crow_Update.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Crow_ShowModelParts(Thing *t) {
    switch ((u16)t->layers[0].motion) {
    case 0x96:
        if (t->layers[0].frame < 10.0f) {
            t->parts[0] = 0;
            t->parts[1] = 1;
        } else {
            t->parts[0] = 1;
            t->parts[1] = 0;
        }
        break;
    case 0x12C:
    case 0x12D:
        if (t->layers[0].frame < 1.0f) {
            t->parts[0] = 0;
            t->parts[1] = 1;
        } else {
            t->parts[0] = 1;
            t->parts[1] = 0;
        }
        break;
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6A:
        t->parts[0] = 0;
        t->parts[1] = 1;
        break;
    default:
        t->parts[0] = 1;
        t->parts[1] = 0;
        break;
    }
}

/* Moves the crow by what its motion asks this frame.

   When the game runs it: from the steps that move the crow themselves (Crow_ClimbAwayStep, for one).
   In: t, the crow. Out: nothing; its position is changed.

   How it works: the motion gives a small move in the crow's own directions (forward, sideways, up). That move is turned
   by the way the crow faces, stretched by the crow's size (unless its "unscaled" move mark is set), multiplied by its
   speed factor, and added to the position.
   Called by Crow_ChaseFlyStep, Crow_ClimbAwayStep and Crow_RoamFlyStep.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Crow_MoveByMotionStep(Thing *t) {
    Mat44 rot; /* the turn for the way it faces (a 4 by 4 table of numbers that turns a direction) */
    Mat44 scale; /* the stretch for its size */
    f32 move[3]; /* the move, in the room's directions */

    /* Build the turn from the heading alone (no tilt). */
    flmatInit((f32 *)&rot);
    Mtx_SetAngles(0, t->rot[1], 0, (f32 *)&rot);
    /* Unless "unscaled" is set, stretch left-right and front-back by the crow's size. */
    if (!(t->moveFlags & 8)) {
        flmatMakeScale((f32 *)&scale, t->scale[0], 1.0f, t->scale[2]);
        flmatMul2((f32 *)&rot, (f32 *)&scale);
    }
    t->moveFlags &= 0xFFF7; /* the "unscaled" flag (8) is used up */
    flvecApplyMat33(move, t->rootMove, (f32 *)&rot); /* turn (and stretch) the motion's move */
    move[0] *= t->moveScale;
    move[1] *= t->moveScale;
    move[2] *= t->moveScale;
    t->pos[0] += move[0];
    t->pos[1] += move[1];
    t->pos[2] += move[2];
}

#ifndef VERSION_F2
/* The crow's attack, step by step: dive to peck, dive to hold on, peck the player it holds. */
void (*jtbl_006D7FE8[3])(Thing *t) = {
    (void (*)(Thing *t))Crow_DivePeckStep, (void (*)(Thing *t))Crow_DiveLatchStep,
    (void (*)(Thing *t))Crow_PeckGrabbedPlayer,
};
#endif
