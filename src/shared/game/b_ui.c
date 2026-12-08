/* GAME.BIN: the inventory screen's small pieces: its icon, its transient message, its clearing and the detail admission test. */

#include "common.h"
#include "ver.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
} InvItemRef;

typedef struct {
    u8 active;
    u8 pad1[0x4C];
    u8 unk4D;
    u8 pad4E[0x94 - 0x4E];
    InvItemRef *item;
} InvSlot;

/* D_00720BE0 as the inventory sees it (pools.c and mapdata.c have the other views): two small tables, then the transient
   message and the frames left to show it. */
typedef struct {
    u8 pad0[0x3048];
    u8 a[12];
    s16 b[6];
    u8 pad3060[0x3300 - 0x3060];
    s32 timer;
    char text[1];
} InvScreen;

extern u8 D_00389740[];
extern u8 D_00720B8C[];
extern u8 D_00720B92[];
extern u8 D_00720BA0[];
extern u8 D_00720BA2[];
extern u8 D_00720BA3[];
extern u8 D_00720B81[];
extern u8 D_00720BE2[];
extern u8 D_00723F9A[];
extern InvScreen D_00720BE0;
extern s32 D_00723EE0[];
extern u8 D_0048BF7D[];
extern u8 *D_0023BFBC;
extern s16 D_0023B218;
extern s16 D_0023B21A;

void request_bank_zero_sound_event_two(void);
void func_006B4400(s32 a, s32 x, s32 y, InvSlot *s, s32 e, s32 mode);
void set_active_font_draw_order_word78(s32 a);
void set_font_line_and_advance_size(s32 a);
void set_active_font_packed_rgba(u32 a);
void set_active_font_cursor_xy(s32 x, s32 y);
void func_001B43C0(char *s);

/* Resets the inventory screen's state and plays a menu sound. */
void func_006B1C60(void) {
    D_00389740[0] = 0;
    D_00723F9A[0] = 0;
    D_00720BA2[0] = 1;
    D_00720BA3[0] = 0;
    D_00720B8C[0] = 0;
    D_00720B92[0] = 0;
    D_00720BA0[0] = 0;
    D_00720BE2[0] = 0;
    request_bank_zero_sound_event_two();
}

/* Draws an inventory slot's icon when it is the selected one and no selection mode is active. */
void draw_local_extra_storage_icon(InvSlot *s) {
    if (D_00720B81[0] == 0 && ((u8 *)s)[3] == D_0048BF7D[0]) {
        func_006B4400(0, D_0023B218, D_0023B21A, (InvSlot *)(D_0023BFBC + 0x1D38), 0, 1);
    }
}

/* Draws the inventory screen's temporary message and clears it when its time runs out. */
void draw_and_count_down_inventory_transient(void) {
    InvScreen *m = &D_00720BE0;

    if (D_00723EE0[0] != 0) {
        set_active_font_draw_order_word78(-2);
        set_font_line_and_advance_size(0x14);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(0x9A, 0x172);
        func_001B43C0(m->text);
        m->timer--;
        if (m->timer == 0) {
            m->text[0] = 0;
        }
    }
}

/* Whether a content id is one of the numeric ones the detail view takes (ranges and singles). */
s32 test_numeric_inventory_content_subset(s32 id) {
    if (id >= 0x198 && id < 0x19B) {
        return 1;
    }
    if (id - 0x136 <= 1U || (id >= 0x13A && id < 0x13E)) {
        return 1;
    }
    if (id >= VER(0x9C, 0x9B) && id < 0xA0) {
        return 1;
    }
    if (id == 0x72) {
        return 1;
    }
    if (id == 0x1D) {
        return 1;
    }
    return id == 0x1C;
}

/* Clears three bytes and three halfwords of the screen state; when `reset` is 0 it first turns byte 0x303B of D_0023BFBC
   from 3 into 2 and anything else into 0. */
void func_006AE370(s32 reset) {
    s32 i;
    u8 *p;

    if (reset == 0) {
        p = D_0023BFBC + 0x303B;
        if (*p == 3) {
            *p = 2;
        } else {
            *p = 0;
        }
    }
    for (i = 2; i >= 0; i--) {
        D_00720BE0.a[i] = 0;
        D_00720BE0.b[i] = 0;
    }
}
