/* FILE 2 ONLY | game > enemies > placement > placement_frame_f2.c */
/* File 2: emptying the enemy pool, running an enemy that a cutscene plays with, running the room's enemies each
   frame and marking
   the enemy sets whose enemies were beaten. */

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


#define D_00491192 (*(u8 *)0x491192)

extern s32 D_24AFA8; /* the list's last */
extern s32 gEnemyList; /* the list of things */
extern FramePoolEntry *D_388250[50]; /* the free ones */
extern FramePoolEntry gEnemyPool[50];


/* Empties the enemy pool: clears the 50 enemies, lists them all as free and leaves none in use.
   File 2 only. */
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

/* Runs Placement_CreateRoomEnemies, then lists the active enemies again. */
// src: MH1 0x00194DF0
/* Sets up the room's enemies once the room has loaded: Room_FinishLoading calls it where File 1 calls
   Placement_CreateRoomEnemies. Runs Placement_CreateRoomEnemies, then lists the active enemies.
   File 2 only. */
void Placement_SetUpRoomEnemies(void) {
    Placement_CreateRoomEnemies();
    Enemy_ListActive();
}

/* Marks each enemy set whose scene flag is up and whose enemy has no health left or is down as beaten, in a table
   of bits.
   File 2 only. */
void Enemy_MarkBeatenSets(void) {
    u16 i;
    u32 id;
    s32 count = gGame.enemySetCount;
    u32 word;
    EnemySet *row;

    for (i = 0; i < count; i++) {
        row = &gEnemySets[i];
        id = row->flag;
        word = ((u32 *)&D_0048AC10)[(id >> 5) + 0x42D];
        if (word & (1 << (id & 0x1F))) {
            if (row->hp <= 0 || (row->dead & 1)) {
                D_00491192 |= (1 << row->unk5B[3]) & 0xFF;
            }
        }
    }
}

/* Returns the mask with bit n set.
   File 2 only. */
u16 Enemy_GetBitMask(u16 n) {
    if (n == 0) {
        return 1;
    }
    return 1 << n;
}
