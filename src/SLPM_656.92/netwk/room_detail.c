/* NETWK.BIN, File 2: the room detail screen: its widgets and area tabs, the menu choice and the friend marks. */
#include "common.h"
#include "mh1/types.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#define NULL 0

typedef struct { s16 pic; s16 unk2; s16 unk4; } F2DetailDef;
typedef struct { char id[8]; s8 on; u8 unk9; s16 frames; } F2Mark; /* 0xC */

extern u8 D_0062EBB0[];
extern u8 D_0062DCC0[], D_0062DCBC[];
extern u16 D_0062B672[];
extern u16 f2_D_005E8170[][2], f2_D_005E8172[][2];
extern u16 D_005E81D0[], D_005E81E8[], D_005E81F8[], D_005E8218[];
extern s16 D_005E8208[];
extern char f2_D_005F8E08[], f2_D_005F8E10[];
char *func_001C1EC0(u8);
extern s8 D_0062E230[];
extern s8 D_0062E777[];
extern u16 D_0062DCBE[];
extern u8 D_0024B480[8];
extern u8 ClassInfo_by39[];
extern F2DetailDef D_005E8150[3];
extern NetListLine *D_005DC700[], *D_005DC724[];
extern s16 D_005E8138[];
extern char f2_D_005F8DF8[];
extern F2Mark f2_D_006AE420[50];
NetWidget *allocate_first_free_overlay_callback_slot(void);
void clear_and_release_overlay_callback_record(NetWidget *);
void func_0054E230(s32, s32, s8 *);
void func_005A6810();
void func_005A6B90(NetWidget *);
void func_005A6CD0();
void spawn_room_header_widget(s32);
void spawn_clock_widget(void);
void enable_special_black_overlay_pass(void);
void ui_draw_set_size(s32);
void ui_draw_set_color(s32);
void func_00542BF0(s32, s32, s32, char *);
void score_fetch_clamped(u8, u16 *);
int sprintf(char *, const char *, ...);
void func_005A3680(s32);
void lobby_state_reset_enter(NetF2Work *);
void func_005CCF30(NetF2Work *);
void msg_task_init_state9(NetF2Work *);
void func_005A4160(NetF2Work *);
void msg_task_init_state2(NetF2Work *);
void func_005B8F30(NetF2Work *);
void func_00544CF0(NetF2Work *);
s32 find_first_fixed_width_name_in_bounded_56_byte_rows(NetF2Friend *, s32, F2Mark *);
s32 func_005CB9A0(F2Mark *, NetF2Friend *);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
void f2_func_005A66F0(NetWidget *w);

/* Widget task of the room detail menu: widget 0 draws the captions D_005DC724, the others scroll beside line d->top. */
void func_005A48F0(NetWidget *w) {
    NetF2Dialog *d = w->unk10;

    switch (w->unk4) {
    case 0:
        w->unk4++;
        if (d->count != 0) {
            w->unk1 = 1;
        } else {
            w->unk1 = 0;
        }
        if (w->unk2 != 0) {
            w->unk24 |= 0x400;
            w->unk2C = 0xFF804000;
            w->unk3A = 1;
        }
    case 1:
        w->unk26 = 0x28;
        w->unk28 = D_005E8138[d->top];
        if (w->unk2 == 0) {
            NetListLine *l = D_005DC724[0];

            ui_draw_set_size(l->size);
            ui_draw_set_color((s8)l->unk2);
            for (;;) {
                ui_draw_set_size(l->size);
                ui_draw_set_color((s8)l->unk2);
                func_00542BF0(l->x, l->y, l->align, l->text);
                if ((s8)l->unk0 != 0) {
                    break;
                }
                l++;
            }
        } else {
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->unk40 = w->unk40 - w->unk3A;
            w->unk40 &= 0x3F;
        }
        break;
    }
}

/* Takes the menu choice: leaves, enters one of the first rows through lobby_state_reset_enter, or opens one of
   the six pages after them. */
void func_005A6170(NetF2Work *w) {
    s32 n;

    if (w->unk8FF == 0) {
        w->unkE = 4;
        w->unkF = 0;
        w->unk10 = 0;
        return;
    }
    n = D_0062DCBE[0];
    if (n > 6) {
        n = 6;
    }
    if ((s8)(s32)w->unk8FF < n) {
        w->unk6 = D_0024B480[(s8)(s32)w->unk8FF];
        w->picks = w->unk8FF;
        lobby_state_reset_enter(w);
    } else {
        w->unk1046 = w->unk8FF;
        switch (w->unk8FF - n) {
        case 0:
            func_005CCF30(w);
            break;
        case 1:
            msg_task_init_state9(w);
            break;
        case 2:
            func_005A4160(w);
            break;
        case 3:
            msg_task_init_state2(w);
            break;
        case 4:
            func_005B8F30(w);
            break;
        case 5:
            func_00544CF0(w);
            break;
        }
    }
}

/* Builds the room detail screen's widgets. */
void build_room_detail_display(NetF2Work *w) {
    s32 i;
    NetWidget *t;

    for (i = 0; i < 3; i++) {
        t = allocate_first_free_overlay_callback_slot();
        if (t == NULL) {
            return;
        }
        t->unk0 = 1;
        t->unk1 = 1;
        t->unk22 = D_005E8150[i].pic;
        t->unk34 = D_005E8150[i].unk2;
        t->unk30 = D_005E8150[i].unk4;
        t->unk2 = i;
        t->unkC = f2_func_005A66F0;
    }
    func_0054E230(0xE, 0xF, &w->unk8FF);
    for (i = 0; i < 2; i++) {
        t = allocate_first_free_overlay_callback_slot();
        if (t == NULL) {
            return;
        }
        t->unk0 = 1;
        t->unkC = func_005A6CD0;
        t->unk3 = i;
    }
    t = allocate_first_free_overlay_callback_slot();
    if (t == NULL) {
        return;
    }
    t->unk0 = 1;
    t->unk3 = 1;
    t->unkC = func_005A6B90;
    t = allocate_first_free_overlay_callback_slot();
    if (t == NULL) {
        return;
    }
    t->unk0 = 1;
    t->unkC = func_005A6B90;
    for (i = 0; i < 0xC; i++) {
        t = allocate_first_free_overlay_callback_slot();
        if (t == NULL) {
            return;
        }
        t->unk0 = 1;
        t->unkC = func_005A6810;
        t->unk3 = i;
    }
    spawn_room_header_widget(5);
    spawn_clock_widget();
    enable_special_black_overlay_pass();
}

/* Widget task: widget 0 prints the class's score line, widget 1 is shown on screens 2 and 0xE. */
void f2_func_005A66F0(NetWidget *w) {
    char buf[0x5C];
    s32 k;
    u16 score[2];

    switch (w->unk4) {
    case 0:
        w->unk4++;
    case 1:
        k = w->unk2;
        if (k == 0) {
            NetListLine *l = D_005DC700[0];

            ui_draw_set_size(l->size);
            ui_draw_set_color((s8)l->unk2);
            score_fetch_clamped(ClassInfo_by39[0], score);
            sprintf(buf, f2_D_005F8DF8, score[0], l[0].text, l[1].text, score[1], l[0].text);
            func_00542BF0(l->x, l->y, l->align, buf);
            func_005A3680(0);
        } else if ((u8)k == 1) {
            if (D_0062E777[0] == 0 && (D_0062E230[0] == 2 || D_0062E230[0] == 0xE)) {
                w->unk1 = 1;
                w->unk22 = 0x37;
            } else {
                w->unk1 = 0;
            }
        }
        break;
    case 2:
        clear_and_release_overlay_callback_record(w);
        break;
    }
}

/* Widget task of the area tabs: tab 0 counts the open floors, tabs 1 to 5 name the areas open to the player (larger
   when chosen), tab 6 shows whether a kept line has text. */
void func_005A6810(NetWidget *w) {
    char buf[0x40];
    s32 i;
    s32 n;

    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk0 = 1;
        w->unk1 = 1;
        w->unk26 = f2_D_005E8170[w->unk3][0];
        w->unk28 = f2_D_005E8172[w->unk3][0];
        w->unk22 = D_005E81D0[w->unk3];
    case 1:
        if (w->unk3 == 6) {
            for (i = 0, n = 0; i < D_0062EBB0[0]; i++) {
                if ((u8)((NetF2Work *)D_0062E230)->line[i].text[0] != 0) {
                    n++;
                }
            }
            if (n != 0) {
                w->unk22 = 0x10A;
            } else {
                w->unk22 = 0x109;
            }
        }
        if (w->unk3 < 6) {
            if (D_0024B480[w->unk3] != 0xFF && D_0024B480[w->unk3] != 0) {
                if (D_0062DCC0[0] != 0 && D_0062DCBC[0] - 1 == w->unk3) {
                    w->unk26 = D_005E8208[w->unk3] + 6;
                    w->unk28 = 0x146;
                    w->unk22 = D_005E81F8[w->unk3];
                } else {
                    w->unk26 = f2_D_005E8170[w->unk3][0];
                    w->unk28 = f2_D_005E8172[w->unk3][0];
                    w->unk22 = D_005E81D0[w->unk3];
                    if (w->unk3 == 0) {
                        /* match: the floor read again through a pointer; a plain D_0062DCC0[0] reuses the first load */
                        if (*(u8 *)&D_0062DCC0[0] != 0) {
                            w->unk1 = 0;
                        } else {
                            w->unk1 = 1;
                            ui_draw_set_size(0x12);
                            ui_draw_set_color(0);
                            sprintf(buf, f2_D_005F8E08, D_0062B672[0]);
                            func_00542BF0(D_005E8218[w->unk3], 0x172, 0, buf);
                        }
                    } else {
                        ui_draw_set_size(0x12);
                        ui_draw_set_color(0);
                        if (D_0062DCBC[0] - 1 != w->unk3) {
                            func_00542BF0(D_005E8218[w->unk3], 0x172, 0, func_001C1EC0(D_0024B480[w->unk3]));
                        } else {
                            func_00542BF0(D_005E8218[w->unk3], 0x172, 0, f2_D_005F8E10);
                        }
                    }
                }
            } else {
                w->unk26 = D_005E8208[w->unk3];
                w->unk28 = 0x145;
                w->unk22 = D_005E81E8[w->unk3];
                if (w->unk3 != 0) {
                    ui_draw_set_size(0x12);
                    ui_draw_set_color(0);
                    func_00542BF0(D_005E8218[w->unk3], 0x172, 0, f2_D_005F8E10);
                }
            }
        }
        break;
    }
}

/* Moves the friend marks to their friend's new place in the list and gives new friends a mark.
   @bug: spins for ever when a new friend's place already holds a mark. */
void func_005CBA20(NetF2Friend *list) {
    s32 i;
    s32 j;
    NetF2Friend *f;

    for (i = 0; i < 50; i++) {
        F2Mark *t = &f2_D_006AE420[i];

        if (t->on != 0) {
            j = find_first_fixed_width_name_in_bounded_56_byte_rows(list, 50, t);
            if (j == -1) {
                memset(t, 0, sizeof(F2Mark));
            } else if (i != j) {
                memcpy(&f2_D_006AE420[j], t, sizeof(F2Mark));
                memset(t, 0, sizeof(F2Mark));
            }
        }
    }
    for (i = 0, f = list; i < 50; i++, f++) {
        if (f->id[0] != 0 && func_005CB9A0(f2_D_006AE420, f) == -1) {
            F2Mark *t = &f2_D_006AE420[i];

            s8 *on = &t->on;

            if (*on != 0) {
                for (;;) {
                }
            }
            *on = 1;
            t->unk9 = 0;
            t->frames = 0;
            memcpy(t, f, 8);
        }
    }
}
