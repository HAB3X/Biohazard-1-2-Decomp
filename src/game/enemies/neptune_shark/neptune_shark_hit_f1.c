/* FILE 1 ONLY | game > enemies > neptune shark > neptune_shark_hit_f1.c */
/* Mutant shark Neptune (type 26), File 1: its start position, taking a hit (Neptune_TakeHit, Neptune_Flinch) and
   starting
   its idle and attack actions. */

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

/* Puts the shark at its start: level with the player in z, or at a random point along the pool two times in three,
   facing across the pool.
   File 1 only. */
#ifdef NON_MATCHING /* 9 words: the random numbers are in other registers, an argument is set an instruction later */
void Neptune_PickStartPosition(Thing *t) {
    u32 pick;
    u32 n;

    FIELD(t, u32, 0x38) = 0x43E10000;
    t->pos[2] = gNeptuneTarget->pos[2];
    t->rot[1] = 0x4000;
    pick = ((random_number(1) & 0xFFFF) % 3U) & 0xFFFF;
    if (pick != 0) {
        n = ((random_number(1) & 0xFFFF) % 20U) & 0xFFFF;
        t->pos[2] = (f32)0x1644 + 100.0f * (f32)n;
    }
}
#endif

/* Action 3, steps 0 to 2. Flinches from a hit: motion 0xC, or 0xD after the hardest (step 2), then starts over.
   File 1 only. */
void Neptune_Flinch(Thing *t) {
    s32 motion;

    switch (t->act[2]) {
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x3E;
        }
        t->act[2] = 1;
        t->turnStep = D_0023B0B0[t->hitWhere];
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) != 0) {
            Neptune_ResetForNextAttack(t);
        }
        break;
    }
}

/* Starts action 1 at step 0, or at step 1 for the second kind of shark.
   File 1 only. */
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

/* Starts action 1 at step 0, or action 2 at step 1 for the second kind of shark.
   File 1 only. */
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

/* Takes a hit: remembers the attacker and the side it came from (unkB1F, in quarter turns), takes the damage off and
   starts action 3 at the step for how hard it was (hitStrength). Returns 0, with action 4 started, when the hit kills
   it.
   File 1 only. */
s32 Neptune_TakeHit(Thing *t) {
    s8 result;

    D_0023BFA8 = Enemy_FindAttacker(t);
    t->attacker = D_0023BFA8;
    t->hitWhere = (u16)((u32)(u16)(return_cached_target_bearing_relative(t, D_0023BFA8) & 0xC000) >> 14);
    *(s16 *)t->unk10 = 8 / gFrameStep;
    ((Neptune *)t)->unk115 |= 1;
    result = Enemy_ApplyHitDamage(t, D_0023BFA8, 1000);
    gHitEffects[t->hitKind](t, 0x1A);
    gEnemySets[t->set].hp = t->hp;
    Player_ClearFrameCounterD2C(D_0023BFA8);
    if (result == 1) {
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        t->act[0] = NEPTUNE_SHARK_ACT_DIE_AND_FLOAT;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        Player_CountHit(D_0023BFA8);
        return 0;
    }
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

/* In an online session, tells the other players about the shark's new action.
   File 1 only. */
void Neptune_SendActionOnline(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        Enemy_SendChangedMessage(t, t->tellOthers);
    }
}

/* Action 4: plays its death motion (14 then 15), counts a kill for the target and floats up 20 units after 50
   frames.
   File 1 only. */
void Neptune_DieAndFloat(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
    switch (t->act[2]) {
    case 0:
        Enemy_RunHitReaction(t, t->kind);
        Player_CountHit(gNeptuneTarget);
        /* fall through */
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x46;
        }
        t->act[2] = 1;
        t->act[3] = 1;
        t->hp = -1;
        gEnemySets[t->set].hp = -1;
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
