/* BOTH GAMES | game > enemies > alpha hunter > alpha_hunter.c */
/* The alpha hunter, MA-124 (enemy type 22), both games: the dispatchers of its turn, hurt, down and entrance actions
   and some of their steps. t->act[0] is its action, t->act[1] the step and t->act[2] where in the step it is. Actions:
   1 move, 2 turn, 3 hurt, 4 down, 5 hidden, 7 entrance, 10 reset. */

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

/* Idles until its wait ends; when a target comes into range it waits a random reaction time and then goes for it if it
   is still there.
   Both games. */
void AlphaHunter_IdleWatchForTarget(Thing *t) {
    s16 n;

    switch (t->act[3]) {
    case 0:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 2) {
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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/alpha_hunter/alpha_hunter_steps_f2.c. */
/* Walks backward five units a frame while turning to face the target.
   File 1 only. */
void AlphaHunter_BackAwayStep(Thing *t) {
    Thing *tgt = t->target;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: the original passes a
           stray 0x16 in a0. */
        t->timer1 = Enemy_GetRandomLongWait(0x16);
        AlphaHunter_ChangeMotion(t, 1);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        t->pos[0] -= 5.0f * Angle_Sin16(t->rot[1]);
        t->pos[2] -= 5.0f * Angle_Cos16(t->rot[1]);
        AlphaHunter_TurnTowardPoint(t, tgt->pos, 0x600);
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        Enemy_DripBlood(t, (u8 *)t + 0xC38);
        break;
    }
}

/* Stands for 30 frames, turns half round with motion 0x1C and starts over.
   File 1 only. */
void AlphaHunter_TurnInPlaceStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer1 = 0x1E;
        AlphaHunter_ChangeMotion(t, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            AlphaHunter_ChangeMotion(t, 0x1C);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2] = 1;
            t->timer1 = 0x1E;
            t->rot[1] += -0x8000;
            AlphaHunter_ChangeMotionNoBlend(t, 0);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
        break;
    }
}

/* Action 2 (attack): runs the current step. AlphaHunter_TryStartAttack picks the step: 0 or 5 close, 1, 3 or another
   at 150, 2 at 200 when one side is low on health, 4 the pounce.
   File 1 only. */
void AlphaHunter_RunAttackAction(Thing *t) {
    jtbl_006DAE90[t->act[1]](t);
}

/* Action 2 (attack), step 0: the close attack at a target on a quarter of its health or less. Turns toward the target
   (a large turn plays motion 0x1C first, then at most 0x800 a frame), attacks in motion 0x12 and moves to action 1,
   step 2.
   File 1 only. */
void AlphaHunter_AttackStep0(Thing *t) {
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            AlphaHunter_ChangeAction(t, 1, 2);
        }
        break;
    }
}

/* Action 3 (hurt): marks its enemy set as hit and runs the current step.
   File 1 only. */
void AlphaHunter_RunHurtAction(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    jtbl_006DAEB0[t->act[1]](t);
}

/* Plays motion 9, or one of motions 6 to 8 at random, then goes for a target in range or goes back to idling or
   roaming.
   File 1 only. */
void AlphaHunter_Flinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        AlphaHunter_ChangeMotion(
            t, t->hitWhere != 0 ? 9 : random_number(1) % 3 + 6);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (Enemy_PickTarget(t, 0xFA)) {
                AlphaHunter_ChooseNextAction(t);
            } else {
                AlphaHunter_StartIdleOrRoam(t);
            }
        }
        break;
    }
}

/* Plays reaction motion 0xC or 0xD, then moves the actor to action 4 with a step picked by its health and
   posture.
   Both games. */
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            if (t->hp <= 0) {
                if (t->posture == 1) {
                    AlphaHunter_ChangeAction(t, 4, 2);
                } else {
                    AlphaHunter_ChangeAction(t, 4, 0);
                }
            } else {
                if (t->posture == 1) {
                    AlphaHunter_ChangeAction(t, 4, 3);
                } else {
                    AlphaHunter_ChangeAction(t, 4, 1);
                }
            }
        }
        break;
    }
}

/* Plays reaction motion 0x1E or 0x1D, then moves the actor to action 4 with a step picked by its set record and
   posture.
   File 1 only. */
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            if (gEnemySets[t->set].staysDead == 1) {
                AlphaHunter_ChangeAction(t, 4, 4);
            } else if (t->posture == 1) {
                AlphaHunter_ChangeAction(t, 4, 2);
            } else {
                AlphaHunter_ChangeAction(t, 4, 0);
            }
        }
        break;
    }
}

/* Action 4 (down): runs the current step.
   File 1 only. */
void AlphaHunter_RunDownAction(Thing *t) {
    jtbl_006DAEE0[t->act[1]](t);
}

/* Holds the first frame of motion 0xF until the actor's gEnemySetTimer entry is 0xFF, then restores its health from its
   set record and moves it to action 4, sub-action 1.
   File 1 only. */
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
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        if (gEnemySetTimer[t->set] == 0xFF) {
            gEnemySets[t->set].dead = 0;
            t->hp = *(s16 *)&D_0071A04E[t->set * 0x60];
            *(s16 *)&D_0071A04C[t->set * 0x60] = *(s16 *)&D_0071A04E[t->set * 0x60];
            AlphaHunter_ChangeAction(t, 4, 1);
        }
        break;
    }
}

/* Holds the first frame of motion 0xE until the actor's gEnemySetTimer entry is 0xFF, then restores its health from its
   set record and moves it to action 4, sub-action 3.
   File 1 only. */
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
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        if (gEnemySetTimer[t->set] == 0xFF) {
            gEnemySets[t->set].dead = 0;
            t->hp = *(s16 *)&D_0071A04E[t->set * 0x60];
            *(s16 *)&D_0071A04C[t->set * 0x60] = *(s16 *)&D_0071A04E[t->set * 0x60];
            AlphaHunter_ChangeAction(t, 4, 3);
        }
        break;
    }
}

/* Action 5 (hidden): runs the current step.
   File 1 only. */
void AlphaHunter_RunHiddenAction(Thing *t) {
    jtbl_006DAF00[t->act[1]](t);
}

/* Hides the alpha hunter: invisible, off the floor, and unhittable.
   File 1 only. */
void AlphaHunter_Hide(Thing *t) {
    t->visible = 0; /* not drawn */
    t->moveFlags = 0x1F;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
}

/* Action 7 (entrance): runs the current step.
   File 1 only. */
void AlphaHunter_RunEntranceAction(Thing *t) {
    jtbl_006DAF30[t->act[1]](t);
}

/* Action 10 (reset): runs the current step.
   File 1 only. */
void AlphaHunter_RunResetAction(Thing *t) {
    (&jtbl_23AB48)[t->act[1]](t);
}
