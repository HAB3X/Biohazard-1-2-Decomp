/* FILE 1 ONLY | online > game session > keeping players in step > enemy_message_send_f1.c */
/* Enemies online: sending a message about one. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "enemy.h"
#include "giant_spider_f1_decls.h"
#include "game_player_decls.h"
#include "enemy_message_send_f1_decls.h"

/* Sends the message at gNetMsg to the other players, when the enemy is ours to run: with its owner-check flag set
   (unknown, see unknowns.tsv) we must own the enemy itself, else the room it is in; a message of kind 0x32 goes in
   mode 4, the others in mode 3 for five enemy types and 2 for the rest.
   File 1 only. */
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
