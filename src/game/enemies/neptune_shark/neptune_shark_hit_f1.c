/* FILE 1 ONLY | game > enemies > neptune shark > neptune_shark_hit_f1.c */
/* The mutant shark Neptune (enemy type 26), File 1: where it starts its leap, what a hit does to it, its death, and
   starting its move and attack actions.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "neptune_shark.h"
#include "actor_step.h"
#include "enemy_splash.h"
#include "gamedecl.h"
#include "regis_licker.h"
#include "enums/act_neptune_shark.h"

/* Neptune's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0x115];
    u8 unk115;               /* 0x115: (flags) */
} Neptune;

extern s16 D_0023B0B0[4]; /* by the side it was hit on: how fast it turns */
extern void *D_0023BFA8; /* who hit it */

void Enemy_RunHitReaction(Thing *t, s32 a);
void Player_CountHit(void *o);
u16 return_cached_target_bearing_relative(Thing *t, void *o);
s32 Actor_AdvanceMotionTracks(Thing *t, f32 speed);

/* Puts the hidden shark where its leap starts.

   What the player sees: the shark that waits out of sight comes up at one side of the pool (x = 450), level with its
   target, or (two times in three) at a random place along the pool (z = 5700 to 7600, in steps of 100), facing across
   (a quarter turn).
   When the game runs it: before its leap (Neptune_WaitForPlayerStep). In: t, the shark. Out: nothing.
   Name: worked out from what it does.

   Code note: this C does what the original does, but it does not yet rebuild the same machine code (9 small
   differences: the original keeps its random numbers in other places and sets one value a step later), so the
   build uses the original's code here.

   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING /* 9 places differ: the random numbers are kept elsewhere, and one value is set a step later */
void Neptune_PickStartPosition(Thing *t) {
    u32 pick;
    u32 n;

    FIELD(t, u32, 0x38) = 0x43E10000; /* its x place (pos[0]) = 450.0, written as the raw number the game stores for
                                         450.0, as the original does */
    t->pos[2] = gNeptuneTarget->pos[2];
    t->rot[1] = 0x4000;
    pick = ((random_number(1) & 0xFFFF) % 3U) & 0xFFFF;
    if (pick != 0) {
        n = ((random_number(1) & 0xFFFF) % 20U) & 0xFFFF;
        t->pos[2] = (f32)0x1644 + 100.0f * (f32)n;
    }
}
#endif

/* Action 3, steps 0 to 2: the shark flinches from a hit.

   What the player sees: the shark recoils; harder for the strongest hits (step 2).
   When the game runs it: once a frame in action 3.
   In: t, the shark. Out: nothing; when the animation ends it gets ready for its next attack.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_Flinch(Thing *t) {
    s32 motion;

    switch (t->act[2]) {
    /* Piece 0: the hit landed on this machine (Neptune_TakeHit set the step here): run the usual reaction to a hit
       (its effect and sound), then go straight on into piece 0xFF. Piece 0xFF: the step was started some other way,
       such as by another player's machine. */
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    case 0xFF:
        if (t->act[2] == 0xFF) {
            /* (online) tell the others its place, health and the hit that struck it (message 0x3E) */
            t->tellOthers = 0x3E;
        }
        t->act[2] = 1;
        /* How fast it turns away: D_0023B0B0 has one turn speed for each side it can be hit on (hitWhere, 0 to 3). */
        t->turnStep = D_0023B0B0[t->hitWhere];
        /* Steps 0 and 1 use row 0xC of its animations (the flinch), step 2 row 0xD (the hard flinch). */
        switch (t->act[1]) {
        case 0:
        case 1:
            motion = 0xC;
            break;
        case 2:
            motion = 0xD;
            break;
        }
        /* Start it, fading in over 10 frames. The call passes one value more than Neptune_StartMotion uses; the game
           plays the same. Code note: the original passes it too, so this does (match). */
        Neptune_StartMotion(t, motion, 0xA, 0, 0.0f);
        break;
    case 1:
        /* Piece 1: play the flinch to its end. */
        if (Actor_AdvanceMotionTracks(t, 1.0f) != 0) {
            Neptune_ResetForNextAttack(t);
        }
        break;
    }
}

/* Puts the shark in action 1 (move): step 0 (wait hidden) for kind 0, step 1 (swim the route) for the other kind.
   There are two kinds of Neptune; the room's set-up gives each its kind (unk4, a byte of the enemy's data). Kind 0
   waits out of sight and leaps out at its target; kind 1 swims a route round the pool.

   When the game runs it: at set-up (Neptune_Init), and when the shark has finished an attack or a flinch
   (Neptune_ResetForNextAttack).
   In: t, the shark. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_StartIdleAction(Thing *t) {
    if (t->unk4 == 0) {
        t->act[0] = NEPTUNE_SHARK_ACT_MOVE;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
    } else {
        t->act[0] = NEPTUNE_SHARK_ACT_MOVE;
        t->act[1] = 1;
        t->act[2] = 0xFF;
        t->act[3] = 0;
    }
}

/* Kind 0 (the shark that waits out of sight) goes back to waiting hidden (action 1, step 0); kind 1 (the one that swims
   a route) attacks (action 2, step 1: lunge and bite).

   When the game runs it: from Neptune_SwimAndSpotTarget, when the shark has spotted a target. In: t, the shark.
   Out: nothing. Kind 0 has no chase of its own, so it simply goes back to waiting for a player to walk into its box.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_StartIdleOrAttackAction(Thing *t) {
    if (t->unk4 == 0) {
        t->act[0] = NEPTUNE_SHARK_ACT_MOVE;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
    } else {
        t->act[0] = NEPTUNE_SHARK_ACT_ATTACK;
        t->act[1] = 1;
        t->act[2] = 0xFF;
        t->act[3] = 0;
    }
}

/* Answers a hit on the shark.

   What the player sees: the hit's effect on the shark; it flinches, or dies.
   When the game runs it: from Neptune_Update, on a frame in which the shark was hit.
   In: t, the shark. Out: 0 when the hit killed it (action 4 is started); 1 otherwise.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Neptune_TakeHit(Thing *t) {
    s8 result;

    /* Who hit it (D_0023BFA8 keeps the attacker for this file), and from which side, in quarter turns (0 to 3). */
    D_0023BFA8 = Enemy_FindAttacker(t);
    t->attacker = D_0023BFA8;
    t->hitWhere = (u16)((u32)(u16)(return_cached_target_bearing_relative(t, D_0023BFA8) & 0xC000) >> 14);
    /* For 8 60ths of a second (about a seventh of a second; a count divided by gFrameStep, kept in timer2, here by its
       old name unk10) its own attack cannot touch anyone (contact mark 1, unk115). */
    *(s16 *)t->unk10 = 8 / gFrameStep;
    ((Neptune *)t)->unk115 |= 1;
    /* Take the damage off: result is 1 when this hit killed it (and 2 when its count of hits towards a knock-down
       reached 1000; the shark does nothing more for that). */
    result = Enemy_ApplyHitDamage(t, D_0023BFA8, 1000);
    gHitEffects[t->hitKind](t, 0x1A); /* the effect for this kind of hit, on an enemy of type 26 (0x1A, Neptune) */
    gEnemySets[t->set].hp = t->hp; /* the room's record of this enemy keeps its health */
    Player_ClearFrameCounterD2C(D_0023BFA8); /* (what this counter of the attacker's counts is not known yet) */
    /* Killed: die and float (action 4), and count the kill for the attacker. */
    if (result == 1) {
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        t->act[0] = NEPTUNE_SHARK_ACT_DIE_AND_FLOAT;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        Player_CountHit(D_0023BFA8);
        return 0;
    }
    /* Not killed: by the hit's strength, nothing (0), flinch (1) or the hard flinch (2). */
    switch (t->hitStrength) {
    case 0:
        break;
    case 1:
        t->act[0] = NEPTUNE_SHARK_ACT_HURT;
        t->act[1] = 1;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        break;
    case 2:
        t->act[0] = NEPTUNE_SHARK_ACT_HURT;
        t->act[1] = 2;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        break;
    }
    return 1;
}

/* (Online) tells the other players' machines what the shark is doing, when an action asked for that.

   When the game runs it: at the end of each frame, from Neptune_Update. Only in an online game
   (is_session_submode_1_or_2 answers 1 in one). In: t, the shark; its tellOthers holds the message to send (0: none).
   Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_SendActionOnline(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        Enemy_SendChangedMessage(t, t->tellOthers);
    }
}

/* Action 4: the shark dies and floats.

   What the player sees: the shark thrashes, goes still, and after 50 frames (about 1.7 seconds at 30 a second)
   floats up 20 game units to lie on the water.
   When the game runs it: once a frame in action 4.
   In: t, the shark. Out: nothing.
   Name: worked out from what it does.

   It does two things at once, each with its own counter: act[2] plays the dying animation (14) and then the floating
   one (15); act[3] waits 50 frames (1), lifts the body (2) and then holds it (3 and up).

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_DieAndFloat(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (t->act[2]) {
    /* Piece 0 (killed on this machine): the usual reaction to a hit, and one more kill counted for the target; then
       straight on into piece 0xFF, the start. */
    case 0:
        Enemy_RunHitReaction(t, t->kind);
        Player_CountHit(gNeptuneTarget);
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x46; /* (online) tell the others it died, and the hit that killed it (message 0x46) */
        }
        t->act[2] = 1;
        t->act[3] = 1;
        t->hp = -1;
        gEnemySets[t->set].hp = -1; /* the room's record: dead */
        t->timer0 = 50;
        t->shadowDef = NULL;
        Neptune_StartMotion(t, 14, 10, 0, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, D_00239D14) != 0) { /* the dying animation at its own speed (D_00239D14) */
            t->act[2] = 99;
            Neptune_StartMotion(t, 15, 10, 0, 0.0f);
        }
        break;
    default:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
    switch (t->act[3]) {
    case 0:
        break;
    case 1:
        /* The wait is over: set the lift's speed (the constant D_00239CF0), its change each frame (D_00239E38), and
           the height to stop at (20 game units up). */
        if (--t->timer0 <= 0) {
            t->act[3]++;
            t->accel[0] = D_00239CF0;
            t->accel[1] = D_00239E38;
            t->accel[2] = 20.0f + t->pos[1];
        }
        break;
    case 2:
        t->noFloor = 1; /* it is not put on the floor */
        t->pos[1] += t->accel[0];
        t->vel[1] += t->accel[1];
        if (t->accel[2] <= t->pos[1]) {
            t->act[3]++;
            t->pos[1] = t->accel[2];
        }
        break;
    default:
        t->noFloor = 1; /* it is not put on the floor */
        break;
    }
}
