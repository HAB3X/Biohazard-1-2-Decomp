/* BOTH GAMES | include > game_enemies_alpha_hunter_file_types.h */
#ifndef GAME_ENEMIES_ALPHA_HUNTER_FILE_TYPES_H
#define GAME_ENEMIES_ALPHA_HUNTER_FILE_TYPES_H

#include "common.h"
#include "thing.h"

/* Where an alpha hunter reads its posture quaternion from (gHunterPoseSources). */
typedef struct {
    Vec4f *pose0;
    Vec4f *pose;
} HunterPoseSource;

/* The hunter's work block: how its body aims at its target. */
typedef struct {
    u8 unk0[0x40];
    u8 active;           /* 0x40: 1 while it aims */
    u8 unk41[0x44 - 0x41];
    s16 framesLeft;          /* 0x44: frames until the wanted turns are reached */
    s16 stepAngles[3];       /* 0x46: how far each of the three turns goes a frame */
    s16 aimAngles[6];       /* 0x4C: [0] to [2] the turns reached, [3] to [5] the turns wanted */
} WorkC;

/* The speeds of a walk. */
typedef struct {
    f32 speed;
    f32 unk4;
    f32 unk8;
} AlphaSpeedRow;

#endif
