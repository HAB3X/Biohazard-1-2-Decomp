/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > accounts and records > online_results_and_rankings_short.c */
/* Short functions of the online lobby (NETWK.BIN): the chat line, the lobby and room lists, the steps of entering and
   making a room, the hand-over screen's member page, and the answers to many server requests (each run when the server
   replies; most move the screen on a step, or show the server's message when it failed). The front end's work is
   NetFrontWork (netwk_front.h): the screen in byte 1, then the step counters.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "netwk_message_boxes.h"
#include "ctrl_bits.h"
#include "online_lobby_chat_decls.h"
#include "online_lobby_decls.h"
#include "online_lobby_types.h"
#include "cri/string_2.h"
#include "results_and_rankings_short_decls.h"

typedef struct {
    u32 unk0, unk4, unk8, unkC, unk10, unk14;
    u8 unk18, unk19, unk1A;
} NetPadState;
extern NetPadState gNetPad;

/* Opens the chat line when a character key or the pad's 0x200 was pressed; returns whether it did.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 open_chat_line_on_key(void) {
    if (is_typing_key_pressed() != 0) {
        D_0062E244[0] = 0;
        D_0062E243[0] += 1;
        return 1;
    }
    return 0;
}

typedef struct { u8 pad[0xE74]; s32 unkE74; s32 unkE78; s32 unkE7C; } NetScroll;

s32 SoftKeyboard_move();
unsigned strlen(const char *);
/* Sends what the keyboard holds as a chat line.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
static inline void SendChat(void) {
    cnLBS_Send_ChatMessage((u8)(D_00306645[0] + 1), D_0062E778, (u16)strlen(D_0062E778));
}

/* NOT USED BY FILE 2: its own is in online/lobby/chat/chat_line_f2.c. */
/* The chat line: while the keyboard is up, sends the line on OK (Enter also checks it first) and returns 1; else
   button 0x100 turns the chat window on and off and 0x10 closes it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 run_chat_line(void) {
    if (D_0062E243[0] != 0) {
        if (D_0062E244[0] == 0) {
            D_0062E244[0]++;
            memset(D_0062E778, 0, 0x80);
            SoftKeyboard_pos_set(76.0f, 0x118);
            SoftKeyboard_set(0, 0, 0x24, D_0062E778);
            request_bank1_sound_no_owner(0, 0x42);
        } else {
            if (!SoftKeyboard_alive_check()) {
                D_0062E243[0] = 0;
                D_0062E244[0] = 0;
                return 1;
            }
            switch ((s8)SoftKeyboard_move(D_0062E778, gNetPad.unk0, gNetPad.unk8 | gNetPad.unk10)) {
            case 0:
                if (strlen(D_0062E778) != 0) {
                    SendChat();
                    memset(D_0062E778, 0, 0x80);
                    D_0062E243[0] = 0;
                    D_0062E244[0] = 0;
                    SoftKeyboard_exit();
                }
                break;
            case 1:
                if (Chat_CanSend(D_0062E778) != 0 && strlen(D_0062E778) != 0) {
                    SendChat();
                }
                D_0062E243[0] = 0;
                D_0062E244[0] = 0;
                /* fallthrough */
            case -1:
                SoftKeyboard_exit();
                break;
            }
        }
        return 1;
    }
    if (input_pressed(0x100) != 0) {
        gChatFocus[0] ^= 1;
        if (gChatFocus[0] == 0) {
            request_bank12_sound_by_event(2);
        } else {
            request_bank12_sound_by_event(1);
        }
    } else if (gChatFocus[0] != 0 && input_pressed(CTRL_MENU_CANCEL) != 0) {
        gChatFocus[0] = 0;
        request_bank12_sound_by_event(2);
        return 1;
    }
    return gChatFocus[0];
}

/* Goes on to the next of the chat window's 50 lines, dropping the oldest when they are used up. A window that is
   shown and at its end moves along.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void advance_chat_window_line(void) {
    NetScroll *s = (NetScroll *)(gScreenWorkMem[0] + BY_GAME(0xD7640, 0xC2100));

    s->unkE74++;
    if (s->unkE74 >= 0x32) {
        s->unkE74 -= 0x32;
    }
    if (s->unkE74 == s->unkE7C) {
        s32 old = s->unkE7C;

        s->unkE7C = old + 1;
        if (s->unkE7C >= 0x32) {
            s->unkE7C -= 0x32;
        }
        if (gChatFocus[0] != 0 && old == s->unkE78) {
            s->unkE78 = s->unkE7C;
        }
    }
}

/* The list's "next" key with key repeat: 1 for a step of one, 5 for a page, 0 for nothing.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 List_ReadUpKey(void) {
    NetPadState *pad = &gNetPad;

    if (gNetPad.unk8 & 0x10001) {
        D_0023C1BC = 0x14;
        return 1;
    }
    if (pad->unk1A == 0x52) {
        D_0023C1BC = 0x14;
        return 1;
    }
    if (pad->unk1A == 0x4B) {
        D_0023C1BC = 0x14;
        return 5;
    }
    if (D_0023C1BC != 0) {
        D_0023C1BC--;
        return 0;
    }
    if (pad->unk0 & 0x10001) {
        D_0023C1BC = 4;
        return 1;
    }
    if (pad->unk18 == 0x52) {
        D_0023C1BC = 4;
        return 1;
    }
    if (pad->unk18 == 0x4B) {
        D_0023C1BC = 4;
        return 5;
    }
    return 0;
}

/* The answer to logging out or leaving (ConnectionEnded_RunLeaveSteps): goes on to its caption.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_logout_answer(void) {
    if (gNetFrontAwaitedRequest[0] == BY_GAME(0x1F, 0x20)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (D_0062E659[0] == 2) {
            D_0062E659[0] += 1;
        }
    }
}

/* Starts the room front end for the third floor kind: clears its step bytes, the area and floor, the lobby records and
   the selection, and resets the background. */
void init_dir3_room_frontend(void);

void RoomList_DrawWidgets(NetWidget *o);

/* Puts up the lobby list: its widgets, its header and the black background.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void LobbyList_Show(void) {
    u8 *t = allocate_first_free_overlay_callback();

    if (t != 0) {
        t[0] = 1;
        t[1] = 1;
        *(s16 *)(t + 0x22) = 0x3C;
        *(s32 *)(t + 0x30) = 1;
        t[2] = 0;
        *(void **)(t + 0xC) = (void *)RoomList_DrawWidgets;
        spawn_menu_widgets_from_table(6, 0, D_0062E677, gLobbyCount[0]);
        spawn_room_header_widget(6);
        enable_special_black_overlay_pass();
    }
}

/* A view of a per-floor count of the plaza list at its address (one every 0x15C). */

/* The room list's widgets: the cursor bar and marks (by unk2), and with unk2 0 the selected floor's name and
   number under their captions.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void RoomList_DrawWidgets(NetWidget *o) {
    char buf[80];
    NetListLine *line;
    s32 n;

    switch (o->step) {
    case 0:
        o->step++;
        o->y = 0;
        o->x = 0;
        switch (o->channel) {
        case 2:
            o->colour = 0xFF804000;
            o->fadeSpeed = 1;
            /* fallthrough */
        case 1:
            o->y = D_005E97C8[o->index];
            break;
        }
        /* fallthrough */
    case 1:
        o->drawn = 0;
        if (o->index < *(u16 *)gLobbyCount) {
            o->drawn = 1;
            if (o->channel == 0) {
                line = D_005DDFC4[0];
                n = D_0062E676[0] + (s8)D_0062E677[0];
                ui_draw_set_size(line[0].size);
                ui_draw_set_color((s8)line[0].unk2);
                draw_lobby_text(line[0].x, line[0].y, line[0].align, line[0].text);
                sprintf(buf, D_005FA390, D_0062BED2[n].unk0, line[1].text);
                draw_lobby_text(line[1].x, line[1].y, line[1].align, buf);
                ui_draw_set_size(line[2].size);
                ui_draw_set_color((s8)line[2].unk2);
                draw_lobby_text(line[2].x, line[2].y, line[2].align, line[2].text);
            }
        }
        break;
    case 2:
        release_overlay_callback_record(o);
        break;
    }
}

/* The answer to entering a lobby: opens the room list, or goes back to the first step.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_lobby_enter_answer(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 5) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            init_dir3_room_frontend();
        } else {
            gNetFrontStep[0] = 0;
            gNetFrontStep2[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
    }
}

/* Opens the room list from its first step with the rooms cleared. File 1 also closes the keyboard and the chat
   window.
   File 1 only. */
#ifdef VERSION_F2
extern u8 gLobbyRecords[], gLobbySelection[], gLobbyArea[], gLobbyFloor[];
/* Resets the lobby front end for the room list (screen 2 in File 2): zeroes the step counters, the area, the floor, the
   lobby records and the selection, and resets the background.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void init_dir3_room_frontend(void) {
    D_0062E231[0] = 0;
    gNetFront[0] = 2;
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground((u8 *)gNetFront);
    gLobbyArea[0] = 0;
    gLobbyFloor[0] = 0;
    memset(gLobbyRecords, 0, 0x1464);
    memset(gLobbySelection, 0, 0x20);
}
#else
/* Resets the lobby front end for the room list: sets its state to 2, zeroes the step counters, area, floor, lobby
   records and selection, and resets the background.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void init_dir3_room_frontend(void) {
    SoftKeyboard_exit();
    Lb_mix_init_member();
    D_0062E231[0] = 0;
    gNetFront[0] = 3;
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground((u8 *)gNetFront);
    gLobbyFloor[0] = 0;
    memset(PlazaInfo, 0, 0x28C8);
}
#endif

/* Goes to step 4 of the room list, at the place how names, and closes every dialog and the keyboard.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void switch_front_subscreen(s8 *w, s32 how) {
    switch (how) {
    case 0:
        w[0xE] = 4;
        w[0xF] = 0;
        w[0x10] = 2;
        w[0x11] = 0;
        break;
    case 1:
        w[0xE] = 4;
        w[0xF] = BY_GAME(0, 3);
        w[0x10] = 0;
        w[0x11] = 0;
        break;
    case 2:
        w[0xE] = 4;
        w[0xF] = 2;
        w[0x10] = 0;
        w[0x11] = 0;
        break;
    case 3:
        w[0xE] = 4;
        w[0xF] = 2;
        w[0x10] = 2;
        w[0x11] = 0;
        break;
    }
    w[1] = 0;
    w[BY_GAME(0x962, 0x98A)] = 0;
    NetFront_ResetBackground((u8 *)w);
    request_modal_close_by_id_or_all_marker(0x4C);
    w[0x443] = 1;
    w[BY_GAME(0x458, 0x45C)] = 2;
    w[BY_GAME(0x459, 0x45D)] = 2;
    SoftKeyboard_exit();
}

/* Shows a dialog (unk15) in step 4 of the room list.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void show_lobby_message(s8 message) {
    gLobbyMessage[0] = message;
    gNetFrontStep3[0] = 0;
    gNetFrontStep[0] = 4;
    gNetFrontStep2[0] = 1;
    gNetFrontStep4[0] = 0;
}

/* Steps the room list request: shows the room rows and a waiting message, clears the plaza records, starts the request
   timeout and then waits for the answer. */
void start_room_list_request();
void run_room_entry_steps();
void run_room_list_phase(u8 *);
void func_005A9930(u8 *);

/* A frame of the room list: unless FrontEnd_HandleRequests takes it, runs the screen unk1 names.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void run_lobby_subscreen(u8 *w) {
    if (FrontEnd_HandleRequests(w) == 0) {
        switch (*(s8 *)(w + 1)) {
        case 0:
            run_room_list_phase(w);
            break;
#ifdef VERSION_F2
        case 1:
            MemberPage_Run(w);
            break;
        case 2:
            if (UserSearch_Step(w) != 0) {
                UserSearch_Close(w, 1);
            }
            break;
        case 3: {
            s32 r = Mailbox_Run(w);

            if (r == 1 || r == -2) {
                Mailbox_Close(w);
            }
            break;
        }
        case 9:
            FriendPage_Run(w);
            break;
#else
        case 1:
            run_member_page(w);
            break;
        case 2:
            service_member_lookup_modal(w);
            break;
        case 3:
            func_005A9930(w);
            break;
#endif
        }
    }
}

/* Runs the room list's step unkE.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void run_room_list_phase(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        start_room_list_request(o);
        break;
    case 1:
        select_room_status_route(o);
        break;
    case 2:
        dispatch_room_join_frontend_seven_phases(o);
        break;
    case 3:
        run_room_entry_steps(o);
        break;
    case 4:
        dispatch_room_leave_modal(o);
        break;
    }
}

void select_room_as_host();
/* Runs the step unkF of step 3 of the room list.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void run_room_entry_steps(u8 *o) {
    switch (*(s8 *)(o + 0xf)) {
    case 0:
        select_room_as_host(o);
        break;
    case 1:
        RoomEntry_ReadRules(o);
        break;
    case 2:
        RoomEntryScreen_Run(o);
        break;
    case 3:
        RoomSearch_EditText(o);
        break;
    case 4:
        Room_Make(o);
        break;
    }
}

void cnLBS_Get_ServerMessage(void *);
void show_lobby_message(s8);

void CharChoice_Build(NetFrontWork *);
void handle_room_create_answer(NetResult);

/* The first step of making a room: asks the server for the one picked and waits.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void select_room_as_host(NetFrontWork *w) {
    switch (w->step3) {
    case 0:
        CharChoice_Build(w);
        w->step3++;
        start_request_timeout();
        w->unk94E = 0;
        w->awaitedRequest = BY_GAME(9, 10);
        cnLBS_RoomCreate((u16)cnLbc_CheckInFloorOrder(2), handle_room_create_answer);
        break;
    case 1:
        wait_request_or_leave();
        break;
    }
}

void func_005AF970(NetResult);
void Lobby_ReadRoomName(u16, u8 *);

/* Reads the chosen plaza's room rules from the server, then copies the rooms found into the room list and fills the
   scenario pick list.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void RoomEntry_ReadRules(NetFrontWork *w) {
    s32 id = cnLbc_CheckInFloorOrder(2);
    s32 i;
    s32 k;
    NetSnapRoom *s;
    NetAreaList *r;
    u8 *n;
    s32 j;
    NetSnapList list;

    switch (w->step3) {
    case 0:
        w->step3++;
        w->countdown = 0x10;
        create_predefined_modal_text_callback(0x76);
        break;
    case 1:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            start_request_timeout();
            w->awaitedRequest = BY_GAME(0xA, 0xB);
            cnLBS_Read_RoomRuleAllocation(id, func_005AF970);
        }
        break;
    case 2:
        wait_request_or_leave();
        break;
    case 3:
        w->step2++;
        w->step3 = 0;
        ((NetListedView *)w)->cur = 0;
        w->unk94C = 1;
        snapshot_area_data_block(id, &list);
        memset(gNetAreaList, 0, 0x29555);
        *(u8 *)gNetAreaList = list.data[0];
        gNetPasswordBoxOn[0] = list.data[1];
        gNetAreaCount[0] = list.data[2];
#ifdef VERSION_F2
        if (*(u8 *)gNetAreaList == 0) {
            Lobby_ReadRoomName(id, PlazaInfo[id - 1].name);
        }
#endif
        for (i = 0; i < gNetAreaCount[0]; i++) {
            s = (NetSnapRoom *)&list.data[i * NET_SNAP_ROOM_SIZE];
            r = &gNetAreaList[i];
            strcpy(r->name, s->name);
            r->enabled = s->unk45;
            r->count = s->count;
            r->unk99 = r->cur = s->unk47;
            for (n = &r->count, k = 0; k < *n; k++) {
                strcpy(r->member[k], s->member[k]);
            }
            for (k = 0; k < 32; k++) {
                r->linkCount[k] = s->unk888[k];
                for (j = 0; j < 32; j++) {
                    r->link[k][j].row = s->grid[k][j][0];
                    r->link[k][j].lo = s->grid[k][j][1];
                    r->link[k][j].hi = s->grid[k][j][2];
                }
            }
        }
        clear_overlay_callback_pool();
        spawn_room_entry_widgets(2);
#ifdef VERSION_F2
        ScenarioPick_Fill(w);
#else
        memset(w->pick, -1, sizeof(w->pick));
        w->picks = 0;
        for (i = 0; i <= 4; i++) {
            if (gSystemSave.file[0].unk1CC8[i >> 5] & (1 << (i % 32))) {
                w->pick[w->picks] = i;
                w->picks++;
            }
        }
        w->picked = 0;
        w->unk6 = w->pick[0];
        w->unk4 = 0;
#endif
        break;
    }
}

/* The answer to making a room: goes on as its host, or shows the server's message.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_room_create_answer(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(9, 10)) {
        if (res.val == 0) {
            gNetFrontAwaitedRequest[0] = 0;
            D_0062EB7E[0] = 1;
            gNetFrontStep2[0] = 1;
            gNetFrontStep3[0] = 0;
        } else if (res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            show_lobby_message(0x14);
        }
    }
}

/* The answer to request 0xA of unk42B (File 2: 0xB): goes on to the next step, or shows message 0x48.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_005AF970(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0xA, 0xB)) {
        if (res.val == 0) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0]++;
        } else if (res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            show_lobby_message(0x48);
        }
    }
}

/* The answer to sending the new room's settings: goes on to the next step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void RoomSettings_OnResult(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xB)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}

/* The answer to setting the room's attributes: goes on to the next step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void RoomAttributes_OnResult(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xD)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}

/* The answer to sending our short record: goes on to the next step, whether it arrived or not.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_short_record_send_answer(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0xC, 0xD)) {
        if (res.val == 0 || res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0]++;
        }
    }
}

/* The answer to asking for the room's rules: goes on to the next step, or shows message 0x48.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_room_rules_answer(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0xE, 0xF)) {
        if (res.val == 0) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0]++;
        } else if (res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            show_lobby_message(0x48);
        }
    }
}

/* The answer to asking for the room's members: goes on to the next step.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_room_members_answer(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == BY_GAME(0xF, 0x10))) {
        gNetFrontAwaitedRequest[0] = 0;
        if (gNetFront[0] != 6) {
            gNetFrontStep3[0] += 1;
        }
    }
}

/* The answer to leaving the lobby: goes back to the lobby list, or to the first step when it failed.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_leave_lobby_answer(NetResult r) {
    if (gNetFront[0] != 6 && (u8)gNetFrontAwaitedRequest[0] == BY_GAME(0x11, 0x12)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (r.val == 0) {
            FrontEnd_ResetToSecondScreen();
        } else {
            gNetFrontStep2[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
    }
}

/* The answer to leaving the room: opens the room list again, or goes to screen mode 4 when it failed.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_005AFC50(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x12, 0x13)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
#ifdef VERSION_F2
            RoomList_Enter(gLobbyFloor[0]);
#else
            init_dir3_room_frontend();
#endif
        } else {
            enter_screen_mode(4);
        }
    }
}


/* The answer to leaving the room (request 0x13): goes back to the room list's first step, or to screen mode 4 when
   it failed.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void func_005AFCC0(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 0x13) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep2[0] = 0;
            D_0062EBA9[0] = -1;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
        } else {
            enter_screen_mode(4);
        }
    }
}

/* The answer to entering a room: goes on to the next step, or shows the server's message.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_room_enter_answer(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x10, 0x11)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep3[0]++;
        } else {
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            show_lobby_message(0x14);
        }
    }
}

/* Goes on to the next sub-step, unk12.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void advance_screen_sub_step(void) {
    if (gNetFront[0] != 6) {
        gNetFrontSubStep[0] += 1;
    }
}

#ifdef VERSION_F2
#define MEMBER_VIEW_STEP MemberList_ShiftShown /* File 2's function for the same step */
#else
#define MEMBER_VIEW_STEP MemberView_Step
#endif

/* The hand-over screen's member page: builds the room's detail or the match details, shows the picked member's
   record (copied from the four members' records whenever the member shown changes), and runs the menu under it: its
   second entry goes on to the next phase, its third swaps the two views, cancel jumps to the second. The record's
   text scrolls when it is longer than five lines; in the other view the shoulder buttons turn the page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Handoff_RunMemberScreen(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetPlayerRec *shown;
    NetPlayerRec *p;
    s32 i;

    switch (w->step2) {
    case 0:
        /* Step 0: build the room's detail (step3 0) or the match details; show the picked member's record. */
        /* match: both builders are called with w although they take nothing from it here: it is still in a0 */
        if (w->step3 == 0) {
            RoomDetail_Build(w);
        } else {
#ifdef VERSION_F2
            func_005B00C0(w);
#else
            MatchDetails_Build(w);
#endif
        }
        w->step2++;
        w->countdown = 0xA;
        w->unk456 = 1;
        *(s16 *)w->unk43A = 1;
        D_0023C1C8 = 0;
        w->unk97E = 0;
        p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
        shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xDA608, 0xC50C8));
        p += l->cur;
        memcpy(shown, p, sizeof(NetPlayerRec));
        memcpy((void *)(gScreenWorkMem[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info, 0xD0);
        memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
        break;
    case 1:
        /* Step 1: wait 10 frames. */
        w->countdown--;
        if (w->countdown < 0) {
            w->step2++;
            w->unk450 = 1;
        }
        break;
    case 2:
        /* Step 2: keep the shown record up to date, then run the menu (unless a chat line is open). */
        w->unk962 = 1;
        if (w->step3 == 0) {
            p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
            shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xDA608, 0xC50C8));
            if (shown->unk3 == 0) {
                for (i = 0; i < 4; i++, p++) {
                    if (p->name[0] != 0 && strcmp(shown->name, p->name) == 0 && p->unk3 != 0) {
                        memcpy(shown, p, sizeof(NetPlayerRec));
                        break;
                    }
                }
            }
            D_0023C1C4 = func_00822DD0(shown->unk20);
#ifdef VERSION_F2
            softkbd_try_open();
#endif
            if (run_chat_line() == 0) {
#ifndef VERSION_F2
                if (open_chat_line_on_key() != 0) {
                    break;
                }
#endif
                if (cursor_nav_byte(&l->choice, 2, 3) == 0) {
                    if (D_0023C1C4 > 5) {
                        cursor_nav_short(&D_0023C1C8, (u16)(D_0023C1C4 - 5), 2);
                    }
                    if (input_pressed(CTRL_CONFIRM) != 0) {
                        switch (l->choice) {
                        case 0:
                            break;
                        case 1:
                            w->step++;
                            w->step2 = 2;
                            w->step3 = 0;
                            w->unk962 = 0;
                            *(s16 *)w->unk43A = 0;
                            request_bank12_sound_by_event(1);
                            return;
                        case 2:
                            w->step2 = 0;
                            w->step3 ^= 1;
                            l->unk8D8 = l->choice;
#ifdef VERSION_F2
                            if (l->rec[l->cur].name[0] == 0) {
                                l->cur = 0;
                            }
                            p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
                            p += l->cur;
                            if (w->step3 == 0) {
                                shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xDA608, 0xC50C8));
                                memcpy(shown, p, sizeof(NetPlayerRec));
                                memcpy((void *)(gScreenWorkMem[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info,
                                       0xD0);
                                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                            }
#else
                            p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
                            shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xDA608, 0xC50C8));
                            p += l->cur;
                            memcpy(shown, p, sizeof(NetPlayerRec));
                            memcpy((void *)(gScreenWorkMem[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info, 0xD0);
                            memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
#endif
                            request_bank12_sound_by_event(1);
                            break;
                        }
                        w->countdown = 1;
                    } else if (input_pressed(CTRL_MENU_CANCEL) != 0) {
                        if (l->choice != 1) {
                            request_bank12_sound_by_event(2);
                            l->choice = 1;
                        }
                    } else if (MEMBER_VIEW_STEP(w) != 0) {
                        D_0023C1C8 = 0;
                        p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
                        shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xDA608, 0xC50C8));
                        p += l->cur;
                        memcpy(shown, p, sizeof(NetPlayerRec));
                        memcpy((void *)(gScreenWorkMem[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info, 0xD0);
                        memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                    }
                }
            }
        } else {
            if (MEMBER_VIEW_STEP(w) != 0) {
                p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
                shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xDA608, 0xC50C8));
                p += l->cur;
                memcpy(shown, p, sizeof(NetPlayerRec));
                memcpy((void *)(gScreenWorkMem[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info, 0xD0);
                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
            } else if (input_pressed(0x80) != 0) {
                (*(s8 *)&w->unk97B)++;
                *(s8 *)&w->unk97B &= 3;
                w->unk97E = 0;
            } else if (input_pressed(0x40) != 0) {
                (*(s8 *)&w->unk97B)--;
                *(s8 *)&w->unk97B &= 3;
                w->unk97E = 0;
            } else if (gMemberLineCount[0] <= 9
                       || cursor_nav_byte((s8 *)&w->unk97E, (u8)(gMemberLineCount[0] - 9), 2) == 0) {
                cursor_nav_byte(&l->choice, 2, 3);
                if (input_pressed(CTRL_CONFIRM) != 0) {
                    switch (l->choice) {
                    case 0:
                        break;
                    case 1:
                        w->step++;
                        w->step2 = 2;
                        w->step3 = 0;
                        w->unk962 = 0;
                        *(s16 *)w->unk43A = 0;
                        request_bank12_sound_by_event(1);
                        return;
                    case 2:
                        w->step2 = 0;
                        w->step3 ^= 1;
                        l->unk8D8 = l->choice;
#ifdef VERSION_F2
                        if (l->rec[l->cur].name[0] == 0) {
                            l->cur = 0;
                        }
                        p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
                        p += l->cur;
                        if (w->step3 != 0) {
                            shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xDA608, 0xC50C8));
                            memcpy(shown, p, sizeof(NetPlayerRec));
                            memcpy((void *)(gScreenWorkMem[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info, 0xD0);
                            memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                        }
#else
                        p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
                        shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xDA608, 0xC50C8));
                        p += l->cur;
                        memcpy(shown, p, sizeof(NetPlayerRec));
                        memcpy((void *)(gScreenWorkMem[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info, 0xD0);
                        memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
#endif
                        request_bank12_sound_by_event(1);
                        break;
                    }
                    w->countdown = 1;
                } else if (input_pressed(CTRL_MENU_CANCEL) != 0 && l->choice != 1) {
                    request_bank12_sound_by_event(2);
                    l->choice = 1;
                }
            }
            PlayRecord_FillPage(w);
        }
        if (l->picked.name[0] == 0) {
            D_0023C1C8 = 0;
            p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
            shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xDA608, 0xC50C8));
            p += l->cur;
            memcpy(shown, p, sizeof(NetPlayerRec));
            memcpy((void *)(gScreenWorkMem[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info, 0xD0);
            memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
        }
        break;
    }
}

void cnLBS_Get_MatchEntryJoinUser(u16, u16 *, u16 *);

void Lobby_ReadRoomJoinedUsers(u16, u8 *);

void cnLBS_Get_RoomMemberList(u16, u8 *, u8 *, u8 *);

typedef struct { char name[0x3A8]; } NetSlotName;
typedef struct { u8 unk0[BY_GAME(0x2C24, 0x2E6C)]; NetSlotName slots[4]; } NetSlotsView;

/* The next room slot from i that is listed and is not D_00631CF4's, going up when dir is set and down when not; i
   itself when there is none.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 RoomSlot_FindNextListed(s32 i, s32 dir) {
    s32 n = 0;
    s32 start = i;

    do {
        if (dir == 0) {
            i--;
        } else {
            i++;
        }
        i &= 3;
        if (((NetSlotsView *)gNetFront)->slots[i].name[0] != 0 &&
            strcmp(D_00631CF4, ((NetSlotsView *)gNetFront)->slots[i].name) != 0) {
            goto found;
        }
        n++;
    } while (n <= 4);
    i = start;
found:
    return i;
}

/* Shows message 0x14 for 0x4C frames and then runs reset_screen_object_and_close_keyboard; its third step leaves the
   annex (request 0x6211)
   and waits.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_005B3B30(s8 *w) {
    switch (w[0xF]) {
    case 0:
        w[0xF]++;
        *(s16 *)(w + 0x16) = 0x4C;
        create_modal_for_tagged_text(0x14, w + BY_GAME(0x5C8, 0x5E4));
        break;
    case 1:
        (*(s16 *)(w + 0x16))--;
        if (*(s16 *)(w + 0x16) < 0) {
            reset_screen_object_and_close_keyboard((u8 *)gNetFront);
        }
        break;
    case 2:
        w[0xF]++;
        start_request_timeout();
        w[0x42B] = BY_GAME(0x21, 0x22);
        Annex_RequestExit(complete_handoff_exit);
        break;
    case 3:
        wait_request_or_leave();
        break;
    }
}

/* The answer to asking for a room's members: reads the four slots' ids, names and records.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_room_member_slots_answer(NetResult res) {
    s32 i;

    if (gNetFront[0] != 6) {
        memset(gRoomMembers, 0, 0xEA0);
        if (res.val == 0) {
            for (i = 0; i < 4; i++) {
                u8 *r = (u8 *)gNetFront + i * 0x3A8;

                cnLBS_Get_RoomMemberList(i, r + BY_GAME(0x2C24, 0x2E6C), r + BY_GAME(0x2C2C, 0x2E74),
                        r + BY_GAME(0x2C40, 0x2E88));
            }
        }
    }
}

void cnLBS_Get_RoomProperty(u16, u8 *);

/* The answer to asking for the property of the room picked: keeps it, and its first byte in gLobbyDialogGrow; 0 when
   it failed.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_room_property_answer(NetResult r) {
    if (gNetFront[0] != 6) {
        u32 n = gLobbyFloor[0];

        if (r.val == 0) {
            cnLBS_Get_RoomProperty(n, (u8 *)&PlazaInfo[n - 1] + 0x14);
            gLobbyDialogGrow[0] = D_006294B8[n][0];
        } else {
            *(s32 *)D_006294B8[n] = 0;
        }
    }
}

/* The answer to asking for the number of users in the room picked: keeps it, 0 when it failed.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_room_user_count_answer(NetResult res) {
    if (gNetFront[0] != 6) {
        s32 n = gLobbyFloor[0];

        if (res.val == 0) {
            Lobby_ReadRoomJoinedUsers(n, (u8 *)&PlazaInfo[n - 1].joined);
        } else {
            D_006294A6[n].unk0 = 0;
        }
    }
}

/* The answer to asking who has entered a room's match: keeps the two counts, 0 when it failed.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_match_entry_answer(NetResult res) {
    if (res.val == 0) {
        cnetGet_Room_LastRecvNumber((u16 *)((u8 *)&res + 6));
        cnLBS_Get_MatchEntryJoinUser(res.unk6, D_0062E682, D_0062E684);
    } else {
        D_0062E682[0] = 0;
        D_0062E684[0] = 0;
    }
}


/* The answer to asking for our room's name: keeps it, empty when it failed.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_room_name_answer(NetResult res) {
    if (gNetFront[0] != 6) {
        s32 i = cnLbc_CheckInFloorOrder(2) - 1;

        if (res.val == 0) {
            Lobby_ReadRoomName(i + 1, PlazaInfo[i].name);
        } else {
            D_00629618[i].unk0 = 0;
        }
    }
}

void cnLBS_Get_RoomJoinInfo(u16, u16 *, u16 *, u16 *, u16 *, u16 *);

/* The answer to asking for our room's join information: keeps its five counts, 0 when it failed.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_room_join_info_answer(NetResult res) {
    if (gNetFront[0] != 6) {
        s32 i = cnLbc_CheckInFloorOrder(2) - 1;

        if (res.val == 0) {
            cnLBS_Get_RoomJoinInfo(i + 1, &PlazaInfo[i].ri[0], &PlazaInfo[i].ri[1], &PlazaInfo[i].ri[2],
                                   &PlazaInfo[i].ri[3], &PlazaInfo[i].ri[4]);
        } else {
            PlazaInfo[i].ri[0] = 0;
            PlazaInfo[i].ri[1] = 0;
            PlazaInfo[i].ri[2] = 0;
            PlazaInfo[i].ri[3] = 0;
            PlazaInfo[i].ri[4] = 0;
        }
    }
}

/* The answer to asking for the room's rules: goes on to the next step, whether it came or not.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Room_TakeRulesAnswer(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x15, 0x16)) {
        if (res.val == 0) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0]++;
        } else if (res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0]++;
        }
    }
}

/* The answer to setting the room's property to 1: goes on to the next step, or to step 2 of unkF 7 when it failed.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void RoomPropertyOn_OnResult(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x16, 0x17)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep3[0]++;
        } else {
            gNetFrontStep2[0] = 7;
            gNetFrontStep3[0] = 2;
        }
    }
}

/* The answer to setting the room's property to 0: goes on to the next step, or to unkF 6 when it failed.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void RoomPropertyOff_OnResult(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x17, 0x18)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep3[0]++;
        } else {
            gNetFrontStep2[0] = 6;
            gNetFrontStep3[0] = 0;
        }
    }
}

/* The answer to leaving the room: opens the room list again, or goes back to the first step when it failed.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Room_TakeLeaveAnswer(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x18, 0x19)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
#ifdef VERSION_F2
            RoomList_Enter(gLobbyFloor[0]);
#else
            init_dir3_room_frontend();
#endif
        } else {
            gNetFrontStep[0] = 0;
            gNetFrontStep2[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
    }
}

/* The answer to asking for the timing value: goes on to the next screen, or shows the server's message.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_timing_value_answer(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x20, 0x21)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep2[0] = 0;
            gNetFrontStep[0]++;
        } else {
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            gNetFrontStep2[0] = 0;
            gNetFrontStep[0] = 4;
            gLobbyMessage[0] = 0x14;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
        }
    }
}

/* Goes to screen 9 from its first step.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void go_to_screen_9(void) {
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gLobbyScreen[0] = 9;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
}

/* Screen 9: goes on to screen 6 when gBrowserKeepAccount is set, else releases the pictures, effects, shells and items.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_005BC370(void) {
    if (gBrowserKeepAccount != 0) {
        AccountPage_Start();
        return;
    }
    clr_move_work();
}

#ifdef VERSION_F2
/* Opens the plaza list: clears the 30 entries, numbers them and asks the server for them (request 9).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void start_room_list_request(s8 *w) {
    s32 i;

    switch (w[0xF]) {
    case 0:
        w[0xF]++;
        w[0x974] = 0;
        alloc_room_browser_rows();
        create_predefined_modal_text_callback(0x76);
        w[0x45A] = 1;
        break;
    case 1:
        w[0xF]++;
        memset(PlazaInfo, 0, 0x28C8);
        for (i = 29; i >= 0; i--) {
            *(u16 *)((u8 *)PlazaInfo + i * 0x15C) = i + 1;
        }
        start_request_timeout();
        w[0x42B] = 9;
        cnLBS_Read_RoomAllocation(0, 0xB7, consume_room_browse_results);
        break;
    case 2:
        wait_request_or_leave();
        break;
    }
}
#else
/* Opens the plaza list: clears the 30 entries, numbers them and asks the server for them (request 8).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void start_room_list_request(s8 *w) {
    s32 i;

    switch (w[0xF]) {
    case 0:
        w[0xF]++;
        w[0x445] = 0;
        w[0x444] = 0;
        w[0x94C] = 0;
        alloc_room_browser_rows();
        create_predefined_modal_text_callback(0x76);
        break;
    case 1:
        w[0xF]++;
        memset(PlazaInfo, 0, 0x28C8);
        for (i = 29; i >= 0; i--) {
            *(u16 *)((u8 *)PlazaInfo + i * 0x15C) = i + 1;
        }
        start_request_timeout();
        w[0x42B] = 8;
        cnLBS_Read_RoomAllocation(0, 0xB7, consume_room_browse_results);
        break;
    case 2:
        wait_request_or_leave();
        break;
    }
}
#endif

void cnLBS_Get_PlazaStatus(u16, u8 *);
void Lobby_ReadPlazaJoinedUsers(u16, u8 *);
void Cnet_GetAnnexMember(u16, u8 *, u8 *, u8 *);
/* The answer to asking for the plazas: numbers them and takes their status and name, or the server's message.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void handle_plaza_list_answer(NetResult res) {
    s32 i;
    u8 *plaza;

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 3 && res.val != 2) {
        if (res.val == 0) {
            Cnet_GetPlazaCount(gPlazaCount);
            for (i = 0; i < gPlazaCount[0]; i++) {
                plaza = gPlazaList + i * 0x15C;
                *(u16 *)plaza = i + 1;
                cnLBS_Get_PlazaStatus(i + 1, plaza + 0xE);
                Lobby_ReadPlazaJoinedUsers(i + 1, plaza + 2);
            }
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep[0] = 0;
            gNetFrontStep2[0] = 0;
            gNetFrontStep3[0] = 0;
        } else {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep[0] = 0;
            gNetFrontStep2[0] = 0;
            gNetFrontStep3[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* The reply with the four slots' players: reads them and fills their name rows.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void handle_room_member_names_answer(NetResult res) {
    s32 i;
    u8 *row;
    u8 *slot;

    if (gNetFront[0] != 6) {
        memset(gRoomMembers, 0, 0xEA0);
        if (res.val == 0) {
            row = (u8 *)(gScreenWorkMem[0] + 0xD8588);
            for (i = 0; i < 4; i++, row += 0x820) {
                slot = (u8 *)gNetFront + i * 0x3A8;
                Cnet_GetAnnexMember(i, slot + 0x2C24, slot + 0x2C2C, slot + 0x2C40);
                memset(row, 0, 0x820);
                strcpy((char *)row + 4, (char *)slot + 0x2C24);
                if ((s8)row[4] != 0) {
                    row[0] = 1;
                    row[1] = 1;
                }
            }
            gNetFrontStep2[0]++;
        }
    }
}

void Cnet_GetLobbyCount();
void Cnet_GetLobbyStatusAt(u16, u8 *);
void Lobby_ReadLobbyJoinedUsers(u16, u8 *);
void Lobby_CopyExplanation(u16, u8 *);
/* The answer to asking for the lobbies: numbers them and takes their status, name and explanation, or the server's
   message.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void handle_lobby_list_answer(NetResult res) {
    s32 i;
    u8 *lobby;

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 7 && res.val != 2) {
        if (res.val == 0) {
            Cnet_GetLobbyCount(gLobbyCount);
            for (i = 0; i < *(u16 *)gLobbyCount; i++) {
                lobby = gLobbyList + i * 0x15C;
                *(u16 *)lobby = i + 1;
                Cnet_GetLobbyStatusAt(i + 1, lobby + 0xE);
                Lobby_ReadLobbyJoinedUsers(i + 1, lobby + 2);
                Lobby_CopyExplanation(i + 1, lobby + 0x59);
            }
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep[0] = 4;
            gNetFrontStep2[0] = 0;
        } else {
            gNetFrontAwaitedRequest[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* The rows cycle_scenario_choices moves through. */
#define ROW_FIRST BY_GAME(0, 1)
#define ROW_LAST BY_GAME(4, 0xB)

/* Moves the row cursor left and right over the entries that exist, wrapping round.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void cycle_scenario_choices(u8 *w) {
    s32 row = *(s16 *)(w + BY_GAME(0x520, 0x534));
    s32 tries;

    if (input_pressed(0x40004) != 0) {
        row--;
        tries = 0;
        if (row < ROW_FIRST) {
            row = ROW_LAST;
        }
        for (; *(s16 *)(w + BY_GAME(0x49E, 0x4B2) + row * 2) < 0;) {
            if (--row < ROW_FIRST) {
                row = ROW_LAST;
            }
            if (++tries > 0x10) {
                row = ROW_FIRST;
                break;
            }
        }
        if (*(s16 *)(w + BY_GAME(0x520, 0x534)) != row) {
            request_bank12_sound_by_event(0);
        }
        *(s16 *)(w + BY_GAME(0x520, 0x534)) = row;
    } else if (input_pressed(0x80008) != 0) {
        row++;
        tries = 0;
        if (row > ROW_LAST) {
            row = ROW_FIRST;
        }
        for (; *(s16 *)(w + BY_GAME(0x49E, 0x4B2) + row * 2) < 0;) {
            if (++row > ROW_LAST) {
                row = ROW_FIRST;
            }
            if (++tries > 0x10) {
                row = ROW_FIRST;
                break;
            }
        }
        if (*(s16 *)(w + BY_GAME(0x520, 0x534)) != row) {
            request_bank12_sound_by_event(0);
        }
        *(s16 *)(w + BY_GAME(0x520, 0x534)) = row;
    }
    *(s16 *)(w + 6) = ((s16 *)(w + BY_GAME(0x49E, 0x4B2)))[*(s16 *)(w + BY_GAME(0x520, 0x534))];
}
#undef ROW_FIRST
#undef ROW_LAST

/* A room's number request (Lobby_AskRoomTimeLeft's callback): asks for the count of gLobbyFloor's room into
   gRoomRestTime, or
   clears it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_room_count_answer(NetResult res) {
    if (gNetFront[0] != 6) {
        s32 id = gLobbyFloor[0];

        if (res.val == 0) {
            Room_GetRestTime(id, (u16 *)gRoomRestTime);
        } else {
            gRoomRestTime[0] = 0;
        }
    }
}
