/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > rooms and floors > game_start.c */
/* NETWK.BIN: leaving the lobby for a game. When a room's game starts, the game start screen reads the match information
   from the lobby server (the room, its players and their characters), loads the players' pictures, logs out of the
   lobby server and hands over to the game. Also here: the member notice (a message shown on entering the lobby, the
   game's own or the server's), entering the lobby's levels, and the memory card check the lobby uses. The screens run
   as phases and steps kept in the front end's work (NetFrontWork, gNetFront): a phase is what the screen is doing, a
   step a stage of it, one stage each frame or more.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_ver.h"
#include "common.h"
#include "netwk_widget.h"
#include "netwk_yn.h"
#include "netwk_message_boxes.h"
#include "capcom/lbnet_proto.h"
#include "gamedecl.h"
#include "keyboard_functions.h"
#include "mcjob.h"
#include "netwk_f2_screens.h"
#include "online_decls.h"
#include "online_game_session_decls.h"
#include "lobby_accounts_and_records_decls.h"
#include "online_lobby_decls.h"
#include "shared_decls.h"
#include "engine_drawing_decls.h"
#include "online_lobby_friends_and_mail_decls.h"
#include "game_start_decls.h"

void read_match_info(NetFrontWork *w);
void close_intro_message(s8 *w);
void take_match_characters(NetFrontWork *w);
void leave_lobby_for_game(NetFrontWork *w);
void reread_match_info(NetFrontWork *w);
void leave_lobby_after_reread(NetFrontWork *w);

/* What cnLBS_Get_MatchInfomation fills (a CNET_W5D4): a header, then four rooms. */
typedef struct {
    u8 count;                       /* 0x0 */
    u8 unk1;                        /* 0x1 */
    u8 name[0x10];                  /* 0x2 */
    u8 unk12;
    s8 unk13[BY_GAME(3, 0x12)];     /* 0x13 */
    u8 unk13end[0x114 - 0x13 - BY_GAME(3, 0x12)];
    u8 rooms[0x634 - 0x114];        /* 0x114: four MatchRoom */
} MatchInfo;

/* One room of MatchInfo, addressed from the answer's start plus its index times 0x148. */
typedef struct {
    u8 unk0[0x114];
    char name[8];                   /* 0x114 */
    char unk11C[0x14];              /* 0x11C */
    u8 info[0xF0];                  /* 0x130 */
    u8 unk220[0x240 - 0x220];
    u16 unk240;                     /* 0x240 */
    s32 unk244;                     /* 0x244 */
} MatchRoomRow;

#define MATCH_ROOM_SIZE 0x148

s8 classify_member_field(void *, s32, s8, s8);
void on_match_info_answer(NetResult);
void load_lobby_player_textures(s32, s32, s32);
void spawn_screen_widgets(void);
void on_logout_answer(void);

void open_member_notice_text();
void leave_member_notice();
void leave_member_notice_late();
void start_member_notice();
void wait_member_notice();
void end_member_notice();
void reset_to_frontend_mode_11();
void on_enter_levels_answer(NetResult);
s32 alloc_menu_widget_obj(ObWidgetDef *);


/* Opens the screen shown before the game starts: closes the keyboard and any message box, and clears the match
   information.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void start_game_start_screen(u8 *w) {
    w[0] = 5;
    w[1] = 0;
#ifdef VERSION_F2
    w[0xE] = 0;
#else
    if (D_008B90A3[0] == 0) {
        w[0xE] = 0xA;
    } else {
        w[0xE] = 0;
    }
#endif
    w[0xF] = 0;
    w[0x10] = 0;
    w[0x11] = 0;
    NetFront_ResetBackground(w);
    w[0x443] = 2;
    clear_task_busy_flag(w);
    request_modal_close_by_id_or_all_marker(0x4C);
    SoftKeyboard_exit();
    memset(((NetListedView *)w)->match, 0, sizeof(((NetListedView *)w)->match));
}

/* Counts the timer down, then goes on to the next phase with 150 frames (5 seconds) on the timer.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void wait_then_next_phase(u8 *w) {
    (*(s16 *)(w + 0x16))--;
    if (*(s16 *)(w + 0x16) < 0) {
        (*(s8 *)(w + 0xE))++;
        w[0xF] = 0;
        *(s16 *)(w + 0x16) = 0x96;
    }
}

/* Runs a frame of the game start screen: its current phase (byte 0xE of the work), unless a request to the server is
   being handled. Phases: 0 read the match information, 1 close the first message, 2 take the players' characters, 3
   wait, 4 leave the lobby for the game; 10 and 11 the same after reading the information again.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void run_game_start_screen(u8 *w) {
    if (FrontEnd_HandleRequests(w) == 0) {
        switch ((s8)w[0xE]) {
        case 0:
            read_match_info((NetFrontWork *)w);
            break;
        case 1:
            close_intro_message((s8 *)w);
            break;
        case 2:
            take_match_characters((NetFrontWork *)w);
            break;
        case 3:
            wait_then_next_phase(w);
            break;
        case 4:
            leave_lobby_for_game((NetFrontWork *)w);
            break;
        case 10:
            reread_match_info((NetFrontWork *)w);
            break;
        case 11:
            leave_lobby_after_reread((NetFrontWork *)w);
            break;
        }
    }
}

/* Takes the match information read from the lobby into the screen's room list and moves to the next phase.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
static inline void TakeMatchInfo(NetFrontWork *w) {
    MatchInfo info;
    s8 *tail;
    s32 i;

    w->step++;
    w->step2 = 0;
    cnLBS_Get_MatchInfomation(&info);
    w->unk960 = info.count;
    D_0023C0B4 = info.unk1;
    memcpy((u8 *)w + BY_GAME(0x522, 0x536), info.name, 0x10);
    memcpy(D_008B9110, info.name, 0x10);
    for (i = 0; i < w->unk960; i++) {
        MatchRoomRow *r = (MatchRoomRow *)((u8 *)&info + i * MATCH_ROOM_SIZE);

        strcpy(((NetListedView *)w)->match[i].name, r->name);
        strcpy(((NetListedView *)w)->match[i].unk288, r->unk11C);
        memcpy(((NetListedView *)w)->match[i].info, r->info, 0xF0);
        ((NetListedView *)w)->match[i].unk38C = r->unk240;
        ((NetListedView *)w)->match[i].unk3A4 = r->unk244;
    }
    tail = info.unk13;
    w->unk498 = tail[0];
    w->unk499 = tail[1];
    w->unk49B = tail[2];
#ifdef VERSION_F2
    w->unk49C = tail[3];
    w->unk49D = tail[4];
    w->unk49E[0] = tail[5];
    w->unk49E[1] = tail[6];
    w->unk49E[2] = tail[7];
    w->unk49E[3] = tail[8];
    w->unk49E[4] = tail[9];
    w->unk49E[5] = tail[10];
    w->unk49E[6] = tail[16];
    w->unk49E[7] = tail[17];
    D_0086BDF0[0] = tail[14];
    D_0086BDF1[0] = tail[15];
    w->unk49A = w->unk499;
    w->unk49A = classify_member_field(((NetListedView *)w)->match, PlazaTable_Get(0), w->unk960, w->unk6);
#endif
}

/* match: with loop-invariant motion &info is hoisted out of the room loop, which the original recomputes (both
   callers of TakeMatchInfo) */
/* Shows a message, reads the match information and takes it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void read_match_info(NetFrontWork *w) {
    switch (w->step2) {
    case 0:
        w->step2++;
        w->countdown = 0x4C;
        create_predefined_modal_text_callback(0x62);
        break;
    case 1:
        w->countdown--;
        if (w->countdown < 0) {
            w->step2++;
        }
        break;
    case 2:
        w->step2++;
        start_request_timeout();
        w->awaitedRequest = BY_GAME(0x19, 0x1A);
        cnLBS_Read_MatchInfomation(on_match_info_answer);
        break;
    case 3:
        wait_request_or_leave();
        break;
    case 4:
        TakeMatchInfo(w);
#ifndef VERSION_F2
        w->unk49A = 0;
#endif
        break;
    }
}


/* Waits a moment, closes the message and waits again before the next phase.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void close_intro_message(s8 *w) {
    switch (w[0xF]) {
    case 0:
        w[0xF]++;
        *(s16 *)(w + 0x16) = 0xA;
        fade_screen_out(0, 0xA);
        break;
    case 1:
        if (--*(s16 *)(w + 0x16) < 0) {
            clear_overlay_callback_pool();
            w[0xF]++;
            *(s16 *)(w + 0x16) = 2;
            Movie_EndAndLoadFont();
        }
        break;
    case 2:
        if (--*(s16 *)(w + 0x16) < 0) {
            w[0xE]++;
            w[0xF] = 0;
        }
        break;
    }
}

/* Lists each match player's character and loads their pictures.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void take_match_characters(NetFrontWork *w) {
    s32 i;

    switch (w->step2) {
    case 0:
        w->step2++;
        memset(D_0023C234, -1, 4);
        for (i = 0; i < w->unk960; i++) {
            if (((NetMiniData *)((NetListedView *)w)->match[i].info)->kind != 0) {
                D_0023C234[i] = 8;
            } else {
                D_0023C234[i] = ((NetMiniData *)((NetListedView *)w)->match[i].info)->id;
            }
        }
        load_lobby_player_textures(0, 0, (s32)D_0023C234);
        w->unkC = ((NetListedView *)w)->unk1AC0;
        w->unk9 = ((NetListedView *)w)->unk1AC2;
        w->unk8 = ((NetListedView *)w)->unk1AC4;
        break;
    case 1:
        w->step++;
        w->step2 = 0;
        w->countdown = 0xA;
        fade_screen_in(0, 0xA);
        spawn_screen_widgets();
        break;
    }
}


/* Leaves the lobby for the game: fades the sound and screen out, logs out of the lobby server, then takes the room's
   players and starts the game.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void leave_lobby_for_game(NetFrontWork *w) {
    switch (w->step2) {
    case 0:
        /* Step 0: start fading the sound out (runs on into step 1). */
        w->step2++;
        configure_stream_channel_level_ramp(0, 0, 0x10);
        /* fallthrough */
    case 1:
        /* Step 1: when the timer runs out, fade the screen and stop the music. */
        if (--w->countdown < 0) {
            w->step2++;
            w->countdown = 0xA;
            fade_screen_out(0, 0xA);
            stop_music();
        }
        break;
    case 2:
        /* Step 2: clear the screen's callbacks (functions run each frame). */
        if (--w->countdown < 0) {
            w->step2++;
            clear_overlay_callback_pool();
        }
        break;
    case 3:
        /* Step 3: log out of the lobby server. */
        if (--w->countdown < 0) {
            w->step2++;
            start_request_timeout();
            w->awaitedRequest = BY_GAME(0x1A, 0x1B);
            cnLBS_LogoutLobbyServer(on_logout_answer);
        }
        break;
    case 4:
        /* Step 4: wait for its answer (on_logout_answer moves on). */
        wait_request_or_leave();
        break;
    case 5:
        /* Step 5: take the room's players and start the game. */
        D_008B910C[0] = 1;
        gLobbyEntryKind[0] = 3;
#ifdef VERSION_F2
        D_0086BDEC[0] = cnLbc_CheckInFloorOrder(0);
        Match_TakeRoomMembers((u8 *)w);
#else
        Match_TakeRoomMembers((u8 *)w);
        func_00821B50(0);
#endif
        enter_lobby_screen_mode_4();
        break;
    }
}

/* Reads the match information again and takes it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void reread_match_info(NetFrontWork *w) {
    switch (w->step2) {
    case 0:
        w->step2++;
        start_request_timeout();
        w->awaitedRequest = BY_GAME(0x19, 0x1A);
        cnLBS_Read_MatchInfomation(on_match_info_answer);
        break;
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        TakeMatchInfo(w);
#ifndef VERSION_F2
        w->unk49A = classify_member_field(((NetListedView *)w)->match, resolve_session_profile_blob_workspace(),
                                      w->unk960, w->unk6);
#endif
        break;
    }
}


/* Does the same as leave_lobby_for_game after the match information was read again.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void leave_lobby_after_reread(NetFrontWork *w) {
    switch (w->step2) {
    case 0:
        w->step2++;
        configure_stream_channel_level_ramp(0, 0, 0x10);
        /* fallthrough */
    case 1:
        w->step2++;
        w->countdown = 0xA;
        fade_screen_out(0, 0xA);
        break;
    case 2:
        if (--w->countdown < 0) {
            w->step2++;
            clear_overlay_callback_pool();
#ifndef VERSION_F2
            clear_lobby_avatar_slots();
#endif
        }
        break;
    case 3:
        if (--w->countdown < 0) {
            w->step2++;
            start_request_timeout();
            w->awaitedRequest = BY_GAME(0x1A, 0x1B);
            cnLBS_LogoutLobbyServer(on_logout_answer);
        }
        break;
    case 4:
        wait_request_or_leave();
        break;
    case 5:
        D_008B910C[0] = 1;
        gLobbyEntryKind[0] = 3;
#ifdef VERSION_F2
        D_0086BDEC[0] = cnLbc_CheckInFloorOrder(0);
        Match_TakeRoomMembers((u8 *)w);
#else
        Match_TakeRoomMembers((u8 *)w);
        func_00821B50(0);
#endif
        enter_lobby_screen_mode_4();
        break;
    }
}

/* Runs the member notice screen's current step.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void run_member_notice(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        start_member_notice(o);
        break;
    case 1:
        open_member_notice_text(o);
        break;
    case 2:
        wait_member_notice(o);
        break;
    case 3:
        end_member_notice(o);
        break;
    case 4:
        leave_member_notice(o);
        break;
    case 5:
        leave_member_notice_late(o);
        break;
    }
}

/* First step of the member notice: moves on a step, stops the music and fades the screen out.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void start_member_notice(u8 *w) {
    (*(s8 *)(w + 0xE))++;
    stop_music();
    fade_screen_out(0, 1);
}

/* Shows the member notice: the game's own message, or the server's text.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void open_member_notice_text(NetFrontWork *w) {
    w->step++;
    w->countdown = 0;
    clear_overlay_callback_pool();
    enable_special_black_overlay_pass();
    if (w->step4 == 0) {
        create_predefined_modal_text_callback(0x4A);
    } else {
        create_modal_for_tagged_text(0x14, (u8 *)w + BY_GAME(0x5C8, 0x5E4));
    }
    w->countdown = 0xA;
    fade_screen_in(0, 0xA);
}

/* Keeps the member notice up for five seconds, or until a button is pressed after about a second.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void wait_member_notice(NetFrontWork *w) {
    s16 n = w->countdown++;

    if (n < 0x12C) {
        if (w->countdown < 0x4C) {
            return;
        }
        if (input_pressed(0x30) == 0) {
            return;
        }
    }
    w->step++;
    w->countdown = 0xA;
    fade_screen_out(0, 0xA);
}

/* Waits a moment, then closes the member notice's windows.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void end_member_notice(u8 *w) {
    if (--*(s16 *)(w + 0x16) == 0) {
        (*(s8 *)(w + 0xE))++;
        clear_overlay_callback_pool();
    }
}

/* Leaves the member notice for the screen that enters the lobby's levels.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void leave_member_notice(void) {
    reset_to_frontend_mode_11();
}

/* Does the same as leave_member_notice, as the notice's last step.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void leave_member_notice_late(void) {
    reset_to_frontend_mode_11();
}

/* Opens the member notice screen; arg chooses between the game's message and the server's text.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void open_member_notice_screen(u8 *w, u8 arg) {
    w[0] = 8;
    w[0xE] = 0;
    w[0xF] = 0;
    w[0x10] = 0;
    w[0x11] = arg;
    NetFront_ResetBackground(w);
}

/* Closes the keyboard and goes to the screen that enters the lobby's levels.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void reset_to_frontend_mode_11(NetFrontWork *w) {
    SoftKeyboard_exit();
    w->unk0 = 0xB;
    w->unk1 = 0;
#ifdef VERSION_F2
    w->step2 = 0;
#else
    if (D_008B90A3[0] == 0) {
        w->step2 = 2;
    } else {
        w->step2 = 0;
    }
#endif
    w->step = 0;
    w->step3 = 0;
    w->step4 = 0;
    w->unk12 = 0;
    w->unk13 = 0;
    NetFront_ResetBackground((u8 *)w);
}

/* Screen 11: asks the server to enter the lobby's levels, then fades out for 16 frames and starts the lobby's music. On
   the answer (unk967, set by on_enter_levels_answer) it goes back to the front end's first screen (1) or to screen mode
   4 (2). It waits while FrontEnd_HandleRequests is handling a request.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void enter_lobby_levels(NetFrontWork *w) {
    if (FrontEnd_HandleRequests((u8 *)w) != 0) {
        return;
    }
    switch (w->step2) {
    case 0:
        /* Step 0: send the request. */
        w->step2++;
        start_request_timeout();
        w->awaitedRequest = BY_GAME(0x1B, 0x1C);
        w->unk967 = 0;
        LobbyReq_EnterLevels(0, 0, 0, on_enter_levels_answer);
        break;
    case 1:
        /* Step 1: wait for the answer. */
        wait_request_or_leave();
        break;
    case 2:
        /* Step 2: fade the screen and sound out. */
        fade_screen_out(0, 0xA);
        configure_stream_channel_level_ramp(0, 0, 0x10);
        w->step2++;
        w->countdown = 0x10;
        break;
    case 3:
        /* Step 3: after 16 frames, start the music and go back to step 0. */
        if (--w->countdown < 0) {
            stop_three_stream_channels();
            start_music_if_idle(BY_GAME(0x3D, 3));
            w->step2 = 0;
        }
        break;
    case 4:
        /* Step 4: act on the answer. */
        if ((s8)w->unk967 == 1) {
            w->unk0 = 1;
            w->unk1 = 0;
            w->step = 0;
            w->step2 = 0;
            w->step3 = 0;
            w->step4 = 0;
            w->unk12 = 0;
        } else if ((s8)w->unk967 == 2) {
            enter_screen_mode(4);
        }
        break;
    }
}

/* Creates the screen's widgets from its widget list.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void spawn_screen_widgets(void) {
    ObWidgetDef *d;

    for (d = D_005ECB80; d->unk0 >= 0; d++) {
#ifdef VERSION_F2
        u8 *o = (u8 *)alloc_menu_widget_obj(d);

        if (o == 0) {
            return;
        }
        if (*(u16 *)(o + 0x22) == 0xAD) {
            *(s32 *)(o + 0x34) = -0xA;
            *(s32 *)(o + 0x30) = 2;
        } else {
            *(s32 *)(o + 0x30) = 1;
        }
#else
        if (alloc_menu_widget_obj(d) == 0) {
            return;
        }
#endif
    }
    enable_special_black_overlay_pass();
}


/* Draws text s at (x, y), 1.25 times the usual size; when centred is set it moves it left by half its width (width dots
   a byte).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_big_text(char *s, s32 x, s32 y, s32 centred, s32 width) {
    s16 half;

    x = (s16)(1.25f * x);
    y = (s16)(1.25f * y);
    half = (u32)(width * strlen(s)) >> 1;
    if (centred) {
        x = (s16)((s16)x - half);
    }
    draw_lobby_text((s16)x, (s16)y, 0, s);
}

/* The answer to the match information request: goes on when it worked, else reads the server's message.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void on_match_info_answer(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x19, 0x1A)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep2[0]++;
        } else {
            gNetFrontVars.failState = 1;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* The log-out request's callback: when its answer is still awaited, moves the screen to its next step.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void on_logout_answer(void) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x1A, 0x1B)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep2[0]++;
    }
}

/* The callback of entering the lobby's levels: when its answer is still awaited, goes to step 4 with unk967 set to 1
   on success, else 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void on_enter_levels_answer(NetResult res) {
    NetFrontWork *w = (NetFrontWork *)gNetFront;

    if (gNetFront[0] != 6 && w->awaitedRequest == BY_GAME(0x1B, 0x1C)) {
        w->awaitedRequest = 0;
        w->step2 = 4;
        w->step3 = 0;
        if (res.val == 0) {
            w->unk967 = 1;
        } else {
            w->unk967 = 2;
        }
    }
}

/* Puts a memory card screen's work back to its first step and prepares the card work for save layout 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void reset_card_screen(YnCardCheck *c) {
    c->state = 0;
    c->loadState = 0;
    c->slot0Done = 0;
    McActInit(0);
}

/* Checks the memory card in slot 1, one step a frame: reads it, then watches it. Returns -1 while it works (or when a
   card is put in or taken out, which starts the check again), else the card's bits: 2 in the first set when the card
   can be used, 2 in the second when it is not formatted yet.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 yn_mc_device_check_all(YnCardCheck *c) {
    s32 result;

    switch (c->state) {
    case 0:
        /* Step 0: start reading the card. */
        c->state++;
        c->slot0Done = 0;
        c->okSlots = 0;
        c->slots3 = 0;
        McActInit(1);
        McActSave0Set(0, gOptionsWorkMemory[0] + 0x2FF000, 1);
        break;
    case 1:
        /* Step 1: the read's answer: note whether the card can be used and is formatted. */
        McActMain();
        result = McActResult();
        switch (result) {
        case MC_BAD_SAVE:
        case MC_NO_SAVE:
        case 0:
            McActCheckSet();
            c->okSlots |= 2;
            c->state = 2;
            return c->slots3 | c->okSlots;
        case MC_UNFORMATTED:
            McActCheckSet();
            c->okSlots |= 2;
            c->slots3 |= 2;
            c->state = 2;
            return c->slots3 | c->okSlots;
        case MC_BROKEN:
            McActCheckSet();
            c->state = 2;
            return c->slots3 | c->okSlots;
        case MC_BUSY:
            break;
        default:
            switch ((u8)result) {
            case 1:
                break;
            case 2:
                c->okSlots |= 2;
                c->slots3 |= 2;
                break;
            case 3:
            case 4:
                c->okSlots |= 2;
                break;
            }
            McActCheckSet();
            c->state = 2;
            return c->slots3 | c->okSlots;
        }
        break;
    case 2:
        /* Step 2: watch the card; a card put in or taken out starts the check again. */
        McActMain();
        result = McActConChk(0);
        if (c->okSlots == 0) {
            if (result != 0) {
                c->state = 0;
                break;
            }
            return c->slots3 | c->okSlots;
        }
        if (result == 0) {
            c->state = 0;
            break;
        }
        return c->slots3 | c->okSlots;
    }
    return -1;
}
