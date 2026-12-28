/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > rooms and floors > room_join_and_create_steps.c */
/* The online lobby's steps for going into a plaza (the lobby server's top level), choosing a room, making one and
   joining one: the plaza menu, the room making screen, the character choice, typing the room's password, and the
   checks that the chosen room is still open and fits this console. Each is a step function the front end runs every
   frame (30 a second). The front end's work (NetFrontWork, netwk_front.h) keeps the screen's number, its page (which
   part of the screen is up) and four step numbers (step, step2, step3, step4). When something goes wrong, the leave
   steps at the end show the error and leave.
   Words used below:
   - the room list (screen 3) runs, by its step: 0 fetch the list, 1 choose a room (select_room_status_route), 2 join
     it (dispatch_room_join_frontend_seven_phases), 3 make a room (Room_Make and the screens before it), 4 leave
     with a message (dispatch_room_leave_modal);
   - a room's rules (gNetAreaList, which the code calls "areas") are the settings rows of the room making screen, each
     with its named choices;
   - button 0x200 is the button that opens a details page (which pad button it is is not named yet); 0x210 is that
     button or cancel.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "menu_ver.h"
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

/* Used by the US and PAL code below only. */
typedef struct {
    u8 unk0[0x56];
    char name[0x41];
    u8 count;
    u8 unk98;
    u8 unk99;
    u8 unk9A;
    u8 unk9B[0xBD - 0x9B];
    char member[0x4F][0x41];
} NetFoundRoom;

static void RoomSearch_UpdateRanges(void);

#ifdef VERSION_F2
/* Goes back to the plaza menu (front end screen 2, the screen with the plaza's lobbies) at its first step: restarts
   the background exchange with the server and empties the chosen room, the cursor's choices and the lobby rows'
   scenarios (0xFF: no lobby in the row). Runs when the player cancels the automatic room choice's character pick
   (LobbyList_StepChoose) or the server answers a request to leave a lobby (handle_leave_lobby_answer).
   Name: worked out from what it does.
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
/* Goes back to the plaza menu (front end screen 2) at its step 7, which asks the server for the lobby list again
   (PlazaMenu_RunSteps), so the player sees the list of lobbies refreshed. It restarts the background exchange with the
   server and empties the chosen lobby and room, the lobby list and the cursor's choices. Runs when the server answers
   a request to leave a lobby (handle_leave_lobby_answer).
   Name: worked out from what it does.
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
    memset(gLobbyList, 0, F1_US(0x1B30, 0x87F0));
    memset(gLobbySelection, 0, 0x20);
}
#endif

#ifdef VERSION_F2
/* Goes to the plaza menu (front end screen 2) at its first step, and copies a saved row (a byte next to the user
   search's results) into another work byte for the menu. Runs when the player leaves the front end's menu screen
   (FrontMenu_RunStep).
   Name: worked out from what it does.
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
/* Goes to the plaza menu (front end screen 2) at its first step, or to the top menu (screen 12) when the lobby
   record's fourth byte is 0 (what that byte marks is not known yet). Runs when the player leaves the front end's menu
   screen (FrontMenu_RunStep).
   Name: worked out from what it does.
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
/* The menu inside a plaza, run every frame while it is up (FrontEnd_RunSecondScreen). While the chat line is closed
   (run_chat_line answers 0), the cursor picks one of three entries: the lobby list (asks the server for it, then
   enters the lobby chosen), personal data (screen 7) or the front end's main menu (screen 10). Cancel on the lobby
   list asks for the plaza list again (steps 9 and 10).
   Step map (w->step): 0 open the menu and wait 10 frames (a third of a second); 1 choose; 2 act on the choice; 3 and
   6 wait for the server; 4 show the lobby list; 5 move over the lobbies; 7 ask for the lobby list again; 8 wait; 9
   ask for the plaza list (its players and status, 3); 10 wait. Step 9 sends its request every frame and never moves
   on by itself: the server's answer moves the screen on.
   Name: worked out from what it does.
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
            /* Part 1: the 10-frame wait, then step 1. */
            if (--w->countdown < 0) {
                w->step++;
                w->step2 = 0;
            }
            break;
        }
        break;
    case 1:
        /* Step 1: while the chat line is closed, the pop-up menu may open (w->unk962 = 1); the cursor moves over the
           three entries and confirm takes one. */
        if (run_chat_line() == 0) {
            w->unk962 = 1;
            if (open_chat_line_on_key() == 0 && cursor_nav_byte(&((NetListedView *)w)->choice, F1_US(2, 1), 3) == 0
                && input_pressed(PAD_OK) != 0) {
                w->step = 2;
                w->step2 = 0;
                w->unk962 = 0;
                request_bank12_sound_by_event(1);
            }
        }
        break;
    case 2:
        /* Step 2: the choice: the lobby list (asked for from the server), personal data (screen 7), or the main
           menu (screen 10). */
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
#ifndef VERSION_F1_US   /* US File 1's menu has two choices */
        case 2:
            FrontEnd_GoToScreen10(w);
            break;
#endif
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
            if (input_pressed(PAD_OK) != 0) {
                w->unk962 = 0;
                w->step++;
                w->step2 = 0;
                gLobbyArea[0] = w->unk446[0] + w->unk446[1] + 1;
                start_request_timeout();
                w->awaitedRequest = 5;
                cnLBS_LobbyEntry((u16)cnLbc_CheckInFloorOrder(1), handle_lobby_enter_answer);
                request_bank12_sound_by_event(1);
                w->lobbyListOpen = 0;
            } else if (input_pressed(PAD_BACK) != 0) {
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
        /* Step 9: ask for the plaza list (awaited request 3), every frame until the answer moves the screen on. */
        start_request_timeout();
        w->awaitedRequest = 3;
        Lbs_StartPlazaBurst(0, 3, handle_plaza_list_answer);
#ifdef VERSION_F1_US    /* US File 1 moves on to the waiting step itself */
        w->step++;
#endif
        break;
    case 10:
        /* Step 10: wait for the answer. */
        wait_request_or_leave();
        break;
    }
}
#endif

#ifdef VERSION_F2
/* Runs the plaza menu screen (front end screen 2) for one frame, unless a request from the server needs the screen
   first (FrontEnd_HandleRequests): the page the screen is on (w[1]) picks what runs: 0 the plaza menu, 1 the member
   page, 2 the user search, 3 the mailbox, 9 the friend page, 10 the player list. When a page ends it goes back to the
   menu. Runs every frame while screen 2 is up (FrontEnd_RunFrame).
   Name: worked out from what it does.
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
/* Runs the plaza menu screen (front end screen 2) for one frame: the page the screen is on (w[1]) picks what runs: 0
   the plaza menu, 1 the member page, 2 the member lookup, 3 another page (func_005A9930). Runs every frame while
   screen 2 is up (FrontEnd_RunFrame).
   Name: worked out from what it does.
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

/* The room list's choosing step: the player moves the cursor over the lobby's rooms (five rows shown) and confirm
   picks one, noting it as the chosen room. What happens next depends on the room's status: 3 (players waiting) goes
   to the joining steps, starting with the checks; 1 (empty) goes to making a room in it; any other shows a message
   from a table of messages, one per status (for example a room already playing). Cancel goes back to the plaza menu.
   Runs every frame while the room list is up (run_room_list_phase).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void select_room_status_route(NetFrontWork *w) {
    s32 row;

    switch (w->step2) {
    case 0:
        /* Step 0: pick a room; confirm takes it, cancel goes back. The pop-up menu may open meanwhile. */
        w->unk962 = 1;
        if (Menu_MoveListCursor(&w->unk444, &w->unk445, D_0062DCC2[0], 5, BY_GAME(0, 2)) != 0) {
            break;
        }
        if (input_pressed(PAD_OK) != 0) {
            w->step2++;
            request_bank12_sound_by_event(1);
#ifdef VERSION_F2
            w->unk962 = 0;
#endif
        } else if (input_pressed(PAD_BACK) != 0) {
            request_bank12_sound_by_event(2);
            switch_front_subscreen((s8 *)w, 0);
        }
        break;
    case 1:
        /* Step 1: by the room's status: 3 to the joining steps (their checks first: File 1's step 5, File 2's step
           6), 1 to making a room, any other a message. */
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

/* The room making screen: the player sets the new room's name, password and rules before making it. First, when the
   name box is off (the first byte of the rules data the server sent is 0, so the player cannot type a name), the
   name is the room's name from the room list. Then the cursor moves over the fields (0 the name, 1 the password, 2 to 7
   the rules, 8 the scenario, 9 the pick list, 10 the "make" button). Confirm on the name, the password or the button
   goes on to typing or making; cancel goes back. Button 0x200 opens the details page; 0x210 closes it. Runs every frame
   while the screen is up (run_room_entry_steps).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void RoomEntryScreen_Run(NetFrontWork *w) {
    u8 old;
    s32 cur;

    switch (w->step3) {
    case 0:
        /* Step 0: with the name box off, the name is the room's; put the cursor on a field it can stand on
           (the password when the room has a password box, else the first rule; then RoomSearch_SettleCursor). */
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
        /* Step 1: confirm on the name, the password or the "make" button goes on; cancel goes back; the directions move
           over the fields and the rule rows. */
        if (input_pressed(PAD_OK) != 0) {
            switch ((s8)w->unk8D0[BY_GAME(7, 8)]) {
            case 0:
            case 1:
            case 10:
                w->step2++;
                w->step3 = 0;
                request_bank12_sound_by_event(1);
                break;
            }
        } else if (input_pressed(PAD_BACK) != 0) {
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
            } else if (input_pressed(PAD_THIRD) != 0) {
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
        /* Step 2: the details page, until button 0x200 or cancel (0x210) goes back to the fields. */
        if (input_pressed(0x210) != 0) {
            w->step3 = 1;
            w->step4 = 0;
            clear_overlay_callback_pool();
            spawn_room_entry_widgets(2);
        }
        break;
    }
}
#ifdef VERSION_F1_US
/* US File 1 links a separate profanity-filter copy here from the network-settings screen. */
s32 Chat_CanSend_RoomSearch(char *);
#define Chat_CanSend Chat_CanSend_RoomSearch
#endif

/* Opens the on-screen keyboard on the room name (up to 20 letters) or the password (up to 8), whichever the cursor is
   on, runs it and goes back to the room making screen when it closes; on the "make" button it goes on to making the
   room. After the name is typed, Chat_CanSend masks its banned words (its answer is not used). Runs every frame of
   that step (run_room_entry_steps).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void RoomSearch_EditText(NetFrontWork *w) {
    switch (w->step3) {
    case 0:
        /* Step 0: wait out the countdown left by the step before (frames), then open the keyboard. */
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
            SoftKeyboard_set(BY_GAME(0, 2), 0, JP_US(0x14, 0xF), (char *)D_005FFF52);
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
#ifdef VERSION_F1_US
#undef Chat_CanSend
#endif


#ifdef VERSION_F2
/* File 2 sends the attributes before it makes the room. */
void PersonalData_RequestSendF2(void *, s32, void (*)());
/* Makes a room: sends our short record, sets the room's settings (where the game files are played from and the
   scenario, plus, in the lowest byte, a number kept in the front end's work, w->unk6, which the room list shows as the
   name of one of the player's saved records), makes the room from the making screen's name, password and rule choices,
   waits for each answer and enters the room screen. File 2 sets the settings before it makes the room. Runs every frame
   of that step (run_room_entry_steps), after the player presses "make".
   Name: worked out from what it does.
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
        d = (NetMiniData *)((u8 *)w + F2_WEST(0x1C40, 0x1E50));
        memset(d, 0, sizeof(NetMiniData));
        build_play_statistics(d);
        /* Code note: the chosen entry's number is read through the front end's bytes, as in File 1. */
        d->id = v->e[*(s16 *)&gNetFront[4]].id;
        d->kind = (s8)v->e[*(s16 *)&gNetFront[4]].kind;
        d->sub = (s8)v->e[*(s16 *)&gNetFront[4]].sub;
        d->scenario = D_00306645[0];
#if defined(NETFRONT_REGIONAL)
        d->unkD0 = 0;
        d->unkD2 = 0;
#endif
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
/* Makes a room: sends our short record, makes the room from the making screen's name, password and rule choices,
   then sets its settings (where the game files are played from and the scenario, plus that saved record's number,
   w->unk6, in the lowest byte), waits for each answer and enters the room screen. Runs every frame of that step
   (run_room_entry_steps), after the player presses "make".
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Room_Make(NetFrontWork *w) {
    NetListView *v = (NetListView *)w;
    NetMiniData *d;
#ifdef VERSION_F1_US    /* US File 1's room record has a 0x10-byte name (as in QuickEntry_MakeRoom) */
    struct { char name[0x10]; char pass[9]; u8 pick[0x20]; } make;
#else
    NetRoomMake make;
#endif
    u32 attr;
    s32 i;

    switch (w->step3) {
    case 0:
        /* Step 0: send our short record (NetMiniData) to the server. */
        w->step3 = 1;
        start_request_timeout();
        w->awaitedRequest = 0xC;
        d = (NetMiniData *)((u8 *)w + US_F1(0x1BE8, 0x19F8));
        memset(d, 0, sizeof(NetMiniData));
        build_play_statistics(d);
        /* Code note: the chosen entry's number is read through the front end's bytes, so it is read again for each
           line, as the original does. */
        d->id = v->e[*(s16 *)&gNetFront[4]].id;
        d->kind = (s8)v->e[*(s16 *)&gNetFront[4]].kind;
        d->sub = (s8)v->e[*(s16 *)&gNetFront[4]].sub;
        d->scenario = D_00306645[0];
#ifdef VERSION_F1_US
        d->unkD0 = 1;
        d->unkD2 = 0;
#endif
        cnLBS_Send_UserMiniData(d, sizeof(NetMiniData), handle_short_record_send_answer);
        break;
#ifdef VERSION_F1_US    /* US File 1 sets the attributes first, and makes the room in the step after */
    case 2:
        w->step3 = 4;
        start_request_timeout();
        w->awaitedRequest = 0xD;
        attr = gHardDiskState[0] == 2 ? 0x20000 : 0x10000;
        attr |= D_00306645[0] << 20;
        cnLBS_Set_RoomProperty(attr | w->unk6, (int)RoomAttributes_OnResult);
        break;
    case 4:
        w->step3 = 5;
        start_request_timeout();
        w->awaitedRequest = 0xB;
        strcpy(make.name, (char *)D_005FFF52);
        strcpy(make.pass, (char *)D_005FFF42);
        for (i = 0; i < gNetAreaCount[0]; i++) {
            make.pick[i] = ((NetFoundRoom *)(gNetAreaList + i * 0x14A8))->unk9A;
        }
        create_slot_sm_arm(&make, RoomSettings_OnResult);
        break;
#else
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
#endif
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

/* Sets which choices each of the room's rule rows (on the room making screen) may take: first every choice of the
   row, then the choice picked in one row may narrow the choices of the rows it is linked to (for example one rule's
   choice can limit another's), moving their cursors inside the new range. Runs whenever a rule's choice changes
   (RoomSearch_StepChoice) and when the cursor moves onto a rule row (RoomEntryScreen_Run).
   Name: worked out from what it does.
   Code note: it is static (private to this file) and sits above RoomSearch_StepChoice, so the compiler builds that
   function the same way the original's was built.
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
                /* Code note: the linked row is reached through the table each time, as the original does. */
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

/* Moves the choice of rule row n one place left or right, with the move sound; past either end of the row's allowed
   choices it wraps round to the other end. Only a row whose cursor may move (its "enabled" byte) moves. Then it
   updates the linked rows (RoomSearch_UpdateRanges). Each row is 5,288 bytes (0x14A8) in the rules table. Runs when
   the player presses left or right on a rule row (RoomEntryScreen_Run).
   Name: worked out from what it does.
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

/* Runs the joining steps for the room the player picked, by step2 (byte 0xF of the work): 0 the chosen room's page,
   1 the character choice, 2 the password entry, 3 entering the room, 4 a refusal (message 0x89), 5 the scenario check,
   6 the check of where the game files come from; File 2 adds 7 and 8, two more refusals (messages 0xB8 and 0xB9).
   The checks run first (select_room_status_route starts at 5 or 6); they go on to step 0. The refusals set where to
   go back to (4, the room list) and go to the leave steps with the message. The name, from a fan's list, says seven
   phases; there are nine. Runs every frame of the room list's join step (run_room_list_phase).
   Name: worked out from what it does (first given by a fan's label list).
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
        w[BY_GAME(NFU(0x94C), NF2(0x974))] = 4;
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
        w[NF2(0x974)] = 4;
        show_lobby_message(0xB8);
        break;
    case 8:
        w[NF2(0x974)] = 4;
        show_lobby_message(0xB9);
        break;
#endif
    }
}

void cnLBS_Get_RoomMemberList(u16, char *, char *, void *);

/* The chosen room's page: builds the character choices, keeps the chosen room's name, its password mark and its record
   number (the lowest byte of its settings) (from the room's entry in the room list), asks the server for the room's
   rules, copies them into the rules table, then asks for the four members and reads their names and records, and goes
   on to the character choice.
   Runs every frame of that step (dispatch_room_join_frontend_seven_phases).
   Name: worked out from what it does.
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
        /* Step 0: build the character choices; keep the chosen room's name, its password mark (whether it needs a
           password) and its record number; put up ready-made message box 0x76 while the room is read. */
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
        /* Step 1: wait out the countdown left by the step before (this function does not set it), then ask the
           server for the room's rules. */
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
        /* Step 3: copy the rules the server sent into the rules table (whether the room has a password box, how many
           rules, and each rule's name and choices), then ask for the room's members. */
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
/* The character choice when entering a room. The screen has two rows: the character list and the confirm row below
   it (w->unk8D0[9]). On the character row, left and right move the character cursor; on the confirm row, confirm
   takes the character. On either, the page buttons switch the tab, button 0x200 opens the details page, and cancel
   goes back to the room list. When the chosen room closes meanwhile, it goes to the leave steps. File 2 skips the
   screen (to step 8, a refusal) when every character is taken. Runs every frame of that step
   (dispatch_room_join_frontend_seven_phases).
   Name: worked out from what it does.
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
        /* Step 1: up and down move between the two rows; cancel goes back to the room list; the page buttons switch
           the tab; button 0x200 opens the details; confirm on the confirm row takes the character. */
        if (guard_selected_room_status() != 0) {
            w->step2 = 4;
            w->step3 = 0;
        } else if (cursor_nav_byte((s8 *)&w->unk8D0[9], 1, 2) == 0) {
            if (input_pressed(PAD_BACK) != 0) {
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
            } else if (input_pressed(PAD_THIRD) != 0) {
                w->step3++;
                w->step4 = 0;
                spawn_room_entry_widgets(3);
            } else if ((s8)w->unk8D0[9] == 0) {
                if (cursor_nav_byte((s8 *)&w->unk4, (u8)(((NetListView *)w)->count - 1), 1) == 0) {
                    if (input_pressed(PAD_THIRD) != 0) {
                        w->step3++;
                        w->step4 = 0;
                        spawn_room_entry_widgets(3);
                    }
                } else {
                    CharChoice_MoveCursorF2(w);
                }
            } else if (input_pressed(PAD_OK) != 0) {
                w->step2++;
                w->step3 = 0;
                w->step4 = 0;
                request_bank12_sound_by_event(1);
            }
        }
        break;
    case 2:
        /* Step 2: the details page, until button 0x200 or cancel (0x210). */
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
/* The character choice when entering a room. The screen has two rows: the character list and the confirm row below
   it. On the character row, left and right move the character cursor; on the confirm row, confirm takes the
   character. On either, the page buttons switch the tab, button 0x200 opens the details page, and cancel goes back to
   the room list. When the chosen room closes meanwhile, it goes to the leave steps. Runs every frame of that step
   (dispatch_room_join_frontend_seven_phases).
   Name: worked out from what it does.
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
        /* Step 1: up and down move between the two rows; cancel goes back to the room list; the page buttons switch
           the tab; button 0x200 opens the details; confirm on the confirm row takes the character. */
        if (guard_selected_room_status() != 0) {
            w->step2 = 4;
            w->step3 = 0;
        } else if (cursor_nav_byte((s8 *)&w->unk8D0[BY_GAME(8, 9)], 1, 2) == 0) {
            if (input_pressed(PAD_BACK) != 0) {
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
            } else if (input_pressed(PAD_OK) != 0) {
                w->step2++;
                w->step3 = 0;
                w->step4 = 0;
                request_bank12_sound_by_event(1);
            }
        }
        break;
    case 2:
        /* Step 2: the details page, until button 0x200 or cancel (0x210). */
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

/* Finds a character's id in the game's table of character ids (the table ends with id 999; its ids are kept one less)
   and answers the number stored beside it, which the callers use to pick the character's picture or record. Answers
   999 when the id is not in the table. Runs when the character choice moves its cursor and when a joining player's
   record is read (CharChoice_MoveCursor, get_selected_room_field, Room_TakeJoiner).
   Name: worked out from what it does (first given by the PAL server project's labels).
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

/* Keeps a list position inside a list: o is the list (its length is at byte 0xA), i a position. A position below 0
   goes to the last entry; any other is divided by the length and the remainder kept, so one past the end comes back
   to the first. Runs when the character choice moves its cursor round (CharChoice_MoveCursor).
   Name: worked out from what it does (first given by the PAL server project's labels).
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

/* Joining step 2, the password: when the chosen room needs a password (its password mark), the player types it, up
   to 8 letters, on the on-screen keyboard (into the game's password text) and answers a two-choice question; the
   first choice, or a room without a password, goes on to entering the room, the second back to the character choice.
   Cancelling the keyboard only closes it in File 1; File 2 goes on as if the letters were confirmed. When the chosen
   room closes meanwhile, it goes to the leave steps. Runs every frame of that step
   (dispatch_room_join_frontend_seven_phases). Waits are in frames, 30 a second.
   Name: worked out from what it does.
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
#if defined(VERSION_F2) || defined(VERSION_F1_US)   /* US File 1 goes on after a cancel too, as File 2 does */
        case -1:
#endif
            w->step3++;
            w->countdown = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
#if defined(VERSION_F1) && !defined(VERSION_F1_US)
        case -1:
#endif
            SoftKeyboard_exit();
            break;
        }
        break;
    case 3:
        /* Step 3: wait 6 frames, then put up the question's page (layout 8). */
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            w->countdown = 0x10;
            create_overlay_layout_lists(8);
        }
        break;
    case 4:
        /* Steps 4 and 5: after 16 frames (about half a second) build the two-choice question, then wait again. */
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
            if (input_pressed(PAD_OK) != 0) {
                w->step3++;
                request_bank12_sound_by_event(1);
                w->countdown = 8;
            } else if (input_pressed(PAD_BACK) != 0 && w->unk43C == 0) {
                request_bank12_sound_by_event(2);
                w->unk43C = 1;
            }
        }
        break;
    case 7:
        /* Step 7: after 8 frames, the first choice enters the room (step 9), the second goes back to the character
           choice (step 8). */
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
/* Enters the chosen room: sends our short record, asks to enter and waits up to 1,800 frames (1 minute) for the
   answer; a refusal asks to leave the room, then shows the refusal. File 2 sends the record with its own call, and
   when the room closes meanwhile it asks to leave and goes to the leave steps. Runs every frame of that step
   (dispatch_room_join_frontend_seven_phases).
   Step map (w->step3): 0 send our record; 1, 3, 6, 9 wait for the server; 2 ask to enter; 4 the answer (0 in, 1
   refused, 2 refused for good); 5 and 8 ask to leave the room; 7 back to the room's page; 10 to the refusal message
   (0x89 or, after answer 2, 0xB8).
   Name: worked out from what it does.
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
        d = (NetMiniData *)(b + F2_WEST(0x1C40, 0x1E50));
        memset(d, 0, sizeof(NetMiniData));
        build_play_statistics(d);
        /* Code note: the chosen entry's number is read through the front end's bytes, as in File 1. */
        d->id = v->e[*(s16 *)&gNetFront[4]].id;
        d->kind = (s8)v->e[*(s16 *)&gNetFront[4]].kind;
        d->sub = (s8)v->e[*(s16 *)&gNetFront[4]].sub;
        d->scenario = D_00306645[0];
#if defined(NETFRONT_REGIONAL)
        d->unkD0 = 0;
        d->unkD2 = 0;
#endif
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
        NET_ROOMS_STEP(w);
        Room_RequestLeave(Match_TakeEntryAnswer);
        break;
    case 7:
        /* Step 7: back to the chosen room's page. */
        w->step2 = 0;
        w->step3 = 0;
        w->step4 = 0;
        w->unk979 = -1;
        break;
    case 10:
        /* Step 10: the refusal: message 0x89 (step2 4), or 0xB8 (step2 7) after a refusal for good. */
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
/* Enters the chosen room: sends our short record, asks to enter and waits up to 1,800 frames (1 minute) for the
   answer; a refusal asks to leave the room. Runs every frame of that step (dispatch_room_join_frontend_seven_phases).
   Name: worked out from what it does.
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
        d = (NetMiniData *)(b + US_F1(0x1BE8, 0x19F8));
        memset(d, 0, sizeof(NetMiniData));
        build_play_statistics(d);
        /* Code note: the chosen entry's number is read through the front end's bytes, so it is read again for each
           line, as the original does. */
        d->id = v->e[*(s16 *)&gNetFront[4]].id;
        d->kind = (s8)v->e[*(s16 *)&gNetFront[4]].kind;
        d->sub = (s8)v->e[*(s16 *)&gNetFront[4]].sub;
        d->scenario = D_00306645[0];
#ifdef VERSION_F1_US
        d->unkD0 = 0;
        d->unkD2 = 0;
#endif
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
        NET_ROOMS_STEP(w);
        Room_RequestLeave(func_005AFCC0);
        break;
    }
}
#endif

#ifdef VERSION_F2
/* File 2's check of the chosen room before it is entered: when the room is no longer open, the leave steps (step2 4);
   else the next step. File 2's rooms are not tied to a scenario file. Runs as joining step 5
   (dispatch_room_join_frontend_seven_phases).
   Name: worked out from what it does.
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
/* Checks that the chosen room is still open and that its scenario (kept in the room's settings, bits 20 to 23) is
   the one this disc plays; otherwise it shows ready-made message -0x60 and, when the player presses confirm or
   cancel after 16 frames (about half a second), goes back to the room list. File 2 only checks that the room is open.
   Runs as joining step 5 (dispatch_room_join_frontend_seven_phases).
   Name: worked out from what it does.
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
        /* Step 1: the "wrong scenario" message; step 2 waits 16 frames; step 3 waits for confirm or cancel. */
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

/* Checks where the chosen room's players play the game files from (its settings: 0x10000 the disc, 0x20000 the hard
   disk) against this console (2: from the hard disk). When they match, it goes on to the chosen room's page (step2
   0); else it asks whether to switch (confirm_resident_mode_switch) or, with no hard disk, refuses with message
   -0x5F. Before asking it sets the "movie and music running" mark (w->unk966 = 1). Runs as joining step 6
   (dispatch_room_join_frontend_seven_phases).
   Name: worked out from what it does (first given by a fan's label list).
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

/* Asks yes or no before entering a room whose players play from the other place (disc or hard disk), then switches
   where this console reads the game files from (begin_resource_root_switch) and shows the result. kind 1 switches to
   the hard disk, 0 to the disc; it picks the messages. While the "movie and music running" mark (w->unk966) is 0, as
   it is while the switch runs, every frame also starts the small looping movie and the lobby's song again (the song
   only when none plays). The name's "resident mode" (a fan's
   word) is this choice of where the files come from. Runs every frame of that check (check_room_mode_compat).
   Step map (w->step4): 0 the question (message -0x55 for the hard disk, -0x54 for the disc); 1 the answer: left
   (or the USB keyboard's left arrow, or Shift and Tab) is yes, right (or the right arrow, or Tab) is no, confirm
   takes it, cancel goes back to the room list; 2 after 8 frames, start the switch; 3 wait for it: done shows -0x5C or
   -0x5D, failed shows -0x53; 4 after 90 frames (3 seconds) go on to the chosen room's page; 5 and 6 after a failure,
   wait 30 frames (1 second), then up to 90 frames or a button, then back to the room list.
   Name: worked out from what it does (first given by a fan's label list).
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

/* Checks the chosen room is still open (its status is 3 or 4). When it is not, it closes every message box and the
   on-screen keyboard, clears a work number, and answers 1; File 1 also moves straight to the leave steps. Answers 0
   while the room is open. The joining steps run it every frame.
   Name: worked out from what it does (first given by a fan's label list).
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

/* Runs the room list's leave steps, by step2 (byte 0xF of the work): 0 shows the server's message and asks to leave
   the lobby; 1 shows a message and goes back; 2 shows the server's message and asks to leave the room; File 2 adds 3,
   entering the lobby's levels again. Runs every frame of the room list's step 4 (run_room_list_phase).
   Name: worked out from what it does (first given by a fan's label list).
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

/* Shows the server's message in a message box for 47 frames (about a second and a half), then asks the server to
   leave the lobby and waits for the answer. Runs every frame of that leave step (dispatch_room_leave_modal).
   Step map (w[0x10]): 0 show the message; 1 wait; 2 ask to leave the lobby; 3 wait for the answer.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void schedule_leave_after_error(s8 *w) {
    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        create_modal_for_tagged_text(0x14, w + BY_GAME(NFU(0x5C8), NF2(0x5E4)));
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

/* Shows a message until the player presses confirm or cancel: the server's own message when the message number is
   0x14, else that ready-made message. Then it goes back to where the refusal came from (w->unk94C): 0 to 2 the room
   list's choosing step, 3 the joining steps' character choice, 4 the room list (File 1 its choosing step, File 2
   fetching it again), with its rows rebuilt. Runs every
   frame of that leave step (dispatch_room_leave_modal).
   Name: worked out from what it does (first given by a fan's label list).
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
                w->step = F1_US(1, 0);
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
                w->step = BY_GAME(F1_US(1, 0), 0);
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
                w->unk444 = 0;
                w->unk445 = 0;
                w->unk94C = 1;
#ifndef VERSION_F1_US
                alloc_room_browser_rows();
#endif
                break;
            }
            w->unk440 = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    }
}

/* Shows the server's message for 47 frames (about a second and a half), then asks the server to leave the room (not
   the lobby, as schedule_leave_after_error does) and waits for the answer. Runs every frame of that leave step
   (dispatch_room_leave_modal).
   Step map (w[0x10]): 0 show the message; 1 wait; 2 ask to leave the room; 3 wait for the answer.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Room_LeaveAfterError(s8 *w) {
    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        create_modal_for_tagged_text(0x14, w + BY_GAME(NFU(0x5C8), NF2(0x5E4)));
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
        NET_ROOMS_STEP(w);
        Room_RequestLeave(func_005AFC50);
        break;
    case 3:
        wait_request_or_leave();
        break;
    }
}
