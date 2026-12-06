/* The first task: started by the frame loop, it loads SUBMAIN.BIN and starts the game. */
#ifdef VERSION_F2   /* File 2's names for these */
#define func_001BAE80 func_001BC6C0
#define func_001D5320 func_001D9040
#endif
#include "task.h"

void func_001BACB0(Task *t);
void forward_frontend_transition_task_to_substate_runner_candidate(Task *t);

void func_001A8990(u32 ovl);
void set_resident_callback_slot_cleanup_function_candidate(s16 slot, void (*onKill)(void));
void Tsk_Execute(void (*fn)(Task *), s16 slot);
void func_001BB200(void);
void initialize_card_work_context_and_create_slot_handles_until_backend_ready_candidate(void);
void func_001B8D00(Task *t);
void select_font_six_then_reset_text_render_workspace_and_register_draw_callback(void);
void Execute__8CItemCtlFv(void);
extern s8 D_0023BB90;
s32 func_001D99C0(void);
void func_001A8B40(void);
void PatchLoadinDNAS_Init(void);
void func_001BB190(void);
void func_001D5320(void);
extern s32 D_0023BBB0;      /* the update check's answer */
s32 func_001AFB10(void);
s32 func_001BB210(Task *t);
void func_001C0940(s32 a, s32 b);
s32 func_001C0C20(void);
void func_001BA7A0(s16 id);
s32 usbkbdm_init(void);
void flSetRenderState(s32 cmd, u32 arg);
void draw_transition_panel_from_status_texture_handle_candidate(s32 logo);
void draw_gated_ui_overlay_blocks_candidate(void);
void func_001B9240(void);
void cancel_profile_fade_and_clear_fullscreen_fade_candidate(void);
void initialize_slot_four_with_external57f1f0_then_request_primary_one_candidate(void);
void remove_resident_callback_slot_then_cleanup_and_clear_candidate(s16 slot);

void dispatch_two_stage_frontend_transition_task_candidate(Task *t) {
    switch (t->step) {
    case 0:
        func_001BACB0(t);
        break;
    case 1:
        forward_frontend_transition_task_to_substate_runner_candidate(t);
        break;
    }
}

#ifdef VERSION_F2
void func_001BC740();
void func_001BEF00(void);
void flSetRenderState(s32 cmd, u32 arg);

void func_001BACB0(Task *t) {
    t->step++;
    t->sub = 0;
    func_001A8990(0);
    set_resident_callback_slot_cleanup_function_candidate(0, func_001BC740);
    func_001BEF00();
    D_0023BB90 = 1;
    select_font_six_then_reset_text_render_workspace_and_register_draw_callback();
    Execute__8CItemCtlFv();
    flSetRenderState(0x14, 0xFF000000);
}
#else
void func_001BACB0(Task *t) {
    t->step++;
    t->sub = 0;
    func_001A8990(0);
    set_resident_callback_slot_cleanup_function_candidate(0, func_001BB200);
    initialize_card_work_context_and_create_slot_handles_until_backend_ready_candidate();
    Tsk_Execute(func_001B8D00, 14);
    D_0023BB90 = 1;
    select_font_six_then_reset_text_render_workspace_and_register_draw_callback();
    Execute__8CItemCtlFv();
}
#endif

void func_001BAE50(void) {
    if (D_0023BBB0 == 0) {
        D_0023BBB0 = func_001D99C0();
    }
}

void begin_transition_completion_service_pair_candidate(void) {
    func_001A8B40();
    PatchLoadinDNAS_Init();
}

void initialize_transition_frontend_services_then_secondary_subsystem_candidate(void) {
    func_001BB190();
    func_001D5320();
}

/* The boot sequence: controllers, memory card, hard disk, then the logos, then the title (DEMO.BIN). */
void func_001BAE80(Task *t) {
    switch (t->sub) {
    case 0:
        if ((s8)func_001AFB10() != -1) {
            t->sub++;
        }
        break;
    case 1:
        if (func_001BB210(t) == 0) {
            t->sub++;
        }
        break;
    case 2:
        func_001C0940(0, 0);
        t->sub = 4;
        break;
    case 3:
        t->sub++;
        break;
    case 4:
        if (func_001C0C20() == 0) {
            t->count = 0x80;
            func_001BA7A0(8);
            t->sub++;
        }
        break;
    case 5:
        initialize_transition_frontend_services_then_secondary_subsystem_candidate();
        begin_transition_completion_service_pair_candidate();
        D_0023BBB0 = 0;
        t->sub++;
        func_001BA7A0(8);
        break;
    case 6:
        if (usbkbdm_init() == 0) {
            t->sub++;
        }
        break;
    case 7:
        if (--t->count != 0) {
            if (t->count == 20) {
                func_001BA7A0(7);
            }
            flSetRenderState(0x14, 0xFF000000);
            draw_transition_panel_from_status_texture_handle_candidate(3);
            draw_gated_ui_overlay_blocks_candidate();
        } else {
            t->sub++;
            t->count = 0x80;
            func_001BA7A0(8);
        }
        break;
    case 8:
        if (--t->count != 0) {
            if (t->count == 20) {
                func_001BA7A0(7);
            }
            flSetRenderState(0x14, 0xFF000000);
            draw_transition_panel_from_status_texture_handle_candidate(1);
            draw_gated_ui_overlay_blocks_candidate();
        } else {
            t->sub++;
            t->count = 0x80;
            flSetRenderState(0x14, -1);
            func_001BA7A0(8);
        }
        break;
    case 9:
        if (--t->count != 0) {
            if (t->count == 20) {
                func_001BA7A0(7);
            }
            flSetRenderState(0x14, -1);
            draw_transition_panel_from_status_texture_handle_candidate(2);
            draw_gated_ui_overlay_blocks_candidate();
        } else {
            flSetRenderState(0x14, 0xFF000000);
            t->sub++;
        }
        break;
    case 10:
        if (D_0023BBB0 == 0) {
            func_001BAE50();
            return;
        }
        func_001B9240();
        flSetRenderState(0x14, 0xFF000000);
        cancel_profile_fade_and_clear_fullscreen_fade_candidate();
        initialize_slot_four_with_external57f1f0_then_request_primary_one_candidate();
        remove_resident_callback_slot_then_cleanup_and_clear_candidate(0);
        break;
    }
    if (t->sub >= 7 && t->sub < 10) {
        func_001BAE50();
    }
}

void forward_frontend_transition_task_to_substate_runner_candidate(Task *t) {
    func_001BAE80(t);
}
