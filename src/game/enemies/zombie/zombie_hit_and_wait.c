/* BOTH GAMES | game > enemies > zombie > zombie_hit_and_wait.c */
/* Zombie (type 1): Zombie_ReactToHit, which answers a hit and picks the next reaction (both games), and
   Zombie_SetWait, which sets the wait before the next move (File 1's NON_MATCHING draft; the original assembly
   still builds).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "clearbytes.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "thing.h"
#include "enemy_update.h"
#include "game_types.h"
#include "game_enemies_zombie_decls.h"
#include "enums/act_zombie.h"

#ifdef VERSION_F2
/* File 2's own copies of three helpers Zombie_ReactToHit calls, under their File 2 names. */
#define Zombie_EnterHitReaction Zombie_StartHurtStep
#define Zombie_IsHitStrongerThan Zombie_IsStrongerHit
#define Zombie_IsDeadToRespawn Zombie_IsDeadToRespawnB
#endif

/* An enemy as the hit-reaction code sees it. */

extern void (*gHitEffects[])(HitEnemy *t, u8 a);
void *Enemy_FindAttacker();
s32 Geom_HeadingTo(const f32 *a, const f32 *b);
void Player_ClearFrameCounterD2C(void *o);
s32 Enemy_ApplyHitDamage();
s32 Zombie_IsNotInHitOrDownStep(HitEnemy *t);
void create_three_model_works();
void Net_ReportHit(HitEnemy *t);
void Zombie_EnterHitReaction(HitEnemy *t);
s8 Zombie_EnterHitReactionByKind(HitEnemy *t);
void Zombie_EnterDown(HitEnemy *t);
s32 Zombie_IsInHitStep(HitEnemy *t);
s32 Zombie_IsHitStrongerThan(HitEnemy *t);
s32 Zombie_IsInDownedStep(HitEnemy *t);
s32 Zombie_HasFinishedActionFourMotion(Thing *t);
s32 Zombie_IsDeadToRespawn(HitEnemy *t);
void Enemy_StartReactionTimerAtStep(HitEnemy *t, u8 motion);
void Enemy_SendChangedMessage(void *t, s8 n);
void Knockback_StartRandomPair(u8 *args, u8 *slots);

/* Marks the one that hit `t` (if any) as having hit, so the hit is reported once. */
#define REPORT_HIT(t) \
    do { \
        if ((t)->unkB24 != NULL) { \
            (t)->unkB24->unkB1E = 6; \
            (t)->unkB1E = 6; \
        } \
        Net_ReportHit(t); \
    } while (0)

/* Reacts to a hit on an enemy that is in a hit-reaction action: reports the hit, takes its damage and picks its next
   reaction from its action and step. Always returns 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Zombie_ReactToHit(HitEnemy *t) {
    HitEnemy *held;
    void (*handler)(HitEnemy *, u8);
    u8 result;
    s32 hardHit = 0;
    s8 finished = 0;
    u8 motion;

    held = Enemy_FindAttacker(t);
    t->held = held;
    if (t->unkB1E == 1) {
        t->unkB1E = 0;
        if (held != NULL && (held->type == 0 || held->type == 1)) {
            held->unkB1E = 6;
        }
    }
    if (held != NULL) {
        t->behind = (u32)(u16)((u16)((s16)Geom_HeadingTo(t->pos, held->pos) - t->yaw) + 0x4000) >> 15;
    } else {
        t->behind = 0;
    }
    handler = gHitEffects[t->handler];
    if (t->unkB9B & 1) {
        handler(t, 0x11);
    } else {
        handler(t, 1);
    }
    if (t->unk138 > 0) {
        Player_ClearFrameCounterD2C(held);
    }
    result = Enemy_ApplyHitDamage(t, held, 1000);
    if ((t->unk4 == 6 || t->unk4 == 9) && result == 2) {
        result = 0;
    }
    if (Zombie_IsNotInHitOrDownStep(t) != 0 && (t->unk143 & 0x10)) {
        if (!(gEnemySets[t->set].dead & 8)) {
            create_three_model_works(t, 3);
        }
        gEnemySets[t->set].dead |= 8;
    }
    t->lastAct[0] = t->act[0];
    t->lastAct[1] = t->act[1];

    if (t->act[0] == ZOMBIE_ACT_RUN_GRAB) {
        t->flags115 |= 1;
        switch (t->act[1]) {
        case 0:
        case 1:
            if (t->act[2] < 6) {
                REPORT_HIT(t);
                if (result) {
                    Zombie_EnterHitReaction(t);
                } else {
                    hardHit = Zombie_EnterHitReactionByKind(t);
                }
            } else if (result) {
                Zombie_EnterHitReaction(t);
            } else if ((t->unkCEF != 0 && t->unk140 == 1) || t->unk140 == 2) {
                hardHit = Zombie_EnterHitReactionByKind(t);
            } else {
                t->unkCEF = 1;
                Knockback_StartRandomPair(&D_0023AD28, t->slots);
            }
            break;
        case 2:
            if (t->act[2] < 4) {
                REPORT_HIT(t);
                if (result) {
                    Zombie_EnterHitReaction(t);
                } else {
                    hardHit = Zombie_EnterHitReactionByKind(t);
                }
            } else if (result) {
                Zombie_EnterHitReaction(t);
            } else {
                Knockback_StartRandomPair(&D_0023AD28, t->slots);
            }
            break;
        case 8:
            if (t->act[2] < 5) {
                REPORT_HIT(t);
                t->hp = 0; /* no health left */
                result = 1;
                Zombie_EnterHitReaction(t);
            } else {
                Knockback_StartRandomPair(&D_0023AD28, t->slots);
                return 1;
            }
            break;
        default:
            if (result) {
                Zombie_EnterHitReaction(t);
            } else {
                hardHit = Zombie_EnterHitReactionByKind(t);
            }
            break;
        }
    } else if (t->act[0] == 3) {
        if (Zombie_IsInHitStep(t) != 0) {
            Knockback_StartRandomPair(&D_0023AD28, t->slots);
        } else if (result) {
            Zombie_EnterHitReaction(t);
        } else if (Zombie_IsHitStrongerThan(t) != 0) {
            hardHit = Zombie_EnterHitReactionByKind(t);
        } else {
            Knockback_StartRandomPair(&D_0023AD28, t->slots);
        }
    } else if (t->act[0] == ZOMBIE_ACT_DOWNED) {
        if (Zombie_IsInDownedStep(t) != 0) {
            if (result == 1) {
                Zombie_EnterDown(t);
            } else {
                Knockback_StartRandomPair(&D_0023AD28, t->slots);
            }
        } else if (Zombie_HasFinishedActionFourMotion((Thing *)t) != 0) {
            if (result) {
                Zombie_EnterHitReaction(t);
            } else if (t->unk140 == 1 || t->unk140 == 2) {
                hardHit = Zombie_EnterHitReactionByKind(t);
            } else {
                Knockback_StartRandomPair(&D_0023AD28, t->slots);
            }
        } else if (result) {
            Zombie_EnterDown(t);
            finished = 1;
        } else if (t->unk140 == 2) {
            Zombie_EnterDown(t);
            hardHit = 1;
            finished = 1;
        } else {
            Knockback_StartRandomPair(&D_0023AD28, t->slots);
        }
    } else {
        if (result) {
            Zombie_EnterHitReaction(t);
        } else {
            hardHit = Zombie_EnterHitReactionByKind(t);
            if (t->unk4 == 6 || t->unk4 == 9) {
                Knockback_StartRandomPair(&D_0023AD28, t->slots);
            }
        }
    }

    if (result == 1) {
        if (t->unk4 == 6) {
            motion = 8;
        } else if (t->unk4 == 9) {
            motion = 9;
        } else if (Zombie_IsDeadToRespawn(t) != 0) {
            if (t->unkBA3 == 1) {
                motion = 0xB;
            } else {
                motion = 0xA;
            }
        } else if (t->unkBA3 == 1) {
            motion = 2;
        } else {
            motion = 0;
        }
        Enemy_StartReactionTimerAtStep(t, motion);
        gEnemySets[t->set].dead = 1;
    } else if (result == 2 || hardHit != 0) {
        if (t->unk4 == 6) {
            t->act[0] = 3;
            t->act[1] = VER(6, 7); /* File 2 numbers its hit steps one higher from step 5 on */
        } else {
            gEnemySets[t->set].dead = 2;
            t->unkB9E = t->unkBA3 == 1 ? 2 : 0;
            Enemy_SendChangedMessage(t, 9);
        }
    }
    if (t->act[0] == ZOMBIE_ACT_DOWNED) {
        t->act[3] = finished;
    }
    return 1;
}

/* An enemy as the wait-time code sees it. */
typedef struct {
    u8 pad0[4];
    u8 unk4;                /* 0x04 */
    u8 pad5[3];
    u8 act[4];              /* 0x08: action, its step and pieces */
    s16 unkC;               /* 0x0C: a second countdown */
    s16 timer;              /* 0x0E: frames to wait */
    u8 pad10[0x9A - 0x10];
    s16 unk9A;              /* 0x09A */
    u8 pad9C[0x544 - 0x9C];
    s16 hp;                 /* 0x544 */
    u8 pad546[0xB9B - 0x546];
    u8 unkB9B;              /* 0xB9B */
    u8 padB9C[0xC2A - 0xB9C];
    u8 unkC2A;              /* 0xC2A */
} WaitEnemy;

extern u8 gFrameStep;           /* frames per game frame */
/* Sets an enemy's wait before its next move from its action and step: a fixed, random or difficulty-scaled number of
   frames (-1 when a downed fighter should not wait at all).
   File 1 only. */
/* REG-ONLY, 95 words off, confidence high: asm read in full; the divisions by the frame-rate byte and the signed
   remainders compile to different shift and compare sequences; next: try the remainders on s32 temporaries
   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING
void Zombie_SetWait(WaitEnemy *t) {
    u8 step;

    t->timer = 0;
    t->unkC = 0;
    switch (t->act[0]) {
    case ZOMBIE_ACT_MOVE:
        switch (t->act[1]) {
        case 0x19:
        case 0:
            t->timer = Enemy_RandomWaitFrames();
            break;
        case 0x1A:
        case 1:
            t->timer = (random_number(1) % 600 + 300) / gFrameStep;
            break;
        case 8:
        case 7:
        case 3:
        case 2:
            t->timer = (random_number(1) & 1) + 2;
            break;
        case 0xD:
            t->timer = (random_number(1) & 1) + 2;
            t->timer |= (s16)((random_number(1) & 7) << 8);
            break;
        case 6:
            t->unkC = 60 / gFrameStep;
            t->timer = random_number(1) % 4 * 30 + 60;
            break;
        case 0x1C:
            t->unkC = 180 / gFrameStep;
            t->timer = random_number(1) % 5 * 30 + 120;
            break;
        case 4:
            t->unkC = random_number(1) & 7;
            t->timer = (random_number(1) & 1) + 2;
            break;
        case 0xA:
            t->unkC = random_number(1) & 7;
            t->timer = random_number(1) % 4 * 30 + 90;
            break;
        case 0x18:
            t->timer = 30;
            break;
        case 0x1D:
            t->unkC = t->unk9A;
            break;
        case 0x1F:
            t->unkC = 120 / gFrameStep;
            t->timer = ((random_number(1) & 3) * 60 + 60) / gFrameStep;
            break;
        case 0x24:
            t->timer = 120 / gFrameStep;
            break;
        }
        break;
    case ZOMBIE_ACT_RUN_GRAB:
        switch (t->act[1]) {
        case 0:
        case 1:
            t->unkC = (random_number(1) & 3) + 4;
            break;
        }
        break;
    case ZOMBIE_ACT_DOWNED:
        if (t->unk4 == 6) {
            t->timer = Enemy_RollWaitByDifficulty((Enemy *)t, t->unkC2A);
            break;
        }
        step = t->act[1];
        if ((t->unkB9B & 1) && t->hp < 0 && (step == 0 || step == 2)) {
            t->act[2] = step >> 1;
            t->act[1] = 7;
        } else if ((step < 4 && (step & 1) == 0) || step == 9) {
            if (t->hp > 0) {
                t->timer = Enemy_RollWaitByDifficulty((Enemy *)t, t->unkC2A);
            } else {
                t->timer = -1;
            }
        }
        break;
    }
    Zombie_RandomiseChaseWait((Enemy *)t);
}
#endif
#undef MATS_SLOT
s32 Geom_HeadingTo(const f32 *a, const f32 *b);

extern u8 gFrameStep;
