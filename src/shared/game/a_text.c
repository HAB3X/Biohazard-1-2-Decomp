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

void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 color, s32 size, u8 *text);
void apply_eight_text_bank_auxiliary_bit_commands_except_selector_two_candidate(s32 mode, s32 n);
s32 load_item_message_event_list(u32 addr);
s32 load_item_message_text_table(u8 *buf);
s32 Map_LoadFile(u8 *buf);
char *get_item_use_rejection_text_unchecked(s32 i);

/* Copies the message that tells why an item cannot be used into a shared buffer (a different one for item 0x3201)
   and returns it. */
char *copy_default_or_content_3201_item_use_rejection_text_to_shared_buffer_candidate(u8 slot) {
    strcpy(D_0070E550, get_item_use_rejection_text_unchecked(0));
    /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
    switch (*(u16 *)(D_003967D6 + slot * 60)) {
    case 0x3201:
        strcpy(D_0070E550, get_item_use_rejection_text_unchecked(1));
        break;
    }
    return D_0070E550;
}

/* Loads the item message lists and the scenario's map into the buffer, one after the other, each aligned to 64
   bytes. */
void load_two_item_message_tables_then_scenario_map_at_aligned_buffer_tail_candidate(void) {
    u8 *buf = D_00306608[0];

    buf = (u8 *)(((s32)buf + load_item_message_event_list((u32)buf) + 0x3F) & -0x40);
    buf = (u8 *)(((s32)buf + load_item_message_text_table(buf) + 0x3F) & -0x40);
    D_00306648[0] = buf;
    Map_LoadFile(buf);
}

/* Shows up to two text lines of the given message at fixed screen positions. */
void display_at_most_two_indexed_resource(s32 msg, u16 color, s32 mode);
#ifdef NON_MATCHING   /* 13 of 54 words differ: the saved registers are assigned in another order (the original keeps the record pointer in s3, msg in s2, mode in s1; this build puts msg in s3, mode in s2, the record pointer in s1) */
void display_at_most_two_indexed_resource(s32 msg, u16 color, s32 mode) {
    PackEntry *e;
    s32 *rec;
    s32 n;

    if (((PackEntry *)(D_0030660C[0] + 4))->offset != 0) {
        e = &((PackEntry *)(D_0030660C[0] + 4))[msg];
        n = e->count;
        rec = (s32 *)(D_0030660C[0] + e->offset);
        if (n--) {
            create_text_message_unless_suppressed(mode, 0x50, 0x17C, color, 0x18, D_0030660C[0] + rec[0]);
            if (n != 0) {
                create_text_message_unless_suppressed(mode, 0x50, 0x198, color, 0x18, D_0030660C[0] + rec[1]);
            }
        }
        apply_eight_text_bank_auxiliary_bit_commands_except_selector_two_candidate(0, msg);
    }
}
#endif

#ifdef NON_MATCHING   /* 46 vs 44 words: the original tests the tag count as a (tags == 0) value (sltu, xori) before the 64-byte budget, and allocates its registers differently; while, for and u32 forms all compile to the same shorter loop */
/* Rewrites the colour tags of a message so that the selected choice shows in one colour and the others in another. */
void patch_selected_color_markup(s32 msg, s32 sel, s32 tags) {
    s32 left = 0x40;
    u8 *pack = D_0030660C[0];
    PackEntry *e;
    s8 *p;
    s32 seen = 0;

    if (*(s32 *)(pack + 4) != 0) {
        e = (PackEntry *)((s32)(pack + 4) + msg * 8);
        if (e->count != 0) {
            p = (s8 *)(pack + *(s32 *)(pack + e->offset + 4));
            for (; tags != 0 && left-- != 0; p++) {
                if (p[0] == '<' && p[1] == 'c' && p[3] == '>') {
                    if (sel == seen++) {
                        p[2] = '1';
                    } else {
                        p[2] = '7';
                    }
                    tags--;
                }
            }
        }
    }
}
#endif
