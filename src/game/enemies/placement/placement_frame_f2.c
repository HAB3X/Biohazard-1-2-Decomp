/* FILE 2 ONLY | game > enemies > placement > placement_frame_f2.c */
/* The room's enemies, File 2: emptying the pool, setting the room's enemies up, and noting which were beaten.

   Games: File 2 only.
   Versions: Japanese. */

/* Placement_SetUpRoomEnemies is from Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026
   itsbigcforme67 and the mh1-xbox contributors; LICENSES/borrowed-mh1.txt): src/main/fl/tarpad01.c. */

#include "common.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "game.h"
#include "vu0.h"
#include "collection_f2.h"
#include "actor_steps_f2.h"
#include "game_enemies_targeting_decls.h"
#include "game_enemies_placement_decls.h"
#include "game_enemies_placement_file_types.h"



extern s32 D_24AFA8; /* the list's last */
extern s32 gEnemyList; /* the list of things */
extern FramePoolEntry *D_388250[50]; /* the free ones */
extern FramePoolEntry gEnemyPool[50];


/* Empties the enemy pool: clears all 50 enemies, lists them all as free, and leaves none in use.

   How the games differ: File 1's copy is in placement_pool.c.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_EmptyPool(void) {
    u8 i;

    memset(gEnemyPool, 0, sizeof(gEnemyPool));
    D_24AFA8 = 0;
    D_24AFA4 = 50;
    gEnemyList = 0;
    for (i = 0; i < 50; i++) {
        D_388250[i] = &gEnemyPool[i];
    }
}

// src: MH1 0x00194DF0
/* Sets up the room's enemies once the room has loaded: creates them from the room's record, then makes the list of
   those in use.

   How the games differ: File 1 calls Placement_CreateRoomEnemies directly.

   Games: File 2 only.
   Versions: Japanese. */
void Placement_SetUpRoomEnemies(void) {
    Placement_CreateRoomEnemies();
    Enemy_ListActive();
}

/* Notes which groups of enemies have been beaten.

   Out: nothing; for each row of the room's record whose flag is set and whose enemy has no health left (or is marked
   dead), one bit is set in gWorldState.goneSetBits (the bit's number comes from the row).

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_MarkBeatenSets(void) {
    u16 i;
    u32 id;
    s32 count = gGame.enemySetCount;
    u32 word;
    EnemySet *row;

    for (i = 0; i < count; i++) {
        row = &gEnemySets[i];
        id = row->flag;
        word = gWorldState.setFlags[id >> 5];
        if (word & (1 << (id & 0x1F))) {
            if (row->hp <= 0 || (row->dead & 1)) {
                gWorldState.goneSetBits |= (1 << row->unk5B[3]) & 0xFF;
            }
        }
    }
}

/* Returns a number with only bit n set.

   Games: File 2 only.
   Versions: Japanese. */
u16 Enemy_GetBitMask(u16 n) {
    if (n == 0) {
        return 1;
    }
    return 1 << n;
}
