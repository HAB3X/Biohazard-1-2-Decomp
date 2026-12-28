/* BOTH GAMES | game > enemies > alpha hunter > alpha_hunter.c */
/* The alpha hunter (MA-124, enemy type 22): the switchboards of its attack, hurt, down, hidden and entrance actions,
   and some of their steps (idling while watching for a target, backing away, turning on the spot, a close attack,
   flinching, falling after a hit, lying down).

   How to read it: every enemy keeps what it is doing in act[0..3] (docs/GLOSSARY.md, "action"). act[0] is its action,
   act[1] the step of that action, act[2] the piece of that step (where it is inside it). File 1's tables
   (step_tables_f1.c):
     action 1  moving: 0 idle, 1 roam, 2 stand and aim, 3 chase, 4 approach, 5 run after its target, 6 hop forward,
               7 hop back, 8 back away, 9 play motion 6 then choose, 10 wait and watch, 11 glide to the pose another
               player's machine sent, 12 turn on the spot
     action 2  attacking: 0 at a weak target, 1 at mid range, 2 following the target, 3 at a target with nothing
            in its hands, 4 turn and pounce, 5 close up (AlphaHunter_TryStartAttack picks one)
     action 3  hurt: 0 flinch, 1 stagger, 2 recover, 3 hop away, 4 fall, 5 knocked down, 6 fall after a strong hit,
               7 hop away then knocked down, 8 recoil then recover or die, 9 go back to the chase
     action 4  down: 0 lie (pose 2), 1 get up (pose 2), 2 lie (pose 1), 3 get up (pose 1), 4 fade out and come back
               elsewhere
     action 5  hidden: 0 and 1 hide, 2 appear after a wait, 3 wait for an event flag, 4 rise and drop in
     action 7  coming in: 0 by a door, 1 at a stored place, 2 another entrance, 3 by a linked door
     action 10 reset
   Actions 6, 8 and 9 are not used.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "alpha_hunter.h"
#include "actor_step.h"
#include "gamma_hunter_f1.h"
#include "gamma_hunter.h"
#include "game_enemies_alpha_hunter_decls.h"


void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
s32 Enemy_PickTarget(Thing *t, s32 a);

extern u8 D_0071A04C[];

u8 Enemy_TurnBy(Actor *t, s16 diff, s16 step);
void AlphaHunter_ChangeMotionNoBlend(Thing *t, s32 motion);

#ifdef VERSION_F2
void AlphaHunter_ChangeMotionF2(Thing *t, s32 motion);
#endif

f32 Angle_Sin16(s16 a);
f32 Angle_Cos16(s16 a);
s16 Enemy_GetRandomLongWait();

s16 Enemy_RollWaitFrames(u8 row);

/* Part of idling: the alpha hunter plays its idle motion and watches for a target. act[3] is where it is.

     0  idle; at the end of each loop of the motion count down timer1 and, when it runs out, idle again or roam
        (AlphaHunter_StartIdleOrRoam). On every other frame (the motion's loop not ending) it looks for a target
        within 250 game units: found, go to 1 with a random reaction wait, in frames, from the hunter's row of the
        game's wait table (Enemy_RollWaitFrames)
     1  wait out the reaction time; if the target is still within 250 game units it gives chase, else back to 0

   Called by AlphaHunter_Idle, AlphaHunter_IdleF2 and AlphaHunter_WaitAndWatch.
   How the games differ: File 1 keeps the reaction wait in timer1, File 2 in timer0.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_IdleWatchForTarget(Thing *t) {
    s16 n;

    switch (t->act[3]) {
    case 0:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            if (--t->timer1 < 0) {
                AlphaHunter_StartIdleOrRoam(t);
            }
        } else if (Enemy_PickTarget(t, 0xFA)) {
            t->act[3]++;
#ifdef VERSION_F2
            t->timer0 = Enemy_RollWaitFrames(t->waitRow);
#else
            t->timer1 = Enemy_RollWaitFrames(t->waitRow);
#endif
        }
        break;
    case 1:
#ifdef VERSION_F2
        n = t->timer0 - 1;
        t->timer0 = n;
#else
        n = t->timer1 - 1;
        t->timer1 = n;
#endif
        if (n < 0) {
            if (Enemy_PickTarget(t, 0xFA)) {
                AlphaHunter_StartChase(t);
            } else {
                t->act[3] = 0;
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/alpha_hunter/alpha_hunter_steps_f2.c. */
/* Action 1, step 8: the alpha hunter backs away from its target, 5 game units a frame, turning to keep facing it, and
   drips blood as it goes.

   Pieces:
     0  pick a long random wait (timer1; nothing in this step reads it) and start motion 1
     1  step back and turn toward the target (at most 0x600, about 8 degrees, a frame)
   Name: worked out from what it does.

   How the games differ: File 2 has its own copy in alpha_hunter_steps_f2.c.

   Where it sits: action 1 (AlphaHunter_RunMoveAction), step 8, in File 1; it runs every frame of that step.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_BackAwayStep(Thing *t) {
    Thing *tgt = t->target;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        /* Code note: the original passes a left-over value (22, 0x16) to a function that takes nothing; it is kept so
           the code rebuilds exactly. */
        t->timer1 = Enemy_GetRandomLongWait(0x16);
        AlphaHunter_ChangeMotion(t, 1);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        t->pos[0] -= 5.0f * Angle_Sin16(t->rot[1]);
        t->pos[2] -= 5.0f * Angle_Cos16(t->rot[1]);
        AlphaHunter_TurnTowardPoint(t, tgt->pos, 0x600);
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        /* A drop of blood when the hunter's drip countdown (a byte 0xC38 into its record) runs out. */
        Enemy_DripBlood(t, (u8 *)t + 0xC38);
        break;
    }
}

/* Action 1, step 12: the alpha hunter stands still for 30 frames (1 second), turns round (motion 0x1C, its half-turn
   motion), and starts over, so it keeps looking about.

   Pieces:
     0  stand (motion 0, standing) for 30 frames
     1  when that time is up, start the turn
     2  when the turn ends, face the other way (half a turn) and go back to piece 1

   Runs every frame it is in action 1 (AlphaHunter_RunMoveAction), step 12 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_TurnInPlaceStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer1 = 0x1E;
        AlphaHunter_ChangeMotion(t, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            AlphaHunter_ChangeMotion(t, 0x1C);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 1;
            t->timer1 = 0x1E;
            t->rot[1] += -0x8000;
            AlphaHunter_ChangeMotionNoBlend(t, 0);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
        break;
    }
}

/* Action 2, attacking: runs the attack step the alpha hunter is in (gAlphaHunterAttackSteps), so the player sees it
   swing, slash or pounce. AlphaHunter_TryStartAttack picks the step: within 100 game units, 0 at a target on a
   quarter of its health or less, else 5; at 150 game units, 3 at a target with nothing in its hands, else 0, 1 or 5
   at random (gAlphaHunterMidRangePicks); at 200 game units, 2 when it or the target is low on health; 4, the
   pounce, at a target almost straight ahead late in the approach or just after a flinch.

   Runs every frame it is in action 2 in File 1.
   File 1: Steps (gAlphaHunterAttackSteps): 0 AlphaHunter_AttackWeakTarget, 1 AlphaHunter_MidRangeAttack, 2
   AlphaHunter_TrackingAttack, 3 AlphaHunter_AttackUnarmedTarget, 4 AlphaHunter_TurnAndPounce, 5
   AlphaHunter_CloseAttack.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_RunAttackAction(Thing *t) {
    gAlphaHunterAttackSteps[t->act[1]](t);
}

/* Action 2, step 0: the attack the alpha hunter picks first for a target close by (within 100 game units) with a
   quarter of its health or less; also 1 time in 4 at 150 game units at a target holding something.

   Pieces:
     0  note the heading to the target (kept in timer2 for now). A target more than about 112 degrees to the side
        gets a half-turn first (animation 0x1C, the half-turn, piece 1); else straight to piece 2 (animation 0,
        standing). Its "left out of hits and collision" switch goes off, so it takes part in them again (value 1 of
        its contactFlags byte; the code writes that byte under an older name, parts[33])
     1  when the half-turn ends, face the other way
     2  turn toward the target, up to 0x800 (about 11 degrees) a frame; when it faces it, swing (animation 0x12, the
        swing)
     3  when the swing ends, switch "left out of hits and collision" back on and stand and aim (action 1, step 2)

   Where it sits: action 2 (AlphaHunter_RunAttackAction), step 0 in File 1.
   Runs every frame of that attack; you see the hunter turn to you and swing.
   Name: worked out from what it does (the pick for a weak target close by).
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_AttackWeakTarget(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->timer2 = t->targetAngle + t->rot[1];
        if (t->targetAngle >= 0x5000 || t->targetAngle < -0x4FFF) {
            t->act[2]++; /* on to the next piece */
            AlphaHunter_ChangeMotion(t, 0x1C);
        } else {
            t->act[2] += 2;
            AlphaHunter_ChangeMotion(t, 0);
        }
        t->parts[33] &= 0xFE;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->rot[1] += -0x8000;
            AlphaHunter_ChangeMotionNoBlend(t, 0);
        }
        break;
    case 2:
        if (Enemy_TurnBy(&t->actor, t->timer2 - t->rot[1], 0x800)) {
            t->act[2]++; /* on to the next piece */
            AlphaHunter_ChangeMotion(t, 0x12);
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->parts[33] |= 1;
            AlphaHunter_ChangeAction(t, 1, 2); /* to AlphaHunter_StandAndAim */
        }
        break;
    }
}

/* Action 3, hurt: marks its enemy set as hurt (the set's "dead" byte gets its 0x10 part, which the game sets while
   the set's timer runs) and runs its current step (gAlphaHunterHurtSteps).

   Runs every frame it is in action 3 in File 1.
   Steps: 0 flinch, 1 stagger, 2 recover, 3 hop away, 4 fall, 5 knocked down, 6 fall after a strong hit, 7 hop away
   then knocked down, 8 recoil then recover or die, 9 go back to the chase.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_RunHurtAction(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    gAlphaHunterHurtSteps[t->act[1]](t);
}

/* Action 3, step 0: the alpha hunter flinches from a hit, then goes for a target within 250 game units or goes back to
   idling or roaming.

   Pieces:
     0  start the flinch: motion 9 when the hit landed in the one special place the game marks (hitWhere not 0; which
        body part that is is not known yet), else one of the flinch motions 6 to 8 at random
     1  when the motion ends, choose what to do next

   Runs every frame it is in action 3 (AlphaHunter_RunHurtAction), step 0 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_Flinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        AlphaHunter_ChangeMotion(
            t, t->hitWhere != 0 ? 9 : random_number(1) % 3 + 6);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (Enemy_PickTarget(t, 0xFA)) {
                AlphaHunter_ChooseNextAction(t);
            } else {
                AlphaHunter_StartIdleOrRoam(t);
            }
        }
        break;
    }
}

/* Action 3, step 4: the alpha hunter falls from a hit (motion 0xC, or 0xD when the hit landed in the special place),
   then is down. Nobody aims at it (enemyFlags 1: players' aim skips it), and nothing hits it meanwhile: every frame
   its move switches are set to 4, "cannot be hit".

   When the motion ends: with no health left it lies dead (action 4 step 2 (AlphaHunter_LieDownPosture1) in pose 1, else
   step 0); alive, it gets up (step 3 in pose 1, else step 1).
   Name: worked out from what it does.

   How the games differ: File 2 also has its partners (the other enemies that hunt with it) ignore it (enemyFlags
   0x200) and starts the motion with its own copy,
   AlphaHunter_ChangeMotionF2.

   Runs every frame it is in action 3 (AlphaHunter_RunHurtAction), step 4 in File 1, and action 3
   (AlphaHunter_RunHurtActionF2), step 4 in File 2.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_FallAfterHit(Thing *t) {
    t->enemyFlags |= VER(1, 0x201);
    t->moveFlags = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
#ifdef VERSION_F2
        AlphaHunter_ChangeMotionF2(t, t->hitWhere ? 0xD : 0xC);
#else
        AlphaHunter_ChangeMotion(t, t->hitWhere ? 0xD : 0xC);
#endif
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            if (t->hp <= 0) {
                if (t->posture == 1) {
                    AlphaHunter_ChangeAction(t, 4, 2); /* to AlphaHunter_LieDownPosture1 */
                } else {
                    AlphaHunter_ChangeAction(t, 4, 0); /* to AlphaHunter_LieDownPosture2 */
                }
            } else {
                if (t->posture == 1) {
                    AlphaHunter_ChangeAction(t, 4, 3); /* to AlphaHunter_GetUpPosture1 */
                } else {
                    AlphaHunter_ChangeAction(t, 4, 1); /* to AlphaHunter_GetUpPosture2 */
                }
            }
        }
        break;
    }
}

/* Action 3, step 6: the alpha hunter falls from a strong hit (motion 0x1E, or 0x1D when the hit landed in the special
   place); players do not aim at it.

   When the motion ends: one that will come back elsewhere fades out (action 4 step 4, AlphaHunter_FadeOutAndRelocate).
   Its enemy set's respawn value says that: 1 is "fade out and come back later at one of the room's respawn points".
   Otherwise it lies (step 2 in pose 1, else step 0).

   Runs every frame it is in action 3 (AlphaHunter_RunHurtAction), step 6 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_FallAfterStrongHit(Thing *t) {
    t->enemyFlags |= 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->hitWhere == 0) {
            AlphaHunter_ChangeMotion(t, 0x1E);
        } else {
            AlphaHunter_ChangeMotion(t, 0x1D);
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            if (gEnemySets[t->set].respawn == 1) {
                AlphaHunter_ChangeAction(t, 4, 4); /* to AlphaHunter_FadeOutAndRelocate */
            } else if (t->posture == 1) {
                AlphaHunter_ChangeAction(t, 4, 2); /* to AlphaHunter_LieDownPosture1 */
            } else {
                AlphaHunter_ChangeAction(t, 4, 0); /* to AlphaHunter_LieDownPosture2 */
            }
        }
        break;
    }
}

/* Action 4, down: runs its current step (gAlphaHunterDownSteps); the player sees it lie on the floor, get up, or fade
   away to come back elsewhere.

   Runs every frame it is in action 4 in File 1.
   Steps: 0 lie (pose 2), 1 get up (pose 2), 2 lie (pose 1), 3 get up (pose 1), 4 fade out and come back elsewhere.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_RunDownAction(Thing *t) {
    gAlphaHunterDownSteps[t->act[1]](t);
}

/* Action 4, step 0: the alpha hunter lies on the floor in pose 2 (motion 0xF, held on its first frame). Players do not
   aim at it; with no health nothing can hit it.

   Pieces:
     0  lie down in pose 2
     1  wait until its enemy set's wait timer stops (it reads 0xFF, "off"); then the set is no longer dead, its health
        is back to full and it gets up (step 1). The full health is the set's maximum health, kept with the set's own
        health in the set's 0x60-byte record (D_0071A04E and D_0071A04C); both are set to it

   Runs every frame it is in action 4 (AlphaHunter_RunDownAction), step 0 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_LieDownPosture2(Thing *t) {
    t->enemyFlags |= 1;
    t->moveFlags = 4;
    if (t->hp <= 0) {
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 2;
        AlphaHunter_ChangeMotion(t, 0xF);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (gEnemySetTimer[t->set] == 0xFF) {
            gEnemySets[t->set].dead = 0;
            t->hp = *(s16 *)&D_0071A04E[t->set * 0x60];
            *(s16 *)&D_0071A04C[t->set * 0x60] = *(s16 *)&D_0071A04E[t->set * 0x60];
            AlphaHunter_ChangeAction(t, 4, 1); /* to AlphaHunter_GetUpPosture2 */
        }
        break;
    }
}

/* Action 4, step 2: as AlphaHunter_LieDownPosture2, lying in pose 1 (motion 0xE); it gets up by step 3.

   Pieces:
     0  lie down in pose 1
     1  wait until its enemy set's wait timer stops (it reads 0xFF, "off"); then full health back (the set's maximum
        health, D_0071A04E, also copied into the set's own health, D_0071A04C) and get up (step 3)

   Runs every frame it is in action 4 (AlphaHunter_RunDownAction), step 2 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_LieDownPosture1(Thing *t) {
    t->enemyFlags |= 1;
    t->moveFlags = 4;
    if (t->hp <= 0) {
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 1;
        AlphaHunter_ChangeMotion(t, 0xE);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (gEnemySetTimer[t->set] == 0xFF) {
            gEnemySets[t->set].dead = 0;
            t->hp = *(s16 *)&D_0071A04E[t->set * 0x60];
            *(s16 *)&D_0071A04C[t->set * 0x60] = *(s16 *)&D_0071A04E[t->set * 0x60];
            AlphaHunter_ChangeAction(t, 4, 3); /* to AlphaHunter_GetUpPosture1 */
        }
        break;
    }
}

/* Action 5, hidden: runs its current step (gAlphaHunterHiddenSteps); the hunter is out of sight until it appears.

   Runs every frame it is in action 5 in File 1.
   Steps: 0 and 1 hide, 2 appear after a wait, 3 wait for a story flag, 4 rise and drop in.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_RunHiddenAction(Thing *t) {
    gAlphaHunterHiddenSteps[t->act[1]](t);
}

/* Action 5, steps 0 and 1: the alpha hunter is hidden: not drawn, not put on the floor, and nothing can hit it.

   Runs every frame it is in action 5 (AlphaHunter_RunHiddenAction), steps 0 and 1 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_Hide(Thing *t) {
    t->visible = 0; /* not drawn */
    /* Its move switches for this frame: no wall collision (1), keep the floor (2), cannot be hit (4), its motion's
       move unscaled (8) and 0x10 (not known yet). */
    t->moveFlags = 0x1F;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8; /* enemyFlags 8: not known yet */
}

/* Action 7, coming into the room: runs its current step (gAlphaHunterEntranceSteps); the player sees it come in.

   Runs every frame it is in action 7 in File 1.
   Steps: 0 by a door, 1 at a stored place, 2 another entrance, 3 by a linked door.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_RunEntranceAction(Thing *t) {
    gAlphaHunterEntranceSteps[t->act[1]](t);
}

/* Action 10, reset: runs its current step from its list of reset steps. Step 0, AlphaHunter_ResetStep, hides the
   hunter, puts two of its enemy set's values back to their start, and in the same frame sends it to come in again by
   a linked door (action 7, step 3).

   Runs every frame it is in action 10 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_RunResetAction(Thing *t) {
    (&jtbl_23AB48)[t->act[1]](t);
}
