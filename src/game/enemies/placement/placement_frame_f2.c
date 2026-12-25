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


/* Empties the enemy pool: clears all 50 enemies, lists them all as free, and leaves none in use. The game runs it as it
   clears everything for a new game, before the next scene's message, and when it frees a room's enemy models
   (Game_ClearAllSubsystems, Msg_ReleaseForNext, Room_ReleaseEnemyModels).
   Name: worked out from what it does.

   How the games differ: File 1's copy is in placement_pool.c.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_EmptyPool(void) {
    u8 i;

    memset(gEnemyPool, 0, sizeof(gEnemyPool));
    D_24AFA8 = 0; /* the list's last enemy: none */
    D_24AFA4 = 50; /* the count of free enemies: all 50 */
    gEnemyList = 0;
    for (i = 0; i < 50; i++) {
        D_388250[i] = &gEnemyPool[i];
    }
}

// src: MH1 0x00194DF0
/* Sets up the room's enemies once the room has loaded (Room_FinishLoading calls it): creates them from the room's
   record, then makes the list of those in use.
   Name: from Monster Hunter's decomp (mh1-xbox); the "// src: MH1" line above is the tag our naming check reads, with
   the address of Monster Hunter's copy.

   How the games differ: File 1 calls Placement_CreateRoomEnemies directly.

   Games: File 2 only.
   Versions: Japanese. */
void Placement_SetUpRoomEnemies(void) {
    Placement_CreateRoomEnemies();
    Enemy_ListActive();
}

/* Notes which groups of enemies have been beaten.

   Out: nothing; for each row of the room's record whose flag is set and whose enemy has no health left (or is marked
   dead), one yes/no mark is set in gWorldState.goneSetBits, a byte of 8 such marks kept with the story's state (the
   mark's number, 0 to 7, comes from the row: unk5B[3], its byte at 0x5E). What reads the marks is not known yet.
   Who calls it: not found in the decompiled code yet.
   Name: worked out from what it does.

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

/* Returns a number with only one yes/no mark set: mark n (1, 2, 4, 8 and so on: 1 doubled n times). Who calls it: not
   found in the decompiled code yet.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
u16 Enemy_GetBitMask(u16 n) {
    if (n == 0) {
        return 1;
    }
    return 1 << n;
}
