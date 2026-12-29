/* BOTH GAMES | include > game_rooms_objects_types.h */
#ifndef GAME_ROOMS_OBJECTS_TYPES_H
#define GAME_ROOMS_OBJECTS_TYPES_H

#include "common.h"

typedef struct {
    f32 v[8][2];
} FootprintOffsets;

typedef struct {
    u8 pad[0x1C0];
    Mat44 pose;
    u8 pad200[0x23C - 0x200];
    u32 flags;
    u8 pad240[2];
    u8 modelId;
} GridModel;

typedef struct {
    s32 x;
    s32 z;
} MapPoint;

typedef struct {
    s8 active;          /* 0x00 */
    s8 visible;         /* 0x01 */
    u8 pad2[0x38 - 2];
    f32 pos[3];         /* 0x38 */
} Occupant;

typedef struct {
    f32 x;
    f32 z;
} Point2;

/* A marked square of the room's grid. */
typedef struct {
    s8 on;
    s8 x;               /* its column */
    s8 y;               /* its row */
    s8 object;          /* the room object on it, -1 none */
} MarkedSquare;

/* The room's grid of squares (gRoomGrid). */
typedef struct {
    f32 pos[3];         /* 0x000: its corner */
    s16 width;          /* 0x00C: in squares */
    s16 depth;          /* 0x00E */
    u8 a[0x480];        /* 0x010 */
    u8 b[0x480];        /* 0x490 */
    MarkedSquare e[8];  /* 0x910 */
} RoomExtra;

typedef struct {
    f32 pos[3];         /* 0x000 */
    s32 unkC;           /* 0x00C */
    s32 unk10;          /* 0x010 */
    u8 a[0x480];        /* 0x014 */
    u8 b[0x480];        /* 0x494 */
    u32 flags[8];       /* 0x914: bit 0 on, bits 16-22 and 24-30 */
} RoomExtraDef;

typedef struct {
    Point2 p[4];
} UnitQuad;

typedef struct {
    f32 pos[3];
    s16 width;
    s16 height;
    u8 pad10[0x490 - 0x10];
    u32 taken[96][3];
} GridDef;

#endif
