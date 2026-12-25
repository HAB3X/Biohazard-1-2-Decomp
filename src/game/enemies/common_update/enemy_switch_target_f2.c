// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > common update > enemy_switch_target_f2.c */
/* An enemy turns on whoever hit it (File 2's version; File 1's is in common_update.c).

   Games: File 2 only.
   Versions: Japanese. */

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

/* An enemy that was just hit may turn on its attacker.

   What the player sees: you hit an enemy that was after someone else, and now it comes for you. Others of its group may
   follow (see the "follow" note below).
   When the game runs it: when an enemy takes a hit.
   In: t, the enemy; chance, how likely it is to turn, out of 32.
   Out: 1 when the enemy took the attacker as its target, 0 when it did not.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy_SwitchTargetToAttacker(Thing *t, s32 chance) {
    DrawObjFull *c; /* whoever hit the enemy */
    u8 set; /* the enemy's row in the table of enemy groups (gEnemySets) */

    /* Online, only the machine that runs this enemy decides. */
    if (Enemy_IsRunByThisMachine(t) == 0) {
        return 0;
    }
    /* It has already turned on an attacker once (flag 0x20): not again. */
    if (t->enemyFlags & 0x20) {
        return 0;
    }
    /* A script is moving this enemy: it picks no targets. */
    if (t->scripted == 1) {
        return 0;
    }
    /* The dice: a random number from 0 to 31 must be under "chance". */
    if (((u16)random_number(1) & 0x1F) >= (u8)chance) {
        return 0;
    }
    /* "partner" is who did the last thing to the enemy: here, whoever hit it. */
    c = (Character *)t->partner;
    /* The attacker must be in the same room, */
    if (c->room != t->room) {
        return 0;
    }
    /* be a player's character or a computer-run person (not another enemy), */
    if (c->type != ACTOR_TYPE_PLAYER && c->type != ACTOR_TYPE_NPC) {
        return 0;
    }
    /* be in use, */
    if (c->active == 0) {
        return 0;
    }
    /* still be in the game, */
    if (Char_IsOutOfGame(c, 0) != 0) {
        return 0;
    }
    /* not be playing animation 0x41 (what it shows is not known yet), */
    if (Char2_IsInMotion41(c) != 0) {
        return 0;
    }
    /* not have status flag 8 (one of the two "dying" flags), */
    if (c->status & 8) {
        return 0;
    }
    /* and be visible: the top byte of fadeColor is how solid it is drawn, and 0 is fully see-through. */
    if (!(c->fadeColor & 0xFF000000)) {
        return 0;
    }
    /* Take the attacker as the target, and note that this enemy has turned (flag 0x20). */
    t->target = c;
    t->enemyFlags |= 0x20;
    /* Raise flag 0x20 on the enemy's group too. Enemy_FollowPendingTargetF2 sees it and sends the group after the same
       target. (The group's field is named "dead" after its other use.) */
    set = t->set;
    gEnemySets[set].dead |= 0x20;
    Enemy_ForgetTargets(t); /* forget everyone else it was interested in */
    /* Note who the target is: its number, and whether it is a player (0) or a computer-run person (1). The target
       pointer is set again from the game's own tables of players and of computer-run people. */
    t->targetIndex = c->kind;
    if (c->type == ACTOR_TYPE_PLAYER) {
        t->target = &gPlayers[c->index];
        t->targetIsNpc = 0;
    } else {
        t->target = &gNpcPool[c->index];
        t->targetIsNpc = 1;
    }
    /* Interest in this target as high as it goes (0x1FFF), so nothing else outbids it. */
    t->interest[(u8)t->targetIsNpc][t->targetIndex] = 0x1FFF;
    /* Keep the target for a while. D_00737A90 has a number of seconds for each enemy type. A second is 60 ticks, and
       gFrameStep is how many ticks one frame takes, so 60 / gFrameStep is the frames in a second. */
    t->targetHoldFrames = (s16)D_00737A90[t->kind] * (s16)(60 / gFrameStep);
    /* A second timer of 5 seconds (300 ticks); what it holds back is not known yet. */
    ((TargetHoldView *)t)->holdTimer = 300 / gFrameStep;
    return 1;
}
