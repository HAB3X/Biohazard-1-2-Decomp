/* MAIN.BIN, File 2: the boot sequence's step. File 1's func_001BAE80 (boottask.c) has other states; File 2 first asks
 * func_001B0720 for the first screen and has a second kind of ending, state 11. File 2's forward_frontend_transition...
 * reaches this through the one-instruction jump func_001BC6C0 (stubs.c). */
#include "task.h"

void Tsk_Execute(void (*fn)(Task *), s16 slot);
void register_unique_render_callback_up_to_eight(void (*fn)(void));
void unregister_first_render_callback_and_compact(void (*fn)(void));
void initialize_transition_frontend_services_then_secondary_subsystem_candidate(void);
void draw_gated_ui_overlay_blocks_candidate(void);
void cancel_profile_fade_and_clear_fullscreen_fade_candidate(void);
void initialize_slot_four_with_external57f1f0_then_request_primary_one_candidate(void);
void remove_resident_callback_slot_then_cleanup_and_clear_candidate(s16 slot);
void func_001B8D00(Task *t);
void func_001BBF70(void);
void func_001BBFB0(void);
void func_001C1F70(void);
void func_001B9240(void);
void func_001BA7A0(s16 id);
void func_001BC1A0(Task *t);
void func_001BC1B0();
s32 func_001B0720(Task *t);
s32 func_001B0CE0(Task *t);
s32 func_001BB210(Task *t);
s32 func_001C2E20(Task *t);
s32 func_001DBDC0(Task *t);
void func_001C2A50(s32 a, s32 b);
extern s32 D_0024ADC0;
extern s16 D_00313884[];
extern s32 D_003064D0[];

#ifdef NON_MATCHING   /* 1 word: the delay slot of the pad test in state 11 stays empty here, the original fills it with the lui of Tsk_Execute's first argument */
void func_001BC2A0(Task *t) {
    s8 r;

    switch (t->sub) {
    case 0:
        r = (s8)func_001B0720(t);
        if (r != -1) {
            if (r == -2) {
                t->sub = 0xB;
                t->count = 0;
                register_unique_render_callback_up_to_eight(func_001C1F70);
            } else {
                Tsk_Execute(func_001B8D00, 0xE);
                t->sub++;
                initialize_transition_frontend_services_then_secondary_subsystem_candidate();
                func_001BBF70();
                register_unique_render_callback_up_to_eight(func_001BBFB0);
                register_unique_render_callback_up_to_eight(draw_gated_ui_overlay_blocks_candidate);
            }
        }
        break;
    case 1:
        if (func_001BB210(t) == 0) {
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
            func_001BC1B0();
            return;
        }
        unregister_first_render_callback_and_compact(func_001BBFB0);
        unregister_first_render_callback_and_compact(draw_gated_ui_overlay_blocks_candidate);
        func_001B9240();
        cancel_profile_fade_and_clear_fullscreen_fade_candidate();
        initialize_slot_four_with_external57f1f0_then_request_primary_one_candidate();
        remove_resident_callback_slot_then_cleanup_and_clear_candidate(0);
        break;
    case 11:
        if (t->count == 0) {
            if (func_001B0CE0(t) != 0) {
                t->count = 1;
            }
        } else if (D_003064D0[0] & 0x20) {
            Tsk_Execute(func_001B8D00, 0xE);
            t->sub = 1;
            t->count = 0;
            func_001BBF70();
            initialize_transition_frontend_services_then_secondary_subsystem_candidate();
            unregister_first_render_callback_and_compact(func_001C1F70);
            register_unique_render_callback_up_to_eight(func_001BBFB0);
            register_unique_render_callback_up_to_eight(draw_gated_ui_overlay_blocks_candidate);
        } else if (func_001B0CE0(t) == 0) {
            t->count = 0;
        }
        break;
    }
    if (t->sub >= 7 && t->sub < 10) {
        func_001BC1B0();
    }
}
#endif
