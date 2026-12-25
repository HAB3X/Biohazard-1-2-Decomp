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
/* Gets an enemy back on its feet after a hit: clears its hit state and sets its posture upright (D_006F4D2C). A
   variant with unk4 set that has lost 1000 more hit points since its last stagger staggers (action 2, sub-step 4),
   and its next stagger point drops by 1000; any other picks its next action (func_006D3A80). Many scripted enemy
   steps call it when a reaction ends (Scr_MotionStepSpawningFloorEffects, func_006D11C0 and others).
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
/* Asks whether this machine runs the enemy (Enemy_IsRunByThisMachine). When another player's machine runs it, the
   enemy waits instead (action 5) for one of four waits from D_0023B3D0 (frames, 30 a second, divided by the frame
   step) and the answer is 1; else 0. The scripted pick steps ask it first (Scr_PickRangeAction, func_006D3A80).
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

/* Whether player p is hidden from enemy t (Enemy_IsPlayerHidden). Thanatos's scripted chase steps ask it
   (Thanatos_ScriptedChaseWalkStep, Thanatos_ScriptedChaseRunStep).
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

/* Takes a hit on Thanatos in its second update (Thanatos_UpdateScripted; Thanatos_TakeHit is the first one's): notes
   the attacker and from which eighth around it the hit came, shows the hit effect and takes up to 500 damage (a
   fifth of it, and it turns on the attacker, unless it is in its reaction 4). In reaction 4 it ignores the hit
   through most of the first motion and staggers late in the second. A kill starts action 4 and sets event flags 0x9C
   and 0x9B (variant 0xB) or 0x9A; damage result 2 starts action 2/3, any other action 3/1. Returns 1 when it started
   an action. It runs every frame Thanatos is hit while the room script runs it (Thanatos_UpdateScripted).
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
            Knockback_StartRandomPair(&D_0023B3A8, (u8 *)t + 0xCD8);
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
