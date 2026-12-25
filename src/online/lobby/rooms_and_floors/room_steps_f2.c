/* FILE 2 ONLY | online > lobby > rooms and floors > room_steps_f2.c */
/* NETWK.BIN, File 2: steps of the area list, the room list and the room screens. Each screen step is one part of the
   front end's work (gNetFront: the screen; gNetFrontStep to Step4: its step and sub-steps). Words: a "widget" is one
   thing drawn on the screen with its own small task (NetWidget), run every frame; requests go to the lobby server, and
   its answers come back to the function named with them. Buttons: input_pressed(0x20) is confirm, 0x10 cancel. Times
   are in frames.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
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
void Lobby_AskRoomTimeLeft(u16, void *);
void cnLBS_Read_MatchEntryJoinUser(u16, void *);
void reset_to_frontend_mode_11(NetF2Work *);
s32 cursor_nav_byte(void *, s32, s32);
s32 find_first_name_row(void *, s32, char *);

/* Widget task: the cursor over the area list, placed on the chosen area (D_005E81A0); a second widget (index not 0) is
   its glow, fading in a loop of 64 steps. It shows only on floor 0. Runs every frame while the area list is up. Name:
   worked out from what it does.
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

/* Opens the room list screen (screen 3) at page n (1 up; 5 and over are the fifth row's later pages), with the keyboard
   closed and the list cleared. The game runs it when the player enters a lobby. Name: worked out from what it does.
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
   the match's entries and the room's details. The game runs it when the player joins or makes a room. Name: worked out
   from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Room_EnterScreen(void) {
    s32 n;

    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFront[0] = 4;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    f2_D_0062E23C[0] = 0;
    Lb_mix_init_member();
    NetFront_ResetBackground(gNetFront);
    D_0062E684[0] = 0;
    D_0062E682[0] = 0;
    D_0062E765[0] = 1;
    D_0062E76C[0] = 0x3C;
    D_0062E770[0] = 0x14;
    D_0062E680[0] = 1;
    gRoomRestTime[0] = 0;
    D_0062E767[0] = 0;
    n = gLobbyFloor[0];
    cnLBS_Read_RoomMemberList(n, handle_room_member_slots_answer);
    LobbyReq_RoomPlayers(n, handle_room_user_count_answer);
    Lobby_AskRoomTimeLeft(n, func_005B3DB0);
    cnLBS_Read_MatchEntryJoinUser(n, handle_match_entry_answer);
    cnLBS_Read_RoomJoinInfo(n, handle_room_join_info_answer);
}

/* Runs the on-screen keyboard for a message's "to" name, a frame at a time. When the player finishes (answer 1), the
   name is filled in from the friend list when the id is a friend's, and the entry line is cleared. Out: 1 once the
   keyboard closes (done or cancelled), else 0. Name: worked out from what it does.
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

/* Screen step: moves over the area list; confirm takes the area's id and goes on, cancel goes back to the second
   screen. Runs every frame while the area list is up. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void LobbyList_StepChoose(NetF2Work *w) {
    switch (w->step2) {
    case 0:
        /* Sub-step 0: build the list's widgets, then go straight on to sub-step 1. */
        w->step2++;
        w->step3 = 1;
        Room_UiBuildTasks(&w->step3);
    case 1:
        if (input_pressed(0x10) != 0) {
            FrontEnd_ResetToSecondScreen();
        } else if (input_pressed(0x20) != 0) {
            w->step++;
            w->step2 = 0;
            w->step3 = 0;
            {
                /* match: the id's address is taken first; e[w->unk4].id adds the operands in the other order */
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

/* Picks a room to enter by itself (quick entry): first a waiting room (state 3) that the player's option byte
   (gOptions.unk10[1]) allows, else an open one (state 1). When neither is there, it counts down unk998 frames, then
   gives up (sub-step 4). Runs every frame while it looks. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void QuickEntry_PickRoom(NetF2Work *w) {
    s32 i;
    u8 kind;

    w->unk45A = 1;
    kind = gOptions.unk10[1];
    /* A waiting room not tried yet: rooms with bit 0x20000 take only option 2, rooms with 0x10000 refuse it. */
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
   match's entries, then sets the room's countdowns and goes on. Runs every frame until it is done. Name: worked out
   from what it does.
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
           second, else 3,600 at 60). Also a 1,800-frame countdown (unk13F4). */
        if (w->unk976 != 0) {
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

/* Screen step: the room's yes/no choice; with four members the answer is always yes. Confirm on yes goes to part 2;
   cancel puts the cursor on yes (or plays the refusal sound with four members). Sub-step 2 sends the match start. Runs
   every frame while the choice is up. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Room_StepStartChoice(NetF2Work *w) {
    func_005D2B90();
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
        if (input_pressed(0x20) != 0) {
            if (w->unk444 != 0) {
                w->step2 = 2;
                w->step3 = 0;
                w->unk445 = 1;
                w->unk45A = 0;
                request_bank12_sound_by_event(1);
            }
        } else if (input_pressed(0x10) != 0) {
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

/* Screen step: goes back from the room to the plaza (request 0x23) and follows the server's answer: 1 shows the plaza's
   screens again, 2 goes back to front-end mode 11. Name: worked out from what it does.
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
   and the match's entries. Name: worked out from what it does.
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
}
