/* BOTH GAMES | game > enemies > zombie > zombie_hit_and_wait.c */
/* Zombie (type 1): Zombie_ReactToHit, which answers a hit and picks the next reaction (both games), and
   Zombie_SetWait, which sets the wait before the next move (File 1's NON_MATCHING draft; the original assembly
   still builds).

   When the game runs them: Zombie_ReactToHit runs when a shot or blow hits a zombie; Zombie_SetWait whenever a
   zombie starts a new step. Times: a count set as N / gFrameStep is N 60ths of a second (gFrameStep is 2 in normal
   play, which runs 30 frames a second); a plain count lowered by 1 a frame counts 30 a second.
   Words used below: an enemy's action (act[0]) and step (act[1]) say what it is doing (docs/enemies/zombie.md lists
   them in words): action 2 grabbing or attacking, 3 reacting to a hit, 4 down. Its kind (unk4) picks how it
   behaves: kind 6 stands at its set's place, kind 9 lies in wait.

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

/* Answers a hit on a zombie, whatever it is doing: it finds who hit it and from which side, plays the hit's effect,
   takes the damage (Enemy_ApplyHitDamage: it stands, is killed or is knocked down), then picks what you see by what
   it was doing:
   - grabbing (action 2): a hit before it bites (pieces 0 to 5 of its first holds) breaks the grab; once it bites,
     only a killing hit, the hardest hit or a second harder hit makes it let go; any hit on its placed grab before
     piece 5 kills it;
   - already reacting (action 3): a reaction that must play out only shakes it; a harder hit starts a new one;
   - down (action 4): lying, it only shakes (a killing hit keeps it down); nearly up (past frame 90 of getting up),
     as when standing; still getting up, a killing or the hardest hit puts it down again;
   - anything else: it reacts by its kind and how hard the hit was.
   A killed zombie is set to fall to the down step for its kind and pose (and to come back elsewhere when its set
   says so); a knocked-down one marks its set and tells the other players. Always returns 1.
   Called by the hit code through the zombie's hit handler when a shot or blow lands.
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

    /* 1. Who hit it, and from where */
    held = Enemy_FindAttacker(t);
    t->held = held;
    if (t->unkB1E == 1) { /* its hit-report byte: 1 is a new hit; mark it (and a player who hit it) as 6, seen */
        t->unkB1E = 0;
        if (held != NULL && (held->type == 0 || held->type == 1)) {
            held->unkB1E = 6;
        }
    }
    if (held != NULL) { /* behind: 1 when the attacker stands more than a quarter turn to either side of its front */
        t->behind = (u32)(u16)((u16)((s16)Geom_HeadingTo(t->pos, held->pos) - t->yaw) + 0x4000) >> 15;
    } else {
        t->behind = 0;
    }
    /* 2. The hit's effect (blood and the like), by its hit-effect row; 0x11 when bit 0 of byte 0xB9B is set (not
       known yet), else 1 */
    handler = gHitEffects[t->handler];
    if (t->unkB9B & 1) {
        handler(t, 0x11);
    } else {
        handler(t, 1);
    }
    if (t->unk138 > 0) { /* (the byte at 0x138, not known yet) reset the attacker's frame counter at 0xD2C */
        Player_ClearFrameCounterD2C(held);
    }
    /* 3. Take the damage: result 0 it stands, 1 it is killed, 2 it is knocked down (never for kinds 6 and 9) */
    result = Enemy_ApplyHitDamage(t, held, 1000);
    if ((t->unk4 == 6 || t->unk4 == 9) && result == 2) {
        result = 0;
    }
    /* a hit that can start a new reaction, with bit 0x10 of byte 0x143 set: tint its model once (create_three_model_
       works) and mark its set (dead bit 8) so it is done only once */
    if (Zombie_IsNotInHitOrDownStep(t) != 0 && (t->unk143 & 0x10)) {
        if (!(gEnemySets[t->set].dead & 8)) {
            create_three_model_works(t, 3);
        }
        gEnemySets[t->set].dead |= 8;
    }
    t->lastAct[0] = t->act[0]; /* what it was doing when hit */
    t->lastAct[1] = t->act[1];

    /* 4. Its reaction, by what it was doing. Every branch ends in one of: a hit reaction (Zombie_EnterHitReaction
       when killed; by kind and hit strength otherwise), going down (Zombie_EnterDown), or only a small knock-back
       (Knockback_StartRandomPair: a push that fades out). hitStrength 1 is a harder hit, 2 the hardest. */
    if (t->act[0] == ZOMBIE_ACT_RUN_GRAB) { /* grabbing or attacking */
        t->flags115 |= 1; /* contact off: its grab or blow stops */
        switch (t->act[1]) {
        case 0: /* its first or second kind of hold */
        case 1:
            if (t->act[2] < 6) { /* before it bites (pieces 0 to 5): the hit breaks the grab */
                REPORT_HIT(t);
                if (result) {
                    Zombie_EnterHitReaction(t);
                } else {
                    hardHit = Zombie_EnterHitReactionByKind(t);
                }
            } else if (result) { /* biting: killed */
                Zombie_EnterHitReaction(t);
            } else if ((t->unkCEF != 0 && t->unk140 == 1) || t->unk140 == 2) { /* the hardest hit, or a second
                                                                                      harder one: it lets go */
                hardHit = Zombie_EnterHitReactionByKind(t);
            } else { /* it holds on: note one harder hit taken (unkCEF) and shake */
                t->unkCEF = 1;
                Knockback_StartRandomPair(&D_0023AD28, t->slots);
            }
            break;
        case 2: /* its third kind of hold: the hit breaks it before pieces 4 and 5, else only kills or shakes it */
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
        case 8: /* the placed grab: a hit before piece 5 (stepping back to die) kills it; later ones shake it */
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
        default: /* any other attack */
            if (result) {
                Zombie_EnterHitReaction(t);
            } else {
                hardHit = Zombie_EnterHitReactionByKind(t);
            }
            break;
        }
    } else if (t->act[0] == 3) { /* already reacting to a hit */
        if (Zombie_IsInHitStep(t) != 0) { /* a reaction a new hit does not cut short: shake only */
            Knockback_StartRandomPair(&D_0023AD28, t->slots);
        } else if (result) {
            Zombie_EnterHitReaction(t);
        } else if (Zombie_IsHitStrongerThan(t) != 0) { /* harder than the hit it is reacting to: react again */
            hardHit = Zombie_EnterHitReactionByKind(t);
        } else {
            Knockback_StartRandomPair(&D_0023AD28, t->slots);
        }
    } else if (t->act[0] == ZOMBIE_ACT_DOWNED) { /* down */
        if (Zombie_IsInDownedStep(t) != 0) { /* lying: a killing hit keeps it down for good, else it shakes */
            if (result == 1) {
                Zombie_EnterDown(t);
            } else {
                Knockback_StartRandomPair(&D_0023AD28, t->slots);
            }
        } else if (Zombie_HasFinishedActionFourMotion((Thing *)t) != 0) { /* nearly up: as when standing */
            if (result) {
                Zombie_EnterHitReaction(t);
            } else if (t->unk140 == 1 || t->unk140 == 2) {
                hardHit = Zombie_EnterHitReactionByKind(t);
            } else {
                Knockback_StartRandomPair(&D_0023AD28, t->slots);
            }
        } else if (result) { /* still getting up and killed: back down */
            Zombie_EnterDown(t);
            finished = 1;
        } else if (t->unk140 == 2) { /* still getting up, the hardest hit: back down */
            Zombie_EnterDown(t);
            hardHit = 1;
            finished = 1;
        } else {
            Knockback_StartRandomPair(&D_0023AD28, t->slots);
        }
    } else { /* any other action (moving about, hidden, doors) */
        if (result) {
            Zombie_EnterHitReaction(t);
        } else {
            hardHit = Zombie_EnterHitReactionByKind(t);
            if (t->unk4 == 6 || t->unk4 == 9) { /* kinds 6 and 9 also shake */
                Knockback_StartRandomPair(&D_0023AD28, t->slots);
            }
        }
    }

    /* 5. Killed: set the down step it falls to, and mark its set dead (1) */
    if (result == 1) {
        if (t->unk4 == 6) {
            motion = 8; /* kind 6: action 4, step 8 */
        } else if (t->unk4 == 9) {
            motion = 9; /* kind 9: step 9 */
        } else if (Zombie_IsDeadToRespawn(t) != 0) { /* it will come back elsewhere: step 10 or 11 by its fall */
            if (t->unkBA3 == 1) { /* its fall pose (unkBA3): 1 the other way */
                motion = 0xB;
            } else {
                motion = 0xA;
            }
        } else if (t->unkBA3 == 1) { /* it stays where it fell: step 2 or 0 by its fall */
            motion = 2;
        } else {
            motion = 0;
        }
        Enemy_StartReactionTimerAtStep(t, motion); /* despite the name, a down step (action 4) */
        gEnemySets[t->set].dead = 1;
    } else if (result == 2 || hardHit != 0) { /* knocked down, or the hardest hit */
        if (t->unk4 == 6) { /* kind 6: falls (action 3, step 6 in File 1) */
            t->act[0] = 3;
            t->act[1] = VER(6, 7); /* File 2 numbers its hit steps one higher from step 5 on */
        } else { /* others: mark its set (dead 2), keep its lying pose and tell the others (event 9) */
            gEnemySets[t->set].dead = 2;
            t->unkB9E = t->unkBA3 == 1 ? 2 : 0;
            Enemy_SendChangedMessage(t, 9);
        }
    }
    if (t->act[0] == ZOMBIE_ACT_DOWNED) { /* down: act[3] says whether it went down from getting up */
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
/* Sets the two waits a zombie counts down in its new step (timer and the second count unkC), by its action and step:
   for example 5 to 15 seconds on a route walk, 2 to 5 seconds in a pause, one second standing at its set's place,
   a wait by difficulty before a downed zombie gets up (-1, never, when it has no health left). A dead, lying zombie
   with bit 0 of byte 0xB9B set is sent instead to shrink away and come back elsewhere (action 4, step 7). It ends
   by Zombie_RandomiseChaseWait. Each case is commented below.
   Called by Enemy_EnterAction, Enemy_EndAction, Zombie_StartWander and many others whenever a zombie starts a step.
   Code note: a draft, not matched yet (REG-ONLY: it differs from the original in register use only, 95 words off,
   confidence high): the divisions by gFrameStep and the signed remainders come out in other instructions, so the
   game builds from the original's assembly. Next try: do the remainders on s32 temporaries. The draft is written
   from File 1's assembly.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING
void Zombie_SetWait(WaitEnemy *t) {
    u8 step;

    t->timer = 0; /* both waits start at 0 (none) */
    t->unkC = 0;
    switch (t->act[0]) {
    case ZOMBIE_ACT_MOVE: /* moving about, by step */
        switch (t->act[1]) {
        case 0x19: /* lie and wait, or idle: a short random wait (2 to 6) */
        case 0:
            t->timer = Enemy_RandomWaitFrames();
            break;
        case 0x1A: /* slow route walk, or route walk: 5 to 15 seconds */
        case 1:
            t->timer = (random_number(1) % 600 + 300) / gFrameStep;
            break;
        case 8: /* the slope walks and slope chases: 2 or 3 frames */
        case 7:
        case 3:
        case 2:
            t->timer = (random_number(1) & 1) + 2;
            break;
        case 0xD: /* chase round an obstacle: 2 or 3 frames, and a random chase variant (0 to 7) in bits 8-10 */
            t->timer = (random_number(1) & 1) + 2;
            t->timer |= (s16)((random_number(1) & 7) << 8);
            break;
        case 6: /* pause: one second on the second count, 2 to 5 seconds on the first (30 a second) */
            t->unkC = 60 / gFrameStep;
            t->timer = random_number(1) % 4 * 30 + 60;
            break;
        case 0x1C: /* lie after a grab: 3 seconds, and 4 to 8 seconds */
            t->unkC = 180 / gFrameStep;
            t->timer = random_number(1) % 5 * 30 + 120;
            break;
        case 4: /* chase: a random 0 to 7, and 2 or 3 frames */
            t->unkC = random_number(1) & 7;
            t->timer = (random_number(1) & 1) + 2;
            break;
        case 0xA: /* patrol: a random 0 to 7, and 3 to 6 seconds */
            t->unkC = random_number(1) & 7;
            t->timer = random_number(1) % 4 * 30 + 90;
            break;
        case 0x18: /* stand at its set's place: one second */
            t->timer = 30;
            break;
        case 0x1D: /* go to the target's node: the second count from unk9A */
            t->unkC = t->unk9A;
            break;
        case 0x1F: /* walk after the target: 2 seconds, and 1 to 4 seconds */
            t->unkC = 120 / gFrameStep;
            t->timer = ((random_number(1) & 3) * 60 + 60) / gFrameStep;
            break;
        case 0x24: /* lie for a while: 2 seconds */
            t->timer = 120 / gFrameStep;
            break;
        }
        break;
    case ZOMBIE_ACT_RUN_GRAB: /* its first and second holds: 4 to 7 on the second count */
        switch (t->act[1]) {
        case 0:
        case 1:
            t->unkC = (random_number(1) & 3) + 4;
            break;
        }
        break;
    case ZOMBIE_ACT_DOWNED: /* down */
        if (t->unk4 == 6) { /* kind 6: a wait by difficulty before it gets up */
            t->timer = Enemy_RollWaitByDifficulty((Enemy *)t, t->unkC2A);
            break;
        }
        step = t->act[1];
        if ((t->unkB9B & 1) && t->hp < 0 && (step == 0 || step == 2)) {
            /* dead, lying, with bit 0 of byte 0xB9B set: it shrinks away and comes back elsewhere (step 7) */
            t->act[2] = step >> 1;
            t->act[1] = 7;
        } else if ((step < 4 && (step & 1) == 0) || step == 9) { /* lying (step 0 or 2) or fading out (9) */
            if (t->hp > 0) { /* health left: a wait by difficulty before it gets up */
                t->timer = Enemy_RollWaitByDifficulty((Enemy *)t, t->unkC2A);
            } else { /* none: -1, it never gets up */
                t->timer = -1;
            }
        }
        break;
    }
    Zombie_RandomiseChaseWait((Enemy *)t); /* a zombie with a target also gets a random 0 to 7 */
}
#endif
#undef MATS_SLOT
s32 Geom_HeadingTo(const f32 *a, const f32 *b);

extern u8 gFrameStep;
