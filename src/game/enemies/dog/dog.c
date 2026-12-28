/* BOTH GAMES | game > enemies > dog > dog.c */
/* Cerberus, the zombie dog (enemy type 2): most of the steps it runs while it moves, attacks, is hurt and lies down,
   and the functions that start an action.

   How to read it: every enemy keeps what it is doing in act[0..3] (docs/GLOSSARY.md, "action"). act[0] is its action,
   act[1] the step of that action, act[2] the piece of that step (where it is inside it), act[3] a spare number (a
   variant, or the step to go to next). File 1's tables (step_tables_f1.c):
     action 0  set-up (Dog_Setup)
     action 1  moving: 0 idle, 1 roam, 2 play animation 0x12 then go on, 3 react to a target it has just found,
               4 chase, 5 rush at the target, 6 play animation 0xD then go on, 7 approach the target, 8 play
               animation 0xB then choose, 9 circle the target, 10 and 11 watch the target, 12 turn to the target,
               13 and 14 empty, 15 glide to the pose another player's machine sent
     action 2  attacking: 0 leap, 1 lunge and grab, 2 bite a held character
     action 3  hurt: 0 flinch, 1 thrown back, 2 recoil, 3 fall down, 4 knocked through the air, 5 tumble off a ledge
     action 4  down: 0 fall, 1 lie and twitch, 2 get up, 3 and 4 go down, 5 fade away (dead)
     action 5  hidden: 0 wait for its set, 1 run in, 2 wait out a delay, 3 drop in, 4 rest in ambush, 5 come back
               after dying
   File 2 has fewer steps in actions 1 to 3 and numbers them its own way (step_tables_f2.c).

   Words used: animations are known by their number, written 0x... (in hexadecimal, counting in sixteens) as the game
   stores them; the list above and each step's comment say what they show. Message 50 (0x32) tells the other players'
   machines the dog's hidden step (the step of action 5 it waits in, plus one). Timers count frames at 30 a second; a
   count written N / gFrameStep (the frame step, 2 in play) is N 60ths of a second.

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
#include "effect.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "talkcond.h"
#include "zone.h"
#include "task.h"
#include "dog.h"
#include "enemy_update.h"
#include "gamma_hunter.h"
#include "gamma_hunter_f1.h"
#include "regis_licker.h"
#include "game_enemies_dog_decls.h"
#include "game_enemies_licker_decls.h"

void Dog_ChangeMotion(Thing *t, s32 motion, f32 start);
void Dog_StartAction(Thing *t, s32 act, s32 step);
void Dog_StartDown(Thing *t);
void Dog_StartStepTimers(Thing *t);
void Enemy_SendChangedMessage(Thing *t, s32 a);

/* Action 1, moving: runs the step the dog is in. Once a frame it notes which players it can see; in steps 4 to 12 it
   also picks its target. On a step's first frame it is drawn at full colour. While idle, roaming or about to react
   (steps 0 to 3) it may drip blood.
   Runs every frame while the dog moves about; you see it idle, roam, chase or circle.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, Dog_RunMoveActionF2.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_RunMoveAction(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x11);
    if (t->act[1] >= 4 && t->act[1] < 13) {
        Enemy_PickTarget(t, 250);
    }
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    gDogMoveSteps[t->act[1]](t);
    if (t->act[1] >= 0 && t->act[1] < 4) {
        Enemy_DripBlood(t, &t->unkC37);
    }
}

/* Action 1, step 2: the dog plays animation 0x12 once then goes on to the step it keeps to go to
   next. Dog_StartReactToTarget sends a dog here first when it was in animation 0x11.
   Runs every frame of the step; you see the dog play that move before it reacts to the one it has spotted.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_MoveStep2(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(t, 0x12, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Dog_StartAction(t, 1, t->act[3]);
        }
        break;
    }
}

/* Action 1, step 3 (step 2 in File 2's table): the dog has just found a target. It plays animation 4 once (piece 0
   starts it, piece 1 waits for its end), then chooses what to do next (Dog_ChooseNextAction).
   Runs every frame of the step; you see the dog react when it spots you.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Dog_ReactToTargetStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(t, 4, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Dog_ChooseNextAction(t);
        }
        break;
    }
}

/* Action 1, step 6: the dog plays animation 0xD once, at the animation speed its row of the enemy speed table gives,
   then goes on to the step it keeps to go to next.
   Runs every frame of the step; you see the dog play that one move before it carries on.
   Name: worked out from what it does.

   How the games differ: File 2 plays animation 0xB.

   Games: Both games.
   Versions: Japanese. */
void Dog_MoveStep6(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(t, VER(0xD, 0xB), 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeedsColumn1[t->speedRow].x) > 0) {
            Dog_StartAction(t, 1, t->act[3]);
        }
        break;
    }
}

/* Action 1, step 8: with a target, the dog plays animation 0xB once, then chooses what to do next. Without a target it
   does nothing.
   Runs every frame of the step; you see the dog play that move, then come at you.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_MoveStep8(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++; /* on to the next piece */
            Dog_ChangeMotion(t, 0xB, 0.0f);
            break;
        case 1:
            if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
                Dog_ChooseNextAction(t);
            }
            break;
        }
    }
}

/* Action 1, step 10: the dog stands and watches its target, its head turned to it (animation 2). Each time the
   animation ends it counts down its timer (1 to 3 rounds, set by Dog_StartStepTimers). When the count runs out, or the
   target is more than a quarter turn to the side, it chooses what to do next.
   Runs every frame of the step; you see the dog stand and stare at you.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_WatchTargetStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(t, 2, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            s16 n = t->timer1 - 1;

            t->timer1 = n;
            if (n <= 0) {
                Dog_ChooseNextAction(t);
            } else if (t->targetAngle > 0x4000 || t->targetAngle < -0x4000) {
                Dog_ChooseNextAction(t);
            }
        }
        break;
    }
    Dog_UpdateHeadTrack(t, 1);
}

/* Action 1, step 11: the same as step 10 with animation 3. It counts a round each time the animation loops back to
   its start (the animation code answers 2 for that).
   Runs every frame of the step; you see the dog stand and stare at you.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_WatchTargetLoopStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(t, 3, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            s16 n = t->timer1 - 1;

            t->timer1 = n;
            if (n <= 0) {
                Dog_ChooseNextAction(t);
            } else if (t->targetAngle > 0x4000 || t->targetAngle < -0x4000) {
                Dog_ChooseNextAction(t);
            }
        }
        break;
    }
    Dog_UpdateHeadTrack(t, 1);
}

/* Action 1, step 13: does nothing.
   Runs every frame of the step.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_EmptyMoveStep13(void) {
}

/* Action 1, step 14: does nothing.
   Runs every frame of the step.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_EmptyMoveStep14(void) {
}

/* Action 2, step 1: the dog lunges at its target to grab it.

   What the player sees: the dog springs forward with a sound (sound 0x12 of its sound set). If it gets hold of the
   character it goes on to bite them (action 2, step 2); if not, it recovers and chooses again. In: t, the dog. Out:
   nothing. Without a target it does nothing.

   Pieces:
     0  start the lunge (animation 0x16); its bite can hurt (it is no longer kept from touching things) and its sound
        plays
     1  the lunge. When the animation ends its bite stops hurting; if it got hold of a player or partner first (its
        grab answer is 1, "holding") and takes them as its target, on to the bite (action 2, step 2)
     2  start the recovery (animation 0x17)
     3  when that ends, choose the next action
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_LungeAndGrabStep(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++; /* on to the next piece */
            Dog_ChangeMotion(t, 0x16, 0.0f);
            t->contactFlags &= 0xFE;
            Sound_StartFromBank(t, 0x12, 1);
            break;
        case 1:
            if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
                t->act[2]++; /* on to the next piece */
                t->contactFlags |= 1;
            } else if (t->grabAnswer == 1) {
                if (Enemy_TakeTouchedAsTarget(t)) {
                    Dog_StartAction(t, 2, 2);
                }
            }
            break;
        case 2:
            t->act[2]++; /* on to the next piece */
            Dog_ChangeMotion(t, 0x17, 0.0f);
            break;
        case 3:
            if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
                Dog_ChooseNextAction(t);
            }
            break;
        }
    }
}

/* Action 3, step 1: a hit throws the dog back. It turns to face its attacker (Enemy_GetBearingToPlayer gives the
   direction from the dog to them) and plays animation 0x1F (thrown back) once.
   Then a dog on a slope (tilted) tumbles off the ledge (action 3, step 5); on level ground it goes down
   (Dog_StartDown).
   Runs every frame of the step; you see the dog knocked back by your shot.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_ThrowBackStep(Thing *t) {
    Thing *attacker = t->attacker;

    if (attacker != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++; /* on to the next piece */
            Dog_ChangeMotion(t, 0x1F, 0.0f);
            t->rot[1] = Enemy_GetBearingToPlayer(t, (s8)attacker->kind);
            break;
        case 1:
            if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
                if (t->rot[0] != 0) {
                    Dog_StartAction(t, 3, 5);
                } else {
                    Dog_StartDown(t);
                }
            }
            break;
        }
    }
}

/* Action 3, step 2: the dog recoils from a hit (animation 0x20, its recoil, once), then Dog_ChooseAfterHit decides:
   back to the fight, or down.
   Runs every frame of the step; you see the dog recoil from your shot.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, Dog_RecoilStepF2.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_RecoilStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(t, 0x20, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Dog_ChooseAfterHit(t);
        }
        break;
    }
}

/* Action 3, step 3: the dog falls over (animation 0x21, its fall, once). On a slope it then tumbles off the ledge
   (action 3, step 5); on level ground it goes down (Dog_StartDown).
   Runs every frame of the step; you see the dog fall over.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, Dog_FallDownStepF2.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_FallDownStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(t, 0x21, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->rot[0] != 0) {
                Dog_StartAction(t, 3, 5);
            } else {
                Dog_StartDown(t);
            }
        }
        break;
    }
}

/* Action 4, step 2: the dog gets back up (animation 0x28).

   What the player sees: a dog that was lying down stands again. One that had no health left comes back with full
   health. In: t, the dog. Out: nothing.

   Pieces:
     0  start getting up; its set's wait timer is switched off (255, "off"), its knock-down count and its set's
        "down" mark are cleared
     1  when the animation ends: with the target more than about 30 degrees to the side, turn to it first (step 12,
        then step 10); else watch it (step 10)
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_GetUpStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(t, 0x28, 0.0f);
        gEnemySetTimer[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->targetAngle > 0x1555 || t->targetAngle < -0x1555) {
                t->timer3 = 0;
                Dog_StartAction(t, 1, 0xC);
                t->act[3] = 0xA;
            } else {
                Dog_StartAction(t, 1, 0xA);
            }
        }
        break;
    }
}

/* Action 4, step 3: the dog goes down (animation 0x29, dropping to the ground, once). Nothing can hit it meanwhile.
   Then it lies there or, dead, fades away (Dog_StartDown).
   Runs every frame of the step; you see the dog drop to the ground.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_DownStep3(Thing *t) {
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(t, 0x29, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Dog_StartDown(t);
        }
        break;
    }
}

/* Action 4, step 4: the same as step 3 with animation 0x2A, another drop to the ground.
   Runs every frame of the step; you see the dog drop to the ground.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_DownStep4(Thing *t) {
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(t, 0x2A, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Dog_StartDown(t);
        }
        break;
    }
}

/* Action 4, step 5: a dead dog fades out over one second.

   What the player sees: the body grows fainter and disappears. Nothing can hit it or aim at it meanwhile. In: t, the
   dog. Out: nothing.

   Pieces:
     0  start a one-second count (60 / frame step frames, 30 at the normal 30 a second, kept in two timers); its
        health is 0
     1  each frame its colour and see-through level drop with the count. At the end it goes hidden (action 5, step 5,
        where it waits to come back); its hidden step is kept as 6 (step 5 plus 1) for the set and the other players
        are told (message 50)
   Every frame the animation is held still on its frame (a speed of 0).
   Runs every frame of the step.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_FadeAwayStep(Thing *t) {
    s16 frames;
    u8 level;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        frames = 60 / gFrameStep;
        t->timer0 = frames; /* the whole count, to work out how much is left */
        t->timer1 = frames;
        t->hp = 0; /* no health left */
        break;
    case 1:
        if (--t->timer1 <= 0) {
            Dog_StartAction(t, 5, 5);
            t->hiddenStep = 6;
            gEnemySets[t->set].hiddenStep = 6;
            Enemy_SendChangedMessage(t, 0x32);
        } else {
            level = t->timer1 * 255 / t->timer0;
            t->color[3] = t->color[0] = t->color[1] = t->color[2] = level;
        }
        break;
    }
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: the animation is held still on its frame */
}

/* Starts action 1 with a calm step: idling (step 0) 7 times in 10, else roaming (step 1). A dog that was roaming and
   goes to idle starts at the idle step's piece 5, which plays animation 0x10 first.
   Called when the dog calms down.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, Dog_PickIdleStepF2.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_PickIdleStep(Thing *t) {
    u16 r;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    r = random_number(1);
    if ((u32)(r % 10) < 7) {
        t->nextStep = 0;
        if (t->act[1] == 1) {
            t->act[2] = 5;
        }
    } else {
        t->nextStep = 1;
    }
    t->act[1] = t->nextStep;
    Dog_StartStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Starts action 1, step 3: the dog reacts to the target it has just found. From animation 0x11 it plays step 2
   first, which then goes on to step 3.
   Called the moment the dog spots a target.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_StartReactToTarget(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = 1;
    t->act[1] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->motion == 0x11) {
        t->act[1] = 2;
        t->act[3] = 3;
    }
    Dog_StartStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Decides what follows a hit. With no health left, or its knock-down count at 1000 or more, the dog goes down: after a
   recoil (step 2) it falls (action 3, step 3); after a flinch (step 0) it goes down at once (action 4, step 3); after
   any other step nothing starts. Otherwise it rushes at its target (action 1, step 5).
   Called when a hurt animation ends.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, Dog_ChooseAfterHitF2.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_ChooseAfterHit(Thing *t) {
    if (t->hp <= 0 || t->knockDown >= 1000) {
        if (t->hp < 0) {
            t->hp = 0; /* no health left */
        }
        if (t->act[1] == 2) {
            Dog_StartAction(t, 3, 3);
        } else if (t->act[1] == 0) {
            Dog_StartAction(t, 4, 3);
        }
    } else {
        Dog_StartAction(t, 1, 5);
    }
}

/* Picks the variant (which version of the step; kept with the step) of a step that has one: idling (action 1, step 0)
   picks one of two idle animations at random; circling (step 9) and step 13 pick the side the target is on (1 when its
   angle is below 0, else 0); a flinch (action 3, step 0) picks one of three at random.
   Called each time the dog starts a step.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, Dog_PickStepVariantF2.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_PickStepVariant(Thing *t) {
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        case 0:
            t->act[3] = random_number(1) & 1;
            break;
        case 9:
            if (t->targetAngle < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        case 0xD:
            if (t->targetAngle < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        }
    } else if (t->act[0] == 3) {
        if (t->act[1] == 0) {
            t->act[3] = random_number(1) % 3;
        }
    }
}

/* Sets the timers a new step starts with, then picks the step's variant. Called each time the dog starts a step.

   Timer1 is how long the step lasts, in frames or in animation rounds. Lying down (action 4, step 1) lasts a time by
   the difficulty; a dead dog lies with no end (-1).
   Name: worked out from what it does.

   How the games differ: the step numbers differ. File 1: roam, approach and circle (steps 1, 7, 9) 2 to 5 seconds; turn
   to the target (12) the same, and its second timer takes the value of its fourth; chase and rush (4, 5) 2 to 10
   seconds; idle and watch (0, 10, 11) 1 to 3 rounds. File 2: idle and wait (0, 6) 1 or 2 rounds; roam (1) 2 to 5
   seconds; steps 3 and 4 2 to 10 seconds.

   Games: Both games.
   Versions: Japanese. */
void Dog_StartStepTimers(Thing *t) {
    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
#ifdef VERSION_F2
        case 0:
        case 6:
            t->timer1 = (random_number(1) & 1) + 1;
            break;
        case 1:
            t->timer1 = (random_number(1) % 180 + 120) / gFrameStep;
            break;
        case 3:
        case 4:
            t->timer1 = (random_number(1) % 480 + 120) / gFrameStep;
            break;
#else
        case 1:
        case 7:
        case 9:
            t->timer1 = (random_number(1) % 180 + 120) / gFrameStep;
            break;
        case 12:
            t->timer1 = (random_number(1) % 180 + 120) / gFrameStep;
            *(s16 *)t->unkC = t->timer3;
            break;
        case 4:
        case 5:
            t->timer1 = (random_number(1) % 480 + 120) / gFrameStep;
            break;
        case 0:
        case 10:
        case 11:
            t->timer1 = random_number(1) % 3 + 1;
            break;
#endif
        }
        break;
    case 4:
        if (t->act[1] == 1) {
            if (t->hp > 0) {
                t->timer1 = Enemy_RollWaitByDifficulty(t, t->unkC2A);
            } else {
                t->timer1 = -1;
            }
        }
        break;
    }
#ifdef VERSION_F2
    Dog_PickStepVariantF2(t);
#else
    Dog_PickStepVariant(t);
#endif
}

/* Starts a jump or a fall: keeps the dog's upward speed and the pull down (one game unit a frame, times the frame
   step: 2 a frame in play) and sets its timer to the time it takes to come down the given height, counted in 60ths of
   a second (the frames it takes, times the frame step). Never less than 1.
   Called when the dog leaps, is knocked into the air or drops in. Heights are game units.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Dog_StartJumpTimer(Thing *t, f32 height, f32 speed) {
    f32 accel = (f32)(u32)gFrameStep;

    t->pushB.unk6 = speed;
    t->unkD0 = accel;
    t->timer1 = gFrameStep * (s16)(s32)((speed + Math_SafeSqrt(speed * speed + 2.0f * accel * height)) / accel);
    if (t->timer1 == 0) {
        t->timer1 = 1;
    }
}
