// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > combat > hit_sweeps_f2.c */
/* File 2's sweeps of a swing or a shot through the room's targets: along a line, as a ball, and in a cone. A target is
   made of balls, and each sweep tests the balls of every target the attack may hit (Shot_MayHit). An attack hits only
   the nearest target, or every target it reaches when bit 0 of its hitsAll is set. A target that is hit keeps the
   damage of every hit of the frame, added up (Hit_AddDamage), but only the strongest hit's place, direction, weapon and
   so on; the target answers it later in the frame. */

#include "vu0.h"
#include "enums/actor_type.h"
#include "enums/weapon_kind.h"
#include "hit_sweep_f2.h"

/* Writes down in a target what hit it, but for where.
   File 2 only. */
#define NOTE_ATTACK(h, t)                                                                                 \
    (t)->hitPower = (h)->rec->power;                                                                      \
    (t)->hitWeapon = (h)->rec->weapon;                                                                    \
    (t)->hitFlags = (h)->rec->hitFlags;                                                                   \
    (t)->healFlags = (h)->rec->healFlags;                                                                 \
    Hit_RollReactionFlag((t), h);                                                                         \
    (t)->hitForce = (h)->rec->force;                                                                      \
    (t)->hitStrength = strength;                                                                          \
    (t)->hitKind = (h)->rec->kind

/* Gives a target the way between two points as the direction it is hit from.
   File 2 only. */
#define SET_HIT_DIR(t, from, to)                                                                          \
    (t)->hitDir.x = (from)->x - (to)->x;                                                                  \
    (t)->hitDir.y = (from)->y - (to)->y;                                                                  \
    (t)->hitDir.z = (from)->z - (to)->z;                                                                  \
    flvecNormalize(&(t)->hitDir)

/* Keeps the place hit as the nearest yet. match: the sweeps use it twice each time, for the first hit and for a nearer
   one; with the two tests joined by || they are 14 or more instructions short.
   File 2 only. */
#define KEEP_NEAREST(best)                                                                                \
    best = distance;                                                                                      \
    bestShape = shape;                                                                                    \
    nearest = t;                                                                                          \
    bestPos.x = pos.x;                                                                                    \
    bestPos.y = pos.y;                                                                                    \
    bestPos.z = pos.z

/* Sends an attack along the line from `from` to `to`, `radius` thick, and hits the nearest target it meets, or all of
   them. Returns how many balls of targets it met (0: it missed). When the hit is the target's strongest of the frame,
   `outPos` is where it landed. A thick attack also leaves a mark on what is behind the target, unless ATTACK_NO_MARK is
   set, the target is a dying character or an enemy with flag 0x1000, or the shot is an automatic gun's online with
   items that never run out.
   @bug: when the target already took a stronger hit this frame, `outPos` is not written, but the mark is left there all
   the same, and the callers (Contact_SweepSegment, Contact_SweepSegmentWithMargin) go on with it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Hit_SweepLine(f32 radius, HitSweep *h, Vec3 *from, Vec3 *to, Vec3 *outPos) {
    Vec3 *center;
    HitTarget *t;
    TargetBall *ball;
    HitTarget *nearest;
    s32 wall;
    Vec3 pos;
    s32 hitsHere;
    u8 strength;
    f32 distance;
    f32 best;
    f32 bestHere;
    s32 bestShape;
    s32 hits;
    u32 i;
    Vec3 bestPos;
    s32 found;
    u32 shape;
    f32 crit;

    hits = 0;
    best = 0.0f;
    for (i = 0; i < D_0023BE08; i++) {
        t = D_003937A0[i];
        if (Shot_MayHit(h, t) == 0) {
            continue;
        }
        ball = t->shapes;
        center = t->shapePos;
        bestHere = 0.0f;
        hitsHere = 0;
        for (shape = 0; shape < t->shapeCount; shape++, center++, ball++) {
            if ((h->rec->flags & ATTACK_WALLS_STOP) &&
                Coll_IsBlockedOnGrid0((f32 *)from, (f32 *)center, 0x2FFFF, 0, &wall) == 1) {
                continue;
            }
            if (radius > 0.0f) {
                found = Hit_FindPointOnBall(ball->radius, (f32 *)from, (f32 *)to, (f32 *)center, (f32 *)&pos, radius);
            } else {
                found = Hit_TestSegmentSphere(ball->radius, (f32 *)from, (f32 *)to, (f32 *)center, (f32 *)&pos);
            }
            if (found != 0) {
                distance = flAbs(flvecCalcDistance(from, &pos));
                if (h->rec->hitsAll & 1) {
                    if (hitsHere == 0) {
                        KEEP_NEAREST(bestHere);
                    } else if (distance < bestHere) {
                        KEEP_NEAREST(bestHere);
                    }
                    hitsHere++;
                } else {
                    if (hits == 0) {
                        KEEP_NEAREST(best);
                    } else if (distance < best) {
                        KEEP_NEAREST(best);
                    }
                }
                hits++;
            }
        }
        /* An attack that hits all leaves hitBy and unk144 of its targets as they are; one that hits the nearest, below,
           writes them. */
        if (hitsHere != 0 && (h->rec->hitsAll & 1)) {
            nearest->hitPending++;
            crit = Hit_AddDamage(nearest, h, &strength);
            if (nearest->hitPower < h->rec->power) {
                NOTE_ATTACK(h, nearest);
                nearest->pushYaw = h->rec->pushYaw;
                nearest->unk14D = h->rec->unk8;
                Hit_RecordActorPair(nearest, h);
                nearest->hitPos = bestPos;
                *outPos = bestPos;
                SET_HIT_DIR(nearest, to, from);
                nearest->hitShape = bestShape;
                if (crit > 1.0f) {
                    Hit_ChangeReaction3To9(nearest);
                }
            }
        }
    }
    if (hits != 0 && !(h->rec->hitsAll & 1)) {
        nearest->hitPending++;
        crit = Hit_AddDamage(nearest, h, &strength);
        if (nearest->hitPower < h->rec->power) {
            NOTE_ATTACK(h, nearest);
            nearest->pushYaw = h->rec->pushYaw;
            nearest->unk14D = h->rec->unk8;
            nearest->hitBy = h->owner;
            nearest->unk144 = h->unk2C;
            Hit_RecordActorPair(nearest, h);
            nearest->hitPos = bestPos;
            *outPos = bestPos;
            SET_HIT_DIR(nearest, to, from);
            nearest->hitShape = bestShape;
            if (crit > 1.0f) {
                Hit_ChangeReaction3To9(nearest);
            }
        }
    }
    if (hits != 0) {
        if (radius > 0.0f && !(h->rec->flags & ATTACK_NO_MARK) && nearest != NULL) {
            if ((nearest->type == ACTOR_TYPE_PLAYER && (nearest->status & 8)) ||
                (nearest->type == ACTOR_TYPE_ENEMY && (nearest->enemyFlags & 0x1000))) {
                return hits;
            }
            if ((gRuleBits[0] & RULE_UNLIMITED_ITEMS) && get_session_mode_byte() == 1) {
                if (h->rec->weapon == WEAPON_KIND_SUBMACHINE_GUN ||
                    h->rec->weapon == WEAPON_KIND_ASSAULT_RIFLE) {
                    return hits;
                }
            }
            PointToPoint((f32 *)&pos, (f32 *)to, (f32 *)from);
            if (pos.x == 0.0f && pos.y == 0.0f && pos.z == 0.0f) {
                pos.x = 1.0f;
            } else {
                flvecNormalize(&pos);
            }
            Effect_LeaveTracedMark((f32 *)outPos, (f32 *)&pos);
        }
    }
    return hits;
}

/* Moves a ball of the given radius from `from` to `to` and hits the nearest target it touches, or all of them: a swing,
   for example. Returns how many targets it hit when it hits all, else how many balls of targets it touched (0: it
   missed).
   @bug: the nearest target's hitDir is worked out from the wrong place: by then `center` has gone past the last ball
   of the last target tested, and is not the ball that was hit.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Hit_SweepBall(f32 radius, HitSweep *h, Vec3 *from, Vec3 *to) {
    Vec3 *center;
    HitTarget *t;
    TargetBall *ball;
    HitTarget *nearest;
    Vec3 pos;
    u32 i;
    u8 strength;
    f32 distance;
    f32 best;
    s32 bestShape;
    s32 hits;
    Vec3 bestPos;
    s32 done;       /* match: with a break instead, the loop is one instruction short. */
    s32 found;
    s32 still;
    u32 shape;
    f32 crit;

    hits = 0;
    best = 0.0f;
    for (i = 0; i < D_0023BE08; i++) {
        t = D_003937A0[i];
        if (Shot_MayHit(h, t) == 0) {
            continue;
        }
        ball = t->shapes;
        center = t->shapePos;
        if (from->x == to->x && from->y == to->y && from->z == to->z) {
            still = 1;
        } else {
            still = 0;
        }
        done = 0;
        for (shape = 0; shape < t->shapeCount; shape++, center++, ball++) {
            if (done != 0) {
                continue;
            }
            if (still != 0) {
                found = Math_PointTowardIfInReach((f32 *)center, (f32 *)to, (f32 *)&pos, ball->radius, radius);
            } else {
                found =
                    Hit_FindPointOnBall(ball->radius, (f32 *)from, (f32 *)to, (f32 *)center, (f32 *)&pos, radius);
            }
            if (found != 0) {
                distance = flAbs(flvecCalcDistance(from, &pos));
                if (h->rec->hitsAll & 1) {
                    done = 1;
                    t->hitPending++;
                    crit = Hit_AddDamage(t, h, &strength);
                    if (t->hitPower < h->rec->power) {
                        NOTE_ATTACK(h, t);
                        t->pushYaw = h->rec->pushYaw;
                        t->unk14D = h->rec->unk8;
                        SET_HIT_DIR(t, from, center);
                        t->hitBy = h->owner;
                        t->unk144 = h->unk2C;
                        Hit_RecordActorPair(t, h);
                        t->hitPos = pos;
                        t->hitShape = shape;
                        if (crit > 1.0f) {
                            Hit_ChangeReaction3To9(t);
                        }
                    }
                } else {
                    if (hits == 0) {
                        KEEP_NEAREST(best);
                    } else if (distance < best) {
                        KEEP_NEAREST(best);
                    }
                }
                hits++;
            }
        }
    }
    if (hits != 0) {
        if (!(h->rec->hitsAll & 1)) {
            nearest->hitPending++;
            crit = Hit_AddDamage(nearest, h, &strength);
            if (nearest->hitPower < h->rec->power) {
                NOTE_ATTACK(h, nearest);
                nearest->pushYaw = h->rec->pushYaw;
                nearest->unk14D = h->rec->unk8;
                nearest->hitBy = h->owner;
                nearest->unk144 = h->unk2C;
                Hit_RecordActorPair(nearest, h);
                nearest->hitPos = bestPos;
                SET_HIT_DIR(nearest, from, center);
                nearest->hitShape = bestShape;
                if (crit > 1.0f) {
                    Hit_ChangeReaction3To9(nearest);
                }
            }
        }
    }
    return hits;
}

/* Hits the nearest target inside a cone, or all of them: the cone's tip is at `from`, it points along `aim`, reaches
   `range` far and has the radius `width` there. Returns the same count as Hit_SweepBall.
   @bug: as in Hit_SweepBall, the nearest target's hitDir is worked out from the wrong place.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Hit_SweepAngle(f32 width, f32 range, HitSweep *h, Vec3 *from, Vec3 *aim) {
    Vec3 *center;
    HitTarget *t;
    TargetBall *ball;
    HitTarget *nearest;
    s32 wall;
    Vec3 pos;
    u32 i;
    u8 strength;
    f32 distance;
    f32 best;
    s32 bestShape;
    s32 hits;
    Vec3 bestPos;
    s32 done;       /* match: with a break instead, the loop is one instruction short. */
    u32 shape;
    f32 crit;

    hits = 0;
    nearest = NULL;
    best = 0.0f;
    for (i = 0; i < D_0023BE08; i++) {
        t = D_003937A0[i];
        if (Shot_MayHit(h, t) == 0) {
            continue;
        }
        ball = t->shapes;
        done = 0;
        center = t->shapePos;
        for (shape = 0; shape < t->shapeCount; shape++, center++, ball++) {
            if (done != 0) {
                continue;
            }
            if ((h->rec->flags & ATTACK_WALLS_STOP) &&
                Coll_IsBlockedOnGrid0((f32 *)from, (f32 *)center, 0x2FFFF, 0, &wall) == 1) {
                continue;
            }
            if (Hit_FindBallInCone(ball->radius, (f32 *)center, (f32 *)from,
                    (f32 *)aim, range, width, (f32 *)&pos) == 1) {
                distance = flAbs(flvecCalcDistance(from, &pos));
                if (h->rec->hitsAll & 1) {
                    done = 1;
                    t->hitPending++;
                    crit = Hit_AddDamage(t, h, &strength);
                    if (t->hitPower < h->rec->power) {
                        NOTE_ATTACK(h, t);
                        t->pushYaw = h->rec->pushYaw;
                        t->unk14D = h->rec->unk8;
                        SET_HIT_DIR(t, from, center);
                        t->hitBy = h->owner;
                        t->unk144 = h->unk2C;
                        Hit_RecordActorPair(t, h);
                        t->hitPos = pos;
                        t->hitShape = shape;
                        if (crit > 1.0f) {
                            Hit_ChangeReaction3To9(t);
                        }
                    }
                } else {
                    if (hits == 0) {
                        KEEP_NEAREST(best);
                    } else if (distance < best) {
                        KEEP_NEAREST(best);
                    }
                }
                hits++;
            }
        }
    }
    if (hits != 0) {
        if (!(h->rec->hitsAll & 1)) {
            nearest->hitPending++;
            crit = Hit_AddDamage(nearest, h, &strength);
            if (nearest->hitPower < h->rec->power) {
                NOTE_ATTACK(h, nearest);
                nearest->pushYaw = h->rec->pushYaw;
                nearest->unk14D = h->rec->unk8;
                nearest->hitBy = h->owner;
                nearest->unk144 = h->unk2C;
                Hit_RecordActorPair(nearest, h);
                nearest->hitPos = bestPos;
                SET_HIT_DIR(nearest, from, center);
                nearest->hitShape = bestShape;
                if (crit > 1.0f) {
                    Hit_ChangeReaction3To9(nearest);
                }
            }
        }
    }
    return hits;
}

/* Adds an attack's damage to what a target takes this frame. How it is worked out depends on who hits whom (enum
   HitPair); any other pair takes the attack's own numbers. Puts how strong the hit is in `strength` and keeps the sum
   within -32767 to 32767. Returns the bonus the weapon rolled, 1 for none.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
f32 Hit_AddDamage(HitTarget *t, HitSweep *h, u8 *strength) {
    f32 bonus = 1.0f;
    HitTarget *attacker = h->owner;

    if (attacker->type == 9) { /* a shot: count it as its holder's */
        attacker = attacker->holder;
    }
    switch ((u8)Coll_GetPairKind(attacker, t)) {
    case HIT_PAIR_PLAYER_ON_ENEMY:
        bonus = Weapon_RollBonus(attacker, h);
        t->damage += Attack_CalcEnemyDamage((Thing *)t, (DrawObjFull *)attacker, (u8 *)h->rec, strength, bonus);
        break;
    case HIT_PAIR_ENEMY_ON_PLAYER:
    case HIT_PAIR_ENEMY_ON_ENEMY:
        t->damage += (s16)Hit_RollDamage(t, attacker, h->rec, strength);
        break;
    case HIT_PAIR_PLAYER_ON_PLAYER:
        bonus = Weapon_RollBonus(attacker, h);
        t->damage += Attack_CalcPlainDamage((Thing *)t, (DrawObjFull *)attacker, (u8 *)h->rec, strength, bonus);
        break;
    default:
        t->damage += h->rec->damage;
        t->staggerDamage += h->rec->stagger;
        *strength = h->rec->strength;
        break;
    }
    /* match: the limits are floats, tested in one expression; whole numbers and ifs give 11 instructions fewer. */
    t->damage = (f32)t->damage < -32767.0f ? -32767.0f : (f32)t->damage > 32767.0f ? 32767.0f : (f32)t->damage;
    return bonus;
}
