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
void cnLBS_RoomEntry();
void Room_RequestLeave(void (*)(NET_RES_T));
#ifdef VERSION_F1_US
int UsLobby_CloseRoom(int property, void (*cb)());
#endif

/* Joins the room the automatic room search picked. It sends the server our short record (NetMiniData: our character,
   the scenario and our play statistics), asks to enter the room, then waits up to 0x708 frames (60 seconds
   at 30 a second) for the server to say whether we got in (the work's unk979: 0 in, 1 refused). In: it asks for the
   room's lists, which takes the player on to the joined room. Refused or out of time: it asks to leave the room and
   reads the plaza list again, so the search can pick another room.
   Runs every frame of step 2 of File 1's automatic room search (dispatch_auto_room_search); the player sees the
   loading picture.
   Name: worked out from what it does.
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
        d = (NetMiniData *)(b + F1_US(NET_FRONT_MINI_DATA, 0x1BE8));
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
        /* Step 4: count the 60 seconds down. In: ask for the room's lists. Refused or out of time: go on to step 5. */
        w->unk974--;
        if (!w->unk979) {
            Room_RequestLists();
        } else if (w->unk979 == 1) {
            w->step3++;
        } else if (w->unk974 <= 0) {
            w->step3++;
#ifdef VERSION_F1_US    /* US File 1 closes the room when the wait runs out */
            UsLobby_CloseRoom(0, 0);
#endif
        }
        break;
    case 5:
        /* Step 5: refused: ask to leave. */
        w->step3++;
        start_request_timeout();
        w->awaitedRequest = 0x13;
        NET_ROOMS_STEP(w);
        Room_RequestLeave(RoomLeave_OnResult);
        break;
    case 7:
        /* Step 7: read the plaza list again. */
        w->step3++;
        start_request_timeout();
#ifdef VERSION_F1_US    /* US File 1 clears the callbacks and the avatars before the rooms are read again */
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
#endif
        w->awaitedRequest = 8;
        cnLBS_Read_RoomAllocation(0, 0xB7, PlazaListShort_OnResult);
        break;
    }
}

#ifdef VERSION_F2
/* Makes a room of our own when the automatic room search finds none to join. Step 0 asks the server for a new room on
   the floor with us as its host. Steps 2 and 4 read the floor's room rules (the choices a room can be set to, such as
   the scenario) and copy them into our list. Step 5 sends our short record (our character, the picked entry's two kind
   numbers, the scenario and our play statistics). Step 7 sets the room's settings word (our character, whether the hard
   disk is used, and the scenario). Step 9 sends the new room's name, password and rule choices. Step 11 asks for the
   room's lists, which takes the player into the room. The steps between wait for the server's answers.
   Runs every frame of step 3 of File 2's room entry (RoomEntry_Run); the player sees the loading picture.
   Name: worked out from what it does.
   How the games differ: File 2 sets the settings word before it sends the name and rules; File 1 after.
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
        /* Step 5: send our short record, with the picked entry's two kind numbers. */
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
        /* Step 9: send the new room's name, password and rule choices. */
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
#ifdef VERSION_F1_US
typedef struct { char name[0x10]; char pass[9]; u8 pick[0x20]; } NetRoomMakeUsF1;
#define QUICK_ROOM_MAKE NetRoomMakeUsF1
#else
#define QUICK_ROOM_MAKE NetRoomMake
#endif
/* Makes a room of our own when the automatic room search finds none to join. Step 0 asks the server for a new room
   on the floor with us as its host. Steps 2 and 4 read the floor's room rules (the choices a room can be set to, such
   as the scenario) and copy them into our list. Step 5 sends our short record (our character, the scenario and our
   play statistics). Step 7 sends the new room's name, password and rule choices. Step 9 sets the room's settings word
   (our character, whether the hard disk is used, and the scenario). Step 11 asks for the room's lists, which takes
   the player into the room. The steps between wait for the server's answers.
   Runs every frame of step 3 of File 1's automatic room search (dispatch_auto_room_search); the player sees the
   loading picture.
   Name: worked out from what it does.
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
    QUICK_ROOM_MAKE make;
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
#ifdef VERSION_F1_US
        d->unkD0 = 1;
#endif
        cnLBS_Send_UserMiniData(d, sizeof(NetMiniData), on_user_mini_data_answer);
        w->step3++;
        break;
    case 7:
        /* Step 7: send the new room's name, password and rule choices. */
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
/* Tells the player the room could not be entered or made, then goes back to the lobby. Step 0 closes the on-screen
   keyboard and puts up the lobby's ready-made message -0x52. Steps 1 and 2 wait 8 frames (about a quarter of a second
   at 30 a second). Step 3 keeps the message up for 0x708 frames (60 seconds) or until the player presses confirm or
   cancel (input mask 0x30). Step 4 closes the message (box 0x4C) and sends the front end to screen 11, which puts the
   player back in the lobby.
   Runs every frame of step 4 of File 2's room entry (RoomEntry_Run).
   Name: worked out from what it does.
   How the games differ: File 1 fades the screen in and clears the lobby's small jobs and figures first, and waits for
   the fade before it leaves; File 2 closes the keyboard instead and does not wait.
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
/* Tells the player the room could not be entered or made, then goes back to the lobby. Step 0 fades the screen in
   over 10 frames, clears the small jobs on screen (overlay callbacks) and the lobby's figures, and puts up the lobby's
   ready-made message -0x52. Step 1 waits for the fade to end, steps 2 and 3 wait 8 frames (about a quarter of a
   second at 30 a second), then keep the message up for 0x708 frames (60 seconds) or until the player presses confirm
   or cancel (input mask 0x30). Step 4 waits for any fade to end, closes the message (box 0x4C) and sends the front end
   to screen 11, which puts the player back in the lobby.
   Runs every frame of step 4 of File 1's automatic room search (dispatch_auto_room_search).
   Name: worked out from what it does.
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

/* match: built at optimization level 4; without the pragma this function compiles differently. */
#pragma push
#pragma optimization_level 4
#define PLAYER_ID(i) (((NetMiniData *)((NetListedView *)w)->rec[i].info)->id)
/* Brings the player into the room the automatic room search joined. Steps 0 and 1 fade the screen and the music out
   over 16 frames (about half a second at 30 a second). Steps 2 and 3 tell the server we enter the room's match and
   wait for its answer. Step 4 loads the floor's camera spot and song, and brings the other players' little figures
   into the room. Step 5 waits 0x3C frames (2 seconds), fades the screen in and brings our own figure in. Step 6
   starts the countdown to the match (the work's unk95C: 0x708 * 2 frames, 2 minutes) when the room holds a match
   (unk94E), moves the room on to its next stage, and turns on the idle-time and connection checks (unk456).
   Runs every frame of the joined room's first stage (AutoRoom_RunFrame); the player watches the room fill.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MatchStart_Run(NetFrontWork *w) {
    s32 i;
    u16 *count;
    s32 floor;

    switch (w->step3) {
    case 0:
        /* Step 0: fade the screen and the music out. */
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
        /* Step 4: the floor's camera spot and song (the work's unk6 is the chosen scenario entry, which picks the
           song); bring the other players' figures into the room. The original passes unk6 to the first two as well,
           which take nothing. */
        LobbyCamera_LoadSpot(w->unk6);
        create_overlay_draw_item_26(w->unk6);
        start_ADXT_archive_member(0, D_005DB040[w->unk6].id, 0);
        configure_stream_channel_level_ramp(0, 0x7F, 1);
        floor = cnLbc_CheckInFloorOrder(2) - 1;
        /* Code note: i is set to 0 before the count is looked up, as in the original. */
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
        /* Step 6: start the 2-minute countdown when the room holds a match; move the room on either way. */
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

/* Starts File 1's automatic room choice (screen 13, where the game finds a room for the player) from its first
   stage, the list of lobbies. It clears the screen's steps, its background work, the lobby area and floor chosen and
   the plaza list.
   Runs when the player chooses the automatic room choice on File 1's top menu (TopMenu_RunStep).
   Name: worked out from what it does (first given by a fan's label list).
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

/* Moves File 1's automatic room choice (screen 13) on to its second stage, the room search, once the player is in a
   lobby. It keeps the lobby area and clears the steps, the background work, the floor and the plaza list.
   Runs when the server lets the player into the lobby (LobbyEntry_OnResult).
   Name: worked out from what it does (first given by a fan's label list).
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

/* Takes the player out of a room that has closed during File 1's automatic room choice. It sets the screen to its
   joined-room stage, step 3 (leave the room after a fade), clears the background work and the busy mark, closes the
   on-screen keyboard and marks the server's "room closed" note (byte 0x459) as handled (2). With reopen set it also
   sets the work's bytes 0x443 and 0x49C to 1 (what they do here is not known yet).
   Runs when FrontEnd_HandleRequests finds the "room closed" note on screen 13.
   Name: worked out from what it does (first given by a fan's label list).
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
        w[NFU(0x49C)] = 1;
    }
    NetFront_ResetBackground((u8 *)w);
    clear_task_busy_flag((u8 *)w);
    w[0x43D] = -1;
    w[0x43E] = 0;
    SoftKeyboard_exit();
    w[0x459] = 2;
}

/* Takes the server's answer to "let me into this lobby" (request 5) for File 1's automatic room choice. Let in: the
   choice moves on to its room search. Refused: the message on screen (box 0x4C) closes and the player goes back to
   the lobby (screen 11).
   Runs when the server answers the request LobbyList_Step sends.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void LobbyEntry_OnResult(NET_RES(res)) {
    NET_RES_TAKE(res)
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

/* Takes the server's answer to "send me the list of rooms" (request 8 in File 1, 9 in File 2). On success it fills the
   plaza list (PlazaInfo) with each room's number, status, player count, name, join counts, password setting and
   settings word. Done or failed, it moves the screen on to its next step (picking a room) with 0x708 frames (60
   seconds at 30 a second) for the pick (the work's unk970); on failure it also keeps the server's message. A
   progress answer (2) only reads the progress count.
   Runs when the server answers PlazaList_Request (File 1's automatic room search) or RoomList_Open (File 2's room
   entry).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void PlazaList_OnResult(NET_RES(res)) {
    NET_RES_TAKE(res)
#if defined(VERSION_F1_US) || (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))
/* match: US File 1 and File 2's US and PAL discs read the second byte where it is used */
#define PLAZA_SUB res.unk1[0]
#else
#define PLAZA_SUB sub
    s8 sub = res.unk1[0];
#endif

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(8, 9)) {
        if (res.val == 2) {
            switch ((s8)PLAZA_SUB) {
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

/* Takes the server's answer to the shorter "send me the list of rooms" request. On success it fills the plaza list
   (PlazaInfo) with each room's number, status, password setting and settings word, and in File 2 its player count
   too; it reads no names, unlike PlazaList_OnResult. Done or failed, it moves the screen back to picking a room with
   0x708 frames (60 seconds at 30 a second) for the pick and clears the inner steps; on failure it also keeps the
   server's message.
   Runs when the server answers the request a refused room entry sends (QuickEntry_Enter in File 1,
   Room_StepMakeAndEnter in File 2).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void PlazaListShort_OnResult(NET_RES(res)) {
    NET_RES_TAKE(res)
#ifdef VERSION_F1_US    /* match: US File 1 reads the second byte where it is used */
#define ROOMS_SUB res.unk1[0]
#else
#define ROOMS_SUB sub
    s8 sub = res.unk1[0];
#endif

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(8, 9)) {
        if (res.val == 2) {
            switch ((s8)ROOMS_SUB) {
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
#if defined(VERSION_F2) || defined(VERSION_F1_US)   /* US File 1 reads the counts as File 2 does */
                u8 *counts = (u8 *)&p->joined;
#endif

                p->number = i + 1;
#if defined(VERSION_F2) || defined(VERSION_F1_US)   /* US File 1 reads the counts as File 2 does */
                Lobby_ReadRoomJoinedUsers(i + 1, counts);
#endif
                cnLBS_Get_RoomStatus(i + 1, &p->status);
                cnLBS_Get_RoomPasswordInfo(i + 1, &p->pwinfo);
                cnLBS_Get_RoomProperty(i + 1, &p->prop);
#if defined(VERSION_F2) || defined(VERSION_F1_US)   /* US File 1 reads the counts as File 2 does */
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

/* Takes the server's answer to our short record (our character, scenario and play statistics). Once the answer is a
   success or an error (-1), it stops waiting and moves the room steps on one step.
   Runs when the server answers the record QuickEntry_Enter, QuickEntry_MakeRoom or Room_StepMakeAndEnter sends.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void on_user_mini_data_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0xC, 0xD)) {
        if (res.val == 0 || res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0]++;
        }
    }
}

void cnLBS_Get_ServerMessage(void *);

/* Takes the server's answer to "let me into this room". Let in: the room steps move on one step. Refused: it keeps the
   server's message and goes to step 5, which asks to leave the room.
   Runs when the server answers the entry QuickEntry_Enter or Room_StepMakeAndEnter asks for.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void on_room_entry_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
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

/* Takes the server's answer to "I am leaving this room" (request 0x13 in File 1, 0x14 in File 2). Left: it goes to step
   7, which reads the room list again, and clears the room entry's outcome (unk979). Failed: the online session ends
   ("connection ended" screen 6, reason 4).
   Runs when the server answers Room_RequestLeave, after a refused room entry.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void RoomLeave_OnResult(NET_RES(res)) {
    NET_RES_TAKE(res)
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

/* Takes the server's answer to "make me a new room" (request 9 in File 1, 10 in File 2). Made: it marks that the
   room holds a match (unk94E) and moves on one step. Error (-1): it keeps the server's message and goes back to
   picking a room, with 0x708 frames (60 seconds at 30 a second) for it.
   Runs when the server answers step 0 of QuickEntry_MakeRoom.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_005D3010(NET_RES(res)) {
    NET_RES_TAKE(res)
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

/* Takes the server's answer to "send me this floor's room rules" (request 0xA in File 1, 0xB in File 2). Read: it
   moves on one step. Error (-1): it goes back to picking a room, with 0x708 frames (60 seconds at 30 a second) for
   it.
   Runs when the server answers step 2 of QuickEntry_MakeRoom.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void RoomRules_OnResult(NET_RES(res)) {
    NET_RES_TAKE(res)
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

/* Takes the server's answer to the new room's name, password and rules (request 0xB): it stops waiting and moves
   on one step.
   Runs when the server answers step 7 of File 1's QuickEntry_MakeRoom.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void func_005D3170(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xB)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}

/* Takes the server's answer to the room's settings word (request 0xD): it stops waiting and moves on one step.
   Runs when the server answers step 9 of File 1's QuickEntry_MakeRoom.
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

/* Takes the server's answer to "who is in this room". It clears our copy of the room members (gRoomMembers), and on
   success reads the member list of each of the four places the room screen lists.
   Runs when the server answers the first of the requests Room_RequestLists sends as the player enters a room.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void RoomMembers_TakeAllRooms(NET_RES(res)) {
    NET_RES_TAKE(res)
    s32 i;

#ifdef VERSION_F1_US    /* US File 1 takes the answer only on screen 13, and moves its step on */
    if (gNetFront[0] != 6 && gNetFront[0] == 0xD) {
        gNetFrontStep3[0]++;
#else

    if (gNetFront[0] != 6) {
#endif
        memset(gRoomMembers, 0, US_F1(0xEC0, 0xEA0));
        if (res.val == 0) {
            for (i = 0; i < 4; i++) {
                u8 *r = (u8 *)gNetFront + i * US_F1(0x3B0, 0x3A8);

                cnLBS_Get_RoomMemberList(i, r + BY_GAME(F1_US(0x2C24, 0x2E34), F2_WEST(0x2E6C, 0x309C)), r
                                         + BY_GAME(F1_US(0x2C2C, 0x2E44), F2_WEST(0x2E74, 0x30AC)),
                        r + BY_GAME(F1_US(0x2C40, 0x2E58), F2_WEST(0x2E88, 0x30C0)));
            }
        }
    }
}

/* Takes the server's answer to "how many players are in this room". On success it copies the count into the room's
   entry in the plaza list (PlazaInfo); on failure it clears the floor's mark in the plaza marks (D_006294A6).
   Runs when the server answers the second of the requests Room_RequestLists sends.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void RoomMembers_TakeAnswer(NET_RES(res)) {
    NET_RES_TAKE(res)
#ifdef VERSION_F1_US    /* US File 1 takes the answer only on screen 13, and moves its step on */
    if (gNetFront[0] != 6 && gNetFront[0] == 0xD) {
        s32 n;

        gNetFrontStep3[0]++;
        n = gLobbyFloor[0];
#else
    if (gNetFront[0] != 6) {
        s32 n = gLobbyFloor[0];
#endif

        if (res.val == 0) {
            Lobby_ReadRoomJoinedUsers(n, (u8 *)&PlazaInfo[n - 1].joined);
        } else {
            D_006294A6[n].unk0 = 0;
        }
    }
}

/* Takes the server's answer to "who has entered this room's match". On success it reads which room the server
   named last, then that room's two counts of players waiting to start a game (into the work's unk452 and unk454);
   on failure both counts go to 0.
   Runs when the server answers the last of the requests Room_RequestLists sends.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void MatchEntry_TakeJoinAnswer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (res.val == 0) {
#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)
        u16 num; /* SLUS_207.65 keeps the room number in a local of its own */

        cnetGet_Room_LastRecvNumber(&num);
        cnLBS_Get_MatchEntryJoinUser(num, D_0062E682, D_0062E684);
#else
        cnetGet_Room_LastRecvNumber((u16 *)((u8 *)&res + 6));
        cnLBS_Get_MatchEntryJoinUser(res.unk6, D_0062E682, D_0062E684);
#endif
    } else {
        D_0062E682[0] = 0;
        D_0062E684[0] = 0;
    }
}

/* Takes the server's answer to "enter me in this room's match" (request 0x16 in File 1, 0x17 in File 2). Entered: the
   steps move on one. Refused: the room goes to its step 3 from the start.
   Runs when the server answers the entry MatchStart_Run (File 1) or Room_StepReadMembers (File 2) asks for.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void on_match_entry_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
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

/* Takes the server's answer to "I am leaving this room" (request 0x18 in File 1, 0x19 in File 2) when the player
   leaves a joined room. Left: the steps move on one. Failed: the online session ends ("connection ended" screen 6,
   reason 4).
   Runs when the server answers leave_joined_room_after_fade (File 1) or Room_StepLeave (File 2).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_005D3450(NET_RES(res)) {
    NET_RES_TAKE(res)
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

/* Sets one picture of the character choice screen up from its entry in a table: which picture page and part, where
   on screen and how big, shown and with no tint, and remembers that place and size as its start. It is the online
   program's copy of the title screen's set-up, minus one byte the online screen does not use.
   Runs for each picture CharSelect_Init sets up.
   Name: worked out from what it does.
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

/* Gets the character choice screen ready. It loads the start sounds, font 6 and its text list, sets a black
   background, clears the four players' characters, costumes and models in the start-up details (one player, no
   partners), clears the screen's work, loads its 27 pictures, and sets its pictures up: up to 56 from the character
   table (to its end mark 0xFF), then up to 4 more from a second table (D_005ED250).
   Runs when the player opens the character choice from File 1's top menu (CharSelect_RunTask).
   Name: worked out from what it does (first given by a fan's label list).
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

/* Cleans up after the character choice: stops the three music streams, frees the screen's 27 pictures (0x1B) and
   loads the lobby's font again.
   Runs when the character choice closes (CharSelect_RunChoice).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void release_char_selection_assets(void) {
    stop_three_stream_channels();
    release_selection_textures(0x1B);
    load_font_and_start_text_list(7);
}

s32 Sprite2D_DrawTexRectScreen(Sprite2D *s);

void load_demo_common_textures(void *);

/* Gets the opening pictures of a chosen game ready. It clears their 0x218-byte work and notes v there: 0 shows the
   pictures (the way in from the top menu's character choice, which also loads the title screen's six pictures they
   use), 1 skips them (the other ways in).
   Runs before func_005D4A70 plays them (CharSelect_RunTask with 0; CharList_RunTask and RoomSettings_AskReturn
   with 1).
   Name: worked out from what it does.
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

/* Ends the opening pictures: moves func_005D4A70 to its next step, restarts its frame count, starts the chosen
   scenario's short film looping and starts screen fade 10 (the fade table's 10th entry).
   Runs once, when the pictures are done or skipped (func_005D4A70).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
static inline void StartFadeOut(NetBootWork *w) {
    w->step++;
    w->frames = 0;
    Movie_LoopFile(func_0034B080(D_002F88B3[0]));
    AreaFade_Start(0xA);
}

/* Plays the opening pictures of the game the player chose, then hands back to the screen that called it. Step 0
   runs the pictures (DemoWork_StepPictures) until they reach their last step, 5, unless they are skipped, then
   starts the scenario's short film (StartFadeOut). Step 1 counts frames: at 0x6E (about 3.7 seconds at 30 a
   second) it starts screen fade 9, at 0x78 (4 seconds) it ends the film and loads the font again. Step 2 frees the
   title screen's pictures if they were loaded. Step 3 resets the fades. Out: 1 once it is done, else 0.
   Runs every frame of the "opening pictures" steps of CharSelect_RunTask, CharList_RunTask and
   RoomSettings_AskReturn.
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

/* Draws one flat picture on screen: picture tex (nothing when it is 0) at the place and size s gives. It is the
   online program's copy of the title screen's draw_title_picture.
   Runs every frame for each shown opening picture (DemoWork_StepPictures).
   Name: worked out from what it does.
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

/* Moves the opening pictures on one frame and draws them. The player sees four pictures: a back picture, a frame that
   opens up from a thin line, a white flash inside it that fades as it widens, and the back pictures dimming to grey.
   Steps: 0 set the four pictures up; 1 open the frame; 2 fade the flash; 3 dim the colours; 4 hold for 60 frames
   (2 seconds at 30 a second); 5 done (func_005D4A70 waits for this step). Every frame it draws the shown pictures.
   Runs every frame of step 0 of func_005D4A70, unless the pictures are skipped.
   Name: worked out from what it does (the lobby's smaller copy of the title screen's menu pictures).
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
        /* Step 4: hold for 60 frames (2 seconds). */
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

/* Fills in the login ID and password to keep, from what the player typed on the web page they saved from. The page's
   number (gBrowserWork->loginSave) picks which fields: 0xB and 0x33 the typed ID with a blank password, 0xC the
   typed ID and password, 0x1F the typed name with a blank password, 0x20 the typed name and its password, 0x34 only
   the new password, 0x50 nothing; 0x52 clears both the kept and the typed ID and password.
   Runs when the player keeps a changed login (step 3 of Account_SaveChanged).
   Name: from Monster Hunter 1 (its function of this name has 95% the same code).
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

/* Saves a changed login (ID and password) to the memory card, a step a frame. Steps 0 to 2 wait a frame each. Step 3
   keeps a copy of the old ID (11 bytes from byte 0x960 of the settings file, CNFile) and password (9 bytes from
   0x96B), fills in the new ones (BsMcSetupIDPW) and copies them into the file. Step 4 saves (SaveNetFileBr): on
   success it goes on to step 5, which closes the message box; on failure it puts the old ID and password back and
   closes the box. Steps 0x64 and 0x65 (100 and 101) are a short way out: a frame's wait, then the box closes.
   Runs every frame while the web page's login question saves the answer (Dialog_SaveLogin).
   Name: worked out from what it does.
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

/* Puts up the web page's message box (box kind 4) showing error v.
   Runs when a memory card save made from a web page fails (SaveNetFileBr, with the error from mc_bs_chg).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_005D5B30(s32 v) {
    gBrowserWork->dlgBoxKind = 4;
    gBrowserWork->errorKind = v;
}

s32 FriendList_PutName(u8 *, u8 *, u8 *);
void FriendList_CountName(u8 *, u8 *);

#ifdef VERSION_F2
/* Step 2 of bringing the friend list up to date after a game: adds each newly met player (the rows
   FriendList_ScanPlayers found) to the spare copy of the friend list, counting the meeting for each one the list had
   room for, and moves on one step. When any went on the list, it restarts the friend timers (FriendTimers_Fill) so the
   new friends are looked up soon.
   Runs once, from dispatch_contact_reconcile.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 FriendList_MergeFound(u8 *w, s8 *s) {
    s32 i;
    s32 found = 0;

    for (i = 0; i < s[5]; i++) {
        u8 *e = &gFoundFriends[i * NET_FRIEND_SIZE];
#ifdef VERSION_F1_US
        u8 *key = e + NET_KEY_OFS;

        if (FriendList_PutName(tmp_friend_data, e, key) != -1) {
#else

        if (FriendList_PutName(tmp_friend_data, e, e + NET_ID_LEN) != -1) {
#endif
            found = 1;
#ifdef VERSION_F1_US
            FriendList_CountName(tmp_friend_data, key);
#else
            FriendList_CountName(tmp_friend_data, e);
#endif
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
/* Step 2 of bringing the friend list up to date after a game: adds each newly met player (the rows
   FriendList_ScanPlayers found) to the spare copy of the friend list, counting the meeting for each one the list had
   room for, and moves on one step. File 1 has no friend timers, so nothing is restarted.
   Runs once, from dispatch_contact_reconcile.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 FriendList_MergeFound(u8 *w, s8 *s) {
    s32 i;

    for (i = 0; i < s[5]; i++) {
        u8 *e = &gFoundFriends[i * NET_FRIEND_SIZE];
#ifdef VERSION_F1_US
        u8 *key = e + NET_KEY_OFS;

        if (FriendList_PutName(tmp_friend_data, e, key) != -1) {
#else

        if (FriendList_PutName(tmp_friend_data, e, e + NET_ID_LEN) != -1) {
#endif
#ifdef VERSION_F1_US
            FriendList_CountName(tmp_friend_data, key);
#else
            FriendList_CountName(tmp_friend_data, e);
#endif
        }
    }
    s[0]++;
    return 0;
}
#endif

/* A friend list row (0x30 bytes). */
typedef struct { char name[NET_ID_LEN]; char comment[0x10]; s32 unk18; u8 unk1C[0x14]; } NetFriend;
typedef struct { s8 step; u8 unk1[4]; s8 count; } NetFriendStep;
s32 find_first_name_row(void *, u8, char *);

/* Step 1 of bringing the friend list up to date after a game: looks at the four players of the game just played,
   skipping empty places and the player themself. A player already on the friend list gets their latest comment and
   one more meeting counted (unless their count is switched off, -1). A new player who allows it goes on the list of
   newly met players (gFoundFriends) for step 2 to add. It first copies the friend list into its spare copy, which
   these changes go into.
   Runs once, from dispatch_contact_reconcile.
   Name: worked out from what it does.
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
        if (US_F1(comment, name)[0] != 0 && strcmp(D_008B9120, US_F1(comment, name)) != 0) {
            n = find_first_name_row(tmp_friend_data, 0x32, US_F1(comment, name));
            if (n != -1) {
                NetFriend *f = &((NetFriend *)tmp_friend_data)[n];
                s32 *met;

                strncpy(f->comment, comment, 0x10);
                met = &f->unk18;
                if (*met != -1) {
                    (*met)++;
                }
            } else if (add != 0) {
                strncpy(((NetFriend *)gFoundFriends)[s->count].name, name, NET_ID_LEN);
                strncpy(((NetFriend *)gFoundFriends)[s->count].comment, comment, 0x10);
                ((NetFriend *)gFoundFriends)[s->count].unk18 = 0;
                s->count++;
            }
        }
    }
    s->step++;
    return 0;
}
#if defined(VERSION_F1_US) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
#undef D_008B9120
#endif

/* Step 4 of bringing the friend list up to date after a game: saves it. Step 0 copies the spare friend list (with the
   changes) into the settings file. Step 1 saves to the memory card (SaveNetFile_ForLobby) until it answers: on
   failure the changes are thrown away (the list in use is copied back over the spare copy); on success the spare copy
   becomes the list in use. Out: 1 once done, else 0.
   Runs every frame of that step, from dispatch_contact_reconcile.
   Name: worked out from what it does.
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

/* Step 3 of bringing the friend list up to date after a game: shows the lobby's ready-made message 0x7A for 0x3C
   frames (2 seconds at 30 a second), closes it (box 0x4C) and moves on to the save.
   Runs every frame of that step, from dispatch_contact_reconcile.
   Name: worked out from what it does (the name's "one second" is wrong: the wait is 2 seconds).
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
/* Takes the server's answer to "send me the list of lobbies" (request 7). On success it reads, for each lobby, its
   number, status, player count and explanation into the lobby list (no names), and moves the screen on one step;
   on failure it keeps the server's message. A progress answer (2) is skipped.
   Runs when the server answers the request LobbyList_Step sends.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void LobbyList_TakeReply(NET_RES(res)) {
    NET_RES_TAKE(res)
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
/* The first stage of File 1's automatic room choice: gets the player into a lobby. Step 0 asks the server for the list
   of lobbies (request 7), ends the film on screen and loads the font again, clears the small jobs on screen and the
   lobby's figures, and fades the screen in. Steps 1 and 3 wait for the server's answers. Step 2 notes the lobby area of
   the chosen scenario entry (from the downloaded scenario records), asks to enter the lobby the player chose (request
   5; LobbyEntry_OnResult takes the answer) and gives the room search 0x708 frames (60 seconds at 30 a second). The
   loading picture shows the whole time.
   Runs every frame of that stage (dispatch_auto_room_flow).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void LobbyList_Step(s8 *w) {
    Loading_DrawPicture();
    w[0x44A] = 1;
    switch (w[0xF]) {
    case 0:
        /* Step 0: ask for the list of lobbies. */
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
        /* Steps 1 and 3: wait for the server's answer. */
        wait_request_or_leave();
        break;
    case 2:
        /* Step 2: ask to enter the chosen lobby; the room search then has 60 seconds. */
        gLobbyArea[0] = read_profile_record_byte_two_when_valid(w[6]);
        start_request_timeout();
        w[0x42B] = 5;
        cnLBS_LobbyEntry((u16)cnLbc_CheckInFloorOrder(1), LobbyEntry_OnResult);
        w[0xF]++;
        w[NFU(0x49C)] = 0;
        *(s32 *)(w + NFU(0x970)) = 0x708;
        break;
    }
}

/* The first step of File 1's automatic room search: asks for the list of rooms. Step 0 resets the list's cursor and
   chosen entry, turns the idle-time and connection checks off (byte 0x456) and clears the small jobs on screen and
   the lobby's figures. Step 1 clears the 30 entries of the plaza list, numbers them 1 to 30 and asks the server for
   them (request 8; PlazaList_OnResult takes the answer). Step 2 waits for it.
   Runs every frame of step 0 of the room search (dispatch_auto_room_search).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void PlazaList_Request(s8 *w) {
    s32 i;

    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        w[0x445] = 0;
        w[0x444] = 0;
        w[NFU(0x94C)] = 0;
        w[0x456] = 0;
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
#ifdef VERSION_F1_US
        w[NFU(0x94E)] = 0; /* US File 1 also clears this flag (SLUS_207.65 0x5EF200) */
#endif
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
