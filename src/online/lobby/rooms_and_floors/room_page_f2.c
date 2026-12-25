/* FILE 2 ONLY | online > lobby > rooms and floors > room_page_f2.c */
/* NETWK.BIN, File 2: pages of the screens inside a plaza (an online area that holds lobbies): the plaza menu's runner
   and its first row (entering a lobby), the room page with the four slots' players, and the member page. Words: the
   "answer" functions are called back when the lobby server answers a request; each first checks that the screen still
   waits for that request (gNetFrontAwaitedRequest) and that the front end has not moved to screen 6. A "widget" is one
   thing drawn on the screen with its own small task (NetWidget), run every frame. Positions are in screen pixels; times
   in frames.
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

/* Goes back to the plaza menu (screen step 3) and closes modal box 0x4C; how 0 goes back to its sub-step 2, any other
   how to its start. The game runs it when a page inside the plaza closes. Name: worked out from what it does.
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
   2 act on the choice, 3 the front end's first step, 4 enter the first lobby. Runs every frame while the plaza menu is
   up. Name: worked out from what it does.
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

/* Takes the server's answer to entering the plaza and lobby levels (request 8): goes on to the next sub-step, with
   unk98F 1 on success, 2 on failure. Name: worked out from what it does.
   Runs when the server answers.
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

/* Menu row 0: asks the server to enter the first lobby of floor 1 (request 5) and waits for the answer. Runs every
   frame while it waits. Name: worked out from what it does.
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

/* Takes the server's answer to entering a lobby (request 5): success opens its room list; failure goes back to the
   menu's start and closes modal box 0x4C. Name: worked out from what it does.
   Runs when the server answers.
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

/* Widget task: places the left (index 0) or right panel (pictures 0x10B and 0x10C) at x 24 or 128, y 320; the left one
   shows only on floor 0. Runs every frame while the panels are up. Name: worked out from what it does.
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

/* Takes the server's answer to entering the match (request 0x14): success goes on to the next sub-step; failure shows
   screen mode 4. Name: worked out from what it does.

   match: goes on, or shows the failure.

   Runs when the server answers.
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

/* Runs the room screen, a frame at a time, unless FrontEnd_HandleRequests started something: its sub-page (0), the
   member page (1) or the user search (2). Then it sends the match data when it is due (the s16 at 0x43A is not 0). Runs
   every frame while the player is in a room. Name: worked out from what it does.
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

/* Runs the part of the room page it is on: 0 ask for the timing, 1 ask for the members, 2 fill in the player's own
   record, 3 the member screen, 4 func_005B3B30. Runs every frame while the room page is up. Name: worked out from what
   it does (first given by the PAL server project's labels).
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

/* The room page's second part: asks for the four slots' players and the player count, waits 16 frames and goes on to
   the next part. Runs every frame while it waits. Name: worked out from what it does.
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

/* Takes the server's list of the four slots' players: clears the member list (0xEA0 bytes), then for each slot reads
   the member and copies their name into the slot's row (0x820 bytes a row); a row with a name is marked in use. The
   answer to RoomPage_StepAskMembers's request. Name: worked out from what it does.
   Runs when the server answers.
   Games: File 2 only.
   Versions: Japanese. */
void RoomSlots_TakePlayers(NetResult res) {
    s32 i;
    u8 *row;
    NetListedView *slot;

    if (gNetFront[0] != 6) {
        memset(gRoomMembers, 0, 0xEA0);
        if (res.val == 0) {
            row = (u8 *)(D_00313814[0] + 0xC3048);
            for (i = 0; i < 4; i++, row += 0x820) {
                /* match: the view is moved by a record, so that each member keeps its whole offset; rec[i] adds rec's
                   offset first */
                slot = (NetListedView *)((u8 *)gNetFront + i * sizeof(NetRoomRec));
                Cnet_GetAnnexMember((u16)i, slot->rec[0].name, slot->rec[0].unk288, slot->rec[0].info);
                memset(row, 0, 0x820);
                strcpy((char *)row + 4, slot->rec[0].name);
                if ((s8)row[4] != 0) {
                    row[0] = 1;
                    row[1] = 1;
                }
            }
        }
    }
}

/* Widget task: places the member list's cursor mark (channel 0) or its scroll bar (any other channel), from D_0024AA10.
   The bar is 160 pixels long when the list fits (under 10 lines), else 160 times 9 over the line count (at least 2),
   and moves down 188 pixels less its length over the lines past the ninth. Runs every frame while the list is up. Name:
   worked out from what it does.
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

/* Widget task: picks the label picture for the chosen room's scenario (from f2_D_005E88B0, by scenario and sub) or rule
   (picture 0xCD), and its place (x 49 to 62, y 229). Runs every frame while the room's details show. Name: worked out
   from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomIcon_SetLabel(NetWidget *w) {
    NetMiniData *s = (NetMiniData *)(gScreenWorkMem[0] + 0xC9180);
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

/* Runs the member page: step 0 fills the list from the chat's members; step 1 runs it until it closes, then goes back
   to the page it came from (the room's step 3 from screen 0xC, the plaza's sub-step 6 from screen 4, else step 4 or 0).
   Runs every frame while the member page is up. Name: worked out from what it does.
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
                w->unk901 = 0;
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

/* Takes one off the tries left to enter a limited lobby (D_003131A0[1]); when the lobby's limit (D_0062E6D4) has
   changed, it first takes that lobby's limit and tries. The game runs it when a match starts from the lobby
   (start_game_from_lobby). Name: worked out from what it does.

   match: D_003131A0 is read as (u8) of an s8 array; with a u8 array mwcc keeps the first load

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
