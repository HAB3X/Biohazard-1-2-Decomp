/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"

extern s8 D_0024AEF8;
extern s32 D_0062E230[];
extern s8 D_0062E237[];
extern u8 D_00638E42[];
extern s8 D_0064C69C[];
extern s32 D_00654906[];
extern s32 D_006AE410[];
extern s16 D_006AE418[];
extern s8 D_24AA2C;
extern s8 D_24AA30;
s32 SetSendCommand(s32 *, s32);
s32 SetSendCommandLen(s32 *);
s32 SetSendData8(s32 *, u8);
s32 Write_Socket(s32 *);
s32 __cnet_Recv_Byte(s32 *);
s32 _cnet_Return_CallBack(s32);
extern s32 clock_widget_cb[];
s32 clr_eft_work();
s32 cpn_GetCNData();
s32 dialog_anim_seq();
s32 dialog_result_branch();
extern s32 f2_D_005F94A8[];
extern s8 f2_D_0062E23F[];
s32 set_rgb_palette_entry_and_publish_opaque_color(s32);
s32 register_unique_render_callback_up_to_eight(s32 *);
s32 draw_status_sprite_three_passes_after_frame_drain_candidate();
s32 set_active_font_control_word_a0_candidate(s32);
s32 func_00540080();
s32 func_00540240();
s32 func_00542840(void *);
s32 func_00542BF0(s16, s32, s32, s32 *);
s32 func_00542DD0();
s32 func_00542E90();
s32 clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
void *allocate_first_free_overlay_callback_slot();
extern s32 draw_overlay_pool_in_two_layer_passes_then_avatar_scene[];
s32 initialize_lobby_avatar_model_workspace_and_grid();
s32 func_005491C0();
s32 func_00553450();
void SoftKeyboard_exit(void);
s32 func_00561350();
s32 func_0059A980();
s32 func_005BC9E0();
s32 func_005CB8F0();
s32 func_005CF7E0(u8 *, s32);
s32 func_005D05E0();
s32 func_005D0B60();
s32 func_1B4750();
s32 func_1BBD90();
s32 memcpy(s32 *, s32, s32);
s32 memset(s32 *, s32, s32);
s32 name_entry_kbd_menu3();
s32 reset_net_session_state();
s32 room_action_validate_step();
extern s32 send_work[];
s32 ui_alloc_render_record(u8 *, s32);
s32 ui_draw_set_color(s32);
s32 ui_draw_set_size(s32);
s32 ui_sound_play_b(s32, s32);

void func_005431E0(void);
void func_005432B0(void);
void func_00557670(void);
void func_0055BDF0(void);
void func_00567D50(void);
void func_0058D5B0(void);
void func_005B7F90(s32 arg0, void *arg1);
void func_005B8C90(s32 arg0, void *arg1);
s32 menu_enter_state0(s32 arg0, u8 *arg1);
void reset_to_frontend_mode_eleven_with_connection_dependent_subphase(void *arg0);
s32 room_action_dispatch(s32 arg0, void *arg1);
void roster_set_selected_local(s32 arg0, s32 arg1);
void screen_gfx_reset(void);
void spawn_clock_widget(void);
void ui_task_anim_reset(void *arg0);

void func_005431E0(void) {
    *(s8 *)0x3137A0 = 0;
    memset(D_0062E230, 0, 0x79F4);
    func_00542DD0();
    ui_sound_play_b(0, 1);
    set_rgb_palette_entry_and_publish_opaque_color(0);
    D_0062E237[0] = 1;
    initialize_lobby_avatar_model_workspace_and_grid();
    clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
    func_005491C0();
    draw_status_sprite_three_passes_after_frame_drain_candidate();
    func_00540240();
    reset_net_session_state();
    clr_eft_work();
    register_unique_render_callback_up_to_eight(draw_overlay_pool_in_two_layer_passes_then_avatar_scene);
    func_00553450();
    func_0059A980();
    func_00542E90();
    cpn_GetCNData();
    func_005CB8F0();
    func_005BC9E0();
}

void func_005432B0(void) {
    func_00540080();
    *(s8 *)0x3137A0 = 0;
    memset(D_0062E230, 0, 0x79F4);
    func_00542DD0();
    ui_sound_play_b(0, 1);
    set_rgb_palette_entry_and_publish_opaque_color(0);
    D_0062E237[0] = 1;
    initialize_lobby_avatar_model_workspace_and_grid();
    clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
    func_005491C0();
    draw_status_sprite_three_passes_after_frame_drain_candidate();
    func_00540240();
    reset_net_session_state();
    clr_eft_work();
    register_unique_render_callback_up_to_eight(draw_overlay_pool_in_two_layer_passes_then_avatar_scene);
    func_00553450();
    func_0059A980();
    func_005BC9E0();
}

void func_00557670(void) {
    SetSendCommand(send_work, 0x23);
    SetSendData8(send_work, D_00638E42[0]);
    SetSendCommandLen(send_work);
    Write_Socket(send_work);
}

void func_0055BDF0(void) {
    if (D_0064C69C[0] == 0) {
        __cnet_Recv_Byte(D_00654906);
    }
    _cnet_Return_CallBack(0);
}

void func_00567D50(void) {
    D_0024AEF8 = 0;
}

void func_0058D5B0(void) {
    func_1BBD90();
}

void func_005B7F90(s32 arg0, void *arg1) {
    *(s8 *)((u8 *)arg1 + 7) = 0;
    *(s8 *)((u8 *)arg1 + 8) = 6;
    *(s8 *)((u8 *)arg1 + 9) = (s8) *(&D_24AA30 + *(s8 *)((u8 *)arg1 + 4));
    *(s8 *)((u8 *)arg1 + 0xA) = (s8) *(&D_24AA2C + *(s8 *)((u8 *)arg1 + 4));
    *(s16 *)((u8 *)arg1 + 0x16) = (s16) ((*(s8 *)((u8 *)arg1 + 9) - *(s8 *)((u8 *)arg1 + 0xA)) - 1);
    *(s16 *)((u8 *)arg1 + 0x14) = 0;
}

void func_005B8C90(s32 arg0, void *arg1) {
    ui_draw_set_color(0);
    ui_draw_set_size(0x18);
    func_00542BF0(*(s16 *)((u8 *)arg1 + 0x26), (s16) ((*(s16 *)((u8 *)arg1 + 0x28) - 0x18)), 0, f2_D_005F94A8);
}

s32 menu_enter_state0(s32 arg0, u8 *arg1) {
    *arg1 += 1;
    clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
    func_005CF7E0(arg1, 0);
    ui_alloc_render_record(arg1, 2);
    return 0;
}

s32 room_action_dispatch(s32 arg0, void *arg1) {
    u8 temp_v0;

    temp_v0 = *(u8 *)((u8 *)arg1 + 1);
    switch (temp_v0) {
    case 0:
        func_005D05E0();
        break;
    case 1:
        name_entry_kbd_menu3();
        break;
    case 2:
        room_action_validate_step();
        break;
    case 3:
        dialog_result_branch();
        break;
    case 4:
        dialog_anim_seq();
        break;
    case 5:
        func_005D0B60();
        break;
    }
    return 0;
}

void roster_set_selected_local(s32 arg0, s32 arg1) {
    memcpy(D_006AE410, arg0, 8);
    D_006AE418[0] = (s16) ((s8) (arg1));
    f2_D_0062E23F[0] = 1;
}

void screen_gfx_reset(void) {
    func_00561350();
    func_1B4750();
    set_active_font_control_word_a0_candidate(1);
}

void spawn_clock_widget(void) {
    void *temp_v0;

    temp_v0 = allocate_first_free_overlay_callback_slot();
    if (temp_v0 != NULL) {
        *(s8 *)((u8 *)temp_v0 + 0) = 1;
        *(s32 **)((u8 *)temp_v0 + 0xC) = clock_widget_cb;
    }
}

void ui_task_anim_reset(void *arg0) {
    *(s16 *)((u8 *)arg0 + 0x3A) = 0;
    *(s32 *)((u8 *)arg0 + 0x2C) = -1;
    *(u16 *)((u8 *)arg0 + 0x24) = (u16) (*(u16 *)((u8 *)arg0 + 0x24) | 0x80);
    *(s8 *)((u8 *)arg0 + 9) = 0;
}
