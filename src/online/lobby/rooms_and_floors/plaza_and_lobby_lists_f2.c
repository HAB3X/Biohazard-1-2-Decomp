/* FILE 2 ONLY | online > lobby > rooms and floors > plaza_and_lobby_lists_f2.c */
/* NETWK.BIN, File 2 (the online part of the game): the plaza and lobby lists. The lobby server has three levels: plazas
   (the top level), the lobbies inside a plaza, and the rooms inside a lobby where players gather for a game. These
   functions ask the server for each list, take its answers (callbacks the network library runs when an answer comes;
   res.val 0 is "worked"), let you move the cursor, and enter what you picked. They run from the online front end, whose
   screen is gNetFront[0] (2 the plaza screen, 0xE the lobby list; 6 is leaving, when answers are ignored) with
   gNetFrontStep2 to Step4 as its steps. gNetFrontAwaitedRequest says which answer the screen waits for.
   Games: File 2 only.
   Versions: Japanese. */
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_f2_screens.h"
#include "online_lobby_menus_decls.h"
#include "lobby_rooms_and_floors_f2_decls.h"
#include "plaza_and_lobby_lists_f2_decls.h"

void PlazaList_Step();
void PlazaList_StepRequest();
void Lbs_StartPlazaBurst(s32, s32, void *);
void PlazaList_TakeAnswer(NetResult res);
void Lobby_ReadPlazaJoinedUsers(u16, u16 *);
void Cnet_GetPlazaName(u16, u8 *);
void Cnet_GetPlazaExplanation(u16, u8 *);
void Cnet_GetLobbyStatus(u16, u8 *);
void Lobby_ReadLobbyJoinedUsers(u16, u16 *);
void Cnet_GetLobbyExplanation(u16, u8 *);
void draw_tagged_text_default_font(f32, f32, f32, u8 *);
void Cnet_GetLobbyName(u16, u8 *);
void Lobby_TakeEnterAnswer(NetResult res);
void reset_to_frontend_mode_11(NetF2Work *);
void RoomList_Open(NetF2Work *w);
void QuickEntry_PickRoom(NetF2Work *w);
void Room_StepMakeAndEnter(NetF2Work *w);

/* Goes to the plaza list's "enter the chosen plaza" step with plaza cls chosen, and closes the on-screen keyboard.
   Runs when the player comes back to the plaza list after a game (complete_handoff_exit).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaList_Open(NetF2Work *w, u8 cls) {
    w->unk0 = 1;
    w->step = 3;
    w->step2 = 0;
    w->step3 = 0;
    ClassInfo_by39[0] = cls;
    SoftKeyboard_exit();
}

/* Runs one frame of the plaza list (PlazaList_Step). Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaList_RunStep(s32 arg0) {
    PlazaList_Step(arg0);
}

/* Runs one frame of the plaza list, by its step: 0 ask the server, 1 choose, 2 enter a lobby, 3 enter the chosen plaza.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaList_Step(NetF2Work *w) {
    switch (w->step) {
    case 0:
        PlazaList_StepRequest(w);
        break;
    case 1:
        PlazaList_StepChoose(w);
        break;
    case 2:
        Lobby_StepEnter(w);
        break;
    case 3:
        PlazaList_StepEnterChosen(w);
        break;
    }
}

/* The plaza list's first step: empties the plaza, lobby and room lists and asks the server for the plazas (up to 15).
   Runs every frame of that step, when the plaza list opens.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaList_StepRequest(NetFrontWork *w) {
    s32 i;

    switch (w->step2) {
    case 0:
        /* Step 0: clear the lists (keeping the plaza you came from as the cursor's place), fade in over 10 frames, and
           start the small looping movie and lobby music 3. */
        Lb_mix_init_member();
        fade_screen_in(0, 0xA);
        clear_overlay_callback_pool();
        memset(w->unk8D0, 0, sizeof(w->unk8D0));
        w->unk8D0[7] = ClassInfo_by39[0] - 1;
        if ((s8)w->unk8D0[7] <= 0) {
            w->unk8D0[7] = 0;
        }
        ClassInfo_by39[0] = 0;
        gLobbyArea[0] = 0;
        gLobbyFloor[0] = 0;
        memset(f2_D_0062CAE0, 0, 10 * sizeof(NetPlazaInfo));
        memset(gLobbyRecords, 0, 0x1464);
        for (i = 9; i >= 0; i--) {
            ((NetPlazaInfo *)f2_D_0062CAE0)[i].status = 0;
        }
        w->step2++;
        Movie_PlaySmallLoop();
        start_music_if_idle(3);
        w->unk962 = 0;
        break;
    case 1:
        /* Step 1: ask the server for the plazas; PlazaList_TakeAnswer takes the answer. */
        start_request_timeout();
        w->awaitedRequest = 3;
        Lbs_StartPlazaBurst(0, 0xF, PlazaList_TakeAnswer);
        w->step2++;
        break;
    case 2:
        /* Step 2: wait for the answer, or leave when the wait runs out. */
        wait_request_or_leave();
        break;
    case 3:
        /* Step 3: on to choosing (step 1). */
        w->step = 1;
        w->step2 = 0;
        w->step3 = 0;
        break;
    }
}

/* Takes the server's answer with the plazas: numbers each plaza from 1 and reads its status, player count, name and
   explanation into gPlazaInfo, then moves the screen's step on. When the server refuses, it keeps the server's message
   to show (Step3 1). Answer 2 (not done yet) is ignored. Name: worked out from what it does.
   Runs when the server answers.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaList_TakeAnswer(NetResult res) {
    s32 i;
    NetPlazaInfo *plaza;

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 3 && res.val != 2) {
        if (res.val == 0) {
            Cnet_GetPlazaCountF2(D_0062D87A);
            for (i = 0; i < D_0062D87A[0]; i++) {
                plaza = &gPlazaInfo[i];
                plaza->number = i + 1;
                cnLBS_Get_PlazaStatus((u16)(i + 1), &plaza->status);
                Lobby_ReadPlazaJoinedUsers(i + 1, &plaza->joined);
                Cnet_GetPlazaName(i + 1, plaza->name);
                Cnet_GetPlazaExplanation(i + 1, plaza->explain);
            }
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        } else {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0] = 1;
            gNetFrontStep2[0]++;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* Takes the server's answer to entering a plaza: goes on to the lobby list (init_dir3_room_frontend), or, when refused,
   keeps the server's message and goes to step 6 to show it. Name: worked out from what it does.
   Runs when the server answers.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaList_TakeEntryAnswer(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 1) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            init_dir3_room_frontend();
        } else {
            gNetFrontStep2[0] = 6;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
            gNetFrontSubStep[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* Takes the server's answer with the lobbies: numbers each lobby from 1 and reads its status, player count and
   explanation into gLobbyRecords, then moves the screen's step on. When the server refuses, it keeps the server's
   message. LobbyList_TakeAnswer is the same but reads the names instead of the explanations. Name: worked out from what
   it does.
   Runs when the server answers.
   Games: File 2 only.
   Versions: Japanese. */
void LobbyList_TakeAnswerTexts(NetResult res) {
    s32 i;
    NetPlazaInfo *lobby;

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 7 && res.val != 2) {
        if (res.val == 0) {
            Lbs_GetLobbyCount(gLobbyCount);
            for (i = 0; i < gLobbyCount[0]; i++) {
                lobby = &gLobbyRecords[i];
                lobby->number = i + 1;
                Cnet_GetLobbyStatus(i + 1, &lobby->status);
                Lobby_ReadLobbyJoinedUsers(i + 1, &lobby->joined);
                Cnet_GetLobbyExplanation(i + 1, lobby->explain);
            }
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        } else {
            gNetFrontAwaitedRequest[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        }
    }
}

/* Goes to the personal data screen (front end screen 7, where you edit your own details), at its first step. Name:
   worked out from what it does.
   Runs when the player picks personal data on the plaza menu.
   Games: File 2 only.
   Versions: Japanese. */
void PersonalData_Open(NetF2Work *work) {
    work->unk0 = 7;
    work->unk1 = 0;
    work->step = 0;
    work->step2 = 0;
    work->step3 = 0;
    work->step4 = 0;
}

/* Goes back to the plaza screen (front end screen 2) with the cursor on the plaza you were in (D_0062EE36), fading in
   over 10 frames (a third of a second) with lobby music 3. Name: worked out from what it does.
   Runs when the player leaves the personal data screen.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaScreen_Open(void) {
    D_0062E231[0] = 0;
    gNetFrontStep[0] = 0;
    gNetFront[0] = 2;
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    gLobbySelection.m.unk7 = D_0062EE36[0];
    fade_screen_in(0, 0xA);
    start_music_if_idle(3);
}

/* Draws the explanation of the plaza the cursor is on, at 40, 350 on the screen (dots); the plaza screen's widget runs
   it each frame. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaExplain_Draw(NetWidget *w) {
    w->pic = 0x136;
    draw_tagged_text_default_font(40.0f, 350.0f, 0.0f, gPlazaInfo[gLobbySelection.m.unk7].explain);
}

/* Puts the plaza screen (front end screen 2) back to its first step: resets the background and empties the lobby list
   and the cursor's choices. Name: worked out from what it does.
   Runs when the player follows another user to their plaza (Lobby_LeaveForChosen).
   Games: File 2 only.
   Versions: Japanese. */
void PlazaList_Restart(void) {
    D_0062E231[0] = 0;
    gNetFrontStep[0] = 0;
    gNetFront[0] = 2;
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground(gNetFront);
    gLobbyArea[0] = 0;
    gLobbyFloor[0] = 0;
    memset(gLobbyRecords, 0, 0x1464);
    memset((s32 *)&gLobbySelection, 0, 0x20);
}

/* Takes the server's answer with the lobbies: numbers each lobby from 1 and reads its status, player count and name
   into gLobbyRecords, then moves the screen's step on. When the server refuses, it keeps the server's message. Name:
   worked out from what it does.
   Runs when the server answers.
   Games: File 2 only.
   Versions: Japanese. */
void LobbyList_TakeAnswer(NetResult res) {
    s32 i;
    NetPlazaInfo *lobby;

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 7 && res.val != 2) {
        if (res.val == 0) {
            Lbs_GetLobbyCount(gLobbyCount);
            for (i = 0; i < gLobbyCount[0]; i++) {
                lobby = &gLobbyRecords[i];
                lobby->number = i + 1;
                Cnet_GetLobbyStatus(i + 1, &lobby->status);
                Lobby_ReadLobbyJoinedUsers(i + 1, &lobby->joined);
                Cnet_GetLobbyName(i + 1, lobby->name);
            }
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        } else {
            gNetFrontAwaitedRequest[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        }
    }
}

/* The plaza menu's cursor, once a frame while the chat line is closed: moves the cursor through the lobby rows (up to
   six) and the five entries beside them. Confirm picks the entry (a lobby row with no scenario set buzzes instead), and
   cancel goes back. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaMenu_StepChoose(NetF2Work *w) {
    s32 rows;
    s32 c;

    softkbd_try_open();
    if (run_chat_line() == 0) {
        w->unk98A = 1;
        rows = gLobbyCount[0];
        if (rows > 6) {
            rows = 6;
        }
        /* Confirm (0x20): pick, with the confirm sound. */
        if (input_pressed(0x20) != 0) {
            c = w->menuCursor;
            if (c > 0 && c < rows && (gLobbyRowScenarios[c] == 0xFF || gLobbyRowScenarios[c] == 0)) {
                request_bank12_sound_by_event(5);
                return;
            }
            w->step = 2;
            w->step2 = 0;
            w->unk98A = 0;
            request_bank12_sound_by_event(1);
        } else if (input_pressed(0x10) != 0) {
            /* Cancel (0x10): back, with the cancel sound. */
            request_bank12_sound_by_event(2);
            PlazaMenu_Return(w, 0);
        } else if (w->menuCursor >= 0 && w->menuCursor < rows) {
            /* On a lobby row: one pair of direction buttons (0x40004 back, 0x80008 on) moves through the rows; the
               first row stops it. */
            if (input_pressed(0x40004) != 0) {
                if (w->menuCursor == 0) {
                    w->menuCursor = 0;
                } else {
                    w->menuCursor--;
                    request_bank12_sound_by_event(0);
                }
            } else if (input_pressed(0x80008) != 0) {
                w->menuCursor++;
                request_bank12_sound_by_event(0);
            }
        } else if (w->menuCursor >= rows + 1 && w->menuCursor <= rows + 5) {
            /* On an entry: the other pair (0x10001 on, 0x20002 back) moves through the five entries; the last one stops
               it. */
            if (input_pressed(0x10001) != 0) {
                if (w->menuCursor == rows + 5) {
                    w->menuCursor = rows + 5;
                } else {
                    w->menuCursor++;
                    request_bank12_sound_by_event(0);
                }
            } else if (input_pressed(0x20002) != 0) {
                w->menuCursor--;
                request_bank12_sound_by_event(0);
            }
        } else if (input_pressed(0x40004) != 0) {
            /* Between the two (the cursor on row number rows): each button moves it onto a row or the first entry. */
            w->menuCursor--;
            request_bank12_sound_by_event(0);
        } else if (input_pressed(0x80008) != 0) {
            w->menuCursor = rows;
        } else if (input_pressed(0x10001) != 0) {
            w->menuCursor = rows + 1;
            request_bank12_sound_by_event(0);
        } else if (input_pressed(0x20002) != 0) {
            w->menuCursor = rows;
        }
    }
}

/* Counts a short wait down (d->timer, in frames), then leaves for the list the user you are joining needs: the plaza
   list, or the room list of that user's lobby. Name: worked out from what it does.
   Runs every frame of that wait, while the player follows another user.
   Games: File 2 only.
   Versions: Japanese. */
void Lobby_LeaveForChosen(NetF2Work *w, NetF2Dialog *d) {
    d->timer--;
    if (d->timer <= 0) {
        Lb_mix_init_member();
        if (w->cur.area > 1) {
            w->cur.area = 0;
            PlazaList_Restart();
        } else if (w->cur.area == 0) {
            PlazaList_Restart();
        } else {
            RoomList_Enter(w->cur.floor);
        }
    }
}

/* Enters the plaza of the user you are joining (and their lobby, when they are in one) by asking the server; with no
   plaza known it goes back to the front end's menu (mode 11). Lobby_TakeEnterAnswer takes the answer. Name: worked out
   from what it does.
   Runs while the player follows another user (JoinFound_StepCheckEntry).
   Games: File 2 only.
   Versions: Japanese. */
void Lobby_EnterChosenClass(NetF2Work *w) {
    w->unk1044 = 0;
    FIELD(w, s8, 0x9A1) = -1;
    if (w->cur.cls == 0) {
        reset_to_frontend_mode_11(w);
        return;
    }
    start_request_timeout();
    w->request = 0x1F;
    if (w->cur.area > 1) {
        LobbyReq_EnterLevels(w->cur.cls, 0, 0, Lobby_TakeEnterAnswer);
    } else {
        LobbyReq_EnterLevels(w->cur.cls, w->cur.area, 0, Lobby_TakeEnterAnswer);
    }
}

/* Takes the server's answer to entering the joined user's plaza and lobby: on success it keeps the three levels entered
   (D_0062EE34 becomes 2); when refused it keeps the server's message (D_0062EE34 becomes 1). Name: worked out from what
   it does.
   Runs when the server answers.
   Games: File 2 only.
   Versions: Japanese. */
void Lobby_TakeEnterAnswer(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 0x1F) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            D_0062EE34[0] = 2;
            ClassInfo_by39[0] = D_0062EE38[0];
            gLobbyArea[0] = D_0062EE3A[0];
            gLobbyFloor[0] = D_0062EE3C[0];
        } else {
            D_0062EE34[0] = 1;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* Goes to the lobby list screen (front end screen 0xE) at its first step, resets the background and builds the
   character choices. Name: worked out from what it does.
   Runs when the player picks the lobby list on the plaza menu.
   Games: File 2 only.
   Versions: Japanese. */
void LobbyListScreen_Open(NetF2Work *w) {
    D_0062E231[0] = 0;
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFront[0] = 0xE;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground(gNetFront);
    gLobbyArea[0] = 0;
    gLobbyFloor[0] = 0;
    CharChoice_Build((u8 *)w);
}

/* Asks the server to enter the lobby you picked, then waits for the answer (LobbyEnter_TakeAnswerF2). It also starts a
   limit of 0x708 frames (1,800 frames: 1 minute) for the room search that follows (room_steps_f2.c). Name: worked out
   from what it does.
   Runs every frame of that step, when the game looks for a room for the player by itself.
   Games: File 2 only.
   Versions: Japanese. */
void Room_StepEnterPickedLobby(NetF2Work *w) {
    switch (w->step2) {
    case 0:
        gLobbyArea[0] = w->picks + 1;
        start_request_timeout();
        w->request = 5;
        cnLBS_LobbyEntry((u16)cnLbc_CheckInFloorOrder(1), LobbyEnter_TakeAnswerF2);
        w->step2++;
        w->unk4AF = 0;
        w->unk998 = 0x708;
        w->unk1045 = 0;
        break;
    case 1:
        wait_request_or_leave();
        break;
    }
}

/* Runs the room screen's step: 0 the room list, 1 quick pick (the game picks a room for you), 2 make a room and enter
   it, 3 quick pick's own new room, 4 a notice, then back to the menu. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomEntry_Run(NetF2Work *w) {
    switch (w->step2) {
    case 0:
        RoomList_Open(w);
        break;
    case 1:
        QuickEntry_PickRoom(w);
        break;
    case 2:
        Room_StepMakeAndEnter(w);
        break;
    case 3:
        QuickEntry_MakeRoom((u8 *)w);
        break;
    case 4:
        show_notice_then_return_to_menu(w);
        break;
    }
}

/* Asks the server for the lobby's thirty rooms and waits for them (PlazaList_OnResult takes the answer). Name: worked
   out from what it does.
   Runs every frame while the room list is fetched (RoomEntry_Run).
   Games: File 2 only.
   Versions: Japanese. */
void RoomList_Open(NetF2Work *w) {
    s32 i;

    switch (w->step3) {
    case 0:
        w->step3++;
        w->unk446[3] = 0;
        w->unk446[2] = 0;
        w->unk45A = 0;
        w->unk976 = 0;
        break;
    case 1:
        /* Step 1: empty the thirty room records, number them 1 to 30 and send the request. */
        w->step3++;
        memset(PlazaInfo, 0, 0x28C8);
        memset(w->unk9A4, 0, 0x1E);
        for (i = 29; i >= 0; i--) {
            PlazaInfo[i].number = i + 1;
        }
        start_request_timeout();
        w->request = 9;
        cnLBS_Read_RoomAllocation(0, 0xB7, PlazaList_OnResult);
        break;
    case 2:
        wait_request_or_leave();
        break;
    }
}
