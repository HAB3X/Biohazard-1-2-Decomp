/* GAME.BIN: small functions that do nothing or set one global. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "thing.h"
#include "object.h"

extern s32 D_00470924[];
extern s32 D_00719590[];
extern s32 D_007195A4[];
extern u8 D_0048AEA7[];
extern s32 D_00720B04[];
extern s32 D_00720B08[];
extern u8 D_00720B81[];

void func_00678E60(Thing *t, s32 motion, s8 mode);
void write_record40_and_optionally_send_type39_event_candidate(u8 *r, u8 v);
s32 find_map_view_containing_room_with_height_layer_admission_candidate(u8 room, s32 y);

/* (empty) */
void func_00682800(void) {
}

void set_item_message_packet_palette_selection_candidate(s32 v) {
    D_00720B04[0] = v;
}

void set_item_message_packet_rgba_word_candidate(s32 v) {
    D_00720B08[0] = v;
}

void clear_inventory_ui_selection_flag_candidate(void) {
    D_00720B81[0] = 0;
}

s32 script_op_store_global_byte_4b9d17(u32 *args) {
    D_0048AEA7[0] = args[0];
    return 0;
}

s32 script_op_store_global_word_49f784(u32 *args) {
    D_00470924[0] = args[0];
    return 0;
}

s32 script_op_clear_global_mask_all(u32 *args) {
    D_0048AE9C[0] = 0;
    return 0;
}

void set_hidden_phase_two_and_tail_select_motion_32(Thing *t) {
    t->act[2] = 2;
    t->visible = 0;
    func_00678E60(t, VER(0x32, 0x12), 0);
}

void copy_selected_spk_history_key_into_pending_category_three_candidate(void) {
    D_00719590[0] = D_007195A4[0];
}

s32 test_saved_primary_cc2_equals_one(u8 *o) {
    return FIELD(o, u8, VER(0xCC2, 0xCDA)) == 1;
}

void clear_record_route_cursor_and_publish_ff_candidate(u8 *r) {
    FIELD(r, u8, 0x40) = 0xFF;
    write_record40_and_optionally_send_type39_event_candidate(r, FIELD(r, u8, 0x40));
}

/* The pixel row y of an item icon's picture (the texture's stride is at 0x10, its pixels at 0x18). */
u8 *address_item_icon_pixels_by_texture_stride(u8 *tex, s32 y) {
    return (u8 *)FIELD(tex, u32, 0x18) + FIELD(tex, s32, 0x10) * y;
}

/* The same for a file icon's picture (stride at 0x9C, pixels at 0xA4). */
u8 *address_file_icon_pixels_by_texture_stride(u8 *tex, s32 y) {
    return (u8 *)FIELD(tex, u32, 0xA4) + FIELD(tex, s32, 0x9C) * y;
}

void find_map_view_for_actor_room_and_rounded_height_candidate(Npc *n) {
    find_map_view_containing_room_with_height_layer_admission_candidate(FIELD(n, u8, 0x1E2), (s32)n->unk38[1]);
}

void func_006AE910(s32 a) {
    func_006AE420((a << 16) | 3, D_0048BF7D[0]);
}
