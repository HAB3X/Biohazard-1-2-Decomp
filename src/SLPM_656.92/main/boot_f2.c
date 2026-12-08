/* MAIN.BIN, File 2: the boot sequence's step. File 1's run_boot_sequence (boottask.c) has other states; File 2 first asks
 * check_first_pad_ready for the first screen and has a second kind of ending, state 11. File 2's forward_frontend_transition...
 * reaches this through the one-instruction jump func_001BC6C0 (stubs.c). */
#include "task.h"

void Tsk_Execute(void (*fn)(Task *), s16 slot);
void register_unique_render_callback_up(void (*fn)(void));
void unregister_render_callback(void (*fn)(void));
void init_transition_frontend(void);
void draw_gated_ui_overlay_blocks(void);
void cancel_profile_fade_clear_fullscreen(void);
void init_slot4_and_request_primary(void);
void remove_resident_callback_slot(s16 slot);
void run_vibration_task(Task *t);
void clear_four_option_pairs(void);
void func_001BBFB0(void);
void draw_text_list_fixed_lines(void);
void start_session_options(void);
void func_001BA7A0(s16 id);
void func_001BC1A0(Task *t);
void build_snapshot_buffers_once();
s32 check_first_pad_ready(Task *t);
s32 pad0_is_dualshock2(void);
s32 run_hdd_check_screen(Task *t);
s32 func_001C2E20(Task *t);
s32 func_001DBDC0(Task *t);
void func_001C2A50(s32 a, s32 b);
extern s32 D_0024ADC0;
extern s16 D_00313884[];
extern s32 D_003064D0[];

/* Steps the boot sequence through its screens and fades. */
/* match: pad0_is_dualshock2 takes no argument (a0 holds the next call's lui when it runs). */
void boot_sequence_step(Task *t) {
    s8 r;

    switch (t->sub) {
    case 0:
        r = (s8)check_first_pad_ready(t);
        if (r != -1) {
            if (r == -2) {
                t->sub = 0xB;
                t->count = 0;
                register_unique_render_callback_up(draw_text_list_fixed_lines);
            } else {
                Tsk_Execute(run_vibration_task, 0xE);
                t->sub++;
                init_transition_frontend();
                clear_four_option_pairs();
                register_unique_render_callback_up(func_001BBFB0);
                register_unique_render_callback_up(draw_gated_ui_overlay_blocks);
            }
        }
        break;
    case 1:
        if (run_hdd_check_screen(t) == 0) {
            t->sub++;
            t->count = 0x14;
            func_001BA7A0(8);
            D_00313884[0] = 4;
        }
        break;
    case 2:
        if (t->count != 0) {
            t->count--;
        } else {
            func_001C2A50(0, 0);
            t->sub = 3;
        }
        break;
    case 3:
        if (func_001C2E20(t) == 0) {
            t->count = 0x14;
            func_001BA7A0(7);
            t->sub++;
        }
        break;
    case 4:
        if (t->count != 0) {
            t->count--;
        } else {
            t->sub++;
        }
        break;
    case 5:
        func_001BC1A0(t);
        D_0024ADC0 = 0;
        t->sub++;
        D_00313884[0] = 3;
        func_001BA7A0(8);
        break;
    case 6:
        if (func_001DBDC0(t) == 0) {
            t->sub++;
        }
        func_001BA7A0(8);
        t->count = 0x80;
        break;
    case 7:
        if (--t->count != 0) {
            if (t->count == 20) {
                func_001BA7A0(7);
            }
        } else {
            t->sub++;
            t->count = 0x80;
            func_001BA7A0(8);
            D_00313884[0] = 1;
        }
        break;
    case 8:
        if (--t->count != 0) {
            if (t->count == 20) {
                func_001BA7A0(7);
            }
        } else {
            t->sub++;
            t->count = 0x80;
            func_001BA7A0(8);
            D_00313884[0] = 2;
        }
        break;
    case 9:
        if (--t->count != 0) {
            if (t->count == 20) {
                func_001BA7A0(7);
            }
        } else {
            t->sub++;
            D_00313884[0] = 0;
        }
        break;
    case 10:
        if (D_0024ADC0 == 0) {
            build_snapshot_buffers_once();
            return;
        }
        unregister_render_callback(func_001BBFB0);
        unregister_render_callback(draw_gated_ui_overlay_blocks);
        start_session_options();
        cancel_profile_fade_clear_fullscreen();
        init_slot4_and_request_primary();
        remove_resident_callback_slot(0);
        break;
    case 11:
        if (t->count == 0) {
            if (pad0_is_dualshock2() != 0) {
                t->count = 1;
            }
        } else if (D_003064D0[0] & 0x20) {
            Tsk_Execute(run_vibration_task, 0xE);
            t->sub = 1;
            t->count = 0;
            clear_four_option_pairs();
            init_transition_frontend();
            unregister_render_callback(draw_text_list_fixed_lines);
            register_unique_render_callback_up(func_001BBFB0);
            register_unique_render_callback_up(draw_gated_ui_overlay_blocks);
        } else if (pad0_is_dualshock2() == 0) {
            t->count = 0;
        }
        break;
    }
    if (t->sub >= 7 && t->sub < 10) {
        build_snapshot_buffers_once();
    }
}
