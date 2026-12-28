/* BOTH GAMES | include > crow_feather.h */
#ifndef CROW_FEATHER_H
#define CROW_FEATHER_H

#include "common.h"

/* One of the crow's feathers: the effect's own members, as Crow_SpawnFeathers sets them and Effect_UpdateFallingSpinner
   uses them. */
typedef struct {
    u8 unk0[4];
    u8 kind;            /* 0x04: FEATHERS_* */
    u8 left;            /* 0x05: how many are still to be made, itself counted */
    u8 unk6[5];
    u8 flyTime;         /* 0x0B: frames it flies sideways before it only falls */
    u8 unkC[0xC0 - 0xC];
    Vec3 speed;         /* 0xC0: units a frame */
    Vec3 drag;          /* 0xCC: what speed gains a frame (against the flight, so it slows) */
} CrowFeather;

#define EFFECT_CROW_FEATHER 0xC6

/* How the crow loses its feathers (Crow_SpawnFeathers). */
enum FeatherKind {
    FEATHERS_HIT = 0,       /* it was hit: two to four fly out ahead of it */
    FEATHERS_NONE_OR_ONE = 1,   /* none or one falls */
    FEATHERS_ONE_OR_TWO = 2     /* one or two fall */
};

#endif
