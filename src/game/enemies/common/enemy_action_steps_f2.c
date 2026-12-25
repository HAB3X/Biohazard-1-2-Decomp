/* FILE 2 ONLY | game > enemies > common > enemy_action_steps_f2.c */
/* Four functions that one family of File 2 enemies share. Which enemy it is is not known yet; probably type 18, the
   type Enemy_WakeHiddenEnemy wakes. The family comes in three variants (the byte unk5: 0, 1 or 2).

   An enemy's action is what it is doing (action 1: moving about; 2: attacking; 5: hidden, waiting to come back), and
   each action runs in numbered steps. The family's tables list one function per action (D_00720110) and per step
   (f2_D_00720130 for action 1, D_007201D0 for action 5).

   Enemy_RunAction runs action 5 each frame. Enemy_PickActionByTarget chooses the next action from where the target
   is. Enemy_GoToNearestItem is used by other enemies' steps (player_36_f2.c), and Enemy_WakeHiddenEnemy by
   Enemy_WakeUp (player_9_f2.c).

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_f2.h"
#include "enemy_f2_steps.h"
#include "hit_shapes.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"

/* Sends an enemy to the nearest item lying on the floor, to eat it.

   What the player sees: the enemy heads for an item on the ground.
   In: a, the enemy. Out: 1 when an item was found and the enemy sent after it; 0 when not. Only variant 0 looks, and
   not when the enemy's set of step functions (picked by a value of its own, unk4) is set 1. The step of action 1
   depends on how far the item is: over 200 game units, step 7; over 50, step 8 (both are code not turned into C yet,
   by their distances a far and a near approach); nearer, step 9 (Enemy_EatNearestItem: it eats the item).
   Enemy_Update (player_36_f2.c) calls it as the enemy looks about.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 Enemy_GoToNearestItem(ActorF2 *a) {
    f32 dist;

    if (a->unk5 != 0) {
        return 0; /* variants 1 and 2 never go for items */
    }
    if (a->unk4 == 1) {
        return 0;
    }
    /* unkC60 receives where the nearest item lies */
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

/* Runs action 5, the enemy hidden and waiting to come back, for one frame. Its steps (a table in the game's data,
   D_007201D0) are: 0 waits hidden until it may come back (Enemy_HiddenWaitForRespawn), 1 comes back to life
   (Enemy_Revive), 2 shows itself again (Enemy_Reappear), 3 a hidden step (Enemy_StepHidden), 4 not turned into C yet
   (Enemy18_StepComeBackIn). The name (ours) says only that it runs an action; it runs only action 5, for the enemies
   whose table of actions (game_ptr_tables_f2.c) lists it there.

   When the game runs it: once a frame while the enemy is in action 5.
   In: a, the enemy. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunAction(ActorF2 *a) {
    f32 size;

    /* Every frame: nothing can hit it, it is not put on the floor, and players' aim (flag 1) and partners (0x200)
       skip it; what flag 0x100 does is not known yet. */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->noFloor = 1; /* it is not put on the floor */
    a->enemyFlags |= 0x301;
    /* The first frame only: it casts a shadow, is drawn at its type's size, and, offline and unless it is variant 2,
       gets its weight for being pushed (weight decides how easily others push it). Variant 0 also gets its shadow
       shape. */
    if (a->act[2] == 0) {
        a->castsShadow = 1;
        a->motion = -1;   /* no animation chosen yet */
        a->unkCE7 = 0xFF; /* not known yet */
        size = Enemy_GetScale(a);
        a->scaleX = a->scaleY = a->scaleZ = size; /* its drawn size across, up and along */
        if (is_session_offline() == 1 && a->unk5 != 2) {
            a->weight = Actor_GetPushWeight(a);
        }
        if (a->unk5 == 0) {
            a->shadowDef = D_00720940[a->unk5]; /* the shadow shapes, one per variant */
        }
    }
    D_007201D0[a->act[1]](a); /* run the current step */
}

/* Chooses the enemy's next action from where its target is: attack when it can reach, else turn, wait or chase.

   In: a, the enemy; p, its target (a player or a partner). Out: nothing; act[0] (the action) and act[1] (its step)
   are set:
        the target is within reach (chaseRange) and the enemy notices it: action 2, attack
        the target is more than a quarter turn to either side: action 1, step 4 (code not turned into C yet; by this
        choice, a turn)
        the target is nearer than chaseRange: action 1, step 3 (code not in C yet: it stands in place until its timer
        runs out)
        otherwise: action 1, step 6 (Enemy_ChaseGoal: it chases) one time in three, step 4 the rest
   No C code calls it by name: a table of enemy functions (game_ptr_tables_f2.c) holds it.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_PickActionByTarget(ActorF2 *a, void *p) {
    /* Npc_MayInteractWith: whether the enemy notices its target within chaseRange. The two numbers it passes on to
       Enemy_Notices, 0x8000 and 0x11, pick how it looks; what each picks is not known yet. */
    if (Npc_MayInteractWith(a, p, 0x8000, 0x11, a->chaseRange) != 0) {
        a->act[0] = 2;
        a->act[1] = 0;
        return;
    }
    if (a->targetAngle < -0x4000 || a->targetAngle > 0x4000) { /* 0x4000 is a quarter turn */
        a->act[0] = 1;
        a->act[1] = 4;
    } else if (a->targetDist < a->chaseRange) {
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
   In: a, the enemy doing the waking; only variant 2 does anything. Out: nothing. It takes the first enemy of type 18
   (0x12; which enemy that is is not known yet) in use that is variant 1, waits hidden (its hidden step, a value of its
   record, is 4) and whose room timer is off. A hidden step is how far a hidden enemy has got towards coming back; the
   room's record of the enemy (gEnemySets) keeps it too. That enemy's hidden step becomes 5, the other players are told
   (message 0x32: an enemy's hidden step changed), and it goes to action 5 (hidden), step 4.

   Name: worked out from what it does.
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
        if (n->active != 0 && n->kind == 0x12 && n->def == 1 && n->unkC48 == 4
                && gEnemySetTimer[n->set] == 0xFF) { /* 0xFF: the room timer is off */
            n->unkC48 = 5;
            slot = n->set;
            gEnemySets[slot].hiddenStep = 5;            /* the room's record */
            Enemy_SendChangedMessage(n, 0x32, slot, 5); /* tell the other players */
            Enemy_ChangeAction(n, 5, 4);
            return;
        }
    }
}
