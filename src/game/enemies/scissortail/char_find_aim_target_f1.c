// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > scissortail > char_find_aim_target_f1.c */
/* One function of File 1: Char_FindAimTarget. */

#include "common.h"
#include "object.h"
#include "model.h"
#include "thing.h"
#include "relation.h"
#include "vu0.h"
#include "gamedecl.h"
#include "char_find_aim_target_f1_decls.h"
#include "enums/actor_type.h"

/* match: sums the entry offset and table base in the original's operand order.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 AddOff(s32 a, s32 b) {
    return a + b;
}


/* Picks the enemy a character aims at when it raises its weapon (Char_PickAimTarget calls it), and returns it (0:
   none). It takes the first enemy in the character's list of nearby enemies (gEnemiesNearPlayer, or gEnemiesNearNpc
   for a partner; whether that list is nearest first is not checked here) that players may aim at, is within range,
   not hidden from it, its aim bone no more than 300 game units above the character and its feet no more than 100
   below, and within the character's aim width (D_006E7810: one angle per character) of where it faces. It keeps the
   enemy's set number in unkCDC (0xFF: none) and sets the aim heading to it. Offline, a computer partner aims at the
   enemy it watches (watched, the member at unk1068) instead, unless that one is hidden from it.
   Code note: this C does what the original does but does not yet rebuild the same machine code (the line above: two
   values sit in swapped places), so the build uses the original's code here.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Char_FindAimTarget(DrawObjFull *o, f32 range) {
    Relation *rel;
    u8 *list;
    u8 i;
    Thing *t;

    if (is_session_offline() == 1 && o->type == ACTOR_TYPE_PLAYER && o->isNpc && (t = (Thing *)o->watched) != NULL) {
        if ((u8)gPlayerRelations[o->kind][((DrawObjFull *)t)->index].hidden != 0 ||
            (u8)gPlayerRelations[o->kind][((DrawObjFull *)t)->index].unk7 != 0) {
            o->unkCDC = 0xFF;
            return 0;
        }
        o->unkCDC = t->set;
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
            (*(FlBone **)(t->unk551 * 4 + (u8 *)t->model + 0x820))->world[3][1] - o->pos[1] <= 300.0f &&
            o->pos[1] - t->pos[1] <= 100.0f && (u8)rel[list[i]].hidden == 0 &&
            flAbs((s16)(rel[list[i]].angle - o->unk92)) <= (u32)D_006E7810[o->character]) {
            o->aimPitchAdd = 0;
            o->aimHeading = *(u16 *)(AddOff(list[i] * 8, (s32)rel) + 4);
            o->unkCD8 = 0;
            o->aimPitch = 0;
            o->unkCDC = t->set;
            return (s32)t;
        }
    }
    o->unkCDC = 0xFF;
    return 0;
}
