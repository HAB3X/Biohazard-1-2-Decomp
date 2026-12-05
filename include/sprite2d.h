#ifndef SPRITE2D_H
#define SPRITE2D_H

#include "common.h"

/* Flat 2D shapes in 640x448 screen coordinates (sprite2d.c). */

typedef struct {
    s16 x0, y0;
    s16 x1, y1;
    u32 color;          /* 0x08: 0xAARRGGBB */
} Rect2D;               /* 0x0C */

typedef struct {
    s16 x, y, w, h;
    u32 color;          /* 0x08: 0xAARRGGBB */
    s16 u0, v0, u1, v1; /* 0x0C */
} Sprite2D;             /* 0x14 */

typedef struct {
    s16 x0, y0, x1, y1, x2, y2;
    u32 color;          /* 0x0C: 0xAARRGGBB */
    s16 u0, v0, u1, v1, u2, v2;
} Tri2D;                /* 0x1C */

#endif
