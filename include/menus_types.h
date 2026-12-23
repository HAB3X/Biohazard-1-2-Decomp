/* BOTH GAMES | include > menus_types.h */
#ifndef MENUS_TYPES_H
#define MENUS_TYPES_H

#include "common.h"

typedef struct {
    s16 r[4];           /* x0, y0, x1, y1 */
    u32 c[1];
} Box2D;

typedef struct {
    s16 r[4];           /* x0, y0, x1, y1 */
    u32 c[4];
} Box4;

#endif
