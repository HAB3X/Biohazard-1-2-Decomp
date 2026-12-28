// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > player > char_find_enemy_in_view_f1.c */
/* Which enemy a character sees, in File 1. File 2's copy is char_find_enemy_in_view_f2.c. */

#include "common.h"
#include "object.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "gamedecl.h"
#include "char_find_enemy_in_view_f1_decls.h"
#include "enums/actor_type.h"

#pragma push
#pragma optimization_level 4 /* match: at the file's own level 3, seven instructions come out in another order */
/* Finds the nth enemy someone can see, nearest first, or nothing (NULL). The enemy must be up and about (its enemy
   flag 1 clear), have a model, be within range, at most 300 game units above and 100 below, not hidden, and lie within
   half of fov (the width of the view, an angle; 0x10000 a full turn) of the way the character faces. Its direction is
   the one kept in the relation tables (for each character and enemy, the distance and direction between them), or with
   mode 1 the line from the character's bone 11 to the bone others look at on the enemy.
   Char_UpdateHeadLook and Player_SetStickButtons call it, so a character turns its head toward an enemy it sees.
   Name: worked out from what it does.
   How the games differ: File 2 looks for the enemy's bone in another order.
   Games: File 1 only.
   Versions: Japanese. */
Thing *Char_FindEnemyInView(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range) {
    Vec3 to;
    Vec3 eye;
    Thing *t;
    Relation *rel;
    u8 *list;
    u8 i;
    u8 n;

    i = n = 0;
    if (o->type == ACTOR_TYPE_PLAYER) {
        list = gEnemiesNearPlayer[o->kind];
        rel = gPlayerRelations[o->kind];
    } else {
        list = gEnemiesNearNpc[o->kind];
        rel = gNpcRelations[o->kind];
    }
    for (; list[i] != 0xFF && i < 50; i++) {
        t = &gEnemyPool[list[i]];
        if (t == NULL || t->active == 0 || t->model == NULL || (t->enemyFlags & 1)) {
            continue;
        }
        if (!(rel[list[i]].dist <= range) || !(t->pos[1] - o->pos[1] <= 300.0f) ||
            !(o->pos[1] - t->pos[1] <= 100.0f) || (u8)rel[list[i]].hidden != 0) {
            continue;
        }
        switch (mode) {
        case 0:
        default:
            if (!(flAbs((s16)(rel[list[i]].angle - o->rot[1])) <= flAbs(fov / 2))) {
                continue;
            }
            break;
        case 1:
            eye = *(Vec3 *)((ModelBones *)o->model)->bones[11]->world[3];
            if (((ModelBones *)t->model)->bones[0] != NULL) {
                to = *(Vec3 *)((ModelBones *)t->model)->bones[t->lookBone]->world[3];
            } else {
                to = *(Vec3 *)t->pos;
            }
            /* match: the direction is cut to 16 bits before and after the subtraction; once is two instructions less.
               */
            if (!(flAbs((s16)((s16)Geom_HeadingTo(&eye.x, &to.x) - o->rot[1])) <= flAbs(fov / 2))) {
                continue;
            }
            break;
        }
        if (n == nth) {
            return t;
        }
        n++;
    }
    return NULL;
}
#pragma pop
