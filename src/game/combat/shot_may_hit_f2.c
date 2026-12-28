// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > combat > shot_may_hit_f2.c */
/* Whom an attack may hit in File 2. The three sweeps in hit_sweeps_f2.c ask it about every target before they test
   whether the attack reaches it. */

#include "common.h"
#include "enums/actor_type.h"
#include "hit_sweep_f2.h"

/* Tells whether an attack may hit a target at all: 1 or 0. It may when the attack's `targets` has the bit for that kind
   of target; a player who is dying counts as an enemy. It never hits its own attacker or the attacker's holder, unless
   HIT_TARGET_ATTACKER is set, and an enemy's attack never hits an enemy of the same type. With the game rule
   RULE_HIT_PLAYERS an attack on enemies hits every player as well.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Shot_MayHit(HitSweep *h, HitTarget *t) {
    u8 targets = h->targets;

    if (!(targets & HIT_TARGET_ATTACKER)) {
        if (h->owner == t) {
            return 0;
        }
        if (h->owner->holder == t) {
            return 0;
        }
    }
    if ((gRuleBits[0] & RULE_HIT_PLAYERS) && (targets & HIT_TARGET_ENEMY)) {
        if (t->type == ACTOR_TYPE_PLAYER) {
            /* match: neither test can fail here, as `targets` has the enemy bit and the players' bit is added; without
               them the function is 14 instructions short. */
            if (t->status & 0x20) {
                if (!((targets | HIT_TARGET_PLAYER | HIT_TARGET_NPC) & HIT_TARGET_ENEMY)) {
                    return 0;
                }
            } else if (!((targets | HIT_TARGET_PLAYER | HIT_TARGET_NPC) & HIT_TARGET_PLAYER)) {
                return 0;
            }
        } else if (t->type == ACTOR_TYPE_ENEMY) {
            if (h->owner->type == ACTOR_TYPE_ENEMY) {
                if (h->owner->kind == t->kind) {
                    return 0;
                }
            } else if (h->owner->holder != NULL && h->owner->holder->type == ACTOR_TYPE_ENEMY &&
                       h->owner->holder->kind == t->kind) {
                return 0;
            }
            if (!((targets | HIT_TARGET_PLAYER) & D_2496E4[t->type])) {
                return 0;
            }
        } else if (!((targets | HIT_TARGET_PLAYER) & D_2496E4[t->type])) {
            return 0;
        }
    } else {
        if (t->type == ACTOR_TYPE_PLAYER) {
            if (t->status & 0x20) {
                if (!(targets & HIT_TARGET_ENEMY)) {
                    return 0;
                }
            } else if (!(targets & HIT_TARGET_PLAYER)) {
                return 0;
            }
        } else if (t->type == ACTOR_TYPE_ENEMY) {
            if (h->owner->type == ACTOR_TYPE_ENEMY) {
                if (h->owner->kind == t->kind) {
                    return 0;
                }
            } else if (h->owner->holder != NULL && h->owner->holder->type == ACTOR_TYPE_ENEMY &&
                       h->owner->holder->kind == t->kind) {
                return 0;
            }
            if (!(targets & D_2496E4[t->type])) {
                return 0;
            }
        } else if (!(targets & D_2496E4[t->type])) {
            return 0;
        }
    }
    return 1;
}
