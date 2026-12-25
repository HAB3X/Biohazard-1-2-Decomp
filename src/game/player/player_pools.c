// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > player > player_pools.c */
/* Five clean-ups the game runs when a new game is set up (game_setup.c): they empty the tables of
   the player characters, the non-player characters (NPCs) and the room's register of who is in it, so a new game
   starts with nobody left over from the last one. A pool is a fixed set of records the game hands out and takes back.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "player_pools_decls.h"

/* Empties the table of the eight player characters (gPlayers) when a game starts.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_ClearPlayerTable(void) {
    memset(gPlayers, 0, sizeof(gPlayers));
}

/* NOT USED BY FILE 2: its own is in game/player/player_26_f2.c. */
/* Empties the pool of ten NPC records (gNpcPool) and puts every record on the free list, so the room can hand them out
   again. Runs when a game starts, when the NPCs' models are let go (Npcs_ReleaseModels) and from message_data.c.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void NpcPool_Clear(void) {
    u8 i;
    Actor1170 *p;

    memset(gNpcPool, 0, sizeof(gNpcPool));
    D_0023BE00 = 0; /* the in-use list is empty */
    D_0023BDFC = 10; /* all ten records are free */
    gNpcList = 0;
    for (i = 0; i < 10; i++) { /* each record goes on the free list with its number */
        p = &gNpcPool[i];
        D_00386BA0[i] = p;
        p->id = i;
    }
    memset(&D_0023BDF8, 0, 4); /* the third counter (what it counts is not known yet) back to 0 */
}

/* Empties the 64 NPC records that last for the whole game (gNpcRecords) when a game starts.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Npc_ClearPersistentTable(void) {
    memset(gNpcRecords, 0, sizeof(gNpcRecords));
}

/* Clears one of ten numbers the game keeps for its whole length (the list D_003614C0; what they hold is not known
   yet), or all ten when i is 0xFF. Runs when a new game clears its parts (Game_ClearAllSubsystems), which clears all
   ten.

   Games: Both games.
   Versions: Japanese. */
void func_00651E10(u8 i) {
    if (i == 0xFF) {
        memset(D_003614C0, 0, sizeof(D_003614C0));
    } else {
        memset(&D_003614C0[i], 0, sizeof(D_003614C0[i]));
    }
}

/* Empties the room marks (D_0070F8B0, 0x848 bytes: the mark of each person or monster in the room, read in
   player_4.c) when a new game is set up (func_005BA2B0, game_setup.c).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Room_ClearActorRegistry(void) {
    memset(D_0070F8B0, 0, sizeof(D_0070F8B0));
}
