/* BOTH GAMES | include > effect_table.h */
#ifndef EFFECT_TABLE_H
#define EFFECT_TABLE_H

#include "common.h"
#include "effect.h"

/* The effects' data as it lies in memory: the table of effects a room or message can start, and the definitions, parts
   and channels their motions are read from. Offsets inside the data count from the first definition. */

/* An effect that can be started by number. The table ends with a number below 0. */
typedef struct {
    s16 id;             /* 0x00 */
    u8 turnedParts;     /* 0x02: a bit for each part: on, it turns with the effect; off, it faces the camera */
    u8 delay;           /* 0x03: frames between two starts (EFFECT_TABLE_REPEAT), or how far its parts are moved
                                 toward the camera (EFFECT_TABLE_TO_CAMERA) */
    u16 flags;          /* 0x04: EFFECT_TABLE_ switches */
} EffectTableRow;

/* One effect: its parts and how long it lasts. */
typedef struct {
    s32 parts;          /* 0x00: offset of its EffectPartTrack list */
    u8 unk4[4];
    s32 slideTracks;    /* 0x08: offset of the tracks that slide its pictures (Effect_SampleTextureOffsets) */
    u16 nparts;         /* 0x0C */
    u8 unkE[4];
    s16 duration;       /* 0x12: in sixtieths of a second */
} EffectDefinition;     /* 0x14 */

/* One part of an effect, and the track that moves it. */
typedef struct {
    s32 channels;       /* 0x00: offset of its TrackChannel list */
    u8 model;           /* 0x04 */
    u8 row;             /* 0x05 */
    u8 track;           /* 0x06: the track it follows, from 1; 0 for none */
    u8 channelCount;    /* 0x07 */
} EffectPartTrack;      /* 0x08 */

/* What a channel of a track drives (TrackChannel.kind). */
enum EffectChannelKind {
    EFFECT_CHANNEL_SIZE_X = 0,
    EFFECT_CHANNEL_SIZE_Y = 1,
    EFFECT_CHANNEL_SIZE_Z = 2,
    EFFECT_CHANNEL_ANGLE_X = 3,
    EFFECT_CHANNEL_ANGLE_Y = 4,
    EFFECT_CHANNEL_ANGLE_Z = 5,
    EFFECT_CHANNEL_PLACE_X = 6,
    EFFECT_CHANNEL_PLACE_Y = 7,
    EFFECT_CHANNEL_PLACE_Z = 8,
    EFFECT_CHANNEL_FADE = 11        /* how see-through a part is: 0 solid, 16 not seen */
};

/* The models and definitions of a set of effects. */
typedef struct {
    u8 unk0[0x18];
    void *models;                   /* 0x18 */
    EffectDefinition *definitions;  /* 0x1C */
} EffectBank;

/* A part of a running effect, as far as its starter fills it in. */
typedef struct {
    u8 unk0;
    u8 row;             /* 0x01 */
    s16 model;          /* 0x02 */
    u32 flags;          /* 0x04 */
    Obj250L *owner;     /* 0x08 */
} EffectRunningPart;

/* The effect's partIds and parts as one table. */
typedef struct {
    s16 tracks[16];     /* the track each part follows, -1 for a part that could not be made */
    void *parts[16];
} EffectPartSlots;

/* How an effect is turned about each axis (65536 is a full turn). */
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} EffectTurn;

/* Where the effects are in the work memory. */
enum {
    WORK_EFFECTS = 0x301000,                /* their EffectBank */
    WORK_EFFECT_MODEL_COUNTS = 0x301300     /* how many looks each effect may pick from */
};

extern s32 gOptionsWorkMemory[];
extern u8 gEffectData[];     /* the room's effects: an EffectBank */

#endif
