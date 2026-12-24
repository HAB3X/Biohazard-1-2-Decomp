/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > rooms and floors > joined_room_screens.c */
/* NETWK.BIN: the screens of a room the player has joined: its menu, the ready question, the member list and the leave
   flow. */
#include "common.h"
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

void Lobby_SubstateDispatch(u8 *);
void RoomPrompt_Run(u8 *, s32);

#ifdef VERSION_F2
void Lobby_SubstateDispatch(u8 *w);
void RoomPrompt_Run(u8 *w, s32 other);
/* Runs the screen the front end's second byte names: 0 the room's own steps, 1 the member page, 2 the user search, 3
   the mailbox and 6 or 7 the two prompt screens; File 2 adds the player list (10). Does nothing while
   FrontEnd_HandleRequests says so.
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
            r = Mailbox_Run(w);
            if (r == 1 || r == -2) {
                Mailbox_Close(w);
                w[0xF] = 6;
            }
            break;
        case 10:
            if (PlayerList_UiDispatch() != 0) {
                PlayerList_Leave(w);
                w[0xF] = 6;
            }
            break;
        }
    }
}
#else
/* Runs the screen the front end's second byte names: 0 the room's own steps, 1 the member page, 2 the user search, 3
   the mailbox and 6 or 7 the two prompt screens; File 2 adds the player list (10). Does nothing while
   FrontEnd_HandleRequests says so.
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
void func_005B2660();
void Room_ShowMessageThenLeave();
void Screen_AdvanceStep();

/* Runs the joined room's step the front end's third byte names: 0 resets the selection, 1 asks for the room directory,
   2 advances, 3 the ready menu, 4 asks to be ready, 5 waits for the answer, 6 the member screen, 7 cancels the match
   entry and 8 shows a message and leaves.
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
        func_005B2660(o);
        break;
    case 8:
        Room_ShowMessageThenLeave(o);
        break;
    }
}

#ifdef VERSION_F2
extern u8 D_0062EB07[], D_0062EB08[];
/* Starts the joined room: clears the cursors and widgets and moves on to the next step, or straight to step 4 when
   either of two flags is set.
   Games: File 2 only.
   Versions: Japanese. */
void JoinedRoom_Begin(s8 *w) {
    if (w[0x975] != 0 || w[0x976] != 0) {
        w[0xF] = 4;
        w[0x10] = 0;
    } else {
        w[0xF]++;
        w[0x10] = 0;
    }
    w[0x563] = 0;
    clear_overlay_callback_pool();
    if ((s8)D_0062EB7E[0] != 0) {
        D_0062EB06[0] = 1;
        D_0062EB08[0] = 1;
    } else {
        D_0062EB06[0] = 0;
        D_0062EB08[0] = 0;
    }
    D_0062EB07[0] = 0;
    *(s32 *)(w + 0x97C) = 0x3C;
    *(s32 *)(w + 0x980) = 0x14;
    w[0x977] = 0;
}
#else
/* Starts the joined room: clears the cursors and widgets and moves on to the next step, or straight to step 4 when
   either of two flags is set.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void JoinedRoom_Begin(s8 *w) {
    w[0x8D6] = 0;
    w[0x8D7] = 0;
    w[0x8D8] = 0;
    w[0x448] = 0;
    if (w[0x94D] != 0 || w[0x94E] != 0) {
        w[0xF] = 4;
        w[0x10] = 0;
    } else {
        w[0xF]++;
        w[0x10] = 0;
    }
    w[0x547] = 0;
    clear_overlay_callback_pool();
    *(s32 *)(w + 0x954) = 0x3C;
    *(s32 *)(w + 0x958) = 0x14;
    w[0x94F] = 0;
}
#endif

void func_005B3DB0();
void cnLBS_Read_RoomName(u16, void (*)());
void cnLBS_Read_RoomJoinInfo(u16, void (*)());
void LobbyReq_RoomPlayers(u16, void (*)());
void Lobby_AskRoomTimeLeft(u16, void (*)());
void cnLBS_Read_MatchEntryJoinUser(u16, void (*)());
void cnLBS_Read_RoomProperty(u16, void (*)());

/* Asks the server for the plaza's room names, members, join information, time left and match entry users, waits for the
   answers, copies the rooms and members found into the room list and takes over the chosen plaza's name and rule.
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
        w->step3++;
        break;
    case 2:
        w->step3++;
        break;
    case 3:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            start_request_timeout();
            w->awaitedRequest = BY_GAME(0x15, 0x16);
            cnLBS_Read_RoomRuleAllocation(cnLbc_CheckInFloorOrder(2), Room_TakeRulesAnswer);
        }
        break;
    case 4:
        wait_request_or_leave();
        break;
    case 5:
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

/* Moves to the next step and clears its sub-step.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Screen_AdvanceStep(u8 *o) {
    ((s8 *)o)[0xF]++;
    o[0x10] = 0;
}

#ifdef VERSION_F2
void softkbd_try_open(void);
/* The room's ready menu: asks for the time left when told to, then lets the player confirm (go on), cancel (pick the
   last entry) or move the cursor; File 2 also opens the soft keyboard.
   Games: File 2 only.
   Versions: Japanese. */
void service_room_ready_menu(u8 *obj) {
    s8 *w = (s8 *)obj;

    if (w[0x977] != 0) {
        w[0x977] = 0;
        Lobby_AskRoomTimeLeft(gLobbyFloor[0], func_005B3DB0);
    }
    softkbd_try_open();
    if (run_chat_line() == 0) {
        w[0x98A] = 1;
        if (input_pressed(0x20) != 0) {
            w[0xF]++;
            w[0x10] = 0;
            request_bank12_sound_by_event(1);
            *(s16 *)(w + 0x16) = 8;
            w[0x98A] = 0;
        } else if (input_pressed(0x10) != 0) {
            request_bank12_sound_by_event(2);
            w[0x8FF] = 1;
            w[0x98A] = 0;
        } else {
            cursor_nav_byte(w + 0x8FF, 1, 3);
        }
    }
    ChatWindow_DrawRowsF2(2);
}
#else
/* The room's ready menu: asks for the time left when told to, then lets the player confirm (go on), cancel (pick the
   last entry) or move the cursor; File 2 also opens the soft keyboard.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void service_room_ready_menu(u8 *obj) {
    s8 *w = (s8 *)obj;

    if (w[0x94F] != 0) {
        w[0x94F] = 0;
        Lobby_AskRoomTimeLeft(gLobbyFloor[0], func_005B3DB0);
    }
    if (run_chat_line() == 0) {
        w[0x962] = 1;
        if (open_chat_line_on_key() != 0) {
            return;
        }
        if (input_pressed(0x20) != 0) {
            w[0xF]++;
            w[0x10] = 0;
            request_bank12_sound_by_event(1);
            *(s16 *)(w + 0x16) = 8;
            w[0x962] = 0;
        } else if (input_pressed(0x10) != 0) {
            request_bank12_sound_by_event(2);
            w[0x8D6] = 1;
            w[0x962] = 0;
        } else {
            cursor_nav_byte(w + 0x8D6, 1, 3);
        }
    }
    ChatWindow_DrawRows(0);
}
#endif

void RoomPropertyOn_OnResult(void);

/* Moves on and asks the server to enter the match (Lobby_AskMatchEntry with 1); the next step waits for the answer.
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

/* Waits for the match entry answer, then moves on and clears the member page's cursors.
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
void func_005AF620(NetFrontWork *);
void func_005AF780(NetFrontWork *);
void softkbd_try_open(void);

/* The room's member screen: asks for the time left when told to, builds the room summary or its detail panels, lets the
   player browse the members' records (the shoulder buttons turn the page) and starts the match (cnLBS_MatchStart)
   after the countdown.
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
        w->step3++;
        if (w->step4 == 0) {
            func_005AF620(w);
        } else {
            func_005AF780(w);
        }
        w->unk97E = 0;
        l->cur = w->unk448;
        w->countdown = 0xA;
        PlayRecord_FillPage(w);
        memcpy((void *)(gScreenWorkMem[0] + 0xC9180), l->rec[l->cur].info, 0xD0);
        memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
        break;
    case 1:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            w->unk450 = 1;
        }
        PlayRecord_FillPage(w);
        memcpy((void *)(gScreenWorkMem[0] + 0xC9180), l->rec[l->cur].info, 0xD0);
        memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
        break;
    case 2:
        w->unk962 = 1;
        if (w->step4 == 0) {
            softkbd_try_open();
            if (run_chat_line() == 0) {
                RoomListMenu_RunF2(w);
            }
            break;
        }
        if (MemberList_ShiftShown(w) != 0) {
            memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
            memcpy((void *)(gScreenWorkMem[0] + 0xC9180), l->rec[l->cur].info, 0xD0);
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
        w->countdown--;
        if (w->countdown < 0) {
            w->step2++;
            w->step3 = 0;
            w->unk443 = 2;
        }
        break;
    case 4:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            w->unk443 = 1;
            w->countdown = 0x384;
            cnLBS_MatchStart();
        }
        break;
    case 5:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3 = 0;
        }
        break;
    }
}

/* File 2's room menu (File 1's is RoomListMenu_Run): a row of entries with two more beside the last (six in all when
   the room list has a fourth entry, else five). The cursor walks the row with left and right and the side entries
   with up and down; joining checks the room has a free place, "turn" swaps the member and detail views, the two side
   entries open the mailbox and the player list, and the cancel button jumps to the back entry.
   Games: File 2 only.
   Versions: Japanese. */
void RoomListMenu_RunF2(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    s32 last;
    s32 mid;
    s32 n;

    if (w->unk94E != 0) {
        last = 5;
        mid = 3;
    } else {
        last = 4;
        mid = 2;
    }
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
        if (input_pressed(0x20) != 0) {
            switch (l->choice) {
            case 0:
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
                w->step3++;
                w->unk450 = 0;
                w->unk962 = 0;
                break;
            case 1:
                return;
            case 3:
                w->step3 = 0;
                w->step4 ^= 1;
                l->unk8D8 = l->choice;
                w->unk962 = 0;
                if (l->rec[l->cur].name[0] == 0) {
                    l->unk448 = 0;
                }
                break;
            case 4:
                l->unk8D8 = l->choice;
                Mailbox_Open(w);
                break;
            case 5:
                l->unk8D8 = l->choice;
                PlayerList_Reset(w);
                break;
            }
            request_bank12_sound_by_event(1);
            w->countdown = 1;
        } else if (input_pressed(0x10) != 0 && l->choice != 2) {
            request_bank12_sound_by_event(2);
            l->choice = 2;
            w->unk962 = 0;
        }
    } else {
        if (input_pressed(0x20) != 0) {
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
        } else if (input_pressed(0x10) != 0 && l->choice != 1) {
            request_bank12_sound_by_event(2);
            l->choice = 1;
            w->unk962 = 0;
        }
    }
}
#else
/* The room's member screen: asks for the time left when told to, builds the room summary or its detail panels, lets the
   player browse the members' records (the shoulder buttons turn the page) and starts the match (cnLBS_MatchStart)
   after the countdown.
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
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            w->unk450 = 1;
        }
        PlayRecord_FillPage(w);
        memcpy((void *)(gScreenWorkMem[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info, 0xD0);
        memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
        break;
    case 2:
        w->unk962 = 1;
        if (w->step4 == 0) {
            if (run_chat_line() != 0 || open_chat_line_on_key() != 0) {
                break;
            }
            RoomListMenu_Run(w);
        } else {
            if (MemberView_Step(w) != 0) {
                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                memcpy((void *)(gScreenWorkMem[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info, 0xD0);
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
        }
        break;
    case 3:
        w->countdown--;
        if (w->countdown < 0) {
            w->step2++;
            w->step3 = 0;
            w->unk443 = 2;
        }
        break;
    case 4:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            w->unk443 = 1;
            w->countdown = 0x384;
            cnLBS_MatchStart();
        }
        break;
    case 5:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3 = 0;
        }
        break;
    }
}
#endif

void enter_room_leave_flow(s8 *, s32);

/* Cancels the match entry: asks the server (Lobby_AskMatchEntry with 0), waits for the answer, then after 10 frames
   leaves through enter_room_leave_flow.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_005B2660(s8 *w) {
    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        start_request_timeout();
        w[0x42B] = BY_GAME(0x17, 0x18);
        Lobby_AskMatchEntry(0, RoomPropertyOff_OnResult);
        break;
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        w[0x10]++;
        w[BY_GAME(0x8D6, 0x8FF)] = 0;
        *(s16 *)(w + 0x16) = 0xA;
        break;
    case 3:
        (*(s16 *)(w + 0x16))--;
        if (*(s16 *)(w + 0x16) < 0) {
            enter_room_leave_flow(w, 0);
        }
        break;
    }
}

/* Shows the server's message for 76 frames, then asks to leave (Room_RequestLeave) and waits for the answer.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Room_ShowMessageThenLeave(s8 *w) {
    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        *(s16 *)(w + 0x16) = 0x4C;
        create_modal_for_tagged_text(0x14, w + BY_GAME(0x5C8, 0x5E4));
        break;
    case 1:
        (*(s16 *)(w + 0x16))--;
        if (*(s16 *)(w + 0x16) < 0) {
            w[0x10]++;
        }
        break;
    case 2:
        w[0x10]++;
        start_request_timeout();
        w[0x42B] = BY_GAME(0x18, 0x19);
        Room_RequestLeave(Room_TakeLeaveAnswer);
        break;
    case 3:
        wait_request_or_leave();
        break;
    }
}

/* Goes to the room leaving steps: sets the step bytes, clears the background, the busy flag and the keyboard (File 2
   also resets the member list).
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

/* Starts front end screen 14 (12 in File 2): clears the steps and resets the member list and the cursors.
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

/* Asks the server for its timing value (Annex_RequestEntry) and clears the player records, then waits for the
   answer.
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

/* Finds our own entry among the four members, fills our player record with our name and match data, and goes on to the
   next step.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Room_FillOwnRecord(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetPlayerRec *p;
    s32 i;

    D_0023C1C8 = 0;
    l->cur = 0;
    for (i = 0; i < 4; i++) {
        if (strcmp(l->rec[i].name, l->own) == 0) {
            l->cur = i;
            l->unk496 = i;
            w->unk15 = i;
            break;
        }
    }
    l->unk448 = l->cur;
    p = NET_PLAYER_RECS;
    p += l->cur;
    memset(p, 0, sizeof(NetPlayerRec));
    strcpy(p->name, l->rec[l->cur].name);
    func_00822DC0(p->unk20);
    p->state = 4;
    p->unk1 = 4;
    p->unk3 = 1;
    w->step++;
    memcpy((void *)(gScreenWorkMem[0] + BY_GAME(0xDA608, 0xC50C8)), p, sizeof(NetPlayerRec));
    memcpy((void *)(gScreenWorkMem[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info, 0xD0);
    memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
    fade_screen_in(0, 1);
    RoomDetail_Build(w);
}

/* The chunk of our match data sent to another member: three words (1, whether more chunks follow, the size 0x40),
   then the bytes. */

/* Sends our match data to the other members, 64 bytes at a time: waits until some member's record is ready (state 1)
   and named, picks the first such member that is not us, then sends it chunk after chunk with cnLBS_Send_ChatBinaryTU
   until all 0x800 bytes are out.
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
        p = NET_PLAYER_RECS;
        for (i = 0; i < 4; i++, p++) {
            if (p->state == 1 && p->name[0] != 0) {
                w->unk12++;
                break;
            }
        }
        break;
    case 1:
        w->unk12++;
    case 2:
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
        LobbyReq_ChatData(p->name, (s32 *)(gScreenWorkMem[0] + BY_GAME(0x17640, 0x2100)), 0x4C,
                advance_lobby_sub_step);
#else
        cnLBS_Send_ChatBinaryTU(p->name, (s32 *)(gScreenWorkMem[0] + BY_GAME(0x17640, 0x2100)), 0x4C,
                advance_screen_sub_step);
#endif
        break;
    case 4:
    case 0xA:
        wait_request_or_leave();
        break;
    case 5:
        w->unk12 = 2;
        break;
    case 0xB:
        w->unk12 = 2;
        p = NET_PLAYER_RECS;
        p += l->unk497;
        p->state = 4;
        break;
    }
}

/* Answer to the time left request: unless the front end has changed screen, fetches the time left for the floor on
   success or clears it on failure.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_005B3DB0(NetResult res) {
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

/* Answer to a request: unless the front end is on screen 6, keeps the result on success and clears it on failure.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void AnnexCount_OnResult(CNET_RES res) {
    if (gNetFront[0] != 6) {
        if (res.val == 0) {
            Cnet_GetAnnexPlayerCount(gAnnexPlayerCount);
        } else {
            gAnnexPlayerCount[0] = 0;
        }
    }
}

#ifdef VERSION_F2
/* Answer to the awaited request (number 0x21 in File 1, 0x22 in File 2): opens the next screen (File 2: the plaza
   list).
   Games: File 2 only.
   Versions: Japanese. */
void complete_handoff_exit(CNET_RES res) {
    if (gNetFront[0] != 6 && (u8)gNetFrontAwaitedRequest[0] == 0x22) {
        gNetFrontAwaitedRequest[0] = 0;
        PlazaList_Open(gNetFront, D_0086BDEC[0]);
        Lb_mix_init_member();
    }
}
#else
/* Answer to the awaited request (number 0x21 in File 1, 0x22 in File 2): opens the next screen (File 2: the plaza
   list).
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

/* The room detail page after choosing a room: its text, our menu and the two side panels. */

#ifdef VERSION_F2
/* Builds the widgets of the joined room's menu page: its frame, cursors and member lines; File 2 has no room picture
   and adds the chat lines.
   Games: File 2 only.
   Versions: Japanese. */
void RoomDetail_Build(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetWidget *o;

    w->unk43D = -1;
    l->choice = l->unk8D8;
    clear_overlay_callback_pool();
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
    Caption_Spawn(0xC, 3, &l->choice);
    l->choice = 0;
    spawn_menu_widgets_from_table(0x1B, 0, (u8 *)&l->choice, 3);
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x37;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o->task = (void *)Widget_PickPicture;
    o->unk3 = 1;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o->task = (void *)ScrollBar_Place;
    o->unk3 = 1;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->unk30 = 0;
    o->channel = 0;
    o->task = (void *)RoomIcon_SetLabel;
    ChatLog_SpawnLineObjs(1);
    enable_special_black_overlay_pass();
}
#else
/* Builds the widgets of the joined room's menu page: its frame, cursors and member lines; File 2 has no room picture
   and adds the chat lines.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void RoomDetail_Build(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetWidget *o;

    w->unk43D = -1;
    l->choice = l->unk8D8;
    clear_overlay_callback_pool();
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
    Caption_Spawn(0xC, 3, &l->choice);
    l->choice = 0;
    spawn_menu_widgets_from_table(0x1B, 0, (u8 *)&l->choice, 3);
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x35;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o->task = (void *)Widget_PickPicture;
    o->unk3 = 1;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o->task = (void *)ScrollBar_Place;
    o->unk3 = 1;
    alloc_chat_row_marker_cbs(1);
    enable_special_black_overlay_pass();
}
#endif

/* Picks the picture of the widget from four, by its kind and by one global flag.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Widget_PickPicture(u8 *o) {
    if (gChatFocus[0] != 0) {
        if (((s8 *)o)[3] == 0) {
            *(s16 *)(o + 0x22) = BY_GAME(0x36, 0x38);
        } else {
            *(s16 *)(o + 0x22) = BY_GAME(0x38, 0x3A);
        }
    } else {
        if (((s8 *)o)[3] == 0) {
            *(s16 *)(o + 0x22) = BY_GAME(0x35, 0x37);
        } else {
            *(s16 *)(o + 0x22) = BY_GAME(0x37, 0x39);
        }
    }
}

/* Copies a name into a 36-character buffer padded with spaces and returns the buffer.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s8 *pad_name_to_36(s8 *name) {
    s32 len;
    s32 i;

    memset(D_006A72B0, 0, 0x40);
    memset(D_006A72B0, 0x20, 0x24);
    len = strlen((char *)name);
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
/* Writes the current page (the front work's 0x97B) of the shown member's play record into the scrolling name list,
   headings in colour 0x15. Page 0: play time, a count, nine percentages, a figure with three decimals and more
   percentages; page 1: counts; page 2: two counts for each scenario; page 3: three lists by scenario, the last
   with a time. On pages 2 and 3 a scenario is named only if our own record has played it; when the shown member is
   ourselves (the picked room's name is our own) the figures come from our own record.
   likely: File 1 caps the last list's times by the record's whole play time, where File 2 tests each scenario's.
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

    st = (NetMiniData *)(gScreenWorkMem[0] + NET_MEM_SHOWN_INFO);
    own = (NetMiniData *)((u8 *)w + NET_FRONT_MINI_DATA);
    w->unk97A = 0;
    row = (NetNameRow *)(gScreenWorkMem[0] + BY_GAME(0xDC688, 0xC7148));
    switch ((s8)w->unk97B) {
    case 0:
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

/* Writes one line (its kind and text) into the display list, counts it and returns where the next line goes.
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

/* Draws up to nine names of the list from the first one shown, each in its colour.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_scrolling_name_list(void) {
    s32 count;
    NetNameRow *row;
    s32 i;

    ui_draw_set_size(0x12);
    row = (NetNameRow *)(gScreenWorkMem[0] + BY_GAME(0xDC688, 0xC7148));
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

/* Sets the front end's second byte to 7 and clears its four step bytes.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void set_screen_page_7(u8 *o) {
    o[1] = 7;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

/* Sets the front end's second byte to 6 and clears its four step bytes.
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
/* Returns the front end from the member screens: on screen 14 (12 in File 2) to its step 3, on screen 4 to the room
   menu, otherwise to the first menu.
   Games: File 2 only.
   Versions: Japanese. */
void restore_frontend_after_member_modes(s8 *w) {
    if (w[0] == 0xC) {
        w[0xE] = 3;
        w[0xF] = 0;
        w[0x10] = 0;
        w[0x11] = 0;
        w[0x8FF] = 0;
        w[0x900] = w[0x44C];
        w[0x901] = 0;
        clear_overlay_callback_pool();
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
    w[1] = 0;
}
#else
/* Returns the front end from the member screens: on screen 14 (12 in File 2) to its step 3, on screen 4 to the room
   menu, otherwise to the first menu.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void restore_frontend_after_member_modes(s8 *w) {
    if (w[0] == 0xE) {
        w[0xE] = 3;
        w[0xF] = 0;
        w[0x10] = 0;
        w[0x11] = 0;
        w[0x8D6] = 0;
        w[0x8D7] = w[0x448];
        w[0x8D8] = 0;
    } else if (w[0] == 4) {
        w[0xE] = 0;
        w[0xF] = 6;
        w[0x10] = 0;
        w[0x11] = 0;
    } else {
        if (w[0xFA6] != 0) {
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

/* Takes a free widget, shows it with the given picture and returns it (NULL when none is free).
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

/* The joined room page's widgets by kind: its frame and tabs, then for kind 0 a line and a character picture for
   each of the room's players (up to four, the first always), and for the other kinds the player's head lines,
   detail lines and last line.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void JoinedRoom_BuildWidgets(u8 *w, s32 kind) {
    NetWidget *o;
    s32 i;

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
    o->unk3 = 1;
    o->task = (void *)func_005BAF50;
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
        for (i = 0; i < 2; i++) {
            o = (NetWidget *)Widget_SpawnPicture(BY_GAME(0x49, 0x4D));
            if (o == NULL) {
                return;
            }
            o->channel = i;
            o->unk3 = 0;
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
            o->unk3 = 1;
            o->task = (void *)JoinedRoom_DrawText;
            o->x = 0x28;
            o->y = D_005E9C60[i + 2];
        }
        o = (NetWidget *)Widget_SpawnPicture(BY_GAME(0x49, 0x4D));
        if (o == NULL) {
            return;
        }
        o->channel = i;
        o->unk3 = 9;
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

/* One line of the joined room's player list: the player's comment and name, then the character the player picked
   with its costume level, or the empty line's text.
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
        if (D_00630E54[w->channel * 0x3A8] != 0) {
            if (D_0062EB06[0] == w->unk3) {
                ui_draw_set_color(0xF);
            } else {
                ui_draw_set_color(0);
            }
            ui_draw_set_color(0x11);
            sprintf(buf, D_005FA838, ((NetListedView *)gNetFront)->rec[w->channel].unk288);
            draw_lobby_text(0x48, w->y + 6, 0, buf);
            ui_draw_set_color(0x10);
            sprintf(buf, D_005FA838, ((NetListedView *)gNetFront)->rec[w->channel].name);
            draw_lobby_text(0x120, w->y + 6, 0, buf);
            info = (NetRoomInfo *)((NetListedView *)gNetFront)->rec[w->channel].info;
            ui_draw_set_color(0);
            if (info->unkCA == 0) {
                sprintf(buf, D_005FA840, get_scenario_name(info->scenario), D_005DE358[info->level]);
                draw_lobby_text(0x1F8, w->y + 6, 0, buf);
            } else {
                if ((k = lookup_id_to_index(info->scenario)) >= 0) {
                    if ((s = get_alternate_character_name(k)) != NULL) {
                        draw_lobby_text(0x1F8, w->y + 6, 0, s);
                    }
                }
            }
        } else {
            line = (NetListLine *)D_005DDFD8[0];
            ui_draw_set_size(line[4].size);
            ui_draw_set_color((s8)line[4].unk2);
            draw_lobby_text(line[4].x, w->y + 6, line[4].align, line[4].text);
        }
        break;
    }
}

/* The joined room page's text (drawn by its first widget): the headings, the plaza's name and rule, each rule of
   the list with the option chosen for it, and the chosen character's name.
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
        if (w->unk3 == 0 && w->channel == 0) {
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

/* Shows the picture of the scenario this member picked (the random picture when random) at the slot's place, or hides
   it when the slot is empty.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_005BB280(s8 *w) {
    u8 *slot;
    u8 *row;

    switch (w[4]) {
    case 0:
        w[4]++;
    case 1:
        if (D_00630E54[(u8)w[2] * 0x3A8] == 0) {
            w[1] = 0;
        } else {
            w[1] = 1;
            slot = (u8 *)gNetFront + (u8)w[2] * 0x3A8;
            row = slot + BY_GAME(0x2C40, 0x2E88);
            if (*(s16 *)(slot + BY_GAME(0x2D0A, 0x2F52)) == 0) {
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

/* Sizes and places the scroll bar of a list: its length shrinks with the number of entries (five show at a time) and
   its place follows the first entry shown.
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

/* Appends a received chunk to the slot with this name, starting the slot's state by whether more follows.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Chat_AppendChunk(u8 *msg) {
    u8 *row = (u8 *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
    s32 i = 0;
    s32 found = -1;
    u8 *body;
    s32 length;
    u8 *to;

    for (; i < 4; i++, row += 0x820) {
        if (strcmp((char *)row + 4, (char *)msg) == 0) {
            found = i;
            break;
        }
    }
    if (found >= 0) {
        body = msg + 8;
        if (*(s32 *)(msg + 0xC) != 0) {
            row[1] = 2;
        } else {
            row[1] = 4;
            row[3] = 1;
        }
        length = *(s32 *)(body + 8);
        *(s32 *)(row + 0x1C) += length;
        to = row + 0x20;
        to += *(s32 *)(row + 0x18);
        *(s32 *)(row + 0x18) += length;
        memcpy(to, body + 0xC, length);
    }
}

/* Draws the time left, up to 99:59, with its label while more than ten seconds remain and another after.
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
            draw_lobby_text(0x1B8, 0x20, 1, *D_005DE2D0[0]);
        }
        break;
    }
}

/* The member list's texts: the plaza's counts, how many members are marked and the room's name (or, on screen 0xE
   (File 2: a widget of kind 1), the room header); with the details shown, the member's two names and the scenario
   or character picked, then the current page's title and the scrolling name list; without them, the chat window.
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
        line = BY_GAME(D_005DDFCC, D_005DC70C)[0];
        if (BY_GAME(gNetFront[0] != 0xE, o->unk3 == 0)) {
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
        if (o->channel == 0) {
            BY_GAME(ChatWindow_DrawRows(0), ChatWindow_DrawRowsF2(2));
            break;
        }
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
        release_overlay_callback_record(o);
        break;
    }
}

/* Draws the lines of the kind's caption; a lit one scrolls a shine across it.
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

/* Runs the room's two-screen prompt: step 0 builds its widgets; then confirm or cancel returns to where it came from
   and a shoulder button switches to the other prompt (6 or 7).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void RoomPrompt_Run(u8 *w, s32 other) {
    switch (*(s8 *)(w + 0xE)) {
    case 0:
        (*(s8 *)(w + 0xE))++;
        JoinedRoom_BuildWidgets(w, other);
        break;
    case 1:
        if (input_pressed(0x20) != 0 || input_pressed(0x10) != 0) {
            request_bank12_sound_by_event(2);
            restore_frontend_after_member_modes((s8 *)w);
        } else if (input_pressed(0x400) != 0 || input_pressed(0x800) != 0) {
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
