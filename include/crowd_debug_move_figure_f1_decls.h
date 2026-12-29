/* FILE 1 ONLY | include > crowd_debug_move_figure_f1_decls.h */
#ifndef CROWD_DEBUG_MOVE_FIGURE_F1_DECLS_H
#define CROWD_DEBUG_MOVE_FIGURE_F1_DECLS_H

#include "common.h"
#include "thing.h"

extern u32 D_00306508[];
extern f32 gCrowdFigurePositions[][3];
extern u32 D_00306500[];
extern s32 D_0023BF38;
extern char D_0070BBD0[];
extern char D_0070BBE0[];
extern s8 gCrowdFigureCount;
s32 is_session_submode_1_or_2(void);
void disabled_positioned_debug_text_sink(s32 x, s32 y, const char *fmt, ...);
#endif
