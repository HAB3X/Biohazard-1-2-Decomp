/* FILE 2 ONLY | game > enemies > common > enemy_action_steps_f2.c */
/* Four functions that one family of File 2 enemies share. Which enemies they are is not known yet; they come in three
   variants (the byte unk5: 0, 1 or 2).

   Enemy_RunAction runs every frame and runs the current step from the table D_007201D0. Enemy_PickActionByTarget
   chooses the next action from where the player is. Enemy_GoToNearestItem is used by other enemies' steps
   (player_36_f2.c), and Enemy_WakeHiddenEnemy by Enemy_WakeUp (player_9_f2.c).

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_f2.h"
#include "enemy_f2_steps.h"
#include "hit_shapes.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"

/* Sends an enemy to the nearest item lying on the floor.

   What the player sees: the enemy heads for an item on the ground.
   In: a, the enemy. Out: 1 when an item was found and the enemy sent after it; 0 when not. Only variant 0 looks, and
   not when its unk4 is 1. The step depends on how far the item is: over 200 units, action 1 step 7; over 50, step 8;
   nearer, step 9.

   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy_GoToNearestItem(ActorF2 *a) {
    f32 dist;

    if (a->unk5 != 0) {
        return 0;
    }
    if (a->unk4 == 1) {
        return 0;
    }
    if (ItemActor_FindNearestToPos(a->pos, a->unkC60) != 0) {
        dist = flvecCalcDistance(a->pos, a->unkC60);
        if (dist > 200.0f) {
            Enemy_ChangeAction(a, 1, 7);
        } else if (dist > 50.0f) {
            Enemy_ChangeAction(a, 1, 8);
        } else {
            Enemy_ChangeAction(a, 1, 9);
        }
        return 1;
    }
    return 0;
}

/* Runs the enemy's action for one frame.

   When the game runs it: once a frame while the enemy is in this action.
   In: a, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunAction(ActorF2 *a) {
    f32 size;

    /* Every frame: nothing can hit it, it is not put on the floor, and partners ignore it (enemy flags 0x301). */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->noFloor = 1; /* it is not put on the floor */
    a->enemyFlags |= 0x301;
    /* The first frame only: it casts a shadow, is drawn at its type's size, and, offline and unless it is variant 2,
       gets its weight for being pushed. Variant 0 also gets its shadow shape. */
    if (a->act[2] == 0) {
        a->castsShadow = 1;
        a->motion = -1;
        a->unkCE7 = 0xFF;
        size = Enemy_GetScale(a);
        a->unkB4 = a->unkB8 = a->unkBC = size;
        if (is_session_offline() == 1 && a->unk5 != 2) {
            a->weight = Actor_GetPushWeight(a);
        }
        if (a->unk5 == 0) {
            a->shadowDef = D_00720940[a->unk5];
        }
    }
    D_007201D0[a->act[1]](a); /* run the current step */
}

/* Chooses the enemy's next action from where its target is.

   In: a, the enemy; p, the player. Out: nothing; act[0] and act[1] are set:
        the player is within reach (distance unkBD4) and in front: action 2 (attack)
        the target is more than a quarter turn to either side: action 1, step 4
        the target is nearer than unkBD4: action 1, step 3
        otherwise: action 1, step 6 one time in three, step 4 the rest

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_PickActionByTarget(ActorF2 *a, void *p) {
    if (Npc_MayInteractWith(a, p, 0x8000, 0x11, a->unkBD4) != 0) {
        a->act[0] = 2;
        a->act[1] = 0;
        return;
    }
    if (a->unkBF4 < -0x4000 || a->unkBF4 > 0x4000) {
        a->act[0] = 1;
        a->act[1] = 4;
    } else if (a->unkBEC < a->unkBD4) {
        a->act[0] = 1;
        a->act[1] = 3;
    } else if (random_number(1) % 3 == 0) {
        a->act[0] = 1;
        a->act[1] = 6;
    } else {
        a->act[0] = 1;
        a->act[1] = 4;
    }
}

/* A variant 2 enemy wakes a hidden one.

   What the player sees: an enemy that was lying hidden comes to life.
   In: a, the enemy doing the waking; only variant 2 does anything. Out: nothing. It takes the first enemy of type 0x12
   in use whose unkBD2 is 1, that waits hidden (hidden step 4) and whose room timer is off. That enemy's hidden step
   becomes 5 in the room's record, the other players are told (message 0x32: its hidden step), and it goes to action 5,
   step 4.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WakeHiddenEnemy(ActorF2 *a) {
    ActorF2 *n;
    u8 slot;

    n = gEnemyList;
    if (a->unk5 != 2) {
        return;
    }
    for (; n != NULL; n = n->next) {
        if (n->active != 0 && n->kind == 0x12 && n->unkBD2 == 1 && n->unkC48 == 4
                && gEnemySetTimer[n->set] == 0xFF) {
            n->unkC48 = 5;
            slot = n->set;
            gEnemySets[slot].hiddenStep = 5;
            Enemy_SendChangedMessage(n, 0x32, slot, 5);
            Enemy_ChangeAction(n, 5, 4);
            return;
        }
    }
}
