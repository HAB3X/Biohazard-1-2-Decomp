// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > targeting > enemy_show_hit_effect_f1.c */
/* The effect File 1 shows where an enemy is hit. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_show_hit_effect_f1_decls.h"
#include "enums/enemy_type.h"
#include "contact_effect.h"
#include "surface_walker.h"


/* Shows the effect of a hit on an enemy: blood, sparks and the like, turned to face back the way the blow came, kept
   level.
   Where: at random one of four places for its reaction (hitMotion): a bone and how far in front of it. The queen leech,
   the G mutant and Thanatos in its second form (def not 0) have places of their own. On a wall or ceiling the place is
   twice as far off and straight up instead of ahead; for a hit from behind it is at the back.
   Which: the hit's own kind (hitKind), which some enemies change. The leechman also bursts.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Enemy_ShowHitEffect(Thing *t, u8 enemyType) {
    f32 pos[3];
    f32 dir[4];
    f32 out[4];
    f32 ofs[4];
    f32 up[4];
    Mat44 m;    /* the bone's place, then the way the effect faces. match: with a matrix for each the code is 10
                   instructions shorter */
    Mat44 **bones;
    u8 r;
    s32 effect;

    r = random_number(1) & 3;
    bones = (Mat44 **)t->model->bones;
    ofs[1] = 0.0f;
    switch (enemyType) {
    case ENEMY_QUEEN_LEECH:
        m = *bones[gQueenLeechHitPoints[t->hitMotion][r].part];
        ofs[2] = gQueenLeechHitPoints[t->hitMotion][r].offset;
        ofs[1] /= 2.0f; /* match: it halves a 0; without it the code is 7 instructions shorter */
        break;
    case ENEMY_G_MUTANT:
        m = *bones[gGMutantHitPoints[t->hitMotion][r].part];
        ofs[2] = gGMutantHitPoints[t->hitMotion][r].offset;
        break;
    case ENEMY_THANATOS:
        if (t->def != 0) {
            m = *bones[gThanatosHitPoints[t->hitMotion][r].part];
            ofs[2] = gThanatosHitPoints[t->hitMotion][r].offset;
        } else {
            m = *bones[gEnemyHitPoints[enemyType][t->hitMotion][r].part];
            ofs[2] = gEnemyHitPoints[enemyType][t->hitMotion][r].offset;
        }
        break;
    default:
        m = *bones[gEnemyHitPoints[enemyType][t->hitMotion][r].part];
        ofs[2] = gEnemyHitPoints[enemyType][t->hitMotion][r].offset;
        break;
    }
    pos[0] = m.m[3][0];
    pos[1] = m.m[3][1];
    pos[2] = m.m[3][2];
    ofs[0] = 0.0f;
    if (t->unkC29 == SURFACE_WALL || t->unkC29 == SURFACE_CEILING) { /* its posture as this frame began */
        ofs[1] = 2.0f * ofs[2];
        ofs[2] = 0.0f;
    } else if (t->hitWhere == 2) { /* from behind */
        ofs[2] *= -1.0f;
    }
    Actor_RotateVector(t, ofs, out);
    pos[0] += out[0];
    pos[1] += out[1];
    pos[2] += out[2];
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
    case ENEMY_GIANT_BEE:
    case ENEMY_GIANT_SPIDER:
    case ENEMY_CATERPILLAR:
    case 18:
    case ENEMY_SCISSORTAIL:
        if (effect == 1 || effect == 3) {
            effect = CONTACT_PUFF;
        }
        break;
    case ENEMY_LEECHMAN:
        spawn_effect_b9_burst(t, pos);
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
    Effect_SpawnContactByKind((s32)t, &m, pos, effect);
}
