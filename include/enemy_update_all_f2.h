/* FILE 2 ONLY | include > enemy_update_all_f2.h */
#ifndef ENEMY_UPDATE_ALL_F2_H
#define ENEMY_UPDATE_ALL_F2_H

#include "common.h"

/* An enemy, as far as what runs it. */
typedef struct RunningEnemy {
    s8 active;
    u8 unk1[0x14 - 1];
    void (*update)(struct RunningEnemy *);
    u8 unk18[4];
    struct RunningEnemy *next;
    u8 unk20[0xBB0 - 0x20];
    u8 set;
    u8 unkBB1[0xCA7 - 0xBB1];
    u8 turned;
    u8 unkCA8[8];
    s32 flags;
    u8 unkCB4;
    u8 unkCB5[0xDB0 - 0xCB5];
} RunningEnemy;

/* A set of enemies, as far as its state. */
typedef struct {
    u8 unk0[0x44];
    u8 state;           /* 0x44 */
    u8 marks;           /* 0x45 */
    u8 unk46[0x1A];
} EnemySetMarks;

extern u8 D_3137AC[];
extern u8 gFrameStep;
extern s8 D_0023BF84[4];
extern RunningEnemy gEnemyPool[];
extern u8 D_4912D2[];
extern u8 D_0024AF38;
extern s8 D_00249640;
extern u8 gEnemySetTimer[];
extern EnemySetMarks gEnemySets[];
extern RunningEnemy *D_0024AFAC;

void EnemySet_SendEvent49();
void Char_UpdateMatrix();
void Character_TurnSphereCentre();
void Enemy_MarkBeatenSets();

void Enemy_UpdateAll(void);

#endif
