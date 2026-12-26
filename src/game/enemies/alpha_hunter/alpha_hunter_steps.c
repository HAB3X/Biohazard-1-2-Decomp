/* BOTH GAMES | game > enemies > alpha hunter > alpha_hunter_steps.c */
/* The alpha hunter, MA-124 (enemy type 22), both games: steps of its move, turn, hurt and down actions (idling, the
   end of a turn, recoil, getting up, being knocked down) and the choice of the hurt and down steps.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count frames, 30 a second in play. Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "alpha_hunter.h"
#include "actor_step.h"
#include "enemy_update.h"
#include "gamma_hunter_f1.h"
#include "gamma_hunter.h"
#include "regis_licker.h"
#ifdef VERSION_F2
#define AlphaHunter_ChangeMotion \
    AlphaHunter_ChangeMotionF2
#endif
void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
void Enemy_UpdateChaseGoal(Thing *t, s32 a);
void AlphaHunter_TurnTowardPoint(Thing *t, void *pos, s32 limit);
u8 Enemy_TurnBy(Actor *t, s16 diff, s16 step);

/* Action 1, step 10: the hunter waits and watches. It starts motion 0x18 (its second idle motion) with a random wait
   (Enemy_RandomWaitFrames), then idles and watches for a target (AlphaHunter_IdleWatchForTarget: a target within 250
   game units makes it give chase after a short reaction wait), and drips blood now and then (Enemy_DripBlood).
   What the player sees: the hunter standing about, then turning on a player who comes near.
   Runs every frame it is in that step.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_WaitAndWatch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer1 = Enemy_RandomWaitFrames();
        AlphaHunter_ChangeMotion(t, 0x18);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        AlphaHunter_IdleWatchForTarget(t);
        Enemy_DripBlood(t, &t->pickup);
        break;
    }
}

/* Action 1, step 5: the hunter runs after its target. It starts motion 2 and each frame keeps its chase goal on the
   target, turns toward that goal (up to 0x200, about 3 degrees, a frame) and drips blood now and then. Nothing here
   ends the step; another step's choice takes it on.
   Runs every frame it is in that step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_RunAfterTarget(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Enemy_UpdateChaseGoal(t, 0);
        AlphaHunter_ChangeMotion(t, 2);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Enemy_UpdateChaseGoal(t, 1);
        AlphaHunter_TurnTowardPoint(t, t->goalPos, 0x200);
        Enemy_DripBlood(t, &t->pickup);
        break;
    }
}

/* Action 1, step 9: plays motion 6 (one of its flinch motions), dripping blood now and then, and chooses its next
   action when the motion ends.
   Runs every frame it is in that step.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_PlayMotion6ThenChoose(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        AlphaHunter_ChangeMotion(t, 6);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            AlphaHunter_ChooseNextAction(t);
        }
        Enemy_DripBlood(t, &t->pickup);
        break;
    }
}

/* Action 2, step 2: the attack the alpha hunter picks at 200 game units when it or its target is low on health. It
   swings (animation 0x14), turning to follow its target (up to 0x200, about 3 degrees, a frame) for the first 128
   frames of the animation (about 4.3 seconds at 30 frames a second), and chooses its next action when the swing ends.
   It takes part in hits and collision only during the swing: its "left out of hits and collision" switch (value 1 of
   its contactFlags byte; the code writes that byte under an older name, parts[33]) is off at the start and on again at
   the end.

   Runs every frame of that attack; you see the hunter swing while it keeps turning to you.

   How the games differ: File 2 has its own, AlphaHunter_TrackingAttackF2.

   Name: worked out from what it does (it turns to follow the target).
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_TrackingAttack(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->parts[33] &= 0xFE;
        AlphaHunter_ChangeMotion(t, 0x14);
        break;
    case 1:
        if (t->layers[0].frame <= 128.0f) {
            Enemy_TurnBy(&t->actor, t->targetAngle, 0x200);
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->parts[33] |= 1;
            AlphaHunter_ChooseNextAction(t);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/alpha_hunter/alpha_hunter_steps_f2.c. */
/* Action 3 (hurt), step 8: the hunter recoils, then dies or goes back to the chase. The recoil motion depends on what
   AlphaHunter_StaggerFromHit noted in timer2: motion 0xA when it was 1 (a wall ahead), else 0xB. When the motion
   ends: with no health left it lies dead (action 4, step 0, whatever its pose), else it chases its target again.
   Runs every frame it is in that step.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in alpha_hunter_steps_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_RecoilThenRecoverOrDie(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        AlphaHunter_ChangeMotion(
            t, t->timer2 == 1 ? 0xA : 0xB);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            if (t->hp <= 0) {
                AlphaHunter_ChangeAction(t, 4, 0);
            } else {
                AlphaHunter_StartChase(t);
            }
        }
        break;
    }
}

/* Action 4, step 1: the hunter gets up from pose 2. It notes pose 2, switches its enemy set's wait timer off (0xFF),
   clears its knock-down count, and starts motion 0xF and at once the getting-up motion 0x10 over it. When that ends
   it notes it stands (posture 0) and goes back to idling (action 1, step 0). Every frame players' aim skips it
   (enemyFlags 1) and nothing can hit it (move switch 4).
   What the player sees: the hunter climbing back to its feet.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_GetUpPosture2(Thing *t) {
    t->enemyFlags |= 1;
    t->moveFlags = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 2;
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        AlphaHunter_ChangeMotion(t, 0xF);
        AlphaHunter_ChangeMotion(t, 0x10);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->posture = 0;
            AlphaHunter_ChangeAction(t, 1, 0);
        }
        break;
    }
}

/* Action 4, step 3: the hunter gets up from pose 1. It notes pose 1, switches its enemy set's wait timer off (0xFF),
   clears its knock-down count, and starts motion 0xE and at once the getting-up motion 0x11 over it. When that ends
   it notes it stands (posture 0) and goes back to idling (action 1, step 0). Every frame players' aim skips it
   (enemyFlags 1) and nothing can hit it (move switch 4).
   What the player sees: the hunter climbing back to its feet.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_GetUpPosture1(Thing *t) {
    t->enemyFlags |= 1;
    t->moveFlags = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 1;
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        AlphaHunter_ChangeMotion(t, 0xE);
        AlphaHunter_ChangeMotion(t, 0x11);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->posture = 0;
            AlphaHunter_ChangeAction(t, 1, 0);
        }
        break;
    }
}

/* Action 3, step 5: the hunter is knocked down (motion 0x1D); players' aim skips it. When the motion ends: if its
   enemy set's respawn value is 1 ("fade out and come back later at one of the room's respawn points") it fades out to
   come back elsewhere (action 4, step 4); otherwise it lies down in pose 1 (action 4, step 2).
   Runs every frame it is in that step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_KnockedDown(Thing *t) {
    t->enemyFlags |= 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        AlphaHunter_ChangeMotion(t, 0x1D);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (gEnemySets[t->set].respawn == 1) {
                AlphaHunter_ChangeAction(t, 4, 4);
            } else {
                AlphaHunter_ChangeAction(t, 4, 2);
            }
        }
        break;
    }
}

/* Puts the hunter in the hurt action (action 3) for an ordinary hit; AlphaHunter_TakeHit calls it when a hit lands.
   In the air (noFloor: not on the floor): step 3, hop away. Else by the hit's strength: 0 step 0, flinch; 1 step 1,
   stagger; 2 step 2, fall then get up, with posture 2, or 1 when the hit landed in the one special place the game
   marks (hitWhere). Returns 1 for that last case (strength 2), else 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 AlphaHunter_StartHurt(Thing *t) {
    s32 r;

    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    r = 0;
    if (t->noFloor != 0) {
        t->act[1] = 3;
    } else {
        switch (t->hitStrength) {
        case 0:
            t->act[1] = 0;
            break;
        case 1:
            t->act[1] = 1;
            break;
        case 2:
            t->act[1] = 2;
            if (t->hitWhere == 0) {
                t->posture = 2;
            } else {
                t->posture = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* Puts the hunter in the down action (action 4); AlphaHunter_TakeHit calls it. The step it starts at:
     - in pose 1: alive, get up (step 3); dead, fade out and come back elsewhere (step 4) when its enemy set's respawn
       value is 1, else lie dead (step 2)
     - otherwise: alive, get up (step 1); dead, step 4 likewise, else lie dead (step 0)
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_StartDown(Thing *t) {
    t->act[0] = 4;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->posture == 1) {
        if (t->hp <= 0) {
            if (gEnemySets[t->set].respawn == 1) {
                t->act[1] = 4;
            } else {
                t->act[1] = 2;
            }
        } else {
            t->act[1] = 3;
        }
    } else {
        if (t->hp <= 0) {
            if (gEnemySets[t->set].respawn == 1) {
                t->act[1] = 4;
            } else {
                t->act[1] = 0;
            }
        } else {
            t->act[1] = 1;
        }
    }
}

/* Action 1, step 0: the hunter idles. It sets a random wait (Enemy_RandomWaitFrames) and starts one of its two idle
   motions at random (0 or 0x18); then each frame it idles and watches for a target (AlphaHunter_IdleWatchForTarget:
   a target within 250 game units makes it give chase after a short reaction wait) and drips blood now and then.
   Runs every frame it is in that step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_Idle(Thing *t) {
    u16 r;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer1 = Enemy_RandomWaitFrames();
        r = random_number(1);
        AlphaHunter_ChangeMotion(t, (r & 1) ? 0 : 0x18);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        AlphaHunter_IdleWatchForTarget(t);
        Enemy_DripBlood(t, &t->pickup);
        break;
    }
}
