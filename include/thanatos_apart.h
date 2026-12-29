/* BOTH GAMES | include > thanatos_apart.h */
#ifndef THANATOS_APART_H
#define THANATOS_APART_H

#include "thanatos.h"

/* Thanatos's floor-band jump goal, heading, apart timer and target node. */
typedef struct {
    u8 pad0[ENM(0xD14)];
    Vec3 jumpGoal;      /* 0xD14 */
    u8 padD20[0xD4C - 0xD20];
    s16 jumpHeading;    /* 0xD4C: the way he faces as he jumps (func_006C0840 turns him to it) */
    s16 padD4E;
    s16 timer;          /* 0xD50 */
    u8 padD52[0xD6C - 0xD52];
    s8 jumpNode;        /* 0xD6C */
} ThanatosApartJumpView;

extern s16 D_00707C3C[];
extern s16 D_0023B308[2];
s32 Enemy_IsRunByThisMachine(Thing *t);
s8 Nav_NearestNodeInGroup(f32 *pos, s8 group);
void Nav_GetNodePos(f32 *out, s32 node);

#endif
