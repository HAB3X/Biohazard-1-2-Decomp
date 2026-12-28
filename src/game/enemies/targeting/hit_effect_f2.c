// cc: mwcps2-3.0b52-030722 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > targeting > hit_effect_f2.c */
/* Enemies being hit, File 2: which effect (blood, sparks and so on) shows where the hit landed.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "enemy_hit.h"
#include "enums/enemy_type.h"
#include "enums/weapon_kind.h"
#include "contact_effect.h"
#include "vu0.h"

/* Shows the effect of a hit on an enemy, where the hit landed.

   What the player sees: a spurt or spark at the point of the hit, facing back the way the hit came from.
   When the game runs it: when an enemy answers a hit of any kind but 0 (through the table gHitEffects).
   In: t, the enemy; enemyType is not read. Out: nothing.

   Which effect: the hit's own kind (hitKind; contact_effect.h names some), changed for some enemies. Enemy types given
   by number have no name yet:
        any enemy but the zombie: kind 9 becomes 3
        zombie: kind 9 becomes a blood burst; so does kind 3 on a hard hit (strength 2) with hit motion 0
        giant spider, type 18, scissortail: kinds 1 and 3 become a puff
        types 12, 13, 35, 51: all but the weapon's own, the sparks and 13 become 5 (14 for the submachine gun and the
        assault rifle)
        type 33: the shotguns and the hunting rifle give 12
        Thanatos in its second form (def not 0): all but the weapon's own become 11 (12 for hit motion 4)
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_ShowHitEffect(Thing *t, u8 enemyType) {
    f32 up[4];
    f32 dir[3];
    Mat44 m;
    s32 effect;

    /* A set of directions (matrix) that faces back along the hit, kept level. */
    dir[0] = -1.0f * t->hitDir[0];
    dir[1] = -1.0f * t->hitDir[1];
    dir[2] = -1.0f * t->hitDir[2];
    flmatInit(&m);
    up[0] = 0.0f;
    up[1] = 1.0f;
    up[2] = 0.0f;
    /* match: the cast keeps the compiler from saving the address of dir[1] across flmatInit. */
    ((f32 *)dir)[1] = 0.0f;
    Mat_MakeBasisZAxisZY(&m, dir, up);

    effect = t->hitKind;
    if (effect == CONTACT_NONE && t->kind != ENEMY_ZOMBIE) {
        effect = 3;
    }

    switch (t->kind) {
    case ENEMY_ZOMBIE:
        if (effect == CONTACT_NONE) {
            effect = CONTACT_BLOOD_BURST;
        } else if (effect == 3 && t->hitMotion == 0 && t->hitStrength == 2) {
            effect = CONTACT_BLOOD_BURST;
        }
        break;
    case ENEMY_GIANT_SPIDER:
    case 18:
    case ENEMY_SCISSORTAIL:
        if (effect == 1 || effect == 3) {
            effect = CONTACT_PUFF;
        }
        break;
    case 12:
    case 13:
    case 35:
    case 51:
        if (effect != CONTACT_WEAPON && effect != CONTACT_SPARKS && effect != 13) {
            if (t->hitWeapon == WEAPON_KIND_SUBMACHINE_GUN || t->hitWeapon == WEAPON_KIND_ASSAULT_RIFLE) {
                effect = 14;
            } else {
                effect = 5;
            }
        }
        break;
    case 33:
        if (t->hitWeapon == WEAPON_KIND_SHOTGUN || t->hitWeapon == WEAPON_KIND_SHOTGUN_E ||
            t->hitWeapon == WEAPON_KIND_HUNTING_RIFLE) {
            effect = 12;
        }
        break;
    case ENEMY_THANATOS:
        if (t->def != 0 && effect != CONTACT_WEAPON) {
            if (t->hitMotion == 4) {
                effect = 12;
            } else {
                effect = 11;
            }
        }
        break;
    }
    Effect_SpawnContactByKind((s32)t, &m, t->hitPos, effect); /* start the effect at the point of the hit */
}
