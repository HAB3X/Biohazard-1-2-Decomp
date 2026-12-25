/* FILE 1 ONLY | online > game session > keeping players in step > enemy_message_send_f1.c */
/* Enemies online: sending a message about one.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "enemy.h"
#include "giant_spider_f1_decls.h"
#include "game_player_decls.h"
#include "enemy_message_send_f1_decls.h"

/* Enemy_PublishNetMessage: tells the other players' consoles what an enemy has just done.

   In an online game each enemy is run by one console, and the others copy what it reports. This sends the report
   waiting in gNetMsg, but only if this console runs the enemy: when the enemy's unkB9A mark is set (not named yet), the
   enemy itself must be ours; otherwise this console must be the first owner of the room it is in. In: o, the enemy. How
   it is sent: a report of kind 50 (0x32) goes by sending mode 4; others by mode 3 for five kinds of enemy (19, 20, 29,
   43 and 52: 0x13, 0x14, 0x1D, 0x2B, 0x34, not all named yet) and mode 2 for the rest. What the modes differ in is not
   known yet. Runs after an enemy's own code has written a report, each time an enemy changes (Enemy_SendChangedMessage)
   or moves to another room (EnemySet_MoveThroughLinkAndTell).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy_PublishNetMessage(DrawObjFull *o) {
    s32 mode;

    switch (o->kind) {
    case 0x13:
    case 0x14:
    case 0x1D:
    case 0x2B:
    case 0x34:
        mode = 3;
        break;
    default:
        mode = 2;
        break;
    }
    if (o->unkB9A != 0) {
        if (Room_ActorIsOurs(2, o->character) == 0) {
            return;
        }
    } else if (gGame.playerNo != get_first_room_owner(o->room)) {
        return;
    }
    if (gNetMsg[0][0] == 0x32) {
        Session_SendMessage(8, &gNetMsg[0], 0, 4);
        return;
    }
    Session_SendMessage(8, &gNetMsg[0], 0, mode);
}
