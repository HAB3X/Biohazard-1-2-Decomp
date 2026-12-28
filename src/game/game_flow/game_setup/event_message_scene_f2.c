/* FILE 2 ONLY | game > game flow > game setup > event_message_scene_f2.c */
/* File 2's setting up of a message's (cutscene's) characters, and the online table of who has answered.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "gamecond.h"
#include "rwork.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "enemy.h"
#include "src/game/game_flow/game_setup/event_messages.h"
#include "room_change_decls.h"
#include "game_game_flow_decls.h"
#include "game_game_flow_game_setup_f2_decls.h"

extern s8 D_00755BA0[];
s32 Msg_FindDemoStreamIndex(s32 unused, char *key);


/* Marks that a player has answered ("acknowledged") a message, when an item is handed over. Online it marks it in File
   2's table of answers by message slot (D_00755BA0): the slot is found by a name of two numbers made from rec (the
   "AA_BB" text pattern), and the player's mark is set in it: value 1 (the first mark) for our own player, any other
   player the first free mark after it. Offline it only sets our "answered" byte in the game record (gGame.unk3D[1];
   the code writes its File 2 address, 0x4912DE), which Msg_TestLocalAck reads. Item_SendAck and Item_ApplyReceivedAck
   call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Msg_MarkPlayerAcknowledged(s32 player, u16 *rec) {
    char name[128];
    s32 slot;
    s32 bit;

    if (is_session_offline() == 1) {
        *(s8 *)0x4912DE = 1;
        return;
    }
    sprintf(name, D_00751F90, rec[1], rec[2]);
    slot = Msg_FindDemoStreamIndex(rec[0], name);
    if (slot >= 0) {
        if ((player & 0xFF) == gGamePlayerNo[0]) {
            D_00755BA0[slot] |= 1;
            return;
        }
        for (bit = 1; bit < (s32)gCharacterCount; bit++) {
            if (!(D_00755BA0[slot] & (1 << bit))) {
                D_00755BA0[slot] |= 1 << bit;
                return;
            }
        }
    }
}
