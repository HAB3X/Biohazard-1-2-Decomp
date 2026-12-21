/* FILE 2 ONLY | game > enemies > placement > placement_frame_f2.c */
/* File 2: emptying the enemy pool, running an enemy that a cutscene plays with, running the room's enemies each
   frame and marking
   the enemy sets whose enemies were beaten. */

/* func_006965E0 is from Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the
   mh1-xbox contributors; LICENSES/borrowed-mh1.txt): src/main/fl/tarpad01.c. */

#include "common.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "game.h"
#include "vu0.h"

/* A thing as the pool sees it: 0xDB0 bytes (0xD90 in File 1). */
typedef struct {
    u8 unk0[0xDB0];
} PoolEntry;

#define D_00491192 (*(u8 *)0x491192)

extern s16 D_24AFA4; /* how many things are free */
extern s32 D_24AFA8; /* the list's last */
extern s32 gEnemyList; /* the list of things */
extern PoolEntry *D_388250[50]; /* the free ones */
extern PoolEntry gEnemyPool[50];
extern EnemySet gEnemySets[];

void Enemy_ListActive(void);
void func_00696610(void);
void *memset(void *p, s32 c, u32 n);

/* Empties the enemy pool: clears the 50 enemies, lists them all as free and leaves none in use.
   File 2 only. */
void func_00687E90(void) {
    u8 i;

    memset(gEnemyPool, 0, sizeof(gEnemyPool));
    D_24AFA8 = 0;
    D_24AFA4 = 50;
    gEnemyList = 0;
    for (i = 0; i < 50; i++) {
        D_388250[i] = &gEnemyPool[i];
    }
}

/* Runs func_00696610, then lists the active enemies again. */
// src: MH1 0x00194DF0
/* Runs the room's enemies for one frame: updates them, then lists the active ones.
   File 2 only. */
void func_006965E0(void) {
    func_00696610();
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
