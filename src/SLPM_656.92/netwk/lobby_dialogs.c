/* NETWK.BIN, File 2: the steps and drawing tasks of its lobby message dialogs. */
#include "common.h"
#include "mh1/types.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#define NULL 0

extern s8 D_0062E230[];
extern s8 D_0062E23E[], D_0062E23F[], D_0062E240[], D_0062E241[];
extern s32 D_0062EBA0[];
extern char tmp_friend_data[];
extern char **f2_D_005DCED0[];
extern char **D_005DCEC8[], **D_005DCECC[], **D_005DCED4[];
extern u8 ClassInfo_by39[];
extern u8 D_003065A1[];
extern s16 D_0024AB10[4];
typedef struct { u8 unk0[8]; u8 on; u8 unk9; s16 frames; } F2Timer;
extern F2Timer f2_D_006AE420[];

void timeout_counter_reset(void);
void timeout_counter_tick(void);
void clear_and_release_overlay_callback_record(void);
void request_modal_close_by_id_or_all_marker(s32);
void create_modal_callback_for_caller_owned_tagged_text(s32, char *);
void create_predefined_modal_text_callback(s32);
void create_predefined_modal_and_paired_choice_cursor(s32, s16 *);
void request_bank_twelve_sound_by_event_second_entry_candidate(s32);
void func_0055B020(void *);
void func_005D3450();
void func_00542840(NetF2Work *);
void ui_draw_set_size(s32);
void ui_draw_set_color(s32);
void func_00542BF0(s32, s32, s32, char *);
s32 count_contiguous_nonempty_names_in_bounded_56_byte_rows(void *, s32);
s32 input_pressed(s32);
s32 input_pressed_L(void);
s32 input_pressed_R(void);
s32 cursor_nav_byte(s16 *, s32, s32);
s16 charsel_clamp_index(u8, u8);
void func_00543840(s16 *, s32, s32);
void func_00543AC0(s16 *, s16 *, u8, s32, s32);
void roster_set_selected_local(void *, s32);
void roster_selection_confirm_sm(void);
void func_005CE740(NetF2Work *);
void func_005CFAB0(NetF2Work *);
u8 func_005521B0(u16);
u8 func_005522F0(u16);
s8 func_00552330(u16);
void *memset(void *, int, unsigned int);
char *strncpy(char *, const char *, unsigned int);
char *strcpy(char *, const char *);

/* Widget task: draws the two captions under a list while the kind at unk10 is below 2. */
void func_005CCE70(NetWidget *w) {
    u8 *kind = w->unk10;

    switch (w->unk4) {
    case 0:
        w->unk26 = 0xCE;
        w->unk28 = 0x165;
        w->unk1 = 1;
    case 1:
        if (*kind < 2) {
            ui_draw_set_size(0x12);
            ui_draw_set_color(0);
            func_00542BF0(0x2C, 0x168, 0, *D_005DCEC8[0]);
            func_00542BF0(0xE6, 0x168, 0, *D_005DCECC[0]);
            w->unk1 = 1;
        } else {
            w->unk1 = 0;
        }
        break;
    }
}

/* Steps the list of kept lines (8 lines and two commands); returns -2 on cancel, -1 otherwise. */
s32 func_005CD0B0(NetF2Work *w, NetF2Dialog *d) {
    u8 old = d->sel;

    if (cursor_nav_byte(&d->sel, 9, 2) != 0) {
        d->sel = charsel_clamp_index(d->sel, old);
    } else if (input_pressed(0x20) != 0) {
        request_bank_twelve_sound_by_event_second_entry_candidate(1);
        switch (d->sel) {
        case 8:
            func_005CE740(w);
            d->state = 6;
            d->step = 0;
            d->unk3 = 0;
            break;
        case 9:
            func_005CFAB0(w);
            d->state = 5;
            d->step = 0;
            d->unk3 = 0;
            break;
        default:
            d->state++;
            d->unk14 = 1;
            d->timer = 8;
            request_bank_twelve_sound_by_event_second_entry_candidate(1);
            w->edit = w->line[d->sel];
            w->line[d->sel].text[0] = 0;
            break;
        }
    } else if (input_pressed(0x10) != 0) {
        request_bank_twelve_sound_by_event_second_entry_candidate(2);
        return -2;
    }
    return -1;
}

/* Steps the three-way question about the line being edited: back, send it to three targets, or the next state. */
s32 func_005CD330(NetF2Work *w, NetF2Dialog *d) {
    func_00543840(&d->top, 2, 3);
    if (input_pressed_L() != 0) {
        switch (d->top) {
        case 0:
            d->state = 7;
            d->step = 0;
            d->sub = 0;
            break;
        case 1:
            d->state++;
            d->unk14 = 1;
            d->timer = 8;
            request_bank_twelve_sound_by_event_second_entry_candidate(1);
            memset(&w->target[0], 0, sizeof(NetF2Target));
            memset(&w->target[1], 0, sizeof(NetF2Target));
            memset(&w->target[2], 0, sizeof(NetF2Target));
            strcpy(w->target[0].id, w->edit.text + 1);
            strcpy(w->target[0].name, w->edit.text + 9);
            func_005CE740(w);
            break;
        case 2:
            d->state = 8;
            d->step = 0;
            d->sub = 0;
            break;
        }
    } else if (input_pressed_R() != 0) {
        request_bank_twelve_sound_by_event_second_entry_candidate(2);
        d->state = 0;
        d->step = 0;
    }
    return -1;
}

/* Once the request's result (w->unk1044) is in, picks the dialog's next step and sound: 1, 2 or another failure. */
void dialog_result_branch(NetF2Work *w, NetF2Dialog *d) {
    u8 r;

    if (w->unk1044 == 0) {
        timeout_counter_tick();
        return;
    }
    d->sub = 0;
    d->timer = 6;
    request_modal_close_by_id_or_all_marker(0x4C);
    r = w->unk1044;
    if (r == 1) {
        d->step = 4;
        d->sub = 0;
        request_bank_twelve_sound_by_event_second_entry_candidate(5);
    } else if (r == 2) {
        d->step = 5;
        d->sub = 0;
        request_bank_twelve_sound_by_event_second_entry_candidate(4);
    } else {
        d->step = 4;
        d->sub = 3;
        request_bank_twelve_sound_by_event_second_entry_candidate(5);
    }
}

/* The dialog's timed message: waits, shows line 0x14 for 0x88 frames, then leaves; sub 3 shows the result's line. */
void dialog_anim_seq(NetF2Work *w, NetF2Dialog *d) {
    switch (d->sub) {
    case 0:
        d->timer--;
        if (d->timer <= 0) {
            d->sub++;
            d->timer = 0x88;
            create_modal_callback_for_caller_owned_tagged_text(0x14, (char *)w + 0x5E4);
        }
        break;
    case 1:
        if (--d->timer <= 0) {
            d->sub++;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 2:
        d->state = 1;
        d->step = 0;
        d->sub = 0;
        break;
    case 3:
        d->sub = 1;
        d->timer = 0x88;
        create_predefined_modal_text_callback((s8)(w->unk1044 + 0x88));
        break;
    }
}

/* What stands in the way of the lobby chosen (w->cur.cls): 0 nothing, 1 to 4 by its records and D_003065A1. */
s32 func_005D0BE0(NetF2Work *w) {
    u8 n;
    s32 kind;

    w->unk8E4 = 0;
    w->unk8E5 = 0;
    if (ClassInfo_by39[0] != w->cur.cls) {
        n = func_005522F0(w->cur.cls - 1);
        if (n != 0) {
            /* match: tries left is read as *(u8 *)&; with a u8 array or a plain read mwcc drops the second load */
            if ((n & 0xFF) == (u8)D_003131A0[0]) {
                if (*(u8 *)&D_003131A0[1] <= 0) {
                    return 1;
                }
                w->unk8E4 = D_003131A0[0];
                w->unk8E5 = *(u8 *)&D_003131A0[1];
            } else {
                w->unk8E4 = n;
                w->unk8E5 = func_00552330(w->cur.cls - 1);
            }
        }
    }
    kind = (s8)func_005521B0(w->cur.cls - 1);
    if (kind == 2) {
        if (D_003065A1[0] != 2) {
            return D_003065A1[0] != 0 ? 4 : 2;
        }
    } else if (kind == 1) {
        if (D_003065A1[0] == 2) {
            return 3;
        }
    }
    return 0;
}

/* Widget task: places and sizes the frame for dialog line d->sel; a widget with unk3 scrolls it. */
void func_005D0FC0(NetWidget *w) {
    NetF2Dialog *d = w->unk10;

    if (w->unk4 == 0) {
        w->unk4++;
        if (w->unk3 != 0) {
            w->unk24 |= 0x400;
            w->unk2C = 0xFF804000;
            w->unk3A = 1;
        }
    }
    w->unk1 = 1;
    w->unk26 = 0x28;
    switch (d->sel) {
    case 0:
    case 1:
    case 2:
        w->unk22 = 0x101;
        break;
    case 3:
        w->unk26 = 0x100;
        w->unk22 = 0x7B;
        break;
    }
    w->unk28 = D_0024AB10[d->sel];
    if (w->unk3 != 0) {
        w->unk22 = (u16)w->unk22 + 1;
        w->unk42 = 0;
        w->unk44 = 0x40;
        w->unk46 = 0x40;
        w->unk40 = w->unk40 - w->unk3A;
        w->unk40 &= 0x3F;
        w->unk2C = 0xFF804000;
    }
}

/* Widget task: draws the two button captions at the foot of the screen until the screen changes to 4. */
void func_005D10D0(NetWidget *w) {
    if (D_0062E230[0] == 4) {
        clear_and_release_overlay_callback_record();
        return;
    }
    switch (w->unk4) {
    case 0:
        w->unk26 = 0x15E;
        w->unk28 = 0x195;
        w->unk1 = 1;
        w->unk34 = -0x1A;
    case 1:
        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
        func_00542BF0(0x50, 0x198, 2, *f2_D_005DCED0[0]);
        func_00542BF0(0x176, 0x198, 2, *D_005DCED4[0]);
        break;
    }
}

/* Steps the yes/no question about the friend list (up to 0x32 entries); returns 1 when it is cancelled. */
s32 confirm_dialog_member_gate(NetF2Work *w, NetF2Dialog *d) {
    switch (d->step) {
    case 0:
        d->count = count_contiguous_nonempty_names_in_bounded_56_byte_rows(tmp_friend_data, 0x32);
        d->u.choice = 0;
        d->step++;
        create_predefined_modal_and_paired_choice_cursor(-0x51, &d->u.choice);
        break;
    case 1:
        if (input_pressed(0x20) != 0) {
            if (d->u.choice == 0) {
                if (d->count != 0) {
                    d->state = 1;
                    d->step = 0;
                    request_bank_twelve_sound_by_event_second_entry_candidate(1);
                }
            } else {
                d->state = 2;
                d->step = 0;
                request_bank_twelve_sound_by_event_second_entry_candidate(1);
                d->timer = 6;
                request_modal_close_by_id_or_all_marker(0x4C);
            }
        } else if (input_pressed(0x10) != 0) {
            request_bank_twelve_sound_by_event_second_entry_candidate(2);
            return 1;
        } else if (d->count != 0) {
            cursor_nav_byte(&d->u.choice, 1, 2);
        } else {
            d->u.choice = 1;
        }
        break;
    }
    return 0;
}

/* Steps the friend picker: moves the cursor, and on confirm copies the friend's id and name into to. Returns 1
   when the picker is done. */
s32 func_005D1430(NetF2Work *w, NetF2Dialog *d, NetF2Target *to) {
    s32 i;
    s32 m;
    s32 n;

    if (w->unk44F == 0) {
        n = d->count;
        m = n;
        if (m > 7) {
            m = 7;
        }
        for (i = 0; i < m; i++) {
            if (f2_D_006AE420[d->top + i].frames <= 0) {
                roster_set_selected_local(&((NetF2Friend *)tmp_friend_data)[d->top + i], (s8)(d->top + i));
                return 0;
            }
        }
    } else {
        roster_selection_confirm_sm();
        return 0;
    }
    if (n != 0) {
        func_00543AC0(&d->top, &d->sel, n, 7, 0);
    }
    if (input_pressed(0x20) != 0) {
        memset(to, 0, sizeof(NetF2Target));
        strncpy(to->id, ((NetF2Friend *)tmp_friend_data)[d->top + d->sel].id, 8);
        strncpy(to->name, ((NetF2Friend *)tmp_friend_data)[d->top + d->sel].name, 0x10);
        request_bank_twelve_sound_by_event_second_entry_candidate(1);
        memset(w->entry, 0, sizeof(w->entry));
        return 1;
    }
    if (input_pressed(0x10) != 0) {
        request_bank_twelve_sound_by_event_second_entry_candidate(2);
        return 1;
    }
    return 0;
}

/* Screen step: sends request 0x19, waits for it, then starts screen part 2 with a 0x708 frame countdown. */
void func_005D2AC0(NetF2Work *w) {
    switch (w->unk10) {
    case 0:
        timeout_counter_reset();
        w->unk42B = 0x19;
        func_0055B020(func_005D3450);
        w->unk10++;
        break;
    case 1:
        timeout_counter_tick();
        break;
    case 2:
        w->unk13F7 = 0;
        D_0062E23E[0] = 2;
        D_0062EBA0[0] = 0x708;
        D_0062E23F[0] = 0;
        D_0062E240[0] = 0;
        D_0062E241[0] = 0;
        func_00542840(w);
        break;
    }
}
