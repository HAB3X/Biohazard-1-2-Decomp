/* File 2's own functions (no File 1 twin) in GAME.BIN that compile from the C of File 1's tarpad01.c: two calls each.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/fl/tarpad01.c. */

#include "common.h"

void func_00613330(void);
void enqueue_render_work_bank_one_candidate(void);
void draw_four_sixteen_pixel_ui_border_rectangles_candidate(void);
void func_00626CB0(void);
void func_00696610(void);
void func_006B9390(void);
void func_006965E0(void);
void func_006C8F70(void);

// src: MH1 0x00194DF0
void func_00626B80(void) {
    func_00626CB0();
    enqueue_render_work_bank_one_candidate();
}

// src: MH1 0x00194DF0
void func_006965E0(void) {
    func_00696610();
    func_00613330();
}

// src: MH1 0x00194DF0
void func_006C8F70(void) {
    func_006B9390();
    draw_four_sixteen_pixel_ui_border_rectangles_candidate();
}
