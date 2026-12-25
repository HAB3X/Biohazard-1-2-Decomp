/* FILE 2 ONLY | game > enemies > common update > enemy_small_messages_f2.c */
/* File 2's small online messages about an enemy: its health (8), its x position (20), its action and timers (55) and
   its set's timer (73).

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_f2.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "job.h"
#include "object.h"
#include "options.h"
#include "alpha_hunter_actions.h"
#include "enemy_set_routes_f2.h"

/* A message with an actor's two timers, its byte 0xC43 and its action. */
typedef struct {
    s16 unkC;           /* 0x00 */
    s16 unk12;          /* 0x02 */
    u8 unkC43;          /* 0x04 */
    u8 pad5;
    u8 act[4];          /* 0x06 */
} ActionMsg;

extern s16 D_0071A004[];
extern u8 D_0071A008[];
ActorF2 *Enemy_FindActiveOfSet(EnemySet *set);   /* the set's actor, if it is in the room */

/* Message 8, write: puts the enemy's health in the message; the set keeps it too.
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteHealthMsg8(ActorF2 *a, EnemySet *set) {
    set->hp = a->hp;
    D_0071A004[0] = a->hp;
}

/* Message 20, write: puts the enemy's x position in the message. The other machines move their copy of the enemy to
   it and start step 3 of its attack (Enemy_ApplyPlaceXMsg20).
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WritePlaceXMsg20(ActorF2 *a) {
    D_0071A004[0] = a->pos[0];
}

/* Message 55, write: puts the enemy's action, step and the two numbers after them, two of its timers and its target
   number in the message; the set keeps its health.
   Runs online on the machine that runs the enemy, when it changes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WriteActionTimersMsg55(ActorF2 *a, EnemySet *set) {
    u16 i;

    set->hp = a->hp;
    for (i = 0; i < 4; i++) {
        gNetMsg[i + 0xA] = a->act[i];
    }
    D_0071A004[0] = a->timer0;
    D_0071A006[0] = a->timer3;
    D_0071A008[0] = a->targetIndex;
}

/* Message 55, apply: gives a set's enemy the action, step and two numbers after them, the two timers and the target
   number of the message, so it does the same move as on the machine that runs it. Answers the enemy, or none.
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplyActionTimersMsg55(EnemySet *set, ActionMsg *msg) {
    ActorF2 *a = Enemy_FindActiveOfSet(set);
    u16 i;

    if (a == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        a->act[i] = msg->act[i];
    }
    a->timer0 = msg->unkC;
    a->timer3 = msg->unk12;
    a->targetIndex = msg->unkC43;
    return a;
}

/* Message 73, apply: sets the set's wait timer to the value of the message. The timer counts down once every 5
   seconds; when it runs out the set's enemy comes back.
   Runs online when the message arrives; the enemy on your screen changes to match.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ActorF2 *Enemy_ApplySetTimerMsg73(EnemySet *set, u8 *msg) {
    gEnemySetTimer[set->index] = *msg;
    return NULL;
}
