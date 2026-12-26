/* BOTH GAMES | game > enemies > dog > dog_action_dispatchers.c */
/* Cerberus, the zombie dog (enemy type 2): the switchboards of its hurt, down, hidden and attack actions (each runs
   the step the dog is in from its table), and some of their steps: waiting hidden, flinching, falling, idling,
   approaching, turning to its target, running in, and circling.

   The action and step lists are in dog.c's file top.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
#include "dog.h"
#include "enemy_update.h"
#include "gamma_hunter_f1.h"
#include "regis_licker.h"
#include "game_enemies_dog_decls.h"


/* Action 3, hurt: runs the hurt step the dog is in (gDogHurtSteps). It marks its enemy set as hurt for this frame (a
   mark kept beside the set's dead mark, which the game clears every frame before the enemy runs), and on a step's
   first frame the dog is drawn at full colour.
   Runs every frame while the dog is hurt.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, Dog_RunHurtActionF2.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_RunHurtAction(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    gDogHurtSteps[t->act[1]](t);
}

/* Action 4, down: runs the down step the dog is in (gDogDownSteps). On a step's first frame the dog is drawn at full
   colour.
   Runs every frame while the dog is down.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, Dog_RunDownActionF2.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_RunDownAction(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    gDogDownSteps[t->act[1]](t);
}

/* Action 5, hidden: runs the hidden step the dog is in (gDogHiddenSteps). Nothing can hit it, and players' and
   partners' aim skips it (three of its enemy marks). On a step's first frame its colour is set back to full, ready for
   when it shows itself.
   Runs every frame while the dog is hidden.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, Dog_RunHiddenActionF2.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_RunHiddenAction(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x301;
    if (t->act[2] == 0) {
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    gDogHiddenSteps[t->act[1]](t);
}
s32 get_first_room_owner(s32 room);
void Enemy_SendChangedMessage(Thing *t, s32 a);
extern u8 D_0071A05A[];

void Dog_StartAction(Thing *t, s32 act, s32 step);
void Dog_ChangeMotion(Thing *t, s32 motion, f32 start);
void Dog_StartDown(Thing *t);

/* Action 5, step 0: the dog waits, unseen, for its enemy set to be let loose.

   Pieces:
     0  hide the dog
     1  only the machine that runs the room decides: when the set is released, its hidden step is kept as 2 (step 1
        plus 1), the other players are told (message 50, the hidden step) and the dog runs in (action 5, step 1)
   Each frame walls do not stop it, nothing can hit it, it is not put on the floor and its animation does not move it.
   Runs every frame of the step; you see nothing until the dog appears.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, Dog_WaitForSignalStepF2.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_WaitForSignalStep(Thing *t) {
    t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        break;
    case 1:
        if (gGame.playerNo == get_first_room_owner(t->room)) {
            if (gEnemySets[t->set].released != 0) {
                t->unkC2B = 2;
                D_0071A05A[t->set * 0x60] = 2;
                Enemy_SendChangedMessage(t, 0x32);
                Dog_StartAction(t, 5, 1);
            }
        }
        break;
    }
}

/* Action 3, step 0: the dog flinches from a hit, with one of three flinch animations (0x1C, 0x1D or 0x1E, picked at
   random by Dog_PickStepVariant). When it ends, Dog_ChooseAfterHit decides what follows.
   Runs every frame of the step; you see the dog flinch when you hit it.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, Dog_FlinchF2.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_Flinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(t, t->act[3] + 0x1C, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Dog_ChooseAfterHit(t);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/dog/dog_f2.c. */
/* Action 4, step 0: the dog falls down (animation 0x26, its fall, once), then lies there or, dead, fades away
   (Dog_StartDown).
   Nothing can hit it or aim at it meanwhile.
   Runs every frame of the step; you see the dog fall.
   Name: worked out from what it does.

   How the games differ: File 2 builds its own copy, in dog_f2.c, which plays animation 0x22.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_PlayFallMotion(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(t, VER(0x26, 0x22), 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Dog_StartDown(t);
        }
        break;
    }
}

extern f32 gEnemySpeeds[][3];

/* Action 2, attacking: runs the attack step the dog is in (gDogAttackSteps). On a step's first frame the dog is drawn
   at full colour.
   Runs every frame while the dog attacks.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_Attack(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    gDogAttackSteps[t->act[1]](t);
}

/* Action 1, step 0: the dog idles.

   What the player sees: the dog stands about in one of two idle animations (the variant) until it spots someone. In:
   t, the dog. Out: nothing.

   Pieces:
     0  start the idle animation: animation 0 or 1, as the variant (the version of the step picked at random) says
     1  each time the animation ends, count its timer down; at 0 pick a calm step again (Dog_PickIdleStep). While it
        plays, once its interest in someone reaches 250 (of 8191; Enemy_PickTarget's interest limit, not a distance)
        the dog reacts (Dog_StartReactToTarget)
     5  (a dog that was roaming) play animation 0x10 first
     6  when that ends, back to piece 0
   Each frame its head looks straight ahead.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_IdleStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(t, t->act[3], 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (--t->timer1 <= 0) {
                Dog_PickIdleStep(t);
            }
        } else if (Enemy_PickTarget(t, 250)) {
            Dog_StartReactToTarget(t);
        }
        break;
    case 5:
        t->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(t, 0x10, 0.0f);
        break;
    case 6:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
    Dog_UpdateHeadTrack(t, 0);
}


/* Action 1, step 7: the dog moves toward its target with animation 7, turning to it by up to 91 (0x5B) 65536ths of a
   turn a frame (about half a degree). It chooses again when its timer runs out or the target is more than 500 game
   units away. Without a target it does nothing.
   Runs every frame of the step; you see the dog come at you. Distances are game units; angles 0x10000 to a full turn.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_ApproachTargetStep(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++; /* on to the next piece */
            Dog_ChangeMotion(t, 7, 0.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            break;
        case 1:
            if (--t->timer1 < 0) {
                Dog_ChooseNextAction(t);
            } else if (t->targetDist > 500.0f) {
                Dog_ChooseNextAction(t);
            } else {
                t->rot[1] += S16_ClampAbs(t->targetAngle, 0x5B);
            }
            /* move the animation on by one frame */
            Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow][0]);
            break;
        }
    }
}

/* Action 1, step 12: the dog turns on the spot to face its target (animation 0x13, its turn).

   Pieces:
     0  start the turn; the turn per frame is the angle to the target spread over 23 frames
     1  turn between frames 6 and 30 of the animation. From frame 34 go on to the step it keeps to go to next: an
        attack step (action 2) when its "attack next" timer is set, else a moving step (action 1)
   Each frame its head looks straight ahead. Without a target it does nothing.
   Runs every frame of the step; you see the dog turn to face you.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_TurnToTargetStep(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++; /* on to the next piece */
            Dog_ChangeMotion(t, 0x13, 0.0f);
            t->turnStep = t->targetAngle / 0x17 * gFrameStep;
            break;
        case 1:
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
            if (t->layers[0].frame >= 34.0f) {
                if (t->timer0 != 0) {
                    Dog_StartAction(t, 2, t->act[3]);
                } else {
                    Dog_StartAction(t, 1, t->act[3]);
                }
            } else if (t->layers[0].frame > 6.0f && t->layers[0].frame < 30.0f) {
                t->rot[1] += t->turnStep;
            }
            break;
        }
        Dog_UpdateHeadTrack(t, 0);
    }
}
extern f32 gEnemySpeedsColumn1[][3];

/* Action 5, step 1: the dog runs in (the name's "wake up" is the dog coming out of hiding).

   What the player sees: the dog appears and runs (animation 8) for as many seconds as its first set-up value says,
   then joins the fight. In: t, the dog. Out: nothing.

   Pieces:
     0  show it and start running; its timer gets those seconds, 30 frames each
     1  run until the timer runs out; then it is no longer hidden (hidden step 0), the other players are told (message
        50) and it chooses its next action
   Each frame walls do not stop it and nothing can hit it.
   Name: worked out from what it does.

   How the games differ: File 2's running animation is 7.

   Games: Both games.
   Versions: Japanese. */
void Dog_WakeUpStep(Thing *t) {
    t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Dog_ChangeMotion(t, VER(8, 7), 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->timer1 = t->params[0] * 60 / gFrameStep;
        break;
    case 1:
        if (--t->timer1 < 0) {
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 0;
            D_0071A05A[t->set * 0x60] = 0;
            Enemy_SendChangedMessage(t, 0x32);
            Dog_ChooseNextAction(t);
        }
        /* play the run at its speed row's speed */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeedsColumn1[t->speedRow][0]);
        break;
    }
}

/* Action 1, step 9: the dog circles its target with animation 6.

   It keeps the target a quarter turn to one side (the side the variant gives) and steers by up to 91 (0x5B) 65536ths
   of a turn a frame (about half a degree). It chooses again when its timer runs out or the target is more than 800
   game units away. Its head looks at the target. Without a target it does nothing.
   Runs every frame of the step; you see the dog circle round you. Distances are game units.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_CircleTargetStep(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++; /* on to the next piece */
            Dog_ChangeMotion(t, 6, 0.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            if (t->act[3] != 0) {
                t->turnStep = 0x4000;
            } else {
                t->turnStep = -0x4000;
            }
            break;
        case 1:
            if (--t->timer1 < 0) {
                Dog_ChooseNextAction(t);
            } else if (t->targetDist > 800.0f) {
                Dog_ChooseNextAction(t);
            } else {
                t->rot[1] += S16_ClampAbs(t->targetAngle + t->turnStep, 0x5B);
            }
            /* move the animation on by one frame */
            Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow][0]);
            break;
        }
        Dog_UpdateHeadTrack(t, 1);
    }
}
