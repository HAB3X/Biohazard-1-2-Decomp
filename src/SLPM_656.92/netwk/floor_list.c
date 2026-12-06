/* NETWK.BIN, File 2: the floor list screen: its steps and widgets. */
#include "common.h"
#include "mh1/types.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#define NULL 0

typedef struct { u16 pos[10][2]; } F2FloorPos;

extern F2FloorPos D_005D4130, D_005D4160, D_005D4190;
extern u8 f2_D_0062CAE0[], D_0062CAEE[];
extern char f2_D_005EC1E0[];
char *func_00552370(s32);
void score_fetch_clamped(u8, u16 *);
int sprintf(char *, const char *, ...);
void ui_draw_set_size(s32);
void ui_draw_set_color(s32);
void func_00542BF0(s32, s32, s32, char *);
extern u8 D_0062DCBC[], D_0062DCC0[];
extern u8 f2_D_0062CAE0[], D_0062B670[];
extern u16 D_0062D87A[];
void *memset(void *, int, unsigned int);
void timeout_counter_reset(void);
void timeout_counter_tick(void);
void func_005596D0(s32, s32, void *);
void func_00544850(NetResult res);
s32 cnLbc_CheckInFloorOrder(s32);
s32 func_00543EE0(NetF2Work *, s32);
void cnLBS_PlazaEntry(u16, void *);
void func_00544990();
void create_modal_callback_for_caller_owned_tagged_text(s32, char *);
s32 input_pressed(s32);
void request_bank_twelve_sound_by_event_second_entry_candidate(s32);
NetWidget *allocate_first_free_overlay_callback_slot(void);
void func_00547640(NetWidget *);
void widget_cb_selection_marquee();
void widget_cb_cursor_slide();
void widget_cb_row_highlight(NetWidget *);
void f2_func_00546C60();
void func_00546DD0();
void func_00546CA0(NetWidget *);
void func_005476F0();
void spawn_clock_widget(void);

/* Screen step: reads the floors (request 3), enters the chosen one (request 1) and shows message 0x14. */
void func_00544640(NetF2Work *w) {
    s32 i;

    switch (w->unkF) {
    case 0:
        D_0062DCBC[0] = 0;
        D_0062DCC0[0] = 0;
        memset(f2_D_0062CAE0, 0, 10 * sizeof(NetPlazaInfo));
        memset(D_0062B670, 0, 0x1464);
        for (i = 9; i >= 0; i--) {
            ((NetPlazaInfo *)f2_D_0062CAE0)[i].unkE = 0;
        }
        timeout_counter_reset();
        w->unk42B = 3;
        func_005596D0(0, 0xF, func_00544850);
        w->unkF++;
        break;
    case 1:
        timeout_counter_tick();
        break;
    case 2:
        w->unk98A = 0;
        switch (func_00543EE0(w, cnLbc_CheckInFloorOrder(0) - 1)) {
        case 0:
            break;
        case 1:
            w->unkF++;
            w->unk10 = 0;
            w->unk11 = 0;
            break;
        case -1:
            w->unkE = 0;
            w->unkF = 0;
            w->unk10 = 0;
            w->unk11 = 0;
            break;
        }
        break;
    case 3:
    case 4:
        timeout_counter_reset();
        w->unk42B = 1;
        cnLBS_PlazaEntry(cnLbc_CheckInFloorOrder(0), func_00544990);
        w->unkF++;
        w->unkF++;
        break;
    case 5:
        timeout_counter_tick();
        break;
    case 6:
        create_modal_callback_for_caller_owned_tagged_text(0x14, w->message);
        w->unkF++;
        w->unk16 = 0x10;
        break;
    case 7:
        if (w->unk16 != 0) {
            w->unk16--;
        } else if (input_pressed(0x30) != 0) {
            request_bank_twelve_sound_by_event_second_entry_candidate(1);
            w->unkE = 0;
            w->unkF = 0;
            w->unk10 = 0;
        }
        break;
    }
}

/* Builds the floor list screen's widgets. */
void screen_build_score_list(void) {
    s32 i;
    NetWidget *t;

    t = allocate_first_free_overlay_callback_slot();
    if (t == NULL) {
        return;
    }
    t->unk0 = 1;
    t->unk1 = 1;
    t->unkC = func_00547640;
    t->unk30 = 1;
    t = allocate_first_free_overlay_callback_slot();
    if (t == NULL) {
        return;
    }
    t->unk0 = 1;
    t->unk1 = 1;
    t->unkC = widget_cb_selection_marquee;
    t->unk30 = 1;
    for (i = 0; i < 2; i++) {
        t = allocate_first_free_overlay_callback_slot();
        if (t == NULL) {
            return;
        }
        t->unk0 = 1;
        t->unk1 = 1;
        t->unkC = widget_cb_cursor_slide;
        t->unk3 = i;
    }
    for (i = 0; i < D_0062D87A[0]; i++) {
        t = allocate_first_free_overlay_callback_slot();
        if (t == NULL) {
            return;
        }
        t->unk0 = 1;
        t->unk1 = 1;
        t->unkC = widget_cb_row_highlight;
        t->unk3 = i;
        t->unk22 = 0x135;
    }
    t = allocate_first_free_overlay_callback_slot();
    if (t == NULL) {
        return;
    }
    t->unk0 = 1;
    t->unk1 = 1;
    t->unkC = f2_func_00546C60;
    for (i = 0; i < D_0062D87A[0]; i++) {
        t = allocate_first_free_overlay_callback_slot();
        if (t == NULL) {
            return;
        }
        t->unk0 = 1;
        t->unk1 = 1;
        t->unkC = func_00546DD0;
        t->unk3 = i;
        t->unk38 = 0;
        if (i < 5) {
            t->unk22 = 0x131;
        } else {
            t->unk22 = 0x132;
        }
    }
    t = allocate_first_free_overlay_callback_slot();
    if (t == NULL) {
        return;
    }
    t->unk0 = 1;
    t->unk1 = 1;
    t->unkC = func_00546CA0;
    t = allocate_first_free_overlay_callback_slot();
    if (t == NULL) {
        return;
    }
    t->unk0 = 1;
    t->unk1 = 1;
    t->unk3 = 1;
    t->unkC = func_00546CA0;
    t = allocate_first_free_overlay_callback_slot();
    if (t == NULL) {
        return;
    }
    t->unk0 = 1;
    t->unk1 = 1;
    t->unk22 = 0x25;
    t->unkC = func_005476F0;
    spawn_clock_widget();
}

/* Widget task of floor row unk3: its name, rank text and the number in it (greyed unless open). */
void func_00546DD0(NetWidget *w) {
    F2FloorPos at = D_005D4130;
    F2FloorPos names = D_005D4160;
    F2FloorPos counts = D_005D4190;
    char buf[0x20];
    u16 n[2];
    s32 total;

    switch (w->unk4) {
    case 0:
        w->unk26 = at.pos[w->unk3][0];
        w->unk28 = at.pos[w->unk3][1];
        w->unk4++;
    case 1:
        if (D_0062CAEE[w->unk3 * 0x15C] != 3) {
            ui_draw_set_color(0xB);
        } else {
            ui_draw_set_color(0);
        }
        ui_draw_set_size(0xE);
        func_00542BF0(names.pos[w->unk3][0], names.pos[w->unk3][1], 0, (char *)((NetPlazaInfo *)f2_D_0062CAE0)[w->unk3].unk18);
        func_00542BF0(names.pos[w->unk3][0], names.pos[w->unk3][1] + 0xE, 0, func_00552370(w->unk3));
        ui_draw_set_size(0xE);
        score_fetch_clamped(w->unk3 + 1, n);
        total = n[0] + n[1];
        if (total > 9999) {
            total = 9999;
        }
        sprintf(buf, f2_D_005EC1E0, total);
        func_00542BF0(counts.pos[w->unk3][0], counts.pos[w->unk3][1], 0, buf);
        ui_draw_set_color(0);
        break;
    }
}
