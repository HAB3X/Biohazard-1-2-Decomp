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
void start_motion_and_activate_banks(Thing *t, s32 motion, s32 a, s32 b, f32 start);
s32 Actor_AdvanceMotionTracks(Thing *t, f32 speed);

/* Puts the hidden shark where its leap starts.

   In: t, the shark. Out: nothing; it is at x = 450, facing across the pool (a quarter turn), level with its target
   along the pool; two times in three at a random place along the pool instead (z = 5700 to 7600, in steps of 100).

   Not matched yet: 9 instructions differ from the original (see the note on the next line).

   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING /* 9 words: the random numbers are in other registers, an argument is set an instruction later */
void Neptune_PickStartPosition(Thing *t) {
    u32 pick;
    u32 n;

    FIELD(t, u32, 0x38) = 0x43E10000; /* x = 450.0, written as its raw bits */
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

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_Flinch(Thing *t) {
    s32 motion;

    switch (t->act[2]) {
    /* Piece 0 (a hit on this machine) runs the usual reaction to a hit first. No "break": it goes on into the start. */
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x3E; /* (online) message 0x3E */
        }
        t->act[2] = 1;
        t->turnStep = D_0023B0B0[t->hitWhere]; /* how fast it turns away, by the side it was hit on */
        /* Steps 0 and 1 use animation 0xC, step 2 uses 0xD. */
        switch (t->act[1]) {
        case 0:
        case 1:
            motion = 0xC;
            break;
        case 2:
            motion = 0xD;
            break;
        }
        /* match: one argument more than the function takes, as in the original */
        start_motion_and_activate_banks(t, motion, 0xA, 0, 0.0f);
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

/* Kind 0 goes back to waiting hidden (action 1, step 0); the other kind attacks (action 2, step 1: lunge and bite).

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

   Games: File 1 only.
   Versions: Japanese. */
s32 Neptune_TakeHit(Thing *t) {
    s8 result;

    /* Who hit it, and from which side, in quarter turns (0 to 3). */
    D_0023BFA8 = Enemy_FindAttacker(t);
    t->attacker = D_0023BFA8;
    t->hitWhere = (u16)((u32)(u16)(return_cached_target_bearing_relative(t, D_0023BFA8) & 0xC000) >> 14);
    *(s16 *)t->unk10 = 8 / gFrameStep;
    ((Neptune *)t)->unk115 |= 1;
    result = Enemy_ApplyHitDamage(t, D_0023BFA8, 1000); /* take the damage off; result is 1 when this hit killed it */
    gHitEffects[t->hitKind](t, 0x1A); /* the effect for this kind of hit */
    gEnemySets[t->set].hp = t->hp; /* the room's record of this enemy keeps its health */
    Player_ClearFrameCounterD2C(D_0023BFA8);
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

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_SendActionOnline(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        Enemy_SendChangedMessage(t, t->tellOthers);
    }
}

/* Action 4: the shark dies and floats.

   What the player sees: the shark thrashes, goes still, and after 50 frames floats up 20 units to lie on the water.
   When the game runs it: once a frame in action 4.
   In: t, the shark. Out: nothing.

   The pieces: act[2] plays the dying animation (14) and then the floating one (15); act[3] waits 50 frames (1), lifts
   the body (2) and then holds it (3 and up).

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_DieAndFloat(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
    switch (t->act[2]) {
    /* Piece 0 (killed on this machine): the usual reaction to a hit, and one more kill counted for the target. */
    case 0:
        Enemy_RunHitReaction(t, t->kind);
        Player_CountHit(gNeptuneTarget);
        /* No "break": straight on into the start. */
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x46; /* (online) message 0x46 */
        }
        t->act[2] = 1;
        t->act[3] = 1;
        t->hp = -1;
        gEnemySets[t->set].hp = -1; /* the room's record: dead */
        t->timer0 = 50;
        t->shadowDef = NULL;
        start_motion_and_activate_banks(t, 14, 10, 0, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, D_00239D14) != 0) {
            t->act[2] = 99;
            start_motion_and_activate_banks(t, 15, 10, 0, 0.0f);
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
        /* The wait is over: set the lift's speed, its change each frame, and the height to stop at (20 units up). */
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
