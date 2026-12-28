/* FILE 2 ONLY | online > lobby > rooms and floors > room_page_f2.c */
/* NETWK.BIN, File 2: pages of the screens inside a plaza (the lobby server's top level, which holds lobbies): the
   plaza menu's runner and its first row (entering a lobby), the room page with the four slots' players, and the member
   page. Words: the "answer" functions run when the lobby server answers a request; each first checks that the screen
   still waits for that request (the awaited request number) and that the front end has not moved to screen 6 (the
   connection ending). A "widget" is one thing drawn on the screen with its own small task (NetWidget), run every
   frame. A message box (modal box) is a box the player must answer or close before going on; closing "box 0x4C"
   closes every box. Front end screens named here: 2 the plaza menu, 4 a joined room, 12 the room page where the four
   players of a match meet before it starts (the code calls it the annex). Positions are in screen dots; times in
   frames, 30 a second.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "netwk_f2.h"
#include "netwk_widget.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "capcom/lbnet_proto.h"
#include "netwk_f2_screens.h"
#include "online_lobby_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "lobby_rooms_and_floors_f2_decls.h"
#include "room_page_f2_decls.h"

void PlazaMenu_StepEnterFirstLobby(NetFrontWork *w);
void PlazaMenu_TakeLobbyEntryAnswer(NetResult res);
void MemberPage_Run(NetF2Work *);
void RoomPage_StepAskMembers();
void Annex_RequestMemberList(void (*)(NetResult));
void Annex_RequestPlayerCount(void (*)(NetResult));
void AnnexCount_OnResult(NetResult);
void MemberList_FillFromChat(NetF2Work *);
void Room_SubpageDispatcher(NetF2Work *w);
void RoomSlots_TakePlayers(NetResult res);

/* Goes back to the plaza menu at its step 3 (re-entering the lobby's levels, FrontEnd_RunFirstStep) and closes every
   message box; how 0 starts that step at its part 2, any other how at its start. It restarts the background exchange
   with the server and sets a background note to 2 (what 2 is is not known yet). The game runs it when a page inside
   the plaza closes (cancel on the plaza menu, FrontEnd_HandleRequests).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaMenu_Return(NetF2Work *work, s32 how) {
    work->unk1 = 0;
    work->step = 3;
    if (how == 0) {
        work->step2 = 0;
        work->step3 = 2;
    } else {
        work->step2 = 0;
        work->step3 = 0;
    }
    NetFront_ResetBackground(work);
    request_modal_close_by_id_or_all_marker(0x4C);
    work->unk45B = 2;
}

/* Runs the menu inside a plaza (choose a lobby, mail, friends, players, search), a frame at a time: 0 enter, 1 choose,
   2 act on the choice, 3 enter the lobby's levels again (FrontEnd_RunFirstStep; the player sees a short wait), 4 enter
   the first lobby. It also marks the screen as one with a pop-up menu (w->unk45A = 1). Runs every frame while the
   plaza menu is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaMenu_Run(NetF2Work *w) {
    w->unk45A = 1;
    switch (w->step) {
    case 0:
        PlazaMenu_StepEnter(w);
        break;
    case 1:
        PlazaMenu_StepChoose(w);
        break;
    case 2:
        PlazaMenu_TakeChoice(w);
        break;
    case 3:
        FrontEnd_RunFirstStep(w);
        break;
    case 4:
        PlazaMenu_StepEnterFirstLobby((NetFrontWork *)w);
        break;
    }
}

/* The answer callback of the plaza's request for its players (cnLBS_Read_PlazaJoinUser, plaza_select_f2.c): it does
   nothing with the answer. Name: worked out from what it does.
   Runs when the server answers that request.
   Games: File 2 only.
   Versions: Japanese. */
void unused_screen_check(void) {
    if (gNetFront[0] == 6) {
        return;
    }
}

/* Takes the server's answer to entering the plaza and lobby levels (awaited request 8): goes on to the next part of
   the step and notes the result for it (1 it worked, 2 it did not).
   Runs when the server answers Lobby_StepEnterLevels's request.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Levels_TakeEnterAnswer(NetResult res) {
    NetF2Work *w = (NetF2Work *)gNetFront;

    if (gNetFront[0] != 6 && w->request == 8) {
        w->request = 0;
        w->step3++;
        if (res.val == 0) {
            w->unk98F = 1;
        } else {
            w->unk98F = 2;
        }
    }
}

/* Menu row 0: asks the server to enter lobby 1, the plaza's first lobby (awaited request 5). It sends the request
   every frame while step2 is 0; nothing here moves step2 on, so it stays on sending until the answer
   (PlazaMenu_TakeLobbyEntryAnswer) changes the screen. Runs every frame while the player waits.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaMenu_StepEnterFirstLobby(NetFrontWork *w) {
    switch (w->step2) {
    case 0:
        gLobbyArea[0] = 1;
        start_request_timeout();
        w->awaitedRequest = 5;
        cnLBS_LobbyEntry((u16)cnLbc_CheckInFloorOrder(1), PlazaMenu_TakeLobbyEntryAnswer);
        break;
    case 1:
        wait_request_or_leave();
        break;
    }
}

/* Takes the server's answer to entering a lobby (awaited request 5): when it worked, opens its room list; when not,
   goes back to the plaza menu's start and closes every message box.
   Runs when the server answers PlazaMenu_StepEnterFirstLobby's request.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaMenu_TakeLobbyEntryAnswer(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 5) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            RoomList_Enter(0);
        } else {
            gNetFrontStep[0] = 0;
            gNetFrontStep2[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
    }
}

/* Widget task: places the left (index 0) or right panel (pictures 0x10B and 0x10C) at x 24 or 128, y 320 (dots); the
   left one shows only while no room is chosen. Runs every frame while the plaza menu's panels are up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Panel_Setup(NetWidget *w) {
    switch (w->step) {
    case 0:
        /* Step 0: switch it on, then go straight on to step 1. */
        w->step++;
        w->inUse = 1;
        w->drawn = 1;
    case 1:
        if (w->index == 0) {
            if (gLobbyFloor[0] != 0) {
                w->drawn = 0;
            } else {
                w->drawn = 1;
            }
            w->pic = 0x10B;
        } else {
            w->pic = 0x10C;
        }
        w->x = w->index * 0x68 + 0x18;
        w->y = 0x140;
        break;
    }
}

/* Takes the server's answer to leaving the room (awaited request 0x14, sent with Room_RequestLeave by Room_Enter and
   Room_StepMakeAndEnter): when it worked, goes on to the next part of the step; when not, the connection ends
   (screen 6 in its mode 4). The name is ours and older than this finding: the request is a leave, not a match entry.
   Runs when the server answers.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Match_TakeEntryAnswer(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 0x14) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep3[0]++;
        } else {
            enter_screen_mode(4);
        }
    }
}

/* Runs the room page (screen 12), a frame at a time, unless a request from the server or another player needs the
   screen first (FrontEnd_HandleRequests): its own page (0), the member page (1) or the user search (2). Then it sends
   the match data to the other players while a count in the front end's work says some is due (not 0). Runs every
   frame while the player is on the room page.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomScreen_Run(NetF2Work *w) {
    if (FrontEnd_HandleRequests(w) == 0) {
        switch ((s8)w->unk1) {
        case 0:
            Room_SubpageDispatcher(w);
            break;
        case 1:
            MemberPage_Run(w);
            break;
        case 2:
            if (UserSearch_Step(w) != 0) {
                UserSearch_Close(w, 1);
            }
            break;
        }
        if (FIELD(w, s16, 0x43A) != 0) {
            Room_SendMatchData((struct NetFrontWork *)w);
        }
    }
}

/* Runs the part of the room page it is on: 0 ask the server for its timing value and clear the four members' records,
   1 ask for the members, 2 fill in the player's own record, 3 the member screen, 4 show the
   closing message and leave the room (func_005B3B30). Runs every frame while the room page is up.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
void Room_SubpageDispatcher(NetF2Work *w) {
    switch (w->step) {
    case 0:
        Room_RequestTiming(w);
        break;
    case 1:
        RoomPage_StepAskMembers(w);
        break;
    case 2:
        Room_FillOwnRecord(w);
        break;
    case 3:
        Handoff_RunMemberScreen(w);
        break;
    case 4:
        func_005B3B30(w);
        break;
    }
}

/* The room page's second part: asks for the four slots' players and the player count, waits 16 frames (about half a
   second) and goes on to the next part. Runs every frame while it waits.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomPage_StepAskMembers(NetF2Work *w) {
    switch (w->step2) {
    case 0:
        Annex_RequestMemberList(RoomSlots_TakePlayers);
        Annex_RequestPlayerCount(AnnexCount_OnResult);
        w->step2++;
        w->countdown = 0x10;
        break;
    case 1:
        if (--w->countdown < 0) {
            w->step2++;
            w->countdown = 0;
        }
        break;
    case 2:
        w->step++;
        w->step2 = 0;
        break;
    }
}

/* Takes the server's list of the four slots' players: clears the room's member list, then for each slot reads the
   member into the front end's work and copies their name into that slot's character record in the match data (one
   record of 2,080 bytes per player); a record with a name is marked in use.
   Runs when the server answers RoomPage_StepAskMembers's request.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomSlots_TakePlayers(NetResult res) {
    s32 i;
    u8 *row;
    NetListedView *slot;

    if (gNetFront[0] != 6) {
        memset(gRoomMembers, 0, 0xEA0);
        if (res.val == 0) {
            row = (u8 *)(D_00313814[0] + F2_WEST(0xC3048, 0xC90D8));
            for (i = 0; i < 4; i++, row += F2_WEST(0x820, 0x830)) {
                /* Code note: the slot is reached by moving the whole view one record at a time, as the original
                   does; writing rec[i] gives different code. */
                slot = (NetListedView *)((u8 *)gNetFront + i * sizeof(NetRoomRec));
                Cnet_GetAnnexMember((u16)i, slot->rec[0].name, slot->rec[0].unk288, slot->rec[0].info);
                memset(row, 0, F2_WEST(0x820, 0x830));
#if defined(NETFRONT_REGIONAL)
                strcpy((char *)row + 0x14, slot->rec[0].name);
                strcpy((char *)row + 4, slot->rec[0].unk288);
#else
                strcpy((char *)row + 4, slot->rec[0].name);
#endif
                if ((s8)row[4] != 0) {
                    row[0] = 1;
                    row[1] = 1;
                }
            }
        }
    }
}

/* Widget task: places the member list's cursor mark (channel 0) or its scroll bar (any other channel), at places from
   a small table of the main program. The bar is 160 dots long when the list fits (under 10 lines), else 160 times 9
   over the line count (at least 2), and moves down 188 dots less its length over the lines past the ninth. The bar also
   gets flag 0x200 (its use here is not known yet). Runs every frame while the member list is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomSlots_DrawMark(NetWidget *w) {
    s32 count;
    s32 over;
    f32 length;
    f32 step;

    w->x = D_0024AA10[w->channel][0];
    w->y = D_0024AA10[w->channel][1];
    if (w->channel != 0) {
        w->flags |= 0x200;
        w->unk3C = D_0024AA18;
        count = gMemberLineCount[0];
        length = (s32)(160.0f * (count < 10 ? 1.0f : 9.0f / count));
        over = count - 9;
        if (over <= 0) {
            step = 0.0f;
        } else {
            step = (188.0f - length) / over;
        }
        w->y = (s16)(step * D_0062EBAE[0]) + 0x90;
        w->unk3E = length;
        if (w->unk3E < 2) {
            w->unk3E = 2;
        }
    }
}

/* Widget task: picks the label picture of the chosen room's entry: for a scenario entry (kind 0), the picture from a
   table of label pictures, by the entry's id and its variant (sub, 0 to 4); otherwise picture 0xCD. It also sets its
   place (x 49 to 62, y 229, in dots). Runs every frame while the room's details show (RoomDetail_Build makes it).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomIcon_SetLabel(NetWidget *w) {
    NetMiniData *s = (NetMiniData *)(gScreenWorkMem[0] + F2_REG(0xC9180, 0xCF280, 0xCF5C0));
    s16 msg;

    switch (w->step) {
    case 0:
        /* Step 0: switch it on, then go straight on to step 1. */
        w->step++;
        w->drawn = 1;
        w->index = 0;
    case 1:
        if (s->kind == 0) {
            msg = f2_D_005E88B0[s->sub + s->id * 5];
            switch (s->id) {
            case 0:
            case 1:
            case 3:
            case 4:
            case 5:
            case 6:
                w->x = 0x35;
                break;
            case 2:
                if (s->sub == 2) {
                    w->x = 0x3A;
                } else {
                    w->x = 0x35;
                }
                break;
            case 7:
                if (s->sub == 2) {
                    w->x = 0x31;
                } else {
                    w->x = 0x35;
                }
                break;
            }
        } else {
            msg = 0xCD;
            w->x = 0x3E;
        }
        w->y = 0xE5;
        w->pic = msg;
        break;
    }
}

/* Makes the member page the screen's page, from its first step. Name: worked out from what it does.
   Runs when the player picks the member page on the pop-up menu.
   Games: File 2 only.
   Versions: Japanese. */
void MemberPage_Open(NetF2Work *work) {
    work->unk1 = 1;
    work->step = 0;
    work->step2 = 0;
    work->step3 = 0;
    work->step4 = 0;
}

/* Runs the member page: step 0 fills the list from the chat's members; step 1 runs it until the player closes it
   (MemberPage_AddFriends answers 0), then goes back to the page it came from: from the room page (screen 12) to its
   step 3 with the cursor at the top; from a joined room (screen 4) to its step 0, part 6; from the plaza menu to its
   step 4 (enter the first lobby) when that mark is set, else its step 0. Runs every frame while the member page is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void MemberPage_Run(NetF2Work *w) {
    switch (w->step) {
    case 0:
        w->step = 1;
        MemberList_FillFromChat(w);
        break;
    case 1:
        if (MemberPage_AddFriends() == 0) {
            w->unk1 = 0;
            if ((s8)w->unk0 == 0xC) {
                w->step = 3;
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
                w->menuCursor = 0;
                w->unk900 = w->unk44C;
                w->keptCursor = 0;
                clear_overlay_callback_pool();
            } else if ((s8)w->unk0 == 4) {
                w->step = 0;
                w->step2 = 6;
                w->step3 = 0;
                w->step4 = 0;
            } else {
                if ((s8)w->unk1043[0] != 0) {
                    w->step = 4;
                } else {
                    w->step = 0;
                }
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
            }
        }
        break;
    }
}

/* Takes one off the player's tries left for a plaza's play limit (some plazas limit how many games a player may
   start there). The game remembers one limit and its tries left in two bytes of the main program; when the current
   lobby's limit differs from the one remembered, it first takes the new limit and its tries. Does nothing when there
   is no limit. The game runs it when a match starts from the lobby (start_game_from_lobby).
   Name: worked out from what it does.

   Code note: the remembered bytes are read as (u8) of a signed array, as the original's code needs.

   Games: File 2 only.
   Versions: Japanese. */
void use_one_try(void) {
    if (D_0062E6D4[0] != 0) {
        if ((u8)D_003131A0[0] != (D_0062E6D4[0] & 0xFF)) {
            D_003131A0[0] = D_0062E6D4[0];
            D_003131A0[1] = D_0062E6D5[0];
        }
        D_003131A0[1] = (u8)D_003131A0[1] - 1;
    }
}
