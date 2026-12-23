// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > common update > enemy_switch_target_f2.c */
/* File 2's version of switching an enemy's target to the one who hit it (File 1's is in common_update.c). */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "enemy.h"
#include "crow_actions.h"
#include "dog_f1.h"
#include "gamedecl.h"
#include "game_enemies_common_update_decls.h"
#include "game_setup.h"
#include "enemy_messages_f2_externs.h"
#include "enums/actor_type.h"


u8 Enemy_IsRunByThisMachine(Thing *t);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
s32 Char2_IsInMotion41(DrawObjFull *o);

/* With a chance of the given number in 32, an enemy that this machine runs turns on whoever hit it: if that is a
   player or NPC in its room, in the game and not poisoned, it becomes the target, the set's follow flag goes up and
   the hold timers start. Returns 1 when it did.
   File 2 only. */
s32 Enemy_SwitchTargetToAttacker(Thing *t, s32 chance) {
    DrawObjFull *c;
    u8 set;

    if (Enemy_IsRunByThisMachine(t) == 0) {
        return 0;
    }
    if (t->enemyFlags & 0x20) {
        return 0;
    }
    if (t->scripted == 1) {
        return 0;
    }
    if (((u16)random_number(1) & 0x1F) >= (u8)chance) {
        return 0;
    }
    c = (Character *)t->partner;
    if (c->room != t->room) {
        return 0;
    }
    if (c->type != ACTOR_TYPE_PLAYER && c->type != ACTOR_TYPE_NPC) {
        return 0;
    }
    if (c->active == 0) {
        return 0;
    }
    if (Char_IsOutOfGame(c, 0) != 0) {
        return 0;
    }
    if (Char2_IsInMotion41(c) != 0) {
        return 0;
    }
    if (c->status & 8) {
        return 0;
    }
    if (!(c->fadeColor & 0xFF000000)) {
        return 0;
    }
    t->target = c;
    t->enemyFlags |= 0x20;
    set = t->set;
    gEnemySetsDead[set * 0x60] |= 0x20;
    Enemy_ForgetTargets(t);
    t->targetIndex = c->kind;
    if (c->type == ACTOR_TYPE_PLAYER) {
        t->target = &gPlayers[c->index];
        t->targetIsNpc = 0;
    } else {
        t->target = &gNpcPool[c->index];
        t->targetIsNpc = 1;
    }
    t->interest[(u8)t->targetIsNpc][t->targetIndex] = 0x1FFF;
    t->unkC30 = (s16)D_00737A90[t->kind] * (s16)(60 / gFrameStep);
    FIELD(t, s16, 0xC50) = 300 / gFrameStep;
    return 1;
}
