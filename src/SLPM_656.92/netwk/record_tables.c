/* NETWK.BIN, File 2: the record tables, play time and message widgets. */
#include "common.h"
#include "mh1/types.h"
#include "netwk_widget.h"
#define NULL 0

/* one entry of a record table (func_005521B0 reads table 0) */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4[0x10];                  /* 0x04 */
    s32 unk14;                      /* 0x14 */
    s32 unk18;                      /* 0x18 */
    char name[0x20];                /* 0x1C */
} F2Record; /* 0x3C */

extern s8 D_0062E66D[];
extern u8 D_0062E66E[], D_0062E66F[];

F2Record *get_record_table_base(s32);
int strcmp(const char *, const char *);
NetWidget *allocate_first_free_overlay_callback_slot(void);
void func_005511B0();
void create_two_modal_choice_cursor_callbacks(s32, s32, s32);

/* Opens message widget id with its data; ids 0x86, 0x88 and 0xAF have their own kinds. */
void spawn_message_widget_with_data(s32 id, s32 arg, void *data) {
    NetWidget *w;
    u8 k;

    D_0062E66F[0] = 0;
    D_0062E66D[0] = -1;
    D_0062E66E[0] = 1;
    w = allocate_first_free_overlay_callback_slot();
    if (w != NULL) {
        w->unk0 = 1;
        w->unk30 = 0;
        w->unk34 = -0x1A;
        w->unk2 = id;
        w->unkC = func_005511B0;
        k = (s8)id;
        if (k == 0x86 || k == 0x88) {
            w->unk22 = 0x8E;
        } else {
            w->unk22 = 0x8D;
        }
        w->unk10 = data;
        if (k == 0x86 || k == 0x88) {
            create_two_modal_choice_cursor_callbacks(1, id, arg);
        } else if (k == 0xAF) {
            create_two_modal_choice_cursor_callbacks(2, id, arg);
        } else {
            create_two_modal_choice_cursor_callbacks(0, id, arg);
        }
    }
}

void deco_widget_cb(void);

/* Opens the two cursor widgets of a modal choice (owner 2: the other pair of pictures). */
void create_two_modal_choice_cursor_callbacks(s32 owner, s32 kind, s32 obj) {
    NetWidget *w;
    u32 ownerSide; /* match: the sign-extended owner lives in its own local, declared between w and k */
    u8 k;

    D_0062E66F[0] = 0;
    w = allocate_first_free_overlay_callback_slot();
    if (w != NULL) {
        w->unk0 = 1;
        w->unk30 = 0;
        w->unk34 = -0x1A;
        ownerSide = (s8)owner;
        if ((s8)owner == 2) {
            w->unk22 = 0x7F;
        } else {
            w->unk22 = 0x7B;
        }
        k = kind;
        w->unk2 = kind;
        w->unk3 = owner;
        w->unk10 = (void *)obj;
        w->unkC = deco_widget_cb;
        w = allocate_first_free_overlay_callback_slot();
        if (w != NULL) {
            w->unk0 = 1;
            w->unk30 = 0;
            w->unk34 = -0x1A;
            if (ownerSide == 2) {
                w->unk22 = 0x80;
            } else {
                w->unk22 = 0x7C;
            }
            w->unk2 = k;
            w->unk3 = owner;
            w->unk38 = 1;
            w->unk10 = (void *)obj;
            w->unkC = deco_widget_cb;
        }
    }
}

/* Splits a play time in frames into hours (99 at most), minutes and seconds. */
void func_00551B90(u32 frames, u32 *hours, u32 *minutes, u32 *seconds) {
    u32 h;
    u32 m;
    u32 s;

    if (frames >= 0xA4CB62) {
        m = 0x3B;
        h = 0x63;
        s = m;
    } else {
        m = frames;
        h = frames / 108000;
        m -= h * 108000;
        if (h > 99) {
            h = 99;
        }
        m /= 1800;
        s = frames / 30 % 60;
    }
    *hours = h;
    *minutes = m;
    *seconds = s;
}

/* 1 when entry i of record table 0 differs from table 2's. */
s32 func_00552470(s32 i) {
    F2Record *a;
    F2Record *b;
    s32 j;

    a = (F2Record *)get_record_table_base(0);
    a += i;
    b = (F2Record *)get_record_table_base(2);
    b += i;
    if (a->unk0 != b->unk0) {
        return 1;
    }
    if (a->unk1 != b->unk1) {
        return 1;
    }
    if (a->unk2 != b->unk2) {
        return 1;
    }
    if (a->unk3 != b->unk3) {
        return 1;
    }
    if (a->unk14 != b->unk14) {
        return 1;
    }
    if (a->unk18 != b->unk18) {
        return 1;
    }
    if (strcmp(a->name, b->name) != 0) {
        return 1;
    }
    for (j = 0; j < 0x10; j++) {
        if (a->unk4[j] != b->unk4[j]) {
            return 1;
        }
    }
    return 0;
}
