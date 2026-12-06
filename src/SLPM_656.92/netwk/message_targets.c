/* NETWK.BIN, File 2: the message target dialogs: the name entry's result, the friend picker and its frame. */
#include "common.h"
#include "mh1/types.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#define NULL 0

typedef struct { u8 unk0[8]; u8 on; u8 unk9; s16 frames; } F2Timer;

extern char tmp_friend_data[];
extern F2Timer f2_D_006AE420[];
extern NetF2Target D_006AE3E0;
extern s16 f2_D_005EBF00[];

s32 enter_submachine_dispatch(NetF2Work *, NetF2Target *);
void clear_sixty_four_slot_overlay_callback_pool_and_ui_flags(void);
void func_005CF7E0(NetF2Dialog *, s32);
void func_005D0EF0(NetF2Dialog *, s32);
void ui_alloc_render_record(NetF2Dialog *, s32);
int strcmp(const char *, const char *);
char *strcpy(char *, const char *);
char *strncpy(char *, const char *, unsigned int);
void *memset(void *, int, unsigned int);
void roster_set_selected_local(void *, s32);
void roster_selection_confirm_sm(void);
void func_00543AC0(s16 *, s16 *, u8, s32, s32);
s32 input_pressed(s32);
void request_bank_twelve_sound_by_event_second_entry_candidate(s32);
s32 input_pressed_L(void);
s32 input_pressed_R(void);
void request_modal_close_by_id_or_all_marker(s32);
void create_predefined_modal_text_callback(s32);
extern u8 D_0062DCEA[], D_0062DCEB[];

/* Steps the friend picker of the message screen: confirm takes the friend, 0x10 cancels, 0x200 goes to state 3. */
s32 func_005CC070(NetF2Work *w, NetF2Dialog *d) {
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
    if (d->count != 0 && input_pressed(0x20) != 0) {
        d->state++;
        d->step = 0;
        request_bank_twelve_sound_by_event_second_entry_candidate(1);
        strncpy(w->edit.text + 1, ((NetF2Friend *)tmp_friend_data)[d->top + d->sel].id, 8);
        strncpy(w->edit.text + 9, ((NetF2Friend *)tmp_friend_data)[d->top + d->sel].name, 0x10);
    } else if (input_pressed(0x10) != 0) {
        request_bank_twelve_sound_by_event_second_entry_candidate(2);
        return 1;
    } else if (d->count != 0 && input_pressed(0x200) != 0) {
        d->state = 3;
        d->step = 0;
        d->sub = 0;
        request_bank_twelve_sound_by_event_second_entry_candidate(1);
    }
    return -1;
}

/* Takes the name entry's result: updates the friend names of the targets, or fills the chosen one. */
s32 func_005CF030(NetF2Work *w, NetF2Dialog *d) {
    s32 i;
    s32 found;

    if (enter_submachine_dispatch(w, &D_006AE3E0) != 0) {
        clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
        func_005CF7E0(d, 0);
        ui_alloc_render_record(d, 2);
        d->state = 1;
        d->step = 0;
        d->sub = 0;
        for (i = 0, found = 0; i < 3; i++) {
            if (strcmp(D_006AE3E0.id, w->target[i].id) == 0) {
                if (strcmp(D_006AE3E0.name, w->target[i].name) != 0) {
                    strcpy(w->target[i].name, D_006AE3E0.name);
                }
                found = 1;
            }
        }
        if (D_006AE3E0.id[0] == 0) {
            memset(w->target[d->sel].id, 0, 8);
            memset(w->target[d->sel].name, 0, 0x14);
        }
        if (found == 0) {
            strcpy(w->target[d->sel].id, D_006AE3E0.id);
            strcpy(w->target[d->sel].name, D_006AE3E0.name);
        }
    }
    return 0;
}

/* Widget task: places and sizes the frame for dialog line d->sel (3 is greyed). */
void func_005CF8B0(NetWidget *w) {
    NetF2Dialog *d = w->unk10;

    if (w->unk4 == 0) {
        w->unk4++;
        if (w->unk3 != 0 && d->sel != 3) {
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
        w->unk22 = 0x103;
        break;
    case 4:
        w->unk26 = 0x100;
        w->unk22 = 0x7B;
        break;
    }
    w->unk28 = f2_D_005EBF00[d->sel];
    if (w->unk3 != 0) {
        if (d->sel != 3) {
            w->unk22 = (u16)w->unk22 + 1;
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->unk40 = w->unk40 - w->unk3A;
            w->unk40 &= 0x3F;
            w->unk2C = 0xFF804000;
        } else {
            w->unk2C = 0x32003CFF;
            w->unk22 = 0x89;
        }
    }
}

/* As func_005CF030, for the file fetch screen's targets. */
s32 func_005D0380(NetF2Work *w, NetF2Dialog *d) {
    s32 i;
    s32 found;

    if (enter_submachine_dispatch(w, &D_006AE3E0) != 0) {
        d->state = 1;
        d->step = 0;
        d->sub = 0;
        clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
        func_005D0EF0(d, 0);
        ui_alloc_render_record(d, 3);
        ui_alloc_render_record(d, 4);
        for (i = 0, found = 0; i < 3; i++) {
            if (strcmp(D_006AE3E0.id, w->target[i].id) == 0) {
                if (strcmp(D_006AE3E0.name, w->target[i].name) != 0) {
                    strcpy(w->target[i].name, D_006AE3E0.name);
                }
                found = 1;
            }
        }
        if (D_006AE3E0.id[0] == 0) {
            memset(w->target[d->sel].id, 0, 8);
            memset(w->target[d->sel].name, 0, 0x14);
        }
        if (found == 0) {
            strcpy(w->target[d->sel].id, D_006AE3E0.id);
            strcpy(w->target[d->sel].name, D_006AE3E0.name);
        }
    }
    return 0;
}

/* Steps the yes/no choice of a name entry by pad or keyboard; yes waits 8 frames and shows message 0x34. */
void name_entry_kbd_menu3(NetF2Work *w, NetF2Dialog *d) {
    switch (d->sub) {
    case 0:
        if (input_pressed(0x40004) != 0 || D_0062DCEA[0] == 0x50 || (D_0062DCEA[0] == 0x2B && (D_0062DCEB[0] & 0x22))) {
            if (w->unk43C != 0) {
                request_bank_twelve_sound_by_event_second_entry_candidate(0);
            }
            w->unk43C = 0;
        } else if (input_pressed(0x80008) != 0 || D_0062DCEA[0] == 0x4F || D_0062DCEA[0] == 0x2B) {
            if (w->unk43C == 0) {
                request_bank_twelve_sound_by_event_second_entry_candidate(0);
            }
            w->unk43C = 1;
        } else if (input_pressed_L() != 0) {
            if (w->unk43C == 0) {
                d->sub++;
                w->unk43F = 1;
                d->timer = 8;
                request_bank_twelve_sound_by_event_second_entry_candidate(1);
                request_modal_close_by_id_or_all_marker(0x4C);
                w->unk45A = 0;
            } else {
                d->state = 1;
                d->step = 0;
                d->sub = 0;
                request_bank_twelve_sound_by_event_second_entry_candidate(2);
                request_modal_close_by_id_or_all_marker(0x4C);
            }
        } else if (input_pressed_R() != 0) {
            if (w->unk43C == 0) {
                request_bank_twelve_sound_by_event_second_entry_candidate(2);
            }
            w->unk43C = 1;
        }
        break;
    case 1:
        d->timer--;
        if (d->timer <= 0) {
            d->step++;
            d->sub = 0;
            d->timer = 0x2E;
            create_predefined_modal_text_callback(0x34);
        }
        break;
    }
}
