/* FILE 2 ONLY | include > hit_sweep_f2.h */
#ifndef HIT_SWEEP_F2_H
#define HIT_SWEEP_F2_H

#include "common.h"

/* The way of a swing or a shot through the room's targets. */

/* What a swing or a shot does to what it hits (0x1C bytes). */
typedef struct {
    u8 unk0[2];
    s16 damage;         /* 0x02: a row of the damage tables, or the damage itself */
    u8 force;           /* 0x04: 0x80 and up is a strong hit */
    u8 unk5;
    u8 power;           /* 0x06: only the strongest hit of a frame counts */
    u8 pushYaw;         /* 0x07: the way it pushes its target, in 256ths of a turn */
    u8 unk8;            /* 0x08 */
    u8 unk9[0xD - 9];
    u8 hitsAll;         /* 0x0D: bit 0: it hits every target it reaches, not only the nearest */
    u8 unkE[0x11 - 0xE];
    u8 strength;        /* 0x11: 0 to 2 */
    u8 kind;            /* 0x12: row of gHitEffects */
    u8 weapon;          /* 0x13 */
    u8 unk14[2];
    u8 flags;           /* 0x16: bit 0 leaves no mark, bit 5 walls stop it */
    u8 hitFlags;        /* 0x17 */
    u8 stagger;         /* 0x18 */
    u8 unk19[0x1B - 0x19];
    u8 unk1B;           /* 0x1B */
} AttackData;

/* Something that can be hit, as the sweeps see it. */
typedef struct HitTarget {
    u8 unk0[2];
    u8 type;            /* 0x002: 0 a character, 2 an enemy, 9 an actor's weapon */
    u8 unk3[0x28 - 3];
    struct HitTarget *holder;   /* 0x028: who holds it (type 9) */
    u8 unk2C[0x11C - 0x2C];
    struct HitTarget *hitBy;    /* 0x11C */
    Vec3 hitPos;        /* 0x120 */
    Vec3 hitDir;        /* 0x12C */
    s32 damage;         /* 0x138 */
    u8 hitPower;        /* 0x13C: of the strongest hit this frame */
    u8 hitForce;        /* 0x13D: 0x80 and up is a strong hit */
    u8 hitShape;        /* 0x13E: which of its shapes was hit */
    u8 hitPending;      /* 0x13F: how many hits it has to answer */
    u8 hitStrength;     /* 0x140: 0 to 2 */
    u8 hitKind;         /* 0x141: row of gHitEffects */
    u8 hitWeapon;       /* 0x142: the kind of weapon that hit it */
    u8 hitFlags;        /* 0x143 */
    s32 unk144;         /* 0x144 */
    u8 unk148[0x14C - 0x148];
    u8 pushYaw;         /* 0x14C: the way it is pushed, in 256ths of a turn */
    u8 unk14D;          /* 0x14D */
    u16 staggerDamage;  /* 0x14E */
    u8 unk150;
    u8 unk151;          /* 0x151 */
    u8 unk152[0x1D8 - 0x152];
    struct TargetBall *shapes; /* 0x1D8 */
    Vec3 *shapePos;     /* 0x1DC: where each is */
    u8 shapeCount;      /* 0x1E0 */
    u8 unk1E1[0xBB8 - 0x1E1];
    u32 status;         /* 0xBB8: (characters) */
    u8 unkBBC[0xCB0 - 0xBBC];
    u32 enemyFlags;     /* 0xCB0: (enemies) */
} HitTarget;

/* One of the balls a target is made of. */
typedef struct TargetBall {
    u8 unk0[0xC];
    f32 radius;         /* 0x0C */
    u8 unk10[4];
} TargetBall;

/* A swing or a shot. */
typedef struct {
    u8 unk0[8];
    HitTarget *owner;   /* 0x08: whose it is */
    u8 unkC[0x14 - 0xC];
    AttackData *rec;    /* 0x14 */
    u8 unk18;
    u8 targets;         /* 0x19: what it can hit: bit 0 characters, bit 1 those with status bit 0x80 */
    u8 unk1A[0x2C - 0x1A];
    s32 unk2C;          /* 0x2C */
} HitSweep;

extern HitTarget *D_003937A0[];     /* the targets of this frame */
extern u16 D_0023BE08;              /* how many */
extern u8 gRuleBits[];

s32 Shot_MayHit();
f32 Hit_AddDamage(HitTarget *t, HitSweep *h, u8 *strength);
void Hit_RollReactionFlag();
void Hit_ChangeReaction3To9();
void Hit_RecordActorPair(void *target, void *packet);
f32 flAbs(f32 x);
s32 Math_PointTowardIfInReach(f32 *a, f32 *b, f32 *out, f32 r1, f32 r2);
s32 Hit_TestSegmentSphere(f32 radius, const f32 *a, const f32 *b, const f32 *center, f32 *out);
s32 Hit_FindPointOnBall(f32 r, const f32 *from, const f32 *to, const f32 *center, f32 *out, f32 margin);
s32 resolve_directed_angular_volume_contact_point_candidate(f32 radius, const f32 *center, const f32 *from, s32 a2,
                                                            f32 arg2, f32 arg3, f32 *out);
void func_00544990(f32 *pos, f32 *dir);
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s32 get_session_mode_byte(void);
u8 Coll_GetPairKind();
f32 Weapon_RollBonus(HitTarget *o, HitSweep *item);
s16 Attack_CalcEnemyDamage(HitTarget *a, HitTarget *b, AttackData *rec, u8 *out, f32 mult);
s16 Attack_CalcPlainDamage(HitTarget *a, HitTarget *b, AttackData *rec, u8 *out, f32 mult);
s32 Hit_RollDamage(HitTarget *a, HitTarget *b, AttackData *rec, u8 *out);

#endif
