/* BOTH GAMES | include > aq02_decls.h */
#ifndef AQ02_DECLS_H
#define AQ02_DECLS_H

#include "common.h"

typedef struct AQU {
s32 x00;
s16 pl;
s16 x06;
s32 x08;
s32 x0C;
s8 x10;
u8 x11;
u8 x12;
s32 x14;
s32 x18;
s32 x1C;
s8 x20;
u8 x21;
u8 x22;
s32 x24;
} AQU;
extern AQU aqwork[10];

#endif
