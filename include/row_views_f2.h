/* FILE 2 ONLY | include > row_views_f2.h */
#ifndef ROW_VIEWS_F2_H
#define ROW_VIEWS_F2_H

/* One value of a row of a table that File 2's code reads by its own address: an enemy set (0x60 bytes), a player
   (0x1100 bytes), a room camera (0x198 bytes). And small parts of other data that several files read. */

#include "common.h"

typedef struct {
    u8 v;
    u8 unk1[0x5F];
} EnemyRowByte;

typedef struct {
    s16 v;
    u8 unk2[0x5E];
} EnemyRowShort;

/* Four angles, as they are copied together. */
typedef struct {
    s16 v[4];
} ShortVec4;

/* A bone, as far as its place. */
typedef struct {
    u8 unk0[0x30];
    Vec3 pos;           /* 0x30 */
} BonePlace;

/* A weapon, as far as its flags. */
typedef struct {
    u32 flags;          /* 0x00 */
    u8 unk4[0x40];
} WeaponFlags;

#endif
