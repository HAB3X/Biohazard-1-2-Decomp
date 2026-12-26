/* BOTH GAMES | game > enemies > gamma hunter > grab_attack_steps.c */
/* Gamma hunter (type 23): its two grab attacks (action 2, steps 3 and 5).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames, 30 a second in play. A count written N / gFrameStep is in 60ths of a second
   (gFrameStep is 2 in play), so 60 / gFrameStep is one second. Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "item.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "gamma_hunter.h"
#include "gamma_hunter_f1.h"
#include "enemy_update.h"
#include "regis_licker.h"
#include "enums/act_gamma_hunter.h"
#include "grab_attack_steps_decls.h"

#ifdef VERSION_F2
/* File 2 takes the target with its own routine. */
s32 Enemy_TakeCachedTarget(Thing *t);
#define Enemy_TakeTouchedAsTarget Enemy_TakeCachedTarget
#endif

/* Action 2, step 3: the gamma hunter reaches out to grab its target (motion 0x13, with its grab sound 0x68). If its
   hand touches a player (grab answer 1) it can take, it holds them and goes to the swallow (action 2, step 4); when the
   motion ends with nothing caught it idles (action 1, step 3).
   When it leaves the attack it may not grab again for 6 seconds (timer0 = 0x168 / gFrameStep: 360 60ths).
   Runs every frame it is in action 2, step 3; you see it lunge with its arms out.
   Name: worked out from what it does.

   How the games differ: File 2 takes the player with its own helper (Enemy_TakeCachedTarget) and sets enemy flag 0x2000
   while it holds someone (what the flag does is not known yet).

   Games: Both games.
   Versions: Japanese. */
void GammaHunter_GrabAttackStep(Thing *o) {
    if (o->target != NULL) {
        o->noFloor = 1; /* it is not put on the floor */
        switch (o->act[2]) {
        case 0:
            o->act[2]++; /* on to the next piece */
            /* Its attack can hurt again (bit 0 of its contact byte off). */
            o->parts[33] &= 0xFE;
            GammaHunter_PlayMotion(o, 0x13, 0.0f);
            o->grabAnswer = 0;
            Sound_StartFromBank(o, 0x68, 1);
            break;
        case 1:
            if (Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f) > 0) {
                GammaHunter_StartAction(o, 1, 3);
            /* Its hand touched a player (answer 1): take them if it can. */
            } else if (o->grabAnswer == 1) {
                if (Enemy_TakeTouchedAsTarget(o)) {
#ifdef VERSION_F2
                    o->enemyFlags |= 0x2000;
#endif
                    GammaHunter_StartAction(o, 2, 4);
                }
            }
            break;
        }
        /* Leaving the attack: no grab for the next 6 seconds. */
        if (o->act[0] != GAMMA_HUNTER_ACT_ATTACK) {
            o->timer0 = 0x168 / gFrameStep;
        }
    }
}

#ifdef VERSION_F2
/* Action 2, step 4: the gamma hunter holds the player it grabbed in front of it and swallows them.
   It stands 117.6 game units in front of the player (D_006D6330). Then it waits for the held player's struggle: a hit
   that breaks the hold (grab answer 6) knocks it off (motion 0x17), then it gets up (action 4, step 1); the player
   breaking free (answer 4) or leaving the held pose (motion kind 0xB0) makes it let go (motion 0x16) and idle (action
   1, step 3); otherwise after 4 loops of the hold motion (0x14) it tells the player they are swallowed (answer 99) and
   plays the swallow (0x15).
   It sets enemy flag 0x2000 while it holds someone (what the flag does is not known yet). When it leaves the attack it
   may not grab again for 6 seconds (timer0 = 360 / gFrameStep).
   Runs every frame it is in action 2, step 4; you see it swallow the player.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
// src: BEHAVIOUR (action 2, step 4 standing swallow)
void GammaHunter_GrabSwallowFront(Thing *t) {
    Thing *target = t->target;
    Vec3 ofs;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
#ifdef VERSION_F2
    t->enemyFlags |= 0x2000; /* enemy flag 0x2000 while it holds someone */
#endif
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x14, 0.0f);
        Actor_SetTrackRestartMarks((Enemy *)t); /* mark every animation layer to start over */
        ofs = D_006D6330;
        flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] = target->pos[0] + ofs.x;
        t->pos[2] = target->pos[2] + ofs.z;
        /* It holds for 4 loops of the hold motion before it swallows. */
        t->timer1 = 4;
        break;
    case 1:
        /* Hit while it holds (answer 6): it is knocked off, then gets up (piece 4). */
        if (t->grabAnswer == 6) {
            t->act[2] = 4;
            GammaHunter_PlayMotion(t, 0x17, 10.0f);
        /* The player broke free (answer 4) or is no longer held (motion kind 0xB0): it lets go (piece 3). */
        } else if (t->grabAnswer == 4 || target->motionKind != 0xB0) {
            t->act[2] = 3;
            GammaHunter_PlayMotion(t, 0x16, 0.0f);
        /* Each loop of the hold motion (answer 2) uses one up; after the last it tells the player they are swallowed
           (99). */
        } else if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            target->grabAnswer = 99;
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x15, 0.0f);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 1, 3);
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 4, 1);
        }
        break;
    }
    /* Leaving the attack: no grab for the next 6 seconds. */
    if (t->act[0] != GAMMA_HUNTER_ACT_ATTACK) {
        t->timer0 = 360 / gFrameStep;
    }
}
#endif

/* Action 2, step 5: the gamma hunter's grab from the water: the same as step 3 with its other reach (motion 0x18, sound
   0x69). A player it touches and can take is held and swallowed in action 2, step 6.
   When it leaves the attack it may not grab again for 3 seconds (timer0 = 0xB4 / gFrameStep: 180 60ths).
   Runs every frame it is in action 2, step 5; you see it lunge at a swimmer.
   Name: worked out from what it does.

   How the games differ: File 2 takes the player with its own helper (Enemy_TakeCachedTarget) and sets enemy flag 0x2000
   while it holds someone.

   Games: Both games.
   Versions: Japanese. */
void GammaHunter_GrabAttackOtherStep(Thing *o) {
    if (o->target != NULL) {
        o->noFloor = 1; /* it is not put on the floor */
        switch (o->act[2]) {
        case 0:
            o->act[2]++; /* on to the next piece */
            /* Its attack can hurt again (bit 0 of its contact byte off). */
            o->parts[33] &= 0xFE;
            GammaHunter_PlayMotion(o, 0x18, 0.0f);
            o->grabAnswer = 0;
            Sound_StartFromBank(o, 0x69, 1);
            break;
        case 1:
            if (Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f) > 0) {
                GammaHunter_StartAction(o, 1, 3);
            /* Its hand touched a player (answer 1): take them if it can. */
            } else if (o->grabAnswer == 1) {
                if (Enemy_TakeTouchedAsTarget(o)) {
#ifdef VERSION_F2
                    o->enemyFlags |= 0x2000;
#endif
                    GammaHunter_StartAction(o, 2, 6);
                }
            }
            break;
        }
        /* Leaving the attack: no grab for the next 3 seconds. */
        if (o->act[0] != GAMMA_HUNTER_ACT_ATTACK) {
            o->timer0 = 0xB4 / gFrameStep;
        }
    }
}

#ifdef VERSION_F2
/* Action 2, step 6: the gamma hunter holds the player it caught with its grab from the water and swallows them, as in
   step 4 but with the other motions.
   It stands 117.6 game units in front of the player (D_006D6340). A hit that breaks the hold (grab answer 6) knocks it
   off (motion 0x1C), then it gets up (action 4, step 7); the player breaking free (answer 4) or leaving the held pose
   (motion kind 0xB0) makes it let go (0x1B) and idle (action 1, step 3); otherwise after 4 loops of the hold (0x19) it
   tells the player they are swallowed (answer 99) and plays the swallow (0x1A).
   It sets enemy flag 0x2000 while it holds someone. When it leaves the attack it may not grab again for 3 seconds
   (timer0 = 180 / gFrameStep).
   Runs every frame it is in action 2, step 6; you see it swallow the player.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
// src: BEHAVIOUR (action 2, step 6 leaping swallow)
void GammaHunter_GrabSwallowJump(Thing *t) {
    Thing *target = t->target;
    Vec3 ofs;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
    t->noFloor = 1; /* it is not put on the floor */
#ifdef VERSION_F2
    t->enemyFlags |= 0x2000; /* enemy flag 0x2000 while it holds someone */
#endif
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x19, 0.0f);
        Actor_SetTrackRestartMarks((Enemy *)t); /* mark every animation layer to start over */
        ofs = D_006D6340;
        flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] = target->pos[0] + ofs.x;
        t->pos[2] = target->pos[2] + ofs.z;
        /* It holds for 4 loops of the hold motion before it swallows. */
        t->timer1 = 4;
        break;
    case 1:
        /* Hit while it holds (answer 6): it is knocked off, then gets up (piece 4). */
        if (t->grabAnswer == 6) {
            t->act[2] = 4;
            GammaHunter_PlayMotion(t, 0x1C, 10.0f);
        /* The player broke free (answer 4) or is no longer held (motion kind 0xB0): it lets go (piece 3). */
        } else if (t->grabAnswer == 4 || target->motionKind != 0xB0) {
            t->act[2] = 3;
            GammaHunter_PlayMotion(t, 0x1B, 0.0f);
        /* Each loop of the hold motion (answer 2) uses one up; after the last it tells the player they are swallowed
           (99). */
        } else if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2] = 2;
            target->grabAnswer = 99;
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x1A, 0.0f);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 1, 3);
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 4, 7);
        }
        break;
    }
    /* Leaving the attack: no grab for the next 3 seconds. */
    if (t->act[0] != GAMMA_HUNTER_ACT_ATTACK) {
        t->timer0 = 180 / gFrameStep;
    }
}
#endif
