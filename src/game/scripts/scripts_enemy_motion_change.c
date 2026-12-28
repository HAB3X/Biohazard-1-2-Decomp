/* BOTH GAMES | game > scripts > scripts_enemy_motion_change.c */
/* GAME.BIN: the room script's Thanatos and enemies like it: getting up after a hit, waiting while another machine
   runs it, a hidden-player test, and Thanatos's hit handler.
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
#include "actor_steps_f2.h"
#include "caterpillar.h"
#include "thanatos.h"
#include "game_scripts_decls.h"
#include "script_range_step.h"
#include "game_enemies_thanatos_decls.h"

void func_006D3A80(Thing *t);
u8 Enemy_IsPlayerHidden(Thing *t, s8 p);

/* NOT USED BY FILE 2: its own is in game/enemies/enemy_brain_steps_f2.c. */
/* Gets a scripted Thanatos back on its feet after a hit. You see it stand up and carry on.
   It clears its hit state, puts back its normal shadow and hit shape (the box hits are tested against), and stands it
   upright (the first posture of its table). Then one of two things:
   - a Thanatos with its mark byte set (unk4; what the mark is is not known yet) whose health is at or below its
     stagger line starts action 2 (attack), step 4, and the line moves to 1000 health points below its health;
   - any other picks its next action (func_006D3A80, below).
   The scripted Thanatos's steps also call it when an attack or a wait ends (Scr_MotionStepSpawningFloorEffects,
   func_006D11C0 and others).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Enemy_RecoverFromHit(Thing *t) {
    t->unkD65 = 0;
    t->unkD48 = 0;
    t->knockDown = 0;
    t->shadowDef = D_00707D74[0];
    t->hitShape = D_0023B31C[0];
    t->postureQuat = *D_006F4D2C[0][1];
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    if (t->unk4 != 0 && t->staggerHp >= t->hp) {
        t->staggerHp = t->hp - 1000;
        t->act[0] = 2;
        t->act[1] = 4;
        t->act[2] = 0xFF;
        t->act[3] = 0;
    } else {
        func_006D3A80(t);
    }
}

/* NOT USED BY FILE 2: its own is in game/scripts/scripts_12_f2.c. */
/* Online, only one machine decides what an enemy does. This asks whether ours does (Enemy_IsRunByThisMachine). When
   another player's machine runs the enemy, ours makes it wait (action 5): you see it stand still until that machine's
   next order arrives. The wait is one of four picked at random from a table (D_0023B3D0: 120, 180, 180 or 300
   sixtieths of a second, so 2, 3, 3 or 5 seconds; dividing by gFrameStep turns it into frames). Returns 1 when it
   made the enemy wait, else 0. The scripted pick steps ask it first (Scr_PickRangeAction, func_006D3A80).
   Games: File 1 only.
   Versions: Japanese. */
s32 func_006D4380(Thing *t) {
    if ((u8)Enemy_IsRunByThisMachine(t) == 0) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->timer1 = D_0023B3D0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        return 1;
    }
    return 0;
}

/* Whether player p is out of enemy t's sight (Enemy_IsPlayerHidden answers; it is not about hiding in a locker).
   Thanatos's scripted chase steps ask it every frame they run, to decide whether to keep chasing that player
   (Thanatos_ScriptedChaseWalkStep, Thanatos_ScriptedChaseRunStep). Returns 1 when hidden, else 0.
   Games: Both games.
   Versions: Japanese. */
s8 func_006D4040(Thing *t, s32 p) {
    return Enemy_IsPlayerHidden(t, (s8)p);
}

#ifdef VERSION_F1
extern DrawObjFull *D_0023C024;   /* who hit it last */
extern u8 D_0023B3A8;
void Knockback_StartRandomPair(u8 *args, u8 *slots);
s32 Enemy_ClassifyMotion(Thing *t);
void Enemy_StartRandomAttack(Thing *t);

/* Takes a hit on Thanatos while the room script runs it (Thanatos_UpdateScripted; Thanatos_TakeHit is the normal
   one). It runs on each frame Thanatos is hit; you see the hit effect and Thanatos flinch, turn on you or go down.
   Steps:
   1. On the machine that runs it, a hit that starts hurt step 0xB first drops its health to 1, so the hit kills it.
   2. Notes the attacker, works out which eighth around Thanatos the hit came from (0 to 7), and shows hit effect
      0x2B.
   3. Unless it is in hit reaction 4 (what reaction 4 looks like is not known yet), the damage is cut to a fifth and
      it turns on the attacker.
   4. Takes the damage (Enemy_ApplyHitDamage; 500 is the knock-down limit: hits add to a count, and reaching 500
      answers 2).
   5. Outside reaction 4 only a kill goes on; any other hit returns 0. In reaction 4 it ignores the hit through most of
      the first motion (returns 0) and staggers late in the second (a random knock-back, returns 1).
   6. A kill makes it unhittable and starts action 4. Only a Thanatos with its mark byte set (unk4; not known yet)
      then sets event flags 0x9C and 0x9B (hurt step 0xB) or 0x9C and 0x9A, and returns 1; with the byte 0 it
      returns 0 even though action 4 started.
   7. Knock-down limit reached (answer 2): it starts a random attack (action 2) and returns 1.
   8. Any other hit starts action 3 (hurt), step 1, and returns 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Thanatos_TakeHitB(Thing *t) {
    s16 ang[4];
    s8 result;
    u8 phase;

    if (Enemy_IsRunByThisMachine(t) && t->hurtStep == 0xB) {
        t->hp = 1;
    }
    Enemy_RollWaitByDifficulty(t, t->unkC2A);
    D_0023C024 = Enemy_FindAttacker(t);
    t->partner = D_0023C024;
    get_angles_between_characters((DrawObjFull *)t, D_0023C024, ang);
    t->hitWhere = (u16)((u32)(u16)(t->rot[1] - ang[1]) >> 13);
    t->hitWhere &= 7;
    t->hitShape = D_0023B31C[0];
    t->timer2 = 8 / gFrameStep;
    Player_ClearFrameCounterD2C(D_0023C024);
    gHitEffects[t->hitKind](t, 0x2B);
    if (t->hitMotion != 4) {
        t->damage /= 5;
        Enemy_SwitchTargetToAttacker(t, t->unkC24);
        if (t->enemyFlags & 0x20) {
            t->tellOthers = 0x58;
        }
    }
    result = Enemy_ApplyHitDamage(t, D_0023C024, 500);
    if (t->hitMotion != 4) {
        if (result != 1) {
            return 0;
        }
    } else {
        phase = Enemy_ClassifyMotion(t);
        if (phase == 1) {
            return 0;
        }
        if (phase == 2) {
            FIELD(t, u8, 0xCE8) = 0;
            FIELD(t, u8, 0xCFC) = 0;
            Knockback_StartRandomPair(&D_0023B3A8, (u8 *)t + ENM(0xCD8));
            return 1;
        }
    }
    if (result == 1) {
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        Player_CountHit(D_0023C024);
        if (t->unk4 != 0) {
            if (t->hurtStep == 0xB) {
                EvFlag_PutAsOurs(0x9C, 1);
                EvFlag_PutAsOurs(0x9B, 1);
            } else {
                EvFlag_PutAsOurs(0x9C, 1);
                EvFlag_PutAsOurs(0x9A, 1);
            }
            return 1;
        }
        return 0;
    }
    if (result == 2) {
        Enemy_StartRandomAttack(t);
        if (t->act[0] == 2) {
            t->enemyFlags &= ~0x20;
        }
        return 1;
    }
    t->act[0] = 3;
    t->act[1] = 1;
    t->act[2] = 0xFF;
    t->act[3] = 0;
    return 1;
}
#endif
