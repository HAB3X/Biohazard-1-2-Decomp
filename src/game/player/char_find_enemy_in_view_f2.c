// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_find_enemy_in_view_f2.c */
/* Which enemy a character sees, in File 2. File 1's copy is char_find_enemy_in_view_f1.c. */

#include "common.h"
#include "char_find_enemy_in_view_f2.h"
#include "enums/actor_type.h"

/* Where others look at an enemy: its look bone, or its own place when it has no model or no bones.
   File 2 only. */
static inline void LookPointOf(Thing *t, Vec3 *out) {
    if (t->model == NULL) {
        *out = *(Vec3 *)t->pos;
    } else if (((ModelBones *)t->model)->bones[0] != NULL) {
        *out = *(Vec3 *)((ModelBones *)t->model)->bones[t->lookBone]->world[3];
    } else {
        *out = *(Vec3 *)t->pos;
    }
}

/* Finds the nth enemy someone can see, nearest first, or nothing (NULL). The enemy must be up and about (its enemy
   flag 1 clear), have a model, be within range, at most 300 game units above and 100 below, not hidden, and lie within
   half of fov (the width of the view, an angle; 0x10000 a full turn) of the way the character faces. Its direction is
   the one kept in the relation tables (for each character and enemy, the distance and direction between them), or with
   mode 1 the line from the character's bone 11 to the bone others look at on the enemy.
   Char_UpdateHeadLook and Player_SetStickButtons call it, so a character turns its head toward an enemy it sees.
   Name: worked out from what it does.
   How the games differ: File 1 does not test for a missing model again before it reads the bone.
   Games: File 2 only.
   Versions: Japanese. */
Thing *Char_FindEnemyInView(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range) {
    s16 heading;
    u8 *list;
    Thing *t;
    Vec3 to;
    Relation *rel;
    u8 i;
    u8 id;
    u8 n;
    Vec3 eye;

    i = n = 0;
    if (o->type == ACTOR_TYPE_PLAYER) {
        list = gEnemiesNearPlayer[o->kind];
        rel = gPlayerRelations[o->kind];
    } else {
        list = gEnemiesNearNpc[o->kind];
        rel = gNpcRelations[o->kind];
    }
    for (; list[i] != 0xFF && i < 50; i++) {
        id = list[i];
        t = &gEnemyPool[id];
        if (t != NULL && t->active != 0 && t->model != NULL && !(t->enemyFlags & 1) && rel[id].dist <= range &&
                t->pos[1] - o->pos[1] <= 300.0f && o->pos[1] - t->pos[1] <= 100.0f && (u8)rel[id].hidden == 0) {
            switch (mode) {
            case 0:
            default:
                if (!(flAbs((s16)(rel[list[i]].angle - o->rot[1])) <= flAbs(fov / 2))) {
                    continue;
                }
                break;
            case 1:
                eye = *(Vec3 *)((ModelBones *)o->model)->bones[11]->world[3];
                LookPointOf(t, &to);
                heading = Geom_HeadingTo(&eye.x, &to.x);
                if (!(flAbs((s16)(heading - o->rot[1])) <= flAbs(fov / 2))) {
                    continue;
                }
            }
            if (n == nth) {
                return t;
            }
            n++;
        }
    }
    return NULL;
}
