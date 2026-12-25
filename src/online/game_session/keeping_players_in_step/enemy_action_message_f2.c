/* FILE 2 ONLY | online > game session > keeping players in step > enemy_action_message_f2.c */
/* Enemies online, File 2: message 72, which gives an enemy's action, step and health.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "gamedecl.h"
#include "actor_f2.h"
#include "enemy.h"
#include "actor_step.h"

/* The message: an enemy's action, its step and its health. */
typedef struct {
    u8 act[2];              /* 0x0 */
    s16 hp;                 /* 0x2 */
} ActMsg;


ActorF2 *Enemy_FindActiveOfSet(EnemySet *set);  /* the set's enemy, if it is in the room */

/* Enemy_WriteStepHealthMsg72: writes network message 72, which tells the other consoles what an enemy is doing.

   The message holds the enemy's action (what it is doing: walking, attacking...), the step it has reached in that
   action, and its health; the names D_0071A004 to D_0071A006 are the message's bytes 4 to 6 (gNetMsg's, named by their
   address). In: a, the enemy; set, the enemy's entry in the level's list, which keeps the health too. Runs on the
   console that runs the enemy when the enemy starts a new action; no caller was found in the C (the enemy code reaches
   it by its address).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteStepHealthMsg72(ActorF2 *a, EnemySet *set) {
    s16 hp;

    D_0071A004[0] = a->act[0];
    D_0071A005[0] = a->act[1];
    hp = a->hp;
    set->hp = hp;
    D_0071A006[0] = hp;
}

/* Enemy_ApplyStepHealthMsg72: takes network message 72 from the console that runs an enemy and makes our copy of the
   enemy do the same: the same action and step, started from the beginning, with the same health. In: set, the enemy's
   entry in the level's list; msg, the message. Out: the enemy, or NULL (nothing) when that enemy is not in the room on
   this console. Runs on the other consoles when message 72 comes in.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyStepHealthMsg72(EnemySet *set, ActMsg *msg) {
    ActorF2 *a;
    s16 hp;

    a = Enemy_FindActiveOfSet(set);
    if (a == NULL) {
        return NULL;
    }
    a->act[0] = msg->act[0];
    a->act[1] = msg->act[1];
    a->act[2] = 0;
    a->act[3] = 0;
    hp = msg->hp;
    set->hp = hp;
    a->hp = hp;
    return a;
}
