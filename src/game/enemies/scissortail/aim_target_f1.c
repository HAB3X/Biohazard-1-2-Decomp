/* FILE 1 ONLY | game > enemies > scissortail > aim_target_f1.c */
/* The enemy a character's weapon locks on to when it is raised (not only the scissortail).

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "model.h"
#include "thing.h"
#include "relation.h"
#include "gamedecl.h"
#include "game_enemies_scissortail_decls.h"
#include "keeping_players_in_step_decls.h"
#include "enums/actor_type.h"


#ifdef NON_MATCHING   /* 16 of 188 instructions differ: the enemy's and the list entry's registers are swapped */
/* Aims at the nearest enemy o can see within range, ahead of it and at about its height, and returns it (0: none).
   Offline, a computer partner aims at the enemy it watches (unk1068) instead.
   Name: from a community label, not checked against the game.
   Games: File 1 only.
   Versions: Japanese. */
s32 Char_FindAimTarget(DrawObjFull *o, f32 range) {
    Relation *rel;
    u8 *list;
    u8 i;
    Thing *t;

    if (is_session_offline() == 1 && o->type == ACTOR_TYPE_PLAYER && o->isNpc && o->watched != NULL) {
        if ((u8)gPlayerRelations[o->kind][o->watched->index].hidden != 0 ||
            (u8)gPlayerRelations[o->kind][o->watched->index].unk7 != 0) {
            o->unkCDC = 0xFF;
            return 0;
        }
        o->unkCDC = o->watched->character;
        return (s32)o->watched;
    }
    i = 0;
    if (o->type == ACTOR_TYPE_PLAYER) {
        list = gEnemiesNearPlayer[o->kind];
        rel = gPlayerRelations[o->kind];
    } else {
        list = gEnemiesNearNpc[o->kind];
        rel = gNpcRelations[o->kind];
    }
    for (; list[i] != 0xFF && i < 50; i++) {
        t = &gEnemyPool[list[i]];
        if (!(t->enemyFlags & 1) && rel[list[i]].dist <= range &&
            ((FlBone **)t->model->blockTable)[t->unk551]->world[3][1] - o->pos[1] <= 300.0f &&
            o->pos[1] - t->pos[1] <= 100.0f && (u8)rel[list[i]].hidden == 0 &&
            flAbs((s16)(rel[list[i]].angle - o->rot[1])) <= (u32)D_006E7810[o->character]) {
            o->aimPitchAdd = 0;
            o->aimHeading = *(u16 *)&rel[list[i]].angle;
            o->unkCD8 = 0;
            o->aimPitch = 0;
            o->unkCDC = t->set;
            return (s32)t;
        }
    }
    o->unkCDC = 0xFF;
    return 0;
}
#endif
