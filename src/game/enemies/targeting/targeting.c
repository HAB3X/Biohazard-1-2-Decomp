// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > targeting > targeting.c */
/* Enemies choosing a target: who an enemy notices, whom it goes for, and how it turns toward them.

   Words used here: an enemy's "interest" in a player is a number that grows while the enemy can see or hear the player
   and fades when it cannot; the enemy goes for someone only while that number is high enough. A "view" is the slice of
   a full turn in front of the enemy; angles are 16-bit, so 0x10000 is a full turn and 0x4000 a quarter.

   How the games differ: File 2 adds other enemies as possible targets.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_angles.h"
#include "enemy_target_scoring.h"
#include "actor_steps_f2.h"
#include "batch_gameplay_step.h"
#include "keeping_players_in_step_decls.h"
#include "enemy_targeting_f2.h"
#include "enums/actor_type.h"

/* Three numbers: a place or a direction. */
typedef struct {
    f32 v[3];
} ActorVec;

extern u8 gNpcPool[][NPC_SIZE]; /* the NPCs */
extern u8 gPlayers[][CHARACTER_SIZE];  /* the players */
extern s8 gFrameStep;
/* The best target found so far: kind (0 a player, 1 an NPC), index (0x7F none) and distance. */
extern u8 gBestTargetKind;
extern u8 gBestTargetIndex;
extern f32 gBestTargetDist;
extern s16 D_006F78C0[8];       /* waits to pick from, in 60ths */
extern u8 D_0023AC78[8]; /* 1, 2, 4 ... 128: the value of each of eight marks on its own */

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
s32 Char2_IsInMotion41(DrawObjFull *o);
u8 Enemy_IsHiddenFromPlayer(Actor *t, s8 p);
f32 Enemy_MeasurePlayerDistance(Thing *t, s8 p);
f32 Enemy_MeasureNpcDistance(Thing *t, s8 n);
s32 Enemy_IsInView(Actor *t, f32 *to, u32 range);
/* Code note: declared with a full-size range here so Enemy_PickTarget passes it on as the original does (match:
   declared s32 here so Enemy_PickTarget passes range without sign-extending to 16 bits). */
void Enemy_PickBestPlayer();
void Enemy_PickNpcTarget(Thing *t, s32 range);
s16 Enemy_GetPlayerAngleOrOverride(Thing *t, s8 p);
u16 Enemy_GetNpcAngleOrKept(Thing *t, s8 n);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
s16 Enemy_GetTurnRate(f32 dist, f32 rate, s32 a);
/* match: Enemy_TurnTowardPos passes the step as a 16-bit value (it widens it before the call); the function itself
   takes a whole number. The original's caller saw this form. */
s32 Angle_TurnStepToward(s16 from, s16 to, s16 step);
s8 Enemy_Notices(Thing *t, void *p, s32 a, s32 b, f32 c);
u16 Enemy_GetAngleFromPlayer(Actor *t, s8 p);
f32 Angle_Sin16(s32 a);
f32 Angle_Cos16(s32 a);

/* Keeps a number between -lim and lim: returns v, or the nearer limit when v is outside. Enemies' steps use it every
   frame to limit how far they turn in one frame (S16_ClampAbs(angle to the target, turn speed)).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s16 S16_ClampAbs(s16 v, s16 lim) {
    if (v >= 0) {
        return (v <= lim) ? v : lim;
    } else {
        s16 n = -lim;
        return (v >= n) ? v : n;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/targeting/targeting_notices_f2.c. */
/* Tells whether an enemy notices a player or partner.

   In: t, the enemy; p, the player or partner (NPC); range, how wide the enemy's view is (0: it notices nobody); b is
   not read; far, how far it can notice. Out: 1 when noticed; 0 when not.

   When the game runs it: from many enemies' target checks (Npc_MayInteractWith, Enemy_NoticesIfRunHere, the crow's
   and zombies' choices and others).
   Noticed when it is within "far" and inside the view, and either is not hidden from the enemy, or is within 300 units
   (and still within "far") with status flag 0x20000000 on: then it is noticed hidden or not. What that flag marks is
   not known yet; File 2 tests status flag 0x800 here. It is not the "cannot be noticed" flag that
   Enemy_ScoreTargetInView reads: that one lives in another field, unkBA0. Never noticed: someone out of the game,
   with status flag 8 on (one of the two "dying" flags), or playing animation 0x41 (Char2_IsInMotion41; which animation
   that is is not known yet).
   Name: worked out from what it does.

   How the games differ: File 2's copy is in targeting_notices_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
s8 Enemy_Notices(Thing *t, void *p, s32 range, s32 b, f32 far) {
    DrawObjFull *o = p;
    f32 d;

    if (Char_IsOutOfGame(o, 0)) {
        return 0;
    }
    if (o->status & 8) {
        return 0;
    }
    if (Char2_IsInMotion41(o)) {
        return 0;
    }
    if (range == 0) {
        return 0;
    }
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        d = Enemy_MeasurePlayerDistance(t, o->kind);
        break;
    case ACTOR_TYPE_NPC:
        d = Enemy_MeasureNpcDistance(t, o->kind);
        break;
    }
    if (!(far < d)) {
        if (Enemy_IsInView(&t->actor, o->pos, range)) {
            if (!(300.0f < d) && (o->status & 0x20000000)) {
                return 1;
            }
            if (Enemy_IsHiddenFromPlayer(&t->actor, o->kind) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

/* Turns a direction the way an actor faces.

   In: t, the actor; v, the direction as if the actor faced straight ahead. Out: out, the same direction in the room.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Actor_RotateVector(Thing *t, f32 *v, f32 *out) {
    f32 m[16];
    ActorVec a;
    ActorVec r;

    a = *(ActorVec *)v;
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)m);
    flvecApplyMat33(r.v, a.v, m);
    *(ActorVec *)out = r;
}

s16 Enemy_GetPlayerAngleOrOverride(Thing *t, s8 p);


/* Picks whom an enemy goes for.

   When the game runs it: from the enemies' waiting and watching steps.
   In: t, the enemy; range, how much interest someone must hold to be picked. Out: 1 when a target was found (the
   enemy's target, its direction and its distance are set); 0 when none, or when the room's script runs the enemy.

   Whom it tries, by the enemy's targetChoice: 0 players only; 1 players, then partners (NPCs); 2 partners, then
   players.
   Name: worked out from what it does.

   How the games differ: File 2 adds: 3 other enemies only; 4 players, then enemies, then partners; 5 enemies, then
   partners.

   Games: Both games.
   Versions: Japanese. */
s32 Enemy_PickTarget(Thing *t, s32 range) {
    if (t->scripted == 1) {
        return 0;
    }
    /* Nobody found yet (0x7F), as far away as can be (99999904 game units). */
    gBestTargetKind = 0;
    gBestTargetDist = 99999904;
    gBestTargetIndex = 0x7F;
    switch (t->targetChoice) {
    case 0:
        Enemy_PickBestPlayer(t, range);
        break;
    case 1:
        Enemy_PickBestPlayer(t, range);
        if (gBestTargetIndex == 0x7F) {
            Enemy_PickNpcTarget(t, range);
        }
        break;
    case 2:
        Enemy_PickNpcTarget(t, range);
        if (gBestTargetIndex == 0x7F) {
            Enemy_PickBestPlayer(t, range);
        }
        break;
#ifdef VERSION_F2
    case 3:
        Enemy_PickEnemyTarget(t, range);
        break;
    case 4:
        Enemy_PickBestPlayer(t, range);
        if (gBestTargetIndex == 0x7F) {
            Enemy_PickEnemyTarget(t, range);
        }
        if (gBestTargetIndex == 0x7F) {
            Enemy_PickNpcTarget(t, range);
        }
        break;
    case 5:
        Enemy_PickEnemyTarget(t, range);
        if (gBestTargetIndex == 0x7F) {
            Enemy_PickNpcTarget(t, range);
        }
        break;
#endif
    }
    /* Keep who it is, a pointer to them, the direction to them and how far they are. */
    if (gBestTargetIndex == 0x7F) {
        return 0;
    }
    t->targetIsNpc = gBestTargetKind;
    t->targetIndex = gBestTargetIndex;
#ifdef VERSION_F2
    switch (gBestTargetKind) {
    case 0:
        t->target = gPlayers[gBestTargetIndex];
        t->targetAngle = Enemy_GetPlayerAngleOrOverride(t, gPlayers[gBestTargetIndex][3]);
        t->targetDist = Enemy_MeasurePlayerDistance(t, gPlayers[gBestTargetIndex][3]);
        break;
    case 1:
        t->target = gNpcPool[gBestTargetIndex];
        t->targetAngle = Enemy_GetNpcAngleOrKept(t, gNpcPool[gBestTargetIndex][3]);
        t->targetDist = Enemy_MeasureNpcDistance(t, gNpcPool[gBestTargetIndex][3]);
        break;
    case 2:
        t->target = &gEnemyPool[gBestTargetIndex];
        break;
    }
#else
    if (gBestTargetKind == 0) {
        t->target = gPlayers[gBestTargetIndex];
        t->targetAngle = Enemy_GetPlayerAngleOrOverride(t, gPlayers[gBestTargetIndex][3]);
        t->targetDist = Enemy_MeasurePlayerDistance(t, gPlayers[gBestTargetIndex][3]);
    } else {
        t->target = gNpcPool[gBestTargetIndex];
        t->targetAngle = Enemy_GetNpcAngleOrKept(t, gNpcPool[gBestTargetIndex][3]);
        t->targetDist = Enemy_MeasureNpcDistance(t, gNpcPool[gBestTargetIndex][3]);
    }
#endif
    t->enemyFlags |= 0x800; /* enemy flag 0x800: it has a target */
    return 1;
}

/* Raises or lowers an enemy's interest in one possible target.

   An enemy keeps an interest number for each player and partner: how much it wants to go for them. The one with the
   most interest becomes its target (Enemy_PickTarget).

   When the game runs it: for each player or partner the enemy might go for, when it looks around.
   In: t, the enemy; target; sightRange, how far the enemy sees; viewWidth, how wide its view is; senseRange, how near
   the target must be to be sensed outside the view; bonePos is not read; group and slot, which interest number this
   is. Out: nothing.

   How it scores:
        within 800 units: a bonus by what the target is doing (gInterestBonusByMotion, by the target's startingMotion),
            times a number from the room's record of this enemy; interest stops at 0x1FFF (8191)
        in the open (not hidden), within sightRange and inside the view: interest grows (Enemy_RaiseInterest, weight 1)
        in the open, outside the view but within senseRange: interest grows at weight 2
        otherwise: interest fades (Enemy_DecayInterest)
   A target playing animation 0x41, or with its "cannot be noticed" flag on, counts as not in the open. For enemies
   that ask for it it also notes which target in view has the most and the least health (D_0023BF00 and D_0023BF04 the
   groups, D_0023BF08 and the next the health). Whether to ask: the byte unkC23 tested with group + 1 (group 0 tests
   mark 1, group 1 mark 2, File 2's group 2 marks 1 and 2 together). group is the player or partner list (unk5B[1] of
   the room's record gives the bonus number).
   Name: worked out from what it does.

   How the games differ: the target's "cannot be noticed" flag (in unkBA0, not in the status flags) is 0x20000000 in
   File 1 and 0x800 in File 2.

   Games: Both games.
   Versions: Japanese. */
void Enemy_ScoreTargetInView(Thing *t, Thing *target, f32 sightRange, u32 viewWidth, f32 senseRange, f32 *bonePos,
                             u8 group, u8 slot) {
    f32 dist;
    s16 bonus;
    s16 ang;

    dist = Enemy_MeasurePlayerDistance(t, target->kind);
    /* Near: a bonus by what the target is doing. */
    if (dist <= 800.0f) {
        if ((bonus = gInterestBonusByMotion[((DrawObjFull *)target)->startingMotion]) != 0) {
            t->interest[group][slot] += bonus * gEnemySets[t->set].unk5B[1];
            if (t->interest[group][slot] > 0x1FFF) {
                t->interest[group][slot] = 0x1FFF;
            }
        }
    }
    /* In the open and within sight range: by whether it is inside the view. */
    if (Enemy_IsHiddenFromPlayer(&t->actor, target->kind) == 0 &&
        !(sightRange < dist) &&
        (u8)Char2_IsInMotion41((DrawObjFull *)target) == 0 &&
        !(((DrawObjFull *)target)->unkBA0 & VER(0x20000000, 0x800))) {
        ang = Enemy_GetAngleToPoint(
            &t->actor, target->pos[0], target->pos[2]);
        /* inside the view: the angle is within half the view's width either side of straight ahead */
        if ((u16)((u16)ang + (u16)(viewWidth >> 1)) <= viewWidth) {
            Enemy_RaiseInterest(t, (DrawObjFull *)target, (u32)dist, t->unkC89, group, slot, 1.0f);
            if ((u8)t->unkC23 & (group + 1)) {
                if (D_0023BF08 < target->hp) {
                    D_0023BF00 = group;
                    D_0023BEFC = slot;
                    D_0023BF08 = target->hp;
                }
                if (D_0023BF04 > target->hp) {
                    D_0023BEF8 = group;
                    D_0023BEF4 = slot;
                    D_0023BF04 = target->hp;
                }
            }
        } else if (!(senseRange < dist)) {
            Enemy_RaiseInterest(t, (DrawObjFull *)target, (u32)dist, t->unkC89, group, slot, 2.0f);
        } else {
            Enemy_DecayInterest(t, (u32)dist, t->unkC8A, group, slot);
        }
    } else {
        Enemy_DecayInterest(t, (u32)dist, t->unkC8A, group, slot);
    }
}

/* Makes an enemy forget everyone: every interest number goes to 0.
   Name: worked out from what it does.

   How the games differ: File 1 keeps 2 groups of 10 numbers, File 2 keeps 3.

   Games: Both games.
   Versions: Japanese. */
void Enemy_ForgetTargets(Thing *t) {
    s16 i;
    s16 j;

    for (i = 0; i < VER(2, 3); i++) {
        for (j = 0; j < 10; j++) {
            t->interest[i][j] = 0;
        }
    }
    t->targetHoldFrames = 0;
}

/* Gives a number back as a double. Nothing calls it, so the compiler leaves it out of the game.
   match: it only has to stand above Enemy_RaiseInterest: once the compiler has turned a float into a double in this
   file, it saves the target before the division there and the weight after it, as the original does.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static double F32_AsDouble(f32 value) { return value; }

/* Makes an enemy want a player or partner more: the nearer the target, the bigger the step.

   In: t, the enemy; target; dist, how far away it is; row, which of the eight distance numbers (D_006FB4A0) to use;
   group and slot, which interest number to raise; mult, the weight of this sighting (1 in view, 2 sensed outside it).
   Out: nothing; the interest number changes and stays between 0 and 0x1FFF (8191).

   How it scores: 400 less twice the distance divided by the row's number, and at least 1. That is scaled by the
   average of two factors. For a player: 0.1, 1.5 or 1 by his number (Enemy_TableRowHasBits with the enemy's unkC22),
   and a byte of the enemy in tenths. For anyone else: 1, and the enemy's next byte in tenths. If a factor is 0 nothing
   happens. Then unkC23 decides for each of the two values of the target's unkB99: times 1.5, or, with mark 4,
   turned into a loss when the value is the other one.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy_RaiseInterest(Thing *t, DrawObjFull *target, s32 dist, u8 row, u8 group, u8 slot, f32 mult) {
    s32 score;
    f32 a;
    f32 b;
    s32 flags;
    s32 v;

    dist *= 2;
    dist /= D_006FB4A0[row];
    score = 400 - dist;
    if (score < 0) {
        score = 1;
    }
    if (((Thing *)target)->type == ACTOR_TYPE_PLAYER) {
        if (((Thing *)target)->set == 2) {
            a = kOneTenth;
        } else if (Enemy_TableRowHasBits(((Thing *)target)->set, t->unkC22) != 0) {
            a = 1.5f;
        } else {
            a = 1.0f;
        }
        b = (u32)(u8)VER(t->unkC20, t->f2_unkC28[0x14]);
        b /= 10.0f;
        if (a == 0.0f || b == 0.0f) {
            return;
        }
        v = (f32)score * ((a + b) / 2.0f);
    } else {
        b = (u32)(u8)VER(t->unkC21, t->unkC20);
        b /= 10.0f;
        if (b == 0.0f) {
            return;
        }
        a = score;
        a *= (1.0f + b) / 2.0f;
        v = a;
    }
    flags = (u8)t->unkC23;
    if (flags & 1) {
        if (((Thing *)target)->unkB99 == 0) {
            v *= 1.5;
        } else if (flags & 4) {
            v = -v;
        }
    }
    if (flags & 2) {
        if (((Thing *)target)->unkB99 == 1) {
            v *= 1.5;
        } else if (flags & 4) {
            v = -v;
        }
    }
    v *= mult;
    D_0070F540[group][slot] = v;
    t->interest[group][slot] += (s16)v;
    if (v >= 0) {
        if (t->interest[group][slot] > 0x1FFF) {
            t->interest[group][slot] = 0x1FFF;
        }
    } else if (t->interest[group][slot] < 0) {
        t->interest[group][slot] = 0;
    }
}

/* Tells whether a point is inside an actor's view.

   In: t, the actor; to, the point; range, how wide the view is (0x10000 is all round). Out: File 1: 1 inside, 0
   outside.
   Name: worked out from what it does.

   How the games differ: File 2 tells the two sides apart: 1 inside on one side of straight ahead, -1 inside on the
   other, 0 outside.

   Games: Both games.
   Versions: Japanese. */
s32 Enemy_IsInView(Actor *t, f32 *to, u32 range) {
    s16 ang[4];
#ifdef VERSION_F2
    u32 half;
    u16 d;
#else
    u32 d;
#endif

    if (range == 0x10000) {
        return 1;
    }
    Geom_PitchAndHeadingTo(ang, t->pos, to);
#ifdef VERSION_F2
    half = range >> 1;
    d = ang[1];
    d += 0x10000 - (u16)t->rot[1];
    if (d < half) {
        return 1;
    }
    if (d > 0x10000 - half) {
        return -1;
    }
    return 0;
#else
    if ((u32)(u16)t->rot[1] < (u16)ang[1]) {
        d = (u16)ang[1] - (u16)t->rot[1];
        if (d > 0x8000) {
            d = 0x10000 - (u16)ang[1];
        }
    } else {
        d = (u16)t->rot[1] - (u16)ang[1];
        if (d > 0x8000) {
            d = 0x10000 - (u16)t->rot[1];
        }
    }
    return d <= range >> 1;
#endif
}

/* Works out how far an enemy should turn this frame to face a place. It only looks every few frames.

   What the player sees: the enemy turns toward its goal in small corrections; faster when the goal is near (the rate
   comes from Enemy_GetTurnRate, from the distance; kOneTenth is the stored 0.1 it is scaled by). frames: how many
   frames (30 a second) between looks.
   In: t, the enemy; pos, the place; a, the base for the turn rate; view, how wide "ahead" is; frames, how many frames
   between looks. Out: the turn for this frame; 0 on frames where it does not look. It looks at once when the place is
   outside the view (targetHidden notes that) or when the enemy is against a wall.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2's is step_actor_heading_to_point.

   Games: File 1 only.
   Versions: Japanese. */
s32 Enemy_TurnTowardPos(Thing *t, SeePos *pos, s32 a,
                                                                                 u16 view, s8 frames) {
    SeePos p = *pos;
    s16 ang[4];
    s16 step;
    f32 dx;
    f32 dz;
    f32 d;

    t->targetHidden = 0;
    if (!Enemy_IsInView(&t->actor, p.v, view)) {
        t->targetHidden = 1;
        t->timer3 = 1;
    }
    if (t->wallFlags) {
        t->timer3 = 1;
    }
    /* Time to look: measure the distance on the flat, set the wait before the next look, and work out the turn from the
       turn rate for that distance and the heading to the place. */
    if (--t->timer3 <= 0) {
        dx = p.v[0] - t->pos[0];
        dz = p.v[2] - t->pos[2];
        d = Math_SafeSqrt(dx * dx + dz * dz);
        t->timer3 = frames;
        step = Enemy_GetTurnRate(d, kOneTenth, a);
        Geom_PitchAndHeadingTo(ang, t->pos, p.v);
        t->targetAngle = ang[1];
        return Angle_TurnStepToward(t->rot[1], t->targetAngle,
                step);
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/enemies/targeting/targeting_f2.c. */
/* The same as Enemy_Notices, but answers 0 on a machine that does not run this enemy (another player's does). Many
   enemies' look-around steps call it (the caterpillar's, the Queen Leech's, the G mutant's and others), so only the
   console that runs an enemy picks its target.
   Name: worked out from what it does.

   How the games differ: File 2's copy is in targeting_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
s8 Enemy_NoticesIfRunHere(Thing *t, void *p, s32 a, s32 b, f32 c) {
    if ((u8)Enemy_IsRunByThisMachine(t) == 0) {
        return 0;
    }
    return Enemy_Notices(t, p, a, b, c);
}

/* Returns the direction from a player to an enemy: the direction to the player, turned half a turn.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
s16 Enemy_BearingFromTarget(Thing *t, Thing *target) {
    return (s16)Enemy_GetAngleFromPlayer(&t->actor, (s8)target->kind) ^ -0x8000;
}

/* Returns a random long wait, 1 to 7 seconds: one of eight from the table D_006F78C0 (in 60ths of a second), divided
   by gFrameStep (at least 1). The alpha hunter's back-away step uses it (AlphaHunter_BackAwayStep).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s16 Enemy_GetRandomLongWait(void) {
    s16 n = D_006F78C0[random_number(1) & 7];

    n /= (u8)gFrameStep;
    if (n == 0) {
        n = 1;
    }
    return n;
}

/* Tells whether mark number i is on in a set of eight on-off marks. mask holds the eight marks; D_0023AC78 holds 1, 2,
   4, 8 ... 128, the value of each mark on its own, so the test picks out mark i. In: i, 0 to 7; mask. Out: 1 when mark
   i is on, 0 when it is off. (Which enemy code asks, and for what, is not found yet: no C caller.)
   Name: worked out from what it does (the name's "table row" is the one-number-per-mark list D_0023AC78; "bits" are
   the marks).

   Games: Both games.
   Versions: Japanese. */
s32 Enemy_TableRowHasBits(u8 i, u8 mask) {
    return (D_0023AC78[i] & mask) != 0;
}

/* Makes a step of 10 game units in a direction on the flat (ang: 0x10000 a full turn). Enemy_GetAngleToPoint uses it
   to look a little ahead along a heading.

   In: ang, the direction; the two middle values are not read. Out: out's sideways and forward parts; its height is left
   alone.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void Vec_StepForward10(f32 *out, s32 unused1, s32 unused2, s32 ang) {
    out[0] = 10.0f * Angle_Sin16(ang);
    out[2] = 10.0f * Angle_Cos16(ang);
}
