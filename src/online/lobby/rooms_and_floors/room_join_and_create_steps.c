/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > rooms and floors > room_join_and_create_steps.c */
/* The online lobby's steps for going into a plaza, searching for a room, making one and joining one: the plaza menu,
   the room search screen, the character choice, typing the room's password, and the checks that the chosen room is
   still open and fits this disc. Each is a step function run once a frame by the front end (NetFrontWork,
   netwk_front.h: the screen in byte 1, then the step counters step, step2, step3 and step4). When something goes wrong,
   the leave steps at the end show the error and leave.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "engine_files_and_disc_decls.h"
#include "room_join_and_create_steps_decls.h"
#include "netwk_arealist.h"
#include "arealist_decls.h"
#include "ctrl_bits.h"

static void RoomSearch_UpdateRanges(void);

#ifdef VERSION_F2
/* Goes to the front end's second screen and clears its steps, the chosen floor and the lobby selection.
   Games: File 2 only.
   Versions: Japanese. */
void FrontEnd_ResetToSecondScreen(void) {
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFront[0] = 2;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground((u8 *)gNetFront);
    gLobbyFloor[0] = 0;
    memset(gLobbySelection, 0, 0x20);
    memset(gLobbyRowScenarios, 0xFF, 8);
}
#else
/* Goes to the front end's second screen and clears its steps, the chosen floor and the lobby selection.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void FrontEnd_ResetToSecondScreen(void) {
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFront[0] = 2;
    gNetFrontStep[0] = 7;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground((u8 *)gNetFront);
    gLobbyArea[0] = 0;
    gLobbyFloor[0] = 0;
    memset(gLobbyList, 0, 0x1B30);
    memset(gLobbySelection, 0, 0x20);
}
#endif

#ifdef VERSION_F2
/* Goes to the front end's second screen (File 1 uses another screen when a flag is clear) and clears its steps.
   Games: File 2 only.
   Versions: Japanese. */
void FrontEnd_GoToScreen2(void) {
    gNetFront[0] = 2;
    D_0062E231[0] = 0;
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    D_0062EB06[0] = D_0062EE36[0];
}
#else
/* Goes to the front end's second screen (File 1 uses another screen when a flag is clear) and clears its steps.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void FrontEnd_GoToScreen2(void) {
    if (((s8 *)gLobbyRecord)[3] == 0) {
        gNetFront[0] = 0xC;
    } else {
        gNetFront[0] = 2;
    }
    D_0062E231[0] = 0;
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
}
#endif

#ifndef VERSION_F2
/* The menu inside a plaza: with the chat line open, the cursor picks one of three entries: the lobby list (asks the
   server for it, then enters the lobby chosen), the second entry's screen, or the third (FrontEnd_GoToScreen10); cancel
   on the lobby list asks for the plaza list again.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void PlazaMenu_RunSteps(NetFrontWork *w) {
    w->unk456 = 1;
    switch (w->step) {
    case 0:
        /* Step 0: open the menu and wait for it to be ready. */
        w->unk456 = 0;
        switch (w->step2) {
        case 0:
            fade_screen_in(0, 0xA);
            w->step2++;
            w->countdown = 0xA;
            clear_overlay_callback_pool();
            MemberList_BuildWidgets(w);
            ((NetListedView *)w)->choice = 0;
            w->unk456 = 0;
            w->unk450 = 1;
            w->lobbyListOpen = 0;
            break;
        case 1:
            /* Step 1: with the chat line open, confirm takes the menu choice. */
            if (--w->countdown < 0) {
                w->step++;
                w->step2 = 0;
            }
            break;
        }
        break;
    case 1:
        if (run_chat_line() == 0) {
            w->unk962 = 1;
            if (open_chat_line_on_key() == 0 && cursor_nav_byte(&((NetListedView *)w)->choice, 2, 3) == 0
                && input_pressed(CTRL_CONFIRM) != 0) {
                w->step = 2;
                w->step2 = 0;
                w->unk962 = 0;
                request_bank12_sound_by_event(1);
            }
        }
        break;
    case 2:
        /* Step 2: the choice: the lobby list (asked for from the server), the second screen, or screen 10. */
        switch (((NetListedView *)w)->choice) {
        case 0:
            w->step++;
            start_request_timeout();
            w->awaitedRequest = 7;
            Lbs_RefreshLobbyList(0, 0xB, handle_lobby_list_answer);
            break;
        case 1:
            Screen_ObjInitKind7(w);
            break;
        case 2:
            FrontEnd_GoToScreen10(w);
            break;
        }
        break;
    case 3:
    case 6:
        wait_request_or_leave();
        break;
    case 4:
        /* Step 4: show the lobby list. */
        w->step++;
        clear_overlay_callback_pool();
        LobbyList_Show(w);
        w->lobbyListOpen = 1;
        /* fallthrough */
    case 5:
        /* Step 5: move over the lobbies; confirm enters the one picked, cancel asks for the plaza list again (step
           9). */
        w->unk962 = 1;
        if (Menu_MoveListCursor(&w->unk446[0], &w->unk446[1], (u8)gLobbyCount[0], 7, 0) == 0) {
            if (input_pressed(CTRL_CONFIRM) != 0) {
                w->unk962 = 0;
                w->step++;
                w->step2 = 0;
                gLobbyArea[0] = w->unk446[0] + w->unk446[1] + 1;
                start_request_timeout();
                w->awaitedRequest = 5;
                cnLBS_LobbyEntry((u16)cnLbc_CheckInFloorOrder(1), handle_lobby_enter_answer);
                request_bank12_sound_by_event(1);
                w->lobbyListOpen = 0;
            } else if (input_pressed(CTRL_MENU_CANCEL) != 0) {
                w->step = 9;
                w->step2 = 0;
                w->unk962 = 0;
                request_bank12_sound_by_event(2);
                w->lobbyListOpen = 0;
            }
        }
        break;
    case 7:
        /* Step 7: ask for the lobby list again. */
        w->step++;
        start_request_timeout();
        w->awaitedRequest = 7;
        Lbs_RefreshLobbyList(0, 0xB, handle_lobby_list_answer);
        break;
    case 8:
        wait_request_or_leave();
        break;
    case 9:
        start_request_timeout();
        w->awaitedRequest = 3;
        Lbs_StartPlazaBurst(0, 3, handle_plaza_list_answer);
        break;
    case 10:
        wait_request_or_leave();
        break;
    }
}
#endif

#ifdef VERSION_F2
/* Runs the screen the front end's second byte names: 0 the plaza menu, 1 the member page, 2 the user search and 3 the
   mailbox; File 2 adds the friend page (9) and the player list (10).
   Games: File 2 only.
   Versions: Japanese. */
void FrontEnd_RunSecondScreen(u8 *o) {
    s32 r;

    if (FrontEnd_HandleRequests(o) == 0) {
        switch (*(s8 *)(o + 0x1)) {
        case 0:
            PlazaMenu_Run(o);
            break;
        case 2:
            if (UserSearch_Step(o) != 0) {
                UserSearch_Close(o, 0);
            }
            break;
        case 3:
            r = Mailbox_Run(o);
            if (r == 1 || r == -2) {
                Mailbox_Close(o);
            }
            break;
        case 1:
            MemberPage_Run(o);
            break;
        case 9:
            FriendPage_Run(o);
            break;
        case 10:
            if (PlayerList_UiDispatch() != 0) {
                PlayerList_Leave(o);
            }
            break;
        }
    }
}
#else
/* Runs the screen the front end's second byte names: 0 the plaza menu, 1 the member page, 2 the user search and 3 the
   mailbox; File 2 adds the friend page (9) and the player list (10).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void FrontEnd_RunSecondScreen(u8 *o) {
    switch (*(s8 *)(o + 0x1)) {
    case 0:
        PlazaMenu_RunSteps((NetFrontWork *)o);
        break;
    case 2:
        service_member_lookup_modal(o);
        break;
    case 3:
        func_005A9930(o);
        break;
    case 1:
        run_member_page(o);
        break;
    }
}
#endif

void show_lobby_message(s32);

/* Lets the player pick a plaza from the list: confirm opens it by its state (state 3 goes to the joining steps, state 1
   to the other list, any other shows a message), cancel goes back.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void select_room_status_route(NetFrontWork *w) {
    s32 row;

    switch (w->step2) {
    case 0:
        /* Step 0: pick a plaza; confirm takes it, cancel goes back. */
        w->unk962 = 1;
        if (Menu_MoveListCursor(&w->unk444, &w->unk445, D_0062DCC2[0], 5, BY_GAME(0, 2)) != 0) {
            break;
        }
        if (input_pressed(CTRL_CONFIRM) != 0) {
            w->step2++;
            request_bank12_sound_by_event(1);
#ifdef VERSION_F2
            w->unk962 = 0;
#endif
        } else if (input_pressed(CTRL_MENU_CANCEL) != 0) {
            request_bank12_sound_by_event(2);
            switch_front_subscreen((s8 *)w, 0);
        }
        break;
    case 1:
        /* Step 1: by the plaza's state: 3 to the joining steps, 1 to the room search, any other a message. */
        row = (s8)(w->unk444 + w->unk445);
        switch (PlazaInfo[row].status) {
        case 3:
            gLobbyFloor[0] = PlazaInfo[row].number;
            w->step = 2;
            w->step2 = BY_GAME(5, 6);
            w->step3 = 0;
            w->step4 = 0;
            break;
        case 1:
            gLobbyFloor[0] = PlazaInfo[row].number;
            w->step = 3;
            w->step2 = 0;
            w->step3 = 0;
            w->step4 = 0;
            break;
        case 0:
        case 2:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        default:
            show_lobby_message(D_005E97D8[PlazaInfo[row].status]);
            break;
        }
        break;
    }
}

void cycle_scenario_choices(NetFrontWork *);

/* The room entry screen, used to search for a room or make one: first fills the room name in from the plaza's when
   none is typed; then moves the cursor over its fields (name, password, the area ranges, the page controls and the
   search button). Confirm on the name, the password or the search button goes on, cancel goes back.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void RoomEntryScreen_Run(NetFrontWork *w) {
    u8 old;
    s32 cur;

    switch (w->step3) {
    case 0:
        /* Step 0: the room name starts as the plaza's when none is typed; put the cursor on a field it can stand on. */
        w->step3++;
        if (*(u8 *)gNetAreaList == 0) {
            strcpy((char *)D_005FFF52, (char *)PlazaInfo[gLobbyFloor[0] - 1].name);
            if (gNetPasswordBoxOn[0] == 0) {
                w->unk8D0[BY_GAME(7, 8)] = 2;
            } else {
                w->unk8D0[BY_GAME(7, 8)] = 1;
            }
        }
        w->unk8D0[BY_GAME(7, 8)] = RoomSearch_SettleCursor(w->unk8D0[BY_GAME(7, 8)], 0);
        break;
    case 1:
        /* Step 1: confirm on the name, the password or the search button goes on; cancel goes back; the directions move
           over the fields and the area lists. */
        if (input_pressed(CTRL_CONFIRM) != 0) {
            switch ((s8)w->unk8D0[BY_GAME(7, 8)]) {
            case 0:
            case 1:
            case 10:
                w->step2++;
                w->step3 = 0;
                request_bank12_sound_by_event(1);
                break;
            }
        } else if (input_pressed(CTRL_MENU_CANCEL) != 0) {
            request_bank12_sound_by_event(2);
            switch_front_subscreen((s8 *)w, 3);
        } else {
            old = w->unk8D0[BY_GAME(7, 8)];
            if (cursor_nav_byte((s8 *)&w->unk8D0[BY_GAME(7, 8)], 0xA, 2) != 0) {
                w->unk8D0[BY_GAME(7, 8)] = RoomSearch_SettleCursor(w->unk8D0[BY_GAME(7, 8)], old);
                cur = (s8)w->unk8D0[BY_GAME(7, 8)];
                if (cur >= 2 && cur != 0xA) {
                    RoomSearch_UpdateRanges();
                }
            } else if (input_pressed(0x200) != 0) {
                w->step3++;
                w->step4 = 0;
                spawn_room_entry_widgets(3);
            } else {
                cur = (s8)w->unk8D0[BY_GAME(7, 8)];
                if (cur >= 2 && cur < 8) {
                    RoomSearch_StepChoice(cur - 2);
                } else if (cur == 8) {
                    cycle_scenario_choices(w);
                } else if (cur == 9) {
                    cursor_nav_byte((s8 *)&w->unk4, (u8)(((NetListView *)w)->count - 1), 1);
                }
            }
        }
        break;
    case 2:
        /* Step 2: wait for the button to go back to the fields. */
        if (input_pressed(0x210) != 0) {
            w->step3 = 1;
            w->step4 = 0;
            clear_overlay_callback_pool();
            spawn_room_entry_widgets(2);
        }
        break;
    }
}

/* Opens the soft keyboard on the room name or the password, whichever the cursor is on, runs it and goes back to the
   search screen when it closes; the search button goes on to the next step.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void RoomSearch_EditText(NetFrontWork *w) {
    switch (w->step3) {
    case 0:
        /* Step 0: wait, then open the keyboard. */
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
        }
        break;
    case 1:
        /* Step 1: the field under the cursor: the name, the password, or the search button. */
        switch (*(s8 *)&w->unk8D0[BY_GAME(7, 8)]) {
        case 0:
            w->step3++;
            SoftKeyboard_pos_set(76.0f, 0x118);
            SoftKeyboard_set(BY_GAME(0, 2), 0, 0x14, (char *)D_005FFF52);
            break;
        case 1:
            w->step3 = 3;
            SoftKeyboard_pos_set(76.0f, 0x118);
            SoftKeyboard_set(1, 0, 8, (char *)D_005FFF42);
            break;
        case 10:
            w->step2 = 4;
            w->step3 = 0;
            break;
        }
        break;
    case 2:
        switch ((s8)SoftKeyboard_move(D_005FFF52, gNetPad.unk0, gNetPad.unk8 | gNetPad.unk10)) {
        case 0:
            break;
        case 1:
        case -1:
            Chat_CanSend((char *)D_005FFF52);
            w->step2 = 2;
            w->step3 = 0;
            SoftKeyboard_exit();
            break;
        }
        break;
    case 3:
        switch ((s8)SoftKeyboard_move(D_005FFF42, gNetPad.unk0, gNetPad.unk8 | gNetPad.unk10)) {
        case 0:
            break;
        case 1:
        case -1:
            w->step2 = 2;
            w->step3 = 0;
            SoftKeyboard_exit();
            break;
        }
        break;
    }
}


#ifdef VERSION_F2
/* File 2 sends the attributes before it makes the room. */
void PersonalData_RequestSendF2(void *, s32, void (*)());
/* Makes a room: sends our short record, makes the room from the name, password and choices of the entry screen, sets
   its attributes (the disc and the mode), waits for the answers and enters the room screen.
   Games: File 2 only.
   Versions: Japanese. */
void Room_Make(NetFrontWork *w) {
    NetListView *v = (NetListView *)w;
    NetMiniData *d;
    NetRoomMake make;
    u32 attr;
    s32 i;

    switch (w->step3) {
    case 0:
        /* Step 0: send our short record (NetMiniData) to the server. */
        w->step3 = 1;
        start_request_timeout();
        w->awaitedRequest = 0xD;
        d = (NetMiniData *)((u8 *)w + 0x1C40);
        memset(d, 0, sizeof(NetMiniData));
        build_play_statistics(d);
        /* match: as File 1, the entry read through the byte view */
        d->id = v->e[*(s16 *)&gNetFront[4]].id;
        d->kind = (s8)v->e[*(s16 *)&gNetFront[4]].kind;
        d->sub = (s8)v->e[*(s16 *)&gNetFront[4]].sub;
        d->scenario = D_00306645[0];
        PersonalData_RequestSendF2(d, sizeof(NetMiniData), handle_short_record_send_answer);
        break;
    case 2:
        /* Step 2: set the room's settings: played from the hard disk (0x20000) or the disc (0x10000), and the
           scenario. */
        start_request_timeout();
        w->awaitedRequest = 0xE;
        attr = gHardDiskState[0] == 2 ? 0x20000 : 0x10000;
        attr |= D_00306645[0] << 20;
        cnLBS_Set_RoomProperty(attr | w->unk6, (int)RoomMake_OnRoomSettingsAnswer);
        w->step3 = 3;
        break;
    case 4:
        /* Step 4: make the room from the entry screen's name, password and choices. */
        w->step3 = 5;
        start_request_timeout();
        w->awaitedRequest = 0xC;
        strcpy(make.name, (char *)D_005FFF52);
        strcpy(make.pass, (char *)D_005FFF42);
        for (i = 0; i < gNetAreaCount[0]; i++) {
            make.pick[i] = gNetAreaList[i].cur;
        }
        create_slot_sm_arm(&make, RoomMake_OnRoomMadeAnswer);
        break;
    case 6:
        /* Step 6: enter the room screen. */
        Room_EnterScreen();
        break;
    case 1:
        /* Odd steps: wait for the server's answer. */
    case 3:
    case 5:
        wait_request_or_leave();
        break;
    }
}
#else
/* Makes a room: sends our short record, makes the room from the name, password and choices of the entry screen, sets
   its attributes (the disc and the mode), waits for the answers and enters the room screen.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Room_Make(NetFrontWork *w) {
    NetListView *v = (NetListView *)w;
    NetMiniData *d;
    NetRoomMake make;
    u32 attr;
    s32 i;

    switch (w->step3) {
    case 0:
        /* Step 0: send our short record (NetMiniData) to the server. */
        w->step3 = 1;
        start_request_timeout();
        w->awaitedRequest = 0xC;
        d = (NetMiniData *)((u8 *)w + 0x19F8);
        memset(d, 0, sizeof(NetMiniData));
        build_play_statistics(d);
        /* match: the entry (the front work's unk4) read through the byte view, so each store through d reloads it */
        d->id = v->e[*(s16 *)&gNetFront[4]].id;
        d->kind = (s8)v->e[*(s16 *)&gNetFront[4]].kind;
        d->sub = (s8)v->e[*(s16 *)&gNetFront[4]].sub;
        d->scenario = D_00306645[0];
        cnLBS_Send_UserMiniData(d, sizeof(NetMiniData), handle_short_record_send_answer);
        break;
    case 2:
        /* Step 2: make the room from the entry screen's name, password and choices. */
        w->step3 = 3;
        start_request_timeout();
        w->awaitedRequest = 0xB;
        strcpy(make.name, (char *)D_005FFF52);
        strcpy(make.pass, (char *)D_005FFF42);
        for (i = 0; i < gNetAreaCount[0]; i++) {
            make.pick[i] = gNetAreaList[i].cur;
        }
        create_slot_sm_arm(&make, RoomSettings_OnResult);
        break;
    case 4:
        /* Step 4: set the room's settings: played from the hard disk (0x20000) or the disc (0x10000), and the
           scenario. */
        start_request_timeout();
        w->awaitedRequest = 0xD;
        attr = gHardDiskState[0] == 2 ? 0x20000 : 0x10000;
        attr |= D_00306645[0] << 20;
        cnLBS_Set_RoomProperty(attr | w->unk6, (int)RoomAttributes_OnResult);
        w->step3 = 5;
        break;
    case 6:
        /* Step 6: enter the room screen. */
        Room_EnterScreen();
        break;
    case 1:
        /* Odd steps: wait for the server's answer. */
    case 3:
    case 5:
        wait_request_or_leave();
        break;
    }
}
#endif

void ChosenRoom_Open();
void CharChoice_Run();
void Room_Enter();
void check_room_scenario_matches();
void check_room_mode_compat();

/* Sets each list's range from its length, then lets the chosen place of each list narrow the range and place of the
   lists it links to.
   File 1 JP/US + File 2 only.
   match: static, and above RoomSearch_StepChoice: the compiler then knows this function when it builds that one
   and keeps v0 free there before the calls (every temporary one register up); as an ordinary function, 17
   instructions of RoomSearch_StepChoice differ. RoomEntryScreen_Run, higher in this file, calls it too.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
static void RoomSearch_UpdateRanges(void) {
    s32 i;
    s32 k;
    u8 last;
    u8 lo;
    u8 hi;
    NetAreaList *a;
    u8 cur;
    u8 row;
    u8 count;

    for (i = 0; i < 32; i++) {
        a = &gNetAreaList[i];
        a->lo = 0;
        last = a->count - 1;
        if ((s8)last < 0) {
            last = 0;
        }
        a->hi = last;
    }
    for (i = 0; i < gNetAreaCount[0]; i++) {
        a = &gNetAreaList[i];
        cur = a->cur;
        if ((count = a->linkCount[cur]) != 0) {
            for (k = 0; k < count; k++) {
                lo = a->link[cur][k].lo;
                hi = a->link[cur][k].hi;
                row = a->link[cur][k].row;
                /* match: the linked list is reached through the table each time; through a pointer to it the
                   count, the link row and the cursor's address take each other's registers */
                gNetAreaList[row].lo = lo;
                gNetAreaList[row].hi = hi;
                if (gNetAreaList[row].cur < lo) {
                    gNetAreaList[row].cur = lo;
                } else if (hi < gNetAreaList[row].cur) {
                    gNetAreaList[row].cur = hi;
                }
            }
        }
    }
}

/* Moves the cursor of list n one place left or right, keeping it between its range's ends.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void RoomSearch_StepChoice(u8 n) {
    s32 k;
    u8 c;
    u8 lov;
    u8 hiv;
    u8 *cur;

    k = n * 0x14A8;
    cur = &D_005FFFDA[k];
    c = *cur;
    lov = D_005FFFDB[k];
    hiv = D_005FFFDC[k];

    if (D_005FFFD8[k] != 0) {
        if (input_pressed(0x40004) != 0) {
            c--;
            if ((s8)c < (s32)lov) {
                c = hiv;
            }
            request_bank12_sound_by_event(0);
        } else if (input_pressed(0x80008) != 0) {
            c++;
            if ((s8)c > hiv) {
                c = lov;
            }
            request_bank12_sound_by_event(0);
        }
    }
    *cur = c;
    RoomSearch_UpdateRanges();
}

/* Runs the joining step the front end's third byte names: 0 the chosen room's page, 1 the scenario list, 2 the
   next page, 3 entering the room, 4 a message, 5 the scenario file check, 6 the mode check; File 2 adds two more
   messages.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void dispatch_room_join_frontend_seven_phases(s8 *w) {
    switch (w[0xF]) {
    case 0:
        ChosenRoom_Open();
        break;
    case 1:
        CharChoice_Run();
        break;
    case 2:
        RoomJoin_EnterText((NetFrontWork *)w);
        break;
    case 3:
        Room_Enter();
        break;
    case 4:
        /* Step 4: a message (0x89). */
        w[BY_GAME(0x94C, 0x974)] = 4;
        show_lobby_message(0x89);
        break;
    case 5:
        check_room_scenario_matches();
        break;
    case 6:
        check_room_mode_compat();
        break;
#ifdef VERSION_F2
    case 7:
        /* Steps 7 and 8 (File 2): two more messages. */
        w[0x974] = 4;
        show_lobby_message(0xB8);
        break;
    case 8:
        w[0x974] = 4;
        show_lobby_message(0xB9);
        break;
#endif
    }
}

void cnLBS_Get_RoomMemberList(u16, char *, char *, void *);

/* The chosen room's page: builds the character choices, keeps the plaza's name and rule, asks the server for the room
   rules and the rooms found, then for the four members, and goes on to the next step.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void ChosenRoom_Open(NetFrontWork *w) {
    s32 j;
    NetSnapList list;
    s32 i;
    s32 k;
    NetSnapRoom *s;
    NetAreaList *r;
    u8 *n;

    switch (w->step3) {
    case 0:
        /* Step 0: build the character choices; keep the plaza's name and rule. */
        CharChoice_Build((u8 *)w);
        w->step3++;
        w->unk94E = 0;
        memset(gNetAreaList, 0, 0x29555);
        j = cnLbc_CheckInFloorOrder(2) - 1;
        strcpy((char *)D_005FFF52, (char *)PlazaInfo[j].name);
        D_005FFF92[0] = D_0062960F[j].unk0;
        w->unk6 = *(u8 *)&D_00629614[j].attr;
        create_predefined_modal_text_callback(0x76);
        break;
    case 1:
        /* Step 1: ask the server for the room's rules. */
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            start_request_timeout();
            w->awaitedRequest = BY_GAME(0xE, 0xF);
            cnLBS_Read_RoomRuleAllocation(cnLbc_CheckInFloorOrder(2), handle_room_rules_answer);
        }
        break;
    case 2:
        wait_request_or_leave();
        break;
    case 3:
        /* Step 3: ask for the room's members. */
        w->step3++;
        snapshot_area_data_block(cnLbc_CheckInFloorOrder(2), &list);
        *(u8 *)gNetAreaList = list.data[0];
        gNetPasswordBoxOn[0] = list.data[1];
        gNetAreaCount[0] = list.data[2];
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
        }
        start_request_timeout();
        w->awaitedRequest = BY_GAME(0xF, 0x10);
        cnLBS_Read_RoomMemberList(cnLbc_CheckInFloorOrder(2), handle_room_members_answer);
        break;
    case 4:
        wait_request_or_leave();
        break;
    case 5:
        /* Step 5: read each of the four members' names and records. */
        w->step2++;
        w->step3 = 0;
        memset(((NetListedView *)w)->rec, 0, sizeof(((NetListedView *)w)->rec));
        for (j = 0; j < 4; j++) {
            cnLBS_Get_RoomMemberList(j, ((NetListedView *)w)->rec[j].name, ((NetListedView *)w)->rec[j].unk288,
                    ((NetListedView *)w)->rec[j].info);
        }
        ((NetListedView *)w)->cur = 1;
        w->unk94C = 4;
        break;
    }
}

s32 guard_selected_room_status();
void CharChoice_MoveCursor(NetFrontWork *, s16);

#ifdef VERSION_F2
/* File 2 opens the chosen room's page at once (CharChoice_AllTaken) and reads both shoulder buttons apart. */
s32 guard_selected_room_status(void);
/* The character choice when entering a room: moves the character cursor and the tabs (the shoulder buttons switch
   the tab, a side button opens the details page); cancel goes back to the room list. File 2 skips the screen when
   every character is taken.
   Games: File 2 only.
   Versions: Japanese. */
void CharChoice_Run(NetFrontWork *w) {
    switch (w->step3) {
    case 0:
        /* Step 0: build the page (File 2 skips it when every character is taken). */
        w->step3++;
        w->step4 = 1;
        w->unk428 = 0;
        spawn_room_entry_widgets(w->step4);
        w->unk8D0[9] = 0;
        if (CharChoice_AllTaken(w, w->unk4) != 0) {
            w->step2 = 8;
            w->step3 = 0;
        } else {
            CharChoice_MoveCursorF2(w);
        }
        break;
    case 1:
        /* Step 1: cancel goes back to the room list; the page buttons switch the tab; the side button opens the
           details; confirm takes the character. */
        if (guard_selected_room_status() != 0) {
            w->step2 = 4;
            w->step3 = 0;
        } else if (cursor_nav_byte((s8 *)&w->unk8D0[9], 1, 2) == 0) {
            if (input_pressed(CTRL_MENU_CANCEL) != 0) {
                w->step = 1;
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
                w->unk444 = 0;
                w->unk445 = 0;
                w->unk94C = 1;
                alloc_room_browser_rows();
            } else if (input_pressed(CTRL_MENU_PREV_PAGE) != 0 || input_pressed(CTRL_MENU_NEXT_PAGE) != 0) {
                w->step4 ^= 1;
                spawn_room_entry_widgets(w->step4);
            } else if (input_pressed(0x200) != 0) {
                w->step3++;
                w->step4 = 0;
                spawn_room_entry_widgets(3);
            } else if ((s8)w->unk8D0[9] == 0) {
                if (cursor_nav_byte((s8 *)&w->unk4, (u8)(((NetListView *)w)->count - 1), 1) == 0) {
                    if (input_pressed(0x200) != 0) {
                        w->step3++;
                        w->step4 = 0;
                        spawn_room_entry_widgets(3);
                    }
                } else {
                    CharChoice_MoveCursorF2(w);
                }
            } else if (input_pressed(CTRL_CONFIRM) != 0) {
                w->step2++;
                w->step3 = 0;
                w->step4 = 0;
                request_bank12_sound_by_event(1);
            }
        }
        break;
    case 2:
        /* Step 2: the details page, until cancel or the side button. */
        if (guard_selected_room_status() != 0) {
            w->step2 = 4;
            w->step3 = 0;
        } else if (input_pressed(0x210) != 0) {
            w->step3 = 0;
            w->step4 = 0;
        }
        break;
    }
}
#else
/* The character choice when entering a room: moves the character cursor and the tabs (the shoulder buttons switch
   the tab, a side button opens the details page); cancel goes back to the room list. File 2 skips the screen when
   every character is taken.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void CharChoice_Run(NetFrontWork *w) {
    s16 prev;

    switch (w->step3) {
    case 0:
        /* Step 0: build the page. */
        w->step3++;
        w->step4 = 1;
        w->unk428 = 0;
        spawn_room_entry_widgets(w->step4);
        w->unk8D0[BY_GAME(8, 9)] = 0;
        CharChoice_MoveCursor(w, w->unk4);
        break;
    case 1:
        /* Step 1: cancel goes back to the room list; the page buttons switch the tab; the side button opens the
           details; confirm takes the character. */
        if (guard_selected_room_status() != 0) {
            w->step2 = 4;
            w->step3 = 0;
        } else if (cursor_nav_byte((s8 *)&w->unk8D0[BY_GAME(8, 9)], 1, 2) == 0) {
            if (input_pressed(CTRL_MENU_CANCEL) != 0) {
                w->step = 1;
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
                w->unk444 = 0;
                w->unk445 = 0;
                w->unk94C = 1;
                alloc_room_browser_rows();
            } else if (input_pressed(CTRL_MENU_NEXT_PAGE | CTRL_MENU_PREV_PAGE) != 0) {
                w->step4 ^= 1;
                spawn_room_entry_widgets(w->step4);
            } else if (input_pressed(0x200) != 0) {
                w->step3++;
                w->step4 = 0;
                spawn_room_entry_widgets(3);
            } else if ((s8)w->unk8D0[BY_GAME(8, 9)] == 0) {
                prev = w->unk4;
                if (cursor_nav_byte((s8 *)&w->unk4, (u8)(((NetListView *)w)->count - 1), 1) == 0) {
                    if (input_pressed(0x200) != 0) {
                        w->step3++;
                        w->step4 = 0;
                        spawn_room_entry_widgets(3);
                    }
                } else {
                    CharChoice_MoveCursor(w, prev);
                }
            } else if (input_pressed(CTRL_CONFIRM) != 0) {
                w->step2++;
                w->step3 = 0;
                w->step4 = 0;
                request_bank12_sound_by_event(1);
            }
        }
        break;
    case 2:
        /* Step 2: the details page, until cancel or the side button. */
        if (guard_selected_room_status() != 0) {
            w->step2 = 4;
            w->step3 = 0;
        } else if (input_pressed(0x210) != 0) {
            w->step3 = 0;
            w->step4 = 0;
        }
        break;
    }
}
#endif

/* Finds an NPC's id in gNpcIdRecords (the table ends with id 999) and answers its entry's byte (the ids there are kept
   one less).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 lookup_id_to_byte(s32 id) {
    s32 i = 0;

    for (;;) {
        if (gNpcIdRecords[i].id == 999) {
            return 999;
        }
        if (id - 1 == gNpcIdRecords[i].id) {
            return gNpcIdRecords[i].val;
        }
        i++;
    }
}

/* Wraps an index into the object's count: a negative index goes to the last entry.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 wrap_index_mod(u8 *o, s32 i) {
    if (i < 0) {
        i = *(s16 *)(o + 0xA) - 1;
    } else {
        i %= *(s16 *)(o + 0xA);
    }
    return i;
}

/* Joining step 2: when the chosen room's flag byte is set, the player types up to 8 letters on the soft keyboard (into
   D_005FFF42) and answers a two-choice question; the first choice, or a room without the flag, goes on to entering the
   room, the second back to the scenario list. Cancelling the keyboard only closes it in File 1; File 2 goes on as if
   the letters were confirmed.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void RoomJoin_EnterText(NetFrontWork *w) {
    s32 row;

    /* The room closed meanwhile: the leave steps. */
    if (guard_selected_room_status() != 0) {
        w->step2 = 4;
        w->step3 = 0;
        return;
    }
    switch (w->step3) {
    case 0:
        /* Step 0: a room without a password goes straight on (step 9); else show the password page. */
        row = cnLbc_CheckInFloorOrder(2) - 1;
        if (D_0062960F[row].unk0 == 0) {
            w->step3 = 9;
            break;
        }
        w->step3++;
        w->countdown = 0x10;
        create_overlay_layout_lists(5);
        return;
    case 1:
        /* Step 1: open the keyboard for up to 8 letters. */
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            memset(D_005FFF42, 0, 0x10);
            SoftKeyboard_pos_set(76.0f, 0x118);
            SoftKeyboard_set(1, 0, 8, (char *)D_005FFF42);
        }
        break;
    case 2:
        /* Step 2: type; the keyboard's answer closes it. */
        switch ((s8)SoftKeyboard_move(D_005FFF42, gNetPad.unk0, gNetPad.unk8 | gNetPad.unk10)) {
        case 0:
            break;
        case 1:
#ifdef VERSION_F2
        case -1:
#endif
            w->step3++;
            w->countdown = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
#ifdef VERSION_F1
        case -1:
#endif
            SoftKeyboard_exit();
            break;
        }
        break;
    case 3:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            w->countdown = 0x10;
            create_overlay_layout_lists(8);
        }
        break;
    case 4:
        /* Steps 3-5: build the two-choice question and wait. */
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            w->unk43C = 0;
            spawn_menu_widgets_from_table(0x19, 0, &w->unk43C, 0);
        }
        break;
    case 5:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
        }
        break;
    case 6:
        /* Step 6: pick one; confirm takes it, cancel moves to the second. */
        if (cursor_nav_byte(&w->unk43C, 1, 3) == 0) {
            if (input_pressed(CTRL_CONFIRM) != 0) {
                w->step3++;
                request_bank12_sound_by_event(1);
                w->countdown = 8;
            } else if (input_pressed(CTRL_MENU_CANCEL) != 0 && w->unk43C == 0) {
                request_bank12_sound_by_event(2);
                w->unk43C = 1;
            }
        }
        break;
    case 7:
        /* Step 7: the first choice enters the room (step 9), the second goes back to the scenario list (step 8). */
        w->countdown--;
        if (w->countdown < 0) {
            w->unk443 = 1;
            request_modal_close_by_id_or_all_marker(0x4C);
            switch (w->unk43C) {
            case 0:
                w->step3 = 9;
                break;
            case 1:
                w->step3++;
                break;
            }
        }
        break;
    case 8:
        w->step2 = 1;
        w->step3 = 0;
        break;
    case 9:
        w->step2 = 3;
        w->step3 = 0;
        break;
    }
}

void cnLBS_RoomEntry();

#ifdef VERSION_F2
/* File 2 sends the record with its own call and has more steps. */
s32 guard_selected_room_status(void);
void PersonalData_RequestSendF2(void *, s32, void (*)());
/* Enters the chosen room: sends our short record, asks to enter and waits up to 1,800 frames for the answer; a refusal
   asks to leave. File 2 sends the record with its own call and has more steps.
   Games: File 2 only.
   Versions: Japanese. */
void Room_Enter(u8 *b) {
    NetFrontWork *w = (NetFrontWork *)b;
    NetListView *v = (NetListView *)b;
    NetMiniData *d;

    switch (w->step3) {
    case 0:
        /* Step 0: send our short record. */
        w->step3 = 1;
        start_request_timeout();
        w->awaitedRequest = 0xD;
        d = (NetMiniData *)(b + 0x1C40);
        memset(d, 0, sizeof(NetMiniData));
        build_play_statistics(d);
        /* match: as File 1, the entry read through the byte view */
        d->id = v->e[*(s16 *)&gNetFront[4]].id;
        d->kind = (s8)v->e[*(s16 *)&gNetFront[4]].kind;
        d->sub = (s8)v->e[*(s16 *)&gNetFront[4]].sub;
        d->scenario = D_00306645[0];
        PersonalData_RequestSendF2(d, sizeof(NetMiniData), handle_short_record_send_answer);
        /* fallthrough */
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        /* Step 2: ask to enter the room, with the password typed. */
        w->step3++;
        start_request_timeout();
        w->awaitedRequest = 0x11;
        w->unk974 = 0x708;
        w->unk979 = -1;
        cnLBS_RoomEntry((u16)cnLbc_CheckInFloorOrder(2), D_005FFF42, handle_room_enter_answer);
        break;
    case 3:
    case 6:
    case 9:
        wait_request_or_leave();
        break;
    case 4:
        /* Step 4: the answer: in, or refused (then ask to leave). */
        if (guard_selected_room_status() != 0) {
            w->step2 = 3;
            w->step3 = 8;
            w->step4 = 0;
            break;
        }
        w->unk974--;
        if (w->unk979 == 0) {
            Room_EnterScreen();
        } else if (w->unk979 == 1) {
            w->step3++;
        } else if (w->unk979 == 2) {
            w->step2 = 3;
            w->step3 = 8;
            w->step4 = 1;
        } else if (w->unk974 <= 0) {
            w->step3++;
        }
        break;
    case 5:
    case 8:
        w->step3++;
        start_request_timeout();
        w->awaitedRequest = 0x14;
        Room_RequestLeave(Match_TakeEntryAnswer);
        break;
    case 7:
        w->step2 = 0;
        w->step3 = 0;
        w->step4 = 0;
        w->unk979 = -1;
        break;
    case 10:
        if (w->step4 == 0) {
            w->step2 = 4;
        } else {
            w->step2 = 7;
        }
        w->step3 = 0;
        w->step4 = 0;
        w->unk979 = -1;
        break;
    }
}
#else
/* Enters the chosen room: sends our short record, asks to enter and waits up to 1,800 frames for the answer; a refusal
   asks to leave. File 2 sends the record with its own call and has more steps.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Room_Enter(u8 *b) {
    NetFrontWork *w = (NetFrontWork *)b;
    NetListView *v = (NetListView *)b;
    NetMiniData *d;

    switch (w->step3) {
    case 0:
        /* Step 0: send our short record. */
        w->step3 = 1;
        start_request_timeout();
        w->awaitedRequest = 0xC;
        d = (NetMiniData *)(b + 0x19F8);
        memset(d, 0, sizeof(NetMiniData));
        build_play_statistics(d);
        /* match: the entry (the front work's unk4) read through the byte view, so each store through d reloads it */
        d->id = v->e[*(s16 *)&gNetFront[4]].id;
        d->kind = (s8)v->e[*(s16 *)&gNetFront[4]].kind;
        d->sub = (s8)v->e[*(s16 *)&gNetFront[4]].sub;
        d->scenario = D_00306645[0];
        cnLBS_Send_UserMiniData(d, sizeof(NetMiniData), handle_short_record_send_answer);
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        /* Step 2: ask to enter the room, with the password typed. */
        w->step3++;
        start_request_timeout();
        w->awaitedRequest = 0x10;
        w->unk974 = 0x708;
        w->unk979 = -1;
        cnLBS_RoomEntry((u16)cnLbc_CheckInFloorOrder(2), D_005FFF42, handle_room_enter_answer);
        break;
    case 3:
    case 6:
        wait_request_or_leave();
        break;
    case 4:
        /* Step 4: the answer: in, or refused (then ask to leave). */
        w->unk974--;
        if (w->unk979 == 0) {
            Room_EnterScreen();
        } else if (w->unk979 == 1) {
            w->step3++;
        } else if (w->unk974 <= 0) {
            w->step3++;
        }
        break;
    case 5:
        w->step3++;
        start_request_timeout();
        w->awaitedRequest = 0x13;
        Room_RequestLeave(func_005AFCC0);
        break;
    }
}
#endif

#ifdef VERSION_F2
/* File 2's check of the chosen room before it is entered: when the room is no longer open, the leave steps (step2 4);
   else the next step. File 2's rooms are not tied to a scenario file.
   Games: File 2 only.
   Versions: Japanese. */
void check_room_scenario_matches(NetFrontWork *w) {
    if (guard_selected_room_status() != 0) {
        w->step2 = 4;
        w->step3 = 0;
    } else {
        w->step2++;
        w->step3 = 0;
    }
}
#else
/* Checks that the chosen room is still open and, in File 1, that its scenario file is the one this disc uses;
   otherwise it shows a message and goes back to the list. File 2 only checks that the room is open.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void check_room_scenario_matches(NetFrontWork *w) {
    u32 scenario;
    s32 n;

    if (guard_selected_room_status() != 0) {
        w->step2 = 4;
        w->step3 = 0;
        return;
    }
    switch (w->step3) {
    case 0:
        n = cnLbc_CheckInFloorOrder(2) - 1;
        scenario = (u32)(PlazaInfo[n].prop & 0xF00000) >> 20;
        if (D_00306645[0] == scenario) {
            w->step2++;
            w->step3 = 0;
        } else {
            w->step3++;
            w->unk49D = scenario;
        }
        break;
    case 1:
        create_predefined_modal_text_callback(-0x60);
        w->countdown = 0x10;
        w->step3++;
        break;
    case 2:
        if (--w->countdown < 0) {
            w->step3++;
        }
        break;
    case 3:
        if (input_pressed(CTRL_CONFIRM | CTRL_MENU_CANCEL) != 0) {
            w->step = 1;
            w->step2 = 0;
            w->step3 = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
            request_bank12_sound_by_event(1);
        }
        break;
    }
}
#endif

void confirm_resident_mode_switch(NetFrontWork *, s32);

/* Checks the chosen room's mode (its attribute flags) against ours: carries on, asks to switch
   (confirm_resident_mode_switch) or refuses with a message.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void check_room_mode_compat(NetFrontWork *w) {
    s32 attr;
    s32 n;

    switch (w->step3) {
    case 0:
        /* Step 0: a room played from the disc (0x10000) or the hard disk (0x20000), against how this console plays
           (gHardDiskState 2: from the hard disk): carry on, ask to switch, or refuse. */
        if (guard_selected_room_status() != 0) {
            w->step2 = 4;
            w->step3 = 0;
            w->step4 = 0;
        } else {
            n = cnLbc_CheckInFloorOrder(2) - 1;
            attr = PlazaInfo[n].prop;
            if (attr & 0x10000) {
                if (gHardDiskState[0] == 2) {
                    w->step3 = 3;
                    w->step4 = 0;
                    w->unk966 = 1;
                } else {
                    w->step2 = 0;
                    w->step3 = 0;
                    w->step4 = 0;
                }
            } else if (attr & 0x20000) {
                if (gHardDiskState[0] == 2) {
                    w->step2 = 0;
                    w->step3 = 0;
                    w->step4 = 0;
                } else if (gHardDiskState[0] != 0) {
                    w->step3 = 1;
                    w->step4 = 0;
                    w->unk966 = 1;
                } else {
                    w->step3 = 2;
                    w->step4 = 0;
                }
            } else {
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
            }
        }
        break;
    case 1:
        /* Step 1: ask to switch. */
        confirm_resident_mode_switch(w, 1);
        break;
    case 2:
        /* Step 2: refuse, with a message. */
        switch (w->step4) {
        case 0:
            create_predefined_modal_text_callback(-0x5F);
            w->countdown = 0x10;
            w->step4++;
            break;
        case 1:
            if (--w->countdown < 0) {
                w->countdown = 0;
                w->step4++;
            }
            break;
        case 2:
            if (input_pressed(CTRL_CONFIRM | CTRL_MENU_CANCEL) != 0) {
                w->step = 1;
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
                request_modal_close_by_id_or_all_marker(0x4C);
                request_bank12_sound_by_event(1);
            }
            break;
        }
        break;
    case 3:
        confirm_resident_mode_switch(w, 0);
        break;
    }
}

/* Asks yes or no before entering a room of the other mode, then switches (begin_resource_root_switch) and shows the
   result; kind picks the messages.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void confirm_resident_mode_switch(NetFrontWork *w, s32 kind) {
    if (guard_selected_room_status() != 0) {
        w->step2 = 4;
        w->step3 = 0;
        w->step4 = 0;
        w->unk456 = 1;
        if (w->unk966 == 0) {
            Movie_PlaySmallLoop();
            start_music_if_idle(BY_GAME(0x3D, 0x3));
        }
        return;
    }
    switch (w->step4) {
    case 0:
        w->unk43C = 1;
        w->unk43F = 0;
        w->step4++;
        if (kind != 0) {
            create_modal_with_choice_cursor(-0x55, &w->unk43C);
        } else {
            create_modal_with_choice_cursor(-0x54, &w->unk43C);
        }
        break;
    case 1:
        if (input_pressed(0x40004) != 0 || gNetUsbKey[0] == 0x50 ||
            (gNetUsbKey[0] == 0x2B && (gNetUsbMods[0] & 0x22))) {
            if (w->unk43C != 0) {
                request_bank12_sound_by_event(0);
            }
            w->unk43C = 0;
        } else if (input_pressed(0x80008) != 0 || gNetUsbKey[0] == 0x4F || gNetUsbKey[0] == 0x2B) {
            if (w->unk43C == 0) {
                request_bank12_sound_by_event(0);
            }
            w->unk43C = 1;
        } else if (input_confirm_pressed() != 0) {
            if (w->unk43C == 0) {
                w->step4++;
                w->unk43F = 1;
                w->countdown = 8;
                w->unk456 = 0;
            } else {
                w->step = 1;
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
                request_modal_close_by_id_or_all_marker(0x4C);
            }
            request_bank12_sound_by_event(1);
        } else if (input_cancel_pressed() != 0) {
            w->step = 1;
            w->step2 = 0;
            w->step3 = 0;
            w->step4 = 0;
            request_bank12_sound_by_event(2);
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 2:
        if (--w->countdown < 0) {
            w->step4++;
            w->unk43F = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
            begin_resource_root_switch(kind);
        }
        break;
    case 3:
        switch (service_resource_root_switch()) {
        case 1:
            w->unk966 = 0;
            break;
        case 0:
            w->unk966 = 1;
            Movie_PlaySmallLoop();
            start_music_if_idle(BY_GAME(0x3D, 0x3));
            if (kind != 0) {
                create_predefined_modal_text_callback(-0x5C);
            } else {
                create_predefined_modal_text_callback(-0x5D);
            }
            w->step4++;
            w->countdown = 0x5A;
            break;
        case -1:
            w->step4 = 5;
            Movie_PlaySmallLoop();
            start_music_if_idle(BY_GAME(0x3D, 0x3));
            create_predefined_modal_text_callback(-0x53);
            w->countdown = 0x1E;
            break;
        }
        break;
    case 4:
        if (--w->countdown < 0) {
            w->step2 = 0;
            w->step3 = 0;
            w->step4 = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
            w->unk456 = 1;
        }
        break;
    case 5:
        if (--w->countdown < 0) {
            w->step4++;
            w->countdown = 0x5A;
        }
        break;
    case 6:
        w->countdown--;
        if (input_pressed(CTRL_CONFIRM | CTRL_MENU_CANCEL) != 0 || w->countdown < 0) {
            w->step = 1;
            w->step2 = 0;
            w->step3 = 0;
            w->step4 = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
            w->unk456 = 1;
        }
        break;
    }
}

/* Returns 1 and closes the dialogs when the chosen room is no longer open (its state is not 3 or 4), else 0.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 guard_selected_room_status(void) {
    s32 n;

    n = cnLbc_CheckInFloorOrder(2) - 1;
    switch (PlazaInfo[n].status) {
    case 3:
    case 4:
        return 0;
    }
#ifdef VERSION_F2
    gNetMenuPartsClose[0] = 1;
#else
    gNetFrontStep2[0] = 4;
    gNetMenuPartsClose[0] = 1;
    gNetFrontStep3[0] = 0;
#endif
    clear_task_busy_flag((u8 *)gNetFront);
    D_0062E66E[0] = 0;
    gModalCloseId[0] = 0x4C;
    SoftKeyboard_exit();
    request_modal_close_by_id_or_all_marker(0x4C);
    return 1;
}

void schedule_leave_after_error();
void acknowledge_room_error();
void Room_LeaveAfterError();

/* Runs the leave step the front end's third byte names: 0 shows the error and asks to leave, 1 shows a message,
   2 asks to leave by another request; File 2 adds a step for entering other levels.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void dispatch_room_leave_modal(u8 *o) {
    switch (*(s8 *)(o + 0xf)) {
    case 0:
        schedule_leave_after_error(o);
        break;
    case 1:
        acknowledge_room_error(o);
        break;
    case 2:
        Room_LeaveAfterError(o);
        break;
#ifdef VERSION_F2
    case 3:
        Lobby_StepEnterLevels(o);
        break;
#endif
    }
}

/* Shows the error message for 46 frames, then asks the server to leave the lobby (cnLBS_LobbyExit) and waits for the
   answer.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void schedule_leave_after_error(s8 *w) {
    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        create_modal_for_tagged_text(0x14, w + BY_GAME(0x5C8, 0x5E4));
        *(s16 *)(w + 0x16) = 0x2E;
        break;
    case 1:
        if (--*(s16 *)(w + 0x16) < 0) {
            w[0x10]++;
        }
        break;
    case 2:
        w[0x10]++;
        start_request_timeout();
        w[0x42B] = BY_GAME(0x11, 0x12);
        cnLBS_LobbyExit(handle_leave_lobby_answer);
        break;
    case 3:
        wait_request_or_leave();
        break;
    }
}

/* Shows the error message until the player presses confirm or cancel, then goes back to the screen the chosen entry
   came from.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void acknowledge_room_error(NetFrontWork *w) {
    s8 msg;

    switch (w->step3) {
    case 0:
        w->step3++;
        msg = w->unk15;
        if (msg == 0x14) {
            create_modal_for_tagged_text(0x14, w->serverMessage);
        } else {
            create_predefined_modal_text_callback(msg);
        }
        break;
    case 1:
        if (input_pressed(CTRL_CONFIRM | CTRL_MENU_CANCEL) != 0) {
            switch (w->unk94C) {
            case 0:
                w->step = 1;
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
                break;
            case 1:
                w->step = 1;
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
                break;
            case 2:
                w->step = 1;
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
                break;
            case 3:
                w->step = 2;
                w->step2 = 1;
                w->step3 = 0;
                w->step4 = 0;
                break;
            case 4:
                w->step = BY_GAME(1, 0);
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
                w->unk444 = 0;
                w->unk445 = 0;
                w->unk94C = 1;
                alloc_room_browser_rows();
                break;
            }
            w->unk440 = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    }
}

/* Like schedule_leave_after_error, but asks to leave with Room_RequestLeave.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Room_LeaveAfterError(s8 *w) {
    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        create_modal_for_tagged_text(0x14, w + BY_GAME(0x5C8, 0x5E4));
        *(s16 *)(w + 0x16) = 0x2E;
        break;
    case 1:
        if (--*(s16 *)(w + 0x16) < 0) {
            w[0x10]++;
        }
        break;
    case 2:
        w[0x10]++;
        start_request_timeout();
        w[0x42B] = BY_GAME(0x12, 0x13);
        Room_RequestLeave(func_005AFC50);
        break;
    case 3:
        wait_request_or_leave();
        break;
    }
}
