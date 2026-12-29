/* FILE 2 ONLY | include > results_f2_decls.h */
#ifndef RESULTS_F2_DECLS_H
#define RESULTS_F2_DECLS_H

#include "common.h"
#include "world_state.h"

extern s32 gCharacterCount;
void set_active_font_draw_order(s32 z);
char *func_001C1EC0(s32 chapter);
char *func_001C1EF0(s32 chapter);
s32 request_stream_or_prior_transition(s32 ch, s32 member, s32 c);
void register_unique_render_callback_up(void (*cb)(void));
extern u8 D_0038AE14[]; /* the page's flags and counts: File 1's D_00389694 on */

#endif
