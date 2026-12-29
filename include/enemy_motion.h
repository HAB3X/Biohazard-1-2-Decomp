/* BOTH GAMES | include > enemy_motion.h */
#ifndef ENEMY_MOTION_H
#define ENEMY_MOTION_H

#include "common.h"

/* Short form of an enemy motion. All unmarked layers use the same frame.
   Some callers address the frame directly and step three shorts per motion. */
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 frame;
} ThingMotion6;

/* The 12-byte form: which of its animation sets to use and the two animation numbers its layers play. The functions
   that start a whole motion and those that start one layer read the two numbers the other way round. */
typedef struct {
    s8 set;
    u8 unk1[7];
    s16 frame1;         /* 0x8: layer 0 and layers 2 on in Enemy_StartMotion; layers 1 on in Enemy_StartMotionOnTrack */
    s16 frame0;         /* 0xA: layer 1 in Enemy_StartMotion; layer 0 in Enemy_StartMotionOnTrack */
} EnemyMotion;          /* 0xC */

/* Each enemy type uses one of the 6, 8 or 12 byte motion formats. */
extern void *gEnemyMotionTables[];

/* Motion tables whose individual entries are still unknown. */
#ifdef VERSION_F2
extern u32 D_0071D0A0[];
extern u32 D_00750970[];
#else
extern u32 D_006DB280[];
#endif

#endif
