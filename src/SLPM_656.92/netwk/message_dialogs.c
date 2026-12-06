/* NETWK.BIN, File 2: the steps of its message send and file fetch dialogs, and the widgets of their lists. */
#include "common.h"
#include "mh1/types.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_f2.h"

extern u8 D_0062E65B[], D_0062EE34[], D_0062EE3F[];
extern s8 f2_D_0062E23F[];
extern u8 D_006AE410[];
extern u16 D_006AE418[], D_006AE41A[];
typedef struct { u8 on; u8 unk1[0xB]; } F2TimerMark;
typedef struct { s16 frames; u8 unk2[0xA]; } F2TimerFrames;
extern F2TimerMark D_006AE429[];
extern F2TimerFrames D_006AE42A[];
typedef struct { u8 step; u8 unk1[3]; s32 timer; } F2SendState;
extern F2SendState D_006AE400[];
extern NetF2Dialog D_005FE640[];
extern s16 D_005EBAEC[], D_005EBAF0[];

void timeout_counter_reset(void);
void func_0055F620(u8 *, void *);
void f2_func_005CBE00();
s32 member_list_send_init(NetF2Work *, NetF2Dialog *);
s32 func_005CC070(NetF2Work *, NetF2Dialog *);
s32 func_005CC250(NetF2Work *, NetF2Dialog *);
s32 func_005CC360(NetF2Work *, NetF2Dialog *);
s32 func_005CC7E0(NetF2Work *, NetF2Dialog *);
s32 func_005CC8A0(NetF2Work *, NetF2Dialog *);
s32 func_005CC8E0(NetF2Work *, NetF2Dialog *);
void spawn_menu_widgets_from_table(s32, s32, void *, s8);
s32 cursor_nav_byte(void *, s32, s32);
s32 input_pressed(s32);
void request_bank_twelve_sound_by_event_second_entry_candidate(s32);
void request_modal_close_by_id_or_all_marker(s32);
void create_predefined_modal_and_paired_choice_cursor(s32, void *);
void LobbyReq_DlFileInfo(char *, void *);
void func_005D0E40();
void func_00542E70(void);
void clear_sixty_four_slot_overlay_callback_pool_and_ui_flags(void);
void func_005D0EF0(NetF2Dialog *, s32);
void ui_alloc_render_record(NetF2Dialog *, s32);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);

/* Sends the message to the friend named in D_006AE410 (request 0x24) once f2_D_0062E23F is set, and marks the friend's
   row by the answer. */
void roster_selection_confirm_sm(void) {
    F2SendState *st = D_006AE400;

    switch (st->step) {
    case 0:
        if (f2_D_0062E23F[0] != 0) {
            st->step = 1;
        }
        break;
    case 1:
        timeout_counter_reset();
        st->step = 2;
        st->timer = 0x708;
        D_0062E65B[0] = 0x24;
        D_0062EE34[0] = 0;
        func_0055F620(D_006AE410, f2_func_005CBE00);
        break;
    case 2:
        if (D_0062EE34[0] == 1) {
            D_006AE41A[0] = 2;
            D_006AE42A[D_006AE418[0]].frames = 0x1518;
            D_006AE429[D_006AE418[0]].on = 2;
            st->step = 0;
            f2_D_0062E23F[0] = 0;
        } else if (D_0062EE34[0] == 2) {
            D_006AE41A[0] = D_0062EE3F[0];
            D_006AE42A[D_006AE418[0]].frames = 0x1518;
            if (D_006AE41A[0] == 0) {
                D_006AE429[D_006AE418[0]].on = 1;
            } else {
                D_006AE429[D_006AE418[0]].on = 3;
            }
            st->step = 0;
            f2_D_0062E23F[0] = 0;
        }
        break;
    }
}

/* Runs the member list's message dialog (request 0x23's task): the step in D_005FE640 picks the part; a part that
   returns 1 closes it. */
void member_op23_task_dispatch(NetFrontWork *w) {
    s32 r;
    NetF2Dialog *d;

    switch (w->unkE) {
    case 0:
        w->unkE++;
        memset(D_005FE640, 0, sizeof(NetF2Dialog));
    case 1:
        d = D_005FE640;
        switch (D_005FE640[0].state) {
        case 0:
            r = member_list_send_init((NetF2Work *)w, d);
            break;
        case 1:
            r = func_005CC070((NetF2Work *)w, d);
            break;
        case 2:
            r = func_005CC250((NetF2Work *)w, d);
            break;
        case 3:
            r = func_005CC360((NetF2Work *)w, d);
            break;
        case 4:
            r = func_005CC7E0((NetF2Work *)w, d);
            break;
        case 5:
            r = func_005CC8A0((NetF2Work *)w, d);
            break;
        case 6:
            r = func_005CC8E0((NetF2Work *)w, d);
            break;
        }
        switch (r) {
        case 0:
            break;
        case -1:
            break;
        case 1:
            w->unk1 = 0;
            w->unkE = 0;
            w->unkF = 0;
            w->unk10 = 0;
            w->unk11 = 0;
            break;
        }
        break;
    }
}

/* Dialog part: the menu from table 0x11; confirm goes on after 8 frames (part 4), cancel goes back to part 0. */
s32 func_005CC250(NetF2Work *w, NetF2Dialog *d) {
    switch (d->step) {
    case 0:
        spawn_menu_widgets_from_table(0x11, 0, d->unkE, *(s8 *)&d->count);
        d->step++;
        break;
    case 1:
        cursor_nav_byte(d->unkE, 1, 3);
        if (input_pressed(0x20) != 0) {
            d->step++;
            d->timer = 8;
            request_bank_twelve_sound_by_event_second_entry_candidate(1);
        } else if (input_pressed(0x10) != 0) {
            d->state = 0;
            d->step = 0;
            w->unk443 = 1;
            request_bank_twelve_sound_by_event_second_entry_candidate(2);
        }
        break;
    case 2:
        d->timer--;
        if (d->timer < 0) {
            d->state = 4;
            d->step = 0;
        }
        break;
    }
    return -1;
}

/* Widget task of the dialog's list: widgets 0 and 1 mark the chosen line (1 scrolls it), the others are its lines,
   hidden past the end or under the mark. */
void f2_func_005CCD20(NetWidget *w) {
    NetF2Dialog *d = w->unk10;

    if (d->count != 0) {
        switch (w->unk3) {
        case 0:
            w->unk28 = D_005EBAF0[d->sel];
            w->unk1 = 1;
            break;
        case 1:
            if (w->unk4 == 0) {
                w->unk24 |= 0x400;
                w->unk2C = 0xFF804000;
                w->unk3A = 1;
                w->unk4++;
            }
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->unk40 = w->unk40 - w->unk3A;
            w->unk40 &= 0x3F;
            w->unk28 = D_005EBAF0[d->sel];
            w->unk1 = 1;
            break;
        default:
            w->unk28 = D_005EBAEC[w->unk3];
            if (w->unk3 - 2 == d->sel) {
                w->unk1 = 0;
            } else {
                w->unk1 = 1;
            }
            if (w->unk3 - 2 >= d->count) {
                w->unk1 = 0;
            }
            break;
        }
        w->unk26 = 0x28;
        w->unk42 = 0;
    } else {
        w->unk1 = 0;
    }
}

/* Starts the file fetch dialog: clears the chosen and kept lobbies, asks for the screen's records and moves on. */
s32 f2_func_005CFBF0(NetF2Work *w, NetF2Dialog *d) {
    memset(&w->cur, 0, 0x1252 - 0x1048);
    memset(w->entry, 0, sizeof(w->entry));
    func_00542E70();
    clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
    func_005D0EF0(d, 0);
    ui_alloc_render_record(d, 3);
    ui_alloc_render_record(d, 4);
    d->u.mark[0] = 0;
    d->u.mark[1] = 0;
    d->u.mark[2] = 0;
    d->state++;
    return 0;
}

/* File fetch step: requests the next kept target's file (request 0x1E), then marks its row by the result. */
void func_005D0090(NetF2Work *w, NetF2Dialog *d) {
    switch (d->sub) {
    case 0:
        w->unk1044 = 0;
        for (;;) {
            if (w->unk13F0 > 2) {
                d->state = 1;
                d->step = 0;
                d->sub = 0;
                request_bank_twelve_sound_by_event_second_entry_candidate(4);
                return;
            }
            if (w->target[w->unk13F0].id[0] != 0) {
                break;
            }
            w->unk13F0++;
        }
        d->sub = 1;
        timeout_counter_reset();
        w->unk42B = 0x1E;
        LobbyReq_DlFileInfo(w->target[w->unk13F0].id, func_005D0E40);
        break;
    case 1:
        if (w->unk1044 != 0) {
            d->sub = 0;
            d->timer = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
            if (w->unk1044 == 1) {
                d->step = 3;
                d->u.mark[w->unk13F0] = -1;
            } else {
                d->step = 2;
                d->u.mark[w->unk13F0] = 1;
            }
        }
        break;
    }
}

/* Keeps the fetched lobby as entry unk13F0 and goes back to the next target. */
void func_005D01E0(NetF2Work *w, NetF2Dialog *d) {
    w->entry[w->unk13F0].cls = w->cur.cls;
    w->entry[w->unk13F0].area = w->cur.area;
    w->entry[w->unk13F0].floor = w->cur.floor;
    w->entry[w->unk13F0].unk6 = w->cur.unk6;
    w->entry[w->unk13F0].kind = w->cur.kind;
    memcpy(w->entry[w->unk13F0].name, w->cur.name, 0x81);
    w->unk13F0++;
    d->step = 1;
    d->sub = 0;
}

/* Takes the picked entry back as the chosen lobby with its target, and asks the yes/no question. */
void func_005D05E0(NetF2Work *w, NetF2Dialog *d) {
    w->cur.cls = w->entry[d->sel].cls;
    w->cur.area = w->entry[d->sel].area;
    w->cur.floor = w->entry[d->sel].floor;
    w->cur.unk6 = w->entry[d->sel].unk6;
    w->cur.kind = w->entry[d->sel].kind;
    memcpy(w->cur.name, w->entry[d->sel].name, 0x81);
    memcpy(w->edit.text + 1, w->target[d->sel].id, 8);
    memcpy(w->edit.text + 9, w->target[d->sel].name, 0x10);
    w->unk43C = 1;
    w->unk43F = 0;
    create_predefined_modal_and_paired_choice_cursor(-0x50, &w->unk43C);
    d->step++;
    d->sub = 0;
}
