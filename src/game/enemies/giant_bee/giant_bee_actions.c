/* BOTH GAMES | game > enemies > giant bee > giant_bee_actions.c */
/* The giant bee (enemy type 6): the helpers its steps share in both games. They start its motions and actions, set a
   step's timers, turn it, and choose its hurt step, its attack and its next flight.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "enemy_ai.h"
#include "enemy_update.h"
#include "game_enemies_giant_bee_decls.h"
#include "avatar_scene_f1_decls.h"
#include "enums/act_giant_bee.h"

s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed); /* > 0: the motion has ended */
void GiantBee_SetStepTimers(Thing *t);
void GiantBee_TurnBy(Thing *t, s16 a);

/* Starts one of the bee's animations (motions), blended from the last one over 10 animation frames: the old motion
   fades into the new. There is no blend while it is set up (action 0), nor in action 1 after motions 5, 9 or 10 or into
   motion 3. A motion that is already playing just moves on one frame.
   When the game runs it: from the bee's steps, whenever it changes what it does. In: t, the bee; motion, which one;
   start, the animation frame to start on. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 2 starts it with Enemy_StartMotionLayers, File 1 with Enemy_StartMotion.

   Games: Both games.
   Versions: Japanese. */
void GiantBee_PlayMotion(Thing *t, s32 motion, f32 start) {
    f32 blend = 10.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        } else if (t->act[0] == GIANT_BEE_ACT_MOVE) {
            if (cur == 9 || cur == 10) {
                blend = 0.0f;
            } else if (cur == 5) {
                blend = 0.0f;
            } else if (motion == 3) {
                blend = 0.0f;
            }
        }
#ifdef VERSION_F2
        Enemy_StartMotionLayers(t, motion, start, blend);
#else
        Enemy_StartMotion(t, motion, start, blend);
#endif
    } else {
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}

#ifndef VERSION_F2
/* Does nothing in the game. In the original it reads the bee's piece and returns; only that read is left.

   When the game runs it: at the end of GiantBee_SetStepTimers. In: t, the bee. Out: nothing.

   match: static and above GiantBee_SetStepTimers, so the caller's values stay out of the first result register.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static void GiantBee_ReadStepOnly(Thing *t) {
    if (t->target != NULL && t->act[0] == GIANT_BEE_ACT_MOVE) {
        /* Code note: an empty test of the piece, kept so it rebuilds exactly. */
        switch (t->act[2]) {
        case 0:
            return;
        }
    }
}

/* Sets the timers a step of action 1 starts with: timer1, its wait, and timer0, the flight heading or side to keep.
   Step 0: a random wait (Enemy_RandomWaitFrames). Step 1: 5 to 15 seconds ((300 to 899) / gFrameStep). Step 4: 30
   frames, 1 second; its heading carries on from the last flight (steps 4, 11, 15) or is its facing. Step 8: a random
   side (0 or 1) for 30 or 60 frames, 1 or 2 seconds. Step 11: its heading only. Step 14: 1.5 to 4 seconds. Steps 15 and
   16: 10, 20 or 30 frames (a third of a second to 1 second). Other actions set no timer.
   When the game runs it: whenever the bee starts a step (GiantBee_StartAction, GiantBee_PickNextMove and others). In:
   t, the bee. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void GiantBee_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    t->timer0 = 0;
    switch (t->act[0]) {
    case GIANT_BEE_ACT_MOVE:
        switch (t->act[1]) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 1:
            t->timer1 = (random_number(1) % 600 + 300) / gFrameStep;
            break;
        case 4:
            if (t->prevAct[0] == 1 && (t->prevAct[1] == 0xB || t->prevAct[1] == 4 || t->prevAct[1] == 0xF)) {
                t->timer0 = t->turnStep;
            } else {
                t->timer0 = t->rot[1];
            }
            t->timer1 = 30;
            break;
        case 8:
            t->timer0 = random_number(1) & 1;
            t->timer1 = (random_number(1) & 0xFFFF) % 2 * 30 + 30;
            break;
        case 14:
            if (t->prevAct[0] == 1 && t->prevAct[1] == 0xF) {
                t->timer0 = t->turnStep;
            } else {
                t->timer0 = t->rot[1];
            }
            t->timer1 = ((random_number(1) % 6 + 3) * 30) / gFrameStep;
            break;
        case 11:
            if (t->prevAct[0] == 1 && t->prevAct[1] == 4) {
                t->timer0 = t->turnStep;
            } else {
                t->timer0 = t->rot[1];
            }
            break;
        case 15:
            t->timer0 = t->turnStep;
            t->timer1 = (random_number(1) % 3 + 1) * 10;
            break;
        case 16:
            t->timer0 = t->turnStep;
            t->timer1 = (random_number(1) % 3 + 1) * 10;
            break;
        }
        break;
    case GIANT_BEE_ACT_ATTACK:
        break;
    case GIANT_BEE_ACT_HURT:
        break;
    case GIANT_BEE_ACT_DOWN:
        break;
    }
    GiantBee_ReadStepOnly(t);
}
#endif

/* A target the bee leaves alone when it is close: in File 1 one with status bits 0x02000178 or in its action 5, in
   File 2 one with status bits 0x8DC8. */
#ifdef VERSION_F2
#define GIANT_BEE_LEAVES_ALONE(p) ((p)->status & 0x8DC8)
#else
#define GIANT_BEE_LEAVES_ALONE(p) (((p)->status & 0x02000178) || (p)->act[0] == 5)
#endif

/* A bee of kind 1 (the kind that stays near one point) picks its next move. With no one holding 250 of its interest it
   hovers (action 1, step 14). It asks the game's shared reaction test
   (Enemy_ChooseAnswerToTarget, still in assembly; view of a full turn,
   0x10000, rule set 0x18, range 400 game units) how the target stands toward it. Answer 4 (close): a dart (action 2,
   step 0) or a sting dive (step 1), even odds, unless the target is in a state it leaves alone (File 1: status bits
   0x02000178 or the target's action 5; File 2: status bits 0x8DC8; what those bits are is not known yet): then it
   hovers. Otherwise it hovers three times in four and swoops past (action 1, step 15) once in four. It tells the other
   players' machines.
   When the game runs it: through GiantBee_ChooseAttack, when a hover runs out of time. In: t, the bee. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GiantBee_PickAttackNearPoint(Thing *t) {
    DrawObjFull *target;
    s32 code;

    if (Enemy_PickTarget(t, 250) == 0) {
        GiantBee_StartAction(t, 1, 0xE);
        return;
    }
    target = t->target;
    /* How the target stands toward the bee (a helper still in assembly). */
    code = (s8)Enemy_ChooseAnswerToTarget(t, 0x10000, 0x18, 400.0f);
    switch (code) {
    case 4:
        if (GIANT_BEE_LEAVES_ALONE(target)) {
            t->act[0] = GIANT_BEE_ACT_MOVE;
            t->act[1] = 0xE;
        } else {
            t->act[0] = GIANT_BEE_ACT_ATTACK;
            if (random_number(1) & 1) {
                t->act[1] = 0;
            } else {
                t->act[1] = 1;
            }
        }
        break;
    case 1:
    case 2:
    case 3:
    default:
        if (random_number(1) & 3) {
            t->act[0] = GIANT_BEE_ACT_MOVE;
            t->act[1] = 0xE;
        } else {
            t->act[0] = GIANT_BEE_ACT_MOVE;
            t->act[1] = 0xF;
        }
        break;
    }
    GiantBee_SetStepTimers(t);
    t->tellOthers = 1; /* online: send where it is and what it does */
}

/* Starts an action at a step: remembers the step it was in, sets the new step's timers and tells the other players
   (message 0x20, with its place and health, for action 10; else message 1).

   When the game runs it: whenever a step moves the bee on. In: t, the bee; act, the action; step, its step.
   Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_StartAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    GiantBee_SetStepTimers(t);
    if ((u8)act == 10) {
        t->tellOthers = 0x20; /* online: send its place, health and what it does */
    } else {
        t->tellOthers = 1; /* online: send where it is and what it does */
    }
}

/* Turns the bee toward the point it stays near (a bee of kind 1) or toward its target (kind 0), by GiantBee_TurnBy.

   When the game runs it: from its flying steps. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_TurnTowardTarget(Thing *t) {
    s16 a;

    if (t->unk4 == 1) {
        a = Geom_HeadingTo(t->pos, gGiantBeeHoverPoint) - t->rot[1];
    } else {
        a = t->targetAngle;
    }
    GiantBee_TurnBy(t, a);
}

/* Turns the bee by the given angle, at most 18 degrees (0xCCD) a frame. An angle of about 5 degrees (0x38F) or less
   is left alone, so it does not twitch. A full turn is 0x10000.

   When the game runs it: each frame it turns toward something. In: t, the bee; a, the angle. Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_TurnBy(Thing *t, s16 a) {
    if (a >= 0x38F || a < -0x38E) {
        t->rot[1] += S16_ClampAbs(a, 0xCCD);
    }
}

/* Starts the hurt action (action 3) for a hit that kills the bee, at the step for where it is: step 9 (die on the
   floor) on the floor, 7 (fall from the wall) on a wall, 10 (die in the air) in the air. On the ceiling an original
   bug gives step 10 too, not 8 (fall from the ceiling).

   When the game runs it: when a hit kills the bee. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_ChooseHitStep(Thing *t) {
    t->act[0] = GIANT_BEE_ACT_HURT;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->posture) {
    case 0:
        t->act[1] = 9;
        break;
    case 1:
        t->act[1] = 7;
        break;
    case 2:
        /* @bug: no break, so step 8 (it lets go of the ceiling) becomes step 10. */
        t->act[1] = 8;
    case 3:
        t->act[1] = 10;
        break;
    }
}

/* Remembers the step the bee was in and picks its move toward its target, by its kind (unk_4: 0 roams, 1 stays near one
   point): kind 0 uses GiantBee_PickAttackOrMove, kind 1 GiantBee_PickAttackNearPoint. With no target nothing happens.
   When the game runs it: when a chase or hover runs out of time. In: t, the bee. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GiantBee_ChooseAttack(Thing *t) {
    if (t->target != NULL) {
        t->prevAct[0] = t->act[0];
        t->prevAct[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        gGiantBeeAttackChoosers[t->unk4](t);
    }
}

/* The bee flies on after an attack: a bee of kind 1 hovers near its point (action 1, step 14), kind 0 chases
   (action 1, step 4).

   When the game runs it: at the end of an attack. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_FlyOn(Thing *t) {
    if (t->unk4 == 1) {
        GiantBee_StartAction(t, 1, 0xE);
    } else {
        GiantBee_StartAction(t, 1, 4);
    }
}
