// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > targeting > targeting.c */
/* Angles, distances and choosing who to attack. */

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

typedef struct {
    f32 v[3];
} ActorVec;

extern u8 gNpcPool[][VER(0x1170, 0x1180)]; /* the NPCs */
extern u8 gPlayers[][VER(0x10E0, 0x1100)];  /* the players */
extern s8 gFrameStep;
/* The best target found so far: kind (0 a player, 1 an NPC), index (0x7F none) and distance. */
extern u8 gBestTargetKind;
extern u8 gBestTargetIndex;
extern f32 gBestTargetDist;
extern s16 D_006F78C0[8];       /* waits to pick from, in 60ths */
extern u8 D_0023AC78[8];

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
s32 Char2_IsInMotion41(DrawObjFull *o);
u8 Enemy_IsHiddenFromPlayer(Actor *t, s8 p);
f32 Enemy_MeasurePlayerDistance(Thing *t, s8 p);
f32 Enemy_MeasureNpcDistance(Thing *t, s8 n);
s32 Enemy_IsInView(Actor *t, f32 *to, u32 range);
/* match: declared s32 here so Enemy_PickTarget passes range without sign-extending to 16 bits. */
void Enemy_PickBestPlayer();
void Enemy_PickNpcTarget(Thing *t, s32 range);
s16 Enemy_GetPlayerAngleOrOverride(Thing *t, s8 p);
u16 Enemy_GetAngleToPlayerOrOverride(Thing *t, s8 n);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
s16 Enemy_GetTurnRate(f32 dist, f32 rate, s32 a);
s32 Angle_TurnStepToward(s16 from, s16 to, s16 step);
s8 Enemy_Notices(Thing *t, void *p, s32 a, s32 b, f32 c);
u16 Enemy_GetRawPlayerAngle(Actor *t, s8 p);
f32 Angle_Sin16(s32 a);
f32 Angle_Cos16(s32 a);

/* v limited to -lim..lim.
   Both games. */
s16 S16_ClampAbs(s16 v, s16 lim) {
    if (v >= 0) {
        return (v <= lim) ? v : lim;
    } else {
        s16 n = -lim;
        return (v >= n) ? v : n;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/targeting/targeting_notices_f2.c. */
/* Whether t notices player or NPC p: within far, inside t's view of width range and not hidden (unless it is within 300
   and has status 0x20000000). Never one out of the game, with status 8 or, as character 2, in motion 0x41.
   File 1 only. */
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

/* Turns v by t's angles into out.
   Both games. */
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


/* Picks t's target among those it knows well enough (interest above range): a player (targetChoice 0), a player
   before an NPC (1) or an NPC before a player (2); File 2 adds an enemy (3), a player, then an enemy, then an NPC (4),
   and an enemy before an NPC (5). Keeps its direction and distance; returns 0 when there is none.
   Both games. */
s32 Enemy_PickTarget(Thing *t, s32 range) {
    if (t->scripted == 1) {
        return 0;
    }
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
        t->targetAngle = Enemy_GetAngleToPlayerOrOverride(t, gNpcPool[gBestTargetIndex][3]);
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
        t->targetAngle = Enemy_GetAngleToPlayerOrOverride(t, gNpcPool[gBestTargetIndex][3]);
        t->targetDist = Enemy_MeasureNpcDistance(t, gNpcPool[gBestTargetIndex][3]);
    }
#endif
    t->enemyFlags |= 0x800;
    return 1;
}

/* Updates t's interest in target from proximity, sight cone and close range, or decays it when unseen.
   Both games. */
void Enemy_ScoreTargetInView(Thing *t, Thing *target, f32 c, u32 a, f32 d, f32 *bonePos, u8 group, u8 slot) {
    f32 dist;
    s16 bonus;
    s16 ang;

    dist = Enemy_MeasurePlayerDistance(t, target->kind);
    if (dist <= 800.0f) {
        if ((bonus = D_006DC770[((DrawObjFull *)target)->unk_D10]) != 0) {
            t->interest[group][slot] += bonus * gEnemySets[t->set].unk5B[1];
            if (t->interest[group][slot] > 0x1FFF) {
                t->interest[group][slot] = 0x1FFF;
            }
        }
    }
    if (Enemy_IsHiddenFromPlayer(&t->actor, target->kind) == 0 &&
        !(c < dist) &&
        (u8)Char2_IsInMotion41((DrawObjFull *)target) == 0 &&
        !(((DrawObjFull *)target)->unkBA0 & VER(0x20000000, 0x800))) {
        ang = Enemy_GetAngleToPoint(
            &t->actor, target->pos[0], target->pos[2]);
        if ((u16)((u16)ang + (u16)(a >> 1)) <= a) {
            func_00605140(t, (DrawObjFull *)target, (u32)dist, t->unkC89, group, slot, 1.0f);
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
        } else if (!(d < dist)) {
            func_00605140(t, (DrawObjFull *)target, (u32)dist, t->unkC89, group, slot, 2.0f);
        } else {
            Enemy_DecayInterest(t, (u32)dist, t->unkC8A, group, slot);
        }
    } else {
        Enemy_DecayInterest(t, (u32)dist, t->unkC8A, group, slot);
    }
}

/* Makes t forget everyone it knows about (unkBF8, and unkC30).
   Both games. */
void Enemy_ForgetTargets(Thing *t) {
    s16 i;
    s16 j;

    for (i = 0; i < VER(2, 3); i++) {
        for (j = 0; j < 10; j++) {
            t->interest[i][j] = 0;
        }
    }
    t->unkC30 = 0;
}

/* Whether the point to is inside t's view, range wide (0x10000: all round). File 1 answers 1 or 0; File 2 tells the
   sides apart: 1 within half the range on the side the angle grows toward, -1 on the other side, 0 out of view.
   Both games. */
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

/* How far t turns towards pos now: every `frames` calls, or at once when pos is out of its view (unkC83) or byte
   0x16C is set, a step that is smaller the further away pos is; 0 in between.
   File 1 only. */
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
    if (--t->timer3 <= 0) {
        dx = p.v[0] - t->pos[0];
        dz = p.v[2] - t->pos[2];
        d = Math_SafeSqrt(dx * dx + dz * dz);
        t->timer3 = frames;
        step = Enemy_GetTurnRate(d, D_00239CD0, a);
        Geom_PitchAndHeadingTo(ang, t->pos, p.v);
        t->targetAngle = ang[1];
        return Angle_TurnStepToward(t->rot[1], t->targetAngle,
                step);
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/enemies/targeting/targeting_f2.c. */
/* Whether t notices p, when t is ours to run; 0 otherwise.
   File 1 only. */
s8 notice_if_run_by_this_machine(Thing *t, void *p, s32 a, s32 b, f32 c) {
    if ((u8)Enemy_IsRunByThisMachine(t) == 0) {
        return 0;
    }
    return Enemy_Notices(t, p, a, b, c);
}

/* The direction from player target to t: the relation table's, turned round.
   Both games. */
s16 Enemy_BearingFromTarget(Thing *t, Thing *target) {
    return (s16)Enemy_GetRawPlayerAngle(&t->actor, (s8)target->kind) ^ -0x8000;
}

/* One of D_006F78C0's waits at random, in game frames (at least 1).
   Both games. */
s16 Enemy_GetRandomLongWait(void) {
    s16 n = D_006F78C0[random_number(1) & 7];

    n /= (u8)gFrameStep;
    if (n == 0) {
        n = 1;
    }
    return n;
}

/* Whether entry i of D_0023AC78 has any of mask's bits.
   Both games. */
s32 Enemy_TableRowHasBits(u8 i, u8 mask) {
    return (D_0023AC78[i] & mask) != 0;
}

/* Writes a step of 10 units in direction ang to out's x and z; y stays as it was.
   Both games. */
void Vec_StepForward10(f32 *out, s32 unused1, s32 unused2, s32 ang) {
    out[0] = 10.0f * Angle_Sin16(ang);
    out[2] = 10.0f * Angle_Cos16(ang);
}
