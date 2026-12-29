/* BOTH GAMES | include > motion_decls.h */
#ifndef MOTION_DECLS_H
#define MOTION_DECLS_H

#include "common.h"

/* One value of a bone over time: its keys in a loaded motion. */
typedef struct {
    u8 kind;            /* 0x00: 0x11-0x13, 0x21-0x23 (0x20: none) */
    u8 channel;         /* 0x01: which of the bone's values it moves (0-2 scale, 3-5 turn, 6-8 place) */
    u16 n;              /* 0x02: keys */
    u32 keys;           /* 0x04: offset from gFcvBaseAddress */
} MotionTrack;

extern u32 gFcvBaseAddress; /* the motions' base address */

#endif
