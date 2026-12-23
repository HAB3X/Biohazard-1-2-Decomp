// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > player > player_pools.c */
/* GAME.BIN: the game's object pools. Most are an array of objects, a table of pointers to them and
   three counters (in use, free, and a third) that start empty. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "player_pools_decls.h"

/* Clears the table of the eight primary actors.
   Both games. */
void Char_ClearPlayerTable(void) {
    memset(gPlayers, 0, sizeof(gPlayers));
}

/* NOT USED BY FILE 2: its own is in game/player/player_26_f2.c. */
/* Clears a pool of ten records and lists each one in its free table.
   File 1 only. */
void NpcPool_Clear(void) {
    u8 i;
    Actor1170 *p;

    memset(gNpcPool, 0, sizeof(gNpcPool));
    D_0023BE00 = 0;
    D_0023BDFC = 10;
    gNpcList = 0;
    for (i = 0; i < 10; i++) {
        p = &gNpcPool[i];
        D_00386BA0[i] = p;
        p->id = i;
    }
    memset(&D_0023BDF8, 0, 4);
}

/* Clears the 64 persistent descriptors of the auxiliary actors.
   Both games. */
void Npc_ClearPersistentTable(void) {
    memset(gNpcRecords, 0, sizeof(gNpcRecords));
}

/* Clears one entry of a table, or the whole table when the index is 0xFF.
   Both games. */
void func_00651E10(u8 i) {
    if (i == 0xFF) {
        memset(D_003614C0, 0, sizeof(D_003614C0));
    } else {
        memset(&D_003614C0[i], 0, sizeof(D_003614C0[i]));
    }
}

/* Clears the registry of the room's entities and its pending message buffers.
   Both games. */
void Room_ClearActorRegistry(void) {
    memset(D_0070F8B0, 0, sizeof(D_0070F8B0));
}
