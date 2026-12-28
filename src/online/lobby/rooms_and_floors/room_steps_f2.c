/* FILE 2 ONLY | online > lobby > rooms and floors > room_steps_f2.c */
/* NETWK.BIN, File 2: steps of the plaza menu, the room list, the automatic room choice and the room screens. Each
   screen's progress is kept in the front end's work (the screen's number and its four step numbers, step to step4).
   Words: a "widget" is one thing drawn on the screen with its own small task (NetWidget), run every frame; requests
   go to the lobby server, and its answers come back to the function named with them. The chosen room is kept as a
   number (gLobbyFloor, 0 none). Buttons: input_pressed(0x20) is confirm, 0x10 cancel. Times are in frames, 30 a
   second.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#include "options.h"
#include "collection_f2.h"
#include "keyboard_functions.h"
#include "netwk_f2_screens.h"
#include "lobby_accounts_and_records_decls.h"
#include "online_lobby_menus_decls.h"
#include "lobby_talking_to_the_server_f2_decls.h"
#include "room_steps_f2_decls.h"

void cnLBS_Read_RoomJoinInfo(u16, void *);
void cnLBS_Read_RoomMemberList(s32, void *);
void LobbyReq_RoomPlayers(u16, void *);
#if defined(NETFRONT_REGIONAL)
void Lobby_AskRoomTimeLeft(s32, void *);        /* the US and PAL discs pass the room as it is */
#else
void Lobby_AskRoomTimeLeft(u16, void *);
#endif
void cnLBS_Read_MatchEntryJoinUser(u16, void *);
void reset_to_frontend_mode_11(NetF2Work *);
s32 cursor_nav_byte(void *, s32, s32);
s32 find_first_name_row(void *, s32, char *);

/* Widget task: the cursor over the plaza menu's rows, placed on the chosen row (at places from a table, one per
   row); a second widget (index not 0) is its glow, fading in a loop of 64 frames (about 2 seconds). It shows only
   while no room is chosen. PlazaMenu_Build makes both; they run every frame while the plaza menu is up.
   Name: worked out from what it does (an older name: it serves the plaza menu, not a lobby list).
   Games: File 2 only.
   Versions: Japanese. */
void LobbyList_DrawCursor(NetWidget *w) {
    s8 *area = gLobbySelection.b;

    switch (w->step) {
    case 0:
        /* Step 0: switch it on, then go straight on to step 1. */
        w->step++;
        w->inUse = 1;
        w->drawn = 1;
        w->unk8 = 0;
        w->unk9 = 0;
        w->unkA = 0;
        if (w->index != 0) {
            w->flags |= 0x400;
            w->colour = 0x1EC86400;
            w->fadeSpeed = 1;
        }
    case 1:
        w->x = D_005E81A0[area[7]][0];
        w->y = D_005E81A2[area[7]][0];
        if (area[7] < 6) {
            w->pic = D_0024AA00[w->index];
        } else {
            w->pic = D_0024AA04[w->index];
        }
        if (w->index != 0) {
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->fade = w->fade - w->fadeSpeed;
            w->fade &= 0x3F;
        }
        if (gLobbyFloor[0] != 0) {
            w->drawn = 0;
        } else {
            w->drawn = 1;
        }
        break;
    }
}

/* Opens the room list screen (screen 3) with the cursor on room n (counted from 1; 0 or less is room 1), with the
   keyboard closed and the list cleared. The list shows five rows: for rooms 1 to 5 the cursor goes on that row with
   the list unscrolled; for a later room the cursor goes on the fifth row and the list scrolls by n - 5. The game runs
   it when the player enters a lobby, follows another user, or leaves a room.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomList_Enter(s32 n) {
    SoftKeyboard_exit();
    D_0062E231[0] = 0;
    gNetFront[0] = 3;
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground(gNetFront);
    gLobbyFloor[0] = 0;
    memset(PlazaInfo, 0, 0x28C8);
    if (n <= 0) {
        n = 1;
    }
    if (n > 4) {
        f2_D_0062E239[0] = 4;
        D_0062E674[0] = n - 5;
    } else {
        D_0062E674[0] = 0;
        f2_D_0062E239[0] = n - 1;
    }
}

/* Opens the room screen (screen 4) and asks the server for the chosen room's members, its player count, its time left,
   the match's entries and the room's join details (File 1 calls the same request "its join information"). The game
   runs it when the player joins or makes a room (Room_Enter, Room_Make).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Room_EnterScreen(void) {
    s32 n;

    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFront[0] = 4;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    /* Clear a work byte, close the chat window and restart the background exchange with the server. */
    f2_D_0062E23C[0] = 0;
    Lb_mix_init_member();
    NetFront_ResetBackground(gNetFront);
    /* Clear the two match entry counts and the time left, turn the caption lines on, and set three work numbers
       whose use is not known yet (1, 60 and 20). */
    D_0062E684[0] = 0;
    D_0062E682[0] = 0;
    D_0062E765[0] = 1;
    D_0062E76C[0] = 0x3C;
    D_0062E770[0] = 0x14;
    D_0062E680[0] = 1;
    gRoomRestTime[0] = 0;
    D_0062E767[0] = 0;
    /* Ask about the chosen room: five requests, each with its own answer function. */
    n = gLobbyFloor[0];
    cnLBS_Read_RoomMemberList(n, handle_room_member_slots_answer);
    LobbyReq_RoomPlayers(n, handle_room_user_count_answer);
    Lobby_AskRoomTimeLeft(n, func_005B3DB0);
    cnLBS_Read_MatchEntryJoinUser(n, handle_match_entry_answer);
    cnLBS_Read_RoomJoinInfo(n, handle_room_join_info_answer);
}

/* Runs the on-screen keyboard for a message's "to" id, a frame at a time, while the player writes a mail and types
   who it goes to (Recipient_TypeId). When the player finishes (answer 1), the name is filled in from the friend list
   when the id is a friend's; an empty id leaves both the id and the name empty. The entry line is then cleared. Out:
   1 once the keyboard closes (done or cancelled), else 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 MsgTarget_StepNameEntry(NetF2Work *w, s32 unused, NetF2Target *t) {
    s32 i;

    switch ((s8)SoftKeyboard_move(t->id, gNetPad[0], gNetPadPressed[0] | gNetPadRepeat[0])) {
    case 0:
        break;
    case 1:
        /* Done: look the id up among the friends (up to 50), then go on to close the keyboard. */
        memset(t->name, 0, sizeof(t->name));
        i = find_first_name_row(tmp_friend_data, 0x32, t->id);
        if (i != -1) {
            strncpy(t->name, ((NetF2Friend *)tmp_friend_data)[i].name, 0x10);
        } else if (t->id[0] == 0) {
            memset(t->id, 0, sizeof(t->id));
            memset(t->name, 0, sizeof(t->name));
        }
        memset(w->entry, 0, sizeof(w->entry));
    case -1:
        SoftKeyboard_exit();
        return 1;
    }
    return 0;
}

/* The automatic room choice's first stage: the player picks a character from the character list (CharChoice_Build
   filled it when the screen opened, LobbyListScreen_Open). Left and right move the cursor, wrapping round; confirm
   keeps the chosen character's id (w->unkC) with the confirm sound and goes on to the next stage; cancel goes back to
   the plaza menu (FrontEnd_ResetToSecondScreen). Runs every frame of that stage (dispatch_auto_room_flow).
   Name: worked out from what it does (an older name: the list is of characters, not lobbies).
   Games: File 2 only.
   Versions: Japanese. */
void LobbyList_StepChoose(NetF2Work *w) {
    switch (w->step2) {
    case 0:
        /* Sub-step 0: build the screen's widgets, then go straight on to sub-step 1. The widgets are handed the
           place of step3, set to 1 first (RoomSlots_DrawMember reads it). */
        w->step2++;
        w->step3 = 1;
        Room_UiBuildTasks(&w->step3);
    case 1:
        if (input_pressed(PAD_BACK) != 0) {
            FrontEnd_ResetToSecondScreen();
        } else if (input_pressed(PAD_OK) != 0) {
            w->step++;
            w->step2 = 0;
            w->step3 = 0;
            {
                /* Code note: taking the id's place first and then moving along the list keeps the original's code;
                   writing e[w->unk4].id gives different code. */
                u8 *id = &((NetListView *)w)->e[0].id;

                w->unkC = id[w->unk4 * sizeof(NetListEntry)];
            }
            request_bank12_sound_by_event(1);
        } else {
            cursor_nav_byte(&w->unk4, (u8)(w->unkA - 1), 1);
        }
        break;
    }
}

/* Picks a room for the player by itself (quick entry): first a waiting room (status 3) not tried yet that fits where
   the game's files are played from (the setting PlazaList_CheckEntry also reads: 2 the hard disk), else an empty room
   (status 1), in which it makes its own room (step 3), with sound 0xB. When neither is there, it counts down the
   1-minute limit (Room_StepEnterPickedLobby sets it to 1,800 frames), then gives up (step 4, a notice). Runs every
   frame while it looks (RoomEntry_Run, File 1's dispatch_auto_room_search).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void QuickEntry_PickRoom(NetF2Work *w) {
    s32 i;
    u8 kind;

    w->unk45A = 1;
    kind = gOptions.unk10[1];
    /* A waiting room not tried yet: a room whose settings have the "hard disk only" mark (0x20000) is taken only when
       the files come from the hard disk, and one with the "disc only" mark (0x10000) only when they do not. */
    for (i = 0; i < D_0062DCC2[0]; i++) {
        if (PlazaInfo[i].status == 3 && w->unk9A4[i] == 0) {
            if (PlazaInfo[i].prop & 0x20000) {
                if (kind != 2) {
                    continue;
                }
            } else if (PlazaInfo[i].prop & 0x10000) {
                if (kind == 2) {
                    continue;
                }
            }
            gLobbyFloor[0] = PlazaInfo[i].number;
            w->step2 = 2;
            w->step3 = 0;
            w->unk45A = 0;
            return;
        }
    }
    for (i = 0; i < D_0062DCC2[0]; i++) {
        if (PlazaInfo[i].status == 1) {
            gLobbyFloor[0] = PlazaInfo[i].number;
            w->step2 = 3;
            w->step3 = 0;
            w->unk45A = 0;
            request_bank12_sound_by_event(0xB);
            return;
        }
    }
    if (--w->unk998 < 0) {
        w->step2 = 4;
        w->step3 = 0;
        w->step4 = 0;
        w->unk45A = 0;
    }
}

/* Screen step: asks the server, one answer at a time, for the chosen room's members and name, its player count and the
   match's entries, then sets the room's countdowns and goes on. Runs every frame until it is done, while the player
   waits in a room the automatic room choice entered (Room_RunWaiting).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Room_StepReadMembers(NetF2Work *w) {
    s32 n;

    switch (w->step3) {
    case 0:
        /* Sub-steps 0 to 6: ask, then wait for each answer. */
        n = gLobbyFloor[0];
        start_request_timeout();
        cnLBS_Read_RoomMemberList((u16)n, RoomMembers_TakeList);
        w->unk4AF = 0;
        w->step3++;
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        n = gLobbyFloor[0];
        start_request_timeout();
        LobbyReq_RoomPlayers(n, RoomPlayers_TakeCount);
        w->step3++;
        break;
    case 3:
        wait_request_or_leave();
        break;
    case 4:
        /* Sub-step 4 does nothing but move on. */
        w->step3++;
        break;
    case 5:
        start_request_timeout();
        w->request = 0x17;
        w->step3++;
        Lobby_AskMatchEntry(1, on_match_entry_answer);
        break;
    case 6:
        wait_request_or_leave();
        break;
    case 7:
        /* Sub-step 7: the time left for the match, when there is one: 60 seconds (1,800 frames at the half rate of 30 a
           second, else 3,600 at 60). Also allow the pop-up menu, and start the room's own one-minute timer (1,800
           frames, with its running mark set; RoomEntry_Restart stops it). The code here does not show what happens
           when it runs out. */
        if (w->madeRoom != 0) {
            w->unk984 = gOptions.halfRate != 0 ? 0x708 : 0xE10;
            w->step2++;
        } else {
            w->step2++;
        }
        w->step3 = 0;
        w->unk45A = 1;
        w->unk13F4 = 0x708;
        w->unk13F6 = 0;
        w->unk13F7 = 1;
        break;
    }
}

/* Screen step: a two-way choice in the room, with the room's slots drawn (RoomSlots_Build). What the question says
   is not in this code; its caption line comes from the caption table (RoomScreen_DrawCaption). The cursor is choice 0
   or 1. Confirm on choice 1 goes back to the plaza (Room_RunWaiting's part 2, Room_StepReturnToPlaza) with the
   confirm sound; confirm on choice 0 does nothing. Cancel moves the cursor to choice 1 (with the cancel sound when it
   moved). When four players have entered for the match (the first match entry count), the cursor is held on choice 1
   and cancel buzzes. Parts 2 and 3 (tell the server the match starts, then back to part 0 the next frame) run only
   when something outside this function sets step3 to 2; nothing in the C here does. It also calls func_005D2B90,
   which does nothing. Runs every frame while the choice is up (Room_RunWaiting, when the chat line is not in use).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Room_StepStartChoice(NetF2Work *w) {
#if !defined(NETFRONT_REGIONAL)
    func_005D2B90();
#endif
    switch (w->step3) {
    case 0:
        w->step3++;
        RoomSlots_Build();
        w->unk445 = 0;
        w->unk444 = 0;
    case 1:
        if (w->unk456 >= 4) {
            w->unk444 = 1;
        } else {
            cursor_nav_byte(&w->unk444, 1, 2);
        }
        if (input_pressed(PAD_OK) != 0) {
            if (w->unk444 != 0) {
                w->step2 = 2;
                w->step3 = 0;
                w->unk445 = 1;
                w->unk45A = 0;
                request_bank12_sound_by_event(1);
            }
        } else if (input_pressed(PAD_BACK) != 0) {
            if (w->unk456 < 4) {
                if (w->unk444 == 0) {
                    request_bank12_sound_by_event(2);
                }
                w->unk444 = 1;
            } else {
                request_bank12_sound_by_event(5);
            }
        }
        break;
    case 2:
        cnLBS_MatchStart();
        w->step3++;
        w->countdown = 0;
        break;
    case 3:
        if (--w->countdown < 0) {
            w->step3 = 0;
        }
        break;
    }
}

/* Screen step: goes back from the room to the plaza: asks the server to enter only the plaza level (awaited request
   0x23) and follows its answer: when it worked, the plaza menu opens again (init_dir3_room_frontend); when not, the
   screen that enters the lobby's levels from the start (screen 11). Either way it plays sound 0xA and stops the room's
   one-minute timer. Runs every frame of that part, after the player chose to go back (Room_StepStartChoice).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Room_StepReturnToPlaza(NetF2Work *w) {
    switch (w->step3) {
    case 0:
        w->step3++;
        start_request_timeout();
        w->request = 0x23;
        w->unk98F = 0;
        LobbyReq_EnterLevels(cnLbc_CheckInFloorOrder(0), 0, 0, Room_TakeEnterLevelsAnswer);
        SoftKeyboard_exit();
        break;
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        w->unk13F7 = 0;
        request_bank12_sound_by_event(0xA);
        if (w->unk98F == 1) {
            init_dir3_room_frontend();
        } else if (w->unk98F == 2) {
            reset_to_frontend_mode_11(w);
        }
        break;
    }
}

/* Moves to the room screen's step 3 and asks the server again for the room's members, its player count, its time left
   and the match's entries. It also clears the two match entry counts and the time left, and sets the same three
   work numbers as Room_EnterScreen (1, 60 and 20; their use is not known yet). The game runs it after a room is made
   or entered by quick entry (QuickEntry_Enter, QuickEntry_MakeRoom, Room_StepMakeAndEnter).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Room_RequestLists(void) {
    s32 n;

    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep[0] = 3;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground(gNetFront);
    D_0062E684[0] = 0;
    D_0062E765[0] = 1;
#if defined(NETFRONT_REGIONAL)
    /* the US and PAL discs clear the member records here and ask for the time left and who has joined only */
    D_0062E682[0] = 0;
    {
        extern u8 gRoomMembers[];

        memset(gRoomMembers, 0, 0xEC0);
    }
    gRoomRestTime[0] = 0;
    D_0062E76C[0] = 0x3C;
    D_0062E770[0] = 0x14;
    D_0062E767[0] = 0;
    n = gLobbyFloor[0];
    Lobby_AskRoomTimeLeft(n, handle_room_count_answer);
    cnLBS_Read_MatchEntryJoinUser(n, MatchEntry_TakeJoinAnswer);
#else
    D_0062E76C[0] = 0x3C;
    D_0062E770[0] = 0x14;
    D_0062E682[0] = 0;
    gRoomRestTime[0] = 0;
    D_0062E767[0] = 0;
    n = gLobbyFloor[0];
    cnLBS_Read_RoomMemberList(n, RoomMembers_TakeAllRooms);
    LobbyReq_RoomPlayers(n, RoomMembers_TakeAnswer);
    Lobby_AskRoomTimeLeft(n, handle_room_count_answer);
    cnLBS_Read_MatchEntryJoinUser(n, MatchEntry_TakeJoinAnswer);
#endif
}
