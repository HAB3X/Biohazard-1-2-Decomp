/* GAME.BIN: the in-game text: the message pack (D_0030660C: a table of {offset, line count} entries, each pointing at
   the offsets of its text lines), the item-use rejection text and the loading of the item message tables. */

#include "common.h"

extern u8 *D_0030660C[];
extern u8 *D_00306608[];
extern u8 *D_00306648[];
extern char D_0070E550[];
extern u8 D_003967D6[];

typedef struct {
    s32 offset;
    s32 count;
} PackEntry;

void create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(s32 a, s32 x, s32 y, s32 color, s32 size, u8 *text);
void apply_eight_text_bank_auxiliary_bit_commands_except_selector_two_candidate(s32 mode, s32 n);
s32 load_item_message_event_list_and_publish_buffer_candidate(u32 addr);
s32 load_item_message_text_table_and_publish_buffer_candidate(u8 *buf);
s32 Map_LoadFile(u8 *buf);
char *get_item_use_rejection_text_unchecked_candidate(s32 i);

char *copy_default_or_content_3201_item_use_rejection_text_to_shared_buffer_candidate(u8 slot) {
    strcpy(D_0070E550, get_item_use_rejection_text_unchecked_candidate(0));
    /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
    switch (*(u16 *)(D_003967D6 + slot * 60)) {
    case 0x3201:
        strcpy(D_0070E550, get_item_use_rejection_text_unchecked_candidate(1));
        break;
    }
    return D_0070E550;
}

void load_two_item_message_tables_then_scenario_map_at_aligned_buffer_tail_candidate(void) {
    u8 *buf = D_00306608[0];

    buf = (u8 *)(((s32)buf + load_item_message_event_list_and_publish_buffer_candidate((u32)buf) + 0x3F) & -0x40);
    buf = (u8 *)(((s32)buf + load_item_message_text_table_and_publish_buffer_candidate(buf) + 0x3F) & -0x40);
    D_00306648[0] = buf;
    Map_LoadFile(buf);
}

#ifdef NON_MATCHING   /* registers: msg, mode, color and the line count sit in other saved registers */
void display_at_most_two_indexed_resource_message_lines_candidate(s32 msg, u16 color, s32 mode) {
    u8 *pack = D_0030660C[0];
    PackEntry *e;
    u8 *rec;
    s32 n;

    if (*(s32 *)(pack + 4) != 0) {
        e = (PackEntry *)((s32)(pack + 4) + msg * 8);
        rec = pack + e->offset;
        n = e->count;
        if (n--) {
            create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(mode, 0x50, 0x17C, color, 0x18, pack + *(s32 *)rec);
            if (n != 0) {
                create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(mode, 0x50, 0x198, color, 0x18, D_0030660C[0] + *(s32 *)(rec + 4));
            }
        }
        apply_eight_text_bank_auxiliary_bit_commands_except_selector_two_candidate(0, msg);
    }
}
#endif

#ifdef NON_MATCHING   /* the loop test: the original tests the tag count at the bottom as a (tags == 0) value */
void patch_selected_color_markup_in_indexed_message_up_to_sixty_four_bytes_candidate(s32 msg, s32 sel, s32 tags) {
    u8 *pack = D_0030660C[0];
    PackEntry *e;
    s8 *p;
    s32 seen = 0;
    s32 left = 0x40;

    if (*(s32 *)(pack + 4) != 0) {
        e = (PackEntry *)((s32)(pack + 4) + msg * 8);
        if (e->count != 0) {
            p = (s8 *)(pack + *(s32 *)(pack + e->offset + 4));
            while (tags != 0 && left != 0) {
                if (p[0] == '<' && p[1] == 'c' && p[3] == '>') {
                    if (sel == seen++) {
                        p[2] = '1';
                    } else {
                        p[2] = '7';
                    }
                    tags--;
                }
                p++;
                left--;
            }
        }
    }
}
#endif
