/* BOTH GAMES | game > enemies > severed arms > severed_arms.c */
/* The pair of severed arms (enemy type 59): arms that wait out of sight, reach out when a player comes near, and grab
   and hold whoever they touch.

   The arms' actions (act[0]; the table is in the step_tables files): 0 set up, 1 wait, 2 attack (step 0 reach out, step
   1 grab and hold), 3 hurt and drawing back, 4 dead, 5 put away. act[1] is the step inside an action and act[2] the
   piece inside a step. "grabAnswer" is the one byte the arms and their victim use to tell each other how the grab is
   going: on the arms, 1 is set by the touch code when their attack has just touched someone (who is kept in found);
   Enemy_TakeTouchedAsTarget then takes that one as the target, or sets it back to 0. On the victim, 0x62 is "caught",
   0x63 "let go", 4 and 5 "shaken off" and "thrown off", 6 "the grab is broken".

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

/* Waiting, step 0: the arms stay out of sight and listen for a player. You see nothing; nothing can hit or aim at
   them.

   When the game runs it: once a frame in action 1, step 0.
   In: t, the arms. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_HiddenIdleStep(Thing *t) {
    t->noHitTimer = 0xFF; /* nothing can hit it */
    t->enemyFlags |= 0x209; /* players' aim skips it (1) and partners too (0x200); what 8 does is not known yet */
    t->visible = 0; /* not drawn */
    gSeveredArmsIdlePieces[t->act[2]](t); /* run the current piece (the table of this step's pieces) */
}

/* Piece 0 of waiting: start one of the three idle animations at random, and set one second (30 frames, counted once
   a frame at 30 a second, with no gFrameStep) before the first sound. The step runs it once as it starts.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_StartIdlePhase(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->timer2 = 0x1E;
    SeveredArms_SetMotion(t, random_number(1) % 3);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Piece 1 of waiting: the arms make a sound now and then, and attack when a player comes within 500 (the game's
   units of distance).

   What the player sees: nothing yet; the player hears the arms scrabble (sound 0x32 or 0x33 of their bank).
   Someone must hold 250 or more of the arms' interest (Enemy_PickTarget) to be picked.
   In: t, the arms. Out: nothing; may start action 2 (attack).
   Name: worked out from what it does.

   How the games differ: the sound comes every 30 frames (one second at 30 a second) in File 1 and every 150 (5
   seconds) in File 2; the count drops once a frame.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_IdleUntilNear(Thing *t) {
    SeveredTimerView *v = (SeveredTimerView *)t;

    if (--v->timer <= 0) {
        v->timer = VER(0x1E, 0x96);
        request_spatial_actor_sound_bank12(t, random_number(1) % 2 + 0x32, 0); /* sound 50 or 51 (0x32, 0x33), at
                                                                                 random */
    }
    if (Enemy_PickTarget(t, 0xFA) != 0 && t->target != NULL && t->targetDist <= 500.0f) {
        SeveredArms_StartAction(t, 2, 0);
    }
}

/* Waiting, step 1 (after an attack): out of sight again, for a set time before the arms may attack again. You see
   nothing; nothing can hit or aim at them.

   When the game runs it: once a frame in action 1, step 1.
   In: t, the arms. Out: nothing.
   How it differs from SeveredArms_HiddenIdleStep: its pieces make no sound and wait before looking for a player.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_HiddenWaitStep(Thing *t) {
    t->noHitTimer = 0xFF; /* nothing can hit it */
    t->enemyFlags |= 0x209; /* players' aim skips it (1) and partners too (0x200); what 8 does is not known yet */
    t->visible = 0; /* not drawn */
    gSeveredArmsWaitPieces[t->act[2]](t); /* run the current piece (the table of this step's pieces) */
}

/* Piece 0 of the wait after an attack: nothing to set up; on to piece 1. The step runs it once as it starts.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_StartWaitPhase(Thing *t) {
    t->act[2]++; /* on to the next piece */
}

/* Piece 1 of the wait after an attack: runs every frame of the wait. It counts the wait down once a frame (90 frames,
   three seconds at 30 a second, set by SeveredArms_SetStepTimers when the step starts); after it, attacks when a
   player holding 250 or more of its interest comes within 500 game units.
   Name: worked out from what it does.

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

/* Action 2: attack. Runs the current step (0 reach out, 1 grab and hold), as long as the arms have a target. The
   arms' update (SeveredArms_Update) runs it every frame they attack.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_RunAttackAction(Thing *t) {
    if (t->target != NULL) {
        gSeveredArmsAttackSteps[t->act[1]](t); /* run the current step (the table of attack steps) */
    }
}

/* Attack, step 0: the arms reach out. Runs the current piece: appear, settle, reach until they touch someone. Their
   attack action runs it every frame of the step.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_ReachOutStep(Thing *t) {
    gSeveredArmsReachPieces[t->act[2]](t); /* run the current piece (the step_tables files) */
}

/* Piece 0 of reaching out: the arms come into view, with their bursting-out animation (9). Nothing can hit them yet.
   The step runs it once as it starts.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_AppearPhase(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->visible = 1; /* drawn */
    t->noHitTimer = 0xFF; /* nothing can hit it */
    SeveredArms_SetMotion(t, 9);
}

/* Piece 1 of reaching out: runs every frame until the bursting-out animation ends; then the arms start waving (one
   of three animations, at random) and can now grab. They can be hit again too: this piece no longer sets the no-hit
   timer, which SeveredArms_Update puts back to 0 each frame.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_SettlePhase(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->grabAnswer = 0;
        t->parts[33] &= 0xFE; /* contact on: the arms can touch a player (turned off again when they stop) */
        t->timer1 = 0;
        SeveredArms_SetMotion(t, random_number(1) % 3);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Piece 0 of the grab: allow one second for the victim to answer, and stop the arms touching anyone else. The grab
   step runs it once as it starts.
   When the game runs it: once, as the grab step starts (the grab step's table of pieces).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_StartGrabWait(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->timer2 = 0x3C / gFrameStep; /* 60 frames: one second */
    t->parts[33] |= 1;             /* contact off: the arms touch no one else */
}

/* Piece 2 of the grab: the arms play their taking-hold animation.

   What the player sees: the arms close on the character.
   In: t, the arms. The arms keep the side the victim was grabbed from (0 in front, 1 behind) in hasGoal (a byte other
   enemies use for "it has a goal point"); SeveredArms_ReachUntilTouch sets it. Out: nothing. The grab step runs it
   every frame of this piece.
   Name: worked out from what it does.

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
   Name: worked out from what it does.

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
    /* Each time Actor_AdvanceMotionTracks answers 1 (what its answer 1 marks is not checked here; the holding
       animation is played 3 times), one of the 3 goes is used up. After the last, let go and tell the victim the
       hold is over (answer 0x63). */
    if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
        if (--t->timer1 <= 0) {
            t->act[2] = 5;
            other->grabAnswer = 0x63;
        }
    }
}

/* Action 3: hurt. The arms' update runs it every frame after a hit. Marks the room's record of this enemy (mark 0x10
   of its "dead" byte: the set's timer runs, as for
   every hurt enemy), then runs the current step (the table of hurt steps).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_Hurt(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    gSeveredArmsHurtSteps[t->act[1]](t);
}

/* Hurt, step 0: the arms flinch and draw back out of sight.

   What the player sees: the arms jerk back and are gone.
   In: t, the arms. Out: nothing; when the animation ends, action 4 (dead) if the room's record says this enemy is dead,
   or back to waiting (action 1, step 1).
   When the game runs it: every frame of hurt step 0 (its hurt action runs it from the hurt step table).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_HurtStep(Thing *t) {
    t->noHitTimer = 0xFF; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        SeveredArms_SetMotion(t, 0xA); /* the flinch (animation 10) */
        t->parts[33] |= 1;             /* contact off: the arms touch no one */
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

/* Action 4: dead. Runs the current step (the table of dead steps; its one step hides the arms).
   When the game runs it: every frame the arms are dead (SeveredArms_Update runs the action's row of its table).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_RunDeadAction(Thing *t) {
    gSeveredArmsDeadSteps[t->act[1]](t); /* run the current step */
}

/* Dead, step 0: the arms are not drawn and nothing can hit them.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_HideStep(Thing *t) {
    t->visible = 0; /* not drawn */
    t->noHitTimer = 0xFF; /* nothing can hit it */
}

/* Action 5: put away (the arms belong to another room, or the room's script holds them back). Runs the current step.
   When the game runs it: every frame the arms are put away (SeveredArms_Update runs the action's row of its table).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_RunPutAwayAction(Thing *t) {
    gSeveredArmsPutAwaySteps[t->act[1]](t); /* run the current step */
}

/* Put away, step 0: hides the arms, then sends them to waiting (action 1). Their put-away action runs it; you see
   them vanish. Nothing can hit or aim at them (enemy flags 0x209; what mark 8 does is not known yet).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_PutAwayStep(Thing *t) {
    t->noHitTimer = 0xFF; /* nothing can hit it */
    t->enemyFlags |= 0x209; /* players' aim skips it (1) and partners too (0x200); what 8 does is not known yet */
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

   It updates its interest in each player from how far it sees (sightRange), how wide (sightAngle) and how near it
   senses someone outside its view (unkBD0, the enemy's second sight range); unkD55 (a byte of the arms' own data;
   what it is not known yet) is passed on. The arms' update runs it every frame they wait. File 1 then picks a target
   among those holding 4000
   or more of its interest (0xFA0), a far higher bar than the steps' 250.
   Name: worked out from what it does.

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
    gSeveredArmsWaitSteps[t->act[1]](t); /* run the current step (the table of wait steps) */
}

#ifdef VERSION_F2
/* File 2 takes the touched player with its own function. */
s32 Enemy_TakeCachedTarget(Thing *t);
#define Enemy_TakeTouchedAsTarget Enemy_TakeCachedTarget
#endif

/* Piece 2 of reaching out: the arms wave until they touch someone, then grab them.

   What the player sees: the arms wave about. A character who walks into them is caught. If the player they came out for
   is 500 game units or more away for 5 seconds in all (300 60ths, halved by gFrameStep), the arms give up and draw
   back. The count does not start over when the
   player comes back nearer, so the 5 seconds need not be in a row.
   When the game runs it: once a frame in action 2, step 0, piece 2.
   In: t, the arms. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 2 also sets enemy flag 0x2000 when the arms grab (what it does in the game is not known
   yet), and takes the touched player with its own function.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_ReachUntilTouch(Thing *t) {
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    /* The arms touched someone (grabAnswer 1: the touch code sets it when their attack has just touched someone) and
       can take them as their target: note which side they are on (0 in front, 1 behind) and start the grab
       (step 1). */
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
                t->parts[33] |= 1; /* contact off: the arms touch no one */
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
