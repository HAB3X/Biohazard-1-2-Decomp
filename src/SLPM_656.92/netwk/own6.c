/* File 2's own small functions (no File 1 twin), transcribed from its code. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"
#include "mh1/types.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"

extern s8 D_0062E230[];
extern u8 *D_0023BAB8, *D_0023C050;

typedef struct { u8 unk0[8]; s8 on; u8 unk9; s16 frames; } F2Timer;
extern F2Timer f2_D_006AE420[50];

s32 func_005CE760(u8 *, s32);
void request_bank_twelve_sound_by_event_second_entry_candidate(s32);

extern u32 D_0062E210[];
extern u8 f2_D_005F1370[];
void func_00551B90(u32 time, s32 *h, s32 *m, s32 *s);
int sprintf(char *, const char *, ...);
void ui_draw_set_size(s32);
void ui_draw_set_color(s32);
void func_00542BF0(s32, s32, s32, char *);
s32 func_00559550(u16 room, u16 n, u16 *out);
void *memset(void *, int, unsigned int);
extern u8 ClassInfo_by39[], D_0062DCBC[], D_0062DCC0[], f2_D_0062CAE0[], D_0062B670[];
void Lb_mix_init_member(void);
void ui_sound_play_a(s32, s32);
void clear_sixty_four_slot_overlay_callback_pool_and_ui_flags(void);
void func_0034AA60();
void net_action_if_link_ready(s32);
void timeout_counter_reset(void);
void timeout_counter_tick(void);
void func_005596D0(s32, s32, void *);
void func_00544850(NetResult res);
/* File 2's first lobby page (File 1's func_00540820 with ten places): clears the lists, asks for them (request 3),
   then leaves for part 1. */
void func_00543A40(NetFrontWork *w) {
    s32 i;

    switch (w->unkF) {
    case 0:
        Lb_mix_init_member();
        ui_sound_play_a(0, 0xA);
        clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
        memset(w->unk8D0, 0, sizeof(w->unk8D0));
        w->unk8D0[7] = ClassInfo_by39[0] - 1;
        if ((s8)w->unk8D0[7] <= 0) {
            w->unk8D0[7] = 0;
        }
        ClassInfo_by39[0] = 0;
        D_0062DCBC[0] = 0;
        D_0062DCC0[0] = 0;
        memset(f2_D_0062CAE0, 0, 10 * sizeof(NetPlazaInfo));
        memset(D_0062B670, 0, 0x1464);
        for (i = 9; i >= 0; i--) {
            ((NetPlazaInfo *)f2_D_0062CAE0)[i].unkE = 0;
        }
        w->unkF++;
        func_0034AA60();
        net_action_if_link_ready(3);
        w->unk962 = 0;
        break;
    case 1:
        timeout_counter_reset();
        w->unk42B = 3;
        func_005596D0(0, 0xF, func_00544850);
        w->unkF++;
        break;
    case 2:
        timeout_counter_tick();
        break;
    case 3:
        w->unkE = 1;
        w->unkF = 0;
        w->unk10 = 0;
        break;
    }
}

/* A room's two scores, capped at 9999. */
void score_fetch_clamped(u8 room, u16 *score) {
    func_00559550(room, 2, score);
    if (score[0] > 9999) {
        score[0] = 9999;
    }
    if (score[1] > 9999) {
        score[1] = 9999;
    }
}

extern u8 f2_D_0062E234[];
extern s8 D_0062E23E[], D_0062E23F[];
void func_0054F110(u8, u8, u8);
/* Draws entry 5 of the panel: screen 0xE's chosen row while its list is up, else the widget's own row. */
void func_0054E2C0(NetWidget *w) {
    u8 *row = w->unk10;
    u8 table, idx;

    if (D_0062E230[0] == 0xE && D_0062E23E[0] == 3 && D_0062E23F[0] == 1) {
        func_0054F110(w->unk38, 5, f2_D_0062E234[0]);
    } else {
        table = w->unk3;
        if (row == 0) {
            idx = 0;
        } else {
            idx = *row;
        }
        func_0054F110(table, 5, idx);
    }
}

/* Draws the time D_0062E210 holds at the bottom of the screen. */
void clock_widget_cb(void) {
    s32 h, m, s;
    char text[0x80];

    func_00551B90(D_0062E210[0], &h, &m, &s);
    ui_draw_set_size(0x10);
    ui_draw_set_color(0);
    sprintf(text, (char *)f2_D_005F1370, h, m, s);
    func_00542BF0(0x30, 0x194, 2, text);
}

s32 stub_return_zero(void);
void func_0058D720(s32);
void func_0058D730(void);
void func_001A8B70(void);
void f2_func_001A9030(s32);
extern s32 D_0068C61C[];
s32 func_00552470(s32);
u8 *get_record_table_base(s32);
/* 1 when func_00552470 passes any of 10, or tables 0 and 2 differ in the three bytes at 0x258. */
s32 func_005523D0(void) {
    s32 i;
    u8 *a, *b;

    for (i = 0; i < 10; i++) {
        if (func_00552470(i) != 0) {
            return 1;
        }
    }
    a = get_record_table_base(0);
    b = get_record_table_base(2);
    for (i = 0; i < 3; i++) {
        if (*(s8 *)(a + i + 0x258) != *(s8 *)(b + i + 0x258)) {
            return 1;
        }
    }
    return 0;
}

/* Starts or stops the connection by mode: 0 resets, 1 and 2 call f2_func_001A9030. */
s32 net_conn_start_stop(s32 mode) {
    if (stub_return_zero() == 0) {
        switch (mode) {
        case 0:
            func_0058D720(0);
            func_0058D730();
            D_0068C61C[0] = 0;
            func_001A8B70();
            break;
        case 1:
            f2_func_001A9030(0);
            break;
        case 2:
            f2_func_001A9030(1);
            break;
        }
    }
    return 1;
}

/* 1 once bit 15 of the word at D_0023BAB8 + 8 has stayed set for 30 calls. */
s32 func_0058BA30(s16 *frames) {
    s32 r = 0;

    if (*(u32 *)(D_0023BAB8 + 8) & 0x8000) {
        *frames = *frames + 1;
        if (*frames >= 30) {
            r = 1;
        }
    } else {
        *frames = 0;
    }
    return r;
}

static inline void clear_if_set(u16 *p) {
    if (*p != 0) {
        *p = 0;
    }
}

/* Soft keyboard: clears the halfword at 0x30 or 0x2E and the byte at 0x2C. */
void func_005A1410(void) {
    if (D_0023C050[0x33] == 0) {
        if (D_0023C050[0x160] != 0) {
            clear_if_set((u16 *)(D_0023C050 + 0x30));
        } else {
            clear_if_set((u16 *)(D_0023C050 + 0x2E));
        }
    }
    D_0023C050[0x2C] = 0;
    request_bank_twelve_sound_by_event_second_entry_candidate(1);
}

NetWidget *allocate_first_free_overlay_callback_slot(void);
void update_chat_row_marker_visibility_and_geometry(NetWidget *);
/* Makes the chat log's line widgets: 10, 5 or 11 by side. */
void chatlog_spawn_line_objs(s32 side) {
    NetWidget *w;
    s32 i;
    s32 n;

    switch (side) {
    case 0:
        n = 10;
        break;
    case 1:
        n = 5;
        break;
    case 2:
        n = 11;
        break;
    }
    for (i = 0; i < n; i++) {
        w = allocate_first_free_overlay_callback_slot();
        if (w == 0) {
            break;
        }
        w->unk0 = 1;
        w->unk1 = 0;
        w->unk2 = side;
        w->unk3 = i;
        w->unkC = update_chat_row_marker_visibility_and_geometry;
    }
}

void func_005A5D70(void) {
    if (D_0062E230[0] == 6) {
        return;
    }
}

extern u8 D_0062DCC0[];
/* Widget callback: sets up the left or right panel (byte 3). */
void func_005A6CD0(NetWidget *w) {
    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk0 = 1;
        w->unk1 = 1;
    case 1:
        if (w->unk3 == 0) {
            if (D_0062DCC0[0] != 0) {
                w->unk1 = 0;
            } else {
                w->unk1 = 1;
            }
            w->unk22 = 0x10B;
        } else {
            w->unk22 = 0x10C;
        }
        w->unk26 = w->unk3 * 0x68 + 0x18;
        w->unk28 = 0x140;
        break;
    }
}

int strncmp(const char *, const char *, unsigned int);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
extern u8 D_006AE410[];
extern u8 tmp_friend_data[];
s32 count_contiguous_nonempty_names_in_bounded_56_byte_rows(u8 *, s32);
#include "netwk_widget.h"
extern s32 D_003065F4[];
extern s16 f2_D_005E88B0[];  /* 5 a kind */
/* what the widget reads at D_003065F4's 0xC9180 */
typedef struct { u8 unk0[0xC8]; s16 unkC8; s16 unkCA; s16 unkCC; } F2MsgState;
/* Widget callback: picks the line's message (by the state's kind and sub kind) and where it starts. */
void func_005B1930(NetWidget *w) {
    F2MsgState *s = (F2MsgState *)(D_003065F4[0] + 0xC9180);
    s16 msg;

    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk1 = 1;
        w->unk3 = 0;
    case 1:
        if (s->unkCA == 0) {
            msg = *(f2_D_005E88B0 + (s->unkCC + s->unkC8 * 5));
            switch (s->unkC8) {
            case 0:
            case 1:
            case 3:
            case 4:
            case 5:
            case 6:
                w->unk26 = 0x35;
                break;
            case 2:
                if (s->unkCC == 2) {
                    w->unk26 = 0x3A;
                } else {
                    w->unk26 = 0x35;
                }
                break;
            case 7:
                if (s->unkCC == 2) {
                    w->unk26 = 0x31;
                } else {
                    w->unk26 = 0x35;
                }
                break;
            }
        } else {
            msg = 0xCD;
            w->unk26 = 0x3E;
        }
        w->unk28 = 0xE5;
        w->unk22 = msg;
        break;
    }
}

/* Fills the timers from the friend list: each used entry takes its 8 byte name. */
void func_005CB8F0(void) {
    s32 i, n;

    memset(f2_D_006AE420, 0, sizeof(f2_D_006AE420));
    memset(D_006AE410, 0, 0xC);
    n = count_contiguous_nonempty_names_in_bounded_56_byte_rows(tmp_friend_data, 0x32);
    for (i = 0; i < n; i++) {
        f2_D_006AE420[i].on = 1;
        memcpy(&f2_D_006AE420[i], tmp_friend_data + i * 0x30, 8);
    }
}

/* The first of 50 entries of 12 bytes named name (8 bytes), or -1. */
s32 func_005CB9A0(char (*entry)[12], char *name) {
    s32 i;

    for (i = 0; i < 50; i++) {
        if (entry[i][0] != 0 && strncmp(entry[i], name, 8) == 0) {
            return i;
        }
    }
    return -1;
}

/* Counts the 50 running timers of f2_D_006AE420 down to 0. */
void func_005CBB90(void) {
    s32 i;

    for (i = 0; i < 50; i++) {
        if (f2_D_006AE420[i].on != 0 && f2_D_006AE420[i].frames > 0) {
            f2_D_006AE420[i].frames--;
        }
    }
}

extern u8 tmp_friend_data[];
s32 count_contiguous_nonempty_names_in_bounded_56_byte_rows(u8 *, s32);
void clear_sixty_four_slot_overlay_callback_pool_and_ui_flags(void);
void func_005CC920(u8 *step, s32);
void spawn_menu_widgets_from_table(s32, s32, u8 *, s8);
void func_005CBC50(void);
/* First step of sending a member list: counts it, then builds its menu. */
s32 member_list_send_init(u8 *w, u8 *step) {
    step[0]++;
    step[1] = 0;
    *(s16 *)(step + 8) = count_contiguous_nonempty_names_in_bounded_56_byte_rows(tmp_friend_data, 0x32);
    clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
    func_005CC920(step, 0);
    spawn_menu_widgets_from_table(0x23, 0, step, *(s16 *)(step + 8));
    func_005CBC50();
    return -1;
}

void ui_menu_list_build_charsel(u8 *, s32);
void ui_alloc_render_record(u8 *, s32);
void spawn_menu_widgets_from_table(s32, s32, u8 *, s8);
/* Counts step + 4 down, then builds the character select menu and moves on. */
s32 charsel_register_send_step(u8 *w, u8 *step) {
    (*(s16 *)(step + 4))--;
    if (*(s16 *)(step + 4) >= 0) {
        return -1;
    }
    step[0]++;
    step[0x14] = 0;
    ui_menu_list_build_charsel(step, 1);
    ui_alloc_render_record(step, 1);
    *(s16 *)(step + 0xC) = 1;
    spawn_menu_widgets_from_table(9, 1, step + 0xC, 3);
    return -1;
}

extern u8 D_0062EBB0[];
/* Keeps an index of 8 within the list when the cursor moves past an end: 8 or the last entry. */

s32 charsel_clamp_index(u8 idx, u8 cur) {
    if (idx < 8) {
        if (idx < cur) {
            s32 n = D_0062EBB0[0];

            if (n != 0) {
                if ((u8)n - 1 < idx) {
                    return (u8)n - 1;
                }
            } else {
                return 8;
            }
        } else if (cur < idx) {
            s32 n = D_0062EBB0[0];

            if (n != 0 && (u8)n - 1 < idx) {
                return 8;
            }
        }
    }
    return idx;
}

s32 func_005CD4E0(u8 *w, u8 *step) {
    if (func_005CE760(w, 0) != 0) {
        step[0] = 0;
        step[1] = 0;
    }
    return -1;
}

void *memcpy(void *, const void *, unsigned int);
extern u8 ClassInfo_by39[], D_0062DCBC[], D_0062DCC0[];
extern char **D_005DCEE4[], **D_005DCEE8[];
void ui_draw_set_size(s32);
void ui_draw_set_color(s32);
void func_00542BF0(s32, s32, s32, char *);
/* Widget callback: draws two messages along the bottom. */
void func_005CFA10(NetWidget *w) {
    switch (w->unk4) {
    case 0:
        w->unk26 = 0x128;
        w->unk28 = 0x195;
        w->unk1 = 1;
        w->unk34 = -0x1A;
    case 1:
        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
        func_00542BF0(0x3E, 0x198, 2, *D_005DCEE4[0]);
        func_00542BF0(0x140, 0x198, 2, *D_005DCEE8[0]);
        break;
    }
}

/* one of the three entries at w + 0x1252 (0x8A bytes; func_005D0310 appends their names) */
typedef struct {
    u16 unk0;                   /* class, compared with ClassInfo_by39 */
    u16 unk2;                   /* area, with D_0062DCBC */
    u16 unk4;                   /* floor, with D_0062DCC0 */
    u8 unk6;
    u8 unk7;                    /* kind */
    char name[0x82];
} F2ListEntry;
typedef struct { u8 unk0[0x1252]; F2ListEntry entry[3]; } F2ListWork;
/* 1 when the entry picked is of kind 3 and its class, area or floor is not the current one. */
s32 func_005CFED0(u8 *w, u8 *step) {
    s32 n = *(s16 *)(step + 0xA);
    F2ListWork *l = (F2ListWork *)w;
    s32 r = 0;

    if ((s8)step[n + 0x10] > 0) {
        if (l->entry[n].unk7 == 3 && (l->entry[n].unk0 != ClassInfo_by39[0] || l->entry[n].unk2 != D_0062DCBC[0] || l->entry[n].unk4 != D_0062DCC0[0])) {
            r = 1;
        }
    }
    return r;
}

void create_predefined_modal_text_callback(s32);
void *memset(void *, int, unsigned int);
/* Starts fetching the list: empties it and waits 0x10 frames, then moves the page on. */
void roster_fetch_init(u8 *w, u8 *step) {
    switch (step[2]) {
    case 0:
        *(s32 *)(w + 0x13F0) = 0;
        step[2]++;
        *(s16 *)(step + 4) = 0x10;
        create_predefined_modal_text_callback(0x64);
        memset(((F2ListWork *)w)->entry, 0, sizeof(((F2ListWork *)w)->entry));
        break;
    case 1:
        if (--*(s16 *)(step + 4) < 0) {
            step[1]++;
            step[2] = 0;
        }
        break;
    }
}

/* Appends the 0x81 bytes at w + 0x5E4 to the list at w + 0x125A (0x8A bytes an entry, the count at 0x13F0). */
void func_005D0310(u8 *w, u8 *step) {
    memcpy(w + *(s32 *)(w + 0x13F0) * 0x8A + 0x125A, w + 0x5E4, 0x81);
    (*(s32 *)(w + 0x13F0))++;
    step[1] = 1;
    step[2] = 0;
}

void Lb_mix_init_member(void);
void func_005A57D0(void);
void enter_roomlist_screen(s32);

/* Once the countdown at step + 4 ends, leaves for the screen the count at w + 0x104A asks for. */
void func_005D0B60(u8 *w, u8 *step) {
    (*(s16 *)(step + 4))--;
    if (*(s16 *)(step + 4) <= 0) {
        Lb_mix_init_member();
        if (*(u16 *)(w + 0x104A) > 1) {
            *(u16 *)(w + 0x104A) = 0;
            func_005A57D0();
        } else if (*(u16 *)(w + 0x104A) == 0) {
            func_005A57D0();
        } else {
            enter_roomlist_screen(*(u16 *)(w + 0x104C));
        }
    }
}

void func_005D0D90(NetResult res);
void reset_to_frontend_mode_eleven_with_connection_dependent_subphase(NetFrontWork *);
void timeout_counter_reset(void);
void LobbyReq_EnterLevels(u16, u16, s32, void *);
/* Enters the lobby of the three levels at w + 0x1048 and 0x104A (request 0x1F), or leaves when there is none. */
void func_005D0CF0(NetFrontWork *w) {
    u8 *b = (u8 *)w;

    b[0x1044] = 0;
    *(s8 *)(b + 0x9A1) = -1;
    if (*(u16 *)(b + 0x1048) == 0) {
        reset_to_frontend_mode_eleven_with_connection_dependent_subphase(w);
        return;
    }
    timeout_counter_reset();
    b[0x42B] = 0x1F;
    if (*(u16 *)(b + 0x104A) > 1) {
        LobbyReq_EnterLevels(*(u16 *)(b + 0x1048), 0, 0, func_005D0D90);
    } else {
        LobbyReq_EnterLevels(*(u16 *)(b + 0x1048), *(u16 *)(b + 0x104A), 0, func_005D0D90);
    }
}

NetWidget *allocate_first_free_overlay_callback_slot(void);
void func_005D3890(NetWidget *);
void func_005D39F0(NetWidget *);
extern volatile s16 D_0062E234[];  /* match: read again for each member */
extern s16 D_0062E23C[];
extern u8 D_00306645[], D_005FFF42[];
void timeout_counter_reset(void);
void timeout_counter_tick(void);
void func_00822A30(u8 *);
void func_00555FB0(u8 *, s32, void *);
void func_005D2E90(NetResult res);
void cnLBS_RoomEntry(u16, u8 *, void *);
void func_005D2F00(NetResult res);
s32 guard_selected_room_status_and_enter_invalid_room_modal(void);
void func_005D2BA0(void);
void func_0055B020(void *);
void func_005D2F90(NetResult res);
void cnLBS_Read_RoomAllocation(s32, s32, void *);
void func_005D2D10(NetResult res);
typedef struct { u8 unk0[0xC8]; s16 unkC8; s16 unkCA; s16 unkCC; s16 unkCE; } F2RoomMake;

typedef struct { u8 unk0[2]; s8 unk2; s8 unk3; } F2Pick;
/* File 2's room make and enter steps: sends the room's 0xD0 bytes (request 0xD), enters the room (0x11), waits
   for the answer, then asks for the match entry (0x14) and the allocation (9). Steps 1, 3, 6 and 8 wait. */
void func_005D1F00(NetFrontWork *w) {
    F2RoomMake *room;
    s32 n;

    switch (w->unk10) {
    case 0:
        timeout_counter_reset();
        w->unk42B = 0xD;
        room = (F2RoomMake *)((u8 *)w + 0x1C40);
        memset(room, 0, sizeof(F2RoomMake));
        func_00822A30((u8 *)room);
        room->unkC8 = D_0062E23C[0];
        room->unkCA = ((F2Pick *)w->unk18)[D_0062E234[0]].unk2;
        room->unkCC = ((F2Pick *)w->unk18)[D_0062E234[0]].unk3;
        room->unkCE = D_00306645[0];
        func_00555FB0((u8 *)room, sizeof(F2RoomMake), func_005D2E90);
        w->unk10++;
        w->unk456 = 0;
        break;
    case 1:
    case 3:
    case 6:
    case 8:
        timeout_counter_tick();
        break;
    case 2:
        timeout_counter_reset();
        w->unk42B = 0x11;
        w->unk979 = -1;
        cnLBS_RoomEntry((u16)cnLbc_CheckInFloorOrder(2), D_005FFF42, func_005D2F00);
        w->unk10++;
        w->unk974 = 0x708;
        break;
    case 4:
        if (guard_selected_room_status_and_enter_invalid_room_modal() != 0) {
            w->unk10++;
        } else {
            w->unk974--;
            n = w->unk979;
            if (n == 0) {
                func_005D2BA0();
            } else if ((s8)n == 1 || (s8)n == 2) {
                w->unk10++;
            } else if (w->unk974 <= 0) {
                w->unk10++;
            }
        }
        break;
    case 5:
        w->unk10++;
        timeout_counter_reset();
        w->unk42B = 0x14;
        n = cnLbc_CheckInFloorOrder(2);
        n--;
        w->unk97C[n] = 1;
        func_0055B020(func_005D2F90);
        break;
    case 7:
        w->unk10++;
        timeout_counter_reset();
        w->unk42B = 9;
        cnLBS_Read_RoomAllocation(0, 0xB7, func_005D2D10);
        break;
    }
}

/* Makes the room screen's widgets for owner: one, then two numbered ones. */
void room_ui_build_tasks(void *owner) {
    NetWidget *w;
    s32 i;

    w = allocate_first_free_overlay_callback_slot();
    if (w != 0) {
        w->unk0 = 1;
        w->unk1 = 1;
        w->unkC = func_005D3890;
        w->unk22 = 0x121;
        w->unk10 = owner;
        w->unk34 = -0x1F;
        for (i = 0; i < 2; i++) {
            w = allocate_first_free_overlay_callback_slot();
            w->unk0 = 1;
            w->unk1 = 1;
            w->unk2 = i;
            w->unk3 = 0;
            w->unk22 = i + 0xD9;
            w->unkC = func_005D39F0;
            w->unk10 = owner;
            w->unk34 = -0x1F;
        }
    }
}

extern u8 *D_0023C090;
extern char *D_0023C098;
extern s8 D_0024B324, D_0024AEF8;
extern u8 f2_D_0024B328;
extern char D_005F2F68[], D_005F2F70[];
s32 strcmp(const char *, const char *);
s32 func_0056E070(char *, char *);
void func_0056DFE0(void *);
void BsUrlSet(void *, char *);
void SetNextURL(char *);
void func_005783D0(void);

/* The browser's request to open the account page: while File 2's flag is set and the record at D_0023C098 has a
   page address, starts it (the account id first, if it is not the record's own); else puts the window states of the
   account entry up and the page part on 1. */
void func_00565BA0(void) {
    char *url;
    char *id;

    if (D_0024B324 != 0) {
        D_0024AEF8 = 0;
        url = D_0023C098 + 0x11D;
        if (*(u8 *)url != 0) {
            SetNextURL(url);
            id = (char *)D_0023C090 + 0x55D;
            if (*(u8 *)id != 0 && strcmp(id, D_0023C098) != 0) {
                func_0056E070(D_005F2F68, (char *)D_0023C090 + 0x55D);
            } else {
                func_0056E070(D_005F2F68, D_0023C098);
            }
            func_0056E070(D_005F2F70, D_0023C098 + 0x11);
            BsUrlSet(D_0023C08C->unk4F97C, D_0023C098 + 0x11D);
            func_0056DFE0(D_0023C08C->unk4F97C);
            f2_D_0024B328 = 1;
            D_0023C08C->unk68E85 = 3;
            D_0023C090[2] = 4;
            return;
        }
    }
    D_0023C08C->unk60DC4 = 0;
    D_0023C08C->unk68E7E = 4;
    D_0023C08C->unk68E7F = 5;
    D_0023C08C->unk68E82 = 5;
    D_0023C08C->unk68E81 = 5;
    D_0023C08C->unk68E80 = 5;
    D_0023C08C->unk68E83 = 2;
    D_0023C08C->unk68E84 = 3;
    D_0023C08C->unk68E85 = 0xC;
    D_0023C08C->unk68E86 = 3;
    if ((s8)D_0023C090[0x36] == 0) {
        func_005783D0();
    }
    D_0023C090[2] = 1;
}

extern char D_005F16A0[];
char *strncpy(char *, const char *, u32);
s32 strncmp(const char *, const char *, u32);

/* 1 if the keyboard may not take this two-byte character: in modes 0 and 1 a first byte of one of these eleven values,
   in any mode a character spelling D_005F16A0's text. */
s32 func_005556C0(u8 *s) {
    char buf[4];
    s32 r;

    r = 0;
    if (D_0023C050[0x22] == 0 || D_0023C050[0x22] == 1) {
        switch (s[0]) {
        case 0x98:
        case 0x99:
        case 0xA8:
        case 0xB5:
        case 0xB6:
        case 0xB7:
        case 0xB8:
        case 0xB9:
        case 0xE0:
        case 0xE1:
        case 0xF3:
            r = 1;
            break;
        }
    }
    strncpy(buf, (char *)s + 2, 2);
    buf[3] = 0;
    if (strncmp(buf, D_005F16A0, 2) == 0) {
        r = 1;
    }
    return r;
}
