// cc: mwcps2-3.0b52-030722 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > targeting > hit_effect_f2.c */
/* Enemies being hit, File 2: which effect (blood, sparks and so on) shows where the hit landed.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "enemy_hit.h"
#include "enums/enemy_type.h"
#include "vu0.h"

/* Shows the effect of a hit on an enemy, where the hit landed.

   What the player sees: a spurt or spark at the point of the hit, facing back the way the hit came from.
   When the game runs it: when an enemy answers a hit of any kind but 0 (through the table gHitEffects).
   In: t, the enemy; enemyType is not read. Out: nothing.

   Which effect: the hit's kind (a number for the kind of spurt or spark; which picture each number shows is not
   worked out yet), changed for some enemies. Types named by number below (0x12 = 18, 0xC = 12, 0xD = 13, 0x23 = 35,
   0x33 = 51, 0x21 = 33) have no names yet:
        any enemy but the zombie: kind 9 becomes 3
        zombie: kind 9 becomes 7; so does kind 3 on a hard hit (strength 2) with hit animation 0
        giant spider, type 0x12, scissortail: kinds 1 and 3 become 8
        types 0xC, 0xD, 0x23, 0x33: all but 6, 10 and 13 become 5 (14 for weapons 11 and 15)
        type 0x21: weapons 12, 13 and 14 give 12
        Thanatos (when its "def" value is set): all but 6 become 11 (12 for hit animation 4)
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
    /* Code note: written through a cast so the rebuilt code is the same (match: the cast keeps the compiler from
       saving the address of dir[1] across flmatInit). */
    ((f32 *)dir)[1] = 0.0f;
    Mat_MakeBasisZAxisZY(&m, dir, up);

    effect = t->hitKind;
    if (effect == 9 && t->kind != ENEMY_ZOMBIE)
        effect = 3;

    switch (t->kind) {
    case ENEMY_ZOMBIE:
        if (effect == 9)
            effect = 7;
        else if (effect == 3 && t->hitMotion == 0 && t->hitStrength == 2)
            effect = 7;
        break;
    case ENEMY_GIANT_SPIDER:
    case 0x12:
    case ENEMY_SCISSORTAIL:
        if (effect == 1 || effect == 3)
            effect = 8;
        break;
    case 0xC:
    case 0xD:
    case 0x23:
    case 0x33:
        if (effect != 6 && effect != 10 && effect != 13) {
            if (t->hitWeapon == 11 || t->hitWeapon == 15)
                effect = 14;
            else
                effect = 5;
        }
        break;
    case 0x21:
        if (t->hitWeapon == 12 || t->hitWeapon == 13 || t->hitWeapon == 14)
            effect = 12;
        break;
    case ENEMY_THANATOS:
        if (t->def && effect != 6) {
            if (t->hitMotion == 4)
                effect = 12;
            else
                effect = 11;
        }
        break;
    }
    Effect_SpawnContactByKind((s32)t, &m, t->hitPos, effect); /* start the effect at the point of the hit */
}
