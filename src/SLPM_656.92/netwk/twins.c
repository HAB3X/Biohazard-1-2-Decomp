/* NETWK.BIN, File 2: functions only File 2 has whose code is that of a shared (File 1) function with other symbols
   or constants. */
#include "mh1/lbnet_proto.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_f2.h"

extern s8 D_0062E230[];
extern u8 D_0062E7F8[];
extern s8 D_0062E64A[];
extern s8 f2_D_0062E24B[];
extern u8 D_005FE670[];
extern u8 f2_D_005FE688[];
extern u8 D_00696DD0[];
extern u8 D_006AE400[];
extern u8 *D_0023C090;
int __cnetSub_Set_BgProcess();
int func_0055F710(int);

extern u8 D_0062E65B[];
extern s8 D_0062E23F[], D_0062E240[], D_0062E241[], D_0062E242[];
void initialize_third_level_room_frontend_and_clear_thirty_rows(void);
/* Request 1's answer: on success goes on, else shows the server's message on screen part 6. */
void func_00544990(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == 1) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            initialize_third_level_room_frontend_and_clear_thirty_rows();
        } else {
            D_0062E23F[0] = 6;
            D_0062E240[0] = 0;
            D_0062E241[0] = 0;
            D_0062E242[0] = 0;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

/* latch_mode_three_event_once_and_decode_text (online_front_end_small.c) with another flag. */
void func_0054CF30(CNET_RES res) {
    if (D_0062E230[0] != 6 && D_0062E230[0] == 2 && f2_D_0062E24B[0] == 0) {
        f2_D_0062E24B[0] = 1;
        cnLBS_Get_ServerMessage(D_0062E7F8);
    }
}

extern u32 f2_D_00671A20[], f2_D_00671A24[];
void __cnet_Recv_ServerMessage(void);
extern u8 f2_D_006354A0[];
s32 func_005523D0(void);
/* On a server message, resets the message box and shows it. */
void func_0054D550(NetResult res) {
    if (func_005523D0() != 0) {
        memset(f2_D_006354A0, 0, 0xC);
        f2_D_006354A0[0] = 1;
        cnLBS_Get_ServerMessage(D_0062E7F8);
    }
}

/* one downloadable file as File 2's list gives it: the size, and where it comes from (floats to the copy, as
   in File 1's ObDlRow) */
typedef struct { f32 f0, f1, f2; } F2DlRow;
extern F2DlRow f2_D_005FF660[];
/* the front work, as far as the fetched files' addresses */
typedef struct { u8 unk0[0x8E8]; u8 *file[8]; } F2FrontFiles;
extern s32 D_003065F4[];
extern s8 D_0062E230[], D_0062E23F[], D_0062E240[];
s32 cnLBS_Get_FileDownloadInfo();
int memcpy();           /* declared this way: the original loads the source before the length */
/* The download list's reply (File 1's func_0054E7A0 for several files): fetches each one after the other from
   D_003065F4's buffer, 64 byte aligned, keeping where each went. */
void func_0054D890(NetResult res) {
    u8 count;
    F2DlRow *rows;
    u8 *p;
    s32 i;

    if (D_0062E230[0] != 6) {
        if (res.val == 0) {
            cnLBS_Get_FileDownloadInfo(&count, &rows);
            for (i = 0; i < count; i++) {
                f2_D_005FF660[i] = *rows;
                rows++;
            }
            memset((u8 *)D_003065F4[0], 0, 0x2100);
            p = (u8 *)D_003065F4[0];
            for (i = 0; i < count; i++) {
                memcpy(p, *(void **)&f2_D_005FF660[i].f2, *(s32 *)&f2_D_005FF660[i].f0);
                ((F2FrontFiles *)D_0062E230)->file[i] = p;
                p = (u8 *)(((s32)p + *(s32 *)&f2_D_005FF660[i].f0 + 0x3F) & -0x40);
            }
            D_0062E240[0] = 0;
            D_0062E23F[0]++;
        } else if (res.val == -1) {
            D_0062E240[0] = 0;
            D_0062E23F[0]++;
        }
    }
}

/* Server notice (event 0xC): reads its two words, or reports the server's message. */
void func_005576C0(void) {
    CNET_RES res;

    if (CnetSys_w.burst[0].state != 0) {
        if (CnetSys_w.rres == 0) {
            GetRecvData32(f2_D_00671A24, GetRecvData32(f2_D_00671A20, recv_work));
            res.val = 0;
            res.id = 0xC;
            CnetSys_w.burst[0].cb(res, &res);
            return;
        }
        __cnet_Recv_ServerMessage();
        _cnetEvent_JumpCallBack(2, 0);
    }
}

void f2_func_0055E350(u16 n, u16 *id, u16 *vals) {
    int r = GetRecvData16(id, recv_work);
    s32 i;

    for (i = 0; i < n; i++) {
        r = GetRecvData16(vals, r);
        vals++;
    }
}

/* func_0055FA80 (cnlbsg.c) sending func_0055F710's command. */
int func_0055F620(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = func_0055F710(arg0);
        return slot;
    }
    return -1;
}

/* BsPoster04_PostData4 (lb_z50.c): the browser's next step. */
void f2_func_00561710(void) {
    D_0023C090[2]++;
}

extern u8 D_005FE640[];
void func_005A42B0(u8 *step);
s32 func_005A43A0(u8 *step);
/* The player list screen's task: runs the step D_005FE640 selects. */
s32 playerlist_ui_dispatch(void) {
    u8 *step = D_005FE640;

    switch (D_005FE640[0]) {
    case 0:
        func_005A42B0(step);
        break;
    case 1:
        return func_005A43A0(step);
    }
    return 0;
}

/* enable_static_chat_member_row_visual_on_initial_or_active_state (online_results_and_rankings_small.c). */
void func_005A4A20(u8 *o) {
    s8 k = o[4];

    switch (k) {
    case 0:
        o[4] = k + 1;
    case 1:
        o[1] = 1;
        break;
    case 2:
        break;
    }
}

extern u8 D_0062DCBC[];
void func_005A64E0(NetResult res);
void timeout_counter_reset(void);
void timeout_counter_tick(void);
/* Leaves the room's screen: asks for lobby entry again (request 5). */
void room_leave_confirm_send(NetFrontWork *w) {
    switch (w->unkF) {
    case 0:
        D_0062DCBC[0] = 1;
        timeout_counter_reset();
        w->unk42B = 5;
        cnLBS_LobbyEntry((u16)cnLbc_CheckInFloorOrder(1), func_005A64E0);
        break;
    case 1:
        timeout_counter_tick();
        break;
    }
}

/* func_005BDD00 (online_results_and_rankings_small.c) with another table. */
void func_005B6620(void) {
    D_0062E64A[0] = 10;
    memset(D_00696DD0, 0, 0xC);
}


/* func_00542E90 (online_front_end_small.c), three more tables. */
void func_005CBC50(void) {
    memset(D_006AE400, 0, 0xC);
}

extern u8 D_005FE658[];
s32 charsel_task_init(u8 *w, u8 *step);
s32 func_005CD0B0(u8 *w, u8 *step);
s32 charsel_register_send_step(u8 *w, u8 *step);
s32 func_005CD330(u8 *w, u8 *step);
s32 charsel_step_wait_dispatch_to2(u8 *w, s8 *step);
s32 func_005CD4A0(u8 *w, u8 *step);
s32 func_005CD4E0(u8 *w, u8 *step);
s32 room_password_entry_sm(u8 *w, u8 *step);
s32 room_join_by_name_sm(u8 *w, u8 *step);
#pragma push
#pragma opt_propagation off /* match: keeps the step pointer in a register */
/* The character select room's task: runs the step D_005FE658 selects. */
s32 charsel_room_task_dispatch(u8 *w) {
    u8 *step = D_005FE658;
    s32 r = 0;

    switch (step[0]) {
    case 0:
        r = charsel_task_init(w, step);
        break;
    case 1:
        r = func_005CD0B0(w, step);
        break;
    case 2:
        r = charsel_register_send_step(w, step);
        break;
    case 3:
        r = func_005CD330(w, step);
        break;
    case 4:
        r = charsel_step_wait_dispatch_to2(w, (s8 *)step);
        break;
    case 5:
        r = func_005CD4A0(w, step);
        break;
    case 6:
        r = func_005CD4E0(w, step);
        break;
    case 7:
        r = room_password_entry_sm(w, step);
        break;
    case 8:
        r = room_join_by_name_sm(w, step);
        break;
    }
    return r;
}
#pragma pop

void func_005CE740(void) {
    memset(D_005FE670, 0, 0x18);
}

extern u8 D_005FE670[];
s32 menu_enter_state0(u8 *w, u8 *step);
s32 func_005CE850(u8 *w, u8 *step);
s32 name_entry_kbd_menu(u8 *w, u8 *step);
s32 func_005CEF30(u8 *w, u8 *step);
s32 func_005CF030(u8 *w, u8 *step);
s32 name_entry_kbd_menu2(u8 *w, u8 *step);
#pragma push
#pragma opt_propagation off /* match: keeps the step pointer in a register */
/* The name entry menu: runs the step D_005FE670 selects. */
s32 func_005CE760(u8 *w, s32 unk) {
    u8 *step = D_005FE670;
    s32 r = 0;

    switch (step[0]) {
    case 0:
        r = menu_enter_state0(w, step);
        break;
    case 1:
        r = func_005CE850(w, step);
        break;
    case 2:
        r = name_entry_kbd_menu(w, step);
        break;
    case 3:
        r = func_005CEF30(w, step);
        break;
    case 4:
        r = func_005CF030(w, step);
        break;
    case 5:
        r = name_entry_kbd_menu2(w, step);
        break;
    }
    return r;
}
#pragma pop

void func_005CFAB0(void) {
    memset(f2_D_005FE688, 0, 0x18);
}

extern u8 *D_0023C0A8;                        /* the parser's work */
s32 get_tag_in_parameter();

/* The same code as tagAct_714 (File 1), reading into 0x1328 of the parser's work. */
s32 func_00580B00(void *tag) {
    get_tag_in_parameter(tag, D_0023C0A8 + 0x1328, 0x100);
    return 0;
}

/* As func_00580B00, 16 bytes into 0x2C3. */
s32 func_00581560(void *tag) {
    get_tag_in_parameter(tag, D_0023C0A8 + 0x2C3, 0x10);
    return 0;
}

void func_005B2AD0();
void func_005B3B30();
void func_005B31B0();
void func_005B2C10();
void room_subpage_enter_timed();

/* The same code as dispatch_session_handoff_five_main_phases (online_results_and_rankings_small.c), File 2's symbols. */
void room_subpage_dispatcher(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        func_005B2AD0(o);
        break;
    case 1:
        room_subpage_enter_timed(o);
        break;
    case 2:
        func_005B2C10(o);
        break;
    case 3:
        func_005B31B0(o);
        break;
    case 4:
        func_005B3B30(o);
        break;
    }
}

void func_7D67E0(void);
void func_7D6830(s32, s32, s32, u8 *, u8 *);
extern s16 D_008B90A8[];
extern s8 D_008B90AA[], D_008B90A7[], D_008B90AB[];

extern u16 D_0064C6DC[], D_0064C6DE[], D_00638E5C[];
extern u8 D_0064C6E0[];
void __cnet_SendReq_EchoPacket();
void __cnet_SendSet_FirstData();
void func_00557770(void);

/* The same steps as _cnet_RecvFromLbs_AnswerEchoPacket (cnlbse_mh1.c) over File 2's work, then func_00557770. */
void func_00555E20(void) {
    s32 t = (D_0064C6DC[0] * 0x10) & 0xFFFF;

    D_0064C6DE[0] += t;
    D_0064C6E0[0]++;
    if (D_0064C6E0[0] < 4) {
        __cnet_SendReq_EchoPacket(t);
        return;
    }
    D_00638E5C[0] = (u32)D_0064C6DE[0] >> 2;
    __cnet_SendSet_FirstData(t);
    func_00557770();
}

extern u8 D_0062E65B[];
extern s8 D_0062E23E[], D_0062E23F[], D_0062E240[], D_0062E241[];
void enter_roomlist_screen(s32);
void enter_screen_mode(s32);
void request_modal_close_by_id_or_all_marker(s32);

/* The same steps as func_005B4150 (online_results_and_rankings_short.c) for request 5. */
void func_005A64E0(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == 5) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            enter_roomlist_screen(0);
        } else {
            D_0062E23E[0] = 0;
            D_0062E23F[0] = 0;
            D_0062E240[0] = 0;
            D_0062E241[0] = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
    }
}

/* The answer to request 0x14: moves on a step, or shows screen mode 4 on failure. */
void func_005AAA40(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == 0x14) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062E240[0]++;
        } else {
            enter_screen_mode(4);
        }
    }
}

s32 func_00542890();
void func_005B1B40(u8 *);
s32 func_005CFB40(u8 *);
void func_005CFAD0(u8 *, s32);
void func_005ADF40(u8 *);

/* The lobby page: the sub-page o[1] selects, then the row cursor while o + 0x43A is set. */
void lobby_page_dispatcher(u8 *o) {
    if (func_00542890(o) == 0) {
        switch ((s8)o[1]) {
        case 0:
            room_subpage_dispatcher(o);
            break;
        case 1:
            func_005B1B40(o);
            break;
        case 2:
            if (func_005CFB40(o) != 0) {
                func_005CFAD0(o, 1);
            }
            break;
        }
        if (*(s16 *)(o + 0x43A) != 0) {
            func_005ADF40(o);
        }
    }
}

extern s8 D_0062E64B[];
extern s32 D_00313814[];
extern u8 D_0024B38C;
void draw_status_sprite_three_passes_after_frame_drain_candidate(void);
void func_001B4750(void);
void set_active_font_control_word_a0_candidate(s32);
s32 load_lobby_dictionary_into_workspace(void);
void func_0059A740(s32, void *);
void func_005BE050(u8 *);

/* Two steps: loads the front end's assets (as func_00540240 does), then sets the count at 0x550 to 0xE10. */
void func_005433F0(void) {
    u8 *w = (u8 *)D_0062E230;
    s32 assets;

    switch (D_0062E64B[0]) {
    case 0:
        draw_status_sprite_three_passes_after_frame_drain_candidate();
        func_001B4750();
        set_active_font_control_word_a0_candidate(1);
        ((s8 *)w)[0x41B]++;
        break;
    case 1:
        draw_status_sprite_three_passes_after_frame_drain_candidate();
        assets = load_lobby_dictionary_into_workspace();
        if (assets != 0) {
            func_0059A740(D_00313814[0] + 0x32100, (void *)assets);
        } else {
            func_0059A740(0, 0);
        }
        w[0x41A] = 1;
        w[0x41B] = 0;
        *(s32 *)(w + 0x550) = 0xE10;
        func_005BE050(w + 0x554);
        D_0024B38C = 0;
        break;
    }
}

extern u8 *D_005E8B98[];
extern s16 D_005E8BA8[][2];
void clear_sixty_four_slot_overlay_callback_pool_and_ui_flags(void);
void *alloc_menu_widget_obj(u8 *);
void spawn_room_header_widget(s32);
void enable_special_black_overlay_pass(void);

/* The same steps as func_005BFC60 (online_results_and_rankings_small.c); the header is always kind + 0x16. */
void func_005B82D0(s32 unused, s32 kind) {
    u8 *entry;
    u8 *w;
    s32 place;

    clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
    for (entry = D_005E8B98[kind]; *(s16 *)entry >= 0; entry += 0xC) {
        w = alloc_menu_widget_obj(entry);
        if (w == 0) {
            return;
        }
        w[2] = kind;
        place = *(s16 *)(entry + 2);
        if ((place & 0x80) == 0) {
            *(s16 *)(w + 0x26) = D_005E8BA8[place][0];
            *(s16 *)(w + 0x28) = D_005E8BA8[*(s16 *)(entry + 2)][1];
        } else {
            w[0x38] = place & 0x7F;
        }
    }
    spawn_room_header_widget(kind + 0x16);
    enable_special_black_overlay_pass();
}

extern u8 D_00630BD4[];
s32 func_0055EDC0();

/* The same steps as func_005B4290 (online_results_and_rankings_short.c) with File 2's offsets. */
void func_005AF490(NetResult res) {
    s32 i;
    u8 *row;
    u8 *slot;

    if (D_0062E230[0] != 6) {
        memset(D_00630BD4, 0, 0xEA0);
        if (res.val == 0) {
            row = (u8 *)(D_00313814[0] + 0xC3048);
            for (i = 0; i < 4; i++, row += 0x820) {
                slot = (u8 *)D_0062E230 + i * 0x3A8;
                func_0055EDC0((u16)i, slot + 0x2E6C, slot + 0x2E74, slot + 0x2E88);
                memset(row, 0, 0x820);
                strcpy((char *)row + 4, (char *)slot + 0x2E6C);
                if ((s8)row[4] != 0) {
                    row[0] = 1;
                    row[1] = 1;
                }
            }
        }
    }
}

extern u8 *D_0023C090, *D_0023C08C;
extern u8 D_0023C0BC;
extern s32 D_0023C05C;
extern u8 f2_D_0024B328;
extern s8 D_0024B324;
void MoveAndTransSet(void);
void CheckAllImages(void);
void BsUrlSet();
void func_0056DFE0();
void To_BodyMain_RcvSrc(void);
void func_005763A0(void);
void link_browser_fixed_128_byte_free_node_pool(void);
void func_0056CAD0(s32);

/* The same steps as route_browser_dialog_url_request_action (lb_at.c), also setting f2_D_0024B328 before the page loads. */
void func_00562E80(void) {
    MoveAndTransSet();
    switch (D_0023C090[0x2E]) {
    case 8:
        CheckAllImages();
        break;
    case 10:
        BsUrlSet(D_0023C08C + 0x4F97C, D_0023C090 + 0x3B);
        func_0056DFE0(D_0023C08C + 0x4F97C);
        f2_D_0024B328 = 1;
        To_BodyMain_RcvSrc();
        break;
    }
}

/* The same steps as func_00565F10 (lb_z52.c), then File 2's retry flag and the call to func_0056CAD0. */
void func_00565ED0(void) {
    func_005763A0();
    if (D_0023C0BC != 0) {
        D_0023C0BC = 3;
    }
    link_browser_fixed_128_byte_free_node_pool();
    switch (D_0023C090[0x2E]) {
    case 0:
        *(s32 *)(D_0023C08C + 0x6901C) = 3;
        D_0023C090[1] = 2;
        D_0023C090[2] = 0;
        break;
    case 5:
        D_0023C090[1] = 2;
        D_0023C090[2] = 0;
        break;
    }
    D_0023C05C = 1;
    if (D_0024B324 != 0) {
        D_0023C05C = -0x64;
    }
    if (D_0023C08C[0x60DC8] != 0) {
        func_0056CAD0(-0x64);
    }
}

typedef struct { u16 num; u8 unk2[0x15C - 2]; } TwinPlaza;
extern TwinPlaza PlazaInfo[];
void timeout_counter_reset(void);
void timeout_counter_tick(void);
void func_005D2B60();

void func_005D1CB0(s8 *w);
void roomlist_select_scan(u8 *w);
void func_005D1F00(u8 *w);
void func_005D2140(u8 *w);
void func_005D20C0(u8 *w);
extern u8 D_0062DCBC[];
void timeout_counter_reset(void);
void timeout_counter_tick(void);
void func_005D1B80(NetResult res);
extern u8 f2_D_005FE6A0[];
s32 confirm_dialog_member_gate(u8 *w, u8 *step, u8 *q);
s32 enter_step_dispatch(u8 *w, u8 *step, u8 *q);
s32 enter_step2_dispatch(u8 *w, u8 *step, u8 *q);
#pragma push
#pragma opt_propagation off /* match: keeps the step pointer in a register */
extern u8 f2_D_005FE688[];
s32 f2_func_005CFBF0(u8 *w, u8 *step);
s32 func_005CFC90(u8 *w, u8 *step);
s32 roster_download_dispatch(u8 *w, u8 *step);
s32 func_005D0380(u8 *w, u8 *step);
s32 room_action_dispatch(u8 *w, u8 *step);
#pragma push
#pragma opt_propagation off /* match: keeps the step pointer in a register */
/* The room member page: runs the step f2_D_005FE688 selects. */
s32 func_005CFB40(u8 *w) {
    u8 *step = f2_D_005FE688;
    s32 r = 0;

    switch (step[0]) {
    case 0:
        r = f2_func_005CFBF0(w, step);
        break;
    case 1:
        r = func_005CFC90(w, step);
        break;
    case 2:
        r = roster_download_dispatch(w, step);
        break;
    case 3:
        r = func_005D0380(w, step);
        break;
    case 4:
        r = room_action_dispatch(w, step);
        break;
    }
    return r;
}
#pragma pop

/* Entering a room: runs the part f2_D_005FE6A0 selects. */
s32 enter_submachine_dispatch(u8 *w, u8 *q) {
    u8 *step = f2_D_005FE6A0;
    s32 r = 0;

    switch (step[0]) {
    case 0:
        r = confirm_dialog_member_gate(w, step, q);
        break;
    case 1:
        r = enter_step_dispatch(w, step, q);
        break;
    case 2:
        r = enter_step2_dispatch(w, step, q);
        break;
    }
    return r;
}
#pragma pop

/* Enters the lobby after the one at byte 0x532 (request 5), then waits 0x708 frames. */
void f2_func_005D1AE0(NetFrontWork *w) {
    switch (w->unkF) {
    case 0:
        D_0062DCBC[0] = *(s16 *)((u8 *)w + 0x532) + 1;
        timeout_counter_reset();
        w->unk42B = 5;
        cnLBS_LobbyEntry((u16)cnLbc_CheckInFloorOrder(1), func_005D1B80);
        w->unkF++;
        ((u8 *)w)[0x4AF] = 0;
        w->unk970 = 0x708;
        ((u8 *)w)[0x1045] = 0;
        break;
    case 1:
        timeout_counter_tick();
        break;
    }
}

/* Room screen state 2: runs the sub step. */
void lobby_state2_dispatch(u8 *w) {
    switch (*(s8 *)(w + 0xF)) {
    case 0:
        func_005D1CB0((s8 *)w);
        break;
    case 1:
        roomlist_select_scan(w);
        break;
    case 2:
        func_005D1F00(w);
        break;
    case 3:
        func_005D2140(w);
        break;
    case 4:
        func_005D20C0(w);
        break;
    }
}

/* The same steps as initialize_thirty_room_candidates_and_start_browse (end_of_netwk_short.c), also clearing the 0x1E bytes at 0x9A4. */
void func_005D1CB0(s8 *w) {
    s32 i;

    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        w[0x449] = 0;
        w[0x448] = 0;
        w[0x45A] = 0;
        w[0x976] = 0;
        break;
    case 1:
        w[0x10]++;
        memset(PlazaInfo, 0, 0x28C8);
        memset(w + 0x9A4, 0, 0x1E);
        for (i = 0x1D; i >= 0; i--) {
            PlazaInfo[i].num = i + 1;
        }
        timeout_counter_reset();
        w[0x42B] = 9;
        cnLBS_Read_RoomAllocation(0, 0xB7, func_005D2B60);
        break;
    case 2:
        timeout_counter_tick();
        break;
    }
}

typedef struct { u8 unk0[0x430]; s8 step; s8 timer; } TwinMsgBox;
extern char **D_005DCDE4[];
void create_modal_callback_for_caller_owned_tagged_text();
void create_predefined_modal_text_callback();
s32 input_pressed(s32);
void ui_draw_set_size(s32);
void ui_draw_set_color(s32);
void func_00542BF0();
void clear_task_busy_flag(u8 *);

/* The same message box as func_00547D10 (online_front_end_small.c), reading its messages at 0x66B0 or 0x4E3C. */
void func_00548EC0(u8 *w) {
    TwinMsgBox *m = (TwinMsgBox *)w;

    switch (m->step) {
    case 0:
        m->step++;
        m->timer = 0x10;
        if ((s8)w[0x66B0] != 0) {
            create_modal_callback_for_caller_owned_tagged_text(0x14, w + 0x66B0);
        } else if ((s8)w[0x4E3C] != 0) {
            create_modal_callback_for_caller_owned_tagged_text(0x14, w + 0x4E3C);
        } else {
            create_predefined_modal_text_callback(-0x70);
        }
        break;
    case 1:
        m->timer--;
        if (m->timer < 0) {
            m->step++;
        }
        break;
    case 2:
        if (input_pressed(0x8010) != 0) {
            m->step++;
            m->timer = 8;
            request_modal_close_by_id_or_all_marker(0x4C);
            request_bank_twelve_sound_by_event_second_entry_candidate(2);
        }
        ui_draw_set_size(0x14);
        ui_draw_set_color(0x15);
        func_00542BF0(0xDC, 0x160, 2, *D_005DCDE4[0]);
        break;
    case 3:
        m->timer--;
        if (m->timer < 0) {
            clear_task_busy_flag(w);
        }
        break;
    }
}

extern u8 D_0064C608[], D_0064C60A[];
extern u16 D_0064C696[], D_0064C69A[];
extern s8 D_0064C69C[];

/* File 2's records are 3 columns (0x118 bytes each, 0xC08 a row) at CnetSys_w + 0x33544. */
#define TWIN_RECORD(a, b) ((u8 *)&CnetSys_w + 0x33544 + (a) * 0xC08 + (b) * 0x118)

/* The same steps as _cnet_RecvFromLbs_AnswerPersonalRecordData (cnlbsg_mh1_2.c), reading the option lists for every
   row. */
void func_00556B30(void) {
    u8 a;
    u8 b;
    int r;
    s32 i;
    u8 *p;

    if (D_0064C608[0] != 0) {
        if (D_0064C696[0] == 2 && D_0064C69C[0] == 0) {
            r = GetRecvData8(&b, GetRecvData8(&a, recv_work));
            p = TWIN_RECORD(a, b);
            p[0] = a;
            p[1] = b;
            r = GetRecvData32(p + 0x28, GetRecvData32(p + 0x24, GetRecvData32(p + 0x20, GetRecvData32(p + 0x1C, GetRecvData32(p + 0x18, GetRecvData32(p + 0x14, GetRecvData8(p + 0xC, GetRecvData32(p + 8, GetRecvData32(p + 4, GetRecvData32(p + 0x10, r))))))))));
            if (D_0064C69A[0] > 0x27) {
                for (i = 0; i < 3; i++) {
                    r = GetRecvDataOption3(p + 0x91 + i * 0x11, 0x10, GetRecvDataOption3(p + 0x79 + i * 8, 8, GetRecvData8(p + 0x76 + i, GetRecvData8(p + 0x73 + i, r))));
                }
                for (i = 0; i < 3; i++) {
                    r = GetRecvDataOption3(p + 0xE2 + i * 0x11, 0x10, GetRecvDataOption3(p + 0xCA + i * 8, 8, GetRecvData8(p + 0xC7 + i, GetRecvData8(p + 0xC4 + i, r))));
                }
            }
        }
        D_0064C60A[0]++;
    }
}

/* The same steps as _cnet_RecvFromLbs_AnswerPersonalRecordVide (cnlbsg_mh1_2.c). */
void func_00556D70(void) {
    u8 a;
    u8 b;
    int r;
    u8 *p;

    if (D_0064C608[0] != 0) {
        if (D_0064C696[0] == 2 && D_0064C69C[0] == 0) {
            r = GetRecvData8(&b, GetRecvData8(&a, recv_work));
            p = TWIN_RECORD(a, b);
            GetRecvData8(p + 0x72, GetRecvData8(p + 0x71, GetRecvData8(p + 0x70, GetRecvData8(p + 0x6F, GetRecvData8(p + 0x6E, GetRecvData8(p + 0x6D, GetRecvDataString(p + 0x2C, r)))))));
        }
        D_0064C60A[0]++;
    }
}
#undef TWIN_RECORD

typedef struct { s16 unk0; s16 unk2; u8 unk4; s8 unk5; u8 unk6[2]; s32 unk8; } TwinRowDef;
typedef struct { s16 a, b; } TwinRowPos;
extern TwinRowDef *D_0024AB08[2], *D_0024AB0C[2];
extern TwinRowPos D_005EBEF0[], f2_D_005EBF80[];
NetWidget *allocate_first_free_overlay_callback_slot(void);

/* File 2's copies of func_005AAA10 (online_results_and_rankings_small.c): the rows of list `kind`, each also
   holding its owner at 0x10. */
void func_005CF7E0(u8 *owner, s8 kind) {
    TwinRowDef *d;
    NetWidget *o;

    clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
    for (d = D_0024AB08[kind]; d->unk0 >= 0; d++) {
        o = allocate_first_free_overlay_callback_slot();
        if (o == 0) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = d->unk0;
        o->unkC = (void *)d->unk8;
        o->unk3 = d->unk5;
        o->unk10 = owner;
        o->unk26 = D_005EBEF0[d->unk2].a;
        o->unk28 = D_005EBEF0[d->unk2].b;
    }
    spawn_room_header_widget(0xD);
    enable_special_black_overlay_pass();
}

void func_005D0EF0(u8 *owner, s8 kind) {
    TwinRowDef *d;
    NetWidget *o;

    clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
    for (d = D_0024AB0C[kind]; d->unk0 >= 0; d++) {
        o = allocate_first_free_overlay_callback_slot();
        if (o == 0) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = d->unk0;
        o->unkC = (void *)d->unk8;
        o->unk3 = d->unk5;
        o->unk10 = owner;
        o->unk26 = f2_D_005EBF80[d->unk2].a;
        o->unk28 = f2_D_005EBF80[d->unk2].b;
    }
    spawn_room_header_widget(0x12);
    enable_special_black_overlay_pass();
}

void func_005B98C0(u8 *);
s32 f2_func_005B1E90();

/* The same steps as service_chat_member_selection_then_restore_parent_frontend (online_results_and_rankings_small.c), File 2's offsets. */
void func_005B1B40(u8 *o) {
    s8 *w = (s8 *)o;

    switch (w[0xE]) {
    case 0:
        w[0xE] = 1;
        func_005B98C0((u8 *)w);
        break;
    case 1:
        if (f2_func_005B1E90() == 0) {
            w[1] = 0;
            if (w[0] == 0xC) {
                w[0xE] = 3;
                w[0xF] = 0;
                w[0x10] = 0;
                w[0x11] = 0;
                w[0x8FF] = 0;
                w[0x900] = w[0x44C];
                w[0x901] = 0;
                clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
            } else if (w[0] == 4) {
                w[0xE] = 0;
                w[0xF] = 6;
                w[0x10] = 0;
                w[0x11] = 0;
            } else {
                if (w[0x1043] != 0) {
                    w[0xE] = 4;
                } else {
                    w[0xE] = 0;
                }
                w[0xF] = 0;
                w[0x10] = 0;
                w[0x11] = 0;
            }
        }
        break;
    }
}

extern u8 *D_0023C050;
void func_00553EA0(u8 *);
void func_005BE590(void);
s32 func_005A5B10(void);
void func_005BEBA0(void);
void func_005BED10(void);

/* The same steps as func_005A5C10 (imey_mh1.c) on File 2's keyboard work; the decide sound only when 0x34 is 1. */
void func_005A0BB0(s32 which) {
    if (D_0023C050[0x33] == 0) {
        if (D_0023C050[0x160] == 0) {
            if (which == 0) {
                func_00553EA0(*(u8 **)(D_0023C050 + 8));
                if ((s8)D_0023C050[0x34] == 1) {
                    request_bank_twelve_sound_by_event_second_entry_candidate(1);
                }
            }
        } else {
            func_005BE590();
        }
    } else {
        request_bank_twelve_sound_by_event_second_entry_candidate(0);
        if (func_005A5B10() != 0) {
            func_005BEBA0();
        } else {
            func_005BED10();
        }
    }
}

void clear_task_busy_flag(u8 *);
void func_00545480(u8 *);
void func_005455A0(u8 *);
void func_00545680(u8 *);

/* The same checks as func_005423E0 (online_front_end_small.c), on File 2's offsets. */
s32 overlay_dialog_dispatch_54b4(u8 *w) {
    if ((s8)w[0x76B0] != 0) {
        return 0;
    }
    if (w[0x76BC] == 0) {
        return 0;
    }
    if ((s8)w[0x45A] == 0) {
        return 0;
    }
    if ((s8)w[0] == 0) {
        return 0;
    }
    if ((s8)w[0] == 6) {
        return 0;
    }
    if ((s8)w[0] == 7) {
        return 0;
    }
    if ((s8)w[0] == 5) {
        return 0;
    }
    if ((s8)w[0x455] != 0) {
        return 0;
    }
    if ((s8)w[0x42C] == 1) {
        clear_task_busy_flag(w);
        request_modal_close_by_id_or_all_marker(0x4C);
    }
    switch (w[0x79CE]) {
    case 0:
        func_00545480(w);
        break;
    case 1:
        func_005455A0(w);
        break;
    case 2:
        func_00545680(w);
        break;
    }
    return 1;
}

extern u8 D_0062DCBE[], D_0062B670[], D_0062E7F8[];
void func_00559AC0(u8 *);
void func_00559E60(u16, u8 *);
void func_0055A090(u16, u8 *);
void func_00559B90(u16, u8 *);

/* The same steps as func_005D29E0 (end_of_netwk_short.c); a failed request also moves on a step. */
void f2_func_005A5D90(NetResult res) {
    s32 i;
    u8 *lobby;

    if (D_0062E230[0] != 6 && D_0062E65B[0] == 7 && res.val != 2) {
        if (res.val == 0) {
            func_00559AC0(D_0062DCBE);
            for (i = 0; i < *(u16 *)D_0062DCBE; i++) {
                lobby = D_0062B670 + i * 0x15C;
                *(u16 *)lobby = i + 1;
                func_00559E60(i + 1, lobby + 0xE);
                func_0055A090(i + 1, lobby + 2);
                func_00559B90(i + 1, lobby + 0x18);
            }
            D_0062E65B[0] = 0;
            D_0062E240[0] = 0;
            D_0062E23F[0]++;
        } else {
            D_0062E65B[0] = 0;
            cnLBS_Get_ServerMessage(D_0062E7F8);
            D_0062E240[0] = 0;
            D_0062E23F[0]++;
        }
    }
}

extern s32 D_005DE070[][2], D_005DE090[][2];
extern s8 f2_D_0062E230[];
s32 widget_channel_matches(u8 *);
void clear_and_release_overlay_callback_record(u8 *);

/* The same steps as update_paired_modal_choice_cursor_and_scroll_texture (online_front_end_small.c); both positions come from File 2's tables. */
void deco_widget_cb(u8 *o) {
    s8 *w = (s8 *)o;
    s8 *page = *(s8 **)(w + 0x10);

    if (widget_channel_matches(o) != 0) {
        clear_and_release_overlay_callback_record(o);
        return;
    }
    switch (w[4]) {
    case 0:
        w[4]++;
        if ((u8)w[0x38] != 0) {
            *(u16 *)(w + 0x24) |= 0x400;
            *(s32 *)(w + 0x2C) = 0xFF00FF00;
            *(s16 *)(w + 0x3A) = 1;
        }
    case 1:
        w[4]++;
        w[1] = 1;
    case 2:
        *(s16 *)(w + 0x26) = D_005DE070[w[3]][page[0]];
        *(s16 *)(w + 0x28) = D_005DE090[w[3]][page[0]];
        if ((u8)w[0x38] != 0) {
            *(s16 *)(w + 0x42) = 0;
            *(s16 *)(w + 0x44) = 0x40;
            *(s16 *)(w + 0x46) = 0x40;
            *(s16 *)(w + 0x40) = *(s16 *)(w + 0x40) - *(s16 *)(w + 0x3A);
            *(s16 *)(w + 0x40) &= 0x3F;
        }
        if (f2_D_0062E230[0] != 0) {
            clear_and_release_overlay_callback_record(o);
        }
        break;
    }
}

void func_005457D0(u8 *);
void func_005458E0(u8 *);
void func_005459E0(u8 *);

/* As overlay_dialog_dispatch_5197, shown while 0x76B0 is set, also not in state 0xC, over 0x76B1. */
s32 overlay_dialog_dispatch_5197(u8 *w) {
    if ((s8)w[0x76B0] == 0) {
        return 0;
    }
    if ((s8)w[0x45A] == 0) {
        return 0;
    }
    if ((s8)w[0] == 0) {
        return 0;
    }
    if ((s8)w[0] == 6) {
        return 0;
    }
    if ((s8)w[0] == 7) {
        return 0;
    }
    if ((s8)w[0] == 5) {
        return 0;
    }
    if ((s8)w[0] == 0xC) {
        return 0;
    }
    if ((s8)w[0x455] != 0) {
        return 0;
    }
    if ((s8)w[0x42C] == 1) {
        clear_task_busy_flag(w);
        request_modal_close_by_id_or_all_marker(0x4C);
    }
    switch ((s8)w[0x76B1]) {
    case 0:
        func_005457D0(w);
        break;
    case 1:
        func_005458E0(w);
        break;
    case 2:
        func_005459E0(w);
        break;
    }
    return 1;
}

void func_00559FA0(u16, u8 *);

/* As f2_func_005A5D90, reading the third field with func_00559FA0 to 0x59. */
void func_00544A20(NetResult res) {
    s32 i;
    u8 *lobby;

    if (D_0062E230[0] != 6 && D_0062E65B[0] == 7 && res.val != 2) {
        if (res.val == 0) {
            func_00559AC0(D_0062DCBE);
            for (i = 0; i < *(u16 *)D_0062DCBE; i++) {
                lobby = D_0062B670 + i * 0x15C;
                *(u16 *)lobby = i + 1;
                func_00559E60(i + 1, lobby + 0xE);
                func_0055A090(i + 1, lobby + 2);
                func_00559FA0(i + 1, lobby + 0x59);
            }
            D_0062E65B[0] = 0;
            D_0062E240[0] = 0;
            D_0062E23F[0]++;
        } else {
            D_0062E65B[0] = 0;
            cnLBS_Get_ServerMessage(D_0062E7F8);
            D_0062E240[0] = 0;
            D_0062E23F[0]++;
        }
    }
}

void f2_func_005A5B40();
void func_005A5EC0();
void func_005A6170();
void func_005407F0();
void room_leave_confirm_send();

/* The same kind of dispatch as func_005AB620 (online_results_and_rankings_small.c), setting 0x45A first. */
void func_005A5AA0(u8 *o) {
    o[0x45A] = 1;
    switch (*(s8 *)(o + 0xE)) {
    case 0:
        f2_func_005A5B40(o);
        break;
    case 1:
        func_005A5EC0(o);
        break;
    case 2:
        func_005A6170(o);
        break;
    case 3:
        func_005407F0(o);
        break;
    case 4:
        room_leave_confirm_send(o);
        break;
    }
}

/* As func_005D0870 (between_netcnfif_and_the_memory_card_code_short.c): the answer to request 0x23 moves on a step
   and records success (1) or failure (2) at 0x98F. */
void func_005D3770(NetResult res) {
    u8 *w = (u8 *)D_0062E230;

    if (D_0062E230[0] != 6 && w[0x42B] == 0x23) {
        w[0x42B] = 0;
        ((s8 *)w)[0x10]++;
        if (res.val == 0) {
            w[0x98F] = 1;
        } else {
            w[0x98F] = 2;
        }
    }
}

/* func_005D3770 for request 8. */
void func_005A63F0(NetResult res) {
    u8 *w = (u8 *)D_0062E230;

    if (D_0062E230[0] != 6 && w[0x42B] == 8) {
        w[0x42B] = 0;
        ((s8 *)w)[0x10]++;
        if (res.val == 0) {
            w[0x98F] = 1;
        } else {
            w[0x98F] = 2;
        }
    }
}

void text_token_expand(u8 *);

/* As the other tag actions: reads the attribute into 0xBF6 of the parser's work and expands it. */
s32 func_005807A0(void *tag) {
    get_tag_in_parameter(tag, D_0023C0A8 + 0xBF6, 0x100);
    text_token_expand(D_0023C0A8 + 0xBF6);
    return 0;
}

extern s8 D_0062E681[];

void func_0054C970(void) {
    if (D_0062E230[0] == 4 || D_0062E230[0] == 0xE) {
        D_0062E681[0] = 1;
    }
}

extern s8 f2_D_0062E23E[];
void func_005BB800(void);
s32 lobby_resolve_step_wrapper(void);
void arm_screen_state1_mode7(void);
void invoke_active_overlay_callbacks_in_pool_order(void);

/* The same steps as func_005400D0 (online_front_end_small.c), first setting f2_D_0062E23E. */
void menu_state3_step(void) {
    s8 *w = (s8 *)D_0062E230;
    s32 r;

    f2_D_0062E23E[0] = 1;
    switch (D_0062E64B[0]) {
    case 0:
        func_005BB800();
        w[0x41B]++;
        break;
    case 1:
        r = lobby_resolve_step_wrapper();
        if (r < 0) {
            clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
            arm_screen_state1_mode7();
        } else if (r != 0) {
            w[0x41A] = 0;
            w[0x41B] = 0;
            w[0x41C] = 0;
            w[0x41D] = 0;
            clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
        }
        break;
    case 2:
        break;
    }
    invoke_active_overlay_callbacks_in_pool_order();
}

extern u8 *D_0024B4E4;
void tail_alias_texture_palette_residency_list_admission_candidate(s32, s32 *);
void func_00195970(s32, s32);

/* As func_0058E7B0 (network_wrapper_small.c), over the textures File 2 keeps in its work at 0x110. */
s32 func_0058E5D0(s32 i) {
    s32 tex;

    tex = ((s32 *)(D_0024B4E4 + 0x110))[i];
    if (tex == 0) {
        return 0;
    }
    tail_alias_texture_palette_residency_list_admission_candidate(1, &tex);
    func_00195970(4, tex);
    return 1;
}

void SoftKeyboard_pos_set(f32, s32);
void func_00553470();

/* As initialize_fifteen_character_member_name_keyboard (online_results_and_rankings_small.c), for the string after q's first byte. */
s32 func_005D1640(u8 *w, u8 *step, u8 *q) {
    step[1]++;
    step[2] = 0;
    SoftKeyboard_pos_set(76.0f, 0x118);
    func_00553470(1, 6, 6, (char *)q + 1);
    return 0;
}

void func_00543A40();
void func_00543BC0();
void screen_substate2_sm();
void func_00544640();

void func_005439C0(u8 *w) {
    switch (*(s8 *)(w + 0xE)) {
    case 0:
        func_00543A40(w);
        break;
    case 1:
        func_00543BC0(w);
        break;
    case 2:
        screen_substate2_sm(w);
        break;
    case 3:
        func_00544640(w);
        break;
    }
}

extern u8 D_0062DCBC[], D_0062DCC0[];
extern u8 D_0062EE34[], ClassInfo_by39[];
extern u16 D_0062EE38[], D_0062EE3A[], D_0062EE3C[];

/* As func_005B8BC0 (online_results_and_rankings_small.c): the answer to request 0x1F. */
void func_005D0D90(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == 0x1F) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062EE34[0] = 2;
            ClassInfo_by39[0] = D_0062EE38[0];
            D_0062DCBC[0] = D_0062EE3A[0];
            D_0062DCC0[0] = D_0062EE3C[0];
        } else {
            D_0062EE34[0] = 1;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

void roster_fetch_init();
void func_005D0090();
void func_005D01E0();
void func_005D0310();

s32 roster_download_dispatch(u8 *w, u8 *step) {
    switch (step[1]) {
    case 0:
        roster_fetch_init(w, step);
        break;
    case 1:
        func_005D0090(w, step);
        break;
    case 2:
        func_005D01E0(w, step);
        break;
    case 3:
        func_005D0310(w, step);
        break;
    }
    return 0;
}

extern u8 D_0062D87A[], D_0062CAE0[];
void func_005592E0(u8 *);
void func_005599A0(u16, u8 *);
void func_005593B0(u16, u8 *);
void func_00559810(u16, u8 *);

/* The same shape as func_005D29E0 (end_of_netwk_short.c), for request 3 and the plaza list. */
void func_00544850(NetResult res) {
    s32 i;
    u8 *plaza;

    if (D_0062E230[0] != 6 && D_0062E65B[0] == 3 && res.val != 2) {
        if (res.val == 0) {
            func_005592E0(D_0062D87A);
            for (i = 0; i < *(u16 *)D_0062D87A; i++) {
                plaza = D_0062CAE0 + i * 0x15C;
                *(u16 *)plaza = i + 1;
                cnLBS_Get_PlazaStatus((u16)(i + 1), plaza + 0xE);
                func_005599A0(i + 1, plaza + 2);
                func_005593B0(i + 1, plaza + 0x18);
                func_00559810(i + 1, plaza + 0x59);
            }
            D_0062E65B[0] = 0;
            D_0062E240[0] = 0;
            D_0062E23F[0]++;
        } else {
            D_0062E65B[0] = 0;
            D_0062E240[0] = 1;
            D_0062E23F[0]++;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

extern TwinRowDef *D_0024AB00[2];
extern TwinRowPos D_005EBAC0[], D_005EBD40[];
extern TwinRowDef *D_005EBDA0[];

/* As func_005CF7E0 without the reset, with a header per kind. */
void func_005CC920(u8 *owner, s32 kind) {
    TwinRowDef *d;
    NetWidget *o;

    for (d = D_0024AB00[kind]; d->unk0 >= 0; d++) {
        o = allocate_first_free_overlay_callback_slot();
        if (o == 0) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = d->unk0;
        o->unkC = (void *)d->unk8;
        o->unk3 = d->unk5;
        o->unk10 = owner;
        o->unk26 = D_005EBAC0[d->unk2].a;
        o->unk28 = D_005EBAC0[d->unk2].b;
    }
    switch (kind) {
    case 0:
        spawn_room_header_widget(0x23);
        break;
    case 1:
        spawn_room_header_widget(9);
        break;
    }
    enable_special_black_overlay_pass();
}

/* As func_005CF7E0, over another table. */
void ui_menu_list_build_charsel(u8 *owner, s8 kind) {
    TwinRowDef *d;
    NetWidget *o;

    clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
    for (d = D_005EBDA0[kind]; d->unk0 >= 0; d++) {
        o = allocate_first_free_overlay_callback_slot();
        if (o == 0) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = d->unk0;
        o->unkC = (void *)d->unk8;
        o->unk3 = d->unk5;
        o->unk10 = owner;
        o->unk26 = D_005EBD40[d->unk2].a;
        o->unk28 = D_005EBD40[d->unk2].b;
    }
    spawn_room_header_widget(0xD);
    enable_special_black_overlay_pass();
}

extern s16 D_0024AA10[2][2], D_0024AA18;
extern s8 D_0062EBAA[], D_0062EBAE[];

/* The same scroll bar as func_005B6540 (online_results_and_rankings_small.c), with a 188 pixel track. */
void func_005B1710(u8 *w) {
    s32 count;
    s32 over;
    f32 length;
    f32 step;

    *(s16 *)(w + 0x26) = D_0024AA10[w[2]][0];
    *(s16 *)(w + 0x28) = D_0024AA10[w[2]][1];
    if (w[2] != 0) {
        *(u16 *)(w + 0x24) |= 0x200;
        *(s16 *)(w + 0x3C) = D_0024AA18;
        count = D_0062EBAA[0];
        length = (s32)(160.0f * (count < 10 ? 1.0f : 9.0f / count));
        over = count - 9;
        if (over <= 0) {
            step = 0.0f;
        } else {
            step = (188.0f - length) / over;
        }
        *(s16 *)(w + 0x28) = (s16)(step * D_0062EBAE[0]) + 0x90;
        *(s16 *)(w + 0x3E) = length;
        if (*(s16 *)(w + 0x3E) < 2) {
            *(s16 *)(w + 0x3E) = 2;
        }
    }
}

extern u8 *D_0023C098;
void BsWorkMove(s32);
void TransSet();
void BsDialogTrans();
s32 func_0056ED60();
void func_005783D0(void);

/* Once the page's address is ready, sets up the dialog as func_00565CD0 (browser_frame.c) does. */
void func_00565FA0(void) {
    BsWorkMove(6);
    TransSet(BsDialogTrans);
    if (func_0056ED60(D_0023C08C + 0x4F97C) != 0) {
        f2_D_0024B328 = 0;
        D_0023C098[0x11D] = 0;
        D_0023C08C[0x60DC4] = 0;
        D_0023C08C[0x68E7E] = 4;
        D_0023C08C[0x68E7F] = 5;
        D_0023C08C[0x68E82] = 5;
        D_0023C08C[0x68E81] = 5;
        D_0023C08C[0x68E80] = 5;
        D_0023C08C[0x68E83] = 2;
        D_0023C08C[0x68E84] = 3;
        D_0023C08C[0x68E85] = 0xC;
        D_0023C08C[0x68E86] = 3;
        if ((s8)D_0023C090[0x36] == 0) {
            func_005783D0();
        }
        D_0023C090[2] = 1;
    }
}

extern u8 D_0062EE3F[], D_0062EE40[];
void func_0055F490(u8 *, u16 *, u16 *, u8 *);
void func_0055F690(u8 *, u16 *, u16 *, u8 *);
void cnLBS_Get_SerchUserPlaceMessage();

/* As func_005B8AA0 (online_results_and_rankings_small.c): the answer to request 0x1E. */
void func_005D0E40(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == 0x1E) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062EE34[0] = 2;
            func_0055F490((u8 *)D_0062EE38, D_0062EE3A, D_0062EE3C, D_0062EE3F);
            cnLBS_Get_SerchUserPlaceMessage(D_0062EE40);
        } else {
            D_0062EE34[0] = 1;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

/* The answer to request 0x24, the same search results without a message. */
void f2_func_005CBE00(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == 0x24) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062EE34[0] = 2;
            func_0055F690((u8 *)D_0062EE38, D_0062EE3A, D_0062EE3C, D_0062EE3F);
        } else {
            D_0062EE34[0] = 1;
        }
    }
}

void func_0055ED40(void (*)(NetResult));
void func_0055EC20(void (*)(NetResult));
void func_005B4390(NetResult);

/* The same steps as func_005B2B70 (online_results_and_rankings_small.c), waiting 16 frames between them. */
void room_subpage_enter_timed(u8 *o) {
    s8 *w = (s8 *)o;

    switch (w[0xF]) {
    case 0:
        func_0055ED40(func_005AF490);
        func_0055EC20(func_005B4390);
        w[0xF]++;
        *(s16 *)(w + 0x16) = 0x10;
        break;
    case 1:
        if (--*(s16 *)(w + 0x16) < 0) {
            w[0xF]++;
            *(s16 *)(w + 0x16) = 0;
        }
        break;
    case 2:
        w[0xE]++;
        w[0xF] = 0;
        break;
    }
}

extern s16 D_005EBDB0[];

/* The row cursor of update_message_browser_selection_marker_and_optional_texture_scroll (online_results_and_rankings_small.c), placed from its owner's choice at 0xA. */
void func_005CDC60(s8 *w) {
    u8 *owner = *(u8 **)(w + 0x10);

    if (w[4] == 0) {
        w[4]++;
        if (w[3] != 0) {
            *(u16 *)(w + 0x24) |= 0x400;
            *(s32 *)(w + 0x2C) = 0xFF804000;
            *(s16 *)(w + 0x3A) = 1;
        }
    }
    w[1] = 1;
    if (*(s16 *)(owner + 0xA) == 8 || *(s16 *)(owner + 0xA) == 9) {
        *(s16 *)(w + 0x22) = 0x7D;
        *(s16 *)(w + 0x26) = 0xD0;
    } else {
        *(s16 *)(w + 0x22) = 0x6D;
        *(s16 *)(w + 0x26) = 0x28;
    }
    *(s16 *)(w + 0x28) = D_005EBDB0[*(s16 *)(owner + 0xA)];
    if (w[3] != 0) {
        *(u16 *)(w + 0x22) += 1;
        *(s16 *)(w + 0x42) = 0;
        *(s16 *)(w + 0x44) = 0x40;
        *(s16 *)(w + 0x46) = 0x40;
        *(s16 *)(w + 0x40) = *(s16 *)(w + 0x40) - *(s16 *)(w + 0x3A);
        *(s16 *)(w + 0x40) &= 0x3F;
    }
}

extern u8 f2_D_005FE6A0[], D_006AE3E0[];

void f2_func_005D1190(void) {
    memset(f2_D_005FE6A0, 0, 0x18);
    memset(D_006AE3E0, 0, 0x1D);
}

s32 func_005D16A0();

/* As dispatch_saved_member_name_keyboard_initialize_and_poll (online_results_and_rankings_small.c): the two steps of this entry screen. */
s32 enter_step2_dispatch(u8 *w, u8 *step, u8 *q) {
    switch (step[1]) {
    case 0:
        return func_005D1640(w, step, q);
    case 1:
        return func_005D16A0(w, step, q);
    }
    return 0;
}

void func_005D2710();
void func_005D2880();
void f2_func_005D29E0();
void func_005D2AC0();

void func_005D2680(u8 *w, s32 busy) {
    switch (*(s8 *)(w + 0xF)) {
    case 0:
        func_005D2710(w, busy);
        break;
    case 1:
        if (busy == 0) {
            func_005D2880(w);
        }
        break;
    case 2:
        f2_func_005D29E0(w);
        break;
    case 3:
        func_005D2AC0(w);
        break;
    }
}

u8 *get_record_table_base(s32);

/* Entry i's two strings in File 2's record table (0x3C bytes an entry). */
u8 *func_005522B0(u16 i) {
    return get_record_table_base(0) + i * 0x3C + 4;
}

u8 *func_00552370(u16 i) {
    return get_record_table_base(0) + i * 0x3C + 0x1C;
}

extern s8 D_0062DE03[], D_0062DE04[], D_0062E777[];
s32 test_text_entry_key_edge_excluding_control_keys_candidate(void);

/* Claims the soft keyboard (D_0062DE03) when it is free and test_text_entry_key_edge_excluding_control_keys_candidate allows it. */
s32 softkbd_try_open(void) {
    if (D_0062DE03[0] == 0 && D_0062E777[0] == 0 && test_text_entry_key_edge_excluding_control_keys_candidate() != 0) {
        D_0062DE04[0] = 0;
        D_0062DE03[0] = 1;
        return 1;
    }
    return 0;
}

extern s32 D_0062DCD0[], D_0062DCD8[], D_0062DCE0[];
extern u8 D_0062E673[];
s32 SoftKeyboard_move(u8 *, s32, s32);
void SoftKeyboard_exit(void);

/* As func_005B7880 (online_results_and_rankings_small.c): types into 0xF6C of the lobby's work, then goes back to
   the first step. */
s32 func_005CEF30(u8 *w, u8 *step) {
    switch (step[1]) {
    case 0:
        SoftKeyboard_pos_set(76.0f, 0x118);
        func_00553470(0, 0, 0x60, w + 0xF6C);
        step[1]++;
        break;
    case 1:
        switch ((s8)SoftKeyboard_move(w + 0xF6C, D_0062DCD0[0], D_0062DCD8[0] | D_0062DCE0[0])) {
        case 0:
            break;
        case 1:
        case -1:
            step[0] = 1;
            step[1] = 0;
            step[2] = 0;
            D_0062E673[0] = 1;
            SoftKeyboard_exit();
            request_bank_twelve_sound_by_event_second_entry_candidate(1);
            break;
        }
        break;
    }
    return 0;
}

extern u8 *D_0062E6D8[];

u8 *get_record_table_base(s32 table) {
    return D_0062E6D8[table];
}

/* Fields of entry i in table 0 (0x3C bytes an entry). */
u8 func_005521B0(u16 i) {
    return get_record_table_base(0)[i * 0x3C];
}

s32 func_005521F0(u16 i) {
    return *(s32 *)(get_record_table_base(0) + i * 0x3C + 0x14);
}

s32 func_00552230(u16 i) {
    return *(s32 *)(get_record_table_base(0) + i * 0x3C + 0x18);
}

u8 func_00552270(u16 i) {
    return get_record_table_base(0)[i * 0x3C + 3];
}

s8 func_005522F0(u16 i) {
    return *(s8 *)(get_record_table_base(0) + i * 0x3C + 1);
}

s8 func_00552330(u16 i) {
    return *(s8 *)(get_record_table_base(0) + i * 0x3C + 2);
}

void set_active_font_draw_order_second_entry_candidate(s32);

void func_005528D0(s32 kind) {
    switch ((u8)kind) {
    case 0:
        kind = -0x22;
        break;
    case 1:
        kind = -0x12;
        break;
    case 2:
        kind = -2;
        break;
    }
    set_active_font_draw_order_second_entry_candidate(kind);
}

/* While 0x13F7 is set, counts 0x13F4 down; each time it runs out it restarts at 0x708 and raises 0x13F6. */
void func_00545F60(u8 *w) {
    if ((s8)w[0x13F7] != 0) {
        *(s16 *)(w + 0x13F4) -= 1;
        if (*(s16 *)(w + 0x13F4) < 0) {
            *(s16 *)(w + 0x13F4) = 0x708;
            w[0x13F6] = 1;
        }
    }
}


/* Opens screen 1 of the class lists for class x and releases the soft keyboard. */
void func_00543980(u8 *w, u8 x) {
    w[0] = 1;
    w[0xE] = 3;
    w[0xF] = 0;
    w[0x10] = 0;
    ClassInfo_by39[0] = x;
    SoftKeyboard_exit();
}

void draw_tagged_text_with_default_font_and_line_spacing(f32, f32, f32, u8 *);

/* Draws the message of the plaza chosen. */
void f2_func_00546C60(u8 *w) {
    *(s16 *)(w + 0x22) = 0x136;
    draw_tagged_text_with_default_font_and_line_spacing(40.0f, 350.0f, 0.0f, D_0062CAE0 + D_0062EB00.m.unk7 * 0x15C + 0x59);
}

s8 func_005660D0(void) {
    return !D_0023C090[0x2E];
}

extern u8 D_005FE658[];

void func_005CCF30(u8 *w) {
    w[1] = 3;
    memset(D_005FE658, 0, 0x18);
}

extern u8 *D_005DC3AC[];
void draw_displaylist_loop(u8 *);

void func_005CDD50(s8 *w) {
    draw_displaylist_loop(D_005DC3AC[w[3]]);
}

s32 func_005CE760();

s32 charsel_step_wait_dispatch_to2(u8 *w, s8 *step) {
    if (func_005CE760(w, 0) != 0) {
        step[0] = 2;
        step[1] = 0;
    }
    return -1;
}

s32 func_005CC8E0(u8 *w, s8 *step) {
    if (func_005CE760(w, 0) != 0) {
        step[0] = 0;
        step[1] = 0;
    }
    return -1;
}

/* Whether any of the 3 names at 0xFED (0x1D bytes apart) is filled in. */
s32 func_005CFE80(s8 *w) {
    s32 found = 0;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (w[0xFED + i * 0x1D] != 0) {
            found = 1;
        }
    }
    return found;
}

s32 enter_request_init();
s32 func_005D1430();

s32 enter_step_dispatch(u8 *w, u8 *step, u8 *q) {
    s32 r;

    switch (step[1]) {
    case 0:
        r = enter_request_init(w, step, q);
        break;
    case 1:
        r = func_005D1430(w, step, q);
        break;
    }
    return r != 0;
}

s32 guard_selected_room_status_and_enter_invalid_room_modal(void);

extern u8 D_0067E498[], D_0067E49A[], D_0067E49C[], D_0067E49F[];

void func_0055F780(void) {
    GetRecvData8(D_0067E49F, GetRecvData16(D_0067E49C, GetRecvData16(D_0067E49A, GetRecvData16(D_0067E498, recv_work))));
}

/* Copies the first n of room's 16 bit list (0x164 bytes a room). */
typedef struct { u8 pad0[0x4746]; u16 list[0x164 / 2]; } TwinRoomList;
s32 func_00559550(u16 room, u16 n, u16 *out) {
    s32 i;

    for (i = 0; i < n; i++) {
        out[i] = ((TwinRoomList *)((u8 *)&CnetSys_w + room * 0x164))->list[i];
    }
    return 0;
}
