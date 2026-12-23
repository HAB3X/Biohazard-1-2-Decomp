/* BOTH GAMES | include > game_player_hurt_types.h */
#ifndef GAME_PLAYER_HURT_TYPES_H
#define GAME_PLAYER_HURT_TYPES_H

#include "common.h"

typedef struct {
    u8 pad00[0x12];
    s16 alignFrames;     /* 0x12: frames left of an alignment */
    u8 pad14[0x11C - 0x14];
    s32 knockLatch;      /* 0x11C */
    u8 pad120[0x12C - 0x120];
    f32 knockDir[3];     /* 0x12C: direction of the knock */
    s32 knockDamage;     /* 0x138: health taken by the knock */
    u8 pad13C;
    u8 knockNextState;   /* 0x13D: state to enter afterwards */
    u8 knockKind;        /* 0x13E */
    u8 pad13F;
    u8 knockPower;       /* 0x140 */
    u8 pad141[0x148 - 0x141];
    u8 contact[4];       /* 0x148: kind and slot of the actor in contact, then two more ids */
    u8 facingFlags;      /* 0x14C: 0x80 set when facing away */
    u8 pad14D[0x1E8 - 0x14D];
    f32 motionLength;    /* 0x1E8: frames of the current motion */
    u8 pad1EC[0x1F1 - 0x1EC];
    s8 motionEvents;     /* 0x1F1: event bits of the motion (0x10 at the grab frame) */
} CharView;

#endif
