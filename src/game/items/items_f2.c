/* FILE 2 ONLY | game > items > items_f2.c */
/* Items and weapons, File 2: how much damage an attack does to an enemy, a draft for special pick-ups, and reading a
   value off an animation curve.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "ver.h"
#include "actord.h"
#include "options.h"
#include "gamecond.h"
#include "rwork.h"
#include "batch_gameplay_step.h"
#include "game_items_types.h"
#include "game_items_f2_decls.h"

extern u8 gRoomItemId[];
#ifdef NON_MATCHING /* registers: the original masks the id into a2 and keeps a1 for the call; 14 words off */
void Actor_EnterStepB6(DrawObjFull *a);
void Actor_EnterStepB8(DrawObjFull*);
#endif


/* Works out the damage a character's attack does to an enemy.

   In: a, the enemy; b, the attacker; rec, the attack's record (byte 0x13 is the weapon's number); mult, a multiplier.
   Out: the damage; and in *out, how hard the enemy reacts (0 to 2).
        weapon numbers 0xC8 and up: the attack's own damage, times the attacker's damage scale
        weapon numbers 0x90 to 0xC7: no damage
        any other: the weapon's power (table D_00740E90) times a percentage from the enemy type's table, which has
        three columns by distance (under 140 game units, under 600, further), times the attacker's damage scale and mult
   A mult over 1 makes the reaction one step harder. The enemy also keeps the highest value any weapon that hit it has
   in the table D_0074C710 (at 0xC52).
   Runs when a character's attack hits an enemy; no C function calls it yet (its callers are still assembly).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s16 Attack_CalcEnemyDamage(Thing *a, DrawObjFull *b, u8 *rec, u8 *out, f32 mult) {
    f32 f;
    f32 dist;
    s16 band;
    s32 v;
    s16 d;
    s16 r;
    u8 *tbl;
    s16 *e;
    s16 t;

    if (rec[0x13] >= 0xC8) {
        *out = rec[0x11];
        return (f32)*(s16 *)(rec + 2) * b->damageScale;
    }
    if (rec[0x13] > 0x8F) {
        *out = 0;
        return 0;
    }
    dist = flvecCalcDistance(a->pos, b->pos);
    if (dist < 140.0f) {
        band = 0;
    } else if (dist < 600.0f) {
        band = 1;
    } else {
        band = 2;
    }
    tbl = D_0074BF30[a->kind];
    if (tbl != NULL) {
        e = (s16 *)(tbl + (band + rec[0x13] * 3) * 4);
        v = e[0];
        *out = e[1];
    } else {
        *out = 0;
        v = 0x64;
    }
    t = D_00740E90[rec[0x13]];
    d = t * (s16)v / 100;
    f = (f32)d * b->damageScale;
    f = f * mult;
    f = f < -32767.0f ? -32767.0f : (f > 32767.0f ? 32767.0f : f);
    r = f;
    if (!(mult <= 1.0f)) {
        if (*out < 2) {
            (*out)++;
        }
    }
    if (FIELD(a, s16, 0xC52) < D_0074C710[rec[0x13]]) {
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: stored through an
           integer address; FIELD(a, s16, 0xC52) gives 2 other words. */
        *(s16 *)((s32)a + 0xC52) = D_0074C710[rec[0x13]];
    }
    return r;
}

/* Attack_CalcEnemyDamage for a target that is no enemy: the percentage depends on the weapon and the distance alone,
   and rule bit 8 doubles the damage.
   File 2 only. */
s16 Attack_CalcPlainDamage(Thing *a, DrawObjFull *b, u8 *rec, u8 *out, f32 mult) {
    f32 f;
    f32 dist;
    s16 band;
    s32 v;
    s16 d;
    s16 r;
    s16 *e;
    s16 t;

    if (rec[0x13] >= 0xC8) {
        *out = rec[0x11];
        return ((AttackData *)rec)->damage;
    }
    if (rec[0x13] > 0x8F) {
        *out = 0;
        return 0;
    }
    dist = flvecCalcDistance(a->pos, b->pos);
    if (dist < 140.0f) {
        band = 0;
    } else if (dist < 600.0f) {
        band = 1;
    } else {
        band = 2;
    }
    e = D_0074C050[band + rec[0x13] * 3];
    v = e[0];
    *out = e[1];
    t = D_00740E90[rec[0x13]];
    d = t * v / 100;
    f = (f32)d * b->damageScale;
    f = f * mult;
    if (gRuleBits[0] & 8) {
        f = f * 2.0f;
    }
    f = f < -32767.0f ? -32767.0f : (f > 32767.0f ? 32767.0f : f);
    r = f;
    if (!(mult <= 1.0f)) {
        if (*out < 2) {
            (*out)++;
        }
    }
    return r;
}
#ifdef NON_MATCHING /* registers: the original masks the id into a2 and keeps a1 for the call; 14 words off */

/* Handles picking up one of a few special items, by the item's kind. Returns 1 when the kind was one of them.

   Not matched yet (see the note above).
   Runs when a reaction step starts (Reaction2A_EnterStep41).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0061FFC0(ActorD *a, s32 id) {
    switch (*(u16 *)(gRoomItemId + (id & 0xFF) * 0x3C)) {
    case 0x193:
        Actor_EnterStepB6(a);
        break;
    case 0xA0:
        if (is_locally_controlled_actor((Character *)a) == 1) {
            *(u8 *)0x38AE15 = 1;
            *(s32 *)0x38ADE4 += 1;
        }
    case 0x3201:
    case 0x2B02:
    case 0x2CF4:
        Actor_EnterStepB8(a, id);
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

/* Reads a value off a curve made of points (value, time), joined by straight lines.

   In: k, the points; t, the time; n, how many points; end, a flag to set. Out: the value at time t. Before the first
   point: the first value. Past the last point: the last value, and *end is set to 1.
   Used by curve-driven motions (Curve_SetOwnerMatrixF2, evaluate_curve_matrix).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
f32 interpolate_key_pairs_and_mark_end(KeyPair *k, s32 t, s32 n, s32 *end) {
    s32 i;
    s32 j;
    KeyPair *p;
    KeyPair *q;
    f32 r;

    for (i = 0; i < n; i++) {
        if (k[i].t > t) {
            break;
        }
    }
    if (i == n) {
        *end = 1;
        return k[i - 1].v;
    }
    if (i == 0) {
        return k[0].v;
    }
    j = i - 1;
    q = &k[j];
    p = &k[i];
    r = (f32)(t - q->t) / (f32)(p->t - q->t);
    return q->v + r * (p->v - q->v);
}
