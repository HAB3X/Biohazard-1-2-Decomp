/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > rooms and floors > joined_room_screens.c */
/* The online lobby's screens for a room you have joined: the room's menu, the "ready" question, the member list with
   each member's play record, the two room pages (prompts), and leaving the room. The front end's work (NetFrontWork,
   netwk_front.h) holds the screen in byte 1 and four step counters (step at 0xE, step2 at 0xF, step3 at 0x10, step4 at
   0x11); many functions here still reach them as w[0xF] and the like. Each screen is a step function run once a frame.
   Most server requests start a timeout, note which request is awaited (awaitedRequest, byte 0x42B) and wait in
   wait_request_or_leave, which leaves the lobby when the server does not answer in time.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "online/cnet_west.h"
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "netwk_message_boxes.h"
#include "online_game_session_decls.h"
#include "online_lobby_chat_decls.h"
#include "joined_room_screens_decls.h"
#include "ctrl_bits.h"
#ifdef VERSION_F2
#include "menu_screens_f2.h"
#endif

void Lobby_SubstateDispatch(u8 *);
void RoomPrompt_Run(u8 *, s32);

#ifdef VERSION_F2
void Lobby_SubstateDispatch(u8 *w);
void RoomPrompt_Run(u8 *w, s32 other);
/* Runs, once a frame, the joined room's sub-screen (the front end's second number, unk1): 0 the room's own steps, 1 the
   member page, 6 and 7 the two room pages, 3 the mailbox; File 2 adds 10, the player list. FrontEnd_RunFrame runs it
   every frame while front end screen 4, the room the player joined, is up. Nothing runs while
   FrontEnd_HandleRequests is handling a server message.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void dispatch_joined_room_modes(u8 *w) {
    s32 r;

    if (FrontEnd_HandleRequests(w) == 0) {
        switch (*(s8 *)(w + 1)) {
        case 0:
            Lobby_SubstateDispatch(w);
            break;
        case 1:
            MemberPage_Run(w);
            break;
        case 7:
            RoomPrompt_Run(w, 0);
            break;
        case 6:
            RoomPrompt_Run(w, 1);
            break;
        case 3:
            /* The mailbox: closing it (1) or an error (-2) returns to the member screen (step 6). */
            r = Mailbox_Run(w);
            if (r == 1 || r == -2) {
                Mailbox_Close(w);
                w[0xF] = 6;
            }
            break;
        case 10:
            /* The player list: leaving it returns to the member screen. */
            if (PlayerList_UiDispatch() != 0) {
                PlayerList_Leave(w);
                w[0xF] = 6;
            }
            break;
        }
    }
}
#else
/* Runs, once a frame, the joined room's sub-screen (the front end's second number, unk1): 0 the room's own steps, 1 the
   member page, 2 the user search, 3 the mailbox (File 1's mailbox screen, func_005A9930), 6 and 7 the two room pages.
   FrontEnd_RunFrame runs it every frame while front end screen 4, the room the player joined, is up. Nothing runs
   while FrontEnd_HandleRequests is
   handling a server message.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void dispatch_joined_room_modes(u8 *w) {
    if (FrontEnd_HandleRequests(w) == 0) {
        switch (*(s8 *)(w + 1)) {
        case 0:
            Lobby_SubstateDispatch(w);
            break;
        case 1:
            run_member_page(w);
            break;
        case 7:
            RoomPrompt_Run(w, 0);
            break;
        case 6:
            RoomPrompt_Run(w, 1);
            break;
        case 2:
            service_member_lookup_modal(w);
            break;
        case 3:
            func_005A9930(w);
            break;
        }
    }
}
#endif

void JoinedRoom_Begin();
void refresh_joined_room_directory(u8 *b);
void service_room_ready_menu();
void JoinedRoom_AskMatchEntry();
void JoinedRoom_WaitMatchEntry();
void RoomMembers_RunScreen();
void JoinedRoom_CancelMatchEntry(NetFrontWork *w);
void Room_ShowMessageThenLeave();
void Screen_AdvanceStep();

/* Runs the joined room's own step (the front end's second step counter, step2), once a frame: 0 start, 1 fetch the
   room's details from the server, 2 go on, 3 the "ready" question, 4 ask to enter the match, 5 wait for the answer,
   6 the member screen, 7 cancel the match entry (JoinedRoom_CancelMatchEntry), 8 show a message and leave.
   dispatch_joined_room_modes runs it for sub-screen 0.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Lobby_SubstateDispatch(u8 *o) {
    switch (*(s8 *)(o + 0xf)) {
    case 0:
        JoinedRoom_Begin(o);
        break;
    case 1:
        refresh_joined_room_directory(o);
        break;
    case 2:
        Screen_AdvanceStep(o);
        break;
    case 3:
        service_room_ready_menu(o);
        break;
    case 4:
        JoinedRoom_AskMatchEntry(o);
        break;
    case 5:
        JoinedRoom_WaitMatchEntry(o);
        break;
    case 6:
        RoomMembers_RunScreen(o);
        break;
    case 7:
        JoinedRoom_CancelMatchEntry((NetFrontWork *)o);
        break;
    case 8:
        Room_ShowMessageThenLeave(o);
        break;
    }
}

#ifdef VERSION_F2
extern u8 D_0062EB07[], D_0062EB08[];
/* Starts the joined room: clears the cursors and the page's pictures and goes to the next step. When the room already
   holds a match (two marks of the work: 2,421 and 2,422 bytes in, in File 2), it goes straight to step 4 to enter it.
   It also sets two countdowns, 60 and 20 frames (2 seconds and two thirds of a second), for the room's timed jobs,
   and sets the list's cursor and first shown line (File 2: the cursor starts on line 1 when the room holds a match).
   Lobby_SubstateDispatch runs it as step 0, once, as the room opens.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void JoinedRoom_Begin(s8 *w) {
    if (w[NF2(0x975)] != 0 || w[NF2(0x976)] != 0) {
        w[0xF] = 4;
        w[0x10] = 0;
    } else {
        w[0xF]++;
        w[0x10] = 0;
    }
    w[NF2(0x563)] = 0;
    /* Clear the page's pictures (each picture is a "widget" with its own small job). */
    clear_overlay_callback_pool();
    if ((s8)D_0062EB7E[0] != 0) {
        D_0062EB06[0] = 1;
        D_0062EB08[0] = 1;
    } else {
        D_0062EB06[0] = 0;
        D_0062EB08[0] = 0;
    }
    D_0062EB07[0] = 0;
    *(s32 *)(w + NF2(0x97C)) = 0x3C;
    *(s32 *)(w + NF2(0x980)) = 0x14;
    w[NF2(0x977)] = 0;
}
#else
/* Starts the joined room: clears the cursors and the page's pictures and goes to the next step. When the room already
   holds a match (two marks of the work, unk94D and unk94E), it goes straight to step 4 to enter it. It also sets two
   countdowns, 60 and 20 frames (2 seconds and two thirds of a second), for the room's timed jobs.
   Lobby_SubstateDispatch
   runs it as step 0, once, as the room opens.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void JoinedRoom_Begin(s8 *w) {
    w[NFU(0x8D6)] = 0;
    w[NFU(0x8D7)] = 0;
    w[NFU(0x8D8)] = 0;
    w[0x448] = 0;
    if (w[NFU(0x94D)] != 0 || w[NFU(0x94E)] != 0) {
        w[0xF] = 4;
        w[0x10] = 0;
    } else {
        w[0xF]++;
        w[0x10] = 0;
    }
    w[NFU(0x547)] = 0;
    clear_overlay_callback_pool();
    *(s32 *)(w + NFU(0x954)) = 0x3C;
    *(s32 *)(w + NFU(0x958)) = 0x14;
    w[NFU(0x94F)] = 0;
}
#endif

void func_005B3DB0();
void cnLBS_Read_RoomName(u16, void (*)());
void cnLBS_Read_RoomJoinInfo(u16, void (*)());
void LobbyReq_RoomPlayers(u16, void (*)());
void Lobby_AskRoomTimeLeft(u16, void (*)());
void cnLBS_Read_MatchEntryJoinUser(u16, void (*)());
void cnLBS_Read_RoomProperty(u16, void (*)());

/* Fetches the room's details from the server, a step a frame (step3): the plaza's room names, who is in each room, how
   to join, how many players, the time left, who has entered the match and the room's settings. Each answer arrives in
   its own handler. Then it asks for the room's rules, copies the rooms and members into the room list and takes the
   plaza's name and rule.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void refresh_joined_room_directory(u8 *b) {
    s32 k;
    NetSnapRoom *s;
    s32 i;
    NetFrontWork *w = (NetFrontWork *)b;
    NetSnapList list;
    NetAreaList *r;
    u16 id = cnLbc_CheckInFloorOrder(2);
    u8 *n;

    switch (w->step3) {
    case 0:
        /* Step 0: clear the lists (10,440 and 169,301 bytes), number the 30 plazas, and send the seven requests; a
           "please wait" box (message 118) shows. */
        w->step3++;
        memset(PlazaInfo, 0, 0x28C8);
        memset(gNetAreaList, 0, 0x29555);
        for (i = 29; i >= 0; i--) {
            ((NetPlazaInfo *)PlazaInfo)[i].number = i + 1;
        }
        start_request_timeout();
        cnLBS_Read_RoomName(id, handle_room_name_answer);
        cnLBS_Read_RoomJoinInfo(id, handle_room_join_info_answer);
        cnLBS_Read_RoomMemberList(id, handle_room_member_slots_answer);
        LobbyReq_RoomPlayers(id, handle_room_user_count_answer);
        Lobby_AskRoomTimeLeft(id, func_005B3DB0);
        cnLBS_Read_MatchEntryJoinUser(id, handle_match_entry_answer);
        cnLBS_Read_RoomProperty(id, handle_room_property_answer);
        w->countdown = 0x10;
        create_predefined_modal_text_callback(0x76);
        break;
    case 1:
        /* Steps 1 and 2: one frame each. */
        w->step3++;
        break;
    case 2:
        w->step3++;
        break;
    case 3:
        /* Step 3: after 17 frames (16 down to below 0), ask for the room's rules. */
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            start_request_timeout();
            w->awaitedRequest = BY_GAME(0x15, 0x16);
            cnLBS_Read_RoomRuleAllocation(cnLbc_CheckInFloorOrder(2), Room_TakeRulesAnswer);
        }
        break;
    case 4:
        /* Step 4: wait for the answer. */
        wait_request_or_leave();
        break;
    case 5:
        /* Step 5: copy each room's name, its count and its members into the room list. */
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
        break;
    case 6:
        /* Step 6: go to step2 4 (ask to enter the match, JoinedRoom_AskMatchEntry); keep the plaza's name and rule,
           and close the wait box. */
        w->step2 = 4;
        w->step3 = 0;
        w->unk94D = 1;
        i = (u16)(cnLbc_CheckInFloorOrder(2) - 1);
        strcpy((char *)D_005FFF52, (char *)((NetPlazaInfo *)PlazaInfo)[i].name);
        D_005FFF92[0] = D_0062960F[i].unk0;
        request_modal_close_by_id_or_all_marker(0x4C);
        break;
    }
}

/* Goes to the next step (step2) and starts it at its first sub-step. Lobby_SubstateDispatch runs it as step 2, so the
   room goes on to the "ready" question.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Screen_AdvanceStep(u8 *o) {
    ((s8 *)o)[0xF]++;
    o[0x10] = 0;
}

#ifdef VERSION_F2
void softkbd_try_open(void);
/* The room's "ready" question, once a frame (Lobby_SubstateDispatch's step 3). Confirm goes on to enter the match,
   with an 8-frame pause (about a quarter of a second); cancel puts the cursor on the second answer (No); the
   directions move the cursor. While no chat line is typed, a mark of the screen (unk962 in File 1, unk98A in File 2)
   says the question has the controls. When the members have changed it asks the server for the time left again. The
   chat window is drawn below. File 2 also lets the player open the on-screen keyboard.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void service_room_ready_menu(u8 *obj) {
    s8 *w = (s8 *)obj;

    /* The members changed: ask for the time left again. */
    if (w[NF2(0x977)] != 0) {
        w[NF2(0x977)] = 0;
        Lobby_AskRoomTimeLeft(gLobbyFloor[0], func_005B3DB0);
    }
    softkbd_try_open();
    /* While no chat line is being typed: confirm, cancel or move. */
    if (run_chat_line() == 0) {
        w[NF2(0x98A)] = 1;
        if (input_pressed(PAD_OK) != 0) {
            w[0xF]++;
            w[0x10] = 0;
            request_bank12_sound_by_event(1);
            *(s16 *)(w + 0x16) = 8;
            w[NF2(0x98A)] = 0;
        } else if (input_pressed(PAD_BACK) != 0) {
            request_bank12_sound_by_event(2);
            w[NF2(0x8FF)] = 1;
            w[NF2(0x98A)] = 0;
        } else {
            cursor_nav_byte(w + NF2(0x8FF), 1, 3);
        }
    }
    /* Draw the chat window. */
    ChatWindow_DrawRowsF2(2);
}
#else
/* The room's "ready" question, once a frame (Lobby_SubstateDispatch's step 3). Confirm goes on to enter the match,
   with an 8-frame pause (about a quarter of a second); cancel puts the cursor on the second answer (No); the
   directions move the cursor. While no chat line is typed, a mark of the screen (unk962 in File 1, unk98A in File 2)
   says the question has the controls. When the members have changed it asks the server for the time left again. The
   chat window is drawn below. A key opens a chat line.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void service_room_ready_menu(u8 *obj) {
    s8 *w = (s8 *)obj;

    /* The members changed: ask for the time left again. */
    if (w[NFU(0x94F)] != 0) {
        w[NFU(0x94F)] = 0;
        Lobby_AskRoomTimeLeft(gLobbyFloor[0], func_005B3DB0);
    }
    /* While no chat line is being typed: open one, or confirm, cancel or move. */
    if (run_chat_line() == 0) {
        w[NFU(0x962)] = 1;
        if (open_chat_line_on_key() != 0) {
            return;
        }
        if (input_pressed(PAD_OK) != 0) {
            w[0xF]++;
            w[0x10] = 0;
            request_bank12_sound_by_event(1);
            *(s16 *)(w + 0x16) = 8;
            w[NFU(0x962)] = 0;
        } else if (input_pressed(PAD_BACK) != 0) {
            request_bank12_sound_by_event(2);
            w[NFU(0x8D6)] = 1;
            w[NFU(0x962)] = 0;
        } else {
            cursor_nav_byte(w + NFU(0x8D6), 1, 3);
        }
    }
    /* Draw the chat window. */
    ChatWindow_DrawRows(0);
}
#endif

void RoomPropertyOn_OnResult(void);

/* Asks the server to enter the room's match, and goes to the next step, which waits for the answer. It sets the work's
   request mark (unk443) to 2 and notes the request awaited (22 in File 1, 23 in File 2). Lobby_SubstateDispatch runs
   it as step 4.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void JoinedRoom_AskMatchEntry(u8 *o) {
    ((s8 *)o)[0xF]++;
    o[0x10] = 0;
    o[0x443] = 2;
    start_request_timeout();
    o[0x42B] = BY_GAME(0x16, 0x17);
    Lobby_AskMatchEntry(1, RoomPropertyOn_OnResult);
}

/* Waits for the server's answer to entering the match; then goes on to the member screen with its four cursors cleared
   (the record page, the shown line and two more of the screen). Lobby_SubstateDispatch runs it as step 5.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void JoinedRoom_WaitMatchEntry(NetFrontWork *w) {
    switch (w->step3) {
    case 0:
        wait_request_or_leave(w);
        break;
    case 1:
        w->step2++;
        w->step3 = 0;
        w->unk97E = 0;
        w->unk97D = 0;
        w->unk97B = 0;
        w->unk97A = 0;
        break;
    }
}

#ifdef VERSION_F2
void softkbd_try_open(void);

/* The room's member screen, once a frame: the room's summary, or each member's details and play record. The player
   browses the members; the page buttons (the menu's next- and previous-page buttons, 0x80 and 0x40 here) turn the
   record's four pages. When the match is started it counts down and calls cnLBS_MatchStart, then allows 900 frames
   (30 seconds) for the start. When the members have changed it asks for the time left again. Lobby_SubstateDispatch
   runs it as step 6. It builds its pages with RoomMembers_BuildSummaryPage (the summary) and
   RoomMembers_BuildDetailPage (the details).

   Steps (step3): 0 build the page; 1 wait 10 frames; 2 browse; 3 leave to the next step; 4 start the match; 5 wait.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void RoomMembers_RunScreen(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;

    if (w->unk94F != 0) {
        w->unk94F = 0;
        Lobby_AskRoomTimeLeft(gLobbyFloor[0], func_005B3DB0);
    }
    switch (w->step3) {
    case 0:
        /* Step 0: build the summary (step4 0) or the detail page, and fill the shown member's record. */
        w->step3++;
        if (w->step4 == 0) {
            RoomMembers_BuildSummaryPage((NetF2Work *)w);
        } else {
            RoomMembers_BuildDetailPage((NetF2Work *)w);
        }
        w->unk97E = 0;
        l->cur = w->unk448;
        w->countdown = 0xA;
        PlayRecord_FillPage(w);
        memcpy((void *)(gScreenWorkMem[0] + F2_WEST(0xC9180, 0xCF280)), l->rec[l->cur].info, F2_WEST(0xD0, 0xD4));
        memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
        break;
    case 1:
        /* Step 1: wait 10 frames, keeping the record up to date. */
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            w->unk450 = 1;
        }
        PlayRecord_FillPage(w);
        memcpy((void *)(gScreenWorkMem[0] + F2_WEST(0xC9180, 0xCF280)), l->rec[l->cur].info, F2_WEST(0xD0, 0xD4));
        memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
        break;
    case 2:
        /* Step 2: browse. On the summary, the menu runs (and the on-screen keyboard can open). */
        w->unk962 = 1;
        if (w->step4 == 0) {
            softkbd_try_open();
            if (run_chat_line() == 0) {
                RoomListMenu_RunF2(w);
            }
            break;
        }
        /* On the details: another member chosen, a page turned, or the list scrolled. */
        if (MemberList_ShiftShown(w) != 0) {
            memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
            memcpy((void *)(gScreenWorkMem[0] + F2_WEST(0xC9180, 0xCF280)), l->rec[l->cur].info, F2_WEST(0xD0, 0xD4));
        } else if (input_pressed(0x80) != 0) {
            (*(s8 *)&w->unk97B)++;
            *(s8 *)&w->unk97B &= 3;
            w->unk97E = 0;
        } else if (input_pressed(0x40) != 0) {
            (*(s8 *)&w->unk97B)--;
            *(s8 *)&w->unk97B &= 3;
            w->unk97E = 0;
        } else if (gMemberLineCount[0] > 9) {
            if (cursor_nav_byte((s8 *)&w->unk97E, (u8)(gMemberLineCount[0] - 9), 2) == 0) {
                RoomListMenu_RunF2(w);
            }
        } else {
            RoomListMenu_RunF2(w);
        }
        PlayRecord_FillPage(w);
        break;
    case 3:
        /* Step 3: after the countdown, go to the next step. */
        w->countdown--;
        if (w->countdown < 0) {
            w->step2++;
            w->step3 = 0;
            w->unk443 = 2;
        }
        break;
    case 4:
        /* Step 4: after the countdown, start the match (900 frames to wait for it). */
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            w->unk443 = 1;
            w->countdown = 0x384;
            cnLBS_MatchStart();
        }
        break;
    case 5:
        /* Step 5: after that wait, start the screen again. */
        w->countdown--;
        if (w->countdown < 0) {
            w->step3 = 0;
        }
        break;
    }
}

/* File 2's room menu (File 1's is RoomListMenu_Run), once a frame: a row of choices, with two more beside the last. In
   a room with a match (the "four entries" mark) there are six, else five. Left and right (the buttons or the stick)
   walk the row; up and down walk the side choices. Confirm takes a choice: join the match (refused when the room is
   full, by a table of the floor's numbers), turn the view between the summary and the details, open the mailbox or
   the player list, or go back. Cancel jumps to the back choice. The room's page runs it every frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomListMenu_RunF2(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    s32 last;
    s32 mid;
    s32 n;

    /* How many choices: six with a match, else five. */
    if (w->unk94E != 0) {
        last = 5;
        mid = 3;
    } else {
        last = 4;
        mid = 2;
    }
    /* On the details, the cursor moves up and down; on the row, left and right (button or stick). */
    if (w->step4 != 0) {
        cursor_nav_byte(&l->choice, (u8)mid, 3);
    } else if (l->choice >= 0 && l->choice < mid) {
        if (input_pressed(0x40004) != 0) {
            if (l->choice <= 0) {
                l->choice = 0;
            } else {
                l->choice--;
                request_bank12_sound_by_event(0);
            }
        } else if (input_pressed(0x80008) != 0) {
            l->choice++;
            request_bank12_sound_by_event(0);
        }
    } else if (l->choice >= mid + 1 && l->choice <= last) {
        /* On the side choices, up and down. */
        if (input_pressed(0x10001) != 0) {
            if (l->choice >= last) {
                l->choice = last;
            } else {
                l->choice++;
                request_bank12_sound_by_event(0);
            }
        } else if (input_pressed(0x20002) != 0) {
            l->choice--;
            request_bank12_sound_by_event(0);
        }
    } else {
        if (input_pressed(0x40004) != 0) {
            l->choice--;
            request_bank12_sound_by_event(0);
        } else if (input_pressed(0x80008) != 0) {
            l->choice = mid;
        } else if (input_pressed(0x10001) != 0) {
            l->choice++;
            request_bank12_sound_by_event(0);
        } else if (input_pressed(0x20002) != 0) {
            l->choice = mid;
        }
    }
    if (w->unk94E != 0) {
        /* With a match: confirm takes the choice. */
        if (input_pressed(CTRL_CONFIRM) != 0) {
            switch (l->choice) {
            case 0:
                /* Join the match, when the room has a free place. */
                n = cnLbc_CheckInFloorOrder(2) - 1;
                if (w->unk452 < D_0062960A[n].v) {
                    request_bank12_sound_by_event(5);
                    return;
                }
                w->step3 = 4;
                w->unk962 = 0;
                w->unk450 = 0;
                w->unk962 = 0;
                w->unk443 = 1;
                break;
            case 2:
                /* Back. */
                w->step3++;
                w->unk450 = 0;
                w->unk962 = 0;
                break;
            case 1:
                return;
            case 3:
                /* Turn between the summary and the details. */
                w->step3 = 0;
                w->step4 ^= 1;
                l->unk8D8 = l->choice;
                w->unk962 = 0;
                if (l->rec[l->cur].name[0] == 0) {
                    l->unk448 = 0;
                }
                break;
            case 4:
                /* The mailbox. */
                l->unk8D8 = l->choice;
                Mailbox_Open(w);
                break;
            case 5:
                /* The player list. */
                l->unk8D8 = l->choice;
                PlayerList_Reset(w);
                break;
            }
            request_bank12_sound_by_event(1);
            w->countdown = 1;
        } else if (input_pressed(CTRL_MENU_CANCEL) != 0 && l->choice != 2) {
            /* Cancel jumps to Back. */
            request_bank12_sound_by_event(2);
            l->choice = 2;
            w->unk962 = 0;
        }
    } else {
        /* Without a match: there is nothing to join (the refused sound). */
        if (input_pressed(CTRL_CONFIRM) != 0) {
            switch (l->choice) {
            case 0:
                request_bank12_sound_by_event(5);
                break;
            case 1:
                w->step3++;
                w->unk450 = 0;
                request_bank12_sound_by_event(1);
                w->countdown = 1;
                w->unk962 = 0;
                break;
            case 2:
                w->step3 = 0;
                w->step4 ^= 1;
                l->unk8D8 = l->choice;
                if (l->rec[l->cur].name[0] == 0) {
                    l->unk448 = 0;
                }
                request_bank12_sound_by_event(1);
                break;
            case 3:
                l->unk8D8 = l->choice;
                Mailbox_Open(w);
                request_bank12_sound_by_event(1);
                break;
            case 4:
                l->unk8D8 = l->choice;
                PlayerList_Reset(w);
                request_bank12_sound_by_event(1);
                break;
            }
        } else if (input_pressed(CTRL_MENU_CANCEL) != 0 && l->choice != 1) {
            request_bank12_sound_by_event(2);
            l->choice = 1;
            w->unk962 = 0;
        }
    }
}
#else
/* The room's member screen, once a frame: the room's summary, or each member's details and play record. The player
   browses the members; the page buttons (the menu's next- and previous-page buttons, 0x80 and 0x40 here) turn the
   record's four pages. When the match is started it counts down and calls cnLBS_MatchStart, then allows 900 frames
   (30 seconds) for the start. When the members have changed it asks for the time left again. Lobby_SubstateDispatch
   runs it as step 6. It builds its pages with build_joined_room_summary (the summary) and
   build_joined_room_detail_panels_and_menu (the details).

   Steps (step3): 0 build the page; 1 wait 10 frames; 2 browse; 3 leave to the next step; 4 start the match; 5 wait.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void RoomMembers_RunScreen(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;

    if (w->unk94F != 0) {
        w->unk94F = 0;
        Lobby_AskRoomTimeLeft(gLobbyFloor[0], func_005B3DB0);
    }
    switch (w->step3) {
    case 0:
        /* Step 0: build the summary (step4 0) or the detail page, and fill the shown member's record. */
        w->step3++;
        if (w->step4 == 0) {
            build_joined_room_summary(w);
        } else {
            build_joined_room_detail_panels_and_menu(w);
        }
        w->unk97E = 0;
        l->cur = w->unk448;
        w->unk8D0[8] = 0;
        w->countdown = 0xA;
        PlayRecord_FillPage(w);
        break;
    case 1:
        /* Step 1: wait 10 frames, keeping the record up to date. */
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            w->unk450 = 1;
        }
        PlayRecord_FillPage(w);
        memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDD6C0, 0xDD740), F2_WEST(0xC9180, 0xCF280))),
               l->rec[l->cur].info, US_F1(0xD4, 0xD0));
        memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
        break;
    case 2:
        /* Step 2: browse. On the summary, the menu runs unless a chat line is open. */
        w->unk962 = 1;
        if (w->step4 == 0) {
            if (run_chat_line() != 0 || open_chat_line_on_key() != 0) {
                break;
            }
            RoomListMenu_Run(w);
        } else {
            /* On the details: another member chosen, a page turned, or the list scrolled. */
            if (MemberView_Step(w) != 0) {
                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDD6C0, 0xDD740), F2_WEST(0xC9180, 0xCF280))),
                       l->rec[l->cur].info, US_F1(0xD4, 0xD0));
            } else if (input_pressed(0x80) != 0) {
                (*(s8 *)&w->unk97B)++;
                *(s8 *)&w->unk97B &= 3;
                w->unk97E = 0;
            } else if (input_pressed(0x40) != 0) {
                (*(s8 *)&w->unk97B)--;
                *(s8 *)&w->unk97B &= 3;
                w->unk97E = 0;
            } else if (gMemberLineCount[0] > 9) {
                if (cursor_nav_byte((s8 *)&w->unk97E, (u8)(gMemberLineCount[0] - 9), 2) == 0) {
                    RoomListMenu_Run(w);
                }
            } else {
                RoomListMenu_Run(w);
            }
            PlayRecord_FillPage(w);
#ifdef VERSION_F1_US    /* US File 1 takes the shown room again while the picked one has no handle */
            if (l->picked.unk288[0] == 0) {
                memcpy((void *)(gScreenWorkMem[0] + 0xDD740), l->rec[l->cur].info, 0xD4);
                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
            }
#endif
        }
        break;
    case 3:
        /* Step 3: after the countdown, go to the next step. */
        w->countdown--;
        if (w->countdown < 0) {
            w->step2++;
            w->step3 = 0;
            w->unk443 = 2;
        }
        break;
    case 4:
        /* Step 4: after the countdown, start the match (900 frames to wait for it). */
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            w->unk443 = 1;
            w->countdown = 0x384;
            cnLBS_MatchStart();
        }
        break;
    case 5:
        /* Step 5: after that wait, start the screen again. */
        w->countdown--;
        if (w->countdown < 0) {
            w->step3 = 0;
        }
        break;
    }
}
#endif

void enter_room_leave_flow(s8 *, s32);

/* Frames between the server taking the room out of the match and leaving it (about a third of a second). */
#define CANCEL_ENTRY_WAIT 10

/* Takes the room back out of the match it was entered for, then leaves the room: asks the server, waits for the answer,
   waits a moment and leaves. Lobby_SubstateDispatch runs it as step 7, each frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void JoinedRoom_CancelMatchEntry(NetFrontWork *w) {
    switch (w->step3) {
    case 0:
        w->step3++;
        start_request_timeout();
        w->awaitedRequest = BY_GAME(0x17, 0x18);
        Lobby_AskMatchEntry(0, RoomPropertyOff_OnResult);
        break;
    case 1:
        /* The answer moves it on (RoomPropertyOff_OnResult). */
        wait_request_or_leave();
        break;
    case 2:
        w->step3++;
        ((NetListedView *)w)->choice = 0;
        w->countdown = CANCEL_ENTRY_WAIT;
        break;
    case 3:
        w->countdown--;
        if (w->countdown < 0) {
            enter_room_leave_flow((s8 *)w, 0);
        }
        break;
    }
}

/* Shows the server's message for 77 frames (about 2.5 seconds; the count runs from 76 to below 0), then asks to leave
   the room and waits for the answer. Lobby_SubstateDispatch runs it as step 8.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Room_ShowMessageThenLeave(s8 *w) {
    switch (w[0x10]) {
    case 0:
        /* Step 0: show the message. */
        w[0x10]++;
        *(s16 *)(w + 0x16) = 0x4C;
        create_modal_for_tagged_text(MODAL_SERVER_MESSAGE, w + BY_GAME(NFU(0x5C8), NF2(0x5E4)));
        break;
    case 1:
        /* Step 1: wait 76 frames. */
        (*(s16 *)(w + 0x16))--;
        if (*(s16 *)(w + 0x16) < 0) {
            w[0x10]++;
        }
        break;
    case 2:
        /* Step 2: ask to leave. */
        w[0x10]++;
        start_request_timeout();
        w[0x42B] = BY_GAME(0x18, 0x19);
        NET_ROOMS_STEP(w);
        Room_RequestLeave(Room_TakeLeaveAnswer);
        break;
    case 3:
        /* Step 3: wait for the answer. */
        wait_request_or_leave();
        break;
    }
}

/* Starts leaving the room (step2 8): with again 0 at its sub-step 2, with again 1 from the start (and the work's
   request
   mark set to 1). It clears the background, the busy mark and the on-screen keyboard; it notes message box 0x4C (all
   boxes) for closing, and sets a mark of the room to 2 (what it marks is not named yet). File 2 also clears the
   member list. JoinedRoom_CancelMatchEntry and other leave paths call it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void enter_room_leave_flow(s8 *w, s32 again) {
    if (again == 0) {
        w[1] = 0;
        w[0xE] = 0;
        w[0xF] = 8;
        w[0x10] = 2;
        w[0x11] = 0;
    } else {
        w[1] = 0;
        w[0xE] = 0;
        w[0xF] = 8;
        w[0x10] = 0;
        w[0x11] = 0;
        w[0x443] = 1;
    }
    NetFront_ResetBackground((u8 *)w);
#ifdef VERSION_F2
    Lb_mix_init_member();
#endif
    clear_task_busy_flag((u8 *)w);
    w[0x43D] = 0x4C;
    w[0x43E] = 0;
    SoftKeyboard_exit();
    w[BY_GAME(0x459, 0x45D)] = 2;
}

/* Opens front end screen 14 (12 in File 2), the hand-over screen before a match, from the start: clears its steps and
   the member list, resets the background, and sets four values of the work (unk454 and unk452 to 0, unk450 to 1, and
   one more mark cleared). Called when every member is ready and the match is about to start.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void init_handoff_frontend_14(void) {
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFront[0] = BY_GAME(0xE, 0xC);
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    Lb_mix_init_member();
    NetFront_ResetBackground((u8 *)gNetFront);
    D_0062E684[0] = 0;
    D_0062E680[0] = 1;
    D_0062E682[0] = 0;
    D_0062E66A[0] = 0;
}

void Annex_RequestEntry(void (*)());

/* Asks the server to enter the annex (Annex_RequestEntry; the server's area for a match about to start) and takes the
   timing value its answer brings; clears the four members' records (8,320 bytes) and waits for the answer. The
   hand-over screen runs it as its step 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Room_RequestTiming(s8 *w) {
    switch (w[0xF]) {
    case 0:
        start_request_timeout();
        w[0x42B] = BY_GAME(0x20, 0x21);
        Annex_RequestEntry(handle_timing_value_answer);
        w[0xF]++;
        memset((u8 *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048)), 0, sizeof(u8[0x2080]));
        break;
    case 1:
        wait_request_or_leave();
        break;
    }
}

/* The four members' records, in the work memory (gScreenWorkMem). */
#define NET_PLAYER_RECS ((NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048)))

void RoomDetail_Build();

/* Finds us among the room's four members and fills our own record with our name and our match data (the 2,048 bytes
   of the player's own game record that func_00822DC0 copies out). The record is marked as all here (state 4), with
   its two other marks set (4 and 1). Then it shows the room's page with us chosen, fades the screen in and goes on to
   the next step. The hand-over screen runs it as its step 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Room_FillOwnRecord(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetPlayerRec *p;
    s32 i;

    D_0023C1C8 = 0;
    l->cur = 0;
    /* Which member is us. */
    for (i = 0; i < 4; i++) {
        if (strcmp(US_F1(l->rec[i].unk288, l->rec[i].name), l->own) == 0) {
            l->cur = i;
            l->unk496 = i;
            w->unk15 = i;
            break;
        }
    }
    l->unk448 = l->cur;
    /* Our record: name, match data, ready (state 4); copied for the page. */
    p = NET_PLAYER_RECS;
    p += l->cur;
    memset(p, 0, sizeof(NetPlayerRec));
/* these discs keep the id after the handle */
#if defined(VERSION_F1_US) || (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))
    strcpy(p->name + 0x10, l->rec[l->cur].name);
    strcpy(p->name, l->rec[l->cur].unk288);
#else
    strcpy(p->name, l->rec[l->cur].name);
#endif
    func_00822DC0(p->unk20);
    p->state = 4;
    p->unk1 = 4;
    p->unk3 = 1;
    w->step++;
    memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDA608, 0xDA648), F2_WEST(0xC50C8, 0xCB198))), p,
           sizeof(NetPlayerRec));
    memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDD6C0, 0xDD740), F2_WEST(0xC9180, 0xCF280))),
           l->rec[l->cur].info, US_F1(0xD4, 0xD0));
    memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
    fade_screen_in(0, 1);
    RoomDetail_Build(w);
}

/* The chunk of our match data sent to another member: three numbers (1, whether more pieces follow, the size, 64),
   then the bytes. */

/* Sends our match data (2,048 bytes: the player's own game record) to the other members, 64 bytes at a time (each
   piece a "chunk"), one sub-step a frame (unk12). Each chunk starts with three numbers: 1, whether more follow (1 or
   0), and its size (64). The chunk is built in the work memory (95,808 bytes in, File 1; 8,448, File 2). The
   hand-over screen runs it every frame while its countdown is not 0 (dispatch_handoff_frontend).

   Steps (unk12): 0 wait until a member is ready to take it (state 1); 1-2 pick the first other member who is waiting
   (1) or part way (2); 3 send them the next chunk; 4 and 10 wait for the server; 5 and 11 go back to step 2 (11 marks
   that member done).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Room_SendMatchData(struct NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetPlayerRec *p;
    NetPlayerRec *to;
    s32 i;
    u8 *src;
    s32 *q;

    switch (w->unk12) {
    case 0:
        /* Step 0: wait until some member is ready (state 1) and named. */
        p = NET_PLAYER_RECS;
        for (i = 0; i < 4; i++, p++) {
            if (p->state == 1 && p->name[0] != 0) {
                w->unk12++;
                break;
            }
        }
        break;
    case 1:
        /* Step 1 runs on into step 2. */
        w->unk12++;
    case 2:
        /* Step 2: pick the first other member waiting for data; none: start again. */
        p = NET_PLAYER_RECS;
        l->unk497 = -1;
        for (i = 0; i < 4; i++, p++) {
            if (strcmp(p->name, l->own) != 0 && p->name[0] != 0) {
                if (p->state == 1) {
                    l->unk497 = i;
                    w->unk12++;
                    p->state = 2;
                    p->sent = 0;
                    p->unk1C = 0x40;
                    break;
                }
                if (p->state == 2) {
                    l->unk497 = i;
                    w->unk12++;
                    p->state = 2;
                    p->unk1C = 0x40;
                    break;
                }
            }
        }
        if (l->unk497 < 0) {
            w->unk12 = 0;
        }
        break;
    case 3:
        /* Step 3: send them our next 64 bytes; the last chunk goes on to step 10. */
        to = NET_PLAYER_RECS;
        for (i = 0; i < 4; i++, to++) {
            if (strcmp(to->name, l->own) == 0) {
                break;
            }
        }
        p = NET_PLAYER_RECS;
        p += l->unk497;
        if (p->state != 2) {
            w->unk12 = 2;
            break;
        }
        start_request_timeout();
        src = to->unk20;
        q = (s32 *)(gScreenWorkMem[0] + BY_GAME(0x17640, 0x2100));
        *q++ = 1;
        src += p->sent;
        p->sent += 0x40;
        if (p->sent >= 0x800) {
            *q++ = 0;
            w->unk12 = 0xA;
        } else {
            *q++ = 1;
            w->unk12 = 4;
        }
        *q = 0x40;
        memcpy(q + 1, src, 0x40);
        /* the same request under each game's own names */
#ifdef VERSION_F2
        LobbyReq_ChatData(p->name + NET_KEY_OFS, (s32 *)(gScreenWorkMem[0] + BY_GAME(0x17640, 0x2100)), 0x4C,
                advance_lobby_sub_step);
#else
        cnLBS_Send_ChatBinaryTU(p->name, (s32 *)(gScreenWorkMem[0] + BY_GAME(0x17640, 0x2100)), 0x4C,
                advance_screen_sub_step);
#endif
        break;
    case 4:
        /* Steps 4 and 10: wait for the server. */
    case 0xA:
        wait_request_or_leave();
        break;
    case 5:
        w->unk12 = 2;
        break;
    case 0xB:
        /* Step 11: that member has it all (state 4). */
        w->unk12 = 2;
        p = NET_PLAYER_RECS;
        p += l->unk497;
        p->state = 4;
        break;
    }
}

/* The server's answer about the room's time left: on success it reads the time left for the floor; on failure it sets
   it to 0. Nothing happens once the player is on the "connection ended" screen (front end screen 6). The room's
   screens give it as the answer's handler whenever they ask for the time left.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_005B3DB0(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6) {
        s32 id = gLobbyFloor[0];

        if (res.val == 0) {
            Room_GetRestTime(id, (u16 *)gRoomRestTime);
        } else {
            gRoomRestTime[0] = 0;
        }
    }
}

typedef struct CNET_RES { s8 val; s8 id; u8 _pad02[6]; } CNET_RES;
void Cnet_GetAnnexPlayerCount(void *);

/* The server's answer about how many players are in the annex (the server's area for a match about to start): on
   success it keeps the count; on failure it sets it to 0. Nothing happens once the player is on the "connection
   ended" screen (front end screen 6). Annex_RequestLists gives it as the answer's handler.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void AnnexCount_OnResult(CNET_RES_ARG(res)) {
    CNET_RES_TAKE(res)
    if (gNetFront[0] != 6) {
        if (res.val == 0) {
            Cnet_GetAnnexPlayerCount(gAnnexPlayerCount);
        } else {
            gAnnexPlayerCount[0] = 0;
        }
    }
}

#ifdef VERSION_F2
/* The server's answer to leaving the hand-over screen (request 34): opens the plaza list (on the floor kept at the
   match's end) and clears the member list. It acts only while that request is awaited and the player is not on the
   "connection ended" screen (front end screen 6).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void complete_handoff_exit(CNET_RES_IN(res)) {
    if (gNetFront[0] != 6 && (u8)gNetFrontAwaitedRequest[0] == 0x22) {
        gNetFrontAwaitedRequest[0] = 0;
        PlazaList_Open(gNetFront, D_0086BDEC[0]);
        Lb_mix_init_member();
    }
}
#else
/* The server's answer to leaving the hand-over screen (request 33): closes the screen and the on-screen keyboard. It
   acts only while that request is awaited and the player is not on the "connection ended" screen (front end screen
   6).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void complete_handoff_exit(CNET_RES res) {
    if (gNetFront[0] != 6 && (u8)gNetFrontAwaitedRequest[0] == 0x21) {
        gNetFrontAwaitedRequest[0] = 0;
        reset_screen_object_and_close_keyboard(gNetFront);
    }
}
#endif

void ScrollBar_Place();

#ifdef VERSION_F2
/* Builds the pictures of the joined room's page (the room's detail page after choosing a room): its text, its menu and
   cursor, its two side panels (a picture and the scroll bar), the room's icon and the chat lines. The hand-over
   screen (Room_FillOwnRecord) and the room's page call it as the page opens. Pictures are numbered (138 is the
   page's frame here).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomDetail_Build(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetWidget *o;

    w->unk43D = -1;
    l->choice = l->unk8D8;
    clear_overlay_callback_pool();
    /* The page's text (RoomDetail_DrawText). */
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x8A;
    o->unk30 = 1;
    o->channel = 0;
    o->task = (void *)RoomDetail_DrawText;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x8A;
    /* The menu's caption and its three choices. */
    Caption_Spawn(0xC, 3, &l->choice);
    l->choice = 0;
    spawn_menu_widgets_from_table(0x1B, 0, (u8 *)&l->choice, 3);
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    /* The side panel's picture, then the scroll bar. */
    o->pic = 0x37;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o->task = (void *)Widget_PickPicture;
    o->index = 1;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o->task = (void *)ScrollBar_Place;
    o->index = 1;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->unk30 = 0;
    o->channel = 0;
    /* The room's icon, then the chat lines. */
    o->task = (void *)RoomIcon_SetLabel;
    ChatLog_SpawnLineObjs(1);
    enable_special_black_overlay_pass();
}
#else
/* Builds the pictures of the joined room's page (the room's detail page after choosing a room): its text, the room's
   preview picture, its menu and cursor, its two side panels (a picture and the scroll bar) and the chat lines. The
   hand-over screen (Room_FillOwnRecord) and the room's page call it as the page opens.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void RoomDetail_Build(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetWidget *o;

    w->unk43D = -1;
    l->choice = l->unk8D8;
    clear_overlay_callback_pool();
    /* The page's text (RoomDetail_DrawText), then the preview picture. */
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x81;
    o->unk30 = 1;
    o->channel = 0;
    o->task = (void *)RoomDetail_DrawText;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->unk30 = 1;
    o->channel = 0;
    o->task = (void *)select_preview_icon;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x81;
    /* The menu's caption and its three choices. */
    Caption_Spawn(0xC, 3, &l->choice);
    l->choice = 0;
    spawn_menu_widgets_from_table(0x1B, 0, (u8 *)&l->choice, 3);
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    /* The side panel's picture, then the scroll bar, then the chat lines. */
    o->pic = 0x35;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o->task = (void *)Widget_PickPicture;
    o->index = 1;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o->task = (void *)ScrollBar_Place;
    o->index = 1;
    alloc_chat_row_marker_cbs(1);
    enable_special_black_overlay_pass();
}
#endif

/* Picks a side panel's picture, from four: lit or dark (whether the chat line has the focus), and which of the two
   panels it is (the widget's number, 0 or 1): pictures 53 to 56 in File 1, 55 to 58 in File 2. The room page's panel
   widgets run it every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Widget_PickPicture(u8 *o) {
    if (gChatFocus[0] != 0) {
        if (((s8 *)o)[3] == 0) {
            *(s16 *)(o + 0x22) = BY_GAME(0x36, 0x38);
        } else {
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
            o[1] = 0;                   /* the US and PAL discs also set the widget's second byte */
#endif
            *(s16 *)(o + 0x22) = BY_GAME(0x38, 0x3A);
        }
    } else {
        if (((s8 *)o)[3] == 0) {
            *(s16 *)(o + 0x22) = BY_GAME(0x35, 0x37);
        } else {
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
            o[1] = 1;
#endif
            *(s16 *)(o + 0x22) = BY_GAME(0x37, 0x39);
        }
    }
}

/* Copies a name into a 36-character line, padded with spaces, so the figures after it line up. Answers the line.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s8 *pad_name_to_36(s8 *name) {
    s32 len;
    s32 i;

    memset(D_006A72B0, 0, 0x40);
    memset(D_006A72B0, 0x20, F2_REG(F1_US(0x24, 0x18), 0x19, 0x11));
    len = SHOWN_LENGTH((char *)name);
    for (i = 0; i < len; i++) {
        D_006A72B0[i] = name[i];
    }
    return D_006A72B0;
}

/* A line of the scrolling name list, in the match work (0x80 bytes). */
typedef struct {
    s16 color;
    char name[0x7E];
} NetNameRow;

#pragma push
#pragma optimization_level 4 /* match: at level 3 the counters and the list pointer take other saved registers */
/* Writes one page of the shown member's play record into the record list (the lines draw_scrolling_name_list shows),
   as lines of text; each section has a heading in colour 21, then its figures in the plain colour. The page (the
   work's unk97B) is turned by the page buttons; the member screen (RoomMembers_RunScreen) calls it when the page or
   the member changes. A scenario's line is named only when our own record has played it (else it shows the unknown
   name). When the shown member is us, our own figures are used.
   The figures' names below are the record's member names; what most of them count is not named yet, and the heading
   lines' words sit in the game's text tables.

   Pages:
     0  the play time (hours, minutes and seconds, at most 9999:59:59, 1,079,999,970 frames at 30 a second); a count
        (unk4, at most 9,999,999); nine figures in three rows (unkB8); a figure with three decimals (unk8, in
        hundredths); one figure (unkC2); five figures, each with its label (unkC); one more figure (unkC3)
     1  counts, each up to 9999
     2  a heading, then each scenario's two counts (unk3C and unk1C, up to 9999)
     3  three lists by scenario (by the low and high halves of unk9C), the last with a time (at most 99:59:59)
   Name: worked out from what it does.

   How the games differ: File 2 starts the scenarios at 1 (File 1 at 0) and ends at its own scenario count; on page 3
   File 2 caps each scenario's own time (unk5C) and shows the time only for a scenario with a count, where File 1 caps
   by the record's whole play time.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void PlayRecord_FillPage(NetFrontWork *w) {
    char buf[96];
    NetMiniData *st;
    NetMiniData *own;
    NetNameRow *row;
    NetNameRow *next;
    s32 i;
    s32 j;
    s32 n;
    s32 m;
    s32 k;
    char *name;

    /* The shown member's record, ours, and the first line. */
    st = (NetMiniData *)(gScreenWorkMem[0] + NET_MEM_SHOWN_INFO);
    own = (NetMiniData *)((u8 *)w + NET_FRONT_MINI_DATA);
    w->unk97A = 0;
    row = (NetNameRow *)(gScreenWorkMem[0] + BY_GAME(0xDC688, 0xC7148));
    switch ((s8)w->unk97B) {
    case 0:
        /* Page 0: each heading (colour 21), then its figures. The play time first, as hours, minutes and seconds,
           capped at 9999:59:59. */
        sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE270, D_005DCE10)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)row, 0x15, row->name);
        if (st->time >= 0x405F7DE2) {
            m = 0x3B;
            n = 0x270F;
            k = m;
        } else {
            k = st->time / 30;
            m = k / 60;
            n = m / 60;
            m = m % 60;
            k = k % 60;
        }
        sprintf(next->name, BY_GAME(D_005FA640, f2_D_005F90B0), n, m, k);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        sprintf(next->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE274, D_005DCE14)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0x15, next->name);
        n = st->unk4;
        if (n > 9999999) {
            n = 9999999;
        }
        sprintf(next->name, BY_GAME(D_005FA658, f2_D_005F90C8), n);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        sprintf(next->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE278, D_005DCE18)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0x15, next->name);
        for (i = 0; i < 3; i++) {
            memset(next->name, 0, 0x80);
            for (j = 0; j < 3; j++) {
                sprintf(buf, BY_GAME(D_005FA668, f2_D_005F90D8), BY_GAME(D_005DE330, f2_D_005DCEF0)[j + i * 3],
                        st->unkB8[i][j]);
                strcat(next->name, buf);
            }
            next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        }
        sprintf(next->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE27C, D_005DCE1C)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0x15, next->name);
        m = st->unk8 / 100;
        n = m / 1000;
        m = m % 1000;
        if (n > 9999999) {
            n = 9999999;
        }
        sprintf(next->name, BY_GAME(D_005FA678, f2_D_005F90E8), n, m);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        sprintf(next->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE308, D_005DCEA8)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0x15, next->name);
        memset(next->name, 0, 0x80);
        sprintf(next->name, BY_GAME(D_005FA688, f2_D_005F90F8), st->unkC2);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        sprintf(next->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE320, D_005DCEC0)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0x15, next->name);
        for (i = 0; i < 5; i++) {
            memset(next->name, 0, 0x80);
            sprintf(next->name, BY_GAME(D_005FA690, f2_D_005F9100), BY_GAME(D_005DE1C0, f2_D_005DCD60)[i + 0x53][0],
                    st->unkC[i]);
            next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        }
        sprintf(next->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE324, D_005DCEC4)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0x15, next->name);
        memset(next->name, 0, 0x80);
        sprintf(next->name, BY_GAME(D_005FA688, f2_D_005F90F8), st->unkC3);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        break;
    case 2:
        /* Page 2: a heading, then each scenario's two counts (up to 9999). */
        if (read_profile_signed_mode_byte() != 0) {
            name = (char *)BY_GAME(resolve_profile_label_record, unused_return_zero)((s8)D_00306645[0]);
            sprintf(row->name, BY_GAME(D_005FA6A0, f2_D_005F9110), BY_GAME(D_005DE300, D_005DCEA0)[0][0], name,
                    BY_GAME(D_005DE304, D_005DCEA4)[0][0]);
            row = (NetNameRow *)emit_display_list_line((u8 *)row, 0x15, row->name);
        }
        sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE2B8, D_005DCE58)[0][0]);
        row = (NetNameRow *)emit_display_list_line((u8 *)row, 0x15, row->name);
        for (i = BY_GAME(0, 1); i < BY_GAME(((u8 *)&gSystemSave)[D_00306645[0] + 0x20], D_00311D54[0]); i++) {
            s32 first;

            if (strcmp(((NetListedView *)w)->picked.name, ((NetListedView *)w)->own) != 0) {
                first = st->unk3C[i];
                if (first > 9999) {
                    first = 9999;
                }
                k = st->unk1C[i];
                if (k > 9999) {
                    k = 9999;
                }
                if (own->unk1C[i] == 0) {
                    sprintf(row->name, BY_GAME(D_005FA6A8, f2_D_005F9118),
                            pad_name_to_36((s8 *)BY_GAME(D_005DE2CC, D_005DCE6C)[0][0]), first, k);
                } else {
                    name = resolve_profile_record_name((s8)i);
                    if (name == NULL) {
                        name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                    }
                    sprintf(row->name, BY_GAME(D_005FA6A8, f2_D_005F9118), pad_name_to_36((s8 *)name), first, k);
                }
            } else {
                first = own->unk3C[i];
                if (first > 9999) {
                    first = 9999;
                }
                k = own->unk1C[i];
                if (k > 9999) {
                    k = 9999;
                }
                if (!own->unk1C[i]) {
                    sprintf(row->name, BY_GAME(D_005FA6A8, f2_D_005F9118),
                            pad_name_to_36((s8 *)BY_GAME(D_005DE2CC, D_005DCE6C)[0][0]), first, k);
                } else {
                    name = resolve_profile_record_name((s8)i);
                    if (name == NULL) {
                        name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                    }
                    sprintf(row->name, BY_GAME(D_005FA6A8, f2_D_005F9118), pad_name_to_36((s8 *)name), first, k);
                }
            }
            row = (NetNameRow *)emit_display_list_line((u8 *)row, 0, row->name);
        }
        break;
    case 1:
        /* Page 1: counts, each up to 9999. */
        sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE284, D_005DCE24)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)row, 0x15, row->name);
        n = st->unkB6;
        if (n > 9999) {
            n = 9999;
        }
        sprintf(next->name, BY_GAME(D_005FA6B8, f2_D_005F9128), n);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        sprintf(next->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE288, D_005DCE28)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0x15, next->name);
        for (i = 0; i < 4; i++) {
            sprintf(next->name, BY_GAME(D_005FA6C0, f2_D_005F9130), BY_GAME(D_005DE1C0, f2_D_005DCD60)[i + 0x39][0],
                    st->unkC4[i]);
            next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        }
        sprintf(next->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE28C, D_005DCE2C)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0x15, next->name);
        n = st->unkAC;
        if (n > 9999) {
            n = 9999;
        }
        sprintf(next->name, BY_GAME(D_005FA6B8, f2_D_005F9128), n);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        sprintf(next->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE290, D_005DCE30)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0x15, next->name);
        n = st->unkAE;
        if (n > 9999) {
            n = 9999;
        }
        sprintf(next->name, BY_GAME(D_005FA6B8, f2_D_005F9128), n);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        sprintf(next->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE294, D_005DCE34)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0x15, next->name);
        n = st->unkB0;
        if (n > 9999) {
            n = 9999;
        }
        sprintf(next->name, BY_GAME(D_005FA6D0, f2_D_005F9140), BY_GAME(D_005DE298, D_005DCE38)[0][0], n);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        n = st->unkB2;
        if (n > 9999) {
            n = 9999;
        }
        sprintf(next->name, BY_GAME(D_005FA6D0, f2_D_005F9140), BY_GAME(D_005DE29C, D_005DCE3C)[0][0], n);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        sprintf(next->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE2A0, D_005DCE40)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0x15, next->name);
        n = st->unkB4;
        if (n > 9999) {
            n = 9999;
        }
        sprintf(next->name, BY_GAME(D_005FA6B8, f2_D_005F9128), n);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        break;
    case 3:
        /* Page 3: three lists by scenario; the last shows a time, capped at 99:59:59. */
        if (read_profile_signed_mode_byte() != 0) {
            name = (char *)BY_GAME(resolve_profile_label_record, unused_return_zero)((s8)D_00306645[0]);
            sprintf(row->name, BY_GAME(D_005FA6A0, f2_D_005F9110), BY_GAME(D_005DE300, D_005DCEA0)[0][0], name,
                    BY_GAME(D_005DE304, D_005DCEA4)[0][0]);
            row = (NetNameRow *)emit_display_list_line((u8 *)row, 0x15, row->name);
        }
        sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE2C0, D_005DCE60)[0][0]);
        row = (NetNameRow *)emit_display_list_line((u8 *)row, 0x15, row->name);
        for (i = BY_GAME(0, 1); i < BY_GAME(((u8 *)&gSystemSave)[D_00306645[0] + 0x20], D_00311D54[0]); i++) {
            if (strcmp(((NetListedView *)w)->picked.name, ((NetListedView *)w)->own) != 0) {
                if (own->unk1C[i] == 0) {
                    sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE2CC, D_005DCE6C)[0][0]);
                } else {
                    if (!(st->unk9C[i] & 0xF)) {
                        name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                    } else {
                        name = resolve_profile_record_name((s8)i);
                        if (name == NULL) {
                            name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                        }
                    }
                    sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), name);
                }
            } else if (own->unk1C[i] == 0) {
                sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE2CC, D_005DCE6C)[0][0]);
            } else {
                if (!(own->unk9C[i] & 0xF)) {
                    name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                } else {
                    name = resolve_profile_record_name((s8)i);
                    if (name == NULL) {
                        name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                    }
                }
                sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), name);
            }
            row = (NetNameRow *)emit_display_list_line((u8 *)row, 0, row->name);
        }
        sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE2C4, D_005DCE64)[0][0]);
        row = (NetNameRow *)emit_display_list_line((u8 *)row, 0x15, row->name);
        for (i = BY_GAME(0, 1); i < BY_GAME(((u8 *)&gSystemSave)[D_00306645[0] + 0x20], D_00311D54[0]); i++) {
            if (strcmp(((NetListedView *)w)->picked.name, ((NetListedView *)w)->own) != 0) {
                if (own->unk1C[i] == 0) {
                    sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE2CC, D_005DCE6C)[0][0]);
                } else {
                    if (!(st->unk9C[i] & 0xF0)) {
                        name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                    } else {
                        name = resolve_profile_record_name((s8)i);
                        if (name == NULL) {
                            name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                        }
                    }
                    sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), name);
                }
            } else if (st->unk1C[i] == 0) {
                sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE2CC, D_005DCE6C)[0][0]);
            } else {
                if (!(own->unk9C[i] & 0xF0)) {
                    name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                } else {
                    name = resolve_profile_record_name((s8)i);
                    if (name == NULL) {
                        name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                    }
                }
                sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), name);
            }
            row = (NetNameRow *)emit_display_list_line((u8 *)row, 0, row->name);
        }
        sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE2C8, D_005DCE68)[0][0]);
        row = (NetNameRow *)emit_display_list_line((u8 *)row, 0x15, row->name);
        for (i = BY_GAME(0, 1); i < BY_GAME(((u8 *)&gSystemSave)[D_00306645[0] + 0x20], D_00311D54[0]); i++) {
            s32 hours;
            s32 mins;
            s32 secs;

            if (strcmp(((NetListedView *)w)->picked.name, ((NetListedView *)w)->own) != 0) {
                if (own->unk1C[i] == 0) {
                    sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080),
                            pad_name_to_36((s8 *)BY_GAME(D_005DE2CC, D_005DCE6C)[0][0]));
                } else {
                    if (BY_GAME(st->time, st->unk5C[i]) >= 0xA4CB62) {
                        mins = 0x3B;
                        hours = 99;
                        secs = mins;
                    } else {
                        secs = st->unk5C[i] / 30;
                        mins = secs / 60;
                        hours = mins / 60;
                        mins = mins % 60;
                        secs = secs % 60;
                    }
                    name = resolve_profile_record_name((s8)i);
                    if (name == NULL) {
                        name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                    }
#ifdef VERSION_F2
                    if (st->unk3C[i] != 0) {
                        sprintf(row->name, f2_D_005F9150, pad_name_to_36((s8 *)name), hours, mins, secs);
                    } else {
                        sprintf(row->name, f2_D_005F9080, pad_name_to_36((s8 *)D_005DCE6C[0][0]));
                    }
#else
                    sprintf(row->name, D_005FA6E0, pad_name_to_36((s8 *)name), hours, mins, secs);
#endif
                }
            } else if (st->unk1C[i] == 0) {
                sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080),
                        pad_name_to_36((s8 *)BY_GAME(D_005DE2CC, D_005DCE6C)[0][0]));
            } else {
                if (BY_GAME(own->time, own->unk5C[i]) >= 0xA4CB62) {
                    mins = 0x3B;
                    hours = 99;
                    secs = mins;
                } else {
                    secs = own->unk5C[i] / 30;
                    mins = secs / 60;
                    hours = mins / 60;
                    mins = mins % 60;
                    secs = secs % 60;
                }
                name = resolve_profile_record_name((s8)i);
                if (name == NULL) {
                    name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                }
#ifdef VERSION_F2
                if (st->unk3C[i] == 0) {
                    sprintf(row->name, f2_D_005F9080, pad_name_to_36((s8 *)D_005DCE6C[0][0]));
                } else {
                    sprintf(row->name, f2_D_005F9150, pad_name_to_36((s8 *)name), hours, mins, secs);
                }
#else
                sprintf(row->name, D_005FA6E0, pad_name_to_36((s8 *)name), hours, mins, secs);
#endif
            }
            row = (NetNameRow *)emit_display_list_line((u8 *)row, 0, row->name);
        }
        break;
    }
}
#pragma pop

/* Adds one line (its colour and text) to the record list, counts it and answers where the next line goes (each line
   takes 128 bytes). PlayRecord_FillPage builds a page with it.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
u8 *emit_display_list_line(u8 *o, s16 kind, char *s) {
    *(s16 *)o = kind;
    if ((char *)(o + 2) != s) {
        strcpy((char *)(o + 2), s);
    }
    gMemberLineCount[0]++;
    return o + 0x80;
}

/* Draws up to nine lines of the record list, from the first one shown (the list's scroll place), each in its colour,
   18 dots high, 20 dots apart from 146 down. MemberList_DrawTexts calls it every frame on the member's details.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_scrolling_name_list(void) {
    s32 count;
    NetNameRow *row;
    s32 i;

    ui_draw_set_size(0x12);
    row = (NetNameRow *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDC688, 0xDC708), F2_REG(0xC7148, 0xCD258, 0xCD5AC)));
    row += D_0062EBAE[0];
    count = gMemberLineCount[0];
    if (count > 9) {
        count = 9;
    }
    for (i = 0; i < count; i++, row++) {
        ui_draw_set_color(row->color);
        draw_lobby_text(0x34, i * 0x14 + 0x92, 0, row->name);
    }
}

/* Opens room page 7 (the joined room's sub-screen 7) from its start. The pop-up menu and the room pages
   (RoomPrompt_Run, to switch pages) call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void set_screen_page_7(u8 *o) {
    o[1] = 7;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

/* Opens room page 6 (the joined room's sub-screen 6) from its start. The pop-up menu and the room pages
   (RoomPrompt_Run, to switch pages) call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void set_screen_page_6(u8 *o) {
    o[1] = 6;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

#ifdef VERSION_F2
/* Goes back from the room pages to where they were opened: on front end screen 12 (File 2's room screen) to its step
   3, with the cursor back on the member; on screen 4 (the joined room) to the room's member screen (step2 6); else to
   the first menu (its step 4 when the lobby list was open, a mark 4,163 bytes into the work). The room pages
   (RoomPrompt_Run) call it when the player backs out.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void restore_frontend_after_member_modes(s8 *w) {
    if (w[0] == 0xC) {
        w[0xE] = 3;
        w[0xF] = 0;
        w[0x10] = 0;
        w[0x11] = 0;
        w[NF2(0x8FF)] = 0;
        w[NF2(0x900)] = w[0x44C];
        w[NF2(0x901)] = 0;
        clear_overlay_callback_pool();
    } else if (w[0] == 4) {
        w[0xE] = 0;
        w[0xF] = 6;
        w[0x10] = 0;
        w[0x11] = 0;
    } else {
        if (w[NF2(0x1043)] != 0) {
            w[0xE] = 4;
        } else {
            w[0xE] = 0;
        }
        w[0xF] = 0;
        w[0x10] = 0;
        w[0x11] = 0;
    }
    w[1] = 0;
}
#else
/* Goes back from the room pages to where they were opened: on front end screen 14 (File 1's hand-over screen) to its
   step 3, with the cursor back on the member; on screen 4 (the joined room) to the room's member screen (step2 6);
   else to the first menu (its step 4 when the lobby list was open). The room pages (RoomPrompt_Run) call it when the
   player backs out.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void restore_frontend_after_member_modes(s8 *w) {
    if (w[0] == 0xE) {
        w[0xE] = 3;
        w[0xF] = 0;
        w[0x10] = 0;
        w[0x11] = 0;
        w[NFU(0x8D6)] = 0;
        w[NFU(0x8D7)] = w[0x448];
        w[NFU(0x8D8)] = 0;
    } else if (w[0] == 4) {
        w[0xE] = 0;
        w[0xF] = 6;
        w[0x10] = 0;
        w[0x11] = 0;
    } else {
        if (((NetFrontWork *)w)->lobbyListOpen != 0) {
            w[0xE] = 4;
        } else {
            w[0xE] = 0;
        }
        w[0xF] = 0;
        w[0x10] = 0;
        w[0x11] = 0;
    }
    w[1] = 0;
}
#endif

/* Takes a free picture slot (a widget), shows it with picture id and answers it, or nothing (0) when none is free.
   JoinedRoom_BuildWidgets builds a room page's pictures with it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
u8 *Widget_SpawnPicture(s32 id) {
    u8 *n = allocate_first_free_overlay_callback();

    if (n == NULL) {
        return NULL;
    }
    n[0] = 1;
    n[1] = 1;
    *(s16 *)(n + 0x22) = id;
    *(s32 *)(n + 0x30) = 1;
    n[2] = 0;
    return n;
}

u8 *Widget_SpawnPicture(s32 id);
void func_005BAF50();
void func_005BB050();
void func_005BB280();
void JoinedRoom_DrawText();

/* Builds the pictures of a room page. Page kind 0: a line (func_005BB050) and a scenario picture (func_005BB280) for
   each of the room's players (up to four; the first always shows). Other kinds: two heading lines, a line for each
   room in the plaza and a last line. Both kinds get the page's frame and two tabs (from a table, two pictures a
   kind), whose caption lines func_005BAF50 draws, the second tab with a glow. The room pages (RoomPrompt_Run) call it
   as a page opens. Picture numbers come from the pages' tables.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void JoinedRoom_BuildWidgets(u8 *w, s32 kind) {
    NetWidget *o;
    s32 i;

    /* The frame and the two tabs (the second lit). */
    clear_overlay_callback_pool();
    if (Widget_SpawnPicture(D_0023B800[kind * 2]) == NULL) {
        return;
    }
    o = (NetWidget *)Widget_SpawnPicture(BY_GAME(0x6D, 0x71));
    if (o == NULL) {
        return;
    }
    o->channel = kind;
    o->task = (void *)func_005BAF50;
    o = (NetWidget *)Widget_SpawnPicture(BY_GAME(0x6E, 0x72));
    if (o == NULL) {
        return;
    }
    o->channel = kind;
    o->index = 1;
    o->task = (void *)func_005BAF50;
    /* Page 0: each player's line and picture, then the room's header. */
    if (kind == 0) {
        for (i = 0; i < 4; i++) {
            if (i == 0 || ((NetListedView *)w)->rec[i].name[0] != 0) {
                o = (NetWidget *)Widget_SpawnPicture(BY_GAME(0x49, 0x4D));
                if (o == NULL) {
                    return;
                }
                o->channel = i;
                o->task = (void *)func_005BB050;
                o->x = 0x28;
                o->y = D_005E9C60[i];
                o = (NetWidget *)Widget_SpawnPicture(BY_GAME(0xB9, 0xCE));
                if (o == NULL) {
                    return;
                }
                o->channel = i;
                o->task = (void *)func_005BB280;
            }
        }
        spawn_room_header_widget(0x22);
    } else {
        /* Other pages: two headings, a line per room, a last line, then the header. */
        for (i = 0; i < 2; i++) {
            o = (NetWidget *)Widget_SpawnPicture(BY_GAME(0x49, 0x4D));
            if (o == NULL) {
                return;
            }
            o->channel = i;
            o->index = 0;
            o->task = (void *)JoinedRoom_DrawText;
            o->x = 0x28;
            o->y = D_005E9C60[i];
        }
        for (i = 0; i < gNetAreaCount[0]; i++) {
            o = (NetWidget *)Widget_SpawnPicture(BY_GAME(0x49, 0x4D));
            if (o == NULL) {
                return;
            }
            o->channel = i;
            o->index = 1;
            o->task = (void *)JoinedRoom_DrawText;
            o->x = 0x28;
            o->y = D_005E9C60[i + 2];
        }
        o = (NetWidget *)Widget_SpawnPicture(BY_GAME(0x49, 0x4D));
        if (o == NULL) {
            return;
        }
        o->channel = i;
        o->index = 9;
        o->task = (void *)JoinedRoom_DrawText;
        o->x = 0x28;
        o->y = D_005E9C60[9];
        spawn_room_header_widget(0x21);
    }
    enable_special_black_overlay_pass();
}

/* the listed room's match settings (a NetRoomRec's info) */
typedef struct {
    u8 unk0[0xC8];
    s16 scenario;                   /* 0xC8 */
    s16 unkCA;                      /* 0xCA: 1 a random one */
    s16 level;                      /* 0xCC */
} NetRoomInfo;

/* Draws one line of a room page's player list: the player's handle (the name they chose) and ID, then the scenario they
   picked and its difficulty (or the character, for a random pick). An empty place shows the empty line's text. A room
   page's widget table (JoinedRoom_BuildWidgets) starts one per place; it runs every frame while the page is up.
   @bug: the line under the cursor is given the highlight colour (15) and other lines the plain one (0), but both are
   at once replaced by colour 17 before anything is drawn, so the cursor's line is never highlighted.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_005BB050(NetWidget *w) {
    char buf[128];
    NetRoomInfo *info;
    NetListLine *line;
    char *s;
    s32 k;

    switch (w->step) {
    case 0:
        w->step++;
    case 1:
        /* A player is in this place (the place's record has an ID): handle, ID, then the pick. */
        if (D_00630E54[w->channel * US_F1(0x3B0, 0x3A8)] != 0) {
            /* The cursor's line in the highlight colour, the others plain (both replaced at once, see @bug). */
            if (D_0062EB06[0] == w->index) {
                ui_draw_set_color(0xF);
            } else {
                ui_draw_set_color(0);
            }
            ui_draw_set_color(0x11);
            sprintf(buf, D_005FA838, ((NetListedView *)gNetFront)->rec[w->channel].unk288);
            draw_lobby_text(0x48, w->y + 6, 0, buf);
#ifndef VERSION_F1_US   /* US File 1 shows no id column, and has one line fewer in the table */
            ui_draw_set_color(0x10);
            sprintf(buf, D_005FA838, ((NetListedView *)gNetFront)->rec[w->channel].name);
            draw_lobby_text(0x120, w->y + 6, 0, buf);
#endif
            info = (NetRoomInfo *)((NetListedView *)gNetFront)->rec[w->channel].info;
            ui_draw_set_color(0);
            if (info->unkCA == 0) {
                sprintf(buf, D_005FA840, get_scenario_name(info->scenario), D_005DE358[info->level]);
                draw_lobby_text(F1_US(0x1F8, 0x192), w->y + 6, 0, buf);
            } else {
                if ((k = lookup_id_to_index(info->scenario)) >= 0) {
                    if ((s = get_alternate_character_name(k)) != NULL) {
                        draw_lobby_text(F1_US(0x1F8, 0x192), w->y + 6, 0, s);
                    }
                }
            }
        } else {
            /* An empty place: the empty line's text from the page's text table. */
            line = (NetListLine *)D_005DDFD8[0];
            ui_draw_set_size(line[F1_US(4, 3)].size);
            ui_draw_set_color((s8)line[F1_US(4, 3)].unk2);
            draw_lobby_text(line[F1_US(4, 3)].x, w->y + 6, line[F1_US(4, 3)].align, line[F1_US(4, 3)].text);
        }
        break;
    }
}

/* Draws a room page's text: the headings, the plaza's name and rule, each room with its chosen member, and the chosen
   character's name. The texts are fixed words from the lobby's text tables (the headings and labels), the plaza's
   name and rule as the room screen kept them, and a last label. Only the first heading line's picture draws it; it
   runs every frame while the page is up.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void JoinedRoom_DrawText(NetWidget *w) {
    s32 k;
    s32 n;
    s32 y;
    char buf[128];
    s32 i;
    char *s;
    NetAreaList *r;

    switch (w->step) {
    case 0:
        w->step++;
    case 1:
        if (w->index == 0 && w->channel == 0) {
            ui_draw_set_size(0x10);
            ui_draw_set_color(0x15);
            draw_lobby_text(0x48, 0x3C, 0, D_005DE254[0][0]);
            draw_lobby_text(0x130, 0x3C, 0, D_005DE250[0][0]);
            ui_draw_set_size(0x12);
            ui_draw_set_color(0x14);
            draw_lobby_text(0x48, 0x56, 0, D_005DE1E4[0][0]);
            draw_lobby_text(0x130, 0x56, 0, D_005FFF52);
            ui_draw_set_size(0x12);
            draw_lobby_text(0x48, 0x72, 0, D_005DE1E8[0][0]);
            if ((s8)D_0062EB7E[0] != 0 && (s8)D_005FFF42[0] != 0) {
                draw_lobby_text(0x130, 0x72, 0, D_005FFF42);
            } else {
                draw_lobby_text(0x130, 0x72, 0, D_005DE264[D_005FFF92[0]][0]);
            }
            for (i = 0, n = gNetAreaCount[0], k = 0; k < n; k++, i++) {
                memset(buf, 0, sizeof(buf));
                r = &gNetAreaList[i];
                y = (k + 2) * 0x1C + 0x56;
                draw_lobby_text(0x48, y, 0, r->name);
                draw_lobby_text(0x130, y, 0, r->member[r->cur]);
            }
            ui_draw_set_size(0x12);
            ui_draw_set_color(0x14);
            draw_lobby_text(0x48, 0x152, 0, D_005FA848);
            if ((s = resolve_profile_record_name(*(s8 *)gLobbyDialogGrow)) != NULL) {
                draw_lobby_text(0x130, 0x152, 0, s);
            }
        }
        break;
    }
}

/* Shows the picture of the scenario this member picked (the "random" picture for a random pick) at the place's spot, or
   hides it when the place is empty. Each member's record is 936 bytes of the front end's work; its pick is read from
   it, and the picture is the scenario's number plus 185 (File 1) or 206 (File 2), or 193 / 214 for "random". A room
   page's widget table (JoinedRoom_BuildWidgets) starts one per place; it runs every frame.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_005BB280(s8 *w) {
    u8 *slot;
    u8 *row;

    switch (w[4]) {
    case 0:
        w[4]++;
    case 1:
        if (D_00630E54[(u8)w[2] * US_F1(0x3B0, 0x3A8)] == 0) {
            w[1] = 0;
        } else {
            w[1] = 1;
            slot = (u8 *)gNetFront + (u8)w[2] * US_F1(0x3B0, 0x3A8);
            row = slot + BY_GAME(F1_US(0x2C40, 0x2E58), F2_WEST(0x2E88, 0x30C0));
            if (*(s16 *)(slot + BY_GAME(F1_US(0x2D0A, 0x2F22), F2_WEST(0x2F52, 0x318A))) == 0) {
                *(s16 *)(w + 0x22) = *(s16 *)(row + 0xC8) + BY_GAME(0xB9, 0xCE);
            } else {
                *(s16 *)(w + 0x22) = BY_GAME(0xC1, 0xD6);
            }
        }
        *(s16 *)(w + 0x26) = D_005E9C80[(u8)w[2]][0];
        *(s16 *)(w + 0x28) = D_005E9C80[(u8)w[2]][1];
        break;
    }
}

/* Sizes and places a list's scroll bar at 576 across and 238 down, 16 dots wide (picture 102 in File 1, 106 in File 2,
   drawn at its own size, mark 0x200): it gets shorter as the list grows past five entries, and moves down as the
   list scrolls (by the number of the first line shown). The room's detail page (RoomDetail_Build) starts it; it runs
   every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void ScrollBar_Place(u8 *w) {
    s32 count;
    s32 over;
    f32 length;
    f32 step;

    *(s16 *)(w + 0x26) = 0x240;
    *(s16 *)(w + 0x28) = 0xEE;
    *(s16 *)(w + 0x22) = BY_GAME(0x66, 0x6A);
    *(u16 *)(w + 0x24) |= 0x200;
    *(s16 *)(w + 0x3C) = 0x10;
    count = D_0023C1C4;
    length = 84.0f * (count < 6 ? 1.0f : 5.0f / count);
    over = count - 5;
    if (over <= 0) {
        step = 0.0f;
    } else {
        step = (84.0f - length) / over;
    }
    *(s16 *)(w + 0x28) = (s16)(step * D_0023C1C8) + 0xEE;
    *(s16 *)(w + 0x3E) = length;
    if (*(s16 *)(w + 0x3E) < 2) {
        *(s16 *)(w + 0x3E) = 2;
    }
}

/* Takes a received piece ("chunk") of another member's match data and adds it to that member's record (found by name).
   The pieces arrive as binary chat messages (ChatBinary_OnReceive runs it for each), the way members send each other
   their match data before a game. The record's state says whether more is to come (2) or it is all here (4, with its
   "ready" mark set). Each member's record is 2,080 bytes: its state, name, the bytes received so far, the total, then
   the data; the piece's own header gives whether more follow and its length.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Chat_AppendChunk(u8 *msg) {
    u8 *row = (u8 *)(gScreenWorkMem[0] + BY_GAME(0xD8588, F2_WEST(0xC3048, 0xC90D8)));
    s32 i = 0;
    s32 found = -1;
    u8 *body;
    s32 length;
    u8 *to;

    for (; i < 4; i++, row += 0x820 + US_F1(0x10, 0)) {
        if (strcmp((char *)row + 4 + US_F1(0x10, 0), (char *)msg) == 0) {
            found = i;
            break;
        }
    }
    if (found >= 0) {
        body = msg + US_F1(0x10, 8);
        if (*(s32 *)(msg + US_F1(0x14, 0xC)) != 0) {
            row[1] = 2;
        } else {
            row[1] = 4;
            row[3] = 1;
        }
        length = *(s32 *)(body + 8);
        *(s32 *)(row + 0x1C + US_F1(0x10, 0)) += length;
        to = row + 0x20 + US_F1(0x10, 0);
        to += *(s32 *)(row + 0x18 + US_F1(0x10, 0));
        *(s32 *)(row + 0x18 + US_F1(0x10, 0)) += length;
        memcpy(to, body + 0xC, length);
    }
}

/* Draws the room's time left (minutes and seconds, up to 99:59) with its label. In the last ten seconds it shows
   another text instead.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_room_time_or_short_time_warning(s8 *w) {
    char text[64];
    s32 time;
    s32 minutes;

    switch (w[4]) {
    case 0:
        w[1] = 0;
        w[4]++;
    case 1:
        time = gRoomRestTime[0];
        minutes = time / 60;
        if (minutes > 99) {
            minutes = 99;
        }
        sprintf(text, D_005FA5D0, minutes, time % 60);
        ui_draw_set_color(0);
        ui_draw_set_size(0x10);
        if (gRoomRestTime[0] > 10) {
            draw_lobby_text(0x1E8, 0x20, 1, text);
            draw_lobby_text(0x1B8, 0x20, 1, *D_005DE2D4[0]);
        } else if (gRoomRestTime[0] <= 10 && gRoomRestTime[0] != 0) {
            draw_lobby_text(US_F1(0x1A0, 0x1B8), 0x20, 1, *D_005DE2D0[0]);
        }
        break;
    }
}

/* Draws the member screen's text, once a frame: the plaza's player count and name (File 1 also how many members are
   marked: each member's record, 157 bytes apart in the work, has a mark), or on screen 14 (File 2: page kind 1) the
   annex's player count. Then on the summary (channel 0) the chat window; on the details the member's names, the
   scenario or character they picked, the record page's title (from a table by the record page shown) and the record
   list. The room's pages start it as their text widget; it runs every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void MemberList_DrawTexts(NetWidget *o) {
    char buf[128];
    NetListLine *line;
    NetMiniData *info;
    s32 plaza;
    s32 length;
    s32 i;
    s32 marked;
    char *name;

    switch (o->step) {
    case 0:
        o->step++;
        /* fallthrough */
    case 1:
        /* The top lines. */
        line = BY_GAME(D_005DDFCC, D_005DC70C)[0];
        if (BY_GAME(gNetFront[0] != 0xE, o->index == 0)) {
            ui_draw_set_size(line[0].size);
            ui_draw_set_color((s8)line[0].unk2);
            plaza = (s8)(cnLbc_CheckInFloorOrder(2) - 1);
            sprintf(buf, BY_GAME(D_005FA5E0, f2_D_005F9070), PlazaInfo[plaza].joined, PlazaInfo[plaza].ri[0],
                    line[0].text);
            draw_lobby_text(line[0].x, line[0].y, line[0].align, buf);
#ifndef VERSION_F2
            ui_draw_set_size(line[1].size);
            ui_draw_set_color((s8)line[1].unk2);
            for (i = 0, marked = 0; i < D_0062EBB0[0]; i++) {
                if (((u8 *)gNetFront)[i * 0x9D + 0x984] != 0) {
                    marked++;
                }
            }
            sprintf(buf, D_005FA5F0, marked, i);
            draw_lobby_text(line[1].x, line[1].y, line[1].align, buf);
#endif
            line += BY_GAME(2, 1);
            ui_draw_set_size(line[0].size);
            ui_draw_set_color((s8)line[0].unk2);
            sprintf(buf, BY_GAME(D_005FA5F8, f2_D_005F9080), PlazaInfo[plaza].name);
            draw_lobby_text(line[0].x, line[0].y, line[0].align, buf);
        } else {
            ui_draw_set_size(line[0].size);
            ui_draw_set_color((s8)line[0].unk2);
            sprintf(buf, BY_GAME(D_005FA600, f2_D_005F9088), (u16)gAnnexPlayerCount[0], line[0].text);
            draw_lobby_text(line[0].x, line[0].y, line[0].align, buf);
            line += BY_GAME(2, 1);
            ui_draw_set_size(line[0].size);
            ui_draw_set_color((s8)line[0].unk2);
            draw_lobby_text(line[0].x, line[0].y, line[0].align, *BY_GAME(D_005DE2DC, D_005DCE7C)[0]);
        }
        /* The summary: just the chat window. */
        if (o->channel == 0) {
            BY_GAME(ChatWindow_DrawRows(0), ChatWindow_DrawRowsF2(2));
            break;
        }
        /* The details: the member's names and their pick, then the page title and the record list. */
        info = (NetMiniData *)(gScreenWorkMem[0] + BY_GAME(0xDD6C0, 0xC9180));
        ui_draw_set_size(line[1].size);
        ui_draw_set_color((s8)line[1].unk2);
        draw_lobby_text(line[1].x, line[1].y, line[1].align, line[1].text);
        ui_draw_set_color(0x10);
        length = strlen(line[1].text);
        sprintf(buf, BY_GAME(D_005FA5F8, f2_D_005F9080), D_00631CF4);
        draw_lobby_text(line[1].x + line[1].size / 2 * length, line[1].y, line[1].align, buf);
        ui_draw_set_size(line[2].size);
        ui_draw_set_color((s8)line[2].unk2);
        draw_lobby_text(line[2].x, line[2].y, line[2].align, line[2].text);
        ui_draw_set_color(0x11);
        length = strlen(line[2].text);
        sprintf(buf, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_00631CFC, D_00631B04));
        draw_lobby_text(line[2].x + line[2].size / 2 * length, line[2].y, line[2].align, buf);
        ui_draw_set_size(line[3].size);
        ui_draw_set_color((s8)line[3].unk2);
        draw_lobby_text(line[3].x, line[3].y, line[3].align, line[3].text);
        ui_draw_set_color(0x15);
        length = strlen(line[3].text);
        if (info->kind == 0) {
            sprintf(buf, BY_GAME(D_005FA610, f2_D_005F9098), get_scenario_name(info->id), D_005DE358[info->sub]);
        } else {
            i = lookup_id_to_index(info->id);
            if (i >= 0) {
                name = get_alternate_character_name(i);
                if (name != NULL) {
                    sprintf(buf, BY_GAME(D_005FA5F8, f2_D_005F9080), name);
                } else {
                    sprintf(buf, BY_GAME(D_005FA618, f2_D_005F90A0));
                }
            } else {
                sprintf(buf, BY_GAME(D_005FA618, f2_D_005F90A0));
            }
        }
        draw_lobby_text(line[3].x + line[3].size / 2 * length, line[3].y, line[3].align, buf);
        ui_draw_set_size(0x12);
        ui_draw_set_color(4);
        i = D_0023B7E0[BY_GAME(D_0062EBAB, D_0062E793)[0]];
        draw_lobby_text(0x34, 0x7E, 0, *BY_GAME(D_005DE1C0, f2_D_005DCD60)[i]);
        draw_scrolling_name_list();
        break;
    case 2:
        /* Step 2: free this picture's slot. */
        release_overlay_callback_record(o);
        break;
    }
}

/* Draws the lines of a tab's caption (from the pages' text tables, one list per tab). The lit tab (the widget's
   number not 0) gets its own image area (mark 0x400), an orange colour (0xFF804000: solid, red full, green half) and
   a shine that slides across it, a 64-step loop (about 2 seconds). JoinedRoom_BuildWidgets starts it.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_005BAF50(s8 *w) {
    s8 *line;

    switch (w[4]) {
    case 0:
        w[4]++;
        if (w[3] != 0) {
            *(u16 *)(w + 0x24) |= 0x400;
            *(s32 *)(w + 0x2C) = 0xFF804000;
            *(s16 *)(w + 0x3A) = 1;
        }
    case 1:
        line = D_005DDFD8[(u8)w[2]];
        while (1) {
            ui_draw_set_size(line[1]);
            ui_draw_set_color(line[2]);
            draw_lobby_text(*(s16 *)(line + 4), *(s16 *)(line + 6), line[3], *(void **)(line + 8));
            if (line[0] != 0) {
                break;
            }
            line += 0xC;
        }
        if (w[3] != 0) {
            *(s16 *)(w + 0x42) = 0;
            *(s16 *)(w + 0x44) = 0x40;
            *(s16 *)(w + 0x46) = 0x40;
            *(s16 *)(w + 0x40) = *(s16 *)(w + 0x40) - *(s16 *)(w + 0x3A);
            *(s16 *)(w + 0x40) &= 0x3F;
        }
        break;
    }
}

void set_screen_page_7(u8 *o);
void set_screen_page_6(u8 *o);
void restore_frontend_after_member_modes(s8 *w);
void JoinedRoom_BuildWidgets(u8 *w, s32 kind);

/* Runs one of the two room pages (6 or 7), once a frame. Step 0 builds its pictures. Then confirm or cancel goes back
   to where it came from, and the page buttons switch to the other page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void RoomPrompt_Run(u8 *w, s32 other) {
    switch (*(s8 *)(w + 0xE)) {
    case 0:
        (*(s8 *)(w + 0xE))++;
        JoinedRoom_BuildWidgets(w, other);
        break;
    case 1:
        if (input_pressed(PAD_OK) != 0 || input_pressed(PAD_BACK) != 0) {
            request_bank12_sound_by_event(2);
            restore_frontend_after_member_modes((s8 *)w);
        } else if (input_pressed(CTRL_MENU_NEXT_PAGE) != 0 || input_pressed(CTRL_MENU_PREV_PAGE) != 0) {
            request_bank12_sound_by_event(1);
            if (other == 0) {
                set_screen_page_6((u8 *)w);
            } else {
                set_screen_page_7((u8 *)w);
            }
        }
        break;
    }
}

/* Texts this file uses.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
#ifndef VERSION_F2
char D_005FA658[] = "%10d\203|\203C\203\223\203g";   /* %10dポイント: ten-digit points */
/* Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
char D_005FA668[] = "%s=%3d\201\223  ";   /* %s=%3d％  : a name and a percentage */
/* Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
char D_005FA678[] = "%7d.%03dkm";
/* Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
char D_005FA688[] = "%3d\201\223";   /* %3d％: a percentage */
#endif

#ifdef VERSION_F2
/* Games: File 2 only.
   Versions: Japanese. */
char f2_D_005F90C8[] = "%10d\203|\203C\203\223\203g";   /* %10dポイント: ten-digit points */
/* Games: File 2 only.
   Versions: Japanese. */
char f2_D_005F90D8[] = "%s=%3d\201\223  ";   /* %s=%3d％  : a name and a percentage */
/* Games: File 2 only.
   Versions: Japanese. */
char f2_D_005F90E8[] = "%7d.%03dkm";
/* Games: File 2 only.
   Versions: Japanese. */
char f2_D_005F90F8[] = "%3d\201\223";   /* %3d％: a percentage */
#endif
