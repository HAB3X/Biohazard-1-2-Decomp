/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > menus > end_of_netwk_short.c */
/* Short functions at the end of the online lobby program (NETWK.BIN): the quick entry (the lobby picks or makes a room
   for you), the notice and match-start steps, the answers to many server requests (each named ..._OnResult or
   ..._answer, run when the server replies), the character select screen's set-up, the opening pictures, the account and
   friend list saves, and the lobby and plaza lists. Step functions run once a frame; the front end's work is
   NetFrontWork (netwk_front.h).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "capcom/render_state.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
#include "keyboard_functions.h"
#include "netwk_message_boxes.h"
#include "engine_maths_decls.h"
#include "engine_movies_decls.h"
#include "menus_character_select_decls.h"
#include "online_game_session_decls.h"
#include "online_lobby_decls.h"
#include "online_lobby_menus_decls.h"
#include "shared_decls.h"
#include "online_lobby_types.h"
#include "capcom/browser.h"
#include "shot_pose.h"
#include "web_pages.h"
#include "end_of_netwk_short_externs.h"
#include "sprite2d.h"

void enter_auto_frontend_mode13(void);
void request_modal_close_by_id_or_all_marker(s32);

void *memset(void *, int, unsigned int);

void wait_request_or_leave(void);
void cnLBS_Send_UserMiniData();
void on_user_mini_data_answer(NetResult);
void cnLBS_RoomEntry();
void on_room_entry_answer(NetResult);
void Room_RequestLeave(void (*)(NetResult));
void RoomLeave_OnResult(NetResult);
void PlazaListShort_OnResult(NetResult);

/* Step 2 of the quick entry (screen 13): sends our short record, enters the chosen room (up to 0x708 frames for the
   answer in unk979), asks for Room_RequestLeave's answer and reads the plaza list again.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void QuickEntry_Enter(u8 *b) {
    NetFrontWork *w = (NetFrontWork *)b;
    NetMiniData *d;

    switch (w->step3) {
    case 0:
        /* Step 0: send our short record (NetMiniData). */
        start_request_timeout();
        w->awaitedRequest = 0xC;
        d = (NetMiniData *)(b + NET_FRONT_MINI_DATA);
        memset(d, 0, sizeof(NetMiniData));
        build_play_statistics(d);
        d->id = D_0062E23C[0];
        d->sub = D_0062E238[0];
        d->kind = 0;
        d->scenario = D_00306645[0];
        cnLBS_Send_UserMiniData(d, sizeof(NetMiniData), on_user_mini_data_answer);
        w->step3++;
        w->unk456 = 0;
        break;
    case 1:
        /* Odd steps: wait for the server's answer. */
    case 3:
    case 6:
    case 8:
        wait_request_or_leave();
        break;
    case 2:
        /* Step 2: ask to enter the chosen room. */
        start_request_timeout();
        w->awaitedRequest = 0x10;
        w->unk979 = -1;
        cnLBS_RoomEntry((u16)cnLbc_CheckInFloorOrder(2), D_005FFF42, on_room_entry_answer);
        w->step3++;
        w->unk974 = 0x708;
        break;
    case 4:
        /* Step 4: in: ask for the room's lists. */
        w->unk974--;
        if (!w->unk979) {
            Room_RequestLists();
        } else if (w->unk979 == 1) {
            w->step3++;
        } else if (w->unk974 <= 0) {
            w->step3++;
        }
        break;
    case 5:
        /* Step 5: refused: ask to leave. */
        w->step3++;
        start_request_timeout();
        w->awaitedRequest = 0x13;
        Room_RequestLeave(RoomLeave_OnResult);
        break;
    case 7:
        /* Step 7: read the plaza list again. */
        w->step3++;
        start_request_timeout();
        w->awaitedRequest = 8;
        cnLBS_Read_RoomAllocation(0, 0xB7, PlazaListShort_OnResult);
        break;
    }
}

#ifdef VERSION_F2
/* The quick entry's own room, File 2's order (the attributes go before the room is made, and the short record names
   the picked entry): makes a room on the floor, reads the floor's room rules and copies them
   to the found rooms, sends our short record (with the picked entry's kind and level), sets the room's attributes
   (the disc and the mode), makes the room from the entry's name, password and picked values, and reads the room lists.
   Games: File 2 only.
   Versions: Japanese. */
void QuickEntry_MakeRoom(u8 *b) {
    NetFrontWork *w = (NetFrontWork *)b;
    NetListView *v = (NetListView *)b;
    s32 floor;
    NetMiniData *d;
    s32 i;
    s32 k;
    NetSnapRoom *s;
    NetAreaList *r;
    u8 *n;
    s32 j;
    NetSnapList list;
    NetRoomMake make;
    u32 attr;

    switch (w->step3) {
    case 0:
        /* Step 0: make a room on the floor. */
        w->unk456 = 0;
        w->step3++;
        start_request_timeout();
        w->unk94E = 0;
        w->awaitedRequest = 0xA;
        cnLBS_RoomCreate((u16)cnLbc_CheckInFloorOrder(2), func_005D3010);
        break;
    case 1:
        /* Odd steps: wait for the server's answer. */
    case 3:
        wait_request_or_leave();
        break;
    case 2:
        /* Step 2: read the floor's room rules. */
        floor = cnLbc_CheckInFloorOrder(2);
        start_request_timeout();
        w->awaitedRequest = 0xB;
        cnLBS_Read_RoomRuleAllocation((u16)floor, (int)RoomRules_OnResult);
        w->step3++;
        break;
    case 4:
        /* Step 4: copy the rules to the rooms found. */
        snapshot_area_data_block((u16)cnLbc_CheckInFloorOrder(2), &list);
        memset(gNetAreaList, 0, 0x29555);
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
            for (k = 0; k < 32; k++) {
                r->linkCount[k] = s->unk888[k];
                for (j = 0; j < 32; j++) {
                    r->link[k][j].row = s->grid[k][j][0];
                    r->link[k][j].lo = s->grid[k][j][1];
                    r->link[k][j].hi = s->grid[k][j][2];
                }
            }
        }
        w->step3++;
        break;
    case 5:
        start_request_timeout();
        w->awaitedRequest = 0xD;
        d = (NetMiniData *)(b + NET_FRONT_MINI_DATA);
        memset(d, 0, sizeof(NetMiniData));
        build_play_statistics(d);
        d->id = D_0062E23C[0];
        d->kind = (s8)v->e[*(s16 *)&gNetFront[4]].kind;
        d->sub = (s8)v->e[*(s16 *)&gNetFront[4]].sub;
        d->scenario = D_00306645[0];
        PersonalData_RequestSendF2((u8 *)d, sizeof(NetMiniData), on_user_mini_data_answer);
        w->step3++;
        break;
    case 7:
        /* Step 7: set the room's settings. */
        start_request_timeout();
        w->awaitedRequest = 0xE;
        attr = w->unkC | (gHardDiskState[0] == 2 ? 0x20000 : 0x10000);
        if (gHardDiskState[0] == 2) {
            attr |= 0x20000;
        }
        attr |= D_00306645[0] << 20;
        cnLBS_Set_RoomProperty(attr, (int)QuickEntry_OnRoomSettingsAnswer);
        w->step3++;
        break;
    case 9:
        start_request_timeout();
        w->awaitedRequest = 0xC;
        strcpy(make.name, (char *)D_005FFF52);
        strcpy(make.pass, (char *)D_005FFF42);
        for (i = 0; i < gNetAreaCount[0]; i++) {
            make.pick[i] = gNetAreaList[i].cur;
        }
        create_slot_sm_arm(&make, QuickEntry_OnRoomMadeAnswer);
        w->step3++;
        break;
    case 6:
    case 8:
    case 10:
        wait_request_or_leave();
        break;
    case 11:
        /* Step 11: ask for the room's lists. */
        Room_RequestLists();
        break;
    }
}
#else
/* The quick entry's own room: makes a room on the floor, reads the floor's room rules and copies them to the found
   rooms, sends our short record, makes the room from the entry's name, password and picked values, sets its
   attributes (the disc and the mode), and reads the room lists.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void QuickEntry_MakeRoom(u8 *b) {
    NetFrontWork *w = (NetFrontWork *)b;
    s32 floor;
    NetMiniData *d;
    s32 i;
    s32 k;
    NetSnapRoom *s;
    NetAreaList *r;
    u8 *n;
    s32 j;
    NetSnapList list;
    NetRoomMake make;
    u32 attr;

    switch (w->step3) {
    case 0:
        /* Step 0: make a room on the floor. */
        w->unk456 = 0;
        w->step3++;
        start_request_timeout();
        w->unk94E = 0;
        w->awaitedRequest = 9;
        cnLBS_RoomCreate((u16)cnLbc_CheckInFloorOrder(2), func_005D3010);
        break;
    case 1:
        /* Odd steps: wait for the server's answer. */
    case 3:
        wait_request_or_leave();
        break;
    case 2:
        /* Step 2: read the floor's room rules. */
        floor = cnLbc_CheckInFloorOrder(2);
        start_request_timeout();
        w->awaitedRequest = 0xA;
        cnLBS_Read_RoomRuleAllocation((u16)floor, (int)RoomRules_OnResult);
        w->step3++;
        break;
    case 4:
        /* Step 4: copy the rules to the rooms found. */
        snapshot_area_data_block((u16)cnLbc_CheckInFloorOrder(2), &list);
        memset(gNetAreaList, 0, 0x29555);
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
            for (k = 0; k < 32; k++) {
                r->linkCount[k] = s->unk888[k];
                for (j = 0; j < 32; j++) {
                    r->link[k][j].row = s->grid[k][j][0];
                    r->link[k][j].lo = s->grid[k][j][1];
                    r->link[k][j].hi = s->grid[k][j][2];
                }
            }
        }
        w->step3++;
        break;
    case 5:
        /* Step 5: send our short record. */
        start_request_timeout();
        w->awaitedRequest = 0xC;
        d = (NetMiniData *)(b + NET_FRONT_MINI_DATA);
        memset(d, 0, sizeof(NetMiniData));
        build_play_statistics(d);
        d->id = D_0062E23C[0];
        d->sub = D_0062E238[0];
        d->kind = 0;
        d->scenario = D_00306645[0];
        cnLBS_Send_UserMiniData(d, sizeof(NetMiniData), on_user_mini_data_answer);
        w->step3++;
        break;
    case 7:
        start_request_timeout();
        w->awaitedRequest = 0xB;
        strcpy(make.name, (char *)D_005FFF52);
        strcpy(make.pass, (char *)D_005FFF42);
        for (i = 0; i < gNetAreaCount[0]; i++) {
            make.pick[i] = gNetAreaList[i].cur;
        }
        create_slot_sm_arm(&make, func_005D3170);
        w->step3++;
        break;
    case 9:
        /* Step 9: set the room's settings. */
        start_request_timeout();
        w->awaitedRequest = 0xD;
        attr = w->unkC | (gHardDiskState[0] == 2 ? 0x20000 : 0x10000);
        if (gHardDiskState[0] == 2) {
            attr |= 0x20000;
        }
        attr |= D_00306645[0] << 20;
        cnLBS_Set_RoomProperty(attr, (int)func_005D31C0);
        w->step3++;
        break;
    case 6:
    case 8:
    case 10:
        wait_request_or_leave();
        break;
    case 11:
        /* Step 11: ask for the room's lists. */
        Room_RequestLists();
        break;
    }
}
#endif

void request_modal_close_by_id_or_all_marker(s32);

#ifdef VERSION_F2
/* Shows the notice step by step: closes the keyboard and opens the notice text, waits 8 frames, then up to 0x708
   frames or a button press, then closes it and returns the front end to mode 11. Unlike File 1 it does not wait for
   the message's sound.
   Games: File 2 only.
   Versions: Japanese. */
void show_notice_then_return_to_menu(NetFrontWork *w) {
    switch (w->step3) {
    case 0:
        SoftKeyboard_exit();
        create_predefined_modal_text_callback(-0x52);
        w->step3++;
        break;
    case 1:
        w->step3++;
        w->countdown = 8;
        break;
    case 2:
        if (--w->countdown < 0) {
            w->step3++;
            w->countdown = 0x708;
        }
        break;
    case 3:
        if (--w->countdown < 0 || input_pressed(0x30) != 0) {
            w->step3++;
        }
        break;
    case 4:
        request_modal_close_by_id_or_all_marker(0x4C);
        reset_to_frontend_mode_11((NetFrontWork *)gNetFront);
        break;
    }
}
#else
/* Shows the notice step by step: closes the keyboard and opens the notice text, waits for its sound and 8 frames,
   then up to 0x708 frames or a button press, then closes it and returns the front end to mode 11.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void show_notice_then_return_to_menu(NetFrontWork *w) {
    switch (w->step3) {
    case 0:
        fade_screen_in(0, 0xA);
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
        create_predefined_modal_text_callback(-0x52);
        w->step3++;
        break;
    case 1:
        if (is_fade_idle() != 0) {
            w->step3++;
            w->countdown = 8;
        }
        break;
    case 2:
        if (--w->countdown < 0) {
            w->step3++;
            w->countdown = 0x708;
        }
        break;
    case 3:
        if (--w->countdown < 0 || input_pressed(0x30) != 0) {
            w->step3++;
        }
        break;
    case 4:
        if (is_fade_idle() != 0) {
            request_modal_close_by_id_or_all_marker(0x4C);
            reset_to_frontend_mode_11((NetFrontWork *)gNetFront);
        }
        break;
    }
}
#endif

void on_match_entry_answer(NetResult);
/* match: built at optimization level 4; without the pragma this function compiles differently. */
#pragma push
#pragma optimization_level 4
#define PLAYER_ID(i) (((NetMiniData *)((NetListedView *)w)->rec[i].info)->id)
/* The match-start steps (unk10): fades out, asks the server, plays the floor's music, brings the other players'
   avatars into the room (activate_lobby_avatar_slot), then ours, and arms the countdown (unk95C) when waiting.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MatchStart_Run(NetFrontWork *w) {
    s32 i;
    u16 *count;
    s32 floor;

    switch (w->step3) {
    case 0:
        /* Step 0: fade out. */
        fade_screen_out(0, 1);
        configure_stream_channel_level_ramp(0, 0, 0x10);
        w->countdown = 0x10;
        w->step3++;
        w->unk49C = 0;
        /* fallthrough */
    case 1:
        if (--w->countdown < 0) {
            w->countdown = 0;
            w->step3++;
        }
        break;
    case 2:
        /* Step 2: ask the server to start the match. */
        start_request_timeout();
        w->awaitedRequest = 0x16;
        Lobby_AskMatchEntry(1, on_match_entry_answer);
        w->step3++;
        break;
    case 3:
        wait_request_or_leave();
        break;
    case 4:
        /* Step 4: the floor's camera spot; bring the other players' characters into the room. */
        /* The original passes the work's unk6 to both, which take nothing. */
        LobbyCamera_LoadSpot(w->unk6);
        create_overlay_draw_item_26(w->unk6);
        start_ADXT_archive_member(0, D_005DB040[w->unk6].id, 0);
        configure_stream_channel_level_ramp(0, 0x7F, 1);
        floor = cnLbc_CheckInFloorOrder(2) - 1;
        /* match: i cleared before the count's address is taken, as the original's registers show */
        i = 0;
        count = &PlazaInfo[floor].joined;
        for (; i < *count; i++) {
            if (w->unkC != PLAYER_ID(i)) {
                activate_lobby_avatar_slot(-1, PLAYER_ID(i), 0);
            }
        }
        w->step3++;
        w->countdown = 0x3C;
        create_avatar_hold_task();
        /* fallthrough */
    case 5:
        /* Step 5: fade in, then bring our own character in. */
        if (--w->countdown < 0) {
            fade_screen_in(0, 0x10);
            floor = cnLbc_CheckInFloorOrder(2) - 1;
            for (i = 0; i < PlazaInfo[floor].joined; i++) {
                if (w->unkC == PLAYER_ID(i)) {
                    activate_lobby_avatar_slot(0, PLAYER_ID(i), 1);
                    break;
                }
            }
            w->step3++;
            w->countdown = 0xB4;
        }
        break;
    case 6:
        if (w->unk94E != 0) {
            w->unk95C = (gOptionsHalfRate[0] != 0 ? 0x708 : 0xE10) * 2;
            w->step2++;
        } else {
            w->step2++;
        }
        w->step3 = 0;
        w->unk456 = 1;
        break;
    case 7:
        break;
    }
}
#pragma pop

/* Restarts the front end on screen 13 at its first step, clearing its step counters, the background, the lobby
   area and floor and the plaza list.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void init_auto_frontend_mode13(void) {
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFront[0] = 0xD;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground((u8 *)gNetFront);
    gLobbyArea[0] = 0;
    gLobbyFloor[0] = 0;
    memset(PlazaInfo, 0, 0x28C8);
}

/* Moves the front end to screen 13 at step 1 (the lobby area stays), clearing the step counters, the floor and the
   plaza list.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void enter_auto_frontend_mode13(void) {
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFront[0] = 0xD;
    gNetFrontStep[0] = 1;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground((u8 *)gNetFront);
    gLobbyFloor[0] = 0;
    memset(PlazaInfo, 0, 0x28C8);
}

/* Sets up the room exit: clears the background and the busy flag, closes the keyboard and marks state 2; with
   reopen it also sets two more flags.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void init_auto_room_exit(s8 *w, s32 reopen) {
    if (reopen == 0) {
        w[1] = 0;
        w[0xE] = 2;
        w[0xF] = 3;
        w[0x10] = 0;
        w[0x11] = 0;
    } else {
        w[1] = 0;
        w[0xE] = 2;
        w[0xF] = 3;
        w[0x10] = 0;
        w[0x11] = 0;
        w[0x443] = 1;
        w[0x49C] = 1;
    }
    NetFront_ResetBackground((u8 *)w);
    clear_task_busy_flag((u8 *)w);
    w[0x43D] = -1;
    w[0x43E] = 0;
    SoftKeyboard_exit();
    w[0x459] = 2;
}

/* Answer to the lobby request awaited as 5: on success enters the automatic front-end mode 13; otherwise closes
   the modal box 0x4C and resets to front-end mode 11.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void LobbyEntry_OnResult(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 5) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            enter_auto_frontend_mode13();
        } else {
            request_modal_close_by_id_or_all_marker(0x4C);
            reset_to_frontend_mode_11(gNetFront);
        }
    }
}

void cnLBS_Get_AllocationProgressCount(s32 *);
void Cnet_GetRoomCount(u16 *);
void cnLBS_Get_RoomStatus(u16, u8 *);
void Lobby_ReadRoomJoinedUsers(u16, u8 *);
void Lobby_ReadRoomName(u16, u8 *);
void cnLBS_Get_RoomJoinInfo(u16, u16 *, u16 *, u16 *, u16 *, u16 *);
void cnLBS_Get_RoomPasswordInfo(u16, u8 *);
void cnLBS_Get_RoomProperty(u16, s32 *);
void cnLBS_Get_ServerMessage(void *);

/* As consume_room_browse_results, for the plaza list shown with a wait: done or failed, it goes on to the next screen
   step
   (gNetFrontStep2) with D_0062EBA0[0] at 0x708.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void PlazaList_OnResult(NetResult res) {
    s8 sub = res.unk1[0];

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(8, 9)) {
        if (res.val == 2) {
            switch ((s8)sub) {
            case 10: {
                s32 count;

                cnLBS_Get_AllocationProgressCount(&count);
                break;
            }
            case 11:
                break;
            }
        } else if (res.val == 0) {
            s32 i;

            Cnet_GetRoomCount((u16 *)D_0062DCC2);
            for (i = 0; i < *(u16 *)D_0062DCC2; i++) {
                NetPlazaInfo *p = &PlazaInfo[i];

                p->number = i + 1;
                cnLBS_Get_RoomStatus(i + 1, &p->status);
                Lobby_ReadRoomJoinedUsers(i + 1, (u8 *)&p->joined);
                Lobby_ReadRoomName(i + 1, p->name);
                cnLBS_Get_RoomJoinInfo(i + 1, &p->ri[0], &p->ri[1], &p->ri[2], &p->ri[3], &p->ri[4]);
                cnLBS_Get_RoomPasswordInfo(i + 1, &p->pwinfo);
                cnLBS_Get_RoomProperty(i + 1, &p->prop);
            }
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep2[0] = 1;
            D_0062EBA0[0] = 0x708;
            gNetFrontStep3[0] = 0;
        } else {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep2[0] = 1;
            D_0062EBA0[0] = 0x708;
            gNetFrontStep3[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

void cnLBS_Get_AllocationProgressCount(s32 *);
void Cnet_GetRoomCount(u16 *);
void cnLBS_Get_RoomStatus(u16, u8 *);
void Lobby_ReadRoomJoinedUsers(u16, u8 *);
void Lobby_ReadRoomName(u16, u8 *);
void cnLBS_Get_RoomJoinInfo(u16, u16 *, u16 *, u16 *, u16 *, u16 *);
void cnLBS_Get_RoomPasswordInfo(u16, u8 *);
void cnLBS_Get_RoomProperty(u16, s32 *);
void cnLBS_Get_ServerMessage(void *);

/* The answer to the short plaza-list request: on success fills PlazaInfo (each plaza's number, name and status, fewer
   fields than PlazaList_OnResult reads) and clears gNetFrontStep4 too.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void PlazaListShort_OnResult(NetResult res) {
    s8 sub = res.unk1[0];

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(8, 9)) {
        if (res.val == 2) {
            switch ((s8)sub) {
            case 10: {
                s32 count;

                cnLBS_Get_AllocationProgressCount(&count);
                break;
            }
            case 11:
                break;
            }
        } else if (res.val == 0) {
            s32 i;

            Cnet_GetRoomCount((u16 *)D_0062DCC2);
            for (i = 0; i < *(u16 *)D_0062DCC2; i++) {
                NetPlazaInfo *p = &PlazaInfo[i];
#ifdef VERSION_F2
                u8 *counts = (u8 *)&p->joined;
#endif

                p->number = i + 1;
#ifdef VERSION_F2
                Lobby_ReadRoomJoinedUsers(i + 1, counts);
#endif
                cnLBS_Get_RoomStatus(i + 1, &p->status);
                cnLBS_Get_RoomPasswordInfo(i + 1, &p->pwinfo);
                cnLBS_Get_RoomProperty(i + 1, &p->prop);
#ifdef VERSION_F2
                Lobby_ReadRoomJoinedUsers(i + 1, counts);
#endif
            }
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep2[0] = 1;
            D_0062EBA0[0] = 0x708;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
        } else {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep2[0] = 1;
            D_0062EBA0[0] = 0x708;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* Answer to the player's mini-data upload: once it ends with success or -1, clears the awaited request and moves
   the lobby screen on one step.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void on_user_mini_data_answer(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0xC, 0xD)) {
        if (res.val == 0 || res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0]++;
        }
    }
}

void cnLBS_Get_ServerMessage(void *);

/* Answer to the room-entry request: on success moves the lobby screen on one step; otherwise fetches the server's
   message, restarts step 4 and goes to step 5 to show it.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void on_room_entry_answer(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x10, 0x11)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep3[0]++;
        } else {
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            gNetFrontStep4[0] = 0;
            gNetFrontStep3[0] = 5;
        }
    }
}

/* Answer to the lobby request awaited as 0x13 (File 1) or 0x14 (File 2): on success restarts step 4 and goes to
   step 7; otherwise returns to screen mode 4.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void RoomLeave_OnResult(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x13, 0x14)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep4[0] = 0;
            gNetFrontStep3[0] = 7;
            D_0062EBA9[0] = -1;
        } else {
            enter_screen_mode(4);
        }
    }
}

/* Answer to the lobby request awaited as 9 (File 1) or 10 (File 2): on success marks it done and moves one step
   on; on -1 fetches the server's message and goes back to step 1 of the second step counter.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_005D3010(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(9, 10)) {
        if (res.val == 0) {
            gNetFrontAwaitedRequest[0] = 0;
            D_0062EB7E[0] = 1;
            gNetFrontStep3[0]++;
        } else if (res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0] = 1;
            D_0062EBA0[0] = 0x708;
            gNetFrontStep4[0] = 0;
        }
    }
}

/* Answer to the lobby request awaited as 0xA (File 1) or 0xB (File 2): on success moves one step on; on -1 goes
   back to step 1 of the second step counter with a 0x708 timer.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void RoomRules_OnResult(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0xA, 0xB)) {
        if (res.val == 0) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0]++;
        } else if (res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep2[0] = 1;
            D_0062EBA0[0] = 0x708;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
        }
    }
}

/* Answer to the lobby request awaited as 0xB: clears it and moves the lobby screen on one step.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void func_005D3170(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xB)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}

/* Answer to the lobby request awaited as 0xD: clears it and moves the lobby screen on one step.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void func_005D31C0(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xD)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}

void cnLBS_Get_MatchEntryJoinUser(u16, u16 *, u16 *);

void Lobby_ReadRoomJoinedUsers(u16, u8 *);

typedef struct { u8 unk0[0x2C24]; u8 unk2C24[8]; u8 unk2C2C[0x14]; u8 unk2C40[0x3A8 - 0x1C]; } NetFrontRoom;
void cnLBS_Get_RoomMemberList(u16, u8 *, u8 *, u8 *);

/* Answer to the room-member request: clears the member buffer and, on success, reads the member list of each of
   the four rooms.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void RoomMembers_TakeAllRooms(NetResult res) {
    s32 i;

    if (gNetFront[0] != 6) {
        memset(gRoomMembers, 0, 0xEA0);
        if (res.val == 0) {
            for (i = 0; i < 4; i++) {
                u8 *r = (u8 *)gNetFront + i * 0x3A8;

                cnLBS_Get_RoomMemberList(i, r + BY_GAME(0x2C24, 0x2E6C), r + BY_GAME(0x2C2C, 0x2E74),
                        r + BY_GAME(0x2C40, 0x2E88));
            }
        }
    }
}

/* Answer to the room-member request: on success reads who has joined the current floor's room into the plaza list;
   otherwise clears that floor's entry.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void RoomMembers_TakeAnswer(NetResult res) {
    if (gNetFront[0] != 6) {
        s32 n = gLobbyFloor[0];

        if (res.val == 0) {
            Lobby_ReadRoomJoinedUsers(n, (u8 *)&PlazaInfo[n - 1].joined);
        } else {
            D_006294A6[n].unk0 = 0;
        }
    }
}

/* Answer to the match-entry join request: on success reads the last received number and the joining user;
   otherwise clears both.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void MatchEntry_TakeJoinAnswer(NetResult res) {
    if (res.val == 0) {
        cnetGet_Room_LastRecvNumber((u16 *)((u8 *)&res + 6));
        cnLBS_Get_MatchEntryJoinUser(res.unk6, D_0062E682, D_0062E684);
    } else {
        D_0062E682[0] = 0;
        D_0062E684[0] = 0;
    }
}

/* Answer to the match-entry request: on success moves one step on; otherwise goes back to step 0 of the third
   counter and step 3 of the second.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void on_match_entry_answer(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x16, 0x17)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep3[0]++;
        } else {
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0] = 3;
        }
    }
}

/* Answer to the lobby request awaited as 0x18 (File 1) or 0x19 (File 2): on success restarts step 4 and moves one
   step on; otherwise returns to screen mode 4.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_005D3450(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x18, 0x19)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep4[0] = 0;
            gNetFrontStep3[0]++;
        } else {
            enter_screen_mode(4);
        }
    }
}

/* Sets element e up from picture d, shown, with no tint; kept as its starting place too (the netwk copy of the title
   screens' element set-up, without its fourth byte).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
static inline void UiElem_SetFromDef(UiElem *e, const UiDef *d) {
    e->used = 1;
    e->page = d->page;
    e->b = d->b;
    e->c = d->c;
    e->x = d->x;
    e->y = d->y;
    e->w = d->w;
    e->h = d->h;
    e->u0 = d->u0;
    e->v0 = d->v0;
    e->u1 = d->u1;
    e->v1 = d->v1;
    e->bx = e->x;
    e->by = e->y;
    e->bw = e->w;
    e->bh = e->h;
    e->color = -1;
}

/* Sets up the character-select screen: the start sounds, font 6 and its text list, a black background, the boot
   information's four player slots cleared (one player), the screen work cleared, its 27 pictures loaded, and its
   elements set from the character table (up to 56, to its 0xFF end) and then 4 from D_005ED250.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void CharSelect_Init(void) {
    NetSelectWork *w;
    UiElem *e;
    const UiDef *d;
    BootInfo *boot;
    s32 i;

    load_start_sound_bank();
    load_font_and_start_text_list(6);
    set_background_colour(0);
    D_002F88B3[0] = 0;
    boot = &gBootInfo;
    for (i = 0; i < 4; i++) {
        boot->playerCharacter[i] = 0;
        boot->playerCostume[i] = 0;
        boot->playerModel[i] = 0;
    }
    boot->playerCount = 1;
    boot->partnerCount = 0;
    w = D_003065FC[0];
    memset(w, 0, 0x2408);
    load_selection_textures_key_4200((s32 *)D_005ED300, w->tex, 27);
    e = w->elem;
    for (d = D_005ECDD0, i = 0; i < 56; i++, d++, e++) {
        if (d->page == 0xFF) {
            break;
        }
        UiElem_SetFromDef(e, d);
    }
    for (d = (const UiDef *)D_005ED250, i = 0; i < 4; i++, d++, e++) {
        if (d->page == 0xFF) {
            break;
        }
        UiElem_SetFromDef(e, d);
    }
}

/* Stops the three music streams, frees the character selection's textures and reloads the lobby font.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void release_char_selection_assets(void) {
    stop_three_stream_channels();
    release_selection_textures(0x1B);
    load_font_and_start_text_list(7);
}

s32 Sprite2D_DrawTexRectScreen(Sprite2D *s);

void load_demo_common_textures(void *);

/* Clears the 0x218-byte demo workspace, stores v in it, and loads the common demo textures when v is 0.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void DemoWork_Setup(s32 v) {
    u8 *w = (u8 *)D_003065FC[0];

    memset(w, 0, 0x218);
    *(s32 *)(w + 0x214) = v;
    if (*(s32 *)(w + 0x214) == 0) {
        load_demo_common_textures(w + 0x1D4);
    }
}

/* Moves to the next step, restarts the frame count, loops the chosen scenario's movie and starts the area fade
   (the screen work at D_003065FC, as func_005D4A70 reads it).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
static inline void StartFadeOut(NetBootWork *w) {
    w->step++;
    w->frames = 0;
    Movie_LoopFile(func_0034B080(D_002F88B3[0]));
    AreaFade_Start(0xA);
}

/* A screen's steps: waits for its menu (unless skipped) to choose 5, plays out for 0x78 frames and returns 1.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 func_005D4A70(void) {
    NetBootWork *w = (NetBootWork *)D_003065FC[0];

    switch (w->step) {
    case 0:
        if (w->unk214 == 0) {
            DemoWork_StepPictures(w);
            if (w->picStep == 5) {
                StartFadeOut(w);
            }
        } else {
            StartFadeOut(w);
        }
        break;
    case 1:
        w->frames++;
        if (w->frames == 0x6E) {
            AreaFade_Start(9);
        }
        if (w->frames >= 0x78) {
            Movie_EndAndLoadFont();
            w->step++;
        }
        break;
    case 2:
        if (w->unk214 == 0) {
            release_common_ui_keys_1_to_6();
        }
        w->step++;
        /* fallthrough */
    case 3:
        Fade_ResetAll();
        return 1;
    }
    return 0;
}

/* Draws texture tex (when it is set) on the 2D sprite s: one textured rectangle on the screen. The same code as
   draw_title_picture, with this program's addresses.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Lobby_DrawPicture(s32 tex, Sprite2D *s) {
    if (tex != 0) {
        begin_render_pass_once();
        flSetRenderState(RS_BLEND_OP, 0);
        flSetRenderState(RS_ALPHA_TEST, 5);
        flSetRenderState(RS_ALPHA_REF, 0);
        flSetRenderState(RS_TEX_FILTER, 0);
        flSetRenderState(RS_ZWRITE, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(RS_TEXTURE, tex);
        set_blend_mode(4, 5);
        Sprite2D_DrawTexRectScreen(s);
    }
}

/* The opening pictures, a step a frame: sets the four pictures up, opens the frame, fades the flash out while it
   widens, lets the colours settle, waits 60 frames; then draws those that are shown.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void DemoWork_StepPictures(NetBootWork *w) {
    s32 i;

    switch (w->picStep) {
    case 0:
        /* Step 0: set the four pictures up. */
        for (i = 0; i < 4; i++) {
            w->itemTex[i] = 0;
            w->visible[i] = 0;
        }
        w->itemTex[0] = w->tex[D_0023B8EC[1]];
        w->items[0] = D_005ED384;
        w->items[0].color = -1;
        w->visible[0] = 1;
        w->itemTex[1] = w->tex[D_0023B8EC[2]];
        w->items[1] = D_005ED398;
        w->items[1].y += 0x50;
        w->items[1].h = 0;
        w->items[1].color = -1;
        w->visible[1] = 1;
        w->itemTex[2] = w->tex[D_0023B8EC[2]];
        w->items[2] = D_005ED398;
        w->items[2].color = -1;
        w->itemTex[3] = w->tex[D_0023B8EC[3]];
        w->items[3] = D_005ED3AC;
        w->items[3].color = -1;
        w->visible[3] = 1;
        w->frames = 0;
        w->unk1CE = 0;
        w->picStep++;
        break;
    case 1:
        /* Step 1: open the frame. */
        w->items[1].y -= 10;
        w->items[1].h += 20;
        if (w->items[1].h >= 0xA0) {
            w->items[1].h = 0xA0;
        }
        if (w->items[1].y < 0x61) {
            w->items[1].y = 0x60;
            w->items[1].h = 0xA0;
            w->visible[2] = 1;
            w->picStep++;
        }
        break;
    case 2: {
        /* Step 2: fade the flash out while it widens. */
        s32 a = (w->items[2].color >> 24) & 0xFF;

        a -= 0x10;

        if (a <= 0) {
            w->visible[2] = 0;
            a = 0;
            w->picStep++;
        }
        w->items[2].color = (a << 24) | 0xFFFFFF;
        w->items[2].x -= 16;
        w->items[2].w += 32;
        if (w->items[2].h != 0) {
            w->items[2].y += 10;
            w->items[2].h -= 20;
            if (w->items[2].h <= 0) {
                w->items[2].h = 0;
            }
        }
        break;
    }
    case 3: {
        /* Step 3: let the colours settle. */
        s32 c = (u8)w->items[0].color - 0x22;

        if (c < 0x56) {
            c = 0x55;
        }
        w->items[0].color = 0xFF000000 | (c << 16) | (c << 8) | c;
        c = (u8)w->items[1].color - 10;
        if (c < 0xCE) {
            c = 0xCD;
        }
        w->items[1].color = 0xFF000000 | (c << 16) | (c << 8) | c;
        if (w->items[0].color == 0xFF555555 || w->items[1].color == 0xFFCDCDCD) {
            w->items[0].color = 0xFF555555;
            w->items[1].color = 0xFFCCCCCC;
            w->picStep++;
            w->frames = 0;
        }
        break;
    }
    case 4:
        /* Step 4: wait 60 frames. */
        w->frames++;
        if (w->frames >= 60) {
            w->picStep++;
        }
        break;
    case 5:
        break;
    }
    for (i = 0; i < 4; i++) {
        if (w->visible[i] && w->itemTex[i] != 0) {
            Lobby_DrawPicture(w->itemTex[i], &w->items[i]);
        }
    }
}

/* The browser page's account fields (gBrowserState). */
typedef struct {
    u8 unk0[0x55D];
    char id[0x11];                  /* 0x55D */
    char pass[0x11];                /* 0x56E */
    char newId[0x11];               /* 0x57F */
    char newPass[0x11];             /* 0x590 */
    char name[0x11];                /* 0x5A1 */
    char word[0x11];                /* 0x5B2 */
} NetAccountPage;
#define ACCOUNT ((NetAccountPage *)gBrowserState)

/* Sets up the new account fields from the typed ones for the page chosen (loginSave); page 0x52 clears them all.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BsMcSetupIDPW(void) {
    switch (gBrowserWork->loginSave) {
    case 0xB:
        strcpy(ACCOUNT->newId, ACCOUNT->id);
        strcpy(ACCOUNT->newPass, D_005FEBF8);
        break;
    case 0xC:
        strcpy(ACCOUNT->newId, ACCOUNT->id);
        strcpy(ACCOUNT->newPass, ACCOUNT->pass);
        break;
    case 0x1F:
        strcpy(ACCOUNT->newId, ACCOUNT->name);
        strcpy(ACCOUNT->newPass, D_005FEBF8);
        break;
    case 0x20:
        strcpy(ACCOUNT->newId, ACCOUNT->name);
        strcpy(ACCOUNT->newPass, ACCOUNT->word);
        break;
    case 0x33:
        strcpy(ACCOUNT->newId, ACCOUNT->id);
        strcpy(ACCOUNT->newPass, D_005FEBF8);
        break;
    case 0x34:
        strcpy(ACCOUNT->newPass, ACCOUNT->word);
        break;
    case 0x50:
        break;
    case 0x52:
        memset(ACCOUNT->newId, 0, 0x11);
        memset(ACCOUNT->newPass, 0, 0x11);
        memset(ACCOUNT->id, 0, 0x11);
        memset(ACCOUNT->pass, 0, 0x11);
        break;
    }
}

void BsMcSetupIDPW(void);

/* Writes the changed account into the save file (at 0x960 and 0x96B), keeping the old fields to put back if the
   save (SaveNetFileBr) fails.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Account_SaveChanged(void) {
    u8 *file = CNFile;

    switch (gBrowserWork->keepLoginStep) {
    case 0:
        gBrowserWork->keepLoginStep++;
        break;
    case 1:
        gBrowserWork->keepLoginStep++;
        break;
    case 2:
        gBrowserWork->keepLoginStep++;
        break;
    case 3:
        memcpy(D_006BF0D0, file + 0x960, 0xB);
        memcpy(D_006BF0C0, file + 0x96B, 9);
        BsMcSetupIDPW();
        memcpy(file + 0x960, (u8 *)gBrowserState->loginId, 0xB);
        memcpy(file + 0x96B, (u8 *)gBrowserState->password, 9);
        gBrowserWork->keepLoginStep++;
        break;
    case 4:
        switch (SaveNetFileBr()) {
        case 0:
            break;
        case 1:
            gBrowserWork->keepLoginStep++;
            break;
        case -1:
            memcpy(file + 0x960, D_006BF0D0, 0xB);
            memcpy(file + 0x96B, D_006BF0C0, 9);
            Dialog_ResetBoxState();
            break;
        }
        break;
    case 5:
        Dialog_ResetBoxState();
        break;
    case 0x64:
        gBrowserWork->keepLoginStep++;
        break;
    case 0x65:
        Dialog_ResetBoxState();
        break;
    }
}

/* Sets the dialog box kind to 4 and stores v in its value field.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_005D5B30(s32 v) {
    gBrowserWork->dlgBoxKind = 4;
    gBrowserWork->errorKind = v;
}

s32 FriendList_PutName(u8 *, u8 *, u8 *);
void FriendList_CountName(u8 *, u8 *);

#ifdef VERSION_F2
/* For each pending contact row, checks whether the friend list already holds it and updates it; moves on one step
   (refilling the friend timers if any was found).
   Games: File 2 only.
   Versions: Japanese. */
s32 FriendList_MergeFound(u8 *w, s8 *s) {
    s32 i;
    s32 found = 0;

    for (i = 0; i < s[5]; i++) {
        u8 *e = &gFoundFriends[i * 0x30];

        if (FriendList_PutName(tmp_friend_data, e, e + 8) != -1) {
            found = 1;
            FriendList_CountName(tmp_friend_data, e);
        }
    }
    if (found == 0) {
        s[0]++;
    } else {
        s[0]++;
        FriendTimers_Fill();
    }
    return 0;
}
#else
/* For each pending contact row, checks whether the friend list already holds it and updates it; moves on one step
   (refilling the friend timers if any was found).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 FriendList_MergeFound(u8 *w, s8 *s) {
    s32 i;

    for (i = 0; i < s[5]; i++) {
        u8 *e = &gFoundFriends[i * 0x30];

        if (FriendList_PutName(tmp_friend_data, e, e + 8) != -1) {
            FriendList_CountName(tmp_friend_data, e);
        }
    }
    s[0]++;
    return 0;
}
#endif

/* A friend list row (0x30 bytes). */
typedef struct { char name[8]; char comment[0x10]; s32 unk18; u8 unk1C[0x14]; } NetFriend;
typedef struct { s8 step; u8 unk1[4]; s8 count; } NetFriendStep;
s32 find_first_name_row(void *, u8, char *);

/* Takes in the four players of the match: their comment into the friend list (counting the meeting), or, for a new
   one that MatchPlayer_Get allows, a row of the new-friend list gFoundFriends.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 FriendList_ScanPlayers(void *front, NetFriendStep *s) {
    s8 a;
    s8 b;
    char name[30];
    char comment[32];
    s32 i;
    s32 n;
    s32 add;

    FriendData_CopyToTemp();
    s->count = 0;
    for (i = 0; i < 4; i++) {
        add = MatchPlayer_Get(i, &a, &b, name, comment);
        if (name[0] != 0 && strcmp(D_008B9120, name) != 0) {
            n = find_first_name_row(tmp_friend_data, 0x32, name);
            if (n != -1) {
                NetFriend *f = &((NetFriend *)tmp_friend_data)[n];
                s32 *met;

                strncpy(f->comment, comment, 0x10);
                met = &f->unk18;
                if (*met != -1) {
                    (*met)++;
                }
            } else if (add != 0) {
                strncpy(((NetFriend *)gFoundFriends)[s->count].name, name, 8);
                strncpy(((NetFriend *)gFoundFriends)[s->count].comment, comment, 0x10);
                ((NetFriend *)gFoundFriends)[s->count].unk18 = 0;
                s->count++;
            }
        }
    }
    s->step++;
    return 0;
}

/* Waits for SaveNetFile_ForLobby and closes the window as it answered; 1 once done.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 FriendList_SaveStep(s32 unused, s8 *state) {
    s32 result;

    switch (state[1]) {
    case 0:
        copy_temp_friends_to_cnfile();
        state[1]++;
        break;
    case 1:
        result = SaveNetFile_ForLobby();
        if (result != 0) {
            state[1]++;
            if (result < 0) {
                FriendData_CopyToTemp();
            } else {
                restore_friends_from_temp();
            }
        }
        break;
    case 2:
        return 1;
    }
    return 0;
}

/* Shows modal message 0x7A, waits 60 frames, closes the modal (id 0x4C) and moves on to the next step.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 show_notice_one_second(s32 unused, s8 *state) {
    switch (state[1]) {
    case 0:
        create_predefined_modal_text_callback(0x7A);
        state[1]++;
        *(s32 *)(state + 0x18) = 0x3C;
        break;
    case 1:
        if (--*(s32 *)(state + 0x18) < 0) {
            *(s32 *)(state + 0x18) = 0;
            state[1]++;
        }
        break;
    case 2:
        request_modal_close_by_id_or_all_marker(0x4C);
        state[1]++;
        break;
    case 3:
        state[0]++;
        state[1] = 0;
        break;
    }
    return 0;
}

void Cnet_GetLobbyCount();
void Cnet_GetLobbyStatusAt(u16, u8 *);
void Lobby_ReadLobbyJoinedUsers(u16, u8 *);
void Lobby_CopyExplanation(u16, u8 *);
/* The lobby list's reply: asks for each lobby's status, name and explanation, or shows the server's message.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void LobbyList_TakeReply(NetResult res) {
    s32 i;
    u8 *lobby;

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 7 && res.val != 2) {
        if (res.val == 0) {
            Cnet_GetLobbyCount(gLobbyCount);
            for (i = 0; i < *(u16 *)gLobbyCount; i++) {
                lobby = gLobbyList + i * 0x15C;
                *(u16 *)lobby = i + 1;
                Cnet_GetLobbyStatusAt(i + 1, lobby + 0xE);
                Lobby_ReadLobbyJoinedUsers(i + 1, lobby + 2);
                Lobby_CopyExplanation(i + 1, lobby + 0x59);
            }
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        } else {
            gNetFrontAwaitedRequest[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

void Lbs_RefreshLobbyList();
void wait_request_or_leave();
void PlazaList_OnResult();
/* The lobby list screen: asks for the lobbies, waits, then enters the chosen one.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void LobbyList_Step(s8 *w) {
    Loading_DrawPicture();
    w[0x44A] = 1;
    switch (w[0xF]) {
    case 0:
        start_request_timeout();
        w[0x42B] = 7;
        Lbs_RefreshLobbyList(0, 0xB, LobbyList_TakeReply);
        w[0xF]++;
        Movie_EndAndLoadFont();
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
        fade_screen_in(0, 1);
        break;
    case 1:
    case 3:
        wait_request_or_leave();
        break;
    case 2:
        gLobbyArea[0] = read_profile_record_byte_two_when_valid(w[6]);
        start_request_timeout();
        w[0x42B] = 5;
        cnLBS_LobbyEntry((u16)cnLbc_CheckInFloorOrder(1), LobbyEntry_OnResult);
        w[0xF]++;
        w[0x49C] = 0;
        *(s32 *)(w + 0x970) = 0x708;
        break;
    }
}

/* Opens the plaza list: clears the 30 entries, numbers them and asks the server for them.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void PlazaList_Request(s8 *w) {
    s32 i;

    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        w[0x445] = 0;
        w[0x444] = 0;
        w[0x94C] = 0;
        w[0x456] = 0;
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
        break;
    case 1:
        w[0x10]++;
        memset(PlazaInfo, 0, 0x28C8);
        for (i = 29; i >= 0; i--) {
            PlazaInfo[i].number = i + 1;
        }
        start_request_timeout();
        w[0x42B] = 8;
        cnLBS_Read_RoomAllocation(0, 0xB7, PlazaList_OnResult);
        break;
    case 2:
        wait_request_or_leave();
        break;
    }
}
