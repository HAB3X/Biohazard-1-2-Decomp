/* BOTH GAMES | include > attack_shapes.h */
#ifndef ATTACK_SHAPES_H
#define ATTACK_SHAPES_H

#include "common.h"

/* The shapes attacks hit with, as the lists in hit_shape_bank_tables_f1.c and hit_shape_bank_tables_f2.c hold them. */

/* A ball that hits (kind 2): where its middle is, measured from a bone or from the body. */
typedef struct {
    f32 from[3];
    u16 radius;
    u16 bone;
} HitBallDef;

/* A line (kind 3) or a cone (kind 4) that hits: where it starts and which way it goes, measured from a bone or from the
   body. */
typedef struct {
    f32 from[3];
    f32 dir[3];
    u16 width;  /* a line: how far from it still counts; a cone: its radius at its end */
    u16 length;
    u16 bone;
} HitLineDef;

#define HIT_FROM_BODY 0xFFFF    /* (bone) measured from the body */

typedef struct {
    s32 kind;   /* 1 none, 2 a ball, 3 a line, 4 a cone (Attacks_UpdateInProgress) */
    void *data;
} AttackShape;

#endif
