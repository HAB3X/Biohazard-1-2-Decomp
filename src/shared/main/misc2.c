/* Opening and closing the frame's drawing and other small engine steps. */
#include "system.h"
#include "drawlist.h"

extern s32 D_0023BB80;      /* drawing open */
s32 flBeginRender(void);
s32 flEndRender(void);

void service_named_sound_bank_load_install_and_backend_ack_phases_candidate(void);
void func_00195970(u8 cmd, ...);
extern u8 D_003065D0[];     /* (Options) */
extern u8 D_003065D1[];
extern u32 D_002167F0[];
extern u32 D_00216820[];
extern u8 D_003065A5[];     /* (Options) */
void func_349EC0(void);     /* SUBMAIN.BIN */
void func_001CF840(void);
void func_001AF820(void);
void func_001AFA90(void *pad);
void build_menu_input_snapshot_and_layout_remapped_press_mask_candidate(void);
extern u8 D_003064D0[], D_00306500[], D_00306530[], D_00306560[];

/* likely: render_start (medium; opens the frame's drawing once, the pair of render_end below) */
void initialize_render_state_if_flag_clear_candidate(void) {
    if (D_0023BB80 == 0) {
        flBeginRender();
        D_0023BB80++;
    }
}

void render_end(void) {
    if (D_0023BB80 != 0) {
        flEndRender();
        D_0023BB80--;
    }
}

// src: MH1 0x00177540
s32 flBeginRender(void) {
    flPs2State.bufState = 1;
    return 1;
}

// src: MH1 0x00177550
s32 flEndRender(void) {
    flPs2State.bufState = 2;
    return 1;
}

void func_001B4390(s32 alt) {
    if (alt == 0) {
        D_00239F80 = &D_0029CD80;
    } else {
        D_00239F80 = &D_0029CCD0;
    }
}

s32 return_disabled_resident_feature_query_zero_candidate(void) {
    return 0;
}

void delegate_named_sound_bank_queue_load_install_ack_service(void) {
    service_named_sound_bank_load_install_and_backend_ack_phases_candidate();
}

void flSetRenderState(s32 cmd, u32 arg) {
    func_00195970(cmd, arg);
}

void publish_combined_render_mode_from_two_lookup_tables(s32 a, s32 b) {
    D_003065D0[0] = a;
    D_003065D1[0] = b;
    flSetRenderState(0x5E, D_002167F0[a] | D_00216820[b]);
}

void func_001CF550(void) {
    if (D_003065A5[0] == 1) {
        func_349EC0();
    } else {
        func_001CF840();
    }
}

void func_001B9760(void) {
    func_001AF820();
    func_001AFA90(D_003064D0);
    func_001AFA90(D_00306500);
    func_001AFA90(D_00306530);
    func_001AFA90(D_00306560);
    build_menu_input_snapshot_and_layout_remapped_press_mask_candidate();
}
