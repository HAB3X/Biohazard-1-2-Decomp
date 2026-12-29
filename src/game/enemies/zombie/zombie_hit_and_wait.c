/* BOTH GAMES | game > enemies > zombie > zombie_hit_and_wait.c */
/* Zombie (type 1): Zombie_ReactToHit, which answers a hit and picks the next reaction. It runs when a shot or blow hits
   a zombie.

   Words used below: an enemy's action (act[0]) and step (act[1]) say what it is doing (docs/enemies/zombie.md lists
   them in words): action 2 grabbing or attacking, 3 reacting to a hit, 4 down. Its kind (unk4) picks how it
   behaves: kind 6 stands at its set's place, kind 9 lies in wait. */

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
void Log_NoteHelpfulHit(HitEnemy *t);
void Zombie_EnterHitReaction(HitEnemy *t);
s8 Zombie_EnterHitReactionByKind(HitEnemy *t);
void Zombie_EnterDown(HitEnemy *t);
s32 Zombie_IsInHitStep(HitEnemy *t);
s32 Zombie_IsHitStrongerThan(HitEnemy *t);
s32 Zombie_IsInDownedStep(HitEnemy *t);
s32 Zombie_IsNearlyUp(Thing *t);
s32 Zombie_IsDeadToRespawn(HitEnemy *t);
void Enemy_StartSetTimerAtStep(HitEnemy *t, u8 motion);
void Enemy_SendChangedMessage(void *t, s8 n);
void Knockback_StartRandomPair(u8 *args, u8 *slots);

/* Marks the one that hit `t` (if any) as having hit, so the hit is reported once. */
#define REPORT_HIT(t) \
    do { \
        if ((t)->unkB24 != NULL) { \
            (t)->unkB24->grabAnswer = 6; \
            (t)->grabAnswer = 6; \
        } \
        Log_NoteHelpfulHit(t); \
    } while (0)

/* Answers a hit on a zombie, whatever it is doing: it finds who hit it and from which side, plays the hit's effect,
   takes the damage (Enemy_ApplyHitDamage: it stands, is killed or is knocked down), then picks what you see by what
   it was doing:
   - grabbing (action 2): a hit in pieces 0 to 5 of its first holds breaks the grab; while it is being shaken off or
     lets go, only a killing hit, the hardest hit or a second harder hit starts a hit reaction; any hit on its placed
     grab before piece 5 kills it;
   - already reacting (action 3): a reaction that must play out only shakes it; a harder hit starts a new one;
   - down (action 4): lying, it only shakes (a killing hit keeps it down); nearly up (past frame 90 of getting up),
     as when standing; still getting up, a killing or the hardest hit puts it down again;
   - anything else: it reacts by its kind and how hard the hit was.
   A killed zombie is set to fall to the down step for its kind and pose (and to come back elsewhere when its set
   says so); a knocked-down one marks its set and tells the other players. Always returns 1.
   Called by the hit code through the zombie's hit handler when a shot or blow lands. */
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
    if (t->grabAnswer == 1) { /* it had just caught someone: drop that, and tell a character who hit it 6, shaken off */
        t->grabAnswer = 0;
        if (held != NULL && (held->type == 0 || held->type == 1)) {
            held->grabAnswer = 6;
        }
    }
    if (held != NULL) { /* behind: 1 when the attacker stands more than a quarter turn to either side of its front */
        t->behind = (u32)(u16)((u16)((s16)Geom_HeadingTo(t->pos, held->pos) - t->yaw) + 0x4000) >> 15;
    } else {
        t->behind = 0;
    }
    /* 2. The hit's effect (blood and the like), by its hit-effect row; 0x11 for a zombie with the second body (bit 0 of
       byte 0xB9B), else 1 */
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
            if (t->act[2] < 6) { /* reaching, pulling in or biting (pieces 0 to 5): the hit breaks the grab */
                REPORT_HIT(t);
                if (result) {
                    Zombie_EnterHitReaction(t);
                } else {
                    hardHit = Zombie_EnterHitReactionByKind(t);
                }
            } else if (result) { /* being shaken off or letting go: killed */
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
        } else if (Zombie_IsNearlyUp((Thing *)t) != 0) { /* nearly up: as when standing */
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
        Enemy_StartSetTimerAtStep(t, motion); /* despite the name, a down step (action 4) */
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
