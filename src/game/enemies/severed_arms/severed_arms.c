/* BOTH GAMES | game > enemies > severed arms > severed_arms.c */
/* The pair of severed arms (enemy type 59): arms that wait out of sight, reach out when a player comes near, and grab
   and hold whoever they touch.

   The arms' actions (act[0]; the table is in the step_tables files): 0 set up, 1 wait, 2 attack (step 0 reach out, step
   1 grab and hold), 3 hurt and drawing back, 4 dead, 5 put away. act[1] is the step inside an action and act[2] the
   piece inside a step. "grabAnswer" is the one byte the arms and their victim use to tell each other how the grab is
   going.

   How the games differ: File 2 differs where a function's opening says so ("How the games differ").

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "severed_arms.h"
#include "ver.h"
#include "enemy_update.h"
#include "game_enemies_severed_arms_decls.h"
#include "enums/act_severed_arms.h"

void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, u8 b);
s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);

/* The arms' work area, seen only as far as the timer at 0x10. */
typedef struct {
    u8 pad[0x10];
    s16 timer;
} SeveredTimerView;

/* Waiting, step 0: the arms stay out of sight and listen for a player.

   When the game runs it: once a frame in action 1, step 0.
   In: t, the arms. Out: nothing.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_HiddenIdleStep(Thing *t) {
    t->noHitTimer = 0xFF; /* nothing can hit it */
    t->enemyFlags |= 0x209; /* enemy flags 0x209: partners ignore it (0x200); 8 and 1 are not known yet */
    t->visible = 0; /* not drawn */
    D_0023B270[t->act[2]](t); /* run the current piece */
}

/* Piece 0 of waiting: start one of the three idle animations at random, and set half a second before the first sound.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_StartIdlePhase(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->timer2 = 0x1E;
    SeveredArms_SetMotion(t, random_number(1) % 3);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Piece 1 of waiting: the arms make a sound now and then, and attack when a player comes within 500 units.

   What the player sees: nothing yet; the player hears the arms.
   In: t, the arms. Out: nothing; may start action 2 (attack).

   How the games differ: the sound comes every 30 frames in File 1 and every 150 in File 2.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_IdleUntilNear(Thing *t) {
    SeveredTimerView *v = (SeveredTimerView *)t;

    if (--v->timer <= 0) {
        v->timer = VER(0x1E, 0x96);
        request_spatial_actor_sound_bank12(t, random_number(1) % 2 + 0x32, 0); /* sound 0x32 or 0x33, at random */
    }
    if (Enemy_PickTarget(t, 0xFA) != 0 && t->target != NULL && t->targetDist <= 500.0f) {
        SeveredArms_StartAction(t, 2, 0);
    }
}

/* Waiting, step 1 (after an attack): out of sight again, for a set time before the arms may attack again.

   When the game runs it: once a frame in action 1, step 1.
   In: t, the arms. Out: nothing.
   How it differs from SeveredArms_HiddenIdleStep: its pieces make no sound and wait before looking for a player.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_HiddenWaitStep(Thing *t) {
    t->noHitTimer = 0xFF; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    t->visible = 0; /* not drawn */
    D_0023B278[t->act[2]](t);
}

/* Piece 0 of the wait after an attack: nothing to set up; on to piece 1.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_StartWaitPhase(Thing *t) {
    t->act[2]++; /* on to the next piece */
}

/* Piece 1 of the wait after an attack: counts the wait down (90 frames); after it, attacks when a player comes within
   500 units.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_WaitUntilNear(Thing *t) {
    if (t->timer1 <= 0) {
        t->timer1 = 0;
        if (Enemy_PickTarget(t, 0xFA) != 0 && t->target != NULL && t->targetDist <= 500.0f) {
            SeveredArms_StartAction(t, 2, 0);
        }
    } else {
        t->timer1--;
    }
}

/* Action 2: attack. Runs the current step (0 reach out, 1 grab and hold), as long as the arms have a target.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_RunAttackAction(Thing *t) {
    if (t->target != NULL) {
        D_0023B248[t->act[1]](t);
    }
}

/* Attack, step 0: the arms reach out. Runs the current piece: appear, settle, reach until they touch someone.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_ReachOutStep(Thing *t) {
    jtbl_006FFFB8[t->act[2]](t);
}

/* Piece 0 of reaching out: the arms come into view, with their bursting-out animation (9). Nothing can hit them yet.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_AppearPhase(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->visible = 1; /* drawn */
    t->noHitTimer = 0xFF; /* nothing can hit it */
    SeveredArms_SetMotion(t, 9);
}

/* Piece 1 of reaching out: when the bursting-out animation ends, the arms start waving (one of three animations, at
   random) and can now grab and be hit.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_SettlePhase(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->grabAnswer = 0;
        t->parts[33] &= 0xFE; /* parts[33] bit 0 off: the arms can touch a player (set again when they stop) */
        t->timer1 = 0;
        SeveredArms_SetMotion(t, random_number(1) % 3);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Piece 0 of the grab: allow one second for the victim to answer, and stop the arms touching anyone else.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_StartGrabWait(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->timer2 = 0x3C / gFrameStep;
    t->parts[33] |= 1;
}

/* Piece 2 of the grab: the arms play their taking-hold animation.

   What the player sees: the arms close on the character.
   In: t, the arms. hasGoal holds which side the victim was grabbed from (set in SeveredArms_ReachUntilTouch).
   Out: nothing.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_PlayHoldEntry(Thing *t) {
    /* The victim's answer is 6 (the grab was broken): jump to the letting-go piece (5), with the animation for that
       side. */
    if (t->grabAnswer == 6) {
        t->act[2] = 5;
        if (t->hasGoal != 0) {
            SeveredArms_SetMotion(t, 5);
        } else {
            SeveredArms_SetMotion(t, 8);
        }
        t->noHitTimer = 0xFF; /* nothing can hit it */
        return;
    }
    /* The taking-hold animation has ended: on to holding, with the holding animation for that side, to be played 3
       times. */
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->timer1 = 3;
        if (t->hasGoal != 0) {
            SeveredArms_SetMotion(t, 4);
        } else {
            SeveredArms_SetMotion(t, 7);
        }
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Piece 3 of the grab: the arms hold their victim.

   What the player sees: the arms hold the character until the character breaks free or the hold runs out.
   In: t, the arms. Out: nothing.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_HoldVictim(Thing *t) {
    Thing *other = t->target;
    u8 link = t->grabAnswer;

    /* The victim answered 5, 4 or 6 (broke free, or the grab was broken): let go (piece 5), with the animation for that
       side. */
    if (link == 5) {
        t->act[2] = 5;
        if (t->hasGoal != 0) {
            SeveredArms_SetMotion(t, 5);
        } else {
            SeveredArms_SetMotion(t, 8);
        }
        t->noHitTimer = 0xFF; /* nothing can hit it */
        return;
    }
    if (link == 4 || link == 6) {
        t->act[2] = 5;
        if (t->hasGoal != 0) {
            SeveredArms_SetMotion(t, 5);
        } else {
            SeveredArms_SetMotion(t, 8);
        }
        t->noHitTimer = 0xFF; /* nothing can hit it */
        return;
    }
    /* Each time the holding animation ends, one of the 3 goes is used up. After the last, let go and tell the victim
       (answer 0x63). */
    if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
        if (--t->timer1 <= 0) {
            t->act[2] = 5;
            other->grabAnswer = 0x63;
        }
    }
}

/* Action 3: hurt. Notes in the room's record of this enemy that it was hurt (bit 0x10), then runs the current step.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_Hurt(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    D_0023B250[t->act[1]](t);
}

/* Hurt, step 0: the arms flinch and draw back out of sight.

   What the player sees: the arms jerk back and are gone.
   In: t, the arms. Out: nothing; when the animation ends, action 4 (dead) if the room's record says this enemy is dead,
   or back to waiting (action 1, step 1).

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_HurtStep(Thing *t) {
    t->noHitTimer = 0xFF; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        SeveredArms_SetMotion(t, 0xA);
        t->parts[33] |= 1;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (gEnemySets[t->set].dead & 1) {
                SeveredArms_StartAction(t, 4, 0);
            } else {
                SeveredArms_StartAction(t, 1, 1);
            }
        }
        break;
    }
}

/* Action 4: dead. Runs the current step.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_RunStep(Thing *t) {
    D_0023B254[t->act[1]](t);
}

/* Dead, step 0: the arms are not drawn and nothing can hit them.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_HideStep(Thing *t) {
    t->visible = 0; /* not drawn */
    t->noHitTimer = 0xFF; /* nothing can hit it */
}

/* Action 5: put away (the arms belong to another room, or the room's script holds them back). Runs the current step.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_Reset(Thing *t) {
    D_0023B258[t->act[1]](t);
}

/* Put away, step 0: hides the arms, then sends them to waiting (action 1).

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_ResetStep(Thing *t) {
    t->noHitTimer = 0xFF; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        SeveredArms_SetMotion(t, 0);
        t->act[0] = SEVERED_ARMS_ACT_RUN_WAIT_ACTION;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    }
}

/* Action 1: wait. Keeps track of the players, then runs the current step (0 first wait, 1 wait after an attack).

   How the games differ: File 1 also picks a target here; File 2 leaves that to the steps.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_RunWaitAction(Thing *t) {
    if (t->scripted != 1) { /* unless the room's script is in charge of the arms */
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, t->unkD55);
    }
#ifndef VERSION_F2
    Enemy_PickTarget(t, 0xFA0);
#endif
    D_0023B240[t->act[1]](t);
}

#ifdef VERSION_F2
/* File 2 takes the touched player with its own function. */
s32 Enemy_TakeCachedTarget(Thing *t);
#define Enemy_TakeTouchedAsTarget Enemy_TakeCachedTarget
#endif

/* Piece 2 of reaching out: the arms wave until they touch someone, then grab them.

   What the player sees: the arms wave about. A character who walks into them is caught. If the player they came out for
   stays 500 or more units away for 5 seconds, the arms give up and draw back.
   When the game runs it: once a frame in action 2, step 0, piece 2.
   In: t, the arms. Out: nothing.

   How the games differ: File 2 also sets enemy flag 0x2000 when the arms grab, and takes the touched player with its
   own function.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_ReachUntilTouch(Thing *t) {
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    /* The arms touched someone (the answer 1: the animation has ended) and can take them as their target: note which
       side they are on (0 or 1) and start the grab (step 1). */
    if (t->grabAnswer == 1) {
        if (Enemy_TakeTouchedAsTarget(t) != 0) {
            if (t->hitWhere == 0) {
                t->hasGoal = 0;
            } else {
                t->hasGoal = 1;
            }
            SeveredArms_StartAction(t, 2, 1);
#ifdef VERSION_F2
            t->enemyFlags |= 0x2000;
#endif
        }
    /* Nobody touched, and the target is 500 or more away: start a 300-frame count, or run it down. At 0 the arms give
       up (action 3). */
    } else if (!(t->targetDist < 500.0f)) {
        if (t->timer1 != 0) {
            if (--t->timer1 <= 0) {
                t->parts[33] |= 1;
                SeveredArms_StartAction(t, 3, 0);
            }
        } else {
            t->timer1 = 300 / gFrameStep;
        }
    }
}
#ifdef VERSION_F2
#undef Enemy_TakeTouchedAsTarget
#endif
