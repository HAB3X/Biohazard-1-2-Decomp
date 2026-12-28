/* FILE 2 ONLY | online > lobby > rooms and floors > plaza_and_lobby_lists_f2.c */
/* NETWK.BIN, File 2 (the online part of the game): the plaza and lobby lists. The lobby server has three levels: plazas
   (the top level; File 2's screens call them "areas"), the lobbies inside a plaza, and the online rooms inside a lobby
   where players gather for a game (docs/GLOSSARY.md). These functions ask the server for each list, take its answers
   and let the player choose.
   Words used below:
   - an answer function is one the network code runs when the server's answer comes in; its result is 0 when the
     request worked, 2 while the answer is not complete yet, anything else when the server refused;
   - the front end's screen number (gNetFront[0]) says which online screen is up: 1 the plaza list, 2 the plaza menu
     (one plaza's lobbies), 3 the room list, 6 the connection ending (answers are then ignored), 7 personal data, 14 the
     automatic room choice. Each screen counts its progress in four step numbers (step, step2, step3, step4);
   - the awaited request (gNetFrontAwaitedRequest) is the number of the server answer the screen waits for; an answer
     with any other number is ignored;
   - the chosen places: the plaza, lobby and room the player chose are kept in three bytes (ClassInfo_by39, gLobbyArea
     and gLobbyFloor; 0 is none).
   Frames: the online screens run at 30 frames a second.
   Games: File 2 only.
   Versions: Japanese. */
#include "menu_ver.h"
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

/* Opens the plaza list (screen 1) at its "enter the chosen plaza" step, with cls (the plaza the player came back to,
   counted from 1) as the chosen plaza, and closes the on-screen keyboard. Runs when the player comes back to the
   lobby after a game (complete_handoff_exit); the player sees the plaza list re-enter that plaza.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaList_Open(NetF2Work *w, u8 cls) {
    /* Screen 1 (the plaza list), its step 3 (enter the chosen plaza). */
    w->unk0 = 1;
    w->step = 3;
    w->step2 = 0;
    w->step3 = 0;
    ClassInfo_by39[0] = cls;
    SoftKeyboard_exit();
}

/* Runs one frame of the plaza list by passing it to PlazaList_Step. The front end runs it every frame while screen 1
   (the plaza list) is up. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaList_RunStep(s32 arg0) {
    PlazaList_Step(arg0);
}

/* Runs one frame of the plaza list, by its step: 0 ask the server for the plazas, 1 the player chooses one, 2 enter a
   lobby, 3 enter the plaza already chosen. Runs every frame while the plaza list is on screen.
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
#if defined(NETFRONT_REGIONAL)
    {

        ListRefresh_Take(w, 0);      /* the US and PAL discs' list refresh timer */
    }
#endif
}

/* The plaza list's first step: empties the plaza and lobby records and the chosen plaza, lobby and room, then asks the
   server for four things about every plaza: its player count, status, name and explanation (0xF, one bit for each).
   Runs every frame of that step, when the plaza list opens; the player sees the screen fade in with its music.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaList_StepRequest(NetFrontWork *w) {
    s32 i;

    switch (w->step2) {
    case 0:
        /* Step 0: clear the records (the cursor starts on the plaza you came from), fade in over 10 frames (a third
           of a second), and start the small looping movie and song 3 of the sound archive (the lobby's song). The
           last line clears a work byte whose use is not known yet. */
        Lb_mix_init_member();
        fade_screen_in(0, 0xA);
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
        ListRefresh_Start(w, 0);
#endif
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
        memset(gLobbyRecords, 0, F2_WEST(0x1464, 0x828));
        for (i = 9; i >= 0; i--) {
            ((NetPlazaInfo *)f2_D_0062CAE0)[i].status = 0;
        }
        w->step2++;
        Movie_PlaySmallLoop();
        start_music_if_idle(3);
        w->unk962 = 0;
        break;
    case 1:
        /* Step 1: ask the server for the plazas (awaited request 3); PlazaList_TakeAnswer takes the answer. */
        start_request_timeout();
        w->awaitedRequest = 3;
        Lbs_StartPlazaBurst(0, 0xF, PlazaList_TakeAnswer);
        w->step2++;
        break;
    case 2:
        /* Step 2: wait for the answer; with none in 2 minutes the connection ends. */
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

/* Takes the server's answer with the plazas: numbers each plaza from 1 and copies its status, player count, name and
   explanation into the game's plaza records, then moves the screen's step on. When the server refuses, it keeps the
   server's message and sets step3 to 1. A result of 2 (not complete yet) is ignored.
   Runs when the server answers the plaza list's request (PlazaList_StepRequest, PlazaList_StepEnterChosen).
   @bug: PlazaList_StepEnterChosen's next step runs PlazaList_CheckEntry, which reads step3 as its own step, so after
   a refusal it starts at its "switch to the hard disk?" question. PlazaList_StepRequest clears step3, so it is safe.
   Name: worked out from what it does.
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

/* Takes the server's answer to entering a plaza: when it worked, opens the plaza menu, the screen with that plaza's
   lobbies (init_dir3_room_frontend); when refused, keeps the server's message and goes to step 6, which shows the
   message in a box until the player presses a button.
   Runs when the server answers (PlazaList_StepChoose, PlazaList_StepEnterChosen).
   Name: worked out from what it does.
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

/* Takes the server's answer with the lobbies: numbers each lobby from 1 and copies its status, player count and
   explanation into the game's lobby records, then moves the screen's step on. When the server refuses, it keeps the
   server's message. LobbyList_TakeAnswer is the same but copies the names instead of the explanations.
   Runs when the server answers Lobby_StepEnter's request for the lobby list.
   Name: worked out from what it does.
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

/* Goes to the personal data screen (front end screen 7, where you edit your own details), at its first step.
   Runs when the player picks personal data on the plaza menu.
   Name: worked out from what it does.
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

/* Goes back to the plaza menu (front end screen 2) with the cursor on a saved row (a byte next to the user search's
   results; what writes it is not found yet), fading in over 10 frames (a third of a second), with song 3 of the sound
   archive (the lobby's song) if no song is playing.
   Runs when the player leaves the personal data screen.
   Name: worked out from what it does.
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

/* Draws the explanation of the plaza the cursor is on, at 40, 350 on the screen (in dots from the top left), and sets
   the widget's picture to number 310 (0x136) of the lobby's pictures. The plaza list's widget runs it every frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaExplain_Draw(NetWidget *w) {
    w->pic = 0x136;
    draw_tagged_text_default_font(40.0f, 350.0f, 0.0f, gPlazaInfo[gLobbySelection.m.unk7].explain);
}

/* Puts the plaza menu (front end screen 2) back to its first step: restarts the background exchange with the server
   and empties the chosen lobby and room, the lobby records and the cursor's choices.
   Runs when the player follows another user to their plaza (Lobby_LeaveForChosen).
   Name: worked out from what it does.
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
    memset(gLobbyRecords, 0, F2_WEST(0x1464, 0x828));
    memset((s32 *)&gLobbySelection, 0, 0x20);
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
    ListRefresh_Start(gNetFront, 1);
#endif
}

/* Takes the server's answer with the lobbies: numbers each lobby from 1 and copies its status, player count and name
   into the game's lobby records, then moves the screen's step on. When the server refuses, it keeps the server's
   message.
   Runs when the server answers the plaza menu's request for its lobbies (PlazaMenu_StepEnter).
   Name: worked out from what it does.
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

/* The plaza menu's cursor. Runs every frame while the player chooses on the plaza menu; it does nothing while the
   chat line is in use (run_chat_line answers non-zero). The cursor moves along the lobby tabs (up to six, left and
   right), one place just past the last tab, and the five entries (up and down). Confirm picks what the cursor is on;
   cancel goes back. While choosing, the pop-up menu may open (w->unk98A = 1).
   Name: worked out from what it does.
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
        /* Confirm (button 0x20): pick, with the confirm sound (sound 1). A lobby tab other than the first whose
           scenario is not set (0 or 0xFF) buzzes instead (sound 5) and is not picked; the first tab never buzzes. */
        if (input_pressed(PAD_OK) != 0) {
            c = w->menuCursor;
            if (c > 0 && c < rows && (gLobbyRowScenarios[c] == 0xFF || gLobbyRowScenarios[c] == 0)) {
                request_bank12_sound_by_event(5);
                return;
            }
            w->step = 2;
            w->step2 = 0;
            w->unk98A = 0;
            request_bank12_sound_by_event(1);
        } else if (input_pressed(PAD_BACK) != 0) {
            /* Cancel (button 0x10): back, with the cancel sound (sound 2). */
            request_bank12_sound_by_event(2);
            PlazaMenu_Return(w, 0);
        } else if (w->menuCursor >= 0 && w->menuCursor < rows) {
            /* On a lobby tab: left (0x40004) and right (0x80008) move along the tabs with the move sound (sound 0).
               Left stops at the first tab; right past the last tab reaches the place just past it. */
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
        } else if (w->menuCursor >= rows + 1 && w->menuCursor <= rows + F2_WEST(5, 3)) {
            /* On an entry: up (0x10001) moves to the next entry, down (0x20002) to the one before; up stops at the
               fifth entry, and down from the first entry reaches the place past the tabs. */
            if (input_pressed(0x10001) != 0) {
                if (w->menuCursor == rows + F2_WEST(5, 3)) {
                    w->menuCursor = rows + F2_WEST(5, 3);
                } else {
                    w->menuCursor++;
                    request_bank12_sound_by_event(0);
                }
            } else if (input_pressed(0x20002) != 0) {
                w->menuCursor--;
                request_bank12_sound_by_event(0);
            }
        } else if (input_pressed(0x40004) != 0) {
            /* On the place just past the last tab: left goes back to the last tab and up to the first entry, each
               with the move sound; right and down leave the cursor where it is, with no sound. */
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

/* Counts the dialog's timer down one frame (it counts frames, 30 a second), and when it runs out closes the chat
   window and leaves for where the user you are joining is: the plaza menu when they are in no lobby (lobby number 0)
   or in a lobby above 1 (which it treats as none; the code does not show why), else the room list of lobby 1, with
   the cursor on their room.
   Runs every frame of that wait, while the player follows another user (JoinFound_Run).
   Name: worked out from what it does.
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

/* Asks the server to enter the plaza of the user you are joining, and their lobby when it is lobby 1 (for a lobby
   above 1 it asks for the plaza alone, as Lobby_LeaveForChosen does). With no plaza known it goes to the screen that
   enters the lobby's levels (screen 11) instead. Lobby_TakeEnterAnswer takes the answer (awaited request 0x1F).
   Runs while the player follows another user (JoinFound_StepCheckEntry).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Lobby_EnterChosenClass(NetF2Work *w) {
    /* Clear the join's refusal reason, and set a work byte not known yet to -1. */
    w->unk1044 = 0;
    FIELD(w, s8, NF2(0x9A1)) = -1;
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

/* Takes the server's answer to entering the joined user's plaza and lobby. When it worked, it notes the join's result
   as 2 (entered) and keeps the user's plaza, lobby and room as the player's own chosen places; when refused, it notes
   1 (refused) and keeps the server's message. The join's later steps read that result.
   Runs when the server answers Lobby_EnterChosenClass's request.
   Name: worked out from what it does.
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

/* Opens the automatic room choice (front end screen 14), where the game finds a room for the player: restarts the
   background exchange with the server, empties the chosen lobby and room, and builds the list of choices the player
   picks from first (CharChoice_Build).
   Runs when the player picks it on the plaza menu (PlazaMenu_TakeChoice).
   Name: worked out from what it does.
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

/* Asks the server to enter the lobby the automatic room choice picked (awaited request 5), then waits for the answer
   (LobbyEnter_TakeAnswerF2). It also starts a limit of 0x708 frames (1 minute at 30 a second) for the room search
   that follows (room_steps_f2.c).
   Runs every frame of that stage of the automatic room choice; the player sees a waiting screen.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Room_StepEnterPickedLobby(NetF2Work *w) {
    switch (w->step2) {
    case 0:
        gLobbyArea[0] = w->picks + 1;
        start_request_timeout();
        w->request = 5;
#if defined(NETFRONT_REGIONAL)
        /* the US and PAL discs set the step before the request */
        w->step2++;
        w->unk4AF = 0;
        w->unk998 = 0x708;
        w->unk1045 = 0;
        cnLBS_LobbyEntry((u16)cnLbc_CheckInFloorOrder(1), LobbyEnter_TakeAnswerF2);
#else
        cnLBS_LobbyEntry((u16)cnLbc_CheckInFloorOrder(1), LobbyEnter_TakeAnswerF2);
        w->step2++;
        /* Clear a mark RoomEntry_Restart sets when a request was cut short, start the 1-minute limit, and clear the
           "room slots made" mark so RoomSlots_Build makes them again. */
        w->unk4AF = 0;
        w->unk998 = 0x708;
        w->unk1045 = 0;
#endif
        break;
    case 1:
        wait_request_or_leave();
        break;
    }
}

/* Runs the automatic room choice's room stage, by its step: 0 fetch the room list, 1 pick a room for the player, 2
   make a room and enter it, 3 make the automatic choice's own room, 4 show a notice, then back to the menu. Runs
   every frame of that stage (dispatch_auto_room_flow); the player sees a waiting screen.
   Name: worked out from what it does.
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

/* Asks the server about the lobby's rooms (up to thirty) and waits for the answer (PlazaList_OnResult takes it).
   Runs every frame while the room list is fetched (RoomEntry_Run).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomList_Open(NetF2Work *w) {
    s32 i;

    switch (w->step3) {
    case 0:
        /* Step 0: clear four work bytes (two beside the list's cursor, the pop-up's "this screen has a menu" byte
           and one not known yet), then on to step 1 next frame. */
        w->step3++;
        w->unk446[3] = 0;
        w->unk446[2] = 0;
        w->unk45A = 0;
        w->madeRoom = 0;
        break;
    case 1:
        /* Step 1: empty the thirty room records (kept in PlazaInfo, a name that fits poorly) and a table of 30
           bytes, number the rooms 1 to 30 and send the request (awaited request 9). 0xB7 asks for six things about
           each room, one bit each: players (1), status (2), name (4), password (0x10), who joined (0x20) and
           settings (0x80). */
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
