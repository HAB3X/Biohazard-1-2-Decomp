#include "common.h"
#include "ver.h"
#include "gamedecl.h"

extern u8 D_0048BF7D[];
extern u8 D_00720BE5[];
extern u8 D_00720790[];
extern u8 D_00755090[];
extern u8 D_00755088[];
u8 *resolve_and_decode_item_name_for_obtained_notification_candidate(s32 item);
u8 *get_inventory_action_help_text_unchecked_candidate(s32 id);
u8 *strcpy(u8 *dst, u8 *src);
s32 sprintf(u8 *buf, u8 *fmt, ...);
void func_006BC7B0(u8 *label, u8 *fit, u8 *fmt);
s32 func_1B6350(u8 *s);
void create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(s32 a, s32 x, s32 y, s32 color, s32 size, u8 *text);

/* Shows the "obtained <item>" line, centred, when the item went to the local player. */
void show_local_player_obtained_item_text_candidate(s32 item, u8 slot) {
    u8 labelBuf[0x40];
    u8 fitBuf[0x40];
    u8 *name;
    s32 x;
    s32 len;

    if (slot == D_0048BF7D[0] && D_00720BE5[0] != 0x10) {
        D_00720790[0] = 0;
        name = resolve_and_decode_item_name_for_obtained_notification_candidate(item);
        strcpy(labelBuf, get_inventory_action_help_text_unchecked_candidate(0x1B));
        func_006BC7B0(labelBuf, fitBuf, D_00755088);
        sprintf(D_00720790, D_00755090, labelBuf, name, fitBuf);
        len = func_1B6350(D_00720790);
        x = (0x280 - len * 10) / 2;
        create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(7, x, 0x17C, 0x5A, 0x14, D_00720790);
    }
}
