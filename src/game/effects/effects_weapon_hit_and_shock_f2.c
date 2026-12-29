// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effects_weapon_hit_and_shock_f2.c */
/* What File 2 shows where a weapon hits, and a body that is shocked. */

#include "common.h"
#include "effect_switches.h"
#include "effects_weapon_hit_and_shock_f2.h"
#include "enums/actor_type.h"
#include "enums/weapon_kind.h"
#include "weapon_hit_effects.h"

/* The next number of a row of random ones, by the one before.
   File 2 only. */
static inline u32 NextRandom(u32 seed) {
    if (seed == 0) {
        return 0xB0;
    }
    return seed * 0xB0 % 0xFF53;
}

/* Shows what a hit looks like where it lands, by the weapon that made it. pos is the spot (moved a little for bullets
   and blunt weapons) and m the way the hit faces; o is not used. Each weapon kind has an effect in the table
   gWeaponHitEffects:
   - burst and flame: the effect alone; gas: nothing;
   - acid: the effect and the one of a blunt hit;
   - rocket: the effect at twice its size;
   - solvent: the effect in a grey-green tint;
   - axe: the effect with its parts turned at random;
   - bullets: three effects in a row, the first turned at random. The submachine gun and the assault rifle scatter the
     spot a little, and show nothing when we play together and the first online option is on.
   File 2 only. */
void Effect_SpawnWeaponHit(ActorF2 *o, Mat44 *m, f32 *pos, s32 weapon) {
    Vec3 p = gBulletHitOffset;
    Obj250L *e;
    s32 id;

    if (weapon >= WEAPON_HIT_ROWS) {
        return;
    }
    id = gWeaponHitEffects[weapon];
    switch (id) {
    case WEAPON_HIT_NONE:
        break;
    case WEAPON_HIT_BURST:
    case WEAPON_HIT_FLAME:
        Effect_SpawnStandard(NULL, pos, 0, id, 0, 0x9A993);
        break;
    case WEAPON_HIT_ACID:
        Effect_SpawnStandard(NULL, pos, 0, id, 0, 0x1A993);
        Effect_SpawnStandard(NULL, pos, 0, WEAPON_HIT_BLUNT, 0, 0x1A993);
        break;
    case WEAPON_HIT_ROCKET:
        e = Effect_Spawn(NULL, pos, 0, id, 0, 0x1A993, Effect_UpdateSimple);
        if (e != NULL) {
            e->size.x = e->size.y = e->size.z = 2.0f;
            e->placeFlags = EFFECT_PLACE_SCALED;
        }
        break;
    default:
        if (weapon == WEAPON_KIND_SUBMACHINE_GUN || weapon == WEAPON_KIND_ASSAULT_RIFLE) {
            if ((D_491366[0] & 1) && get_session_mode_byte() == 1) {
                return;
            }
            p.x = (f32)((random_number(1) & 0xF) - 8);
            p.y = (f32)((random_number(1) & 0xF) - 8);
        }
        flvecApplyMat33_2(&p, m);
        Vec3_Add(pos, pos, &p.x);
        e = Effect_Spawn(m, pos, -1, id, 0, EFFECT_FLAGS_STANDARD, Effect_UpdateSimple);
        if (e != NULL) {
            e->rot[2] = random_number(1);
            e->placeFlags = EFFECT_PLACE_TURNED;
        }
        Effect_SpawnStandard(m, pos, -1, id + 1, 0, EFFECT_FLAGS_STANDARD);
        Effect_SpawnStandard(m, pos, 0, id + 2, 0, EFFECT_FLAGS_STANDARD);
        break;
    case WEAPON_HIT_BLUNT:
        flvecApplyMat33_2(&p, m);
        Vec3_Add(pos, pos, &p.x);
        Effect_SpawnStandard(m, pos, 0, id, 0, EFFECT_FLAGS_STANDARD);
        break;
    case WEAPON_HIT_AXE:
        Effect_Spawn(m, pos, -1, id, 0, EFFECT_FLAGS_STANDARD, Effect_UpdateWithRandomPartAngle);
        break;
    case WEAPON_HIT_SOLVENT:
        e = Effect_Spawn(NULL, pos, 0, id, 0, EFFECT_FLAGS_STANDARD, Effect_UpdateSimple);
        if (e != NULL) {
            Effect_SetTint(e, 0.3f, 0.4f, 0.3f);
        }
        break;
    case WEAPON_HIT_GAS:
        break;
    }
}

/* Lets electric sparks fly round a character or an enemy that was shocked: one big flash (effect 0x8F) with a light,
   and small ones (0x90) about it. A table gives an enemy's bone, number and size by its type; a type that has no bone
   there gets three small ones round pos. Nothing happens without an actor. */
void Effect_SpawnShockSparks(ActorF2 *o, f32 *pos) {
    ShockSizes sizes = D_00719E20;
    Vec3 q;
    Vec3 p;
    s32 count;
    Obj250L *e;
    Obj250L *part;
    s32 bone = -2;
    s32 n;
    u32 seed;
    f32 size;
    f32 toCamera;

    if (o != NULL) {
        if (o->type == ACTOR_TYPE_PLAYER) {
            bone = 10;
            size = 1.0f;
            count = 8;
        } else if (o->type == ACTOR_TYPE_ENEMY) {
            bone = gShockRowOfEnemy[o->kind];
            if (bone > -1) {
                n = bone;
                bone = gShockedEnemies[n].bone;
                size = sizes.size[n];
                count = gShockedEnemies[n].count;
            }
        }
    }
    if (bone <= -2) {
        return;
    }
    if (bone == -1) {
        p = *(Vec3 *)pos;
        count = 3;
        size = 0.5f;
        toCamera = 12.5f;
    } else {
        toCamera = 50.0f * size;
        p = *(Vec3 *)((Mat44 **)((ShockedModel *)o->model)->world)[bone]->m[3];
        if (o->hitWeapon == WEAPON_KIND_STUN_GUN) {
            size *= 0.65f;
        } else if (o->hitWeapon != WEAPON_KIND_STUN_ROD) {
            size *= 0.4f;
        }
    }
    e = Effect_Spawn(NULL, &p, 0, 0x8F, 0, EFFECT_FLAGS_STANDARD, Effect_UpdateSimple);
    Light_SpawnFlashAtPos(&p);
    if (e == NULL) {
        return;
    }
    e->placeFlags = EFFECT_PLACE_TO_CAMERA | EFFECT_PLACE_SCALED;
    e->toCamera = toCamera;
    e->size.x = e->size.y = e->size.z = size;
    seed = random_number(1) & 0xFFFF;
    for (n = 0; n < count; n++) {
        q.x = p.x + ((f32)(seed % 140) - 70.0f) * size;
        seed = NextRandom(seed);
        q.y = p.y + ((f32)(seed % 140) - 70.0f) * size;
        seed = NextRandom(seed);
        q.z = p.z + ((f32)(seed % 140) - 70.0f) * size;
        part = Effect_Spawn(NULL, &q, 0, 0x90, -1, EFFECT_FLAGS_STANDARD, Effect_WaitThenStart);
        if (part == NULL) {
            return;
        }
        seed = NextRandom(seed);
        part->timer0 = seed & 0xF;
        part->placeFlags = EFFECT_PLACE_TO_CAMERA | EFFECT_PLACE_SCALED | EFFECT_PLACE_TURNED;
        part->rot[2] = seed;
        part->toCamera = toCamera;
        part->size.x = part->size.y = part->size.z = size;
    }
}
