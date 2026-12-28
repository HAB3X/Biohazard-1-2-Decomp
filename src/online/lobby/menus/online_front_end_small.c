/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > menus > online_front_end_small.c */
/* The online front end: the screens a player goes through after choosing network play (connecting, the lobby lists,
   the rooms, chat, the little walking characters in the lobby). This file holds its many short functions: the
   per-frame runner, the steps of single screens, small drawing helpers and the lobby characters' actions. It is part
   of NETWK.BIN, the program the disc loads for the online lobby.

   Words used below. A "frame" is one picture the game draws; most functions here run once a frame. The "work"
   (gNetFront, often called w) is the block of memory where the front end keeps its notes. A "step" is a number in
   the work that says how far a screen has got, so the next frame carries on from there. An "overlay callback" is a
   small job (a cursor, a window) that is run and drawn every frame until it ends itself.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/render_state.h"
#include "ctrl_bits.h"
#include "capcom/types_4.h"
#include "object.h"
#include "capcom/sk_g.h"
#include "netwk_personal.h"
#include "netwk_front.h"
#include "netwk_f2.h"
#include "model.h"
#include "options.h"
#include "netwk_widget.h"
#include "netwk_cnfwork.h"
#include "netwk_ver.h"
#include "vu0.h"
#include "actor_step.h"
#include "crow_actions.h"
#include "game_setup.h"
#include "actor_motion_step.h"
#include "online_connection_decls.h"
#include "online_decls.h"
#include "online_game_session_decls.h"
#include "online_lobby_chat_decls.h"
#include "online_lobby_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "shared_decls.h"
#include "shared_types.h"
#include "capcom/lobby_f.h"
#include "cri/string_2.h"
#include "src/engine/memory_cards/save_work.h"
#include "lobby_lights_and_grid_f1_decls.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "enemy_splash.h"
#include "online_front_end_small_externs.h"
#include "capcom/common_9.h"
#include "capcom/cnet_login.h"
#include "enums/actor_type.h"

/* Used by the US and PAL code below only. */
void Lb_mix_init_member(void);
struct NetCamSpot;
/* What D_0062EAF8[0] points at here: the lobby area's camera spots, a float table and the area itself. */
typedef struct { u8 unk0[4]; struct NetCamSpot *unk4; f32 *unk8; NetArea *unkC; } NetAreaScene;
extern NetAreaScene *D_0062EAF8[];
#define NULL 0

void FrontEnd_RunFrame();
void FrontEnd_RunFirstStep(u8 *o);
int TopMenu_RunStep();
int reset_to_frontend_mode_11();

void *memset(void *, s32, u32);
void PlazaList_RunTask(NetFrontWork *w);
s32 read_profile_blob_signed_mode_byte(void);
void dispatch_eight_lobby_avatar_action_modes(u8 *);
void set_avatar_action(s8 *, s32);
void run_chosen_popup_item(s8 *);
void load_lobby_sound_bank(s32);
void Cnet_GetAnnexPlayerCount(void *);

void cnLBS_Get_ServerMessage(void *);
void clear_overlay_callback_pool(void);
void stop_music(void);
void fade_screen_in(s32 id, s32 a1);
s32 is_fade_idle(void);
s32 load_lobby_dictionary_into_workspace(void);

#define F(T, p, o) (*(T *)((u8 *)(p) + (o)))
typedef struct { f32 x, y, z; } VEC3;
s32 find_nearby_interaction_trigger(u8 *);
void Avatar_SetMotion(u8 *, u16, f32, f32);
void set_animation_layer_flags(u8 *);
s32 animation_event_crosses_frame(u8 *, s32, f32, f32);

#ifndef VERSION_F2
/* Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
u8 D_005D6200[15][0xF] = {
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 6, 3, 4, 12, 11, 6, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 9, 2, 3, 4, 5, 10, 12, 11, 6, 7, 7, 0, 0, 0, 0 },
    { 5, 3, 4, 11, 6, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 10, 2, 3, 4, 8, 9, 5, 10, 11, 6, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 3, 11, 6, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 4, 1, 11, 6, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 8, 2, 3, 5, 10, 12, 11, 6, 7, 7, 7, 0, 0, 0, 0 },
};
#endif
void request_bank12_random_actor_sound(u8 *);
void request_bank12_actor_sound(s32, u8 *);
u8 *allocate_first_free_overlay_callback(void);

typedef struct MenuTask {
    s8 active;
    s8 shown;           /* 0x01: drawn only while this and active are set */
    u8 pad2[0xA];
    void (*fn)(struct MenuTask *);
    u8 pad10[0x1C];
    s32 unk2C;
    s32 layer;          /* 0x30: the drawing pass it is drawn in (draw_overlay_pool_and_avatars) */
    s32 unk34;
    u8 pad38[BY_GAME(0x14, 0x1C)];
} MenuTask;
extern MenuTask gOverlayCallbacks[];
char D_005ED800[] = "data/rom/netwk/biodic.dic";
s32 gfx_decode_image_dispatch(char *, s32, s32, s32);
void release_char_motion_record(void *);
typedef struct { char from[F1_US(8, 0x10)]; char x[0x14]; char msg[0x100]; u8 a, b, c, d; } ChatMsg;
void cnLBS_Get_ChatMessage(ChatMsg *);

void cnLBS_Get_RecvMessage(void *, void *, void *);
s32 Lobby_ReadPlazaJoinedUsers(u16, void *);
s32 Lobby_ReadLobbyJoinedUsers(u16, void *);
s32 Lobby_ReadRoomName(u16, void *);
s32 Lobby_ReadRoomJoinedUsers(u16, void *);

void cnLBS_Get_MatchEntryJoinUser(u16, void *, void *);
typedef struct { s32 kind; s32 val; } ChatBinHead;
#if (defined(NETFRONT_REGIONAL) && defined(VERSION_F2)) || defined(VERSION_F1_US)
typedef struct { u8 head[0x10]; ChatBinHead h; u8 rest[0x2F8]; } ChatBin;     /* the sender's id is 16 bytes */
#else
typedef struct { u8 head[8]; ChatBinHead h; u8 rest[0x300]; } ChatBin;
#endif
void cnLBS_Get_ChatBinary(ChatBin *);
void Chat_AppendChunk(ChatBin *);
void Caption_DrawFromTable(u8 *);

s32 select_avatar_interaction(u8 *);
s32 select_avatar_half_turn(u8 *);
s32 select_avatar_walk_action(u8 *, s32);
s32 select_avatar_turn_action(u8 *);
void rotate_avatar_heading(u8 *);
f32 distance_between_points_ignoring_y(f32 *, f32 *);
void create_two_modal_choice_cursor_callbacks(s32, s32, s32);
void draw_header_label(u8 *);

void draw_lobby_text(s32, s32, s8, void *);
typedef struct { u8 pad0; s8 unk1; s8 unk2; char name[0x41]; s32 key; } LbEntry;

/* Wipes the lobby's small record of the player and sets its counter back to 0. Run when the online screens start
   over.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void LobbyRecord_Clear(void) {
#ifdef VERSION_F1_US
    extern s8 D_us_008A6550;
    extern s32 gUsWrongVersionCode;     /* regional/ */

    memset(gLobbyRecord, 0, 0xA0);
    D_us_008A6550 = 0;
    gUsWrongVersionCode = 0x11;
#else
    memset(gLobbyRecord, 0, BY_GAME(0x9C, F2_WEST(0xA4, 0xAC)));
    D_0023C290 = 0;
#endif
}

typedef struct {
    s8 unk0;
    u8 pad1[0x33];
    u8 *unk34;      /* 0x34 model; its +0x820 is the matrix block */
    u8 pad38[0x18];
    u8 unk50[0x64]; /* 0x50 */
    f32 unkB4[3];   /* 0xB4 scale */
} LbPlayerView;

/* Switches the lobby's outer state (gLobbyScreen, the part of the online program Lobby_RunFrame runs) to state 4, at
   its first step. State 4 leaves the lobby for the game: File 1 frees the lobby's models and jobs and goes on to state
   5 (FrontEnd_LeaveToScreen5), File 2 does the same in FrontEnd_OpenGameStart. Runs when the room's game is about to
   start (game_start.c).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void enter_lobby_screen_mode_4(void) {
    gLobbyScreenStep[0] = 0;
    gLobbyScreen[0] = 4;
}

void invoke_overlay_callbacks(void);

/* Connects to the lobby server (the computer on the internet that lists the players and rooms), a little each frame.

   When the game runs it: every frame while the "connecting" screen is up. Step 0 starts the connection afresh. Step
   1 asks each frame how it is going: a failure clears the small jobs on screen and goes to the error screen; success
   clears them and sets the lobby screen back to its first mode and step. Step 2 does nothing. Every frame it also
   runs the small jobs (overlay callbacks) so their animations keep moving. In and out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void LobbyServer_ConnectStep(void) {
    s8 *w = gNetFront;
    s32 r;

    switch (gLobbyScreenStep[0]) {
    case 0:
        /* Step 0: start the connection from scratch and go to step 1 (byte 0x41B of the work is this step). */
        LobbyConnect_Reset();
        w[0x41B]++;
        break;
    case 1:
        /* Step 1: ask how the connection is going. Below 0 is a failure, 0 is "still trying", above 0 is
           "connected". */
        r = poll_lobby_connect();
        if (r < 0) {
            /* Failed: take the small jobs off the screen and go to the error screen. */
            clear_overlay_callback_pool();
            arm_screen_state1_mode7();
        } else if (r != 0) {
            /* Connected: set the lobby screen's four bytes (mode, step and the two after them) back to 0 and take
               the small jobs off the screen. */
            w[0x41A] = 0;
            w[0x41B] = 0;
            w[0x41C] = 0;
            w[0x41D] = 0;
            clear_overlay_callback_pool();
        }
        break;
    case 2:
        break;
    }
    /* Every frame: run the small jobs that are on screen. */
    invoke_overlay_callbacks();
}

void FrontEnd_ClearFade(void);
void init_lobby_avatar_workspace(void);
void draw_overlay_pool_and_avatars(void);
void Lobby_InitKeyboard(void);
void FriendBuffer_Clear(void);

/* Puts the whole online front end back to its starting state. Run once when the player enters network play.

   It clears the front end's work, the fade, the background colour, the lobby characters, the small jobs on screen
   and the session, shows the loading picture, loads the lobby's font and dictionary, gets the on-screen keyboard
   ready, and starts the account screens from the beginning.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void FrontEnd_Reset(void) {
    *(u8 *)&gOptions = 0;
    memset(gNetFront, 0, US_F1(0x6130, 0xB8B4));
    FrontEnd_ClearFade();
    set_background_colour(0);
    init_lobby_avatar_workspace();
    clear_overlay_callback_pool();
    Loading_DrawPictureThrice();
    Lobby_LoadFontAndDictionary();
    reset_net_session_state();
    clear_frame_callbacks();
    register_unique_render_callback_up(draw_overlay_pool_and_avatars);
    Lobby_InitKeyboard();
    reset_typing_engine();
    FriendBuffer_Clear();
    cpn_GetCNData();
    AccountScreens_Restart();
#ifdef VERSION_F1_US
    gNetFront[0x41A] = 0;
    gNetFront[0x41B] = 0;
#endif
}

/* Runs the online front end for one frame (it only calls FrontEnd_RunFrame). The game's task list calls it every
   frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void FrontEnd_RunFrameTask(void) {
    FrontEnd_RunFrame();
}

s32 FrontEnd_WaitTimers();
void LobbyTimers_CountDown();
s32 AdminMessage_Check();
void invoke_overlay_callbacks(void);
void update_camera(void);
void run_startup_step();
void FrontEnd_RunFirstStepTask();
void PersonalData_Run();
void TwoStateScreen_Run(NetFrontWork *w);
void TopMenu_RunStepTask();
void open_popup_menu_on_button();
s32 FrontEnd_HandleRequests();
void clear_task_busy_flag();
void run_popup_item_if_chosen();

/* FrontEnd_RunFrame: one frame of the online front end. Whatever online screen the player is on, this function is
   what keeps it going.

   What the player sees: the current online screen reacting to the buttons, its windows and cursors moving. When the
   game runs it: every frame, from the moment network play starts until the game itself begins. In and out: nothing;
   it works on the front end's work (w).

   What it does, in order:
     1 takes in anything the server sent;
     2 waits if a timer says to wait (FrontEnd_WaitTimers);
     3 counts the timers down;
     4 shows a server notice if there is one (File 2: a download or notice window; File 1: a message from the staff);
     5 otherwise runs the screen the player is on (the work's first byte is its number), or, while a pop-up menu is
       open, the pop-up;
     6 counts down the timer of the short message on screen, and counts the frame.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. File 2 has two more timers, its own notice windows, and numbers some screens differently (12
   is the room screen in File 2 and the top menu in File 1); the #ifdef lines mark each difference.
   Not in File 1's PAL release. */
void FrontEnd_RunFrame(void) {
    NetFrontWork *w = (NetFrontWork *)gNetFront;

    /* 1. Take in what the server sent. When something came, restart the silence timer at 0xE10 (3600) frames: two
       minutes at 30 frames a second. */
    if (cnLBS_RecvData(gConnSocket[0]) != 0) {
        w->unk53C = 0xE10;
    }
    /* 2. Nothing below runs while FrontEnd_WaitTimers says to wait. */
    if (FrontEnd_WaitTimers(w) == 0) {
        /* 3. Count the timers down. w->eatFrames is a count of frames in which button presses are ignored. */
        LobbyTimers_CountDown(w);
#ifdef VERSION_F2
        tick_minute_flag((u8 *)w);
        FriendTimers_CountDown();
#endif
        if (w->eatFrames != 0) {
            w->eatFrames--;
        }
        /* 4. A notice from the server comes before everything else: while one is up, only the small jobs on screen
           run. First clear the "a screen is up" note a screen sets for this frame. */
        w->unk964 = 0;
#ifdef VERSION_F2
        if (DownloadDialog_Run((u8 *)w) != 0) {
            invoke_overlay_callbacks();
        } else if (NoticeDialog_Run((u8 *)w) != 0) {
            invoke_overlay_callbacks();
        } else
#else
        if (AdminMessage_Check(w) != 0) {
            invoke_overlay_callbacks();
            update_camera();
        } else
#endif
        {
            /* 5. No notice. Clear a per-frame note of the four-line menu (byte 0x962). With no pop-up menu open, run
               the screen the player is on. Each screen number has its own function. */
            w->unk962 = 0;
            if (w->unk42C == 0) {
                switch (w->unk0) {
                case 0:
                    run_startup_step(w);
                    break;
                case 1:
#ifdef VERSION_F2
                    PlazaList_RunStep((s32)w);
#else
                    FrontEnd_RunFirstStepTask(w);
#endif
                    break;
                case 2:
                    FrontEnd_RunSecondScreen(w);
                    break;
                case 3:
                    run_lobby_subscreen(w);
                    break;
                case 4:
                    dispatch_joined_room_modes(w);
                    break;
                case 10:
                    FrontMenu_Run(w);
                    break;
                case 5:
                    run_game_start_screen(w);
                    break;
                case 7:
                    PersonalData_Run(w);
                    break;
#ifdef VERSION_F2
                case 12:
                    RoomScreen_Run((u8 *)w);
                    break;
                case 14:
                    service_auto_room_flow(w);
                    break;
#else
                case 14:
                    dispatch_handoff_frontend(w);
                    break;
#endif
                case 15:
                    TwoStateScreen_Run(w);
                    break;
                case 6:
                    route_connection_ended_steps(w);
                    break;
                case 8:
                    run_member_notice(w);
                    break;
                case 11:
                    enter_lobby_levels(w);
                    break;
#ifndef VERSION_F2
                case 12:
                    TopMenu_RunStepTask(w);
                    break;
                case 13:
                    service_auto_room_flow(w);
                    break;
#endif
                }
                /* After the screen: run the small jobs on screen, move the camera (File 1), and open the pop-up menu
                   if its button was pressed. */
                invoke_overlay_callbacks();
#ifndef VERSION_F2
                update_camera();
#endif
                open_popup_menu_on_button(w);
            } else {
                /* A pop-up menu is open. On the screens listed first, a request from another player or the server
                   can interrupt it (FrontEnd_HandleRequests answers 1 when it did); otherwise the pop-up's chosen
                   item runs. */
                switch (w->unk0) {
                case 2:
#ifdef VERSION_F2
                case 3:
                case 4:
                case 12:
#else
                case 4:
                case 14:
                case 12:
                case 13:
#endif
                case 5:
                    if (FrontEnd_HandleRequests(w) != 0) {
                        clear_task_busy_flag(w);
                        invoke_overlay_callbacks();
                    } else {
                        run_popup_item_if_chosen(w);
                        invoke_overlay_callbacks();
                    }
                    break;
                default:
                    run_popup_item_if_chosen(w);
                    invoke_overlay_callbacks();
                    break;
                }
            }
        }
        /* 6. Count down the timer of the short message on screen; at 0 the message goes. Then count this frame in
           the front end's frame counter. */
        if (w->unk982 != 0) {
            w->unk982--;
            if (w->unk982 == 0) {
                w->unk981 = 0;
            }
        }
        w->unk420++;
    }
}

/* Starts the front end's screen over: sets the work's second byte (the sub-screen) to 1, clears its first two step
   counters and closes the on-screen keyboard. In: o, the front end's work.
   Runs when a screen starts over, for example at the end of the login (LoginFinish_RunStep).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void reset_screen_object_and_close_keyboard(u8 *o) {
    o[0] = 1;
    o[0xE] = 0;
    o[0xF] = 0;
    SoftKeyboard_exit();
}

/* Runs the front end's first screen for one frame (it only calls FrontEnd_RunFirstStep). In: o, the front end's
   work.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void FrontEnd_RunFirstStepTask(u8 *o) {
    FrontEnd_RunFirstStep(o);
}

/* Runs File 1's top menu (front end screen 12) for one frame (it only calls TopMenu_RunStep). FrontEnd_RunFrame
   calls it every frame while that screen is up.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void TopMenu_RunStepTask(void) {
    TopMenu_RunStep();
}

/* Runs the front end's first screen for one frame. Only its step 0 does anything: File 2 enters the lobby's levels,
   File 1 runs the list of plazas (the lobby's meeting places). In: o, the front end's work.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. The step is kept at byte 0xE of the work in File 1 and 0xF in File 2.
   Not in File 1's PAL release. */
void FrontEnd_RunFirstStep(u8 *o) {
    switch (((s8 *)o)[BY_GAME(0xE, 0xF)]) {
    case 0:
#ifdef VERSION_F2
        Lobby_StepEnterLevels((NetF2Work *)o);
#else
        PlazaList_RunTask((NetFrontWork *)o);
#endif
        break;
    }
}

void fade_screen_in(s32, s32);

s32 cnLBS_Get_PlazaStatus(u16 n, void *status);
s32 Lobby_ReadPlazaJoinedUsers(u16, void *);

void clear_lobby_avatar_slots(void);
void Lbs_StartPlazaBurst();
void FrontEnd_TakeStartAnswer();
void PlazaList_OnAnswer();
void start_request_timeout();
s32 wait_request_or_leave();
void start_music_if_idle(s32);

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Fetches the list of plazas (the lobby's meeting places) from the server and walks the player into one. The player
   sees a small looping film and hears the lobby music while this runs.

   When the game runs it: every frame while the front end is on its first screen (File 1). In: w, the front end's
   work; w->step2 is the step. Steps: 0 clear what was known about the plazas and start the film and music; 1 ask the
   server for the list; 2 wait for the answer (PlazaList_OnAnswer moves on to 3); 3 ask to enter the plaza the
   server's floor order gives; 4 wait for that answer (FrontEnd_TakeStartAnswer).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void PlazaList_RunTask(NetFrontWork *w) {
    s32 i;

    switch (w->step2) {
    case 0:
        /* Step 0: forget the lobby characters, the small jobs on screen and everything known about the plazas (the
           area, the floor, each plaza's status). Then start the small looping film and the lobby's song 0x3D (its
           number in the music list). */
        clear_lobby_avatar_slots();
        clear_overlay_callback_pool();
        memset(w->unk8D0, 0, sizeof(w->unk8D0));
        ClassInfo_by39[0] = 0;
        gLobbyArea[0] = 0;
        gLobbyFloor[0] = 0;
        memset(gPlazaList, 0, 2 * sizeof(NetPlazaInfo));
        for (i = 1; i >= 0; i--) {
            ((NetPlazaInfo *)gPlazaList)[i].status = 0;
        }
        w->step2++;
        Movie_PlaySmallLoop();
        start_music_if_idle(0x3D);
        break;
    case 1:
        /* Step 1: start the "no answer" timer, note that answer 3 (the plaza list) is awaited, and ask the server. */
        start_request_timeout();
        w->awaitedRequest = 3;
        Lbs_StartPlazaBurst(0, 3, PlazaList_OnAnswer);
        w->step2++;
        break;
    case 2:
        /* Step 2: wait. wait_request_or_leave gives up and leaves when the timer runs out. */
        wait_request_or_leave();
        break;
    case 3:
        /* Step 3: note which way into the lobby was chosen (1 for the way that leads to File 1's top menu, 2 for the
           way that leads to the plaza menu; the choice is D_008B90A3, 0 or 1), then ask to enter the plaza the player
           is checked into.
           Answer 1 is awaited. */
        if (D_008B90A3[0] == 0) {
            ClassInfo_by39[0] = 1;
        } else {
            ClassInfo_by39[0] = 2;
        }
        w->step2++;
        start_request_timeout();
        w->awaitedRequest = 1;
        cnLBS_PlazaEntry((u16)cnLbc_CheckInFloorOrder(0), FrontEnd_TakeStartAnswer);
        break;
    case 4:
        /* Step 4: wait for that answer. */
        wait_request_or_leave();
        break;
    }
}

/* The server's answer to "send the list of plazas". The network code calls it when the answer comes.

   In: res, the answer (res.val 0 is success). It is ignored when the connection has ended (front end screen 6), when
   the front end is no longer waiting for this answer, or when the answer is 2. On success it notes each plaza's
   number, its status and who is in it. Either way the plaza list moves on to its step 3; after a failure the
   server's message is fetched to show.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void PlazaList_OnAnswer(NET_RES(res)) {
    NET_RES_TAKE(res)
    s32 i;

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 3 && res.val != 2) {
        if (res.val == 0) {
            /* Success: for each plaza (each entry is 0x15C bytes) note its number, counted from 1, its status and
               the players in it. */
            Cnet_GetPlazaCount(gPlazaCount);
            for (i = 0; i < gPlazaCount[0]; i++) {
                u8 *e = gPlazaList + i * 0x15C;

                *(u16 *)e = i + 1;
                cnLBS_Get_PlazaStatus(i + 1, e + 0xE);
                Lobby_ReadPlazaJoinedUsers(i + 1, e + 2);
            }
            /* Nothing is awaited any more; the plaza list goes to its step 3. */
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep2[0] = 3;
            gNetFrontStep3[0] = 0;
        } else {
            /* Failure: go on the same way, but fetch the server's message so it can be shown. */
            gNetFrontStep2[0] = 3;
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* The server's answer to "let me into this plaza". The network code calls it when the answer comes.

   In: res, the answer (res.val 0 is success). On success the next screen starts and the picture fades in over 10
   frames: File 1's top menu (screen 12, init_auto_frontend_mode12) when the way into the lobby chosen (D_008B90A3) is
   0, or the plaza menu (screen 2, FrontEnd_RestartSecondScreen) when it is 1. On a failure the front end's four step
   numbers go back to 0, so the plaza list starts again. Runs when the server answers step 3 of PlazaList_RunTask.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void FrontEnd_TakeStartAnswer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 1) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            if (D_008B90A3[0] == 0) {
                init_auto_frontend_mode12();
            } else {
                FrontEnd_RestartSecondScreen();
            }
            fade_screen_in(0, 0xA);
        } else {
#ifdef VERSION_F1_US    /* US File 1 goes to screen 4 */
            enter_screen_mode(4);
#else
            gNetFrontStep2[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
            gNetFrontSubStep[0] = 0;
#endif
        }
    }
}

/* Sets a screen's note block to screen number 7 (the personal data screen) at its first step. In: o, the note block.
   Runs when the player picks the personal data screen from the top menu or the plaza menu.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Screen_ObjInitKind7(u8 *o) {
    o[0] = 7;
    o[1] = 0;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

/* Sends the player back into the lobby: front end screen 11, which asks the server to put the player back on the
   lobby's levels (it only calls reset_to_frontend_mode_11). Runs when File 1's personal data screen closes
   (PersonalData_Run, step 8).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void return_to_front_end_mode_11(void) {
    reset_to_frontend_mode_11();
}

s32 memcmp(const void *, const void *, u32);
void cnLBS_RegistPersonalData();
void create_modal_for_tagged_text(u8 kind, void *arg);
void return_to_front_end_mode_11(void);
void FrontEnd_OnAnswerStep8();
int LobbyPage_RunBrowserStep();
void fade_screen_out(s32, s32);
s32 is_fade_idle(void);
void clear_overlay_callback_pool(void);
void fade_screen_in(s32, s32);
s32 input_pressed(s32);
void start_request_timeout();
s32 wait_request_or_leave();

/* The personal data screen: the player edits their own details on a page shown by the built-in web browser, and the
   game sends them to the server if they changed.

   When the game runs it: every frame while the front end is on screen 7. In: w, the front end's work; w->step is the
   step. Steps: 0 fade the picture out and the music down; 1 when the fade is done, keep a copy of the details and
   point the browser at the page; 2 run the browser until the player leaves it; 3 if the details differ from the
   copy, send them; 4 wait for the server; 5 and 6 show a message (number 0x14) for up to 300 frames (10 seconds), or
   until a button is pressed after the first 30; 7 fade out; 8 leave for the plaza screen (File 2) or screen 11
   (File 1).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. File 2 also turns its moving backdrop off in step 1 (byte 0x447 of the work), and leaves to
   the plaza screen.
   Not in File 1's PAL release. */
void PersonalData_Run(NetFrontWork *w) {
    w->unk964 = 1;     /* a note for the frame: this screen is up */
    switch (w->step) {
    case 0:
        /* Step 0: fade the picture out over 0xA (10) frames and turn the music down. */
        w->step++;
        fade_screen_out(0, 0xA);
        configure_stream_channel_level_ramp(0, 0, 8);
        break;
    case 1:
        /* Step 1: when the fade is done, clear the small jobs, keep a copy of the details to compare later, and give
           the browser the address of the personal data page. File 2 also turns its moving backdrop off (byte 0x447 of
           the work). */
        if (is_fade_idle() != 0) {
            w->step++;
            clear_overlay_callback_pool();
#ifdef VERSION_F2
            D_0062E237[0] = 0;
#endif
            D_0064A810 = gPersonalData;
            memset(gBrowserStartUrl, 0, 0x100);
            strcpy(gBrowserStartUrl, D_005ED4F0);
            w->unk963 = 0;
        }
        break;
    case 2:
        /* Step 2: run the browser. 0: still in use. 1 or -1: the player left; fade out quickly and go on. */
        switch (LobbyPage_RunBrowserStep(w)) {
        case 0:
            break;
        case 1:
        case -1:
            w->step++;
            fade_screen_out(0, 1);
            break;
        }
        break;
    case 3:
        /* Step 3: compare the details with the copy. Changed: send them and wait (step 4). Unchanged: leave (step
           8). */
        if (memcmp(&D_0064A810, &gPersonalData, sizeof(NetPersonalData)) != 0) {
            start_request_timeout();
            w->step++;
            cnLBS_RegistPersonalData(&gPersonalData, FrontEnd_OnAnswerStep8);
        } else {
            w->step = 8;
        }
        break;
    case 4:
        wait_request_or_leave();
        break;
    case 5:
        /* Step 5 (reached only when the server refused): show message 0x14 with the server's words and fade in. */
        w->step++;
        clear_overlay_callback_pool();
        w->countdown = 0;
        create_modal_for_tagged_text(0x14, w->serverMessage);
        fade_screen_in(0, 0xA);
        break;
    case 6:
        /* Step 6: keep the message up for 0x12C (300) frames (10 seconds), or until a button (mask 0x30: confirm or
           cancel) is pressed after the first 0x1E (30) frames (1 second). Then fade out. */
        if (w->countdown++ >= 0x12C || (w->countdown >= 0x1E && input_pressed(CTRL_CONFIRM | CTRL_MENU_CANCEL) != 0)) {
            w->step++;
            fade_screen_out(0, 0xA);
        }
        break;
    case 7:
        /* Step 7: when the fade is done, clear the message. */
        if (is_fade_idle() != 0) {
            w->step++;
            clear_overlay_callback_pool();
        }
        break;
    case 8:
        /* Step 8: leave the screen. */
#ifdef VERSION_F2
        PlazaScreen_Open();
#else
        return_to_front_end_mode_11();
#endif
        break;
    }
}

/* The server's answer to "save my personal data". The network code calls it. In: res (res.val 0 is success). Success
   jumps the screen to its step 8 (leave); a failure goes one step on (to the message) and fetches the server's
   message. Ignored when the connection has ended.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void FrontEnd_OnAnswerStep8(CNET_RES_ARG(res)) {
    CNET_RES_TAKE(res)
    if (gNetFront[0] != 6) {
        if (res.val == 0) {
            gNetFrontStep[0] = 8;
        } else {
            gNetFrontStep[0]++;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

int LobbyPage_BrowserBegin();
int LobbyPage_BrowserPrepare();
int start_browser_from_front_end();
int wait_for_fade_then_advance();
int LobbyPage_RunBrowserFrame();
int advance_screen_step();
int func_00541210();
/* Runs a web page inside a lobby screen, one frame at a time, by a step number of its own (byte 0x963 of the work in
   File 1, 0x98B in File 2).

   In: o, the front end's work. Out: 0 while the page is still going, 1 when it has closed and the lobby's dictionary
   is loaded again. Steps: 0 begin; 1 stop the film and music; 2 start the browser; 3 wait for the fade; 4 run the
   browser each frame; 5 a spare step that only moves on; 6 finish.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
int LobbyPage_RunBrowserStep(u8 *o) {
    switch (*(s8 *)(o + BY_GAME(NFU(0x963), NF2(0x98B)))) {
    case 0:
        return LobbyPage_BrowserBegin(o);
    case 1:
        return LobbyPage_BrowserPrepare(o);
    case 2:
        return start_browser_from_front_end(o);
    case 3:
        return wait_for_fade_then_advance(o);
    case 4:
        return LobbyPage_RunBrowserFrame(o);
    case 5:
        return advance_screen_step(o);
    case 6:
        return func_00541210(o);
    }
    return 0;
}

/* Step 0 of a lobby web page: moves on to step 1 and sets three notes: the idle-time and connection checks are off
   (byte 0x456), no web page is closing (gBrowserLeaving), and a web page is open (byte 0x449, which tells
   FrontEnd_WaitTimers to close the page before it ends the session). In: w, the front end's work. Out: always 0.
   Runs on the first frame of a lobby web page (LobbyPage_RunBrowserStep runs the steps); the player sees nothing
   yet.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 LobbyPage_BrowserBegin(u8 *w) {
    ((s8 *)w)[BY_GAME(NFU(0x963), NF2(0x98B))]++;
    w[BY_GAME(0x456, 0x45A)] = 0;
    gBrowserLeaving = 0;
    w[BY_GAME(0x449, 0x44D)] = 1;
    return 0;
}

/* Step 1 of a lobby web page: takes the small jobs off the screen, ends the film, stops the music and moves on. In:
   w, the front end's work. Out: always 0.
   Runs on the second frame of a lobby web page; the screen goes quiet and empty.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. File 2 also turns its moving backdrop off (byte 0x447 of the work).
   Not in File 1's PAL release. */
s32 LobbyPage_BrowserPrepare(u8 *w) {
    clear_overlay_callback_pool();
    Movie_EndAndLoadFont();
    stop_music();
#ifdef VERSION_F2
    ((s8 *)w)[0x447] = 0;
#endif
    ((s8 *)w)[BY_GAME(NFU(0x963), NF2(0x98B))]++;
    return 0;
}

/* Step 2 of a lobby web page: gives the web browser its memory, starts it and fades the picture in. In: w, the front
   end's work. Out: always 0.
   Runs once the screen is clear; the player sees the page fade in.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 start_browser_from_front_end(u8 *w) {
    ((s8 *)w)[BY_GAME(NFU(0x963), NF2(0x98B))]++;
    gBrowserTopMode = 0;
    FlushCache(0);
    Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
    Browser_Start(1);
    fade_screen_in(0, 0xA);
    return 0;
}

/* Step 3 of a lobby web page: waits until the fade has finished, then moves on. In: w, the front end's work. Out:
   always 0.
   Runs every frame until the page has faded in.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 wait_for_fade_then_advance(u8 *w) {
    if (is_fade_idle() == 0) {
        return 0;
    }
    ((s8 *)w)[BY_GAME(NFU(0x963), NF2(0x98B))]++;
    return 0;
}

#ifdef VERSION_F2
/* Step 4 of a lobby web page: runs the web browser for one frame. The browser answers 0 while the page is in use; 1
   or -1 when the player left it, and then the browser closes, the lobby's font comes back and the page moves on. In:
   w, the front end's work. Out: always 0.
   Runs every frame while the player is on the page (LobbyPage_RunBrowserStep, step 4).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. File 2 treats any other answer as "the page must be loaded again" and asks for that first;
   File 1 ignores other answers and puts the lobby font back itself. */
s32 LobbyPage_RunBrowserFrame(NetFrontWork *w) {
    switch (Browser_RunFrame()) {
    case 0:
        break;
    case 1:
    case -1:
        Screen_GfxReset();
        w->unk963++;
        break;
    case -0x64:
    default:
        LobbyPage_RequestReload();
        Screen_GfxReset();
        w->unk963++;
        break;
    }
    return 0;
}
#else
/* Step 4 of a lobby web page: runs the web browser for one frame. The browser answers 0 while the page is in use; 1
   or -1 when the player left it, and then the browser closes, the lobby's font comes back and the page moves on. In:
   w, the front end's work. Out: always 0.
   Runs every frame while the player is on the page (LobbyPage_RunBrowserStep, step 4).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. File 2 treats any other answer as "the page must be loaded again" and asks for that first;
   File 1 ignores other answers and puts the lobby font back itself.
   Not in the PAL release. */
s32 LobbyPage_RunBrowserFrame(NetFrontWork *w) {
    switch (Browser_RunFrame()) {
    case 0:
        break;
    case 1:
    case -1:
        close_browser_and_restore_font();
#ifndef VERSION_F1_US   /* US File 1 leaves the flag alone */
        set_active_font_render_flag(1);
#endif
        w->unk963++;
        break;
    }
    return 0;
}
#endif

/* Step 5 of a lobby web page: only moves on to the next step. In: w, the front end's work. Out: always 0.
   Runs for one frame while a lobby web page opens.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 advance_screen_step(u8 *w) {
    ((s8 *)w)[BY_GAME(NFU(0x963), NF2(0x98B))]++;
    return 0;
}

/* Step 6, the last, of a lobby web page: sets the page's step back to 0, turns the idle-time and connection checks
   back on, clears the "a web page is open" note, and loads the
   lobby's dictionary (the word list the chat's text entry uses) again, because the browser used that memory. In: w,
   the front end's work. Out: always 1, "the page is closed".
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 func_00541210(u8 *w) {
    s32 r;

    w[BY_GAME(NFU(0x963), NF2(0x98B))] = 0;
    w[BY_GAME(0x456, 0x45A)] = 1;
    w[BY_GAME(0x449, 0x44D)] = 0;
    r = load_lobby_dictionary_into_workspace();
    if (r != 0) {
        AskRom_SetDictionary(gScreenWorkMem[0] + BY_GAME(0x47640, F2_WEST(0x32100, 0x38000)), r);
    } else {
        AskRom_SetDictionary(0, 0);
    }
    return 1;
}

void TopMenu_Begin();
void TopMenu_Run(u8 *w);
void TopMenu_FadeToCharSelect();
void CharSelect_RunTask();
void RoomSettings_AskReturn();
void load_lobby_scene_files();
/* Runs File 1's top menu (front end screen 12) for one frame, by its stage (the work's first step counter).

   In: o, the front end's work. Out: no answer (the int return is never set, and nothing reads it). Runs every frame
   while the top menu is the screen (TopMenu_RunStepTask). Stages: 0 begin; 1 the menu itself; 2 fade to the
   character choice; 3 the character choice; 4 load the lobby's scenery; 5 start the automatic room flow; 6 the
   character list; 7 ask whether to return to the room's settings.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
int TopMenu_RunStep(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        TopMenu_Begin(o);
        break;
    case 1:
        TopMenu_Run(o);
        break;
    case 2:
        TopMenu_FadeToCharSelect(o);
        break;
    case 3:
        CharSelect_RunTask(o);
        break;
    case 4:
        load_lobby_scene_files(o);
        (*(s8 *)(o + 0xe))++;
        break;
    case 5:
        init_auto_frontend_mode13(o);
        break;
    case 6:
        CharList_RunTask(o);
        break;
    case 7:
        RoomSettings_AskReturn(o);
        break;
    }
}

/* Step 0 of the top menu: goes to step 1 (the menu), or, when the player is back from a finished game (byte 0x439,
   which record_battle_result sets), straight to step 7, which asks whether to go back to the room's settings. Puts
   the two inner steps to 0. In: o, the front end's work.
   Runs on the first frame of the top menu (TopMenu_RunStep runs the steps).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void TopMenu_Begin(u8 *o) {
    if (((s8 *)o)[0x439] == 0) {
        ((s8 *)o)[0xE]++;
        o[0xF] = 0;
        o[0x10] = 0;
    } else {
        o[0xE] = 7;
        o[0xF] = 0;
        o[0x10] = 0;
    }
}

void fade_screen_out(s32, s32);

void FourLine_BuildWidgets(u8 *w);
void Screen_ObjInitKind7(u8 *o);
void TopMenu_Run(u8 *w);
void FrontEnd_ClearFade(void);
void enable_special_black_overlay_pass(void);
void Caption_Spawn(s32, s32, void *);
s32 FrontEnd_RunSubMenu(u8 *w);
void fade_screen_in(s32, s32);
void clear_overlay_callback_pool(void);

/* The top menu of the online front end: four lines to choose from.

   When the game runs it: every frame while the top menu is up (step 1 of TopMenu_RunStep). In: w, the front end's
   work; byte 0xF is this menu's step. Step 0 builds the menu (its four lines, a caption, a dark layer behind) and
   fades it in. Step 1 runs it until a line is chosen: line 0 goes to the top menu's step 2 (the character choice),
   line 1 to step 6 (the character list), line 2 to front end screen 10 (the lobby's main menu), line 3 to the
   personal data screen.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void TopMenu_Run(u8 *w) {
    switch ((s8)w[0xF]) {
    case 0:
        /* Step 0: clear the small jobs and the menu's 0x20 bytes of notes, go to step 1, build the four lines and
           the caption (which follows the menu's chosen line), put a dark layer behind, and fade in. The idle-time
           and connection checks go on (byte 0x456), and byte 0x450 (not named yet) is set to 1. */
        clear_overlay_callback_pool();
        memset(w + NFU(0x8D0), 0, 0x20);
        ((s8 *)w)[0xF]++;
        FourLine_BuildWidgets(w);
        Caption_Spawn(3, 1, w + NFU(0x8D6));
        enable_special_black_overlay_pass();
        w[0x456] = 1;
        w[0x450] = 1;
        FrontEnd_ClearFade();
        fade_screen_in(0, 1);
        break;
    case 1:
        /* Step 1: run the menu; 1 is "a line was chosen". The menu's notes hold the chosen line. */
        if (FrontEnd_RunSubMenu(w) == 1) {
            switch ((s8)w[NFU(0x8D6)]) {
            case 0:
                w[0xE] = 2;
                w[0xF] = 0;
                w[0x10] = 0;
                w[0x456] = 0;
                break;
            case 1:
                w[0xE] = 6;
                w[0xF] = 0;
                w[0x10] = 0;
                w[0x456] = 0;
                break;
#ifdef VERSION_F1_US    /* the US menu has three entries: screen 10's is gone */
            case 2:
#else
            case 2:
                FrontEnd_GoToScreen10(w);
                break;
            case 3:
#endif
                w[0x456] = 0;
                Screen_ObjInitKind7(w);
                break;
            }
        }
        break;
    }
}

/* Step 2 of the top menu: fades the picture and music out, waits 0x10 (16) frames (about half a second at 30 a second),
   then stops the music and the film, clears the small jobs on screen and goes to step 3, the character choice. In: w,
   the front end's work.
   Runs every frame after the player leaves the top menu for the character choice; the player sees the screen go
   dark.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void TopMenu_FadeToCharSelect(NetFrontWork *w) {
    switch (w->step2) {
    case 0:
        /* Fade the picture out over 0xA (10) frames, turn the music down, and wait 0x10 (16) frames. */
        fade_screen_out(0, 0xA);
        configure_stream_channel_level_ramp(0, 0, 8);
        w->step2++;
        w->countdown = 0x10;
        break;
    case 1:
        /* When the wait is over: go to the top menu's step 3 with the music and film stopped and the small jobs
           cleared. */
        if (--w->countdown < 0) {
            w->step = 3;
            w->step2 = 0;
            stop_three_stream_channels();
            Movie_EndAndLoadFont();
            clear_overlay_callback_pool();
        }
        break;
    }
}

void stop_music(void);
u8 LobbyDialog_GetGrow(void);
s8 func_0034B0C0(u8);
s32 resolve_session_profile_blob_workspace(void);
void Session_PickVariant(s32);
void select_lobby_song(u8 *, s32);
void start_music_if_idle(s32);

/* Step 3 of the top menu: the player picks a character and a scenario for the game they will set up.

   In: w, the front end's work; w->step2 is the step. Steps: 0 stop the film and music and open the choice; 1 run it
   until the player accepts (go on) or backs out (step 5); 2 and 3 show the opening pictures of the chosen game; 4
   load the lobby's pictures and its song, then go to the top menu's step 4; 5 after 8 frames, go back to the top
   menu with the film and music on again.
   Runs every frame while the character choice is the top menu's stage (TopMenu_RunStep, stage 3).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void CharSelect_RunTask(NetFrontWork *w) {
    s32 r;

    switch (w->step2) {
    case 0:
        /* Step 0: clear the screen's small jobs and menu notes, stop the film and the music, and open the character
           choice with a quick fade in. */
        w->unk456 = 1;
        clear_overlay_callback_pool();
        memset(w->unk8D0, 0, sizeof(w->unk8D0));
        w->step2++;
        Movie_EndAndLoadFont();
        stop_music();
        D_002F88B3[0] = func_0034B0C0(LobbyDialog_GetGrow());
        w->step3 = 0;
        CharSelect_Init();
        fade_screen_in(0, 1);
        break;
    case 1:
        /* Step 1: run the choice. 0: still choosing. Below 0: the player backed out, so wait 8 frames in step 5.
           Above 0: accepted. */
        r = CharSelect_Step();
        if (r != 0) {
            if (r < 0) {
                w->step2 = 5;
                w->step3 = 0;
                w->countdown = 8;
            } else {
                /* Accepted: keep the chosen character and the choice's second value (the work's unkC and unk8, which
                   the room's settings and our short record use), pick the next scenario entry at random from the
                   downloaded scenario records (Session_PickVariant) and keep it (the work's unk6, which also picks
                   the lobby's song). */
                w->step2++;
                w->step3 = 0;
                w->unkC = D_002F88B8[0];
                w->unk8 = D_002F88BC[0];
                w->unk9 = 0;
                Session_PickVariant(resolve_session_profile_blob_workspace());
                w->unk6 = D_002F88B6[0];
                D_002F88B6[0] = LobbyDialog_GetGrow();
                D_002F88B3[0] = func_0034B0C0(LobbyDialog_GetGrow());
            }
        }
        break;
    case 2:
        /* Steps 2 and 3: show the opening pictures of the chosen game until they finish, then fade out. */
        DemoWork_Setup(0);
        w->step2++;
        break;
    case 3:
        if (func_005D4A70() != 0) {
            fade_screen_out(0, 1);
            w->step2++;
            w->unk456 = 0;
        }
        break;
    case 4:
        /* Step 4: load the lobby's pictures, choose its song and go to the top menu's step 4. */
        load_named_assets_pair();
        select_lobby_song((u8 *)w, w->unk6);
        w->step = 4;
        w->step2 = 0;
        break;
    case 5:
        /* Step 5 (backed out): after the wait, go back to the top menu's step 1 with the film and music 0x3D on
           again. */
        if (--w->countdown < 0) {
            w->step = 1;
            w->step2 = 0;
            load_named_assets_pair();
            Movie_PlaySmallLoop();
            start_music_if_idle(0x3D);
            w->unk456 = 0;
        }
        break;
    }
}

void create_modal_with_choice_cursor(s32, void *);
void stop_music(void);
u8 LobbyDialog_GetGrow(void);
s8 func_0034B0C0(u8);
s32 resolve_session_profile_blob_workspace(void);
void Session_PickVariant(s32);
void select_lobby_song(u8 *, s32);
void fade_screen_out(s32, s32);
void fade_screen_in(s32, s32);
void clear_overlay_callback_pool(void);
s32 input_pressed(s32);

#ifndef VERSION_F2 /* the pick list is at another place in File 2's work, which has no such task */
/* Step 6 of the top menu: the player picks one of up to eight characters from a list (those with a saved entry, as
   resolve_current_selection_entry finds), and the game goes on with that character.

   In: w, the front end's work; w->step2 is the step and w->step3 a step inside it. The list's characters are kept in
   the work's pick list, and their count beside it. Steps: 0 fade out; 1 build the
   list (with no entries at all, leave by step 4) and fade in; 2 the list: confirm picks, cancel leaves; 3 keep the
   pick as the game to play; 4 leave for the top menu; 5 and 6 show the opening pictures; 7 load the lobby's pictures
   and song and go to the top menu's step 4.

   Runs every frame while that list is on screen.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. File 2 has no such list (its work keeps the picks elsewhere).
   Not in the PAL release. */
void CharList_RunTask(NetFrontWork *w) {
    s32 i;
#ifdef VERSION_F1_US
#endif

    switch (w->step2) {
    case 0:
        /* Step 0: fade out over 10 frames, then stop the film. */
        switch (w->step3) {
        case 0:
            w->step3++;
            w->countdown = 10;
            fade_screen_out(0, 10);
            break;
        case 1:
            /* Step 0, second part: when the 10 frames are up, go to step 1 and stop the film. */
            if (--w->countdown < 0) {
                w->step2++;
                w->step3 = 0;
                w->unk456 = 1;
                Movie_EndAndLoadFont();
            }
            break;
        }
        break;
    case 1:
        switch (w->step3) {
        case 0:
            /* Step 1: build the list. Each of the eight characters with a saved entry goes into the pick list, and
               the count goes up by one for each. */
            clear_overlay_callback_pool();
            memset(w->unk8D0, 0, sizeof(w->unk8D0));
            w->step3++;
            memset(w->pick, -1, sizeof(w->pick));
            w->picks = 0;
            for (i = 0; i < 8; i++) {
                if ((s8)resolve_current_selection_entry((s8)i) >= 0) {
                    w->pick[w->picks] = i;
                    w->picks++;
                }
            }
            /* Nothing to list: leave by step 4. Otherwise put the cursor on the first line, build the list's
               pictures and fade in. */
            if (w->picks == 0) {
                w->step2 = 4;
                w->unk962 = 0;
            } else {
                ((NetListedView *)w)->cur = 0;
                SubMenu_BuildWidgets((u8 *)w);
                w->countdown = 10;
                fade_screen_in(0, 10);
            }
            break;
        case 1:
            /* Step 1, second part: wait the 10 frames of the fade in, then go to step 2. */
            if (--w->countdown < 0) {
                w->step2++;
                w->step3 = 0;
            }
            break;
        }
        break;
    case 2:
        /* Step 2: the list is in use. Confirm (0x20): the "confirm" sound, fade out, go to step 3. Cancel (0x10):
           the "back" sound, fade out, leave by step 4. Otherwise the cursor moves. */
        w->unk962 = 1;
        if (input_pressed(PAD_OK) != 0) {
            w->step2 = 3;
            request_bank12_sound_by_event(1);
            w->unk962 = 0;
            fade_screen_out(0, 10);
            w->countdown = 10;
            configure_stream_channel_level_ramp(0, 0, 8);
        } else if (input_pressed(PAD_BACK) != 0) {
            w->step2 = 4;
            request_bank12_sound_by_event(2);
            w->unk962 = 0;
            fade_screen_out(0, 10);
        } else {
            cursor_nav_byte(&((NetListedView *)w)->cur, (u8)(w->picks - 1), 2);
        }
        break;
    case 3:
        /* Step 3: after the fade, keep the picked character, the number of its saved entries and a scenario entry
           picked at random, as the character choice does. */
        if (--w->countdown < 0) {
#ifndef VERSION_F1_US
            w->step2 = 5;
#endif
            clear_overlay_callback_pool();
#ifndef VERSION_F1_US
            Movie_EndAndLoadFont();
#endif
            w->unkC = D_002F88B8[0] = w->pick[((NetListedView *)w)->cur];
            w->unk8 = D_002F88BC[0] = read_session_selection_count(w->unkC);
            w->unk9 = 0;
            Session_PickVariant(resolve_session_profile_blob_workspace());
            w->unk6 = D_002F88B6[0];
            D_002F88B6[0] = LobbyDialog_GetGrow();
            D_002F88B3[0] = func_0034B0C0(LobbyDialog_GetGrow());
#ifdef VERSION_F1_US    /* US File 1 keeps the movie going and waits eight more frames in step 5 */
            w->step2 = 5;
            w->countdown = 8;
#endif
        }
        break;
    case 4:
        /* Step 4: after the fade, go back to the top menu's start with the film on. */
        if (--w->countdown < 0) {
            w->step = 0;
            w->step2 = 0;
            clear_overlay_callback_pool();
#ifdef VERSION_F1_US
            Movie_PlaySmallLoop();
#else
            Movie_PlaySmallLoop();
#endif
        }
        break;
    case 5:
#ifdef VERSION_F1_US
        if (--w->countdown < 0)
#endif
        /* Steps 5 and 6: show the opening pictures until they finish. */
        fade_screen_in(0, 1);
        DemoWork_Setup(1);
        w->step2++;
        break;
    case 6:
        if (func_005D4A70() != 0) {
            fade_screen_out(0, 1);
            w->unk456 = 0;
            w->step2++;
        }
        break;
    case 7:
        /* Step 7: load the lobby's pictures and its song and go to the top menu's step 4. */
        w->step = 4;
        w->step2 = 0;
        load_named_assets_pair();
        select_lobby_song((u8 *)w, w->unk6);
        break;
    }
}
#endif

/* Step 7 of the top menu: asks the player a yes/no question (the lobby's ready-made message -0x61) about going back to
   the room they had set up, after a finished game.

   In: w, the front end's work; w->step2 is the step; the work's yes/no cursor (byte 0x43C) is the answer under the
   cursor (0 yes, 1 no). Steps:
   0 put the question up; 1 left or right flips the answer, confirm takes it, cancel is "no"; 2 (yes) restore the
   room's settings and song; 3 (no) start the top menu again; 4 and 5 show the opening pictures; 6 load the lobby's
   pictures and song and go to the top menu's step 4.

   Runs every frame while the question is up (TopMenu_RunStep, stage 7).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void RoomSettings_AskReturn(NetFrontWork *w) {
    switch (w->step2) {
    case 0:
        /* Step 0: film on, music off, and the question up with the cursor on the first answer. */
        Movie_PlaySmallLoop();
        stop_music();
        w->step2++;
        w->unk43C = 0;
        create_modal_with_choice_cursor(-0x61, &w->unk43C);
        w->unk456 = 1;
        break;
    case 1:
        /* Step 1: left or right (on the pad or the stick: the four button numbers in 0xC000C) moves to the other
           answer. Confirm takes it: the first answer goes to
           step 2, the second to step 3. Cancel goes to step 3. */
        if (input_pressed(0xC000C) != 0) {
            request_bank12_sound_by_event(0);
            w->unk43C ^= 1;
        } else if (input_pressed(PAD_OK) != 0) {
            request_bank12_sound_by_event(1);
            if (w->unk43C == 0) {
                w->step2 = 2;
                fade_screen_out(0, 1);
            } else {
                w->step2 = 3;
            }
        } else if (input_pressed(PAD_BACK) != 0) {
            w->step2 = 3;
            request_bank12_sound_by_event(2);
        }
        break;
    case 2:
        /* Step 2 (yes): take the remembered character and its second value back, pick a scenario entry and the song
           as the character choice does, and go to step 4. */
        Movie_EndAndLoadFont();
        D_002F88B8[0] = w->unkC;
        D_002F88BC[0] = w->unk8;
        w->unk9 = 0;
        Session_PickVariant(resolve_session_profile_blob_workspace());
        w->unk6 = D_002F88B6[0];
        D_002F88B6[0] = LobbyDialog_GetGrow();
        D_002F88B3[0] = func_0034B0C0(LobbyDialog_GetGrow());
        stop_three_stream_channels();
        clear_overlay_callback_pool();
        select_lobby_song((u8 *)w, w->unk6);
        w->unk456 = 1;
        w->unk439 = 0;
        w->step2 = 4;
        break;
    case 3:
        /* Step 3 (no): start the top menu from the beginning. */
        w->unk439 = 0;
        w->step = 0;
        w->step2 = 0;
        w->step3 = 0;
        break;
    case 4:
        /* Steps 4 and 5: show the opening pictures until they finish. */
        fade_screen_in(0, 1);
        DemoWork_Setup(1);
        w->step2++;
        break;
    case 5:
        if (func_005D4A70() != 0) {
            fade_screen_out(0, 1);
            w->unk456 = 0;
            w->step2++;
        }
        break;
    case 6:
        /* Step 6: load the lobby's pictures and its song and go to the top menu's step 4. */
        load_named_assets_pair();
        select_lobby_song((u8 *)w, w->unk6);
        w->step = 4;
        w->step2 = 0;
        break;
    }
}

/* Runs the top menu's four lines for one frame. In: w, the front end's work (the menu's notes are at 0x8D0). Out: 1
   when a line was chosen, 0 while the menu is still up, -1 when the menu is switched off (its first byte is set).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 FrontEnd_RunSubMenu(u8 *w) {
    if (((s8 *)w)[NFU(0x8D0)] != 0) {
        return -1;
    }
    return Menu_RunFourLines(w, w + NFU(0x8D0));
}

u8 *alloc_menu_widget_obj(WidgetDef *);
void spawn_menu_widgets_from_table(s32, s32, void *, s32);
void enable_special_black_overlay_pass(void);

void ui_draw_set_size(s32);
void ui_draw_set_color(s16);

s32 resolve_current_selection_entry(s8 i);
s32 cursor_nav_byte(u8 *, s32, s32);
s32 input_pressed(s32);

/* The top menu's list at m: waits for a choice (the second entry only while one of the 8 slots
   resolve_current_selection_entry reads
   is used), then 1 two frames later. */
typedef struct { u8 unk_0x0; s8 step; u8 unk_0x2[4]; s8 cursor; u8 unk_0x7[0x11]; s32 wait; } NetTopList;

/* A menu of four lines: moves the cursor up and down and takes the line the player confirms.

   In: w, the front end's work; m, the menu's notes (m->cursor is the line). Out: 1 two frames after a line was
   accepted, else 0. Line 1 (the second) is accepted only when at least one of the eight saved entries exists;
   otherwise the "refused" sound plays.

   Runs every frame while the online sub-menu is up (FrontEnd_RunSubMenu); the player sees the cursor move.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 Menu_RunFourLines(u8 *w, NetTopList *m) {
    switch (m->step) {
    case 0:
        /* Step 0: note that the menu is in use (byte 0x962 of the work, which FrontEnd_RunFrame clears each frame).
           cursor_nav_byte moves the cursor over lines 0 to 3 and answers 0 when it did not move. */
        w[NFU(0x962)] = 1;
        if (cursor_nav_byte((u8 *)&m->cursor, F1_US(3, 2), 2) == 0) {
            if (input_pressed(PAD_OK) != 0) {
                s32 i;
                s32 ok = 1;

                /* Line 1 needs at least one of the eight saved entries. */
                if (m->cursor == 1) {
                    ok = 0;
                    for (i = 0; i < 8; i++) {
                        if ((s8)resolve_current_selection_entry(i) >= 0) {
                            ok = 1;
                        }
                    }
                }
                /* Refused: the "not allowed" sound (5). Accepted: the "confirm" sound (1), and wait 2 frames in step
                   1. */
                if (!ok) {
                    request_bank12_sound_by_event(5);
                } else {
                    m->step++;
                    m->wait = 2;
                    w[NFU(0x962)] = 0;
                    request_bank12_sound_by_event(1);
                }
            } else {
                input_pressed(PAD_BACK);
            }
        }
        break;
    case 1:
        /* Step 1: when the wait is over, tell the caller a line was chosen. */
        if (--m->wait < 0) {
            return 1;
        }
        break;
    }
    return 0;
}

void TopMenu_DrawEntries(void);
void BlinkMark_Update();

/* Builds the pictures of the top menu's four lines: for each line a plain mark (picture 0x11 of the lobby's picture
   set) and two moving marks (pictures 0x10 and 0x19), then the frame around them (picture 5) and the job that writes
   the lines' words. Each picture is a small job (overlay callback) that draws itself every frame. In: w, the front
   end's work. If the pool of small jobs runs out, it stops early.
   Runs when the top menu opens (TopMenu_Run, step 0).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void FourLine_BuildWidgets(u8 *w) {
    NetWidget *o;
    s32 i;

    /* For each of the four lines, three pictures at the line's place (192 pixels across, and down from a table of
       the four lines' heights). First the plain mark, picture 0x11. */
    for (i = 0; i < JP_US(4, 3); i++) {
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = 0x11;
        o->x = 0xC0;
        o->y = D_0023B3F0[i];
    }
    for (i = 0; i < JP_US(4, 3); i++) {
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        /* Then a moving mark, picture 0x10, which BlinkMark_Update runs; it knows its line and the menu's notes,
           where the cursor is. It belongs to the screen's piece group 1. */
        o->pic = 0x10;
        o->index = i;
        o->x = 0xC0;
        o->y = D_0023B3F0[i];
        o->unk10 = ((NetFrontWork *)w)->unk8D0;
        o->task = (void *)BlinkMark_Update;
        o->channel = 1;
    }
    for (i = 0; i < JP_US(4, 3); i++) {
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        /* Then a second moving mark, picture 0x19, in piece group 0. */
        o->pic = 0x19;
        o->index = i;
        o->x = 0xC0;
        o->y = D_0023B3F0[i];
        o->unk10 = ((NetFrontWork *)w)->unk8D0;
        o->task = (void *)BlinkMark_Update;
        o->channel = 0;
    }
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    /* The frame around the menu, picture 5. */
    o->pic = 5;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    /* Last, a job with no picture of its own that draws the four lines' words each frame. */
    o->drawn = 0;
    o->task = (void *)TopMenu_DrawEntries;
}

/* Draws the words of the top menu's four lines (the character choice, the character list, the main menu and the
   personal data screen, as TopMenu_Run takes them), each centred, with the line under the cursor in the highlight
   colour (0xF) and the others in the plain colour (0). Runs every frame as one of the menu's small jobs
   (FourLine_BuildWidgets makes it).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void TopMenu_DrawEntries(void) {
    s32 i;
    s8 *w = gNetFront;

    ui_draw_set_size(0x18);
    for (i = 0; i < US_F1(3, 4); i++) {
        if (i == w[NFU(0x8D6)]) {
            ui_draw_set_color(0xF);
        } else {
            ui_draw_set_color(0);
        }
        draw_lobby_text(0x140 - D_23B3F8[i] * 0xC / 2, D_23B400[i], 0, D_005D60E0[i]);
    }
}

typedef struct { u8 unk0[6]; s8 unk6; } NetMarkOwner;
typedef struct {
    u8 unk0;
    s8 unk1;
    u8 unk2;
    s8 unk3;
    s8 unk4;
    u8 unk5[0xB];
    NetMarkOwner *unk10;
    u8 unk14[0x10];
    u16 unk24;
    u8 unk26[6];
    u32 unk2C;
    u8 unk30[0xA];
    s16 unk3A;
    u8 unk3C[4];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 unk46;
} NetBlinkMark;

/* Runs one of the moving marks beside a menu line, every frame.

   In: m, the mark's small job. On its first frame it sets its colour and drawing flags. After that it slides its
   pattern along a little each frame, which is what makes it look alive. The mark is shown only while the menu's
   cursor (kept in the menu's notes the mark points to) is on the mark's own line. FourLine_BuildWidgets makes eight
   of them, two a line.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void BlinkMark_Update(NetBlinkMark *m) {
    /* While the mark is not being closed: step 0 sets its drawing flag, colour and slide speed once;
       step 1 slides the pattern each frame, wrapping every 0x40 (64) dots. */
    if (m->unk2 == 0) {
        switch (m->unk4) {
        case 0:
            m->unk4++;
            m->unk24 |= 0x400;
            m->unk2C = 0xFF804000;
            m->unk3A = 1;
            break;
        case 1:
            m->unk42 = 0;
            m->unk44 = 0x40;
            m->unk46 = 0x40;
            m->unk40 = m->unk40 - m->unk3A;
            m->unk40 &= 0x3F;
            break;
        }
    }
    /* Show the mark only on the line the cursor is on. */
    if (m->unk10->unk6 == m->unk3) {
        m->unk1 = 1;
    } else {
        m->unk1 = 0;
    }
}

/* Builds the pictures of the character list from its table of pieces (one row piece, which func_00542270 draws), each
   tied to the menu's notes in the front end's work, then the lobby's ready-made piece set 0x21, and puts the dark
   layer behind. In: w, the front end's work. If the pool of small jobs runs out, it stops early.
   Runs when the character list opens (CharList_RunTask, step 1).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void SubMenu_BuildWidgets(u8 *w) {
    WidgetDef *d;

    for (d = D_005D60F0; d->kind >= 0; d++) {
        u8 *obj = alloc_menu_widget_obj(d);

        if (obj == 0) {
            return;
        }
        *(u8 **)(obj + 0x10) = w + NFU(0x8D0);
    }
    spawn_menu_widgets_from_table(0x21, 1, w + NFU(0x8D7), *(s8 *)(w + NFU(0x51E)));
    enable_special_black_overlay_pass();
}

void clear_task_busy_flag(u8 *o);
void request_modal_close_by_id_or_all_marker(s32 id);
void OverlayDialog_Countdown(u8 *w);
void AdminMessage_Show(u8 *w);
void LobbyWork_ClearFlags(u8 *w);

char *resolve_profile_record_name(s8 n);
s8 read_first_selection_entry_signed_byte(s8 id);
u32 strlen(const char *s);

/* Draws the text of one character's row in the character list: the name of its saved entry from the downloaded
   records (or a blank when it has none), a count of at most 99 when it is not 0, and a fixed caption. In: w, the
   small job that draws the row; its owner's cursor picks the character. The count is a byte of the character's first
   saved entry (read_first_selection_entry_signed_byte); what it counts is not known yet.
   The character list's table of pieces names it by its address, so it runs every frame while the list is up.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void func_00542270(u8 *w) {
    char buf[128];
    s8 id = D_0062E6CE[((s8 *)*(u8 **)(w + 0x10))[7]][0];
    s8 slot;
    s32 count;

    /* Choose the row's picture from the entry's number. */
    *(s16 *)(w + 0x22) = id + 0x2B;
    ui_draw_set_color(0);
    ui_draw_set_size(0x12);
    /* The name, centred: the saved profile's name when the entry exists, else the blank text. */
    slot = resolve_current_selection_entry(id);
    if (slot >= 0) {
        sprintf(buf, D_005ED620, resolve_profile_record_name(slot));
    } else {
        sprintf(buf, D_005ED630);
    }
    draw_lobby_text(0xF8 - (s32)strlen(buf) * 9 / 2, 0x11F, 0, buf);
    /* The count, when it is not 0, shown as at most 99. */
    count = (s8)read_first_selection_entry_signed_byte(id);
    if (count != 0) {
        if ((s8)count > 99) {
            count = 99;
        }
        ui_draw_set_color(0);
        ui_draw_set_size(0x10);
        sprintf(buf, D_005ED638, (s8)count);
        draw_lobby_text(0x60, 0x100, 0, buf);
    }
    ui_draw_set_color(0);
    ui_draw_set_size(0x12);
    /* The fixed caption under the list. */
    draw_lobby_text(0x95, 0x17C, 0, D_005DE2D8[0][0]);
}

/* Shows a message from the server's staff ("administrator") when one is waiting, ahead of whatever screen the player
   is on.

   When the game runs it: every frame, from FrontEnd_RunFrame (File 1). In: w, the front end's work. Out: 1 when the
   message ran this frame (the screen underneath then does not run), 0 when there is none or it may not show now. It
   does not show on screens 0, 5, 6 and 7, before the lobby is entered, or while a game is starting. An open pop-up
   menu is closed first. The message has three stages, noted in the work: the countdown, the "press confirm" prompt,
   and the clean-up.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 AdminMessage_Check(u8 *w) {
    /* No message is waiting. */
    if (w[0xB57C] == 0) {
        return 0;
    }
    /* Not in the lobby yet, or on a screen where the message must not show (0, 6, 7, 5), or a game is starting
       (0x451). */
    if ((s8)w[0x456] == 0) {
        return 0;
    }
    if ((s8)w[0] == 0) {
        return 0;
    }
    if ((s8)w[0] == 6) {
        return 0;
    }
    if ((s8)w[0] == 7) {
        return 0;
    }
    if ((s8)w[0] == 5) {
        return 0;
    }
    if ((s8)w[0x451] != 0) {
        return 0;
    }
    /* A pop-up menu is open: close it first. */
    if ((s8)w[0x42C] == 1) {
        clear_task_busy_flag(w);
        request_modal_close_by_id_or_all_marker(0x4C);
    }
    /* Something else is busy (0x43E) and the message has not started showing yet: wait. */
    if ((s8)w[0x43E] != 0 && w[0xB57C] != 2) {
        return 0;
    }
    switch (w[0xB88E]) {
        /* Run the message's stage. */
    case 0:
        OverlayDialog_Countdown(w);
        break;
    case 1:
        AdminMessage_Show(w);
        break;
    case 2:
        LobbyWork_ClearFlags(w);
        break;
    }
    return 1;
}

void create_modal_for_tagged_text(u8 kind, void *arg);
void OverlayDialog_Countdown(u8 *w);
void ui_draw_set_size(s32 size);

/* Stage 0 of the staff message: puts the message box up, waits until it is fully open, then keeps it up for 0x12C (300)
   frames (10 seconds at 30 a second) with the seconds left drawn on screen, and moves on to stage 1. In: w, the front
   end's work, which also keeps the step inside the stage.
   Runs every frame while the staff's message is up (AdminMessage_Check runs the stages).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void OverlayDialog_Countdown(u8 *w) {
    char buf[32];

    switch (w[0xB88F]) {
    case 0:
        w[0xB88F]++;
        break;
    case 1:
        /* Put the message box up with the staff's words (kept in the work as the server sent them) and mark the
           message as showing (2). */
        w[0xB88F]++;
        w[0xB57C] = 2;
        create_modal_for_tagged_text(1, w + 0xB58E);
        break;
    case 2:
        /* Wait until the box notes in the work that it is fully open, then start the 0x12C (300) frame count. */
        if (w[0xB897] != 0) {
            w[0xB88F]++;
            *(s16 *)(w + 0xB894) = 0x12C;
        }
        break;
    case 3:
        /* Count down. At 0, go to the next stage. Draw the seconds left (the count divided by 30). */
        (*(s16 *)(w + 0xB894))--;
        if (*(s16 *)(w + 0xB894) == 0) {
            w[0xB88E]++;
            w[0xB88F] = 0;
            *(s16 *)(w + 0xB894) = 0;
        }
        ui_draw_set_color(0);
        ui_draw_set_size(0x14);
        sprintf(buf, D_005ED640, *(s16 *)(w + 0xB894) / 30);
        draw_lobby_text(0x1F2, 0x4C, 2, buf);
        break;
    }
}

/* Stage 1 of the staff message: draws a "press the button" prompt until the player confirms, then closes the box and, 6
   frames (a fifth of a second) later, tells the server the message was read and moves on to stage 2. In: w, the front
   end's work.
   Runs every frame until the player confirms.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void AdminMessage_Show(u8 *w) {
    switch (w[0xB88F]) {
    case 0:
        /* Draw the prompt. On confirm (0x20): the "confirm" sound, close the box, wait 6 frames. */
        if (input_pressed(PAD_OK) != 0) {
            w[0xB88F]++;
            request_bank12_sound_by_event(1);
            *(s16 *)(w + 0xB894) = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        ui_draw_set_color(4);
        ui_draw_set_size(0x14);
        draw_lobby_text(F1_US(0xD2, 0x109), 0x160, 2, *D_005DE1F4[0]);
        break;
    case 1:
        /* When the wait is over, tell the server the message was read and go to the last stage. */
        (*(s16 *)(w + 0xB894))--;
        if (*(s16 *)(w + 0xB894) < 0) {
            w[0xB896] = 1;
            cnLBS_AnswerAdminMessage();
            w[0xB88E]++;
            w[0xB88F] = 0;
        }
        break;
    }
}

/* Stage 2 of the staff message: clears its five notes in the work, so no message is waiting any more. In: w, the
   front end's work.
   Runs once, after the player has read the message.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void LobbyWork_ClearFlags(u8 *w) {
    w[0xB57C] = 0;
    w[0xB88E] = 0;
    w[0xB88F] = 0;
    w[0xB896] = 0;
    w[0xB892] = 0;
}

/* Clears the front end's notes of what the server asked for in the background (a game starting, a member notice,
   being moved out of a plaza, lobby or room) and the request awaited, and restarts the lobby client's two background
   jobs (the ones that keep asking the server for the lobby's news while the player is on a screen). In: w, the front
   end's work.
   Runs whenever the front end changes screen or starts one over (for example FrontEnd_ResetToSecondScreen, the
   automatic room choice's set-ups and Room_RequestLists).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. The notes are 4 bytes further on in File 2's work (0x45B against 0x457, and so on).
   Not in File 1's PAL release. */
void NetFront_ResetBackground(u8 *w) {
    memset(w + BY_GAME(0x457, 0x45B), 0, 3);
    w[BY_GAME(0x451, 0x455)] = 0;
    w[BY_GAME(NFU(0x961), NF2(0x989))] = 0;
    w[0x42B] = 0;
    cnLBS_Init_LobbyBgProcess();
    cnLBS_Init_LobbyBgBurstProcess();
}

typedef struct { u8 unk0[BY_GAME(NFU(0x94F), 0x977)]; u8 unk94F; s32 unk950; s32 unk954; s32 unk958; } NetFrontTimer;

void switch_front_subscreen(u8 *w, s32 kind);
void enter_room_leave_flow(void);
void init_auto_room_exit(void);

#ifdef VERSION_F2
void switch_front_subscreen(u8 *w, s32 kind);
void enter_room_leave_flow(void);
void RoomEntry_Restart(u8 *w, s32 kind);
/* Acts on something the server asked for in the background while the player was on a screen.

   In: w, the front end's work. Out: 1 when it started another screen, 0 when there was nothing to do. It acts only
   while the idle-time and connection checks are on. In order: a game is starting (go to the game start screen); a
   notice about a member (open it); or the place the player is in has closed, and then the player is taken out of the
   plaza, lobby or room, by the screen they are on.
   Runs every frame from the screens a server request can interrupt (FrontEnd_RunFrame while a pop-up is open, the
   automatic room choice, the room and game start screens).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. File 2 keeps the notes 4 bytes further on in its work, also handles screen 2 (the plaza menu),
   and restarts the room entry on screen 14 (its automatic room choice); File 1 leaves the room on screen 13 (its
   automatic room choice). */
s32 FrontEnd_HandleRequests(u8 *w) {
    if ((s8)w[0x45A] != 0) {
        if ((s8)w[0x455] != 0) {
            start_game_start_screen();
            return 1;
        }
        if ((s8)w[NF2(0x989)] == 1) {
            open_member_notice_screen(w, 0);
            return 1;
        }
        if ((s8)w[NF2(0x989)] == 2) {
            open_member_notice_screen(w, 1);
            return 1;
        }
        switch ((s8)w[0]) {
        case 2:
            if ((s8)w[0x45B] == 1 || (s8)w[0x45C] == 1) {
                PlazaMenu_Return(w, 1);
                return 1;
            }
            break;
        case 3:
            if ((s8)w[0x45C] == 1) {
                switch_front_subscreen(w, 1);
                return 1;
            }
            if ((s8)w[0x45D] == 1) {
                switch_front_subscreen(w, 2);
                return 1;
            }
            break;
        case 4:
            if ((s8)w[0x45D] == 1) {
                enter_room_leave_flow();
                return 1;
            }
            break;
        case 0xE:
            if ((s8)w[0x45D] == 1) {
                RoomEntry_Restart(w, 0);
                return 1;
            }
            break;
        }
    }
    return 0;
}
#else
/* Acts on something the server asked for in the background while the player was on a screen.

   In: w, the front end's work. Out: 1 when it started another screen, 0 when there was nothing to do. It acts only
   while the idle-time and connection checks are on. In order: a game is starting (go to the game start screen); a
   notice about a member (open it); or the place the player is in has closed, and then the player is taken out of the
   plaza, lobby or room, by the screen they are on.
   Runs every frame from the screens a server request can interrupt (FrontEnd_RunFrame while a pop-up is open, the
   automatic room choice, the room and game start screens).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. File 2 keeps the notes 4 bytes further on in its work, also handles screen 2 (the plaza menu),
   and restarts the room entry on screen 14 (its automatic room choice); File 1 leaves the room on screen 13 (its
   automatic room choice).
   Not in the PAL release. */
s32 FrontEnd_HandleRequests(u8 *w) {
    if ((s8)w[0x456] != 0) {
        if ((s8)w[0x451] != 0) {
            start_game_start_screen();
            return 1;
        }
        if ((s8)w[NFU(0x961)] == 1) {
            open_member_notice_screen(w, 0);
            return 1;
        }
        if ((s8)w[NFU(0x961)] == 2) {
            open_member_notice_screen(w, 1);
            return 1;
        }
        switch ((s8)w[0]) {
        case 3:
            if ((s8)w[0x458] == 1) {
                switch_front_subscreen(w, 1);
                return 1;
            }
            if ((s8)w[0x459] == 1) {
                switch_front_subscreen(w, 2);
                return 1;
            }
            break;
        case 4:
            if ((s8)w[0x459] == 1) {
                enter_room_leave_flow();
                return 1;
            }
            break;
        case 0xD:
            if ((s8)w[0x459] == 1) {
                init_auto_room_exit();
                return 1;
            }
            break;
        }
    }
    return 0;
}
#endif
#ifdef VERSION_F1_US
extern u8 gUsWrongVersion;      /* 0x8A6500: the server refused this game version (regional/) */
extern s8 gUsWrongVersionTries; /* 0x8A54C0 */
#endif

/* Watches the clocks that can end an online session: the server's silence timer, the time limit, a lost connection,
   and a server order to leave.

   When the game runs it: every frame, from FrontEnd_RunFrame, right after the server's news is taken in. In: w, the
   front end's work. Out: 1 when it sent the player to another screen (FrontEnd_RunFrame then does nothing more this
   frame), else 0. While the idle-time and connection checks are on (byte 0x456), a timer running out or a dropped
   connection ends the session at once: the "connection ended" screen (6) with reason 3 for the time limit, 6 for a
   lost connection or a silent server, 5 and 7 for the server's two orders to leave (its order note, 1 or 2). While a
   web page is open instead (byte 0x449), the same causes only set gBrowserLeaving, which makes the browser close
   first.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. File 2 counts the time limit only when one is set (its own time-limit switch); File 1 always
   counts it.
   Not in File 1's PAL release. */
s32 FrontEnd_WaitTimers(NetFrontWork *w) {
    w->unk53C--;     /* the silence timer: frames since the server last sent anything */
    if (w->unk0 != 6) {
        /* In the lobby proper. A pressed button refreshes the time limit from the server's clock. */
        if ((s8)w->unk456 != 0) {
            if (gNetPad[0] != 0 || D_0062DCE8[0] != 0) {
                Lobby_GetTimeLimit(&w->unk540);
            }
            if (BY_GAME(1, w->unk544 != 0) && --w->unk540 < 0) {
                enter_screen_mode(3);
                return 1;
            }
            if (CpInetGetStatus() != 0 || *(u8 *)&gBrowserLeaving != 0) {
                enter_screen_mode(6);
                return 1;
            }
            if (w->unk53C < 0) {
                enter_screen_mode(6);
                return 1;
            }
            if (w->unk546 == 1) {
#ifdef VERSION_F1_US    /* a wrong game version goes to screen 8 the first two times */
                if (gUsWrongVersion != 0) {
                    if (++gUsWrongVersionTries < 3) {
                        enter_screen_mode(8);
                    } else {
                        enter_screen_mode(5);
                    }
                } else {
                    enter_screen_mode(5);
                }
#else
                enter_screen_mode(5);
#endif
                return 1;
            }
            if (w->unk546 == 2) {
                enter_screen_mode(7);
                return 1;
            }
        } else if (w->unk449 == 1) {
            /* A web page is open: the same causes only ask the browser to close. */
            if (*(u8 *)&gBrowserLeaving == 0) {
                if (gNetPad[0] != 0 || D_0062DCE8[0] != 0) {
                    Lobby_GetTimeLimit(&w->unk540);
                }
                if (w->unk53C < 0) {
                    gBrowserLeaving = 1;
#ifndef VERSION_F2
                } else if (--w->unk540 < 0) {
                    gBrowserLeaving = 1;
#endif
                } else if (w->unk546 == 1 || w->unk546 == 2) {
                    gBrowserLeaving = 1;
                } else if (CpInetGetStatus() != 0) {
                    gBrowserLeaving = 1;
#ifdef VERSION_F2
                } else if (w->unk544 != 0 && --w->unk540 < 0) {
                    gBrowserLeaving = 1;
#endif
                }
            }
        }
    }
    return 0;
}

/* Counts two slow lobby clocks that make the room screen fetch fresh news. Once every 0x1E (30) frames (1 second):
   the first clock, when it is running, goes down by one second, and when it reaches 0 the second is set to 4 seconds;
   the second goes down by one, and when it passes 0 it starts again at 0x14 (20 seconds) and raises the "members
   changed" mark, which makes the room's member screen ask for the room's time left again. In: w, the front end's
   work.
   Runs every frame from FrontEnd_RunFrame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void LobbyTimers_CountDown(NetFrontTimer *w) {
    w->unk954--;
    if (w->unk954 < 0) {
        w->unk954 = 0x1E;
        if (w->unk950 != 0) {
            w->unk950--;
            if (w->unk950 <= 0) {
                w->unk950 = 0;
                w->unk958 = 4;
            }
        }
        w->unk958--;
        if (w->unk958 < 0) {
            w->unk958 = 0x14;
            w->unk94F = 1;
        }
    }
}

#ifdef VERSION_F2
/* Draws a line of lobby text at a place on screen. In: x, y, the place; align, which layer the text goes on (0 the
   furthest back, then 1, then 2 in front; File 2 has a fourth, 3); s, the text.
   The lobby's screens call it every frame for each line of text they show.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. File 2 has one more layer (3) than File 1. */
void draw_lobby_text(s32 x, s32 y, s8 align, void *s) {
    switch ((u8)align) {
    case 0:
        set_active_font_draw_order_second_entry(-0x22);
        set_active_font_render_flag(1);
        break;
    case 1:
        set_active_font_draw_order_second_entry(-0x12);
        set_active_font_render_flag(1);
        break;
    case 2:
        set_active_font_draw_order_second_entry(-2);
        set_active_font_render_flag(1);
        break;
    case 3:
        set_active_font_draw_order_second_entry(-0x1E);
        set_active_font_render_flag(1);
        break;
    }
    set_active_font_cursor_xy_second_entry(x, y);
    draw_text_no_shadow((char *)s);
}
#else
/* Draws a line of lobby text at a place on screen. In: x, y, the place; align, which layer the text goes on (0 the
   furthest back, then 1, then 2 in front; File 2 has a fourth, 3); s, the text.
   The lobby's screens call it every frame for each line of text they show.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. File 2 has one more layer (3) than File 1.
   Not in the PAL release. */
void draw_lobby_text(s32 x, s32 y, s8 align, void *s) {
    switch ((u8)align) {
    case 0:
        set_active_font_draw_order_second_entry(-0x22);
        set_active_font_render_flag(1);
        break;
    case 1:
        set_active_font_draw_order_second_entry(-0x12);
        set_active_font_render_flag(1);
        break;
    case 2:
        set_active_font_draw_order_second_entry(-2);
        set_active_font_render_flag(1);
        break;
    }
    set_active_font_cursor_xy_second_entry(x, y);
    draw_text_no_shadow((char *)s);
}
#endif

/* Draws a line of lobby text at x, y on one of three layers (align 0 the furthest back, 1, 2 in front). The same as
   draw_lobby_text, except that it leaves the font's drawing switch as it is. In: s, the text.
   Called by the message box drawing (draw_message_box_text) each frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Lobby_DrawTextAlignedPlain(s32 x, s32 y, u8 align, char *s) {
    switch (align) {
    case 0:
        set_active_font_draw_order_second_entry(-0x22);
        break;
    case 1:
        set_active_font_draw_order_second_entry(-0x12);
        break;
    case 2:
        set_active_font_draw_order_second_entry(-2);
        break;
    }
    set_active_font_cursor_xy_second_entry(x, y);
    draw_text_no_shadow(s);
}

/* Chooses the colour of the lobby text drawn next. In: i, a place in the lobby's table of colours (0 is the plain
   colour).
   Called before each lobby text is drawn.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void ui_draw_set_color(s16 i) {
    set_second_font_color(D_005D6080[i]);
}

/* Chooses the size of the lobby text drawn next. In: a, the width and height of a letter in dots.
   Called before each lobby text is drawn.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void ui_draw_set_size(s32 a) {
    set_font_glyph_sizes(a, a);
}

/* Starts fading the picture in. In: id, which fade; a1, how many frames it takes.
   Called by many lobby screens as they open.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void fade_screen_in(s32 id, s32 a1) {
    Net_fade_execute(id, a1, 0);
}

/* Starts fading the picture out. In: id, which fade; a1, how many frames it takes.
   Called by many lobby screens as they close.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void fade_screen_out(s32 id, s32 a1) {
    Net_fade_execute(id, a1, 1);
}

/* Says whether the fades have finished. Out: 1 when no fade is running, 0 while one is. Screens that fade in or out
   ask it every frame before they go on (the account screens, the "connection ended" screens, the notices and
   more).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 is_fade_idle(void) {
    return !Net_fade_check();
}

/* Clears the fade's notes, so no fade is running or left on screen. Runs when a screen starts afresh (FrontEnd_Reset,
   FrontEnd_Setup, the account screens, the "connection ended" screens, the top menu).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void FrontEnd_ClearFade(void) {
    clear_fade_work();
}

/* Copies the spare copy of the friend list (0x960 bytes) into the block that is saved to the memory card.
   Runs when the player keeps changes to the friend list, before it is saved (FriendList_SaveStep).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void copy_temp_friends_to_cnfile(void) {
    memcpy(CNFile, tmp_friend_data, NET_FRIENDS_SIZE);
}

/* Makes the spare copy of the friend list, which holds the player's changes, the friend list in use.
   Runs after the changed list was saved to the memory card (FriendList_SaveStep, the mailbox, the member page and
   the friend page).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void restore_friends_from_temp(void) {
    memcpy(Friend_data, tmp_friend_data, NET_FRIENDS_SIZE);
}

/* Copies the friend list in use over its spare copy. Before changes, this gives the changes a fresh copy to work on
   (FriendList_ScanPlayers, the mailbox, the member page); after a failed save it throws the changes away
   (FriendList_SaveStep).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void FriendData_CopyToTemp(void) {
    memcpy(tmp_friend_data, Friend_data, NET_FRIENDS_SIZE);
}

/* Wipes the block list: the 30 names (0x30 bytes each, 0x5A0 bytes in all) of players whose mail is not kept.
   Runs when the online front end starts (FrontEnd_Reset, File 2's FrontEnd_Setup).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void FriendBuffer_Clear(void) {
    memset(D_008B5440, 0, F2_WEST(0x5A0, 0x690));
}

/* Writes a name into the first empty place of a table of 30 names (0x30 bytes each). In: tbl, the table; name, the
   name. Out: 0 when it was added, 1 when the table is full.
   Called when a name is added to a list, for example blocking a mail sender (File 2's Mailbox_StepBlockSender).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 add_name_to_first_free_slot(char (*tbl)[NET_FRIEND_SIZE], const char *name) {
    s32 i;

    for (i = 0; i < 30; i++) {
        if (tbl[i][0] == 0) {
            strcpy(tbl[i], name);
            return 0;
        }
    }
    return 1;
}

/* Chooses the picture of the two-way choice on screen 15, every frame: picture 0x1E while the choice's cursor is on
   the first answer, 0x1F on the second. In: o, the choice's small job.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void TwoStateWidget_PickPicture(u8 *o) {
    if ((*(s8 **)(o + 0x10))[BY_GAME(6, 7)] == 0) {
        *(s16 *)(o + 0x22) = 0x1E;
    } else {
        *(s16 *)(o + 0x22) = 0x1F;
    }
}

typedef struct { s8 state; u8 unk1[BY_GAME(5, 6)]; u8 cursor; u8 unk7[BY_GAME(0x11, 0x10)]; s32 unk18; } NetSubMenu;
s32 cursor_nav_byte(u8 *, s32, s32);
s32 input_pressed(s32);

s32 SubMenu_RunTwoState();
void TwoStateWidget_PickPicture();
void clear_overlay_callback_pool(void);
u8 *allocate_first_free_overlay_callback(void);
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
void draw_lobby_text(s32, s32, s8, void *);

/* Screen 15 of the front end: a page of text with a two-way choice the player must make before going on (which of the
   two ways into the lobby to use).

   When the game runs it: every frame while the front end is on screen 15. In: w, the front end's work. Step 0 builds
   the pictures (two arrows, the choice, a box (picture 0x1D of the lobby's picture set), the frame). Step 1 runs the
   choice; when the player confirms, the answer (0 or 1) is kept as the way into the lobby (D_008B90A3) and the front
   end goes to screen 1. Every frame the page's lines of text are drawn.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. File 2 also clears the lobby's area and floor, and reads the answer one byte further on. Not in
   File 1's PAL release. */
void TwoStateScreen_Run(NetFrontWork *w) {
    NetWidget *o;
    s32 i;

    switch (w->step) {
    case 0:
        /* Step 0: clear the small jobs and the choice's notes, then build the page's pictures. Two arrows (picture
           0x23), the second one mirrored (flag 0x4000), at the left and right of the choice. */
        clear_overlay_callback_pool();
        memset(w->unk8D0, 0, sizeof(w->unk8D0));
        w->step++;
        for (i = 0; i < 2; i++) {
            o = (NetWidget *)allocate_first_free_overlay_callback();
            if (o == NULL) {
                return;
            }
            o->inUse = 1;
            o->drawn = 1;
            o->pic = 0x23;
            o->x = i * 0x160 + 0x80;
            o->y = 0xA0;
            o->flags |= (u16)(i == 0 ? 0 : 0x4000);
        }
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        /* The choice itself; TwoStateWidget_PickPicture swaps its picture with the cursor. */
        o->pic = 0x1E;
        o->unk10 = w->unk8D0;
        o->task = (void *)TwoStateWidget_PickPicture;
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        /* A box (picture 0x1D) and the frame (picture 5). */
        o->pic = 0x1D;
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = 5;
        break;
    case 1:
        /* Step 1: run the choice. Once confirmed, go to front end screen 1 and keep the answer in D_008B90A3. */
        if (SubMenu_RunTwoState(w) == 1) {
            w->unk0 = 1;
            w->step = 0;
            w->step2 = 0;
#ifdef VERSION_F2
            ClassInfo_by39[0] = 0;
            gLobbyArea[0] = 0;
            gLobbyFloor[0] = 0;
            D_008B90A3[0] = ((s8 *)w->unk8D0)[7];
#else
            D_008B90A3[0] = ((s8 *)w->unk8D0)[6];
#endif
        }
        break;
    }
    /* Every frame: the page's text, in the plain colour: a heading, the labels beside the choice, and three lines of
       explanation at the bottom. */
    ui_draw_set_color(0);
    ui_draw_set_size(0x14);
    draw_lobby_text(JP_US(F2_WEST(0x10E, 0x127), 0x127), 0x6AD, 2, D_005ED648);
    ui_draw_set_size(0x10);
    draw_lobby_text(0xE8, 0x88, 2, D_005ED658);
    draw_lobby_text(0x168, 0xC0, 2, D_005ED660);
    draw_lobby_text(0x198, 0xD0, 2, D_005ED670);
    draw_lobby_text(0x158, 0xE8, 2, D_005ED678);
    draw_lobby_text(0x198, 0xF8, 2, D_005ED670);
    draw_lobby_text(JP_US(F2_WEST(0x122, 0x131), 0x131), 0x118, 2, D_005ED688);
    ui_draw_set_size(0x14);
    draw_lobby_text(0x78, 0x138, 2, D_005ED690);
    draw_lobby_text(0x78, 0x14E, 2, D_005ED6B0);
    draw_lobby_text(0x78, 0x164, 2, D_005ED6D0);
}

/* Runs the two-way choice for one frame: left and right move its cursor between the two answers, confirm takes the
   answer. In: w, the front end's work. Out: 1 from the frame after confirm was pressed, else 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. The choice's notes are at 0x8D0 of the work in File 1 and 0x8F8 in File 2.
   Not in File 1's PAL release. */
s32 SubMenu_RunTwoState(u8 *w) {
    NetSubMenu *m = (NetSubMenu *)(w + BY_GAME(NFU(0x8D0), NF2(0x8F8)));

    switch (m->state) {
    case 0:
        /* The cursor moves between answers 0 and 1 with left and right, stopping at the ends. If it did not move and
           confirm (0x20) was pressed, the choice is made; a cancel press (0x10) is read and ignored. */
        if (cursor_nav_byte(&m->cursor, 1, 3) == 0) {
            if (input_pressed(PAD_OK) != 0) {
                m->state = 1;
                m->unk18 = 2;
            } else {
                input_pressed(PAD_BACK);
            }
        }
        break;
    case 1:
        return 1;
    }
    return 0;
}

#ifndef VERSION_F2   /* File 2 has its own copies, in front_end_setup_f2.c */
/* SoftkeyTextureSet: soft key texture set. Makes the on-screen keyboard's picture (resource 0x4100) the one that is
   drawn with next. The keyboard's drawing (DispSoftkeyboard) calls it before it draws the keyboard.
   Name: from Monster Hunter G's symbols (mh1-xbox's MHG symbol list).
   Games: File 1 only.
   Versions: Japanese. File 2 has its own copy in front_end_setup_f2.c.
   Not in the PAL release. */
void SoftkeyTextureSet(void) {
    s32 tex = rescache_lookup_current(0x4100);

    flReloadTexture(1, &tex);
    flSetRenderState(RS_TEXTURE, tex);
}

/* SetBlendingMode: set blending mode. Does nothing in Outbreak; the keyboard's drawing (DispSoftkeyboard) still calls
   it, as Monster Hunter's does.
   Name: from Monster Hunter G's symbols (mh1-xbox's MHG symbol list).
   Games: File 1 only.
   Versions: Japanese. File 2 has its own copy in front_end_setup_f2.c.
   Not in the PAL release. */
void SetBlendingMode(s32 mode) {
}
#endif

/* Lb_eat_to_eat: Lb_ stands for lobby code from Monster Hunter.
   Lb_eat_to_eat: keeps the lobby's system menu shut for 4 frames, so the button press that closed the on-screen
   keyboard does not open the menu too (it "eats" the press). Runs each time the keyboard closes (SoftKeyboard_exit).
   Name: from Monster Hunter 1's decomp (mh1-xbox), whose lobby code has the same name.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Lb_eat_to_eat(void) {
    ((NetFrontWork *)gNetFront)->eatFrames = 4;
}

/* Returns the setting byte of the downloaded scenario records (it only calls read_profile_blob_signed_mode_byte; File
   2 always gets 0). What the setting does is not known yet. Runs when the chat rows, the play record page, the user
   list and the scenario pictures of the room screens are drawn.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s8 read_profile_signed_mode_byte(void) {
    return read_profile_blob_signed_mode_byte();
}

/* Moves a menu's cursor one place when the player presses a direction, with the cursor sound.

   In: cursor, the cursor (a number from 0 to max); max, the last place; which, how it moves: 0 up and down, wrapping
   round at the ends; 1 left and right, wrapping; 2 up and down, stopping at the ends; 3 left and right, stopping.
   The arrow keys of a USB keyboard work too. Out: 1 when the cursor moved, else 0.
   Runs every frame a lobby menu waits for the player (the account menus, the main menu, the mailbox, the room and
   member screens and many more).
   Name: worked out from what it does (first given by the PAL server project's labels).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 cursor_nav_byte(u8 *cursor, s32 max, s32 which) {
    u8 axis = which;
    s32 back;
    s32 forward;
    s32 backKey;
    s32 forwardKey;

    /* Pick the two buttons and the two keyboard keys for this kind of move. The masks hold a direction button and
       the same direction on the stick: 0x10001 up, 0x20002 down, 0x40004 left, 0x80008 right. The keys are USB key
       codes: 0x52 Up Arrow, 0x51 Down, 0x50 Left, 0x4F Right. */
    if ((axis == 0) | (axis == 2)) {
        back = 0x10001;
        forward = 0x20002;
        backKey = 0x52;
        forwardKey = 0x51;
    } else {
        back = 0x40004;
        forward = 0x80008;
        backKey = 0x50;
        forwardKey = 0x4F;
    }
    /* Back (up or left): one place lower. At place 0, kinds 0 and 1 wrap round to the last place; kinds 2 and 3 stay
       and answer "not moved". */
    if (input_pressed(back) != 0 || gNetUsbKey[0] == backKey) {
        if (axis < 2) {
            if (*(s8 *)cursor == 0) {
                *cursor = max;
            } else {
                (*(s8 *)cursor)--;
            }
        } else {
            if (*(s8 *)cursor == 0) {
                return 0;
            }
            (*(s8 *)cursor)--;
        }
        request_bank12_sound_by_event(0);
        return 1;
    }
    /* Forward (down or right): one place higher, wrapping or stopping at the last place in the same way. */
    if (input_pressed(forward) != 0 || gNetUsbKey[0] == forwardKey) {
        if (axis < 2) {
            if (*(s8 *)cursor == (u8)max) {
                *cursor = 0;
            } else {
                (*(s8 *)cursor)++;
            }
        } else {
            if (*(s8 *)cursor == (u8)max) {
                return 0;
            }
            (*(s8 *)cursor)++;
        }
        request_bank12_sound_by_event(0);
        return 1;
    }
    return 0;
}

/* The same as cursor_nav_byte for a cursor kept in a bigger number (16 bits), for lists longer than 127 lines.
   Called every frame by the member screen after a game (Handoff_RunMemberScreen); the player sees the cursor move.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 cursor_nav_short(s16 *cursor, s32 max, s32 which) {
    u8 axis = which;
    s32 forward;
    s32 backKey;
    s32 forwardKey;
    s32 back;

    if ((axis == 0) | (axis == 2)) {
        back = 0x10001;
        forward = 0x20002;
        backKey = 0x52;
        forwardKey = 0x51;
    } else {
        back = 0x40004;
        forward = 0x80008;
        backKey = 0x50;
        forwardKey = 0x4F;
    }
    if (input_pressed(back) != 0 || gNetUsbKey[0] == backKey) {
        if (axis < 2) {
            if (*cursor == 0) {
                *cursor = max;
            } else {
                (*cursor)--;
            }
        } else {
            if (*cursor == 0) {
                return 0;
            }
            (*cursor)--;
        }
        request_bank12_sound_by_event(0);
        return 1;
    }
    if (input_pressed(forward) != 0 || gNetUsbKey[0] == forwardKey) {
        if (axis < 2) {
            if (*cursor == (u16)max) {
                *cursor = 0;
            } else {
                (*cursor)++;
            }
        } else {
            if (*cursor == (u16)max) {
                return 0;
            }
            (*cursor)++;
        }
        request_bank12_sound_by_event(0);
        return 1;
    }
    return 0;
}

s32 test_requested_held_menu_input_mask();
s32 input_pressed(s32);

/* Code note: the locals' order, the repeat counter read into a 16-bit local and the order forward then back follow
   the original. */
/* The same as cursor_nav_byte, but a held direction keeps moving the cursor: after a first press it waits 0x14 (20)
   frames, then steps once every 10.

   In: cursor, max, which: as cursor_nav_byte. Out: 1 when the cursor moved, else 0. The waits are counted in two
   small counters, one for up and down and one for left and right.
   Runs every frame a lobby question with a held cursor waits (the mailbox, the friend and block lists, the saved
   members).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 Cursor_NavRepeat(s8 *cursor, s8 max, s32 which) {
    u8 axis = which;
    u16 *rep;
    u16 t;
    s32 back;
    s32 forward;
    s32 backKey;
    s32 forwardKey;

    if ((axis == 0) | (axis == 2)) {
        back = 0x10001;
        forward = 0x20002;
        backKey = 0x52;
        forwardKey = 0x51;
        rep = &D_0023C038;
    } else {
        back = 0x40004;
        forward = 0x80008;
        backKey = 0x50;
        forwardKey = 0x4F;
        rep = &D_0023C03A;
    }
    /* A fresh press moves at once and starts the long wait, 0x14 (20) frames. */
    if (input_pressed(back) != 0 || gNetUsbKey[0] == backKey) {
        *rep = 0x14;
        goto stepBack;
    }
    if (input_pressed(forward) != 0 || gNetUsbKey[0] == forwardKey) {
        *rep = 0x14;
        goto stepForward;
    }
    /* No fresh press: while the wait is running, count it down and do nothing. */
    if ((t = *rep) != 0) {
        *rep = t - 1;
        return 0;
    }
    /* The wait is over and the direction is still held: move again and wait 10 frames. */
    if (test_requested_held_menu_input_mask(back) != 0 || D_0062DCE8[0] == backKey) {
        *rep = 10;
        goto stepBack;
    }
    if (test_requested_held_menu_input_mask(forward) != 0 || D_0062DCE8[0] == forwardKey) {
        *rep = 10;
        goto stepForward;
    }
    return 0;
/* The two moves, as in cursor_nav_byte. */
stepForward:
    if (axis < 2) {
        if (*cursor == (u8)max) {
            *cursor = 0;
        } else {
            (*cursor)++;
        }
    } else {
        if (*cursor == (u8)max) {
            return 0;
        }
        (*cursor)++;
    }
    request_bank12_sound_by_event(0);
    return 1;
stepBack:
    if (axis < 2) {
        if (*cursor == 0) {
            *cursor = max;
        } else {
            (*cursor)--;
        }
    } else {
        if (*cursor == 0) {
            return 0;
        }
        (*cursor)--;
    }
    request_bank12_sound_by_event(0);
    return 1;
}

/* The same as Cursor_NavRepeat (a cursor that keeps moving while a direction is held), with the Tab key of a USB
   keyboard added: Tab moves forward and Shift with Tab moves back.

   In: cursor, max, which: as cursor_nav_byte. Out: 1 when the cursor moved, else 0. It has two wait counters of its
   own, one for up and down and one for left and right. Key code 0x2B is Tab; the mask 0x22 is either Shift key.
   Runs every frame the mailbox's message menu is up (File 1's mailbox, File 2's Mailbox_StepMessageMenu).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 Cursor_NavRepeatKeyboard(s8 *cursor, s8 max, s32 which) {
    u8 axis = which;
    u16 *rep;
    u16 t;
    s32 back;
    s32 forward;
    s32 backKey;
    s32 forwardKey;

    if ((axis == 0) | (axis == 2)) {
        back = 0x10001;
        forward = 0x20002;
        backKey = 0x52;
        forwardKey = 0x51;
        rep = &D_0023C03C;
    } else {
        back = 0x40004;
        forward = 0x80008;
        backKey = 0x50;
        forwardKey = 0x4F;
        rep = &D_0023C03E;
    }
    if (input_pressed(back) != 0 || gNetUsbKey[0] == backKey || (gNetUsbKey[0] == 0x2B && (gNetUsbMods[0] & 0x22))) {
        *rep = 0x14;
        goto stepBack;
    }
    if (input_pressed(forward) != 0 || gNetUsbKey[0] == forwardKey || gNetUsbKey[0] == 0x2B) {
        *rep = 0x14;
        goto stepForward;
    }
    if ((t = *rep) != 0) {
        *rep = t - 1;
        return 0;
    }
    if (test_requested_held_menu_input_mask(back) != 0 || D_0062DCE8[0] == backKey
        || (D_0062DCE8[0] == 0x2B && (gNetUsbMods[0] & 0x22))) {
        *rep = 10;
        goto stepBack;
    }
    if (test_requested_held_menu_input_mask(forward) != 0 || D_0062DCE8[0] == forwardKey || D_0062DCE8[0] == 0x2B) {
        *rep = 10;
        goto stepForward;
    }
    return 0;
stepForward:
    if (axis < 2) {
        if (*cursor == (u8)max) {
            *cursor = 0;
        } else {
            (*cursor)++;
        }
    } else {
        if (*cursor == (u8)max) {
            return 0;
        }
        (*cursor)++;
    }
    request_bank12_sound_by_event(0);
    return 1;
stepBack:
    if (axis < 2) {
        if (*cursor == 0) {
            *cursor = max;
        } else {
            (*cursor)--;
        }
    } else {
        if (*cursor == 0) {
            return 0;
        }
        (*cursor)--;
    }
    request_bank12_sound_by_event(0);
    return 1;
}

s32 test_requested_held_menu_input_mask();
s32 input_pressed(s32);

#ifdef VERSION_F2
/* Moves the cursor of a long list that scrolls, when the player presses or holds up or down.

   In: top, the first line shown; row, the cursor's line among the shown ones (the cursor is on entry top + row);
   count, how many entries the list has; lines, how many fit on screen; mode, below 2 to wrap round from one end of
   the list to the other, 2 or more to stop at the ends.
   Out: 1 when a direction was acted on, 0 when nothing happened. The cursor sound plays when the cursor moved.
   A fresh press moves at once and waits 0x14 (20) frames; a held direction then moves every 5 frames
   (gListCursorDelay counts the wait).
   Runs every frame a long list is on screen (the friend and player lists, the member page, the room lists).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. File 1's copy, below, has no mode: its cursor always stops at the ends. */
s32 Menu_MoveListCursor(s8 *top, u8 *row, u8 count, s32 lines, s32 mode) {
    s32 last;
    s32 n;

    /* A fresh press of up (0x10001) or down (0x20002) moves at once and starts the long wait. */
    if (input_pressed(0x10001) != 0) {
        gListCursorDelay = 0x14;
        goto up;
    }
    if (input_pressed(0x20002) != 0) {
        gListCursorDelay = 0x14;
        goto down;
    }
    /* While the wait runs, nothing moves. */
    if (gListCursorDelay != 0) {
        gListCursorDelay--;
        return 0;
    }
    /* A direction still held after the wait moves again, every 5 frames. */
    if (test_requested_held_menu_input_mask(0x10001) != 0) {
        gListCursorDelay = 5;
        goto up;
    }
    if (test_requested_held_menu_input_mask(0x20002) != 0) {
        gListCursorDelay = 5;
        goto down;
    }
    return 0;
/* Up: the cursor goes one line up. If it was already on the top line shown, the list scrolls up one entry instead;
   at the very top of the list it wraps to the bottom (modes below 2) or stays. */
up:
    (*row)--;
    if ((s8)*row < 0) {
        if (*top == 0) {
            if ((u8)mode < 2) {
                n = (u8)count;
                if (n >= (u8)lines) {
                    *top = n - (u8)lines;
                    *row = (u8)lines - 1;
                } else {
                    *top = 0;
                    *row = n - 1;
                    if (n < 2) {
                        return 1;
                    }
                }
                request_bank12_sound_by_event(0);
            } else {
                *row = 0;
            }
        } else {
            (*top)--;
            *row = 0;
            request_bank12_sound_by_event(0);
        }
    } else {
        request_bank12_sound_by_event(0);
    }
    return 1;
/* Down: the cursor goes one line down. Past the last line shown, the list scrolls down one entry; past the last
   entry it wraps to the top (modes below 2) or stays. */
down:
    (*row)++;
    last = (u8)lines - 1;
    if (last < *row) {
        if (*row + *top >= (u8)count) {
            if ((u8)mode < 2) {
                *top = 0;
                *row = 0;
            } else {
                *row = last;
                return 1;
            }
        } else {
            (*top)++;
            *row = last;
        }
    } else if (*row + *top >= (u8)count) {
        if ((u8)mode < 2) {
            *top = 0;
            *row = 0;
            if ((u8)count < 2) {
                return 1;
            }
        } else {
            (*row)--;
            return 1;
        }
    }
    request_bank12_sound_by_event(0);
    return 1;
}
#else
/* Moves the cursor of a long list that scrolls, when the player presses or holds up or down. File 1's copy: as File
   2's above, without the mode; the cursor always stops at the ends of the list.

   In: top, the first line shown; row, the cursor's line among the shown ones; count, how many entries the list has;
   lines, how many fit on screen. Out: 1 when a direction was acted on, 0 when nothing happened.
   Runs every frame a long list is on screen (the member page, the saved members, the room lists).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 Menu_MoveListCursor(s8 *top, u8 *row, s32 count, s32 lines) {
    s32 last;

    /* A fresh press of up (0x10001) or down (0x20002) moves at once and starts the long wait. */
    if (input_pressed(0x10001) != 0) {
        gListCursorDelay = 0x14;
        goto up;
    }
    if (input_pressed(0x20002) != 0) {
        gListCursorDelay = 0x14;
        goto down;
    }
    /* While the wait runs, nothing moves. */
    if (gListCursorDelay != 0) {
        gListCursorDelay--;
        return 0;
    }
    /* A direction still held after the wait moves again, every 5 frames. */
    if (test_requested_held_menu_input_mask(0x10001) != 0) {
        gListCursorDelay = 5;
        goto up;
    }
    if (test_requested_held_menu_input_mask(0x20002) != 0) {
        gListCursorDelay = 5;
        goto down;
    }
    return 0;
/* Up: the cursor goes one line up. If it was already on the top line shown, the list scrolls up one entry instead;
   at the very top of the list it stays. */
up:
    (*row)--;
    if ((s8)*row < 0) {
        if (*top == 0) {
            *row = 0;
        } else {
            (*top)--;
            *row = 0;
            request_bank12_sound_by_event(0);
        }
    } else {
        request_bank12_sound_by_event(0);
    }
    return 1;
/* Down: the cursor goes one line down. Past the last line shown, the list scrolls down one entry; past the last
   entry it stays. */
down:
    (*row)++;
    last = (u8)lines - 1;
    if (last < *row) {
        if (*row + *top >= (u8)count) {
            *row = last;
            return 1;
        }
        (*top)++;
        *row = last;
    } else if (*row + *top >= (u8)count) {
        (*row)--;
        return 1;
    }
    request_bank12_sound_by_event(0);
    return 1;
}
#endif

/* Says whether the player confirmed this frame. Out: 1 when the confirm button (button number 0x20) was pressed or is
   repeating, or the Enter key (USB code 0x28) was pressed; else 0.
   Called every frame by the online screens that wait for a yes.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 input_confirm_pressed(void) {
    if ((gNetPadRepeat[0] | gNetPadPressed[0]) & US_F1(0x10, PAD_OK) || gNetUsbKey[0] == 0x28) {
        return 1;
    }
    return 0;
}

/* Says whether the player cancelled this frame. Out: 1 when the cancel button (button number 0x10) was pressed, or the
   Escape
   key (USB code 0x29); else 0.
   Called every frame by the online screens that can be left with cancel.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 input_cancel_pressed(void) {
    if (((gNetPadRepeat[0] & 0xF000F) | gNetPadPressed[0]) & PAD_BACK || gNetUsbKey[0] == 0x29) {
        return 1;
    }
    return 0;
}

/* Says whether one of the asked-for buttons was pressed this frame, on the controller or as its key on a USB keyboard.

   In: mask, the buttons asked about, each with its own number, added together when several are asked (0x20 confirm,
   0x10 cancel, 0x40004 left, 0x80008 right, 0x10001 up, 0x20002 down, and so on; each direction is a button number and
   the same direction on the stick). The four directions also count while held and repeating. Out: 1 when one was
   pressed, else 0. The keys: Enter for confirm, Escape for cancel, the arrows for the directions, Page Down, Page Up,
   End and Home for 0x800, 0x400, 0x80 and 0x40, F1 for 0x8000 and F2 for 0x100. @bug: the keyboard is tried only for
   the first button group of mask in the else-if chain below, but callers pass two groups (0x30 at sixteen places in the
   C alone, also 0x210, 0x8010 and 0xC000C), so for 0x30 the Escape key never counts, only Return.
   Runs every frame on almost every lobby screen that waits for a button.
   Name: worked out from what it does (first given by the PAL server project's labels).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 input_pressed(s32 mask) {
    if (((gNetPadRepeat[0] & 0xF000F) | gNetPadPressed[0]) & mask) {
        return 1;
    }
    if (mask & PAD_OK) {
        if (gNetUsbKey[0] == 0x28) {
            return 1;
        }
    } else if (mask & PAD_BACK) {
        if (gNetUsbKey[0] == 0x29) {
            return 1;
        }
    } else if (mask & 0x40004) {
        if (gNetUsbKey[0] == 0x50) {
            return 1;
        }
    } else if (mask & 0x80008) {
        if (gNetUsbKey[0] == 0x4F) {
            return 1;
        }
    } else if (mask & 0x10001) {
        if (gNetUsbKey[0] == 0x52) {
            return 1;
        }
    } else if (mask & 0x20002) {
        if (gNetUsbKey[0] == 0x51) {
            return 1;
        }
    } else if (mask & 0x800) {
        if (gNetUsbKey[0] == 0x4E) {
            return 1;
        }
    } else if (mask & 0x400) {
        if (gNetUsbKey[0] == 0x4B) {
            return 1;
        }
    } else if (mask & 0x80) {
        if (gNetUsbKey[0] == 0x4D) {
            return 1;
        }
    } else if (mask & 0x40) {
        if (gNetUsbKey[0] == 0x4A) {
            return 1;
        }
    } else if (mask & 0x8000) {
        if (gNetUsbKey[0] == 0x3A) {
            return 1;
        }
    } else if (mask & 0x100) {
        if (gNetUsbKey[0] == 0x3B) {
            return 1;
        }
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in online/lobby/menus/menu_input_f2.c. */
/* Says whether any of the asked-for buttons is held down right now. In: arg0, the buttons, one bit each. Out: 1 or
   0.
   Called every frame by the menu cursors (Cursor_NavRepeat) to repeat a held direction.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. File 2's own copy is in online/lobby/menus/menu_input_f2.c (it reads the keyboard too).
   Not in the PAL release. */
s32 test_requested_held_menu_input_mask(s32 arg0) {
    return (gNetPad[0] & arg0) != 0;
}

/* Says whether the player typed something that should go into a text box: the controller's button numbered 0x200
   (which button that is depends on the button map), or a
   keyboard key that makes a character. Keys that do not count: the control codes, Enter, Escape, Backspace, Tab, the
   arrows, the function and editing keys. Out: 1 or 0.
   Called every frame on screens with a text box (the chat line, File 2's on-screen keyboard) to open it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 is_typing_key_pressed(void) {
    u8 key;

    if (gNetPadPressed[0] & 0x200) {
        return 1;
    }
    key = gNetUsbKey[0];
    if (key < 4 || (key >= 0x3A && key <= 0x48) || (key >= 0x53 && key <= 0x86) || key >= 0x8C) {
        return 0;
    }
    switch (key) {
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x2B:
#ifndef VERSION_F1_US   /* US File 1 lets this key type */
    case 0x35:
#endif
    case 0x39:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x88:
    case 0x8A:
    case 0x8B:
        return 0;
    }
    return 1;
}

/* Empties the lobby's eight character places (the "avatars": the little figures that stand for players) and numbers
   each place 0 to 7. Each record is 0x10E0 bytes.
   Runs when the 3D lobby starts or the connection ends (ConnEnded_RunSteps, ConnError_RunSteps).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void clear_lobby_avatar_slots(void) {
    s32 i;
    u8 *p = (u8 *)gScreenWorkMem[0];

    for (i = 0; i < 8; i++) {
        memset(p, 0, 0x10E0);
        p[3] = i;
        p[0xB98] = i;
        p += 0x10E0;
    }
}

u8 *Avatar_Get(s32);
void init_lobby_avatar(u8 *, u8, s32);

/* Puts a player's character into the lobby.

   In: slot, the place to use, or below 0 for "the first free place from 1 to 7"; id, the player's number; state, the
   state the character starts in. With slot below 0 it does nothing when that player already has a character.

   Runs when a player joins the room (Room_TakeJoiner) or a game starts (MatchStart_Run); the player sees the figure
   appear.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void activate_lobby_avatar_slot(s32 slot, s32 id, u8 state) {
    u8 *p;
    s32 i;

    if (slot < 0) {
        p = Avatar_Get(1);
        for (i = 1; i < 8; i++, p += 0x10E0) {
            if (*(s8 *)p == 0) {
                init_lobby_avatar(p, p[3], id);
                p[4] = state;
                return;
            }
            if (p[0xB98] == id) {
                return;
            }
        }
    } else {
        p = Avatar_Get(slot);
        init_lobby_avatar(p, p[3], id);
        p[4] = state;
    }
}

void set_object_pad(u8 *, s8);

/* Sets a lobby character's record up from nothing: its place and player number, full size (scale 1), its starting
   spot on the lobby floor, a fresh position matrix (the numbers that say where the figure stands and which way it
   faces), and where its model data is. The player's own character is also given the controller. In: o, the record;
   slot, its place; kind, the player's number.
   Runs when a character's place is filled, as a player comes into the room (activate_lobby_avatar_slot).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void init_lobby_avatar(u8 *o, u8 slot, s32 kind) {
    f32 *p;

    memset(o, 0, 0x10E0);
    o[0] = 1;
    o[3] = slot;
    o[0xB98] = kind;
    *(f32 *)(o + 0xBC) = 1.0f;
    *(f32 *)(o + 0xB8) = 1.0f;
    *(f32 *)(o + 0xB4) = 1.0f;
    *(f32 *)(o + 0xF0) = 1.0f;
    p = D_0062EAF8[0]->unk8;
    *(f32 *)(o + 0x38) = p[0];
    *(f32 *)(o + 0x3C) = p[1];
    *(f32 *)(o + 0x40) = p[2];
    flmatInit((f32 *)(o + 0x50));
    *(s32 *)(o + 0x34) = gScreenWorkMem[0] + 0x8700 + kind * 0x1468;
    o[0x30] = kind;
    if (o[0xB98] == D_0062E23C[0]) {
        set_object_pad(o, slot);
    }
}

/* Takes a lobby character (an "avatar": the little figure that stands for a player) off the floor: wipes the record
   of the avatar whose player number is kind, keeping only its slot number.
   In: which, below 0 for the normal way; kind, the player number.
   @bug: when which is 0 or more and no avatar has that number, the function goes on to wipe the 0x10E0 bytes just
   past the eighth avatar. Its one caller (Room_RemoveLeaver) passes -1, so the shipped game never takes that path.
   Runs when a player leaves the room (Room_RemoveLeaver).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void clear_lobby_avatar(s32 which, s32 kind) {
    if (which < 0) {
        u8 *o = Avatar_Get(0);
        s32 i;

        for (i = 0; i < 8; i++, o += 0x10E0) {
            if ((s8)o[0] != 0 && o[0xB98] == kind) {
                u8 slot = o[3];

                memset(o, 0, 0x10E0);
                o[3] = slot;
                return;
            }
        }
    } else {
        u8 *o = Avatar_Get(0);
        s32 i;
        u8 slot;

        for (i = 0; i < 8; i++, o += 0x10E0) {
            if ((s8)o[0] != 0 && o[0xB98] == kind) {
                slot = o[3];
                memset(o, 0, 0x10E0);
                o[3] = slot;
                return;
            }
        }
        slot = o[3];
        memset(o, 0, 0x10E0);
        o[3] = slot;
    }
}

typedef struct { f32 x, y, z; } NetPos;
void dispatch_avatar_init_or_action(u8 *w);
s32 disabled_feature_query_zero(s32);
void disabled_positioned_debug_text_sink(s32 a, s32 line, const char *fmt, ...);
void publish_avatar_scale_and_root();

/* Runs the lobby's characters for one frame: up to eight little figures, one for each player in the lobby, walking
   about its floor.

   When the game runs it: every frame while the walk-about lobby is shown (File 1). For each character in use: read
   its controls, run its action, stop it walking through walls (the lobby's floor grid pushes it back; not while it
   is being walked to a place by the game), and pass its size and position on to its model. A debug switch that is
   off in the shipped game would print each position.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void update_lobby_avatars(void) {
    s32 i;
    DrawObjFull *o;
    f32 pos[4];

    for (i = 0, o = (DrawObjFull *)gScreenWorkMem[0]; i < 8; i++, o = (DrawObjFull *)((u8 *)o + 0x10E0)) {
        /* Only the places in use. Read the player's controls for this character, and turn the stick into direction
           buttons. */
        if (o->active != 0) {
            copy_mapped_input_to_actor(o);
            Avatar_StickToButtons(o);
            /* Run its action and animation for this frame. */
            dispatch_avatar_init_or_action((u8 *)o);
            /* Walls: slide the new position along the lobby's floor grid so the character cannot leave the floor.
               Skipped while the game itself is walking it to a place (action 7). */
            if (o->act[0] != 1 || o->motionKind != 7) {
                AvatarGrid_SlideStep(o->pos, o->prevPos, pos, gScreenWorkMem[0] + 0x14A40);
                *(NetPos *)o->pos = *(NetPos *)pos;
            }
            /* A debug print of the position; the switch it asks for is always off in the shipped game. */
            if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x76) != 0) {
                disabled_positioned_debug_text_sink(0x2F, i * 4 + 0x14, D_005ED6F0, o->pos[0]);
                disabled_positioned_debug_text_sink(0x2F, i * 4 + 0x15, D_005ED6F0, o->pos[1]);
                disabled_positioned_debug_text_sink(0x2F, i * 4 + 0x16, D_005ED6F0, o->pos[2]);
            }
            /* Pass the size and position on to the model, and move the parts that hang from it. */
            publish_avatar_scale_and_root(o);
            Avatar_UpdateHangingBones(o);
        }
    }
}

/* Gives a lobby character's size and position to its 3D model, so it is drawn at the right place and scale. In: o,
   the character. Does nothing for an unused place.
   Runs every frame for each lobby character (update_lobby_avatars).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void publish_avatar_scale_and_root(LbPlayerView *o) {
    if (o->unk0 != 0) {
        flmatMakeScale(F(u8 *, o->unk34, 0x820) + 0x40, o->unkB4[0], o->unkB4[1], o->unkB4[2]);
        flCalcTransSI(F(u8 *, o->unk34, 0x820), o->unk50);
    }
}

typedef struct { f32 x, y, z; } NetVec3;
void init_avatar_idle(u8 *);
void dispatch_avatar_action(u8 *);
void update_avatar_anim_and_motion(u8 *);

/* Runs one lobby character for a frame by its mode (kept in the character's record): mode 0 sets it up standing
   still; mode 1 remembers where it was and runs its action (stand, walk, turn...); then its animation moves on. In:
   w, the character. Runs every frame for each lobby character (update_lobby_avatars).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void dispatch_avatar_init_or_action(u8 *w) {
    switch (w[8]) {
    case 0:
        init_avatar_idle(w);
        break;
    case 1:
        *(NetVec3 *)(w + 0x44) = *(NetVec3 *)(w + 0x38);
        dispatch_avatar_action(w);
        break;
    case 2:
    case 3:
        break;
    }
    update_avatar_anim_and_motion(w);
}

void change_avatar_anim_default(u8 *, s32);

/* Sets a lobby character up standing still, over two frames. First frame: show all the parts of its model but the
   second, give it the size and height that go with its player character (from two tables of eight, one a
   character), and start the standing animation (motion 0x64, the figure standing). Second frame: switch it to mode 1
   with action 7 (walking to its place). In: w, the character.
   Runs the first two frames after a lobby character appears.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void init_avatar_idle(u8 *w) {
    s32 i;

    switch (w[9]) {
    case 0:
        /* First frame: show every part of the model (one byte each from 0xF4) but the second. */
        for (i = 0; i < *(u16 *)(*(u8 **)(w + 0x34) + 0x812); i++) {
            w[0xF4 + i] = 1;
        }
        w[0xF5] = 0;
        w[1] = F1_US(1, 0);
        w[0x524] = 5;
        *(f32 *)(w + 0xBA8) = 1.0f;
        *(NetScale *)(w + 0xB4) = D_005D6120[w[0xB98]];
        *(f32 *)(w + 0xAA8) = D_005D6180[w[0xB98]];
        w[9] = 1;
        change_avatar_anim_default(w, 0x64);
        break;
    case 1:
        /* Second frame: mode 1, action 7. */
        w[8] = 1;
        w[9] = 0;
        set_avatar_action((s8 *)w, 7);
        break;
    }
}

/* Runs a lobby character's action for a frame (only one kind exists, kind 0). In: o, the character. Runs every frame
   for each lobby character in mode 1 (dispatch_avatar_init_or_action).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void dispatch_avatar_action(u8 *o) {
    switch (o[9]) {
    case 0:
        dispatch_eight_lobby_avatar_action_modes(o);
        break;
    }
}

void run_avatar_idle_action();
void run_avatar_walk_action();
void run_avatar_turn_action();
void run_avatar_half_turn();
void run_avatar_direction_action();
/* Runs the action a lobby character is doing (kept in its record): 0 standing; 1 and 2 walking forward and back; 3
   turning; 4 a quick half turn; 5 moving after a turn; 6 looking at something (its text comes up); 7 being walked to
   a place by the game. In: o, the character. Runs every frame for each lobby character (dispatch_avatar_action).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void dispatch_eight_lobby_avatar_action_modes(u8 *o) {
    switch (*(u8 *)(o + 0x54f)) {
    case 0:
        run_avatar_idle_action(o);
        break;
    case 1:
    case 2:
        run_avatar_walk_action(o);
        break;
    case 3:
        run_avatar_turn_action(o);
        break;
    case 4:
        run_avatar_half_turn(o);
        break;
    case 5:
        run_avatar_direction_action(o);
        break;
    case 6:
        Avatar_ShowTextLines(o);
        break;
    case 7:
        Avatar_WalkToPlace(o);
        break;
    }
}

/* A lobby character standing still: the player's buttons can start, in this order, looking at something nearby, a
   quick half turn, a walk, or a turn. If none starts, the character turns on the spot with left and right. In: o,
   the character.
   Runs every frame while the character stands still.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void run_avatar_idle_action(u8 *o) {
    if (select_avatar_interaction(o) == 0 && select_avatar_half_turn(o) == 0 && select_avatar_walk_action(o, 0) == 0
            && select_avatar_turn_action(o) == 0) {
        rotate_avatar_heading(o);
    }
}

/* A lobby character walking: looking at something, a half turn or a change of walk come first. When forward and back
   are both let go (forward and back, on the pad or the stick), it goes into a turn if left or right is held, else
   stands still. It steers with left and right while walking. In: w, the character.
   Runs every frame of actions 1 and 2, walking forward or back (dispatch_eight_lobby_avatar_action_modes).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void run_avatar_walk_action(u8 *w) {
    if (select_avatar_interaction(w) == 0 && select_avatar_half_turn(w) == 0 && select_avatar_walk_action(w, 1) == 0) {
        if (!(*(s32 *)(w + 0xF80) & 0x30003)) {
            if (select_avatar_turn_action(w) != 0) {
                return;
            }
            set_avatar_action((s8 *)w, 0);
        }
        rotate_avatar_heading(w);
    }
}

/* A lobby character turning on the spot: looking at something, a half turn or a walk can start; when left and right
   (mask 0xC) are let go it stands still. In: o, the character.
   Runs every frame while the character turns.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void run_avatar_turn_action(u8 *o) {
    if (select_avatar_interaction(o) == 0 && select_avatar_half_turn(o) == 0 && select_avatar_walk_action(o, 0) == 0) {
        if (!(F(s32, o, 0xF80) & 0xC)) {
            set_avatar_action((s8 *)o, 0);
        }
        rotate_avatar_heading(o);
    }
}

void change_avatar_anim(u8 *, s32, f32, f32);

/* A lobby character's quick half turn: when the animation it was playing ends, face the other way (0x8000 is half a
   circle) and play the turn animation (0x86); when that ends, stand still. In: w, the character.
   Runs every frame of the half turn.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void run_avatar_half_turn(u8 *w) {
    switch (w[0xA]) {
    case 0:
        /* Bit 0x40 of byte 0x1F1 says the animation playing has reached its end. */
        if (*(s8 *)(w + 0x1F1) & 0x40) {
            w[0xA]++;
            *(s16 *)(w + 0x92) += -0x8000;
            change_avatar_anim(w, 0x86, 0.0f, 0.0f);
        }
        break;
    case 1:
        if (*(s8 *)(w + 0x1F1) & 0x40) {
            set_avatar_action((s8 *)w, 0);
        }
        break;
    }
}

/* A lobby character's action 5, moving after a turn: a walk can start from it; when every direction is let go (on the
   pad and the stick) it stands still; left and right steer. In: o, the character.
   Runs every frame of action 5 (dispatch_eight_lobby_avatar_action_modes).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void run_avatar_direction_action(u8 *o) {
    if (select_avatar_walk_action(o, 0) == 0) {
        if (!(F(s32, o, 0xF80) & 0xF000F)) {
            set_avatar_action((s8 *)o, 0);
        }
        rotate_avatar_heading(o);
    }
}

/* Starts a lobby character walking when forward (bit 1; action 1) or back (bit 2; action 2) is asked for. In: o, the
   character; held, 1 to read the buttons held down, 0 to read this frame's direction bits. Out: 1 when a walk
   started, else 0.
   Called every frame by the standing, walking and turning actions and by action 5 (moving after a turn).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 select_avatar_walk_action(u8 *o, s32 held) {
    s32 b;

    if (held) {
        b = F(s32, o, 0xF78);
    } else {
        b = F(s32, o, 0xF80);
    }
    if (b & 1) {
        set_avatar_action((s8 *)o, 1);
        return 1;
    }
    if (b & 2) {
        set_avatar_action((s8 *)o, 2);
        return 1;
    }
    return 0;
}

/* Starts a lobby character turning on the spot (action 3) when left or right (mask 0xC) is held. In: o, the
   character. Out: 1 when it started, else 0.
   Called every frame by the standing and walking actions.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 select_avatar_turn_action(u8 *o) {
    if (*(s32 *)(o + 0xF80) & 0xC) {
        set_avatar_action((s8 *)o, 3);
        return 1;
    }
    return 0;
}

/* Starts a lobby character's quick half turn (action 4) when back (bit 2) is pressed while the run button (bit 0x10)
   is held. In: o, the character. Out: 1 when it started, else 0.
   Called every frame by the standing, walking and turning actions.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 select_avatar_half_turn(u8 *o) {
    if (F(s32, o, 0xF80) & 2 && F(s32, o, 0xF78) & 0x10) {
        set_avatar_action((s8 *)o, 4);
        return 1;
    }
    return 0;
}

/* Starts a lobby character looking at something (action 6) when the confirm button (bit 0x20) is held and one of the
   lobby's points of interest is near. In: o, the character. Out: 1 when it started, else 0.
   Called every frame by the standing, walking and turning actions.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 select_avatar_interaction(u8 *o) {
    if ((F(s32, o, 0xF78) & 0x20) && find_nearby_interaction_trigger(o) != 0) {
        set_avatar_action((s8 *)o, 6);
        return 1;
    }
    return 0;
}

/* Looks for a point of interest in the lobby close to a character: goes down the lobby area's list (it ends at a number
   below 0) and takes the first whose centre is nearer than its radius (both in game units), measured flat along the
   floor. In: w, the character. Out: 1 when one was found (its number is kept in the character at 0xBB4), else 0.
   Called by select_avatar_interaction while the confirm button is held.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 find_nearby_interaction_trigger(u8 *w) {
    NetArea *a;

    a = D_0062EAF8[0]->unkC;
    while (1) {
        if (a->unk0 < 0) {
            break;
        }
        if (distance_between_points_ignoring_y((f32 *)(w + 0x38), a->unk4) < a->unk10) {
            *(s16 *)(w + 0xBB4) = a->unk0;
            return 1;
        }
        a++;
    }
    return 0;
}

/* Measures how far apart two points are along the floor, leaving height out. In: a, b, the points (x, y, z). Out:
   the distance, in game units.
   Called while a lobby character looks for something near or walks to a place.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
f32 distance_between_points_ignoring_y(f32 *a, f32 *b) {
    VEC3 v;

    v.x = b[0] - a[0];
    v.y = b[1] - a[1];
    v.z = b[2] - a[2];
    /* Leave the height out: set it to 0. Code note: written through the number list, as the original's code needs. */
    ((s32 *)&v)[1] = 0;
    return flvecCalcLength(&v.x);
}

/* Turns a lobby character a little this frame: right (bit 8) takes 0x222 off its heading and left (bit 4) adds it
   (0x10000 is a full circle, so about 3 degrees). In: o, the character.
   Runs every frame while a lobby character turns.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void rotate_avatar_heading(u8 *o) {
    s32 b = F(s32, o, 0xF80);

    if (b & 8) {
        F(s16, o, 0x92) -= 0x222;
    } else if (b & 4) {
        F(s16, o, 0x92) += 0x222;
    }
}

/* Changes a lobby character's animation to mot, eased in over 15 frames (half a second), unless it is already playing
   it. In: o, the character; mot, the animation's number.
   Called when a lobby character's action changes; the player sees the figure start a new move.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void change_avatar_anim_default(u8 *o, s32 mot) {
    if (F(u16, o, 0x1F2) != mot) {
        o[0xB9B] = 0;
        o[0xB9D] = 0;
        Avatar_SetMotion(o, mot, 0.0f, 15.0f);
        set_animation_layer_flags(o);
    }
}

/* Changes a lobby character's animation to mot unless it is already playing it. In: o, the character; mot, the
   animation's number; a, the frame to start from; b, how many frames to ease in over.
   Called when a lobby character turns or walks to a place.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void change_avatar_anim(u8 *o, s32 mot, f32 a, f32 b) {
    if (F(u16, o, 0x1F2) != mot) {
        o[0xB9B] = 0;
        o[0xB9D] = 0;
        Avatar_SetMotion(o, mot, a, b);
        set_animation_layer_flags(o);
    }
}

void apply_root_motion_to_position(DrawObjFull *);
s32 advance_avatar_tracks(u8 *, f32);
void commit_avatar_displacement(DrawObjFull *o);

/* Moves a lobby character's animation on one frame and moves the character with it: plays the footstep sounds due,
   advances the animation, then shifts the character by the distance the animation's walk covered. In: w, the
   character.
   Runs every frame for each lobby character (dispatch_avatar_init_or_action).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void update_avatar_anim_and_motion(u8 *w) {
    /* When the key-moment note is set, a second note is set too; while both are set the animation does not move
       on. */
    if (w[0xB9B] != 0) {
        w[0xB9D] = 1;
    }
    Avatar_RunMotionEvents(w);
    if (w[0xB9D] == 0 || w[0xB9B] == 0) {
        advance_avatar_tracks(w, *(f32 *)(w + 0xBA8));
    }
    /* When the animation's "stay in place" setting (the lowest switch of its layer byte, worth 1) is on, it does not
       move the character, so clear the distance it would cover. */
    if (*(s8 *)(w + 0x1F1) & 1) {
        *(s32 *)(w + 0x4E4) = 0;
        *(s32 *)(w + 0x4E8) = 0;
        *(s32 *)(w + 0x4EC) = 0;
    }
    /* Move the character by the distance the animation covered, and keep the new position. */
    apply_root_motion_to_position((DrawObjFull *)w);
    commit_avatar_displacement((DrawObjFull *)w);
}

/* Plays a lobby character's footstep sounds at the right moments of its walking animations. Each player character
   has its own stride, so the frames differ by animation (motions 0x65 and 0x66 walking, 0x85 and 0x86 the other two
   walks, by their numbers in the lobby's motion list) and by character (0 to 7, kept in the character's record). At
   frame 30 of motions 0xC1, 0xC4 and 0xC7 (three of the lobby's actions; which ones is not known yet) it also sets a
   note that the animation's key moment has passed.
   In: o, the character.
   Runs every frame for each lobby character; the player hears its footsteps.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Avatar_RunMotionEvents(u8 *o) {
    switch (F(u16, o, 0x1F2)) {
    case 0x64:
        break;
    case 0x65:
        switch (o[0xB98]) {
        case 0:
            play_random_sound_at_frame(0x12, o);
            play_random_sound_at_frame(0x36, o);
            break;
        case 1:
            play_random_sound_at_frame(0x16, o);
            play_random_sound_at_frame(0x42, o);
            break;
        case 2:
            play_random_sound_at_frame(0x12, o);
            play_random_sound_at_frame(0x34, o);
            break;
        case 3:
            play_random_sound_at_frame(0xE, o);
            play_random_sound_at_frame(0x32, o);
            break;
        case 4:
            play_random_sound_at_frame(0x12, o);
            play_random_sound_at_frame(0x3A, o);
            break;
        case 5:
            play_random_sound_at_frame(0x12, o);
            play_random_sound_at_frame(0x38, o);
            break;
        case 6:
            play_random_sound_at_frame(0x14, o);
            play_random_sound_at_frame(0x3A, o);
            break;
        case 7:
            play_random_sound_at_frame(0x10, o);
            play_random_sound_at_frame(0x2E, o);
            break;
        }
        break;
    case 0x66:
        switch (o[0xB98]) {
        case 0: case 1: case 2: case 3: case 4:
            play_random_sound_at_frame(0x8, o);
            play_random_sound_at_frame(0x2E, o);
            break;
        case 5: case 6: case 7:
            play_random_sound_at_frame(0x10, o);
            play_random_sound_at_frame(0x30, o);
            break;
        }
        break;
    case 0x85:
        switch (o[0xB98]) {
        case 0: case 1: case 2: case 3: case 4:
            play_random_sound_at_frame(0x8, o);
            break;
        case 5: case 6: case 7:
            play_random_sound_at_frame(0xE, o);
            break;
        }
        break;
    case 0x86:
        switch (o[0xB98]) {
        case 0: case 1: case 2: case 3: case 4:
            play_random_sound_at_frame(0x2, o);
            break;
        case 5: case 6: case 7:
            play_random_sound_at_frame(0x6, o);
            break;
        }
        break;
    case 0x67:
    case 0x68:
        break;
    case 0xC1:
        latch_anim_target_frame_cross(o, 30.0f);
        break;
    case 0xC4:
        latch_anim_target_frame_cross(o, 30.0f);
        break;
    case 0xC7:
        latch_anim_target_frame_cross(o, 30.0f);
        break;
    }
}

/* Sets the key-moment note in a lobby character's record on the frame its animation passes frame a: the animation's
   key moment has come. In: o, the character; a, the frame.
   Called every frame by the footstep check and by Avatar_ShowTextLines.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void latch_anim_target_frame_cross(u8 *o, f32 a) {
    if (animation_event_crosses_frame(o, 0, a, F(f32, o, 0xBA8)) != 0) {
        o[0xB9B] = 1;
    }
}

#define R(o) ((f32 *)(o)->unk4E4)
typedef struct {
    u8 unk0[0x70];
    Vec3f delta;
} MotionRoot;
typedef struct {
    void *anim;
    MotionRoot *root;
} ModelMotion;

/* Moves a lobby character by the distance its animation walked this frame. An animation moves the body's central
   point (the "root") in the body's own directions; this turns that travel to face the way the character faces, sizes
   it by the character's scale and speed, and adds it to the character's position. In: o, the character. The same
   code as GAME.BIN's Char_RotatedDisplacement.
   Runs every frame for each lobby character; the player sees it walk forward.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void apply_root_motion_to_position(DrawObjFull *o) {
    f32 v[4];
    f32 m[16];
    f32 s[16];

    flmatInit(m);
    Mtx_SetAngles(o->unk90, o->unk92, o->unk94, (Mat44 *)m);
    if (!(o->moveFlags & 8)) {
        flmatMakeScale(s, o->scale[0], 1.0f, o->scale[2]);
        flmatMul2(m, s);
    }
    o->moveFlags &= ~8;
    flvecApplyMat33(v, (f32 *)o->unk4E4, m);
    v[0] *= o->moveScale;
    v[1] *= o->moveScale;
    v[2] *= o->moveScale;
    o->pos[0] += v[0];
    o->pos[1] += v[1];
    o->pos[2] += v[2];
}

/* Finishes a lobby character's move for the frame: works out which way it faces (from its turn angle), adds any
   pushes it was given (one in its own directions, one in the room's), clears those pushes, and writes its position
   into the matrix its model is drawn from (the block of numbers that places and turns the model). In: o, the
   character.
   Runs every frame for each lobby character (update_avatar_anim_and_motion).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void commit_avatar_displacement(DrawObjFull *o) {
    f32 d[4];
    f32 v[4];
    f32 m[16];
    f32 *w = (f32 *)o->unk50;

    flmatInit(w);
    flmatInit(m);
    Mtx_SetAngles(0, o->unk92, 0, (Mat44 *)m);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 1.0f;
    flvecApplyMat33((f32 *)&o->unkA8, v, m);
    Mtx_RotAngles(o->unk90, o->unk92, o->unk94, w);
    flvecApplyMat33(d, o->pushLocal, w);
    o->pos[0] += d[0] + o->pushWorld[0];
    o->pos[1] += d[1] + o->pushWorld[1];
    o->pos[2] += d[2] + o->pushWorld[2];
    o->pushLocal[0] = o->pushLocal[1] = o->pushLocal[2] = 0.0f;
    o->pushWorld[0] = o->pushWorld[1] = o->pushWorld[2] = 0.0f;
    w[12] = o->pos[0];
    w[13] = o->pos[1];
    w[14] = o->pos[2];
}

/* Eases a character from its old animation into a new one, one frame at a time (a "blend"), on one layer (an
   animation can run on parts of the body separately; each part is a layer).

   In: o, the character; layer, which layer. Out: how many frames of the blend are left; 0 when none is running. Each
   frame the mix moves a little further from the old pose to the new along a smooth curve. On layer 0 the body's
   travel is mixed the same way. When the count reaches 0 the blend's flags are cleared. The same code as GAME.BIN's
   blend_actor_motion_track (game/player/player_3.c).
   Runs every frame for each animation layer of a lobby character (advance_avatar_anim_track).
   Code note: the steps are in the original's order.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
u8 blend_actor_motion_track(DrawObjFull *o, u16 layer) {
    void **m;
    ActorMotionTrack *l;
    f32 w;
    f32 inv;

    if (!(((ActorMotionTrack *)&o->motionTracks[0].frame)[layer].flags & 8)) {
        return 0;
    }
    m = (void **)o->model;
    l = &((ObjLayers *)o)->l[layer];
    if (((ObjLayers *)o)->l[layer].blendFrames == 0) {
        return 0;
    }
    l->blendPos += l->blendStep;
    w = plFCVFcurveInterpolateHermite(l->blendPos, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    inv = 1.0 - w;
    if (*(void **)m[1] != NULL) {
        flBlendMotionEx(((ModelMotion *)m[0])->anim, *(void **)m[1], layer, w, inv);
    }
    if (!(l->flags & 2) && layer == 0) {
        if (l->flags & 0x10) {
            R(o)[0] = R(o)[3] * l->blendPos + R(o)[6] * (1.0f - l->blendPos);
            R(o)[1] = R(o)[4] * l->blendPos + R(o)[7] * (1.0f - l->blendPos);
            R(o)[2] = R(o)[5] * l->blendPos + R(o)[8] * (1.0f - l->blendPos);
        } else {
            f32 *cur = R(o);
            f32 *saved = cur + 6;

            cur[0] = cur[0] * l->blendPos + saved[0] * (1.0f - l->blendPos);
            cur[1] = cur[1] * l->blendPos + saved[1] * (1.0f - l->blendPos);
            cur[2] = cur[2] * l->blendPos + saved[2] * (1.0f - l->blendPos);
        }
    }
    l->blendFrames--;
    if (l->blendFrames == 0) {
        l->flags &= ~8;
        l->flags &= ~0x10;
        l->flags &= ~2;
    }
    return l->blendFrames;
}

/* Takes the distance the animation moved the body's central point since last frame, keeps it as this frame's travel
   for the character, and sets the animation's stored distance back to 0. In: o, the character; a, its model's
   animation.
   The same code as GAME.BIN's function of the same name.
   Runs every frame for each lobby character (and for game characters in GAME.BIN).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void consume_model_root_translation_delta(DrawObjFull *o, ModelMotion *a) {
    R(o)[0] = a->root->delta.x - R(o)[9];
    R(o)[1] = a->root->delta.y - R(o)[10];
    R(o)[2] = a->root->delta.z - R(o)[11];
    *(Vec3f *)&R(o)[9] = a->root->delta;
    a->root->delta.x = 0.0f;
    a->root->delta.y = 0.0f;
    a->root->delta.z = 0.0f;
}

/* match: built at optimization level 4; without the pragma this function compiles differently. */
#pragma push
#pragma optimization_level 4
/* Keeps a copy of the pose of every bone (each moving part of the model's skeleton) on one layer, so that a blend into
   a new animation has the old pose to start from. In: o, the character; layer, which layer. The same code as
   GAME.BIN's Char_CopyMotionTrackBones (game/not_sorted_yet/motions_shots_and_room_part_tasks.c, built with the same
   compiler settings).
   Runs when a lobby character starts a new animation (Avatar_StartMotionTrack).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void copy_track_node_transforms(DrawObjFull *o, u16 layer) {
    u8 i;
    Slot1468 *m;
    FlBone **src;
    FlBone **dst;

    m = (Slot1468 *)o->model;
    dst = (FlBone **)m->unk4;
    src = (FlBone **)m->blocks;
    if (*dst == NULL) {
        return;
    }
    for (i = 0; i < m->nblocks; i++) {
        if (layer == src[i]->layer) {
            flmatCopy(dst[i]->local[0], src[i]->local[0]);
            dst[i]->cur[0][0] = src[i]->cur[0][0];
            dst[i]->cur[0][1] = src[i]->cur[0][1];
            dst[i]->cur[0][2] = src[i]->cur[0][2];
        }
    }
}

void flCalcTransVelocity(f32 from, f32 to, f32 *out, MotionRoot *root);

/* The motion set as Actor_StartMotionTrack reads it (GAME.BIN's player_3.c has the same view); motion.h's
   MotionSet is the same memory, but its byte 2 is signed and this code reads it unsigned. */
typedef struct {
    u8 first;           /* 0x0: its first layer */
    u8 nlayers;         /* 0x1 */
    u8 kind;            /* 0x2: 0 and 2 by frame/100 and frame%100; 1 through an index */
    u8 pad3;
    u16 ids[1];         /* 0x4 */
} LayerMotionSet;
/* Starts an animation on one layer of a lobby character.

   In: o, the character; ms, its set of animations; motion, the animation's number in the set; layer, which layer;
   start, the frame to start from; blend, how many frames to ease in over (0 for at once; below 0 for another kind of
   ease). Out: 0 when it started, 1 when the set has no such animation (on layer 2 the layer is then cleared). It
   finds the animation in the set, sets the ease up (keeping a copy of the old pose), poses the model at the start
   frame, works out the body's first step of travel on layer 0, and notes the animation's length and where it loops.
   Lengths are made even, because the game can run at half the frame rate. The same code as GAME.BIN's
   Actor_StartMotionTrack (game/player/player_3.c), without its first test (GAME.BIN refuses motion numbers with the
   0x4000 switch on), and the frame counts are left as they are when the game's debug setting (D_0023BB98) is 1.
   Runs when a lobby character's animation changes (Avatar_SetMotion).
   Code note: the index-table read and the kind test are written as in the original.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 Avatar_StartMotionTrack(DrawObjFull *o, LayerMotionSet *ms, s32 motion, u16 layer, f32 start,
        f32 blend) {
    ActorMotionTrack *l = &((ObjLayers *)o)->l[layer];
    ModelMotion *a = *(ModelMotion **)o->model;
    f32 speed;
    f32 scale;
    u32 id;

    if (motion >= 2000) {
        return 1;
    }
    switch (ms->kind) {
    case 0:
    case 2:
        id = ms->ids[(layer - ms->first) + (motion / 100 * 200 + motion % 100 * ms->nlayers)];
        break;
    case 1:
        id = ms->ids[*(u16 *)((u8 *)ms + 0xFA4 + (motion & 0x7FFF) * 2) + layer];
        if (id == 0 && layer == 2) {
            find_and_clear_animation_track_links(a->anim, layer);
            memset(l, 0, sizeof(ActorMotionTrack));
            return 1;
        }
        break;
    }
    if (id == 0) {
        return 1;
    }
    l->motion = motion;
    l->start = start;
    if (gOptions.halfRate) {
        speed = 2.0f;
    } else {
        speed = 1.0f;
    }
    blend /= speed;
    l->blendFrames = blend;
    l->flags &= ~8;
    l->flags &= ~0x10;
    if (blend != 0.0f) {
        if (blend < 0.0f) {
            l->flags |= 0x10;
            blend = flAbs(blend);
            l->blendFrames = blend;
        }
        l->flags |= 8;
        l->blendStep = 1.0f / (1.0f + blend);
        l->blendPos = 0.0f;
        copy_track_node_transforms(o, layer);
        if (layer == 0) {
            *(Vec3f *)&R(o)[6] = *(Vec3f *)&R(o)[0];
        }
    }
    id = (u16)id;
    flSetMotionEx(a->anim, id, layer);
    Anim_PoseLayer(a->anim, start, layer);
    if (layer == 0) {
        if (start < speed) {
            R(o)[9] = 0.0f;
            R(o)[10] = 0.0f;
            R(o)[11] = 0.0f;
            consume_model_root_translation_delta(o, a);
        } else {
            switch (o->type) {
            case ACTOR_TYPE_PLAYER:
            case ACTOR_TYPE_NPC:
                scale = o->motionSpeed;
                break;
            default:
                scale = 1.0f;
            }
            flCalcTransVelocity(start - speed * scale, start, R(o), a->root);
            *(Vec3f *)&R(o)[9] = a->root->delta;
            a->root->delta.x = 0.0f;
            a->root->delta.y = 0.0f;
            a->root->delta.z = 0.0f;
        }
        *(Vec3f *)&R(o)[3] = *(Vec3f *)&R(o)[0];
    }
    blend_actor_motion_track(o, layer);
    l->unk4 = flGetMotionSetTime(id);
    l->unkC = flGetMotionSetLoopInfo(id, &l->unk8);
    if (l->unk8 < 0.0f) {
        l->unk8 = 0.0f;
    }
    if (D_0023BB98 != 1) {
        if ((s32)l->unk4 % 2 != 0) {
            l->unk4 -= 1.0f;
        }
        if (l->unkC % 2 != 0) {
            l->unkC -= 1.0f;
        }
    }
    return 0;
}
#pragma pop

/* Moves one layer's animation on by speed frames and says whether it reached its end.

   In: l, the layer; speed, frames to move (below 0 plays backwards). Out: 0 still playing; 1 reached the end and
   stopped there; 2 reached the end and went round to its loop point; 3 the animation has no length. The layer's
   flags get the "ended" mark (0x40) at the end and the "went round" mark (0x20) when it loops. The same code as
   GAME.BIN's Actor_AdvanceTrackFrame.

   Runs every frame for each animation layer of a lobby character.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s8 advance_anim_track_frame(ActorMotionTrack *l, f32 speed) {
    f32 over;

    l->flags &= ~0x60;
    if (l->flags & 0x10) {
        return 0;
    }
    if (l->unk4 == 0.0f) {
        l->flags |= 0x40;
        if (l->unkC) {
            l->flags |= 0x20;
        }
        return 3;
    }
    if (!(speed < 0.0f)) {
        l->start += speed;
        over = l->start - l->unk4;
        if (!(over <= 0.0f)) {
            if (l->unkC) {
                l->start = l->unk8 + over;
                if (!(l->start <= l->unk4)) {
                    l->start = l->unk4;
                }
                l->flags |= 0x20;
                return 2;
            }
            l->start = l->unk4;
            l->flags |= 0x40;
            return 1;
        }
        if (over == 0.0f) {
            l->flags |= 0x40;
            return 1;
        }
        if (l->start + speed > l->unk4) {
            l->flags |= 0x40;
            return 1;
        }
    } else {
        l->start += speed;
        if (l->start == 0.0f) {
            l->start = l->unk4;
            l->flags |= 0x40;
            if (l->unkC) {
                l->flags |= 0x20;
            }
            return 1;
        }
        if (l->start < 0.0f) {
            over = l->start;
            l->start = l->unk4 + over;
            l->flags |= 0x40;
            if (l->unkC) {
                l->flags |= 0x20;
            }
            return 2;
        }
    }
    return 0;
}

/* Returns x unchanged. The game gains nothing from it: the original's code passes the value through a function call
   here, so the rebuilt code must too.
   Called by advance_avatar_anim_track each frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
static inline f32 Value(f32 x) {
    return x;
}

/* Moves one layer of a lobby character's animation on, poses the model, and on layer 0 collects the distance the
   body travelled, including across the moment a looping animation goes round. In: o, the character; layer; speed,
   frames to move (doubled when the game runs at half the frame rate). Out: what advance_anim_track_frame answered.
   The same code as GAME.BIN's advance_track_and_extract_motion.
   Runs every frame for each animation layer of a lobby character (advance_avatar_tracks).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 advance_avatar_anim_track(DrawObjFull *o, u16 layer, f32 speed) {
    ModelMotion **m;
    ActorMotionTrack *l;
    f32 prev;
    Vec3f tmp;
    s32 r;

    l = &((struct { u8 pad[0x1E4]; ActorMotionTrack l[4]; } *)o)->l[layer];
    m = (ModelMotion **)o->model;

    if (gOptions.halfRate) {
        speed *= 2.0f;
    }
    prev = l->start;
    r = advance_anim_track_frame(l, speed);
    if (r >= 2 && layer == 0) {
        if (l->start != 0.0f) {
            Anim_PoseLayer((*m)->anim, l->start, layer);
            flCalcTransVelocity(prev, l->unk4, &tmp.x, (*m)->root);
            flCalcTransVelocity(l->unk8, l->start, R(o), (*m)->root);
            R(o)[0] += tmp.x;
            R(o)[1] += Value(tmp.y);
            R(o)[2] += Value(tmp.z);
            *(Vec3f *)&R(o)[9] = (*m)->root->delta;
            (*m)->root->delta.x = 0.0f;
            (*m)->root->delta.y = 0.0f;
            (*m)->root->delta.z = 0.0f;
            blend_actor_motion_track(o, layer);
            return r;
        }
        R(o)[9] = 0.0f;
        R(o)[10] = 0.0f;
        R(o)[11] = 0.0f;
    }
    Anim_PoseLayer((*m)->anim, l->start, layer);
    if (layer == 0) {
        consume_model_root_translation_delta(o, *m);
    }
    blend_actor_motion_track(o, layer);
    return r;
}

/* Moves all of a lobby character's animation layers on by speed frames: the extra layers first, the main one (layer
   0, which also moves the body) last. In: w, the character; speed, frames to move. Out: what the main layer answered
   (0 still playing, 1 ended, 2 looped, 3 no length).
   Runs every frame for each lobby character.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 advance_avatar_tracks(u8 *w, f32 speed) {
    s8 i;

    for (i = 1; i < w[0x524]; i++) {
        advance_avatar_anim_track((DrawObjFull *)w, i, speed);
    }
    return (s8)advance_avatar_anim_track((DrawObjFull *)w, 0, speed);
}

/* Marks every animation layer of a lobby character as "just changed", so the drawing code poses them afresh: for
   each layer it sets one byte in the layer's 0x20-byte record and one in a second table of 0x20-byte records that
   starts 0x180 bytes further on. In: o, the character.
   Called when a lobby character's animation changes (change_avatar_anim, change_avatar_anim_default).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void set_animation_layer_flags(u8 *o) {
    u32 i;

    for (i = 0; i < o[0x524]; i++) {
        F(u8, o + i * 32, 0x1F0) = 1;
        F(u8, o + i * 32, 0x370) = 1;
    }
}

typedef struct {
    f32 frame;
    f32 end;
    f32 loopStart;
    s8 loop;
    s8 flags;
    u8 unkE[0x20 - 0xE];
} NetMotLayer;

/* Says whether an animation passes a given frame during this step, so a sound or event tied to that frame happens
   exactly once, also across the moment a looping animation goes round.

   In: o, the character; layer, which animation layer; frame, the frame asked about; speed, how many frames this step
   moves (doubled when the game runs at half the frame rate). Out: 1 when the frame is passed in this step, else 0.
   The same code as GAME.BIN's Motion_PassesFrame.
   Asked every frame by the footstep and key-moment checks (play_random_sound_at_frame,
   latch_anim_target_frame_cross).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 animation_event_crosses_frame(u8 *o, s32 layer, f32 frame, f32 speed) {
    NetMotLayer *l = (NetMotLayer *)(o + (u8)layer * 0x20 + 0x1E4);

    /* A layer that is being eased in the special way (flag 0x10) does not count. */
    if (l->flags & 0x10) {
        return 0;
    }
    if (gOptions.halfRate == 1) {
        speed *= 2.0f;
    }
    /* A looping animation: if this step runs past the end, the frame counts when it lies between here and the end,
       or between the loop point and where the step lands after going round. Otherwise, and for an animation that
       does not loop, the frame counts when it lies between here and here plus the step. */
    if (l->loop != 0) {
        if (l->end < l->frame + speed) {
            if (!(frame < l->frame) && frame <= l->end) {
                return 1;
            }
            if (!(frame < l->loopStart) && frame < l->loopStart + (l->frame + speed - l->end)) {
                return 1;
            }
        } else if (!(frame < l->frame) && frame < l->frame + speed) {
            return 1;
        }
    } else if (!(frame < l->frame) && frame < l->frame + speed) {
        return 1;
    }
    return 0;
}

/* Plays one of a lobby character's footstep sounds, picked at random, on the frame its walking animation (layer 1)
   passes frame n. In: n, the frame; o, the character.
   Called every frame by the footstep check.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void play_random_sound_at_frame(s32 n, u8 *o) {
    if (animation_event_crosses_frame(o, 1, n, F(f32, o, 0xBA8)) != 0) {
        request_bank12_random_actor_sound(o);
    }
}

/* Plays sound a0 at a lobby character's place, except while the lobby's message window is opening or closing
   (gLobbyDialogGrow 1 or 3). In: a0, the sound; a1, the character. Runs during a lobby character's "hold" action
   (Avatar_HoldAction).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void play_actor_sound_unless_dialog(s32 a0, u8 *a1) {
    if (gLobbyDialogGrow[0] != 1 && gLobbyDialogGrow[0] != 3) {
        request_bank12_actor_sound(a0, a1 + 8);
    }
}

/* Works out the direction from point a to point b along the floor, as a heading angle (0x10000 is a full circle).
   In: a, b, the points. Out: the angle. A zero distance in z is swapped for a tiny number so the division inside
   cannot fail. The same code as GAME.BIN's get_yaw_between_points.
   Called while a lobby character walks to a place (Avatar_WalkToPlace), to steer it.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
u16 func_005469A0(const f32 *a, const f32 *b) {
    f32 x = b[0] - a[0];
    f32 z = b[2] - a[2];

    if (z == 0.0f) {
        z = kTinyX;
    }
    return flConvertRtoS(flArcTan2(x, z));
}

/* Asks the "hold" job (the small job create_avatar_hold_task made) to act: it sets the job's "go" mark and hands it a,
   the number the walk passes in (which hold to do). Does nothing when that job does not exist.
   Called while a lobby character walks to a place (Avatar_WalkToPlace).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void request_avatar_hold(s32 a) {
    u8 *p = D_0062EAFC[0];
    if (p != NULL) {
        p[5] = 1;
        *(s32 *)(p + 0x10) = a;
    }
}

/* Makes the small job that runs the lobby characters' "hold" action every frame (Avatar_HoldAction), once: nothing
   happens when it already exists. Runs as the other players' figures come into the joined room (MatchStart_Run,
   step 4).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void create_avatar_hold_task(void) {
    u8 *t;

    if (D_0062EAFC[0] == NULL) {
        t = allocate_first_free_overlay_callback();
        t[0] = 1;
        t[1] = 0;
        *(void (**)(void))(t + 0xC) = Avatar_HoldAction;
        *(s32 *)(t + 0x10) = 0;
        D_0062EAFC[0] = t;
    }
}

/* Runs the item the player chose in the lobby's pop-up menu, once the menu's cursor has noted that a choice was made
   (a mark in the front end's work). In: o, the front end's work. Runs every frame from FrontEnd_RunFrame while the
   pop-up is open.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void run_popup_item_if_chosen(u8 *o) {
    if (((s8 *)o)[0x438]) {
        run_chosen_popup_item((s8 *)o);
    }
}

u8 *select_popup_menu_items(void);
void draw_popup_menu_and_help(u8);
s32 cursor_nav_byte(u8 *, s32, s32);
s32 input_pressed(s32);
void release_overlay_callback_record(void *);

/* Runs the lobby's pop-up menu (the small menu a button opens over any lobby screen): its cursor and the highlight
   that follows it.

   When the game runs it: every frame, as a small job, while the pop-up is open. Two jobs use it: the cursor itself
   (in piece group 0), and the highlight bar (in the other group), which only follows the cursor. In: w, the job,
   which holds where the front end's work is. The cursor moves over the menu's items; confirm chooses the item under
   it; cancel or the menu button (button number 0x8000) closes the menu (choice 7). The choice is left in the work for
   run_popup_item_if_chosen. open_popup_menu_on_button makes both jobs.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void run_popup_menu_cursor(NetWidget *w) {
    NetFrontWork *f = (NetFrontWork *)w->unk10;

    /* The pop-up has been closed: this job ends itself. */
    if (f->unk42C == 0) {
        release_overlay_callback_record(w);
        return;
    }
    switch (w->step) {
    case 0:
        w->step++;
        break;
    case 1:
        /* Step 1: appear. The highlight bar goes to its own steps (10 and 11) at the cursor's line; the cursor goes
           on to step 2. */
        w->step++;
        if (w->channel != 0) {
            w->step = 0xA;
            w->drawn = 1;
            w->x = 0x60;
            w->y = D_005D6300[(s8)f->unk42F];
        } else {
            w->drawn = 1;
        }
        break;
    case 2:
        /* Step 2: draw the menu and its help line, and move the cursor. If it did not move: confirm (0x20) plays the
           confirm sound and goes to step 3; cancel (0x10) or button 0x8000 notes "closed" (choice 7) with the back
           sound. */
        draw_popup_menu_and_help(f->unk42F);
        if (cursor_nav_byte(&f->unk42F, (u8)(select_popup_menu_items()[0] - 1), 2) == 0) {
            if (input_pressed(PAD_OK) != 0) {
                w->step++;
                request_bank12_sound_by_event(1);
            } else if (input_pressed(PAD_BACK) != 0 || input_pressed(0x8000) != 0) {
                f->unk438 = 1;
                w->step = 4;
                f->unk42D = 7;
                request_bank12_sound_by_event(2);
            }
        }
        break;
    case 3:
        /* Step 3: note the chosen item's number for run_popup_item_if_chosen. */
        draw_popup_menu_and_help(f->unk42F);
        f->unk438 = 1;
        {
            u8 *list = select_popup_menu_items();

            f->unk42D = list[(s8)f->unk42F + 1];
        }
        w->step++;
        break;
    case 4:
        /* Step 4: this job ends itself. */
        release_overlay_callback_record(w);
        break;
    case 10:
        /* Step 10 (the highlight bar): stay on the cursor's line until a choice is made, then end through steps 11
           and 4. */
        w->y = D_005D6300[(s8)f->unk42F];
        if ((s8)f->unk438 != 0) {
            w->step = 0xB;
        }
        break;
    case 11:
        w->step = 4;
        break;
    }
}

/* Notes that the pop-up menu and its message boxes are closed (byte 0x42C of the work back to 0). In: o, the front
   end's work.
   Runs when a pop-up menu, staff message or File 2 notice window closes.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void clear_task_busy_flag(u8 *o) {
    o[0x42C] = 0;
}

#ifdef VERSION_F2
/* Games: File 2 only.
   Versions: Japanese. */
u8 D_005D4220[15][16] = {
    { 3, 11, 6, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 4, 12, 11, 6, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 7, 2, 5, 10, 12, 11, 6, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 3, 11, 6, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 7, 8, 9, 5, 10, 11, 6, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 7, 2, 5, 10, 12, 11, 6, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 3, 11, 6, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
};
/* Games: File 2 only.
   Versions: Japanese. */
u8 D_005D4310[16][15] = {
    { 2, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 3, 12, 6, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 6, 2, 5, 10, 12, 6, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 2, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 6, 8, 9, 5, 10, 6, 7, 7, 7, 7, 7, 7, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 6, 2, 5, 10, 12, 6, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 2, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};
/* Gives the pop-up menu's list of items for the lobby screen the player is on. Out: a list whose first byte is how
   many items there are, followed by each item's number.
   Runs when the player opens the pop-up menu, and every frame it is drawn.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. File 2 picks between two tables by whether more than one account exists; File 1 has one table,
   with a special list for step 5 of screen 2. */
u8 *select_popup_menu_items(void) {
    if (gAccountCount > 1) {
        return D_005D4220[gNetFront[0]];
    }
    return D_005D4310[gNetFront[0]];
}
#else
/* Gives the pop-up menu's list of items for the lobby screen the player is on. Out: a list whose first byte is how
   many items there are, followed by each item's number.
   Runs when the player opens the pop-up menu, and every frame it is drawn.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. File 2 picks between two tables by whether more than one account exists; File 1 has one table,
   with a special list for step 5 of screen 2.
   Not in the PAL release. */
u8 *select_popup_menu_items(void) {
    u8 *r;

    if (gNetFront[0] == 2) {
        if (gNetFrontStep[0] == 5) {
            r = D_005D62E8;
        } else {
            r = D_005D6200[gNetFront[0]];
        }
    } else {
        r = D_005D6200[gNetFront[0]];
    }
    return r;
}
#endif

typedef struct { u8 unk_0x0[0x430]; s8 step; s8 timer; } NetMsgBox;

/* A message box opened from the pop-up menu: shows a message, waits 0x10 (16) frames (about half a second), then waits
   for the cancel button or button 0x8000 with a "press the button" prompt, and closes 8 frames (about a quarter of a
   second) later. In: w, the front end's work. The message is the first of two texts the work keeps when it is not
   empty, else the second, else the lobby's ready-made message -0x70 (which messages the two texts hold is not known
   yet).
   Runs every frame while that box is up (run_chosen_popup_item starts it, for item 12).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MessageBox_Run(u8 *w) {
    NetMsgBox *m = (NetMsgBox *)w;

    switch (m->step) {
    case 0:
        /* Step 0: put the message up and start the 0x10 (16) frame wait. */
        m->step++;
        m->timer = 0x10;
        if ((s8)w[F1_US(0xA57C, 0x4F2C)] != 0) {
            create_modal_for_tagged_text(0x14, w + F1_US(0xA57C, 0x4F2C));
        } else if ((s8)w[F1_US(0x4BF4, 0x3E2E)] != 0) {
            create_modal_for_tagged_text(0x14, w + F1_US(0x4BF4, 0x3E2E));
        } else {
            create_predefined_modal_text_callback(-0x70);
        }
        break;
    case 1:
        m->timer--;
        if (m->timer < 0) {
            m->step++;
        }
        break;
    case 2:
        /* Step 2: draw the prompt. On cancel or the menu button (0x10 plus 0x8000): close the box with the back sound
           and wait 8 frames. */
        if (input_pressed(0x8010) != 0) {
            m->step++;
            m->timer = 8;
            request_modal_close_by_id_or_all_marker(0x4C);
            request_bank12_sound_by_event(2);
        }
        ui_draw_set_size(0x14);
        ui_draw_set_color(0x15);
        draw_lobby_text(F1_US(0xDC, 0xE1), 0x160, 2, *D_005DE244[0]);
        break;
    case 3:
        /* Step 3: when the wait is over, the pop-up is closed. */
        m->timer--;
        if (m->timer < 0) {
            clear_task_busy_flag(w);
        }
        break;
    }
}

void create_modal_with_choice_cursor(s32, void *);
s32 input_pressed(s32);
void request_modal_close_by_id_or_all_marker(s32);
void clear_task_busy_flag(u8 *);
s32 cursor_nav_byte(u8 *, s32, s32);

/* A yes/no question opened from the pop-up menu (message 0x21): "leave?". The cursor starts on the second answer,
   No. Confirm takes the answer under the cursor; cancel closes the question. After Yes (answer 0) the front end
   leaves for its screen 1. In: w, the front end's work, which keeps the question's step, its cursor and a short wait
   counted in frames.
   Runs every frame while the question is up (run_chosen_popup_item starts it, for item 6).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void msgbox_task_yesno(NetFrontWork *w) {
    switch (w->unk430) {
    case 0:
        /* Step 0: put the question up with the cursor on the second answer and wait 4 frames. */
        w->unk430++;
        w->unk436 = 4;
        w->unk435 = 1;
        create_modal_with_choice_cursor(0x21, &w->unk435);
        break;
    case 1:
        if (--w->unk436 < 0) {
            w->unk430++;
        }
        break;
    case 2:
        /* Step 2: confirm (0x20) takes the answer, with the confirm sound; cancel (0x10) closes the question with
           the back sound; otherwise left and right move the cursor. */
        if (input_pressed(PAD_OK) != 0) {
            request_bank12_sound_by_event(1);
            w->unk430++;
            w->unk43F = 1;
            w->unk436 = 4;
        } else if (input_pressed(PAD_BACK) != 0) {
            request_bank12_sound_by_event(2);
            request_modal_close_by_id_or_all_marker(0x21);
            clear_task_busy_flag((u8 *)w);
        } else {
            cursor_nav_byte(&w->unk435, 1, 3);
        }
        break;
    case 3:
        /* Step 3: after 4 frames, close the question's box. */
        if (--w->unk436 < 0) {
            w->unk430++;
            w->unk436 = 4;
            request_modal_close_by_id_or_all_marker(0x21);
        }
        break;
    case 4:
        /* Step 4: after 4 more frames, act: on Yes (answer 0) leave for screen 1. Either way the pop-up is closed. */
        if (--w->unk436 < 0) {
            if ((s8)w->unk435 == 0) {
                enter_screen_mode(1);
            }
            clear_task_busy_flag((u8 *)w);
        }
        break;
    }
}

/* Takes every small job (overlay callback: a cursor, a window, a picture that runs and draws itself each frame) off
   the screen at once, and resets the notes that go with them: the dark layer is off and no message box is being
   closed.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. File 2 also turns its moving backdrop on (byte 0x447 of the work), and its pool is bigger
   (0x1500 bytes against 0x1300).
   Not in File 1's PAL release. */
void clear_overlay_callback_pool(void) {
    gNetBlackOverlay[0] = 0;
    D_0062E66E[0] = 0;
#ifdef VERSION_F2
    D_0062E237[0] = 1;
#endif
    gModalCloseId[0] = -1;
    memset(gOverlayCallbacks, 0, BY_GAME(0x1300, 0x1500));
}

/* Finds a free place in the pool of 64 small jobs and marks it used. Out: the job's record for the caller to fill
   in, or 0 when all 64 are in use. Runs whenever a lobby screen puts up a picture, cursor or box (almost every
   screen builds its pieces with it).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
u8 *allocate_first_free_overlay_callback(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        if (gOverlayCallbacks[i].active == 0) {
            gOverlayCallbacks[i].active = 1;
            gOverlayCallbacks[i].unk34 = -0x3A;
            gOverlayCallbacks[i].unk2C = -1;
            return (u8 *)&gOverlayCallbacks[i];
        }
    }
    return 0;
}

/* Ends one small job: wipes its record, so its place in the pool is free again. In: p, the record.
   Called when a small job finishes, for example an arrow or a member list.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void release_overlay_callback_record(void *p) {
    memset(p, 0, BY_GAME(0x4C, 0x54));
}

/* Runs every small job in the pool for this frame: each job in use that has a function gets its function called. The
   screens call this once a frame.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void invoke_overlay_callbacks(void) {
    s32 i;
    MenuTask *t = gOverlayCallbacks;

    for (i = 0; i < 64; i++, t++) {
        if (t->active && t->fn != NULL) {
            t->fn(t);
        }
    }
}

void Lobby_DrawAvatarModel(void *obj, u8 *shown);

typedef struct {
    u8 more;                /* 0x00 0 in the last entry */
    u8 unk_0x1;
    u16 flags;              /* 0x02 0x2000: blend 0x12, else 0x32 */
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u8 unk_0xC[8];
} NetBoxEntry;
typedef struct {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s32 color;
} NetBoxQuad;
extern NetBoxEntry *D_005DA054[];
void Browser_EmitSolidRect(NetBoxQuad *q, s32 z);

/* match: built optimized for speed; without the pragma this function compiles differently. */
#pragma push
#pragma optimize_for_size off
void draw_overlay_rectangles(MenuTask *t);
void submit_visible_lobby_avatars(void);
void draw_black_overlay_chain(void);
s32 SoftKeyboard_alive_check(void);

#ifdef VERSION_F2
extern s8 D_0062E237[], f2_D_0062E23E[];
/* Draws everything the lobby screens have put up this frame: the small jobs' pictures in layers, the dark layer, and
   the on-screen keyboard on top.

   When the game runs it: once a frame, as the lobby's drawing step (File 2's FrontEnd_Setup and FrontEnd_Restart
   register it).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 2 only.
   Versions: Japanese. File 1 draws the jobs of the back layers, then the lobby characters, a full-screen rectangle,
   the front jobs, the dark layer and the keyboard. File 2 has no lobby characters: it draws layer 1, layer 0, the
   dark layer, layer 2, the keyboard and, when asked, the loading picture. File 2 also draws its two moving backdrop
   pictures first, while its "backdrop on" mark (byte 0x447 of the front end's work) is set. */
void draw_overlay_pool_and_avatars(void) {
    s32 i;
    MenuTask *t;
    MenuTask *u;
    MenuTask *v;
    s32 k;
    s32 m;

    /* Start drawing: each picture's distance from the viewer is kept (so nearer ones cover farther ones), and
       pictures are drawn with sharp dots, not smoothed. */
    begin_render_pass_once();
    flSetRenderState(RS_ZWRITE, 1);
    flSetRenderState(RS_TEX_FILTER, 0x10000);
    if (*(u8 *)D_0062E237 != 0) {
        draw_two_overlay_chains();
    }
    for (t = gOverlayCallbacks, i = 0; i < 64; i++, t++) {
        if ((t->active & t->shown) && t->layer == 1) {
            draw_overlay_rectangles(t);
        }
    }
    for (u = gOverlayCallbacks, k = 0; k < 64; k++, u++) {
        if ((u->active & u->shown) && u->layer == 0) {
            draw_overlay_rectangles(u);
        }
    }
    if (gNetBlackOverlay[0] != 0) {
        draw_black_overlay_chain();
    }
    for (v = gOverlayCallbacks, m = 0; m < 64; m++, v++) {
        if ((v->active & v->shown) && v->layer == 2) {
            draw_overlay_rectangles(v);
        }
    }
    /* Smoothing back on for what follows. */
    flSetRenderState(RS_TEX_FILTER, 0);
    flSetRenderState(RS_ZWRITE, 1);
    /* The on-screen keyboard, when it is open and not hidden. */
    if (SoftKeyboard_alive_check() != 0 && gNetFrontVars.hideKeyboard == 0) {
        DispSoftkeyboard(0);
    }
    /* The loading picture, while a screen asks for it (its mark is cleared every frame). */
    if (f2_D_0062E23E[0] != 0) {
        Loading_DrawPicture();
    }
}
#else
/* Draws everything the lobby screens have put up this frame: the small jobs' pictures in layers, the dark layer, and
   the on-screen keyboard on top.

   When the game runs it: once a frame, as the lobby's drawing step (FrontEnd_Reset registers it).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. File 1 draws the jobs of the back layers, then the lobby characters, a full-screen rectangle,
   the front jobs, the dark layer and the keyboard. File 2 has no lobby characters: it draws layer 1, layer 0, the
   dark layer, layer 2, the keyboard and, when asked, the loading picture.
   Not in the PAL release. */
void draw_overlay_pool_and_avatars(void) {
    s32 i;
    MenuTask *t;
    MenuTask *u;
    s32 k;

    /* Start drawing: each picture's distance from the viewer is kept (so nearer ones cover farther ones), and
       pictures are drawn with sharp dots, not smoothed. */
    begin_render_pass_once();
    flSetRenderState(RS_ZWRITE, 1);
    flSetRenderState(RS_TEX_FILTER, 0x10000);
    for (t = gOverlayCallbacks, i = 0; i < 64; i++, t++) {
        if ((t->active & t->shown) && t->layer != 0) {
            draw_overlay_rectangles(t);
        }
    }
    submit_visible_lobby_avatars();
    flSetRenderState(RS_ZWRITE, 1);
    Sprite2D_FillScreenRect(0, 0);
    flSetRenderState(RS_TEX_FILTER, 0x10000);
    for (u = gOverlayCallbacks, k = 0; k < 64; k++, u++) {
        if ((u->active & u->shown) && u->layer == 0) {
            draw_overlay_rectangles(u);
        }
    }
    /* Smoothing back on for what follows. */
    flSetRenderState(RS_TEX_FILTER, 0);
    flSetRenderState(RS_ZWRITE, 1);
    if (gNetBlackOverlay[0] != 0) {
        draw_black_overlay_chain();
    }
    /* The on-screen keyboard, when it is open and not hidden. */
    if (SoftKeyboard_alive_check() != 0 && gNetFrontVars.hideKeyboard == 0) {
        DispSoftkeyboard(0);
    }
}
#endif

typedef struct {
    u8 pad0[0x22];
    u16 list;
    u16 flags;
    s16 ox;
    s16 oy;
    u8 pad2A[2];
    s32 color;
    u8 pad30[4];
    s32 z;
    u8 pad38[4];
    s16 w;
    s16 h;
    s16 xo;
    s16 yo;
    s16 wo;
    s16 ho;
} NetOverlayTask;
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s32 color;
    s16 u0;
    s16 v0;
    s16 u1;
    s16 v1;
} NetSpriteDesc;
void emit_scaled_sprite_with_depth(NetSpriteDesc *d, s32 z);

/* Draws one small job's picture (an overlay task): the frames, panels and buttons that make up a lobby window. The
   picture is a list of parts in the lobby's table of window pictures, picked by the task's list number. Each part is
   either a piece of a texture (a picture stored in video memory) or a box of one colour. The task can move the whole
   picture, colour it, flip it, or swap in its own size and texture area for the parts'.

   When the game runs it: once a frame, for each task of this kind, from draw_overlay_pool_and_avatars. In: task, the
   small job. Out: nothing; the parts are drawn.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_overlay_rectangles(MenuTask *task) {
    NetOverlayTask *t = (NetOverlayTask *)task;
    NetOverlayEntry *e = D_005D9FC0[t->list];
    s16 w, h, x, y;
    s16 tw, th;
    u16 entryFlags;

    /* One part at a time, until the part marked last (more is 0). */
    for (;;) {
        /* How the part mixes with what is behind it: 0x32 is the usual see-through mix; with bit 0x2000, 0x12 adds
           its colour on top, so it glows. */
        if (!(e->flags & 0x2000)) {
            flSetRenderState(RS_BLEND, RS_BLEND_ALPHA);
        } else {
            flSetRenderState(RS_BLEND, 0x12);
        }
        /* Which area of the texture to show: the part's own, or the task's when bit 0x400 differs between the two. */
        entryFlags = e->flags;
        if (!((entryFlags ^ t->flags) & 0x400)) {
            w = e->uw;
            h = e->vh;
            y = e->v;
            x = e->u;
        } else {
            w = t->wo;
            h = t->ho;
            y = t->yo;
            x = t->xo;
        }
        /* The size on screen: the part's own, or the task's when bit 0x200 differs. */
        if (!((entryFlags ^ t->flags) & 0x200)) {
            tw = e->w;
            th = e->h;
        } else {
            tw = t->w;
            th = t->h;
        }
        /* A part without bit 0x800 is a piece of a texture. */
        if (!(entryFlags & 0x800)) {
            NetSpriteDesc d;
            s32 tex;
            u16 f;

            tex = rescache_lookup_current(e->tex + 0x4000);
            flReloadTexture(1, &tex);
            flSetRenderState(RS_TEXTURE, tex);
            /* Its place: the part's place moved by the task's. */
            d.x = t->ox + e->x;
            d.y = t->oy + e->y;
            d.w = tw;
            d.h = th;
            /* Its colour: the task's colour, see-through as the task says (bit 0x80), else fully solid. */
            if (t->flags & 0x80) {
                d.color = t->color;
            } else {
                d.color = (t->color & 0xFFFFFF) | 0xFF000000;
            }
            /* Bit 0x4000 flips the picture left to right and bit 0x8000 upside down, by swapping the texture area's
               two edges. */
            f = (t->flags ^ e->flags) & 0xC000;
            if (f & 0x4000) {
                d.u1 = x;
                d.u0 = d.u1 + w - 1;
            } else {
                d.u0 = x;
                d.u1 = d.u0 + w - 1;
            }
            if (f & 0x8000) {
                d.v1 = y;
                d.v0 = d.v1 + h - 1;
            } else {
                d.v0 = y;
                d.v1 = d.v0 + h - 1;
            }
            /* Bit 0x1000: drawn flat on top with no depth. Otherwise it is drawn at the task's depth (z), so nearer
               things cover it. */
            if (e->flags & 0x1000) {
                flSetRenderState(RS_ZWRITE, 0);
                Sprite2D_DrawTexRectGame(&d);
            } else {
                flSetRenderState(RS_ZWRITE, 1);
                emit_scaled_sprite_with_depth(&d, t->z);
            }
        } else {
            /* A part with bit 0x800 is a box of one colour: the task's colour, or (bit 0x100) the colour stored in
               the part's own texture fields. */
            NetBoxQuad q;

            flSetRenderState(RS_ZWRITE, 1);
            q.x0 = t->ox + e->x;
            q.y0 = t->oy + e->y;
            q.x1 = q.x0 + tw;
            q.y1 = q.y0 + th;
            if (!(e->flags & 0x100)) {
                q.color = t->color;
            } else {
                q.color = e->uw | ((e->v << 8) | ((e->vh << 24) | (e->u << 16)));
            }
            Browser_EmitSolidRect(&q, t->z);
        }
        /* The last part ends the picture. */
        if (e->more == 0) {
            break;
        }
        e++;
    }
}

/* Draws the lobby's black masks (the boxes of the dark layer, from their table) every frame they are up. Each box is
   solid black and sits just in front of the background (drawing depth -0x1E, -30: the lower, the farther back).
   Runs from draw_overlay_pool_and_avatars while the dark layer is switched on.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_black_overlay_chain(void) {
    NetBoxEntry *e = D_005DA054[0];

    for (;;) {
        NetBoxQuad q;

        if (!(e->flags & 0x2000)) {
            flSetRenderState(RS_BLEND, RS_BLEND_ALPHA);
        } else {
            flSetRenderState(RS_BLEND, 0x12);
        }
        q.x0 = e->x;
        q.y0 = e->y;
        q.x1 = q.x0 + e->w;
        q.y1 = q.y0 + e->h;
        q.color = 0xFF000000;
        Browser_EmitSolidRect(&q, -0x1E);
        if (e->more == 0) {
            break;
        }
        e++;
    }
}
#pragma pop

/* Draws the little 3D characters walking around File 1's lobby: each of the eight that is in use and shown, lit by
   the two lobby lights that shine strongest on it (LobbyLights_PickTwo). Nothing is drawn while the "hide the
   characters" mark is set (Lobby_RunFrame clears it every frame). Runs once a frame from
   draw_overlay_pool_and_avatars.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void submit_visible_lobby_avatars(void) {
    s32 i;

    flSetRenderState(RS_BLEND, RS_BLEND_ALPHA);
    flSetRenderState(RS_BLEND_OP, 0);
    flSetRenderState(RS_ALPHA_TEST, 5);
    flSetRenderState(RS_ALPHA_REF, 0);
    flSetRenderState(RS_COLOR2, -1);
    flSetRenderState(RS_TEX_FILTER, 0);
    flSetRenderState(RS_ZWRITE, 1);
    for (i = 0; i < 8; i++) {
        s8 *o = (s8 *)Avatar_Get(i);

        if (o[0] != 0 && o[1] != 0 && D_0062E67A[0] == 0) {
            LobbyLights_PickTwo((u8 *)o + 0x38, gScreenWorkMem[0] + 0x15370);
            Lobby_DrawAvatarModel(o, (u8 *)o + 0xF4);
        }
    }
}

void flSetSkinTransMatrixList(s32 h, u32 a);
void flSetSkinTrans(u32 b);
void flSetMatrixList(u8 *list, s32 h);

/* Draws one lobby character's 3D model. Each part of the body that has shapes and is shown is drawn with its
   materials (the colours and textures of its surfaces) and its skin matrices (the numbers that bend the body to its
   pose, kept in the lobby's work memory). It is the game's own model drawing (Model_DrawParts in ingame.c)
   without the see-through and glowing parts.

   In: obj, the character; shown, one byte per part (0: hidden).

   Runs every frame for each lobby character on screen.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Lobby_DrawAvatarModel(void *obj, u8 *shown) {
    DrawObjFull *o = obj;
    Mat44 m;
    s32 i;
    Slot1468 *model;
    s32 j;
    ModelPart *part;

    model = (Slot1468 *)o->model;
    /* No texture movement: a matrix that changes nothing, and the usual see-through mix. */
    flmatMakeTrans(&m, 0.0f, 0.0f, 0.0f);
    flmatSetXYZ33(&m, 0.0f, 0.0f, 0.0f);
    flSetRenderState(RS_UV_MTX, (u32)&m);
    flSetRenderState(RS_BLEND, RS_BLEND_ALPHA);
    /* Models with skin matrices use the lobby's set; others use their own single one. */
    if (model->unk818 != NULL) {
        flSetSkinTransMatrixList(gScreenWorkMem[0] + 0x12A40, *model->blocks);
    } else {
        flSetSkinTrans(*model->blocks);
    }
    /* Each part of the body, skipping parts with no shapes (group -1 or 0) and hidden parts. */
    for (i = 0; i < model->nparts; i++) {
        part = &((ModelPart *)model->buf)[i];
        if (part->group == -1 || part->group == 0 || shown[i] == 0) {
            continue;
        }
        /* Hand the drawing code the part's materials, one per material slot (RS_MATERIAL 0x3A on). */
        for (j = 0; j < ((ModelPart *)model->buf)[i].nmats; j++) {
            flSetRenderState((u8)(j + 0x3A), (u32)gMaterials[model->ids[((ModelPart *)model->buf)[i].mats[j]]]);
        }
        if (model->unk818 != NULL) {
            flSetMatrixList(model->unk818 + i * 0x42, gScreenWorkMem[0] + 0x12A40);
        }
        /* Draw the part's shapes. */
        flExecuteClay(((ModelPart *)model->buf)[i].group, 0);
    }
}

/* Loads data/rom/netwk/biodic.dic from the disc into the screens' work memory (File 1 at +0x47640, File 2 at
   +0x32100). From its name a guess: the word list the on-screen keyboard uses to turn typed kana into kanji. Out:
   what the loader answers (not 0 when the file was read).
   Runs when the lobby starts and each time a web page has closed (the browser borrowed that memory).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 load_lobby_dictionary_into_workspace(void) {
    char path[128];
    char *dead;
    char *file;
    s32 dst;

    sprintf(path, D_005ED800);
#ifdef VERSION_F2
    dst = gScreenWorkMem[0] + F2_WEST(0x32100, 0x38000);
#else
    dst = gScreenWorkMem[0] + 0x47640;
#endif
    /* Code note: the extra local that nothing reads keeps the steps in the original's order. */
    dead = file = path;
    return gfx_decode_image_dispatch(file, dst, 0x10001, 0);
}

/* Picks the lobby song of scenario entry i: notes its entry of the song table (five songs, one a scenario) in the
   front end's work and loads that song's sound bank. In: o, the front end's work; i, the scenario entry.
   Runs when the top menu, character list or room question loads the lobby's pictures and song.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void select_lobby_song(u8 *o, s32 i) {
    *(s32 *)(o + NFU(0x8C8)) = 0;
    *(u8 **)(o + NFU(0x8C8)) = D_005DB040[i];
    load_lobby_sound_bank(i);
}

void load_scene_grid_header_and_fixed_bitmap(u8 *, char *);

/* Loads the files of File 1's 3D lobby room, each named by the room's number: its textures, then its .grd (the floor
   grid the characters walk on), .lig (the lights) and .fog (the fog).
   Runs when the top menu loads the 3D lobby.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void load_lobby_scene_files(void) {
    char text[128];
    s32 n;

    replace_lobby_room_texture_key(0, 0, gLobbyDialogGrow[0]);
    n = *(s32 *)((u8 *)D_0062EAF8[0] + 0x14);
    sprintf(text, D_005ED820, n);
    load_scene_grid_header_and_fixed_bitmap((u8 *)(gScreenWorkMem[0] + 0x14A40), text);
    sprintf(text, D_005ED828, n);
    AvatarScene_LoadLights((u8 *)(gScreenWorkMem[0] + 0x15370), text);
    sprintf(text, D_005ED830, n);
    AvatarScene_LoadFog(text);
}

/* Clears everything the lobby's 3D characters use before they are loaded: the memory for model parts, shapes,
   motions (animations) and materials, and puts the camera back to its default. File 1 also wipes the eight
   characters' records (0x10E0 bytes each, numbering each one) and the floor grid.
   Runs when the online front end starts (FrontEnd_Reset, File 2's FrontEnd_Setup and FrontEnd_Restart).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. File 2 has no lobby characters, so it skips the last part.
   Not in File 1's PAL release. */
void init_lobby_avatar_workspace(void) {
    s32 i;
    u8 *p;

    initialize_model_part_record_arena(0x12C0);
    reset_packet_groups_in_use();
    reset_memory_handles_in_use();
    zero_motion_stores_reset_id_map();
    NodeBlocks_Reset();
    Materials_Clear();
    Camera_SetDefaults();
#ifndef VERSION_F2
    /* Wipe the eight characters' records and give each its number (at 3 and at 0xB98). */
    p = (u8 *)gScreenWorkMem[0];
    for (i = 0; i < 8; i++, p += 0x10E0) {
        memset(p, 0, 0x10E0);
        p[3] = i;
        p[0xB98] = i;
    }
    /* Wipe the floor grid. */
    memset((void *)((u32)gScreenWorkMem[0] + 0x14A40), 0, 0x930);
#endif
}

/* Frees the motions (animations) of File 1's eight lobby characters and packs the freed memory together. Runs when
   the lobby closes.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void LobbyAvatars_ReleaseMotions(void) {
    s8 i;

    for (i = 0; i < 8; i++) {
        release_char_motion_record(gAvatarMotions[i]);
    }
    flCompact();
}

int gfx_decode_image_dispatch(char *, int, int, int);
void decode_motion_groups_20(s32 *, u8 *, s32 *, s32, s32);

/* Starts loading one lobby character's 3D model: its texture list, then the model file into the character's model
   slot, with the drawing set up for lobby models (lights, fog, shine and sliding textures off or on as the lobby
   needs). A "please wait" sign is put up while it loads.

   In: w, the character's record (it holds the figure's place number, 0 to 7, and which character it is).
   Runs while the lobby loads its characters (Avatar_LoadAll).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void load_avatar_model_resources(u8 *w) {
    Slot1468 *m;

    Loading_Request();
    w[0x54D] = 0;
    /* When the game reads loose files (not the disc's archives), load the character's texture list first. */
    if (gOptions.useArchives == 0) {
        load_texture_list_file(w[0xB98], w[3] * 8 + 0x1000);
    }
    set_current_asset_registry_key(w[3] * 8 + 0x1000);
    /* Set up the drawing as lobby models need it. */
    flSetRenderState(RS_MATERIAL_STATE, 2);
    flSetRenderState(RS_LIGHTING, 0x800);
    flSetRenderState(RS_FOG_ON, 0x8000);
    flSetRenderState(RS_SCISSOR, 0);
    flSetRenderState(RS_FADE_ON, 1);
    flSetRenderState(RS_UV_SCROLL, 1);
    flSetRenderState(RS_CULL, 0);
    flSetRenderState(RS_SPECULAR, 0);
    /* The character's model slot: one of eight in the screens' work at +0x8700. Point its tables at its own storage. */
    m = (Slot1468 *)((u32)gScreenWorkMem[0] + 0x8700);
    m += w[3];
    m->buf = record_pool_reserve(0x20, 0);
    m->blocks = (u32 *)m->blockTable;
    m->unk4 = (u32 *)m->unkA20;
    m->unk818 = m->unkC20;
    /* Load the model, from a loose file or from the archive. */
    if (gOptions.useArchives == 0) {
        load_model_by_file_name(w[0xB98], -1, m, 2);
    } else {
        Avatar_LoadModelFile(w[3], w, m);
    }
}

/* Loads the motion table (the list of animations) for a lobby character, data\rom\motion\player\mp80N_tbl.bin with N
   the character, and, when the file was read, puts it in place of the character's old motions. In: w, the
   character's record.
   Runs when the lobby characters are loaded (Avatar_LoadAll).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void load_mp80_motion_table(u8 *w) {
    char name[128];
    s32 *s;
    s32 r;

    s = (s32 *)gOptionsWorkMemory[0];
    sprintf(name, D_005ED8C0, w[0xB98]);
    r = gfx_decode_image_dispatch(name, (s32)s, 1, 0);
    if (r != 0) {
        release_char_motion_record(gAvatarMotions[w[3]]);
        flCompact();
        gAvatarMotions[w[3]][0] = s[0];
        gAvatarMotions[w[3]][1] = s[1];
        decode_motion_groups_20(s, gAvatarMotions[w[3]], s + 2, r, 2);
    }
}

/* Moves File 1's lobby camera to the room's camera spot: its position, the point it looks at, its three turn angles
   and its distance.
   Runs when a game starts from the lobby (MatchStart_Run).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void LobbyCamera_LoadSpot(void) {
    NetCamSpot *s = D_0062EAF8[0]->unk4;

    gCameraPos[0] = s->unk0;
    gCameraTarget[0] = s->unkC;
    D_00306384[0] = s->unk18;
    D_00306388[0] = s->unk1A;
    D_0030638C[0] = s->unk1C;
    D_00306380[0] = s->unk20;
}

s32 disabled_feature_query_zero(s32);
void disabled_positioned_debug_text_sink(s32 a, s32 line, const char *fmt, ...);

/* Each frame, sends the lobby camera to the drawing code. With debug switch 0x2B on (never in the shipped game), it
   instead lets a developer fly the camera and prints its values ("VIEW POSTION", "TARGET POSTION", "VIEW ROTATE",
   "VIEW R", Capcom's spelling) on text lines 0x30 to 0x33.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void update_camera(void) {
    if (disabled_feature_query_zero(0x2B) != 0) {
        AvatarScene_MoveDebugCamera();
        Camera_MoveAndAim();
        disabled_positioned_debug_text_sink(2, 0x30, D_005ED8F0, gCameraPos[0].x, gCameraPos[0].y, gCameraPos[0].z);
        disabled_positioned_debug_text_sink(2, 0x31, D_005ED910, gCameraTarget[0].x, gCameraTarget[0].y,
                gCameraTarget[0].z);
        disabled_positioned_debug_text_sink(2, 0x32, D_005ED930, D_00306384[0], D_00306388[0], D_0030638C[0]);
        disabled_positioned_debug_text_sink(2, 0x33, D_005ED950, D_00306380[0]);
    } else {
        Camera_SendToRenderer();
    }
}

/* Reads which keys of a USB keyboard are down into the lobby's own copy of the keyboard, once a frame (first thing in
   Lobby_RunFrame).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void populate_lobby_keyboard_snapshot_adapter(void) {
    hk_get_key_state(D_0062DCE8);
}

/* Starts a piece of music (a0, its number in the sound archive) on music channel 0, but only when that channel is
   free (stopped or finished, status 0 or 5), so a song already playing is not cut off.
   Called when a lobby screen opens, so its song starts if none is playing.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void start_music_if_idle(s32 a0) {
    s32 r = query_stream_channel(0, 0);

    if (r == 0 || r == 5) {
        start_ADXT_archive_member(0, a0, 0);
    }
}

/* Stops the music on channel 0.
   Called when a lobby screen closes or a web page opens.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void stop_music(void) {
    stop_stream_channel(0);
}

/* Puts up a small job (an overlay callback: something drawn each frame until it ends) that shows picture 0x26 of the
   lobby's picture set, and switches it on. Does nothing when all 64 places are in use. What the picture shows is
   not known yet. Runs as the player's room comes up (MatchStart_Run, step 4).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void create_overlay_draw_item_26(void) {
    u8 *t = allocate_first_free_overlay_callback();

    if (t != NULL) {
        t[0] = 1;
        t[1] = 1;
        F(s16, t, 0x22) = 0x26;
        F(s32, t, 0x30) = 1;
    }
}

/* Takes the first free place of an eight-place pool of lobby lights and marks it used. Out: the place, or 0 when all
   eight are in use. Runs for each light the lobby's scenery adds (NodePool_AddRecord).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
LobbyLight *NodePool_Take(LobbyLight *pool) {
    LobbyLight *n = NULL;
    s32 i;

    if (gNodePoolCount >= 8) {
        return n;
    }
    for (i = 0; i < 8; i++) {
        if (pool[i].used == 0) {
            n = &pool[i];
            pool[i].used = 1;
            gNodePoolCount++;
            break;
        }
    }
    return n;
}

LobbyLight *NodePool_Take(LobbyLight *);

/* Adds a lobby light: takes a free place in the pool and copies in the light's 0x34-byte description and its two
   settings bytes a and b. Out: the place, or 0 when the pool is full.
   Runs when the lobby's lights are loaded (AvatarScene_LoadLights).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
LobbyLight *NodePool_AddRecord(void *src, u8 a, u8 b, LobbyLight *pool) {
    LobbyLight *n;

    if ((n = NodePool_Take(pool)) != 0) {
        memcpy((u8 *)n + 4, src, 0x34);
        ((u8 *)n)[1] = a;
        ((u8 *)n)[2] = b;
    }
    return n;
}

typedef struct { f32 x, y, z; } NetShopVec;

void show_three_line_notice(u8 *w);
void show_timed_message();
void choose_connection_mode(u8 *obj);

/* Finds which square of the lobby's floor grid a point is in. The grid has squares 50 units wide. In: pos, the point
   (its x and z; height is not used); g, the grid. Out: the square's column and row in cell, and 1 when the point is
   on the grid, 0 when it is off it (or pos is 0). Asked whenever a lobby figure's step is checked against the grid
   (AvatarGrid_SlideStep, AvatarGrid_CheckPosition).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 xz_to_grid_coords(s32 *cell, f32 *pos, NetGridMap *g) {
    f32 x;
    f32 z;

    if (pos == 0) {
        return 0;
    }
    /* The distance from the grid's corner, in squares. */
    x = (pos[0] - g->x) / 50.0f;
    z = (pos[2] - g->z) / 50.0f;
    /* Below zero, one more is taken off, so a point just off the edge lands on square -1 and not on 0. */
    if (x < 0.0f) {
        x -= 1.0f;
    }
    if (z < 0.0f) {
        z -= 1.0f;
    }
    if (cell != 0) {
        cell[0] = x;
        cell[1] = z;
    }
    /* Off the grid on any side. */
    if (x < 0.0f || !(x < g->w) || z < 0.0f || !(z < g->h)) {
        return 0;
    }
    return 1;
}

/* Reads a lobby floor grid file (data/rom/netwk/name) and copies out its corner position, its width and height in
   squares, and its 0x480 bytes of square data (where characters may walk). In: dst, where to put it; name, the file.
   Runs when the 3D lobby's files are loaded.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void load_scene_grid_header_and_fixed_bitmap(u8 *dst, char *name) {
    char path[64];
    u8 *buf = (u8 *)gOptionsWorkMemory[0];

    sprintf(path, D_005F2818, D_005F2820, name);
    if (gfx_decode_image_dispatch(path, (s32)buf, 0x10001, 0) != 0) {
        *(NetShopVec *)dst = *(NetShopVec *)buf;
        *(s16 *)(dst + 0xC) = *(s32 *)(buf + 0xC);
        *(s16 *)(dst + 0xE) = *(s32 *)(buf + 0x10);
        memcpy(dst + 0x10, buf + 0x14, 0x480);
    }
}

/* Runs one frame of the screen the online start-up is on (byte 0xE of the work): 0 log in to the lobby server, 1 a
   three-line notice, 2 the login warning, 3 choosing an account, 4 a timed message, 5 how this visit began, 6 the
   top information (news), 7 finishing the login, 8 the patch (update), 9 saving the player's details and loading the
   dictionary.

   When the game runs it: once a frame while the start-up screens are up. In: o, the front end's work.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void run_startup_step(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        LobbyLogin_RunStep(o);
        break;
    case 1:
        show_three_line_notice(o);
        break;
    case 2:
        LoginWarning_RunStep(o);
        break;
    case 3:
        AccountChoice_RunStep(o);
        break;
    case 4:
        show_timed_message(o);
        break;
    case 5:
        choose_connection_mode(o);
        break;
    case 6:
        TopInfo_StepNotice(o);
        break;
    case 7:
        LoginFinish_RunStep(o);
        break;
    case 9:
        save_personal_data_and_load_dictionary(o);
        break;
    case 8:
        LobbyPatch_RunStep(o);
        break;
    }
}

/* The start-up screens' work as the login steps use it: the screen (0xE) and its step (0xF), a frame timer, the text
   the message screen shows, and the top information and login warning the server sent. */
typedef struct {
    u8 unk_0x0[0xE];
    s8 unk_0xE;
    s8 step;
    u8 unk_0x10[6];
    s16 timer;                      /* 0x16 */
    s16 unk_0x18;                   /* 0x18 */
    u8 unk_0x1A[BY_GAME(0x456, 0x45A) - 0x1A];
    s8 unk_0x456;                   /* 0x456 / 0x45A */
    u8 unk_0x457[BY_GAME(0x534, 0x548) - BY_GAME(0x457, 0x45B)];
    s32 unk_0x534;                  /* 0x534 / 0x548 */
    s32 unk_0x538;                  /* 0x538 / 0x54C */
    u8 unk_0x53C[BY_GAME(0x5C8, 0x5E4) - BY_GAME(0x53C, 0x550)];
    char screenText[BY_GAME(0x4BF0 - 0x5C8, 0x4E38 - 0x5E4)]; /* 0x5C8 / 0x5E4: the message screen's text */
    u8 level;                       /* 0x4BF0 / 0x4E38: the top information's level */
    u8 unk_0x4BF1[3];
    char message[BY_GAME(0xA578 - 0x4BF4, 0x66AC - 0x4E3C)]; /* 0x4BF4 / 0x4E3C: the top information */
    u8 warnLevel;                   /* 0xA578 / 0x66AC: the login warning's level (test_notice_priority) */
    u8 unk_0xA579;
    u16 warnWait;                   /* 0xA57A / 0x66AE: seconds before the warning can be closed */
    char warnText[F2_WEST(0x300, 0xE)];           /* 0xA57C / 0x66B0: the login warning */
#if !(defined(NETFRONT_REGIONAL) && defined(VERSION_F2))
    u8 unk_0xA87C[BY_GAME(0xB57C - 0xA87C, 0x76BC - 0x69B0)];
#endif
    u8 unk_0xB57C[0x31C];           /* 0xB57C / 0x76BC */
} NetSessionTextWork;

/* Logs in to the lobby server (start-up screen 0). The player sees a message while it connects.

   Runs every frame of start-up screen 0 (run_startup_step). How it works, in steps (the work's second step
   counter):
     0 tell the server code which function to call for each kind of message the server sends (a player joins,
       a chat line, a room's name changes...), fill in the first data the login sends, and note the last game's result
     1 clear the screen's small jobs, put up the lobby's ready-made message 0x51 (shown while connecting) and fade
       in
     2 once the fade is done, send the login with the account's key and password
     3 wait for the answer, or leave if it takes too long

   The first data: the game's version text (gVersionStamp) and the USB keyboard and network details
   DeviceGetOptionalStatus gives (maker, model, keyboard ready, speed).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. File 2 calls other functions for some messages, also listens for the server's message 0x2B
   (plaza settings changed), sends 5 where File 1 sends 2, and switches on the value 4 in the keyboard details when
   the game uses the hard disk (gHardDiskState). Only File 1 plays the small movie and the lobby's song 0x3D (its
   number in the music list) here. Not in File 1's PAL release. */
void LobbyLogin_RunStep(NetSessionTextWork *w) {
    s16 vendor = 0;
    s16 product = 0;
    s16 kbReady = 0;
    s16 speed = 0;
    CNET_LOGIN login;
    CNET_FIRSTDATA first;

    switch (w->step) {
    case 0:
        /* Step 0: tell the server code which of our functions handles each kind of message the server sends. */
        cnLBS_Init_LoginLobbyServer();
        memset(w->unk_0xB57C, 0, sizeof(w->unk_0xB57C));
        memset(&w->warnLevel, 0, F2_WEST(0x1004, 6));
        memset(&w->level, 0, 0x1004);
        cnLBS_Set_CallBackNoticeEvent(1, BY_GAME(ServerMessage_BlockOnScreens, RoomScreen_NoteUpdate));
        cnLBS_Set_CallBackNoticeEvent(2, flag_server_notice_1);
        cnLBS_Set_CallBackNoticeEvent(5, BY_GAME(Chat_FetchMessage, Chat_ShowPushedLine));
        cnLBS_Set_CallBackNoticeEvent(3, BY_GAME(func_0054DA20, func_0054CAC0));
        cnLBS_Set_CallBackNoticeEvent(4, capture_session_text_notice);
        cnLBS_Set_CallBackNoticeEvent(6, mark_mode_five_session_notice_state_one);
        cnLBS_Set_CallBackNoticeEvent(7, mark_mode5_notice_state2);
        cnLBS_Set_CallBackNoticeEvent(8, flag_server_notice_2);
        cnLBS_Set_CallBackNoticeEvent(0xF, BY_GAME(store_plaza_joined_users, PlazaRecord_ReadPlayerCount));
        cnLBS_Set_CallBackNoticeEvent(0x15, BY_GAME(store_lobby_joined_users, LobbyRecord_ReadPlayerCount));
        cnLBS_Set_CallBackNoticeEvent(0x14, BY_GAME(store_lobby_joined_users, LobbyRecord_ReadPlayerCount));
        cnLBS_Set_CallBackNoticeEvent(0x18, BY_GAME(store_room_name, RoomRecord_ReadName));
        cnLBS_Set_CallBackNoticeEvent(0x1A, BY_GAME(CallBack_Event_RoomStatus, RoomRecord_ReadStatus));
        cnLBS_Set_CallBackNoticeEvent(0x19, BY_GAME(store_room_joined_users, RoomRecord_ReadPlayerCount));
        cnLBS_Set_CallBackNoticeEvent(0x1D, CallBack_Event_RoomCapacity);
        cnLBS_Set_CallBackNoticeEvent(0x1E, BY_GAME(store_lobby_status, RoomRecord_ReadPasswordInfo));
        cnLBS_Set_CallBackNoticeEvent(0x29, CallBack_Event_RoomProperty);
        cnLBS_Set_CallBackNoticeEvent(9, BY_GAME(empty_registered_session_callback, PlazaScreen_TakeNotice));
        cnLBS_Set_CallBackNoticeEvent(0xA, latch_mode3_event);
        cnLBS_Set_CallBackNoticeEvent(0xB, latch_mode_3_4_13_event);
        cnLBS_Set_CallBackNoticeEvent(0x1F, BY_GAME(Room_TakeJoiner, RoomMembers_TakeJoiner));
        cnLBS_Set_CallBackNoticeEvent(0x20, BY_GAME(Room_RemoveLeaver, RoomMembers_DropLeaver));
        cnLBS_Set_CallBackNoticeEvent(0x21, BY_GAME(MatchEntry_ReadJoin, RoomScreen_ReadJoinCount));
        cnLBS_Set_CallBackNoticeEvent(0x23, BY_GAME(Annex_ReadPlayerCount, copy_lobby_halfword));
        cnLBS_Set_CallBackNoticeEvent(0x24, Annex_AddArrivingMember);
        cnLBS_Set_CallBackNoticeEvent(0x25, RoomMember_Leave);
        cnLBS_Set_CallBackNoticeEvent(0xC, ChatBinary_OnReceive);
#ifdef VERSION_F2
        cnLBS_Set_CallBackNoticeEvent(0x2B, PlazaSettings_TakeChanged);
#endif
        /* Clear the notes and fill in the first data the login sends: the game's version and the keyboard and
           network details. */
        w->step++;
        w->unk_0x534 = 1;
        w->unk_0x538 = 0;
        w->unk_0x456 = 1;
        memset(&first, 0, sizeof(first));
        DeviceGetOptionalStatus(&vendor, &product, &kbReady, &speed);
        first.x00[1] = 1;
        first.x00[2] = BY_GAME(2, 5);
        first.x00[0] = 0;
#ifdef VERSION_F2
        if (gHardDiskState[0] != 0) {
            kbReady |= 4;
        }
#endif
        strncpy(first.version, gVersionStamp, 0xA);
        first.state[4] = 0;
        first.state[5] = 0;
        first.state[0] = vendor;
        first.state[1] = product;
        first.state[2] = kbReady;
        first.state[3] = speed;
        first.state[6] = 0;
        first.state[7] = 0;
        /* Note the result of the last game played online. */
        cnLBS_Set_LoginFirstData(&first);
#ifdef VERSION_F2
        BattleResult_RecordF2(w);
#if defined(NETFRONT_REGIONAL)
        Lb_mix_init_member();
#endif
#else
        record_battle_result(w);
        Movie_PlaySmallLoop();
        start_music_if_idle(0x3D);
#endif
        break;
    case 1:
        /* Step 1: clear the screen, show message 0x51 and fade in. */
        clear_overlay_callback_pool();
        create_predefined_modal_text_callback(0x51);
        fade_screen_in(0, 0xA);
        enable_special_black_overlay_pass();
        w->step++;
        break;
    case 2:
        /* Step 2: once the fade is done, send the login with the account's key and password; CallBack_Event_Login
           gets the answer. */
        if (is_fade_idle() != 0) {
            memset(&login, 0, sizeof(login));
            w->step++;
            start_request_timeout();
            login.x00[0] = 1;
            login.patch_buf = (s32)BY_GAME(gUpdatePatch, D_00672AB0);
            login.x00[1] = 0;
            strncpy(login.key, D_008B5BC1, 0xA);
            strncpy(login.pass, gAccountTexts, 0x10);
            cnLBS_LoginLobbyServer(login, CallBack_Event_Login);
        }
        break;
    case 3:
        /* Step 3: wait for the answer, or leave when it takes too long. */
        wait_request_or_leave();
        break;
    }
}

s32 init_config_chooser(u8 *, s8 *);
s32 ConfigName_ConfirmOrRename(u8 *, s8 *);
s32 ConfigName_NameNew(u8 *, s8 *);

char D_005F2860[] = "\215\305\220V\227\230\227p\213K\226\361\202\314\202\302\202\340\202\350";
char D_005F2880[] = "\202\305\202\340DOD\202\252\202\310\202\242\202\314\202\305\202\310\202\265";
char gPressCircleText[] = "\201\233\203{\203^\203\223\202\360\211\237\202\265\202\304\211\272\202\263\202\242";

/* Steps of a three-line notice: waits for the confirm button (0x20) while drawing the three lines at 0x104, 0x11B and
   0x132, then moves the start-up flow on to its step 2. */
typedef struct { u8 unk_0x0[0xE]; s8 unk_0xE; s8 step; } NoticeWidget;

/* Start-up screen 1: shows three lines of text until the player presses confirm, then goes to screen 2 (the login
   warning). The text is a developer's placeholder, in Japanese: "Meant to be the latest terms of use / but there is
   no DOD, so none / Please press the circle button".
   Runs every frame while that text is up (run_startup_step runs the start-up screens).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void show_three_line_notice(u8 *obj) {
    NoticeWidget *w = (NoticeWidget *)obj;

    switch (w->step) {
    case 0:
        w->step++;
        break;
    case 1:
        /* Step 1: draw the three lines in black and wait for confirm (0x20). */
        if (input_pressed(PAD_OK)) {
            w->step++;
        }
        ui_draw_set_color(0);
        draw_lobby_text(US_F1(0x10E, 0xDC), 0x104, 2, D_005F2860);
        draw_lobby_text(US_F1(0x109, 0xD2), 0x11B, 2, D_005F2880);
        draw_lobby_text(US_F1(0x109, 0xD2), 0x132, 2, gPressCircleText);
        break;
    case 2:
        w->step++;
        break;
    case 3:
        /* Step 3: go to start-up screen 2. */
        w->unk_0xE = 2;
        w->step = 0;
        break;
    }
}

/* Says whether a server notice of the given level (0 to 4) is shown on this visit to the lobby. The visit is
   gLobbyEntryKind: 0 the first arrival, 1 after the start-up has begun, 2 logged in, 3 back from a game. Level 0 is
   always shown; level 1 only on the first arrival; level 2 also when back from a game; level 3 also when logged in;
   level 4 every time. Out: 1 show it, 0 skip it.
   Called when a login warning or top information arrives.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 test_notice_priority(u8 level) {
    switch (level) {
    case 0:
        return 1;
    case 1:
        if (gLobbyEntryKind[0] == 0) {
            return 1;
        }
        break;
    case 2:
        if (gLobbyEntryKind[0] == 0) {
            return 1;
        }
        if (gLobbyEntryKind[0] == 3) {
            return 1;
        }
        break;
    case 3:
        if (gLobbyEntryKind[0] == 0) {
            return 1;
        }
        if (gLobbyEntryKind[0] == 3) {
            return 1;
        }
        if (gLobbyEntryKind[0] == 2) {
            return 1;
        }
        break;
    case 4:
        if (gLobbyEntryKind[0] == 0) {
            return 1;
        }
        if (gLobbyEntryKind[0] == 3) {
            return 1;
        }
        if (gLobbyEntryKind[0] == 2) {
            return 1;
        }
        if (gLobbyEntryKind[0] == 1) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Start-up screen 2: the login warning the server sends (for example, maintenance coming). When the warning's level
   says to show it, it fades in a box with the text, waits the seconds the server asks for, then shows "Please press
   the circle button" until the player does. A warning of level 0 goes to the front end's message screen (screen 5)
   instead. Last, the game tells the server the warning was seen (1) or skipped (0) and waits for its answer.
   Runs every frame of that screen.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void LoginWarning_RunStep(NetSessionTextWork *w) {
    switch (w->step) {
    case 0:
        /* Step 0: a warning this visit does not show is answered "skipped" at once (step 7 waits for the answer).
           Otherwise fade out. */
        if (test_notice_priority(w->warnLevel) == 0) {
            w->step = 7;
            start_request_timeout();
            cnLBS_Answer_LoginWarningMessage(0);
        } else {
            w->step++;
            fade_screen_out(0, 0xA);
        }
        break;
    case 1:
        /* Step 1: clear the screen and fade in. */
        if (is_fade_idle() != 0) {
            w->step++;
            clear_overlay_callback_pool();
            enable_special_black_overlay_pass();
            fade_screen_in(0, 0xA);
        }
        break;
    case 2:
        /* Step 2: once the fade is done, start the one-second timer (30 frames). */
        if (is_fade_idle() != 0) {
            w->step++;
            w->timer = 0x1E;
        }
        break;
    case 3:
        /* Step 3: show the warning in a box, or send a level 0 warning to the message screen. */
        w->step++;
        if (w->warnLevel != 0) {
            w->unk_0x18 = 0x10;
            create_modal_for_tagged_text(0x14, w->warnText);
        } else {
            memcpy(w->screenText, w->warnText, 0x300);
            enter_screen_mode(5);
        }
        break;
    case 4:
        /* Step 4: count down the seconds the server asks for. Then show "Please press the circle button" and wait
           for confirm. */
        if (w->warnWait != 0) {
            w->timer--;
            if ((s8)w->timer <= 0) {
                w->timer = 0x1E;
                w->warnWait--;
                if ((s16)w->warnWait < 0) {
                    w->warnWait = 0;
                }
            }
        } else {
            if (input_pressed(F2_WEST(0x20, 0x10)) != 0) {
                w->step++;
                request_bank12_sound_by_event(1);
            }
            ui_draw_set_color(4);
#ifdef VERSION_F2
            ui_draw_set_size(0x14);
#endif
            draw_lobby_text(F2_WEST(0xD2, 0xA0), 0x160, 2, gPressCircleText);
        }
        break;
    case 5:
        /* Step 5: fade out. */
        w->step++;
        fade_screen_out(0, 0xA);
        break;
    case 6:
        /* Step 6: tell the server the warning was seen. */
        if (is_fade_idle() != 0) {
            w->step++;
            start_request_timeout();
            cnLBS_Answer_LoginWarningMessage(1);
        }
        break;
    case 7:
        /* Step 7: wait for the answer, or leave when it takes too long. */
        wait_request_or_leave();
        break;
    }
}

/* Start-up screen 8: downloads and applies a patch (an update the server sends). It reads the patch's details, fades
   out, hands the screen to the network screens that do the update (ms_net_patch_set), and when they finish (or fail)
   brings the lobby's drawing back. After a good update it tells the server and waits; after a failed one it ends the
   session ("connection ended" screen 6, reason 1).
   Runs every frame of that screen.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void LobbyPatch_RunStep(s8 *w) {
    s32 r;

    switch (w[0xF]) {
    case 0:
        /* Step 0: read the patch's details, get the update screens ready and fade out. */
        w[0xF]++;
        w[BY_GAME(0x456, 0x45A)] = 0;
        cnLBS_Get_PatchInformation(w + BY_GAME(0xB898, F2_WEST(0x79D8, 0x54C0)));
        ms_net_patch_set_init();
        fade_screen_out(0, 0xA);
        break;
    case 1:
        /* Step 1: once the fade is done, stop the lobby's drawing and hand the screen to the update screens with
           their pictures. */
        if (is_fade_idle() != 0) {
            Movie_EndAndLoadFont();
            clr_set_work();
            clear_frame_callbacks();
            unregister_render_callback(draw_overlay_pool_and_avatars);
            clear_frame_callbacks();
            clear_overlay_callback_pool();
            reset_net_screens(0);
#ifdef VERSION_F2
            NetScreens_LoadTextures(net_common_w.tex, net_common_w.tex2);
#else
            load_net_pictures(&net_common_w.tex[1], net_common_w.tex2);
#endif
            w[0xF]++;
        }
        break;
    case 2:
        /* Step 2: run the update screens each frame. 1: the update is done (go to step 3). -1: it failed (go to step
           6). */
        r = ms_net_patch_set();
        Net_trans_set(0);
        if (r == 1) {
            w[0xF]++;
            reset_net_screens(0);
            clear_overlay_callback_pool();
            clr_set_work();
            enable_special_black_overlay_pass();
        } else if (r == -1) {
            w[0xF] = 6;
            reset_net_screens(0);
            clear_overlay_callback_pool();
            clr_set_work();
            enable_special_black_overlay_pass();
        }
        break;
    case 3:
        /* Step 3: bring back the lobby's pictures and drawing. */
        w[0xF]++;
        load_missing_lobby_textures(0, 0, 0);
        clear_frame_callbacks();
        register_unique_render_callback_up(draw_overlay_pool_and_avatars);
        break;
    case 4:
        /* Step 4: tell the server the update is done. */
        w[0xF]++;
        w[BY_GAME(0x456, 0x45A)] = 1;
        start_request_timeout();
        cnLBS_Answer_PatchFinish();
        break;
    case 5:
        /* Step 5: wait for the answer, or leave when it takes too long. */
        wait_request_or_leave();
        break;
    case 6:
        /* Step 6 (after a failed update): bring back the lobby's pictures and drawing. */
        w[0xF]++;
        load_missing_lobby_textures(0, 0, 0);
        clear_frame_callbacks();
        register_unique_render_callback_up(draw_overlay_pool_and_avatars);
        break;
    case 7:
        /* Step 7: the patch failed: end the session ("connection ended" screen 6, reason 1). */
        w[BY_GAME(0x456, 0x45A)] = 1;
        enter_screen_mode(1);
        break;
    }
}

/* Start-up screen 3: choosing an account. It reads the accounts the server lists for this player (id, name and a
   small block of play details each) and lets the player pick one. With no account it goes straight to screen 9. Then
   it logs in to the chosen account, sending this save's play statistics. Step 7 instead logs in to the account
   already chosen (the copy of its login ID the lobby keeps).
   Runs every frame of that screen.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void AccountChoice_RunStep(NetFrontWork *w) {
    NetMiniData mini;
    s32 i;
    s32 slot;
    u8 *rec;
    ConfigList *list;

    switch (w->step2) {
    case 0:
        /* Step 0: copy the server's list of this player's accounts into gLoginUsers. With none, go to screen 9. */
        list = &gLoginUsers;
        memset(gLoginUsers.ids, 0, sizeof(gLoginUsers.ids));
        memset(gLoginUsers.names, 0, sizeof(gLoginUsers.names));
        memset(D_0062E124, 0, 0x14);
        gLoginUsers.used = cnetGet_Login_NoOfUserAccount();
        for (i = 0; i < list->used; i++) {
            cnetGet_Login_UserID(i, list->ids[i]);
            cnetGet_Login_UserHandle(i, list->names[i]);
            cnetGet_Login_UserMiniData(i, (char *)list->mini[i]);
        }
        w->step2++;
        if (list->used == 0) {
            w->step = 9;
            w->step2 = 0;
            w->step3 = 0;
        }
        break;
    case 1:
        /* Step 1: clear the screen and fade in. */
        w->step2++;
        memset(w->unk8D0, 0, sizeof(w->unk8D0));
        clear_overlay_callback_pool();
        enable_special_black_overlay_pass();
        fade_screen_in(0, 0xA);
        break;
    case 2:
        /* Step 2: wait for the fade. */
        if (is_fade_idle() != 0) {
            w->step2++;
        }
        break;
    case 3:
        /* Step 3: the account list; 1 from the chooser is a choice made. */
        switch (dispatch_config_selection_modes((u8 *)w)) {
        case 0:
            break;
        case 1:
            w->step2++;
            break;
        case 2:
            break;
        }
        break;
    case 4:
        /* Step 4: fade out. */
        fade_screen_out(0, 0xA);
        w->step2++;
        clear_overlay_callback_pool();
        enable_special_black_overlay_pass();
        break;
    case 5:
        /* Step 5: once the fade is done, log in to the chosen account with fresh play statistics. An account with no
           id yet goes without one. */
        if (is_fade_idle() != 0) {
            list = &gLoginUsers;
            w->step2++;
            slot = ((s8 *)w->unk8D0)[BY_GAME(6, 7)];
            rec = list->mini[slot];
            memset(rec, 0, sizeof(NetMiniData));
            build_play_statistics(rec);
            if (gLoginUsers.ids[slot][0] == 0) {
                cnLBS_Send_LoginUserAccount(NULL, list->names[slot], list->mini[slot]);
            } else {
                cnLBS_Send_LoginUserAccount(list->ids[slot], list->names[slot], list->mini[slot]);
            }
            start_request_timeout();
        }
        break;
    case 6:
        /* Steps 6 and 8: wait for the answer, or leave when it takes too long. */
    case 8:
        wait_request_or_leave();
        break;
    case 7:
        /* Step 7: log in to the account already chosen, with this save's play details. */
        w->step2++;
        start_request_timeout();
        memset(&mini, 0, sizeof(mini));
        build_play_statistics(&mini);
        mini.id = gMatchEntryId[0];
        mini.kind = gMatchEntryKind[0];
        mini.sub = gMatchEntrySub[0];
        mini.scenario = D_00306645[0];
        w->unkC = mini.id;
        w->unk9 = mini.kind;
        w->unk8 = mini.sub;
        cnLBS_Send_LoginUserAccount(D_008B9120, D_008B9128, &mini);
        break;
    }
}

void create_modal_for_tagged_text(u8, void *);

/* Start-up screen 4: shows a message (the text the server sent) for up to 300 frames, about 10 seconds. The player
   can close it with confirm once the first 60 frames (2 seconds) have passed. Then it fades out and goes to screen 3
   (choosing an account).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void show_timed_message(s8 *w) {
    switch (w[0xF]) {
    case 0:
        /* Step 0: put up the message with a 300-frame timer and fade in. */
        w[0xF]++;
        *(s16 *)(w + 0x16) = 0x12C;
        create_modal_for_tagged_text(0, w + BY_GAME(JP_US(0x5C8, 0x5D0), NF2(0x5E4)));
        enable_special_black_overlay_pass();
        fade_screen_in(0, 0xA);
        break;
    case 1:
        /* Step 1: count down. Confirm closes it once 60 frames (2 seconds) have passed; the end of the timer closes
           it too. */
        (*(s16 *)(w + 0x16))--;
        if (*(s16 *)(w + 0x16) > 0) {
            if (*(s16 *)(w + 0x16) < 0xF0 && input_pressed(PAD_OK) != 0) {
                w[0xF]++;
                request_bank12_sound_by_event(1);
                fade_screen_out(0, 0xA);
            }
        } else {
            w[0xF]++;
            fade_screen_out(0, 0xA);
        }
        break;
    case 2:
        /* Step 2: once the fade is done, go to start-up screen 3. */
        if (is_fade_idle() != 0) {
            clear_overlay_callback_pool();
            w[0xE] = 3;
            w[0xF] = 1;
        }
        break;
    }
}

void enable_special_black_overlay_pass(void);
s32 AccountList_GetKinds(void);

#ifdef VERSION_F2
/* Start-up screen 5: notes how this visit to the lobby began. The first time (gLobbyEntryKind 0) it marks the visit
   started (1) and, unless the player has only one account, calls enter_screen_mode(0), which moves the front end to
   its screen 6 (the "connection ended" screens) with reason 0. Later visits go on to start-up screen 6, the top
   information. Runs every frame of start-up screen 5 (run_startup_step).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. File 1 also notes from the account list (AccountList_GetKinds) which way into the lobby goes
   with the account (D_008B90A3), and does not test the number of accounts. */
void choose_connection_mode(u8 *obj) {
    switch (((s8 *)obj)[0xF]) {
    case 0:
        break;
    case 1:
        clear_overlay_callback_pool();
        enable_special_black_overlay_pass();
        cnLbc_Init_NgServerId();
        if (gLobbyEntryKind[0] == 0) {
            gLobbyEntryKind[0] = 1;
            if (gAccountCount != 1) {
                enter_screen_mode(0);
            }
        } else {
            obj[0xE] = 6;
            obj[0xF] = 0;
        }
        break;
    }
}
#else
/* Start-up screen 5: notes how this visit to the lobby began. When the player's accounts are all of one kind
   (AccountList_GetKinds answers 1 or 2, not 3), it notes the way into the lobby that goes with that kind (D_008B90A3:
   0 for kind 1, 1 for kind 2) and marks the visit started (gLobbyEntryKind 1), so it goes on to start-up screen 6,
   the top information. Only on a first visit with both kinds of account (3) does it mark the visit started and call
   enter_screen_mode(0), which moves the front end to its screen 6 (the "connection ended" screens) with reason 0.
   Later visits go on to start-up screen 6. Runs every frame of start-up screen 5 (run_startup_step).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. File 2 has no account kinds here, and skips enter_screen_mode(0) when the player has only one
   account.
   Not in the PAL release. */
void choose_connection_mode(u8 *obj) {
    switch (((s8 *)obj)[0xF]) {
    case 0:
        break;
    case 1:
        clear_overlay_callback_pool();
        enable_special_black_overlay_pass();
        cnLbc_Init_NgServerId();
        if (AccountList_GetKinds() != 3) {
            if (AccountList_GetKinds() == 1) {
                D_008B90A3[0] = 0;
            }
            if (AccountList_GetKinds() == 2) {
                D_008B90A3[0] = 1;
            }
        }
        if (gLobbyEntryKind[0] == 0 && AccountList_GetKinds() != 3) {
            gLobbyEntryKind[0] = 1;
        }
        if (gLobbyEntryKind[0] == 0) {
            gLobbyEntryKind[0] = 1;
            enter_screen_mode(0);
        } else {
            obj[0xE] = 6;
            obj[0xF] = 0;
        }
        break;
    }
}
#endif

/* Start-up screen 6: the top information, the news the server shows at login. It asks the server for it, and when
   its level says to show it (check_top_information_level), fades in a box with the text, waits about 2.5 seconds,
   then shows "Please press the circle button" until the player does. Then it goes to screen 7.
   Runs every frame of that screen.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void TopInfo_StepNotice(NetSessionTextWork *w) {
    switch (w->step) {
    case 0:
        /* Step 0: ask the server for the top information. */
        w->step++;
        start_request_timeout();
        cnLBS_Read_TopInformation(FrontEnd_OnAnswerSubStepOr7);
        break;
    case 1:
        /* Step 1: wait for the answer (it moves us to step 2), or leave when it takes too long. */
        wait_request_or_leave();
        break;
    case 2:
        /* Step 2: take the text. */
        w->step++;
        cnLBS_Get_TopInformation(&w->level);
        break;
    case 3:
        /* Step 3: show it only when its level says so; otherwise skip to step 7. */
        if (check_top_information_level(w->level)) {
            w->step++;
            clear_overlay_callback_pool();
            enable_special_black_overlay_pass();
            fade_screen_in(0, 0xA);
        } else {
            w->step = 7;
        }
        break;
    case 4:
        /* Step 4: once the fade is done, show the text in a box and start a 76-frame wait. */
        if (is_fade_idle()) {
            w->step++;
            w->timer = 0x4C;
            create_modal_for_tagged_text(0x14, w->message);
        }
        break;
    case 5:
        /* Step 5: after the wait, show "Please press the circle button" and wait for confirm. */
        if (w->timer != 0) {
            w->timer--;
            if ((s8)w->timer < 0) {
                w->timer = 0;
            }
        } else {
            if (input_pressed(PAD_OK)) {
                w->step++;
                request_bank12_sound_by_event(1);
                fade_screen_out(0, 0xA);
            }
            ui_draw_set_color(4);
#ifdef VERSION_F2
            ui_draw_set_size(0x14);
#endif
            draw_lobby_text(F1_US(F2_US(0xD2, 0xA0), 0xA0), 0x160, 2, gPressCircleText);
        }
        break;
    case 6:
        /* Step 6: once the fade is done, clear the screen. */
        if (!is_fade_idle()) {
            break;
        }
        clear_overlay_callback_pool();
        enable_special_black_overlay_pass();
        /* fall through: step 7 leaves the same way */
    case 7:
        /* Step 7: go to start-up screen 7. */
        w->unk_0xE = 7;
        w->step = 0;
        break;
    }
}

/* Start-up screen 7, the last of the login. It sends this save's play details, downloads the list of files the
   server offers, and asks for the personal records (scores) of the scenarios that have them. When the player is back
   from a game (gLobbyEntryKind 3), it also starts the 3D lobby, checks the friend list and starts the lobby music.
   Then it tells the server the login is done and hands over to the lobby screens.

   The steps (step2): 0 send the play details, 1 and 2 download the file list, 3 and 4 ask for the records, 5 choose
   6 (back from a game) or 7, 6 and 7 finish.
   Runs every frame of start-up screen 7 (run_startup_step).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. File 2 has no 3D lobby or small movie, asks for records 1 to 11 (File 1: 0 to 4), and always
   opens the screens through init_handoff_frontend_14.
   Not in File 1's PAL release. */
void LoginFinish_RunStep(NetFrontWork *w) {
    NetMiniData mini;
    u32 i;
    s32 n;

    switch (w->step2) {
    case 0:
        /* Step 0: send the play details, in four parts: fade out, wait 10 frames, send, wait for the answer. */
        switch (w->step3) {
        case 0:
#ifdef VERSION_F2
            if (read_boot_state_byte() == 0) {
                fade_screen_out(0, 0xA);
            }
#else
            fade_screen_out(0, 0xA);
#endif
            w->step3++;
            w->countdown = 0xA;
            break;
        case 1:
            /* Part 1: wait the 10 frames (a third of a second). */
            if (--w->countdown < 0) {
                w->step3++;
            }
            break;
        case 2:
            /* Part 2: send our play details (our short record). */
            start_request_timeout();
            w->awaitedRequest = BY_GAME(0xC, 0xD);
            memset(&mini, 0, sizeof(mini));
            build_play_statistics(&mini);
            mini.id = gMatchEntryId[0];
            mini.kind = gMatchEntryKind[0];
            mini.sub = gMatchEntrySub[0];
            mini.scenario = D_00306645[0];
            memcpy(BY_GAME(D_0062FC28, D_0062FA30), &mini, sizeof(mini));
#ifdef VERSION_F2
            PersonalData_RequestSendF2((u8 *)&mini, sizeof(mini), FrontEnd_OnAnswerSubStepOn);
#else
            cnLBS_Send_UserMiniData(&mini, sizeof(mini), FrontEnd_OnAnswerSubStepOn);
#endif
            w->step3++;
            break;
        case 3:
            /* Part 3: wait for the answer (FrontEnd_OnAnswerSubStepOn moves on to step 1). */
            wait_request_or_leave();
            break;
        }
        break;
    case 1:
        /* Step 1: ask for the list of files the server offers (File 1's Download_TakeList, File 2's
           Download_TakeFiles takes the answer). */
        w->step2++;
        start_request_timeout();
        async_request_begin(gOptionsWorkMemory[6] + BY_GAME(0x17640, 0x2100),
                            BY_GAME(Download_TakeList, Download_TakeFiles));
        break;
    case 2:
        /* Step 2: wait for it. */
        wait_request_or_leave();
        break;
    case 3:
        /* Step 3: ask for the personal records of every scenario that has a name in the downloaded records. */
        w->step2++;
        start_request_timeout();
        memset(w->recordNumbers, 0, sizeof(w->recordNumbers));
        for (i = BY_GAME(0, 1), n = 0; i <= BY_GAME(4, 0xB); i++) {
            if (resolve_profile_record_name(i) != 0) {
                w->recordNumbers[n] = i;
                n++;
            }
        }
        cnLBS_Read_PersonalRecord(n, w->recordNumbers, PersonalRecord_OnAnswer);
        break;
    case 4:
        /* Step 4: wait for them. */
        wait_request_or_leave();
        break;
    case 5:
        /* Step 5: back from a game (3): step 6; otherwise step 7. */
        if (gLobbyEntryKind[0] == 3) {
            w->step2 = 6;
            w->step3 = 0;
            w->step4 = 0;
        } else {
            w->step2 = 7;
        }
        w->step3 = 0;
        break;
    case 6:
        /* Step 6, back from a game: start the 3D lobby, check the friend list, start the music, then finish the
           login. */
        switch (w->step3) {
        case 0:
#ifdef VERSION_F2
            w->step3++;
            w->step4 = 0;
#else
            if (AvatarScene_StepStart(w) != 0) {
                w->step3++;
                w->step4 = 0;
            }
#endif
            break;
        case 1:
#ifndef VERSION_F2
            Movie_PlaySmallLoop();
#endif
            memset(w->unk8D0, 0, sizeof(w->unk8D0));
            w->step3++;
            break;
        case 2:
            if (dispatch_contact_reconcile() != 0) {
                w->step3++;
                start_music_if_idle(BY_GAME(0x3D, 3));
            }
            break;
        case 3:
            cnLBS_Send_LoginFinish();
            gLobbyEntryKind[0] = 2;
#ifdef VERSION_F2
            init_handoff_frontend_14();
#else
            if (D_008B90A3[0] == 1) {
                init_handoff_frontend_14();
            } else {
                reset_screen_object_and_close_keyboard((u8 *)w);
            }
#endif
            break;
        }
        break;
    case 7:
        /* Step 7: finish the login and open the lobby. */
#ifndef VERSION_F2
        if (AvatarScene_StepStart(w) != 0)
#endif
        {
            w->step3 = 0;
            w->step4 = 0;
            cnLBS_Send_LoginFinish();
            gLobbyEntryKind[0] = 2;
            reset_screen_object_and_close_keyboard((u8 *)w);
        }
        break;
    }
}

/* Runs one frame of the user name chooser on the account screen (start-up screen 3). One login can hold up to three
   user names (handles, the names other players see); the player picks one or makes a new one. The chooser has four
   steps: 0 set up, 1 pick from the list, 2 confirm a name that already has an id, 3 make a new name. Out: what the
   step answers (1 once a name is chosen), or -1 for an unknown step.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 dispatch_config_selection_modes(u8 *w) {
    s8 *step = (s8 *)(w + BY_GAME(NFU(0x8D0), NF2(0x8F8)));

    switch (*step) {
    case 0:
        return init_config_chooser(w, step);
    case 1:
        return choose_config_and_route(w, step);
    case 2:
        return ConfigName_ConfirmOrRename(w, step);
    case 3:
        return ConfigName_NameNew(w, step);
    }
    return -1;
}

void create_overlay_layout_lists(s8);
void spawn_room_header_widget(s32);
void Caption_Spawn(s32, s32, void *);

/* Step 0 of the user name chooser. With no names saved (or step[4] set, a new name asked for) it goes straight to
   making a new name (step 3). Otherwise it puts up the list window, its heading, its three rows and its caption, and
   goes to step 1. Out: always 0 (not finished).
   Runs on the first frame of the chooser (dispatch_config_selection_modes runs its steps).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 init_config_chooser(u8 *w, s8 *step) {
    if (step[4] != 0) {
        step[0] = 3;
        step[1] = 0;
        step[BY_GAME(6, 7)] = 0;
    } else if (gLoginUsers.used == 0) {
        step[0] = 3;
        step[1] = 0;
        step[BY_GAME(6, 7)] = 0;
    } else {
        clear_overlay_callback_pool();
        create_overlay_layout_lists(9);
        spawn_room_header_widget(0x20);
        spawn_menu_widgets_from_table(0xB, 0, (u8 *)step + BY_GAME(6, 7), 3);
        enable_special_black_overlay_pass();
        w[BY_GAME(0x450, 0x454)] = 1;
        Caption_Spawn(2, 1, 0);
        step[0] = 1;
        step[1] = 0;
        step[BY_GAME(6, 7)] = 0;
    }
    return 0;
}

typedef struct { u8 unk0[3]; s8 step; u8 unk4[0x14]; s32 timer; } NetNotice;
void request_modal_close_by_id_or_all_marker(s32);

/* Step 1 of the user name chooser: up and down move the cursor over the three names; confirm picks one, with the
   confirm sound, and copies its name into the chooser's name store (the name the next steps confirm or rename). Two
   frames later it goes on: a name with an id to step 2 (confirm), a name with no id to step 3 (make it; sub step 4 when
   it already has a name), an empty row to step 3.
   Out: always 0.
   Runs every frame while the list is up.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 choose_config_and_route(void *w, s8 *s) {
    switch (s[1]) {
    case 0:
        /* Step 0: move the cursor; confirm picks. */
        if (cursor_nav_byte((u8 *)s + BY_GAME(6, 7), 2, 2) == 0 && input_pressed(PAD_OK) != 0) {
            s[1]++;
            *(s32 *)(s + 0x18) = 2;
            request_bank12_sound_by_event(1);
            strcpy(D_0062E124, gLoginUsers.names[s[BY_GAME(6, 7)]]);
        }
        break;
    case 1:
        /* Step 1: wait two frames. */
        if (--*(s32 *)(s + 0x18) < 0) {
            s[1]++;
        }
        break;
    case 2: {
        /* Step 2: go on by what the picked row holds. */
        ConfigList *list = &gLoginUsers;

        if (gLoginUsers.ids[s[BY_GAME(6, 7)]][0] == 0) {
            if (list->names[s[BY_GAME(6, 7)]][0] == 0) {
                s[0] = 3;
                s[1] = 0;
                s[2] = 0;
            } else {
                s[0] = 3;
                s[1] = 4;
                s[2] = 0;
            }
        } else {
            s[0] = 2;
            s[1] = 0;
            s[2] = 0;
        }
        break;
    }
    }
    return 0;
}

/* Shows an error notice: puts up screen layout 6 (the notice window, from the lobby's list of layouts) with its
   heading, waits 60 frames (2 seconds), closes the box (number 0x4C), waits 60 more. Out: 1 once done, else 0.
   Runs every frame while a user name screen shows an error (ConfigName_ConfirmOrRename, ConfigName_NameNew).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 show_notice_then_finish(NetNotice *n) {
    switch (n->step) {
    case 0:
        n->timer = 0x3C;
        n->step++;
        create_overlay_layout_lists(6);
        spawn_room_header_widget(0x20);
        break;
    case 1:
        if (--n->timer < 0) {
            n->step++;
            n->timer = 0x3C;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 2:
        if (--n->timer < 0) {
            return 1;
        }
        break;
    }
    return 0;
}

/* the confirm box's own state: its step and wait */
typedef struct { u8 unk0[3]; s8 step; u8 unk4[0x14]; s32 wait; } NetConfirm;
s32 input_pressed(s32);
void request_modal_close_by_id_or_all_marker(s32);
s32 cursor_nav_byte(u8 *, s32, s32);

/* Runs a box of count answers (for example Yes and No) the player picks from. After a short wait, left and right
   move the cursor (the work's choice cursor); confirm picks the answer under it (the work's "answered" mark set) and
   closes the box. What cancel
   does depends on kind: 0 closes the box with no answer (the cursor becomes -1), 1 moves the cursor to the last
   answer (usually No), 2 nothing.

   Out: 1 once the box has closed, else 0. Runs every frame while the user name screen's question is up
   (ConfigName_NameNew).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 run_confirm_choice_box(NetFrontWork *w, NetConfirm *c, u8 count, u8 kind) {
    switch (c->step) {
    case 0:
        /* Step 0: wait 16 frames, so a button held from before does not pick at once. */
        c->step++;
        c->wait = 0x10;
        break;
    case 1:
        if (--c->wait < 0) {
            c->step++;
        }
        break;
    case 2:
        /* Step 2: confirm picks; cancel acts by kind; otherwise left and right move the cursor. */
        if (input_pressed(PAD_OK) != 0) {
            c->step++;
            request_bank12_sound_by_event(1);
            w->unk43F = 1;
            c->wait = 8;
        } else if (input_pressed(PAD_BACK) != 0) {
            if (kind == 2) {
            } else if (kind == 0) {
                c->step = 5;
                request_bank12_sound_by_event(2);
                w->unk443 = 1;
                c->wait = 6;
                request_modal_close_by_id_or_all_marker(0x4C);
            } else if (kind == 1) {
                if (w->unk43C != count - 1) {
                    request_bank12_sound_by_event(2);
                    w->unk43C = count - 1;
                }
            }
        } else {
            cursor_nav_byte((u8 *)&w->unk43C, (u8)(count - 1), 3);
        }
        break;
    case 3:
        /* Step 3: 8 frames after a pick, close the box. */
        if (--c->wait < 0) {
            c->step++;
            w->unk443 = 1;
            c->wait = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 4:
        /* Step 4: 6 frames later, done. */
        if (--c->wait < 0) {
            return 1;
        }
        break;
    case 5:
        /* Step 5 (closed by cancel): 6 frames later, done with no answer. */
        if (--c->wait < 0) {
            w->unk43C = -1;
            return 1;
        }
        break;
    }
    return 0;
}

/* Puts up the windows and pictures of one screen layout (id): every part in the layout's two lists of parts, each at
   its place from the table of places. It also clears the answer of any open box (gModalCloseId to -1).
   Stops early when no free place is left for a part.
   Called when a screen of user names opens (ConfigName_ConfirmOrRename, ConfigName_NameNew).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. File 1 also sets each part's drawing depth to -0x1A (-26).
   Not in File 1's PAL release. */
void create_overlay_layout_lists(s8 id) {
    WidgetDef *d;
    NetWidget *o;

    gModalCloseId[0] = -1;
    for (d = D_005DE3F0[id]; d->kind >= 0; d++) {
        o = (NetWidget *)alloc_menu_widget_obj(d);
        if (o == 0) {
            return;
        }
        o->x = D_005DE4F0[d->pos].x;
        o->y = D_005DE4F0[d->pos].y;
        o->channel = id;
        o->unk30 = 0;
#ifndef VERSION_F2
        o->unk34 = -0x1A;
#endif
    }
    for (d = D_005DE4C0[id]; d->kind >= 0; d++) {
        o = (NetWidget *)alloc_menu_widget_obj(d);
        if (o == 0) {
            return;
        }
        o->x = D_005DE4F0[d->pos].x;
        o->y = D_005DE4F0[d->pos].y;
        o->channel = id;
        o->unk30 = 0;
#ifndef VERSION_F2
        o->unk34 = -0x1A;
#endif
    }
}

/* The server's answer to the play details sent at login (request 0xC in File 1, 0xD in File 2). When it is the
   awaited one and is a success (0) or a failure (-1), the login goes on to its next step. Ignored once the
   connection has ended (screen 6).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void FrontEnd_OnAnswerSubStepOn(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0xC, 0xD)) {
        if (res.val == 0 || res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        }
    }
}

/* Handles server message 1 in File 1: marks server messages as held back (gServerMessageBlocked) while the player is
   on a screen where one would get in the way (screen 11, entering the lobby's levels; screen 13, the automatic room
   choice; or screen 4, the room, when byte 3 of the server's record is set).
   Runs when the server sends that message, any time after the login (LobbyLogin_RunStep registers it).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void ServerMessage_BlockOnScreens(void) {
    if (((s8 *)gLobbyRecord)[3] == 0) {
        if (gNetFront[0] == 0xB || gNetFront[0] == 0xD) {
            gServerMessageBlocked[0] = 1;
        }
    } else if (gNetFront[0] == 4) {
        gServerMessageBlocked[0] = 1;
    }
}

/* Handles server message 2: notes a notice of kind 1 (gServerNoticeFlag) and reads its text, for the front end to
   show. Ignored once the connection has ended (screen 6).
   Runs when the server sends that message, any time after the login (LobbyLogin_RunStep registers it).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void flag_server_notice_1(CNET_RES res) {
    if (gNetFront[0] != 6) {
        gServerNoticeFlag[0] = 1;
        cnLBS_Get_ServerMessage(gNetFrontServerMessage);
    }
}

/* Handles server message 5 in File 1: a chat line arrived. It reads the line (who sent it and the text) and adds it
   to the chat log on screen.
   Runs when that message arrives, any time after the login (LobbyLogin_RunStep set it up); the player sees the new
   line.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Chat_FetchMessage(CNET_RES res) {
    ChatMsg m;

    cnLBS_Get_ChatMessage(&m);
    ChatLog_AddMessage(m.from, m.x, m.msg, m.a, m.b, m.c, m.d);
}

/* Handles server message 4: a private message from another player. It reads the message (sender and text) into the
   lobby's store for it and marks it waiting (the store's first byte set to 1).
   Runs when the server sends that message, any time after the login (LobbyLogin_RunStep registers it).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void capture_session_text_notice(CNET_RES res) {
    u8 buf[32];

    memset(D_006397AC, 0, 0x31C);
    cnLBS_Get_RecvMessage(buf, D_006397AD, D_006397BE);
    D_006397AC[0] = 1;
}

/* Handles server message 7: when the player is on the game start screen (screen 5), it reads the server's message
   and marks the start failed (failState 2).
   Runs when the server sends that message, any time after the login (LobbyLogin_RunStep registers it).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void mark_mode5_notice_state2(CNET_RES res) {
    if (gNetFront[0] != 6 && gNetFront[0] == 5) {
        cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        gNetFrontVars.failState = 2;
    }
}

/* Handles server message 8: notes a notice of kind 2 (gServerNoticeFlag) and reads its text. Ignored once the
   connection has ended (screen 6).
   Runs when the server sends that message, any time after the login (LobbyLogin_RunStep registers it).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void flag_server_notice_2(CNET_RES res) {
    if (gNetFront[0] != 6) {
        gServerNoticeFlag[0] = 2;
        cnLBS_Get_ServerMessage(gNetFrontServerMessage);
    }
}

/* Handles server message 0xF in File 1: a plaza's player count changed. It reads the plaza's number and stores the
   new count in its entry of the plaza list (0x15C bytes each).
   Runs when that message arrives, any time after the login; the player sees the new count in the list.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void store_plaza_joined_users(void) {
    u16 n;

    cnetGet_Room_LastRecvNumber(&n);
    Lobby_ReadPlazaJoinedUsers(n, gPlazaList + (n - 1) * 0x15C + 2);
}

/* Handles server messages 0x14 and 0x15 in File 1: a lobby's player count changed. It stores the new count in that
   lobby's entry of the lobby list.
   Runs when that message arrives, any time after the login.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void store_lobby_joined_users(void) {
    u16 n;

    cnetGet_Room_LastRecvNumber(&n);
    Lobby_ReadLobbyJoinedUsers(n, gLobbyList + (n - 1) * 0x15C + 2);
}

/* Handles server message 0x18 in File 1: a room was renamed. It stores the new name in that room's entry of the room
   list (PlazaInfo).
   Runs when that message arrives, any time after the login.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void store_room_name(void) {
    u16 n;

    cnetGet_Room_LastRecvNumber(&n);
    Lobby_ReadRoomName(n, PlazaInfo + (n - 1) * 0x15C + 0x18);
}

/* Handles server message 0x19 in File 1: a room's player count changed. It stores the new count in that room's
   entry.
   Runs when that message arrives, any time after the login.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void store_room_joined_users(void) {
    u16 n;

    cnetGet_Room_LastRecvNumber(&n);
    Lobby_ReadRoomJoinedUsers(n, PlazaInfo + (n - 1) * 0x15C + 2);
}

/* Handles server message 0x1E in File 1: a room's password setting changed. It stores it in that room's entry.
   Runs when that message arrives, any time after the login.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void store_lobby_status(void) {
    u16 n;

    cnetGet_Room_LastRecvNumber(&n);
    cnLBS_Get_RoomPasswordInfo(n, PlazaInfo + (n - 1) * 0x15C + 0xF);
}

/* Handles server message 9 in File 1 by doing nothing (File 2 handles it with PlazaScreen_TakeNotice).
   Runs when that message arrives, any time after the login.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void empty_registered_session_callback(void) {
}

/* Handles server message 0xA: on the lobby screen (screen 3), the first time only (it notes that it has), it reads
   the server's message.
   Runs when the server sends that message, any time after the login (LobbyLogin_RunStep registers it).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void latch_mode3_event(CNET_RES res) {
    if (gNetFront[0] != 6 && gNetFront[0] == 3 && D_0062E688[0] == 0) {
        D_0062E688[0] = 1;
        cnLBS_Get_ServerMessage(gNetFrontServerMessage);
    }
}

/* Handles server message 0xB: on screens 3 (the lobby), 4 (the room) and the automatic room choice (13 in File 1, 14
   in File 2), the first time only (it notes that it has) and when messages are not held back, it reads the server's
   message.
   Runs when the server sends that message, any time after the login (LobbyLogin_RunStep registers it).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void latch_mode_3_4_13_event(CNET_RES res) {
    if (gNetFront[0] != 6) {
        if ((u32)(gNetFront[0] - 3) <= 1 || gNetFront[0] == BY_GAME(0xD, 0xE)) {
            if (gServerMessageBlocked[0] == 0 && D_0062E689[0] == 0) {
                D_0062E689[0] = 1;
                cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            }
        }
    }
}

/* Handles server message 0x21 in File 1: in a room (screen 4), reads the room's two counts of players waiting to
   start a game (the work's unk452 and unk454).
   Runs when the server sends that message, any time after the login (LobbyLogin_RunStep registers it).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MatchEntry_ReadJoin(CNET_RES res) {
    u16 n;

    if (gNetFront[0] == 4) {
        cnetGet_Room_LastRecvNumber(&n);
        cnLBS_Get_MatchEntryJoinUser(n, D_0062E682, D_0062E684);
    }
}

/* Handles server message 0xC: data sent through the chat. Kind 0 carries one value, kept as the room entry's outcome
   (the work's unk979: 0 the player got in, 1 refused; QuickEntry_Enter and the room entry steps wait for it). Kind 1
   is part of a longer message and is added to it, but only on screen 14 in File 1 (the hand-over screen) or screen 12
   in File 2 (the room screen).
   Runs when the server sends that message, any time after the login (LobbyLogin_RunStep registers it).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void ChatBinary_OnReceive(CNET_RES res) {
    ChatBin b;
    ChatBinHead *h;

    if (gNetFront[0] != 6) {
        cnLBS_Get_ChatBinary(&b);
        h = &b.h;
        if (h->kind == 0) {
            D_0062EBA9[0] = h->val;
        } else if (h->kind == 1 && gNetFront[0] == BY_GAME(0xE, 0xC)) {
            Chat_AppendChunk(&b);
        }
    }
}

#ifdef VERSION_F2
extern u8 D_0063449C[], D_0062FC0C[], D_0062FA1C[], D_0062FA30[], D_008B9120[], D_008B9128[];
extern s32 D_0062E344[], D_0062E348[], D_0062E34C[];
void ServerNotice_GetSecond(s32 *out);
#define LOGIN_WARNING D_0063449C
#define LOGIN_HANDLE D_0062FA1C
#define LOGIN_MINI D_0062FA30
#define LOGIN_ID_COPY D_008B9120
#define LOGIN_HANDLE_COPY D_008B9128
#define LOGIN_NOTICE D_0062E762
#else
extern u8 D_006387A8[], D_0062FC0C[], D_0062FC14[], D_0062FC28[], D_008B9120[], D_008B9128[];
#define LOGIN_WARNING D_006387A8
#define LOGIN_HANDLE D_0062FC14
#define LOGIN_MINI D_0062FC28
#define LOGIN_ID_COPY D_008B9120
#define LOGIN_HANDLE_COPY D_008B9128
#define LOGIN_NOTICE D_0062EB7A
#endif

/* The lobby server's answers while the player logs in. Each answer has a number (res.id) and a result (res.val, -1
   for a refusal); the number sends the start-up to its next screen:
     4: a login warning is waiting (screen 2)
     1: choose an account (screen 3; straight to its step 7 when an account was already chosen this session)
     2: the server chose the account: keep its id, name and play details, with a copy of the id and name
     5: the three-line notice (screen 1); 3: a patch (screen 8); 0: the connection step (screen 5)
   A refusal with number 7 or 8 shows the server's message (as kind 1 or 2) on start-up screen 4; number 9 ends the
   session ("connection ended" screen 6, reason 4).

   When the game runs it: when the server answers, through the login sent by LobbyLogin_RunStep.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. File 2 also takes answer 12: two time limits from the server, in seconds, turned into frames
   (x 30, not below 0), and the lobby's time limit between them. Code note: because of that extra answer, File 2's
   code tests the numbers one by one where File 1's jumps straight to the right step.
   Not in File 1's PAL release. */
void CallBack_Event_Login(CNET_RES res) {
#ifdef VERSION_F2
    s32 t;
#endif

    if (res.val != -1) {
        switch (res.id) {
        case 4:
            gNetFrontStep2[0] = 0;
            gNetFrontStep[0] = 2;
            cnLBS_Get_LoginWarningMessage(LOGIN_WARNING);
            break;
        case 1:
            if (gLobbyEntryKind[0] == 0) {
                gNetFrontStep2[0] = 0;
                gNetFrontStep[0] = 3;
                gNetFrontStep3[0] = 0;
            } else {
                gNetFrontStep3[0] = 0;
                gNetFrontStep[0] = 3;
                gNetFrontStep2[0] = 7;
            }
            break;
        case 2:
            cnetGet_Login_DecideUserID(D_0062FC0C);
            cnetGet_Login_DecideUserHandle(LOGIN_HANDLE);
            cnetGet_Login_DecideUserMiniData(LOGIN_MINI);
            memcpy(LOGIN_ID_COPY, D_0062FC0C, 8);
            memcpy(LOGIN_HANDLE_COPY, LOGIN_HANDLE, 0x11);
            break;
        case 5:
            gNetFrontStep2[0] = 0;
            gNetFrontStep[0] = 1;
            break;
        case 3:
            gNetFrontStep2[0] = 0;
            gNetFrontStep[0] = 8;
            break;
        case 0:
            gNetFrontStep[0] = 5;
            gNetFrontStep2[0] = 1;
            break;
#ifdef VERSION_F2
        case 12:
            ServerNotice_GetFirst(&t);
            D_0062E348[0] = t * 30;
            if (D_0062E348[0] < 0) {
                D_0062E348[0] = 0;
            }
            Lobby_GetTimeLimit(D_0062E344);
            ServerNotice_GetSecond(&t);
            D_0062E34C[0] = t * 30;
            if (D_0062E34C[0] < 0) {
                D_0062E34C[0] = 0;
            }
            break;
#endif
        }
    } else {
        switch (res.id) {
        case 7:
            gNetFrontStep2[0] = 0;
            gNetFrontStep[0] = 4;
            LOGIN_NOTICE[0] = 1;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            break;
        case 8:
            gNetFrontStep2[0] = 0;
            gNetFrontStep[0] = 4;
            LOGIN_NOTICE[0] = 2;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            break;
        case 9:
            enter_screen_mode(4);
            break;
        }
    }
}

/* The server's answer to the top information request (TopInfo_StepNotice): on success the screen goes to its next
   step (show it); on failure to step 7 (skip it).
   Runs when the server answers.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void FrontEnd_OnAnswerSubStepOr7(CNET_RES_ARG(res)) {
    CNET_RES_TAKE(res)
    if (gNetFront[0] != 6) {
        if (res.val == 0) {
            gNetFrontStep2[0]++;
        } else {
            gNetFrontStep2[0] = 7;
        }
    }
}

/* Handles server message 0x23 in File 1: reads the annex's player count into gAnnexPlayerCount.
   Runs when that message arrives, any time after the login.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Annex_ReadPlayerCount(void) {
    Cnet_GetAnnexPlayerCount(gAnnexPlayerCount);
}

void LobbyRecord_CopyPersonal(void *);

typedef struct { char id[F1_US(8, 0x10)]; char handle[0x14]; u8 prop[0xF0]; } NetLeaver;
void cnLBS_Get_RoomLeaveUser(NetLeaver *);

/* Handles server message 0x24, a player arriving in the annex (the lobby server's name for the place a room's
   players gather before their game; the lobby client's member news passes arrivals on as 0x24): on screen 14 in
   File 1 (the hand-over screen) or 12 in File 2 (the room screen), it reads the player's details (id, name and 0xF0
   bytes of play details) and puts them in the first free one of the four member places, and in the first free one
   of the four voice and chat places.
   Runs when the server sends that message, any time after the login (LobbyLogin_RunStep registers it); the player
   sees the new member's name.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Annex_AddArrivingMember(NET_RES(r)) {
    NET_RES_TAKE(r)
    NetLeaver u;
    s32 i;
    u8 *e;

    if (gNetFront[0] != BY_GAME(0xE, 0xC)) {
        return;
    }
    cnLBS_Get_RoomLeaveUser(&u);
    for (i = 0; i < 4; i++) {
        e = (u8 *)gNetFront + i * F1_US(0x3A8, 0x3B0);
        if (*(s8 *)(e + BY_GAME(F1_US(0x2C24, 0x2E44), 0x2E6C)) == 0) {
            strcpy((char *)e + BY_GAME(F1_US(0x2C24, 0x2E34), 0x2E6C), u.id);
            strcpy((char *)e + BY_GAME(F1_US(0x2C2C, 0x2E44), 0x2E74), u.handle);
            memcpy(e + BY_GAME(F1_US(0x2C40, 0x2E58), 0x2E88), u.prop, 0xF0);
            break;
        }
    }
    for (i = 0, e = (u8 *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048)); i < 4; i++, e += F1_US(0x820, 0x830)) {
        if (*(s8 *)(e + 4) == 0) {
#ifdef VERSION_F1_US
            strcpy((char *)e + 0x14, u.id);
            strcpy((char *)e + 4, u.handle);
#else
            strcpy((char *)e + 4, u.id);
#endif
            e[0] = 1;
            e[1] = 1;
            break;
        }
    }
}

#ifdef VERSION_F2
/* the front end work moved up by i rooms, so that rec[0] is listed room i */
#define ROOM_AT(i) ((NetListedView *)(gNetFront + (i) * sizeof(NetRoomRec)))

/* Handles server message 0x1F in File 2: another player asks to join our room. On the game start screen (5) it only
   answers 2 (busy). In a room (screens 4 and 14) it checks the player's character against the members': when
   someone already plays the same one, it answers 1 (refused). Otherwise it answers 0 (welcome), puts the player in
   the first free member place and, on screen 14, sends the room's settings to the server again. Answers are sent
   only when the room-made mark is set (we made the room, so we host it).

   Same character: the same kind and number, or character number 0x5B of one kind against character number 6 of the
   other (the same person under two numbers; which character it is is not known yet).

   Runs when the server sends that message, any time after the login (LobbyLogin_RunStep registers it).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomMembers_TakeJoiner(void) {
    s32 msg[2];
    NetLeaver u;
    struct {
        u8 unused[16];         /* Code note: 16 bytes the original keeps here and never uses */
        NetMiniData mini;
    } copy;
    s32 i;
    NetListedView *at;
    NetMiniData *p;
    s32 attr;
    s16 id;
    s16 kind;

    if (gNetFront[0] == 5) {
        cnLBS_Get_RoomLeaveUser(&u);
        if (D_0062EB7E[0] != 0) {
            msg[1] = 2;
            msg[0] = 0;
            LobbyReq_ChatData(&u, msg, 8, 0);
        }
        return;
    }
    if (gNetFront[0] == 4 || gNetFront[0] == 0xE) {
        cnLBS_Get_RoomLeaveUser(&u);
        memcpy(&copy.mini, u.prop, sizeof(copy.mini));
        id = copy.mini.id;
        kind = copy.mini.kind;
        msg[0] = 0;
        /* Look for a member who plays the same character. */
        for (i = 0; i < 4; i++) {
            if (ROOM_AT(i)->rec[0].name[0] == 0) {
                continue;
            }
            p = (NetMiniData *)ROOM_AT(i)->rec[0].info;
            if (kind != 0) {
                if (p->kind != 0) {
                    if (p->id == id) {
                        goto clash;
                    }
                } else if (id - 1 == 0x5A && p->id == 6) {
                    goto clash;
                }
            } else {
                if (p->kind == 0) {
                    if (p->id == id) {
                        goto clash;
                    }
                } else if (id == 6 && p->id - 1 == 0x5A) {
                    goto clash;
                }
            }
            continue;
        /* Code note: the four tests lead to one shared answer, as in the original. */
        clash:
            /* Somebody does: refuse the player (answer 1). */
            if (D_0062EB7E[0] != 0) {
                msg[1] = 1;
                LobbyReq_ChatData(&u, msg, 8, 0);
            }
            return;
        }
        /* Nobody does: welcome the player (answer 0) and give them the first free place. */
        if (D_0062EB7E[0] != 0) {
            msg[1] = 0;
            LobbyReq_ChatData(&u, msg, 8, 0);
        }
        for (i = 0; i < 4; i++) {
            at = ROOM_AT(i);
            if (at->rec[0].name[0] == 0) {
                strcpy(at->rec[0].name, u.id);
                strcpy(at->rec[0].unk288, u.handle);
                memcpy(at->rec[0].info, u.prop, 0xF0);
                break;
            }
        }
        attr = 0;
        if (gNetFront[0] == 0xE) {
            if (D_0062EB7E[0] != 0) {
                attr |= gHardDiskState[0] == 2 ? 0x20000 : 0x10000;
                cnLBS_Set_RoomProperty(attr, 0);
            }
        }
    }
}
#endif

/* The server's answer to the personal records request (LoginFinish_RunStep): on success the records are copied into
   the lobby's record (LobbyRecord_CopyPersonal); on failure the server's message is read. Either way the login goes
   on to its next step.
   Runs when the server answers.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void PersonalRecord_OnAnswer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6) {
        if (res.val == 0) {
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
            LobbyRecord_CopyPersonal(D_00633E24);
        } else {
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        }
    }
}

/* The server's answer to a request whose success jumps to step 8 of the screen; on failure the screen goes on one
   step and reads the server's message.
   Runs when the server answers, for example after the personal data is saved
   (save_personal_data_and_load_dictionary).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void FrontEnd_OnAnswerSubStep8(CNET_RES_ARG(res)) {
    CNET_RES_TAKE(res)
    if (gNetFront[0] != 6) {
        if (res.val == 0) {
            gNetFrontStep2[0] = 8;
        } else {
            gNetFrontStep2[0]++;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* Starts the wait for a server answer: 0xE10 frames (2 minutes at 30 frames a second), with the time-out note
   (D_0062EB74) cleared. Every request to the server calls this first.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void start_request_timeout(void) {
    D_0062EB74[0] = 0;
    D_0062EB70[0] = 0xE10;
}

/* Waits one more frame for a server answer. When the 2 minutes run out it notes the time-out and ends the connection
   (front end screen 4). Out: 1 when it timed out, else 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 wait_request_or_leave(void) {
    D_0062EB70[0]--;
    if (D_0062EB70[0] < 0) {
        D_0062EB74[0] = 1;
        enter_screen_mode(4);
        return 1;
    }
    return 0;
}

#ifndef VERSION_F2
/* The record of a finished match that the lobby server asks for: played when there is a stored time, the stage
   numbers, the session's name, the memory card error and, for the other players in the four shop slots (not this
   player's ID), each one's character slot (+8 for a second costume, with the costume's base slot looked up in
   gNpcIdRecords, which ends at 999), whether that slot is in use, ID and handle. */
typedef struct BattleResult {
    u8 played;
    s8 unk1;
    s8 unk2;
    u8 unk3;
    s32 time0;
    u32 time1;
    u8 kind[3];
    u8 slot[3];
    char id[3][F1_US(8, 0x10)];
    char handle[3][17];
    char name[16];
    u8 unk6D;
    u8 pad6E[4];
    s16 error;
#ifdef VERSION_F1_US    /* 0x9C bytes: 0x10-byte IDs, and two counts the network code keeps */
    u8 pad8C[4];
    s16 mostQueued;     /* 0x90 */
    s16 sessionPeaks;   /* 0x92 */
    u8 pad94[8];
#else
    u8 pad74[0x10];
#endif
} BattleResult;
#endif
typedef struct SlotMap { u16 from; u8 to; u8 pad[9]; } SlotMap;
typedef struct ResultScreen {
    u8 pad0[8];
    u8 unk8;
    s8 unk9;
    u8 padA[2];
    s16 unkC;
    u8 padE[0x42B];
    u8 unk439;
} ResultScreen;
extern SlotMap gNpcIdRecords[];
extern u8 D_008B9110[], D_008B9120[];
extern s8 gMatchEntryKind[], gMatchRule[];
extern u8 gMatchEntrySub[];
extern s16 gMatchEntryId[];
void cnLBS_Set_BattleResult(void *src);
#ifndef VERSION_F2
/* GAME.BIN's get_stored_times, MatchPlayer_GetState and get_network_auxiliary_flag_byte, which NETWK.BIN's link
   knows only by address. */
#define get_stored_times func_822DA0
#define MatchPlayer_GetState func_8242F0
#define get_network_auxiliary_flag_byte func_824370
s8 MatchPlayer_GetState(s8 id);
#ifdef VERSION_F1_US
extern s32 gMostQueued;        /* the most packets waiting at once this session (regional/) */
extern s32 gSessionPeaks[];     /* its first word: the frame that happened on */
extern char gOwnMatchIdentity[];
#endif

/* Fills in the report of the last online game and hands it to the lobby server code, which sends it at login. The
   report holds whether a game was played (a time is stored), its times, the scenario's numbers, the room's name, the
   memory card error code, and for each of the other players: their character, a state the game reads for that
   character (1 or 2), their id and name. A second costume counts as the character plus 8, and the character's base
   number is looked up in gNpcIdRecords (the list ends at 999).

   It also copies the scenario's numbers to the screen's work (w), and sets the work's "back from a finished game"
   mark (byte 0x439, which the top menu reads) when the player is back from a game (gLobbyEntryKind 3) with a time
   stored and the network flag at 0.
   Runs at the login after an online game (LobbyLogin_RunStep).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void record_battle_result(ResultScreen *w) {
    BattleResult r;
#ifdef VERSION_F1_US
    char id[17];
    char handle[17];
#else
    char handle[17];
    char id[9];
#endif
    s8 a;
    s8 b;
    s32 i;
    s32 n;
    s32 k;

    /* The game itself: the room, the times, the scenario and the card error. */
    memset(&r, 0, sizeof(r));
    r.unk6D = D_008B910C[0];
    memcpy(r.name, D_008B9110, 16);
    get_stored_times(&r.time0, &r.time1);
    r.played = r.time0 != 0;
    r.unk1 = D_008B90A3[0];
    w->unkC = r.unk3 = gMatchEntryId[0];
    w->unk9 = gMatchEntryKind[0];
    if (gMatchEntryKind[0] != 0) {
        r.unk3 += 8;
    }
    w->unk8 = gMatchEntrySub[0];
    r.unk2 = gMatchRule[0];
    r.error = mcsls_get_error_code();
#ifdef VERSION_F1_US
    r.mostQueued = gMostQueued;
    r.sessionPeaks = gSessionPeaks[0];
#endif
    /* The other players (not this player's own id). */
    for (i = 0, n = 0; i < 4; i++) {
        memset(id, 0, F1_US(9, 17));
        memset(handle, 0, 17);
        MatchPlayer_Get(i, &a, &b, id, handle);
#ifdef VERSION_F1_US    /* US File 1 knows this player by the second text */
        if (handle[0] != 0 && strcmp(handle, gOwnMatchIdentity) != 0)
#else
        if (id[0] != 0 && strcmp(id, (char *)D_008B9120) != 0)
#endif
 {
            r.slot[n] = a;
            if (b != 0) {
                r.slot[n] += 8;
                k = 0;
                while (1) {
                    if (gNpcIdRecords[k].from == 999) {
                        break;
                    }
                    if (a - 1 == gNpcIdRecords[k].from) {
                        a = gNpcIdRecords[k].to;
                        break;
                    }
                    k++;
                }
            }
            if (MatchPlayer_GetState(a) != 0) {
                r.kind[n] = 1;
            } else {
                r.kind[n] = 2;
            }
            strcpy(r.id[n], id);
            strcpy(r.handle[n], handle);
            n++;
        }
    }
    /* Hand the report over, then note a finished game for the screen. */
    cnLBS_Set_BattleResult(&r);
    w->unk439 = 0;
    if (gLobbyEntryKind[0] == 3) {
        if (r.time0 == 0) {
            w->unk439 = 0;
        } else if (get_network_auxiliary_flag_byte() == 0) {
            w->unk439 = 1;
        }
    }
}
#endif
#ifdef VERSION_F2
/* File 2's record of a finished match (0x84 bytes): as File 1's BattleResult, with two bytes of the match
   information's answer and four counts after the memory card error. */
typedef struct BattleResultF2 {
    u8 played;                  /* 0x00 */
    s8 unk1;
    s8 unk2;
    u8 unk3;
    s32 time0;                  /* 0x04 */
    u32 time1;                  /* 0x08 */
    u8 kind[3];                 /* 0x0C */
    u8 slot[3];                 /* 0x0F */
    char id[3][8];              /* 0x12 */
    char handle[3][17];         /* 0x2A */
    char name[16];              /* 0x5D */
    u8 unk6D;
    u8 unk6E;                   /* 0x6E: D_0086BDF0 */
    u8 unk6F;                   /* 0x6F: D_0086BDF1 */
    u8 pad70[2];
    s16 error;                  /* 0x72 */
    u8 pad74[4];
    s16 sendPeaks[4];           /* 0x78: gMcsPeakQueueSize and the first three of gMcsSendPeaks */
    u8 pad80[4];
} BattleResultF2;

/* File 2's report of the last online game; see record_battle_result. The differences: a game started in a special
   way (boot flags 1, 2 or 8, or the online option at 0x25 set) reports no times and no game played; the report also
   holds two bytes from the game's match information and four counts of how full the send queue got
   (gMcsPeakQueueSize, gMcsSendPeaks).
   Name: worked out from what it does.

   Code note: the start-up details are read as plain bytes and the player's state as a signed byte, as the original
   reads them.

   Runs at the login after an online game (LobbyLogin_RunStep), and when a player's state code is set
   (MatchPlayer_SetStateByCode).
   Games: File 2 only.
   Versions: Japanese. */
void BattleResult_RecordF2(void *arg) {
    BattleResultF2 r;
    char handle[17];
    char id[9];
    s8 a;
    s8 b;
    s32 i;
    s32 n;
    s32 k;
    s8 base;
    s32 cheated;
    ResultScreen *w = arg;
    u8 *boot = (u8 *)&gBootInfo;

    memset(&r, 0, sizeof(r));
    r.unk6D = D_008B910C[0];
    memcpy(r.name, D_008B9110, 16);
    get_stored_times(&r.time0, &r.time1);
    r.played = r.time0 != 0;
    r.unk1 = D_008B90A3[0];
    /* A game started with one of these boot flags or the online option set reports no times. */
    cheated = 0;
    if (boot[1] & 8) {
        cheated = 1;
    }
    if (boot[1] & 2) {
        cheated = 1;
    }
    if (boot[1] & 1) {
        cheated = 1;
    }
    if (boot[0x25] != 0) {
        cheated = 1;
    }
    if (cheated) {
        r.time0 = 0;
        r.time1 = 0;
        r.played = 0;
    }
    w->unkC = r.unk3 = gMatchEntryId[0];
    w->unk9 = gMatchEntryKind[0];
    if (gMatchEntryKind[0] != 0) {
        r.unk3 += 8;
    }
    w->unk8 = gMatchEntrySub[0];
    r.unk2 = gMatchRule[0] - 1;
    r.unk6E = D_0086BDF0[0];
    r.unk6F = D_0086BDF1[0];
    r.error = get_session_status_code();
    r.sendPeaks[0] = gMcsPeakQueueSize;
    r.sendPeaks[1] = gMcsSendPeaks[0];
    r.sendPeaks[2] = gMcsSendPeaks[1];
    r.sendPeaks[3] = gMcsSendPeaks[2];
    /* The other players (not this player's own id). */
    for (i = 0, n = 0; i < 4; i++) {
        memset(id, 0, 9);
        memset(handle, 0, 17);
        base = 0;
        MatchPlayer_Get(i, &a, &b, id, handle);
        if (id[0] != 0 && strcmp(id, (char *)D_008B9120) != 0) {
            r.slot[n] = a;
            if (b != 0) {
                r.slot[n] += 8;
                base = a;
                k = 0;
                while (1) {
                    if (gNpcIdRecords[k].from == 999) {
                        break;
                    }
                    if (base - 1 == gNpcIdRecords[k].from) {
                        a = gNpcIdRecords[k].to;
                        break;
                    }
                    k++;
                }
            }
            if ((s8)MatchPlayer_GetStateByCode(a, base) != 0) {
                r.kind[n] = 1;
            } else {
                r.kind[n] = 2;
            }
            strcpy(r.id[n], id);
            strcpy(r.handle[n], handle);
            n++;
        }
    }
    /* Hand the report over, then note a finished game for the screen. */
    cnLBS_Set_BattleResult(&r);
    w->unk439 = 0;
    if (gLobbyEntryKind[0] == 3) {
        if (r.time0 == 0) {
            w->unk439 = 0;
        } else if (NetAuxFlag_GetF2() == 0) {
            w->unk439 = 1;
        }
    }
}
#endif
#undef get_stored_times
#undef MatchPlayer_GetState
#undef get_network_auxiliary_flag_byte

/* Says which kinds of account the player has (gAccountList, gAccountCount of them, 0x104 bytes each, the state at
   +0x100). Out: a number made of two parts added together: 1 when one has state 1 or 3, 2 when one has state 2 or 3
   (so 3 when both kinds are there, 0 when neither). What the states are is not known yet.
   Called when the game chooses how to connect (choose_connection_mode).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 AccountList_GetKinds(void) {
    u8 n = gAccountCount;
    s32 r = 0;
    s32 i;
    s32 state;

    for (i = 0; i < gAccountCount; i++) {
        state = *(s32 *)(gAccountList + i * 0x104 + 0x100);
        if (state == 1 || state == 3) {
            r |= 1;
        }
    }
    for (i = 0; i < n; i++) {
        state = *(s32 *)(gAccountList + i * 0x104 + 0x100);
        if (state == 2 || state == 3) {
            r |= 2;
        }
    }
    return r;
}

/* Puts up a caption (a line of help text) as a small job that draws it each frame. In: a, the caption table; b, its
   place on screen; c, the cursor whose row picks the line (0 for line 0). Runs when a lobby screen with a help line
   opens (the room details, the match details, the user name screens and others).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Caption_Spawn(s32 a, s32 b, void *c) {
    u8 *t = allocate_first_free_overlay_callback();

    if (t != NULL) {
        t[1] = 0;
        *(void (**)(u8 *))(t + 0xC) = Caption_DrawFromTable;
        t[3] = a;
        t[0x38] = b;
        F(s32, t, 0x10) = (s32)c;
    }
}

void draw_tagged_text_sized(f32 x, f32 y, f32 unk8, f32 a, f32 b, u8 *text);

void draw_caption_text(u8, u8, u8);

/* Each frame, draws a caption put up by Caption_Spawn: the line of its table that the cursor's row picks.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Caption_DrawFromTable(u8 *w) {
    u8 *row = *(u8 **)(w + 0x10);
    u8 table = w[3];
    u8 idx;

    if (row == 0) {
        idx = 0;
    } else {
        idx = *row;
    }
    draw_caption_text(table, w[0x38], idx);
}

/* Draws caption line index of table at place (its spot across and down from two small tables of places), in letters
   22 pixels high. Nothing is drawn while captions are switched off (the lobby's caption switch is 0; Room_RequestLists
   switches it on). Runs every frame for each caption on screen (Caption_DrawFromTable, RoomScreen_DrawCaption).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_caption_text(u8 table, u8 place, u8 index) {
    if ((s8)D_0062E680[0] != 0) {
        draw_tagged_text_sized(D_005DE510[place][0], D_005DE514[place][0], 0.0f, 0.0f, 22.0f,
                (u8 *)D_005DE180[table][index]);
    }
}

#ifdef VERSION_F2
/* Games: File 2 only.
   Versions: Japanese. */
NetMenuPos D_005DF090[76] = {
    { 0, 0 }, { 440, 176 }, { 440, 216 }, { 40, 152 }, { 560, 152 }, { 424, 328 },
    { 208, 72 }, { 208, 112 }, { 208, 152 }, { 208, 192 }, { 208, 232 }, { 208, 272 },
    { 208, 312 }, { 40, 332 }, { 184, 360 }, { 272, 335 }, { 408, 335 }, { 40, 80 },
    { 40, 108 }, { 40, 136 }, { 40, 164 }, { 40, 192 }, { 40, 220 }, { 40, 248 },
    { 40, 276 }, { 40, 304 }, { 40, 332 }, { 184, 360 }, { 166, 274 }, { 346, 274 },
    { 40, 360 }, { 216, 360 }, { 344, 360 }, { 472, 360 }, { 584, 96 }, { 584, 336 },
    { 308, 56 }, { 308, 328 }, { 584, 312 }, { 424, 0 }, { 552, 0 }, { 40, 360 },
    { 184, 360 }, { 328, 360 }, { 472, 360 }, { 144, 192 }, { 360, 192 }, { 192, 120 },
    { 192, 168 }, { 192, 280 }, { 192, 328 }, { 40, 328 }, { 232, 328 }, { 424, 328 },
    { 104, 88 }, { 104, 144 }, { 104, 200 }, { 216, 336 }, { 344, 336 }, { 472, 336 },
    { 120, 160 }, { 480, 160 }, { 72, 360 }, { 344, 360 }, { 456, 124 }, { 544, 124 },
    { 556, 312 }, { 556, 224 }, { 584, 120 }, { 584, 312 }, { 80, 360 }, { 256, 360 },
    { 432, 360 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
};
#else
/* Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
NetMenuPos D_005DF090[62] = {
    { 0, 0 }, { 440, 176 }, { 440, 216 }, { 40, 152 }, { 560, 152 }, { 424, 328 },
    { 208, 72 }, { 208, 112 }, { 208, 152 }, { 208, 192 }, { 208, 232 }, { 208, 272 },
    { 208, 312 }, { 40, 332 }, { 184, 360 }, { 272, 335 }, { 408, 335 }, { 40, 80 },
    { 40, 108 }, { 40, 136 }, { 40, 164 }, { 40, 192 }, { 40, 220 }, { 40, 248 },
    { 40, 276 }, { 40, 304 }, { 40, 332 }, { 184, 360 }, { 166, 274 }, { 346, 274 },
    { 40, 328 }, { 216, 328 }, { 344, 328 }, { 472, 328 }, { 584, 96 }, { 584, 336 },
    { 308, 56 }, { 308, 328 }, { 584, 312 }, { 424, 0 }, { 552, 0 }, { 40, 360 },
    { 184, 360 }, { 328, 360 }, { 472, 360 }, { 144, 192 }, { 360, 192 }, { 192, 120 },
    { 192, 168 }, { 192, 280 }, { 192, 328 }, { 40, 328 }, { 232, 328 }, { 424, 328 },
    { 104, 88 }, { 104, 144 }, { 104, 200 }, { 216, 336 }, { 344, 336 }, { 472, 336 },
    { 120, 160 }, { 480, 160 },
};
#endif

/* the text drawer's work */
s32 split_text_into_segments(void);
void draw_text_segments(s32, f32, f32);

/* IsSjisLead: says whether byte c is the first of the two bytes of a Japanese character in Shift-JIS (the way the
   game stores Japanese text): 0x80 to 0x9F or 0xE0 to 0xFF. Out: 1 if it is. The text drawing and the keyboard ask
   it for each letter, so a two-byte character is never cut in half.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
static inline int IsSjisLead(s32 c) {
    u8 b = c;

    return (b >= 0x80 && b < 0xA0) || (b >= 0xE0 && b < 0x100);
}
/* Draws a text that may carry tags (codes inside the text that change colour or size) at x, y in the default size.
   It draws up to 26 pieces, one run of same-style text each, and stops at the text's end. A text starting with a
   Japanese character is not drawn (the tagged texts start with a tag). Runs every frame for each such text a lobby
   screen shows (the account page, the mail view, the message boxes and others).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_tagged_text_default_font(u8 *text, f32 x, f32 y, f32 unk8) {
    s32 i;

    if (!IsSjisLead(*text)) {
        gNetTextDraw.unk8 = unk8;
        gNetTextDraw.unk18 = 5;
        gNetTextDraw.unk26 = 6;
        gNetTextDraw.x = x;
        gNetTextDraw.curX = x;
        gNetTextDraw.y = y;
        gNetTextDraw.curY = y;
        gNetTextDraw.unk14 = 0;
        gNetTextDraw.text = text;
        gNetTextDraw.unk20 = 0;
        gNetTextDraw.end = 0;
        ui_draw_set_color(0);
        for (i = 0; i < 26; i++) {
            draw_text_segments(split_text_into_segments(), 0.0f, 0.0f);
            if (gNetTextDraw.end != 0) {
                break;
            }
        }
        ui_draw_set_color(0);
    }
}

/* The same as draw_tagged_text_default_font, with the letter size (a) and line height (b) given.
   Called every frame by captions and room summaries.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_tagged_text_sized(f32 x, f32 y, f32 unk8, f32 a, f32 b, u8 *text) {
    s32 i;

    if (!IsSjisLead(*text)) {
        gNetTextDraw.unk8 = unk8;
        gNetTextDraw.unk18 = 5;
        gNetTextDraw.unk26 = 6;
        gNetTextDraw.x = x;
        gNetTextDraw.curX = x;
        gNetTextDraw.y = y;
        gNetTextDraw.curY = y;
        gNetTextDraw.unk14 = 0;
        gNetTextDraw.text = text;
        gNetTextDraw.unk20 = 0;
        gNetTextDraw.end = 0;
        ui_draw_set_color(0);
        for (i = 0; i < 26; i++) {
            draw_text_segments(split_text_into_segments(), a, b);
            if (gNetTextDraw.end != 0) {
                break;
            }
        }
        ui_draw_set_color(0);
    }
}

/* Puts up the parts of one list page (id): the rows, cursors and labels in the page's two tables of parts, each at
   its place from the table of places. Each part watches obj (the page's cursor) and gets the
   two values given (its list number and the screen's piece group). Stops early when no free place is left for a
   part.
   Called when a list page opens (the account menu, the user name screens, the friend lists and others).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void spawn_menu_widgets_from_table(s32 id, s32 unk38, void *obj, s32 unkB) {
    WidgetDef *d;
    NetWidget *o;

    gNetMenuPartsClose[0] = 0;
    for (d = D_005DE9C0[(u8)id]; d->kind >= 0; d++) {
        o = (NetWidget *)alloc_menu_widget_obj(d);
        if (o == NULL) {
            return;
        }
        o->channel = id;
        o->unk38 = unk38;
        o->x = D_005DF090[d->pos].x;
        o->y = D_005DF090[d->pos].y;
        o->unk10 = obj;
        o->unkB = unkB;
        o->unk30 = 1;
    }
    for (d = D_005DF000[(u8)id]; d->kind >= 0; d++) {
        o = (NetWidget *)alloc_menu_widget_obj(d);
        if (o == NULL) {
            return;
        }
        o->channel = id;
        o->unk38 = unk38;
        o->x = D_005DF090[d->pos].x;
        o->y = D_005DF090[d->pos].y;
        o->unk10 = obj;
        o->unkB = unkB;
        o->unk30 = 1;
    }
}

/* Takes a free place for a small job and fills it in from a part's description d: its kind, the function that runs
   it each frame, and its page. Out: the job, or 0 when all places are in use. Runs for each piece a lobby screen
   builds from a table (spawn_menu_widgets_from_table, Screen_MakeKindWidgets, create_overlay_layout_lists and
   others).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
u8 *alloc_menu_widget_obj(WidgetDef *d) {
    u8 *t = allocate_first_free_overlay_callback();

    if (t == NULL) {
        return NULL;
    }
    t[0] = 1;
    t[1] = 1;
    F(s16, t, 0x22) = d->kind;
    F(void *, t, 0xC) = d->fn;
    t[3] = d->chan;
    return t;
}

void func_005511B0(NetWidget *);

/* One row of a list page, as a small job run each frame: its text from the page's table of lines, drawn highlighted
   (colour 0xF) while the page's cursor is on it and plain (colour 0) otherwise. It ends itself when the list parts
   are told to close (gNetMenuPartsClose: 1 at once, 2 on the next frame). On page 8 only as many rows show as there
   are lobbies (gLobbyCount). In: w, the job (it holds its page and its row). The lobby's tables of screen pieces
   list it, so it runs every frame for each such row on screen.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_choice_row(NetWidget *w) {
    s8 *page = w->unk10;
    NetListLine *line;

    switch (w->step) {
    case 0:
        /* Step 0 (first frame): some pages are drawn a little in front (depth -0x1A); page 0x19 also in the first
           pass. It runs on into step 1. */
        w->step++;
        w->drawn = 0;
        switch (w->channel) {
        case 0x19:
            w->unk30 = 0;
        case 0:
        case 0xB:
        case 0x17:
        case 0x16:
            w->unk34 = -0x1A;
            break;
        }
    case 1:
        /* Step 1, every frame: close when told to, else draw. */
        if (gNetMenuPartsClose[0] == 2) {
            w->step = 2;
            w->unk5[0] = 0;
        } else if (gNetMenuPartsClose[0] == 1) {
            release_overlay_callback_record(w);
        } else {
            if (w->channel == 8 && w->index >= *(u16 *)gLobbyCount) {
                return;
            }
            line = D_005DDBD0[w->channel];
            if (line != NULL) {
                line += w->index;
                ui_draw_set_size(line->size);
                if (page[0] == w->index) {
                    ui_draw_set_color(0xF);
                    w->drawn = 1;
                } else {
                    ui_draw_set_color(0);
                    w->drawn = 0;
                }
                draw_lobby_text(line->x, line->y, line->align, line->text);
            } else {
                if (page[0] == w->index) {
                    w->drawn = 1;
                } else {
                    w->drawn = 0;
                }
            }
        }
        break;
    case 2:
        /* Step 2: end the job. */
        release_overlay_callback_record(w);
        break;
    }
}

/* One row of a list that scrolls, holding one row a lobby: like draw_choice_row, but the highlighted row is the
   scrolling list's cursor row and only rows up to the number of lobbies are drawn. On page 6 each row's text gets
   its number in the whole list (its row plus the list's first shown row, counted from 1).
   The lobby's tables of screen pieces list it, so it runs every frame for each such row on screen.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_scrolled_choice_row(s8 *w) {
    char buf[80];
    s8 chosen;
    NetListLine *line;

    switch (w[4]) {
    case 0:
        /* Step 0 (first frame): runs on into step 1. */
        w[4]++;
        w[1] = 0;
    case 1:
        /* Step 1, every frame: close when told to, else draw. */
        if (gNetMenuPartsClose[0] == 2) {
            w[4] = 2;
            w[5] = 0;
        } else if (gNetMenuPartsClose[0] == 1) {
            release_overlay_callback_record(w);
        } else if (w[3] < *(u16 *)gLobbyCount) {
            line = D_005DDBD0[(u8)w[2]];
            line += w[3];
            chosen = D_0062E677[0];
            ui_draw_set_size(line->size);
            if (chosen == w[3]) {
                ui_draw_set_color(0xF);
                w[1] = 1;
            } else {
                ui_draw_set_color(0);
                w[1] = 0;
            }
            if ((u8)w[2] == 6) {
                sprintf(buf, D_005F2AF0, line->text, D_0062E676[0] + w[3] + 1);
                draw_lobby_text(line->x, line->y, line->align, buf);
            } else {
                draw_lobby_text(line->x, line->y, line->align, line->text);
            }
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

/* the found players' rows at gNetAreaList */

/* Widget_CbIconAnim: the moving picture beside a list page's rows (an orange marker; "Cb" is short for callback, a
   job the lobby runs by itself every frame): shown only beside the row the cursor is on, its
   picture stepping back one frame each frame (by fadeSpeed, in a loop of 64). It ends itself when the list parts are
   told to close. The lobby's tables of screen pieces list it, so it runs every frame while such a page is up.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Widget_CbIconAnim(NetWidget *w) {
    s8 *page = w->unk10;

    switch (w->step) {
    case 0:
        /* Step 0 (first frame): set the picture's colour and speed; runs on into step 1. */
        w->step++;
        w->drawn = 0;
        w->flags |= 0x400;
        switch (w->channel) {
        case 0x19:
            w->unk30 = 0;
        case 0:
        case 0xB:
        case 0x17:
        case 0x16:
            w->unk34 = -0x1A;
            break;
        }
        w->colour = 0xFF804000;
        w->fadeSpeed = 1;
    case 1:
        /* Step 1, every frame: close when told to, else show the marker only beside the chosen row and step its
           picture. */
        if (gNetMenuPartsClose[0] == 2) {
            w->step = 2;
            w->unk5[0] = 0;
        } else if (gNetMenuPartsClose[0] == 1) {
            release_overlay_callback_record(w);
        } else {
            if (page[0] == w->index) {
                w->drawn = 1;
            } else {
                w->drawn = 0;
                w->fade = 0;
            }
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->fade = w->fade - w->fadeSpeed;
            w->fade &= 0x3F;
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

/* A label of a list page (w[3] picks which). Labels 0, 1, 9 and 10 are the page's fixed texts; labels 2 to 8 are the
   names of the areas found (gNetAreaList), drawn only for as many as were found (gNetAreaCount). It also marks the
   label shown when the page's cursor is on it.
   Runs every frame for each label of a list page.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_choice_labels(s8 *w) {
    s8 *page = *(s8 **)(w + 0x10);
    NetListLine *line;
    s32 n;

    switch (w[4]) {
    case 0:
        /* Step 0 (first frame): runs on into step 1. */
        w[4]++;
        w[1] = 0;
    case 1:
        /* Step 1, every frame: close when told to, else draw the label. */
        if (gNetMenuPartsClose[0] == 2) {
            w[4] = 2;
            w[5] = 0;
        } else if (gNetMenuPartsClose[0] == 1) {
            release_overlay_callback_record(w);
        } else {
            line = D_005DDBD0[(u8)w[2]];
            line += w[3];
            ui_draw_set_size(line->size);
            switch (w[3]) {
            case 0:
            case 1:
            case 9:
            case 0xA:
                ui_draw_set_color((s8)line->unk2);
                draw_lobby_text(line->x, line->y, line->align, line->text);
                break;
            default:
                n = w[3] - 2;
                if (n < gNetAreaCount[0]) {
                    ui_draw_set_color((s8)line->unk2);
                    draw_lobby_text(line->x, line->y, line->align, gNetAreaList[n].name);
                }
                break;
            }
            if (page[0] == w[3]) {
                w[1] = 1;
            } else {
                w[1] = 0;
            }
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

/* Puts up a yes/no box for the lobby's ready-made message a, with its two answer cursors; b, the place of the
   answer the cursors follow, is handed to them. Runs when a lobby screen asks the player a yes/no question (the
   account menu, the mailbox, the save questions and others).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. File 2 uses other cursors for messages 0x86 and 0x88 (kind 1) and 0xAF (kind 2).
   Not in File 1's PAL release. */
void create_modal_with_choice_cursor(s32 a, void *b) {
    create_predefined_modal_text_callback();
#ifdef VERSION_F2
    if ((u8)(s8)a == 0x86 || (u8)(s8)a == 0x88) {
        create_two_modal_choice_cursor_callbacks(1, a, (s32)b);
    } else if ((u8)(s8)a == 0xAF) {
        create_two_modal_choice_cursor_callbacks(2, a, (s32)b);
    } else {
        create_two_modal_choice_cursor_callbacks(0, a, (s32)b);
    }
#else
    create_two_modal_choice_cursor_callbacks(0, a, (s32)b);
#endif
}

void draw_tagged_text_modal(NetWidget *w);

/* Puts up a box of the given kind with two answers: the box (drawn by the message box's own drawing job, for obj) and
   its two answer cursors. Clears the box's answer (gModalCloseId to -1) first.
   Called when the player deletes a saved member (SavedMembers_StepDelete).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void create_modal_with_payload(s32 kind, void *arg, void *obj) {
    u8 *t;

    D_0062E66F[0] = 0;
    gModalCloseId[0] = -1;
    D_0062E66E[0] = 1;
    t = allocate_first_free_overlay_callback();
    if (t != 0) {
        t[0] = 1;
        *(s32 *)(t + 0x30) = 0;
        *(s32 *)(t + 0x34) = -0x1A;
        t[2] = kind;
        *(void (**)(NetWidget *))(t + 0xC) = func_005511B0;
        *(s16 *)(t + 0x22) = 0x84;
        *(void **)(t + 0x10) = obj;
        create_two_modal_choice_cursor_callbacks(0, kind, (s32)arg);
    }
}

void update_modal_choice_cursor(s8 *);

/* NOT USED BY FILE 2: its own is in online/lobby/menus/screen_widgets_f2.c. */
/* Puts up the two answer cursors of a box (pictures 0x77 and 0x78, the second marked as answer 1). Both run
   update_modal_choice_cursor. File 2 has its own copy in screen_widgets_f2.c. Runs when a yes/no box opens
   (create_modal_with_choice_cursor, create_modal_with_payload).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void create_two_modal_choice_cursor_callbacks(s32 owner, s32 kind, s32 obj) {
    u8 *t;
    u8 k;

    D_0062E66F[0] = 0;
    t = allocate_first_free_overlay_callback();
    if (t != 0) {
        t[0] = 1;
        *(s32 *)(t + 0x30) = 0;
        *(s32 *)(t + 0x34) = -0x1A;
        *(s16 *)(t + 0x22) = 0x77;
        k = kind;
        t[2] = kind;
        t[3] = owner;
        *(s32 *)(t + 0x10) = obj;
        *(void (**)(void))(t + 0xC) = (void (*)(void))update_modal_choice_cursor;
        t = allocate_first_free_overlay_callback();
        if (t != 0) {
            t[0] = 1;
            *(s32 *)(t + 0x30) = 0;
            *(s32 *)(t + 0x34) = -0x1A;
            *(s16 *)(t + 0x22) = 0x78;
            t[2] = k;
            t[3] = owner;
            t[0x38] = 1;
            *(s32 *)(t + 0x10) = obj;
            *(void (**)(void))(t + 0xC) = (void (*)(void))update_modal_choice_cursor;
        }
    }
}

/* Puts up a box that shows a text with tags (codes in the text for colour and size), for example the server's news
   or a warning. Clears the box's answer first. In: kind, which box; arg, the text.
   Called when the server's news, a warning or the staff's message is shown.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void create_modal_for_tagged_text(u8 kind, void *arg) {
    u8 *t;

    D_0062E66F[0] = 0;
    gModalCloseId[0] = -1;
    D_0062E66E[0] = 1;
    t = allocate_first_free_overlay_callback();
    if (t != 0) {
        t[0] = 1;
        t[2] = kind;
        *(s32 *)(t + 0x34) = -0x1A;
        *(void **)(t + 0x10) = arg;
        *(void (**)(NetWidget *))(t + 0xC) = draw_tagged_text_modal;
        *(s16 *)(t + 0x22) = BY_GAME(0x84, 0x8D);
    }
}

/* Says whether a box should close: when the close request (gModalCloseId) names this box's kind, or is 0x4C (close
   every box). Out: 1 to close.
   Called every frame by each box.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 Widget_ChannelMatches(u8 *o) {
    s8 v = gModalCloseId[0];
    if (v == o[2]) {
        return 1;
    }
    return v == 0x4C;
}

void draw_tagged_text_default_font(u8 *, f32, f32, f32);
s32 Widget_ChannelMatches(u8 *o);

/* Each frame, draws the text of a box put up by create_modal_for_tagged_text, until it is asked to close. Kind 1 is
   a private message: the sender's name is centred above the text. It ends itself when asked to close or when it has
   no text. The text is kept in the box's own store of tagged text.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_tagged_text_modal(NetWidget *w) {
    switch (w->step) {
    case 0:
        /* Step 0 (first frame): show it; a private message notes it was seen (D_00639AC7). Close at once if asked. */
        w->step++;
        w->drawn = 1;
        if (w->channel == 1) {
            D_00639AC7[0] = 1;
        }
        if (Widget_ChannelMatches((u8 *)w) != 0) {
            if (gModalCloseId[0] != -1) {
                D_0062E66E[0] = 0;
            }
            w->step = 2;
        }
        break;
    case 1:
        /* Step 1, every frame: close when asked, else draw the text. */
        if (w->unk10 == NULL) {
            w->step = 2;
        } else if (Widget_ChannelMatches((u8 *)w) != 0) {
            if (gModalCloseId[0] != -1) {
                D_0062E66E[0] = 0;
            }
            w->step = 2;
        } else if (w->channel == 1) {
            ui_draw_set_size(0x14);
            ui_draw_set_color(2);
            draw_lobby_text(0x140 - (s32)strlen((char *)D_006397AD) * F1_US(0x14, 10) / 2 / 2, 0x4C, 2, D_006397AD);
            draw_tagged_text_default_font(w->unk10, 122.0f, 99.0f, 2.0f);
        } else {
            draw_tagged_text_default_font(w->unk10, 122.0f, 68.0f, 2.0f);
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

#ifdef VERSION_F2
/* File 2's text inside the windows where the player picks and confirms a user name (File 1's
   draw_id_and_handle_windows does the same). Each frame it draws the window's fixed texts, then by window kind:
     9  the three accounts, each with "ID:" and its id and "HN:" (handle name) and its name, the chosen row highlighted;
        an empty one shows the "none" text
     1  the chosen account's id (in wide letters) and name; 2 the same with the name in wide letters too
     3, 7  the chosen name; 8  a status line with a text the lobby keeps (the room password store, D_005FFF42) in
     its own colour
   It ends itself when every box is told to close (0x4C). File 2's tables of screen pieces list it, so it runs every
   frame while such a window is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. File 1's copy keeps the chosen row in another byte of the selection and places windows 3, 5
   and 8 differently. */
void draw_id_and_handle_windowsF2(NetWidget *w) {
    char buf[80];
    s8 *sel;
    ConfigList *rec;
    s32 i;
    DrawItem *e;
    s32 c;
    s32 x;

    switch (w->step) {
    case 0:
        /* Step 0 (first frame): window 0x25 is black; windows 3, 5 and 8 are drawn a little in front in the first
           pass. It runs on into step 1. */
        w->step++;
        if ((u16)w->pic == 0x25) {
            w->colour = 0xFF000000;
        }
        switch (w->channel) {
        case 5:
        case 8:
        case 3:
            w->unk34 = -0x1A;
            w->unk30 = 0;
            break;
        default:
            w->unk30 = 1;
            break;
        }
    case 1:
        /* Step 1, every frame: close when every box is told to, else draw. */
        if (gModalCloseId[0] == 0x4C) {
            w->step++;
            w->unk5[0] = 0;
            /* Code note: the answer is read again here, as the original does. */
            if (gModalCloseId[0] != -1) {
                D_0062E66E[0] = 0;
            }
            return;
        } else if (w->index != 0) {
            for (e = (DrawItem *)D_005DBD90[w->channel];; e++) {
                ui_draw_set_size(e->size);
                ui_draw_set_color(e->color);
                draw_lobby_text(e->x, e->y, 2, e->ptr);
                if (e->end != 0) {
                    break;
                }
            }
            sel = (s8 *)&gLobbySelection;
            rec = &gLoginUsers;
            switch (w->channel) {
            case 9:
                w->drawn = 0;
                ui_draw_set_size(0x14);
                for (i = 0; i < 3; i++) {
                    c = sel[7] == i ? 0xF : 0xE;
                    ui_draw_set_color((s16)c);
                    draw_lobby_text(0xA0, i * 0x38 + 0x5E, 2, *D_005DCDE8[0]);
                    ui_draw_set_color(0x10);
                    if (rec->ids[i][0] == 0) {
                        draw_lobby_text(0xC8, i * 0x38 + 0x5E, 2, *D_005DCD80[0]);
                    } else {
                        draw_lobby_text(0xC8, i * 0x38 + 0x5E, 2, rec->ids[i]);
                    }
                    ui_draw_set_color((s16)c);
                    draw_lobby_text(0x118, i * 0x38 + 0x5E, 2, *D_005DCDEC[0]);
                    ui_draw_set_color(0x11);
                    if (rec->names[i][0] == 0) {
                        draw_lobby_text(0x140, i * 0x38 + 0x5E, 2, *D_005DCD80[0]);
                    } else {
                        draw_lobby_text(0x140, i * 0x38 + 0x5E, 2, rec->names[i]);
                    }
                }
                break;
            case 1:
                ui_draw_set_size(0x14);
                ui_draw_set_color(0);
                Text_WidenToDoubleByte(rec->ids[sel[7]], buf);
                draw_lobby_text(0xC5, 0x5E, 2, buf);
                ui_draw_set_color(0x11);
                draw_lobby_text(0xC5, 0x86, 2, rec->names[sel[7]]);
                break;
            case 2:
                ui_draw_set_size(0x14);
                ui_draw_set_color(0);
                Text_WidenToDoubleByte(rec->ids[sel[7]], buf);
                draw_lobby_text(0xC5, 0x5E, 2, buf);
                ui_draw_set_color(0x11);
                Text_WidenToDoubleByte(rec->names[sel[7]], buf);
                draw_lobby_text(0xC5, 0x86, 2, buf);
                break;
            case 3:
                ui_draw_set_color(0);
                draw_lobby_text(0xC0, 0x90, 2, rec->names[sel[7]]);
                break;
            case 7:
                ui_draw_set_color(0);
                draw_lobby_text(0xC0, 0x90, 2, rec->names[sel[7]]);
                break;
            case 8:
                ui_draw_set_color(e[1].color);
                ui_draw_set_size(e[1].size);
                sprintf(buf, f2_D_005F1268, e[1].ptr, D_005FFF42);
                x = 0x140 - (s32)((u32)strlen(buf) >> 1) * 0x14 / 2;
                draw_lobby_text(x, 0xD3, 2, e[1].ptr);
                x += e[1].size / 2 * 0xB;
                ui_draw_set_color(0x12);
                draw_lobby_text(x, 0xD3, 2, D_005FFF42);
                break;
            }
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        return;
    }
}
#endif

/* Draws a list of texts, each with its own colour, size and place, up to the one marked last.
   Called every frame by the friend lists and the mail list.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_text_items(DrawItem *e) {
    for (;;) {
        ui_draw_set_color(e->color);
        ui_draw_set_size(e->size);
        draw_lobby_text(e->x, e->y, e->c, e->ptr);
        if (e->end != 0) {
            break;
        }
        e++;
    }
}

/* Draws one text of a list at its colour, size and place, but with the words p in place of its own.
   Called every frame by the friend lists.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_text_item(DrawItem *e, void *p) {
    ui_draw_set_color(e->color);
    ui_draw_set_size(e->size);
    draw_lobby_text(e->x, e->y, e->c, p);
}

/* Puts up a window's heading (draw_header_label) as a small job for page chan.
   Called when a screen of user names opens.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void spawn_room_header_widget(s32 chan) {
    u8 *t = allocate_first_free_overlay_callback();

    if (t != NULL) {
        t[0] = 1;
        *(void (**)(u8 *))(t + 0xC) = draw_header_label;
        t[3] = chan;
    }
}

void release_overlay_callback_record(void *);

/* NOT USED BY FILE 2: its own is in online/lobby/rooms_and_floors/room_header_f2.c. */
/* Each frame, draws a window's heading: the heading picture for the page (from the table of headings), or for the pages
   marked as text (their heading number has the 0x8000 mark), a text the lobby keeps (not named yet) in letters
   30 pixels high at the top left. Runs as the small job spawn_room_header_widget makes. A page with no heading ends the
   job at once. File 2 has its own in room_header_f2.c.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void draw_header_label(u8 *obj) {
    NetWidget *w = (NetWidget *)obj;
    u16 id;

    switch (w->step) {
    case 0:
        /* Step 0 (first frame): find the heading's picture; none ends the job. A text heading draws no picture. It
           runs on into step 1. */
        w->step++;
        w->drawn = 1;
        id = D_005DF1B0[w->index];
        w->pic = id;
        if (id == 0) {
            release_overlay_callback_record(w);
            break;
        }
        if ((u16)w->pic & 0x8000) {
            w->drawn = 0;
        }
        w->unk34 = -0x1A;
    case 1:
        /* Step 1, every frame: draw the text heading. */
        if ((u16)w->pic & 0x8000) {
            ui_draw_set_size(0x1E);
            ui_draw_set_color(0);
            draw_lobby_text(0x30, 0x38, 0, D_008B90AC);
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

/* Turns on the dark layer behind the lobby's windows (gNetBlackOverlay), drawn by draw_overlay_pool_and_avatars.
   Called when the account choice or a user name screen opens; the picture behind the windows darkens.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void enable_special_black_overlay_pass(void) {
    gNetBlackOverlay[0] = 1;
}

void ProgressBar_Draw(NetWidget *w);

/* Puts up the progress bar shown while files download: two small jobs, the frame (0) and the bar (1). The bar starts
   at 0, and each finished part adds 100 / total (total, the number of parts). Runs when the room list starts
   downloading (consume_room_browse_results).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void create_progress_overlay(s32 total) {
    s32 i;

    for (i = 0; i < 2; i++) {
        u8 *t = allocate_first_free_overlay_callback();

        if (t == 0) {
            return;
        }
        t[0] = 1;
        *(void (**)(NetWidget *))(t + 0xC) = ProgressBar_Draw;
        t[2] = i;
        *(s16 *)(t + 0x22) = D_0023B58C[i];
        *(f32 **)(t + 0x10) = &gNetFrontVars.progress;
        *(s32 *)(t + 0x34) = -0x18;
    }
    gNetFrontVars.progress = 0.0f;
    gNetFrontVars.progressStep = 100.0f / (f32)total;
}

/* Takes the progress bar away: a value of 255 (over 200) makes both of its jobs end themselves.
   Called when the room list has been read (consume_room_browse_results).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void progress_gauge_dismiss(void) {
    gNetFrontVars.progress = 255.0f;
}

/* Each frame, draws one half of the progress bar: the frame (job 0), or the bar (job 1) as wide as the progress and
   the percentage under it in wide digits ("NN%"). Both end once the progress is 200 or more. Runs every frame while
   the progress bar is up (create_progress_overlay makes it).
   Name: worked out from what it does.

   Code note: the progress is read again after each change to the job, as the original does.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void ProgressBar_Draw(NetWidget *w) {
    char text[32];
    char zen[32];
    s32 len;

    if (!(gNetFrontVars.progress < 200.0f)) {
        release_overlay_callback_record(w);
        return;
    }
    switch (w->step) {
    case 0:
        /* Step 0 (first frame): place the job from its table. It runs on into step 1. */
        w->drawn = 1;
        w->flags = 0x200;
        w->x = D_0023B590[w->channel].x;
        w->y = D_0023B590[w->channel].y;
        w->unk3C = D_0023B598[w->channel].x;
        w->unk3E = D_0023B598[w->channel].y;
    case 1:
        /* Step 1, every frame: the bar's width follows the progress; it is hidden at 0. */
        if (w->channel == 1) {
            if (gNetFrontVars.progress <= 0.0f) {
                w->drawn = 0;
            } else {
                w->drawn = 1;
                w->unk3C = (f32)D_00239EB4 * gNetFrontVars.progress;
            }
            sprintf(text, D_005F2B30, (s32)gNetFrontVars.progress);
            Han2zen(text, zen);
            sprintf(text, D_005F2B38, zen);
            len = strlen(text);
            ui_draw_set_color(0);
            ui_draw_set_size(0x14);
            draw_lobby_text(0x140 - len * F1_US(F2_WEST(0x14, 10), 10) / 2 / 2, 0x136, 2, text);
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

/* Out: the place in File 1's work memory (gScreenWorkMem + 0x15540) where the lobby keeps the first file the login
   downloads (Download_TakeList copies it there): 0x48-byte records with names, one a scenario entry (the login asks
   for a personal record for each named one, 0 to 4), used by the functions below. "Profile" in the names is a guess
   from before this was known. Runs whenever one of the record readers below, the character choice or the match
   information needs the records.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 resolve_session_profile_blob_workspace(void) {
    return gScreenWorkMem[0] + 0x15540;
}

typedef struct { u8 unk0[3]; char unk3[0x41]; s32 unk44; } ObRec48;

#ifdef VERSION_F2
s32 func_001C1EC0(s32);
/* Out: the name of record i, or 0 when there is none. The login asks for the personal records (scores) of every
   record that has a name.
   Called by the room screens and ranking lines when they show a record's name.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. File 2 makes the text itself, from two values the main program gives for i (two functions
   there, not named yet), into a text store of its own, for i up to 0xB. */
char *resolve_profile_record_name(s8 i) {
    s32 name;

    if (i > 0xB) {
        return 0;
    }
    name = func_001C1EC0(i);
    sprintf(D_00636F70, f2_D_005F1390, name, func_001C1EF0(i));
    return D_00636F70;
}
#else
/* Out: the name of record i, or 0 when there is none. The login asks for the personal records (scores) of every
   record that has a name.
   Called by the room screens and ranking lines when they show a record's name.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. File 2 makes the text itself, from two values the main program gives for i (two functions
   there, not named yet), into a text store of its own, for i up to 0xB.
   Not in the PAL release. */
char *resolve_profile_record_name(s8 i) {
    ObRec48 *r = (ObRec48 *)resolve_session_profile_blob_workspace();

    if (r[i].unk44 >= 0) {
        return r[i].unk3;
    }
    return 0;
}
#endif

typedef struct { u8 unk0[0x44]; s32 unk44; } ObRec48b;

/* Out: the longer text of scenario record i (the record holds where it starts, in the text part of the file after
   0xE08 bytes of records), or 0 when it has none. The room summary draws it.
   Called by the room summary each frame (RoomSummary_DrawTexts).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
char *resolve_profile_record_resource(s8 i) {
    ObRec48b *t = (ObRec48b *)resolve_session_profile_blob_workspace();
    char *text = (char *)t + 0xE08;

    return t[i].unk44 >= 0 ? text + t[i].unk44 : 0;
}

/* Out: the lobby area of scenario record i (its third byte) when the record is in use, else 0. The automatic room
   choice notes it as the lobby area before it enters a lobby.
   Called by the lobby list (LobbyList_Step).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s8 read_profile_record_byte_two_when_valid(s8 i) {
    LbEntry *e = (LbEntry *)(i * (s32)sizeof(LbEntry) + resolve_session_profile_blob_workspace());

    if (e->key >= 0) {
        return e->unk2;
    }
    return 0;
}

#ifdef VERSION_F2
/* Out: the picture number of scenario record i (its second byte) when the record is in use, else 0.
   Called when a room's scenario picture is placed (place_scenario_icon_in_config, place_scenario_icon_in_summary).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. File 2 has no such byte and always answers 0. */
s8 read_profile_record_byte_one_when_valid(s8 i) {
    return 0;
}
#else
/* Out: the picture number of scenario record i (its second byte) when the record is in use, else 0.
   Called when a room's scenario picture is placed (place_scenario_icon_in_config, place_scenario_icon_in_summary).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. File 2 has no such byte and always answers 0.
   Not in the PAL release. */
s8 read_profile_record_byte_one_when_valid(s8 i) {
    LbEntry *e = (LbEntry *)(i * (s32)sizeof(LbEntry) + resolve_session_profile_blob_workspace());

    if (e->key >= 0) {
        return e->unk1;
    }
    return 0;
}
#endif

/* Out: label i of the downloaded scenario file (32-byte texts from byte 0xDA8 on; what each label names is not known
   yet).
   Called by the play record page (PlayRecord_FillPage) and the message box drawing (func_005511B0).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
u8 *resolve_profile_label_record(s8 i) {
    return (u8 *)resolve_session_profile_blob_workspace() + i * 32 + 0xDA8;
}

/* Out: the downloaded scenario file's setting byte at 0xD83 (a signed value; what it sets is not known yet).
   Called only by read_profile_signed_mode_byte.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. File 2 has none and answers 0.
   Not in File 1's PAL release. */
s32 read_profile_blob_signed_mode_byte(void) {
#ifdef VERSION_F2
    return 0;
#else
    return ((s8 *)resolve_session_profile_blob_workspace())[0xD83];
#endif
}

/* Out: the first byte of character i's list of picked scenario entries (12 bytes a character, in the save from byte
   0x4154): the number of entries in the list.
   Called when the character list keeps the picked character (CharList_RunTask).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
u8 read_session_selection_count(s32 i) {
    u8 *p = gSystemSave + i * 12;
    return p[0x4154];
}

/* One of the top menu's slot lists in the online work (gSystemSave + 0x4154), 12 bytes each. */
typedef struct {
    u8 unk0[2];
    u8 sel;       /* 0x2 index of the chosen entry; 0 while nothing is chosen */
    u8 list[9];   /* 0x3 */
} SlotList;
typedef struct {
    u8 unk0[0x4154];
    SlotList slots[8];
} SlotWork;
/* Out: the entry chosen in character i's list of picked scenario entries. With nothing chosen yet: 4 when the list
   has an entry, -1 when it is empty.
   Called by the character list, the top menu's four lines and the character list's rows (CharList_RunTask,
   Menu_RunFourLines, func_00542270).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 resolve_current_selection_entry(s8 i) {
    SlotList *e = &((SlotWork *)gSystemSave)->slots[i];
    u8 sel = ((SlotWork *)gSystemSave)->slots[i].sel;

    if (sel == 0) {
        if (e->list[0] != 0) {
            goto present;   /* Code note: written with a jump, as the original's code is laid out */
        }
        return -1;
    present:
        return 4;
    }
    return (s8)e->list[sel];
}

/* A session record in the profile blob (0x48 bytes): the ids that may follow, and the ids for the last step. */
typedef struct {
    u8 unk0[0x23];
    s8 n;           /* 0x23 */
    s8 ids[16];     /* 0x24 1-based */
    s8 nlast;       /* 0x34 */
    s8 last[19];    /* 0x35 1-based */
} VariantRec;

/* Picks, at random, the next scenario entry for the chosen character's list, into the shared "picked scenario entry"
   byte (D_002F88B6, which the character choice reads back):
     nothing chosen yet: the scenario number times 16 (the scenario's first entry)
     the list's last step: one of the record's "last" entries
     otherwise: one of the record's entries not chosen before (any of them when all were)
   In: blob, the records (0x48 bytes each).
   Runs when the player keeps a pick in the character choice, the character list or the room question
   (CharSelect_RunTask, CharList_RunTask, RoomSettings_AskReturn).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
/* Code note: the chosen entry's place is read from the list at each use, with no local copy, as the original
   does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Session_PickVariant(s32 blob) {
    s32 k;
    SlotList *e;
    VariantRec *rec;
    s32 n;
    s8 *ids;
    s32 i;
    s32 j;
    s8 r;
    s8 left[16];

    /* The slot list for the room's choice. */
    k = get_selected_room_field(0);
    e = &((SlotWork *)gSystemSave)->slots[k];
    if (e->sel == 0) {
        r = D_00306645[0] << 4;
    } else {
        /* The record of the entry chosen last. */
        rec = &((VariantRec *)blob)[e->list[e->sel]];
        if (e->unk0[1] - 1 <= e->sel) {
            r = rec->last[random_number(1) % rec->nlast] - 1;
        } else {
            /* Collect the record's entries not chosen before. */
            ids = rec->ids;
            n = 0;
            for (i = 0; i < rec->n; i++) {
                for (j = 0; j < e->sel; j++) {
                    if (e->list[1 + j] == ids[i] - 1) {
                        break;
                    }
                }
                if (j == e->sel) {
                    left[n++] = ids[i] - 1;
                }
            }
            if (n != 0) {
                r = left[random_number(1) % n];
            } else {
                r = ids[random_number(1) % rec->n];
            }
        }
    }
    D_002F88B6[0] = r;
}

/* Out: the first entry of character i's list of picked scenario entries (the fourth of its 12 bytes), as a signed
   value.
   Called every frame by the character list's rows (func_00542270), which show it as a count.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s8 read_first_selection_entry_signed_byte(s8 i) {
    return ((s8 *)(gSystemSave + i * 12))[0x4157];
}

void ui_draw_set_color(s16);

/* Sets the colour of the lobby's next texts to colour number kind. (The switch hands every number on unchanged.)
   Called by the message box drawing each frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void set_lobby_text_colour(s32 kind) {
    s32 colour;

    switch (kind) {
    case 0:
        colour = 0;
        break;
    case 4:
        colour = 4;
        break;
    default:
        colour = kind;
        break;
    }
    ui_draw_set_color(colour);
}

/* Sets the lobby's letter size to 20 by 20 dots.
   Called by the message box drawing each frame.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void set_text_cell_20(void) {
    set_font_glyph_sizes(0x14, 0x14);
}

/* Does nothing and answers 0: an empty hook of the on-screen keyboard.
   The on-screen keyboard calls it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 Softkey_free_0(void) {
    return 0;
}

#ifndef VERSION_F2   /* File 2's Softkey_free_1 is its own copy, in soft_keyboard_steps_f2.c */
/* Does nothing and answers 0: an empty hook of the on-screen keyboard. File 2's copy is in soft_keyboard_steps_f2.c.
   The on-screen keyboard calls it every frame.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 Softkey_free_1(void) {
    return 0;
}
#endif

/* Gets the on-screen keyboard ready: notes where the keyboard's work is (lpSKey, the keyboard code's pointer to it)
   and clears one of its marks. Runs when the online screens start (FrontEnd_Reset, FrontEnd_Setup and the network
   settings screens).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. File 2 also sets the USB keyboard's key repeat (after 20 frames, then every 4 frames) and
   empties what it has typed so far.
   Not in File 1's PAL release. */
void Lobby_InitKeyboard(void) {
    lpSKey = softkeyboard;
    lpSKey[0x3B] = 0;
#ifdef VERSION_F2
    sceUsbKbSetRepeat(0, 0x14, 4);
    sceUsbKbClearRbuf(0);
#endif
}

#define SKB(o) (*(u8 *)(lpSKey + SKO(o)))
#define SKS8(o) (*(s8 *)(lpSKey + SKO(o)))
static void sk_moji_input(u8 *);

/* The keyboard's key-repeat members (SoftKeyboard.repeatKeys and repeatWait in keyboard.h, which this file cannot
   include: its own Vec3f clashes with capcom/common_9.h's). */
typedef struct { u8 unk0[0x1C]; u32 repeatKeys; s8 repeatWait; } NetPadRepeat;

/* sk_key_repeat: soft keyboard, key repeat. Key repeat for the on-screen keyboard: a held direction or button acts
   again and again. Out: the buttons just pressed (trig); else, while they stay held, the same buttons again after 10
   frames and then every 3 frames (File 2: every 2); else 0. sk_key_repeat(0, 0) stops the repeat. Only the directions
   and the keyboard's buttons count (the button numbers in 0xF0CFF: the four directions on the pad and the stick,
   confirm, cancel and the buttons numbered 0x40, 0x80, 0x400 and 0x800). Runs every frame the on-screen keyboard reads
   the buttons (SoftKeyboard_move, sk_moji_input and others).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
u32 sk_key_repeat(u32 held, u32 trig) {
    u32 r = trig & F2_WEST(0xF0CFF, 0xF0EDF);

    /* Just pressed: act now and start the 10-frame wait. */
    if (r != 0) {
        ((NetPadRepeat *)lpSKey)->repeatKeys = r;
        ((NetPadRepeat *)lpSKey)->repeatWait = 0xA;
    } else if ((trig = held & F2_WEST(0xF0CFF, 0xF0EDF)) == 0) {
        /* Nothing held: stop the repeat. */
        r = 0;
        ((NetPadRepeat *)lpSKey)->repeatKeys = 0;
    } else {
        /* Still held: when the wait runs out, act again with the buttons still held. */
        ((NetPadRepeat *)lpSKey)->repeatWait--;
        r = 0;
        if (((NetPadRepeat *)lpSKey)->repeatWait <= 0) {
            ((NetPadRepeat *)lpSKey)->repeatWait = BY_GAME(3, 2);
            r = ((NetPadRepeat *)lpSKey)->repeatKeys &= trig;
        }
    }
    return r;
}

/* Types one key of the on-screen keyboard into the text. While the controller works the keyboard: in the symbol list
   the key goes to the symbol list's own input; otherwise to sk_moji_input (while kana is being turned into kanji, or
   while the cursor is on the letters). While a USB keyboard is used, its key is typed instead (hk_kbd_input_sub).
   In: key, the key. Runs when a key of the on-screen keyboard is pressed or a USB key is typed (SoftKeyboard_move,
   hk_kbd_input and the keys that add dakuten marks).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00209B80 (the code of sk_cmd_input; calls sk_key_repeat, sk_moji_input, hk_kbd_input_sub,
// sk_yn_kigou_func)
// Games: Both games.
// Versions: Japanese; not in File 1's PAL release.
void sk_cmd_input(u8 *key) {
    s8 m = SKS8(BY_GAME(0x30, 0x34));

    if (m == 1) {
        if (SKS8(BY_GAME(0x36, 0x3A)) != 0) {
            sk_yn_kigou_func(key);
            sk_key_repeat(0, 0);
            return;
        }
        if (SKB(BY_GAME(0x2F, 0x33)) != 0) {
            sk_moji_input(key);
            return;
        }
        if (SKB(BY_GAME(0x26, 0x2A)) == 0) {
            sk_moji_input(key);
        }
    } else {
        hk_kbd_input_sub(key);
    }
}

s32 kbd_insert(void *, char *, u16, u16);
typedef struct { u8 unk0[0xC]; char *unkC; } NetReibunText;
typedef struct { u8 unk0[0xC]; NetReibunText *unkC; } NetReibunRef;

#ifdef VERSION_F2
/* sk_reibun_input: soft keyboard, input fixed phrase.
   Types the phrase chosen in the keyboard's list of ready-made phrases into the text, at the cursor, and moves the
   cursor after it, with the confirm sound. First it accepts any kana still being converted.
   Runs when the player picks a phrase on the on-screen keyboard.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 2 only.
   Versions: Japanese. File 2 plays sound 5 and types nothing when the phrase is empty. */
void sk_reibun_input(void) {
    char text[256];
    char *src;
    s32 n;

    if (((NetReibunRef *)lpSKey)->unkC != 0) {
        cmd_kakutei_all();
        src = (char *)((NetReibunRef *)lpSKey)->unkC->unkC;
        if (src == 0) {
            request_bank12_sound_by_event(5);
        } else {
            strcpy(text, src);
            n = kbd_insert(lpSKey + 0x4C, text, *(u16 *)(lpSKey + 0x2E), *(u16 *)(lpSKey + 0x3E));
            *(u16 *)(lpSKey + 0x2E) = *(u16 *)(lpSKey + 0x2E) + n;
            lpSKey[0x2D] = (*(u8 **)lpSKey)[0x10] & 0x7F;
            request_bank12_sound_by_event(1);
        }
    }
}
#else
/* sk_reibun_input: soft keyboard, input fixed phrase ("reibun" is Japanese for example sentence).
   Types the phrase chosen in the keyboard's list of ready-made phrases into the text, at the cursor, and moves the
   cursor after it, with the confirm sound. First it accepts any kana still being converted.
   @bug: it copies the phrase without checking that there is one; File 2 checks and plays sound 5 instead.
   Runs when the player picks a phrase on the on-screen keyboard.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void sk_reibun_input(void) {
    char text[256];
    s32 n;

    if (((NetReibunRef *)lpSKey)->unkC != 0) {
        cmd_kakutei_all();
        strcpy(text, ((NetReibunRef *)lpSKey)->unkC->unkC);
        n = kbd_insert(lpSKey + 0x48, text, *(u16 *)(lpSKey + 0x2E), *(u16 *)(lpSKey + 0x3E));
        *(u16 *)(lpSKey + 0x2E) = *(u16 *)(lpSKey + 0x2E) + n;
        lpSKey[0x2D] = (*(u8 **)lpSKey)[0x10] & 0x7F;
        request_bank12_sound_by_event(1);
    }
}
#endif

/* A mark beside a list row, as a small job: shown beside every row except the one the cursor is on. On page 6 (the
   lobby list) it is also hidden for rows past the last lobby. It ends itself when the list parts are told to close.
   Runs every frame for each row of a list page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void show_unchosen_entry_marker(s8 *w) {
    s8 *page = *(s8 **)(w + 0x10);

    switch (w[4]) {
    case 0:
        /* Step 0 (first frame): some pages are drawn a little in front. It runs on into step 1. */
        w[4]++;
        switch ((u8)w[2]) {
        case 0:
        case 0xB:
        case 0x17:
        case 0x16:
        case 0x19:
            *(s32 *)(w + 0x34) = -0x1A;
            break;
        }
    case 1:
        /* Step 1, every frame: close when told to, else show or hide. */
        if (gNetMenuPartsClose[0] == 2) {
            w[4] = 2;
            w[5] = 0;
        } else if (gNetMenuPartsClose[0] == 1) {
            release_overlay_callback_record(w);
        } else {
            if (page[0] == w[3]) {
                w[1] = 0;
            } else {
                w[1] = 1;
            }
            switch ((u8)w[2]) {
            case 6:
                if (w[3] >= *(u16 *)gLobbyCount) {
                    w[1] = 0;
                }
                break;
            }
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

/* The arrows above and below a list that say more rows can be seen (the arrow's own number: 0 the up arrow, else the
   down arrow). The lobby's tables of screen pieces list it, so it runs every frame while such a list is up. Each
   frame the arrow hides itself when there is nothing more that way, and its brightness pulses (a sine wave, a smooth
   rise and fall). The list's place and length come from a different note for each list:
     8  one list of the front end's work, 5 rows shown;  6  the scrolling list of lobbies, 7 shown
     0xA, 0x11  another list of the work (with its own row count), 7 shown
     2  shown only while a mark of the work is 0 (the test on the cursor above it is overwritten)
     0x20 always shown; others by the page's cursor against the list's length
   (The lists' places in the front end's work are named in the code below by their addresses.)
   It ends itself when the list parts are told to close.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. File 2 adds lists 0x22 and 0x23, which take their place and length from a list window
   (NetF2Dialog).
   Not in File 1's PAL release. */
void ChoiceArrow_Step(NetWidget *w) {
    s8 *page = w->unk10;
    s8 last;
    s8 cur;
#ifdef VERSION_F2
    NetF2Dialog *list;
#endif
    f32 s;

    switch (w->step) {
    case 0:
        /* Step 0 (first frame): set the arrow up. It runs on into step 1. */
        w->step++;
        w->unk8 = 0x14;
        w->unk9 = 0;
        *(s8 *)&w->unkA = -1;
        w->fadeSpeed = 0;
        w->flags |= 0x80;
        /* fallthrough */
    case 1:
        /* Step 1, every frame: shown unless the list says otherwise below. */
        w->drawn = 1;
        if (gNetMenuPartsClose[0] != 0) {
            release_overlay_callback_record(w);
            break;
        }
        switch (w->channel) {
        case 8:
            if (w->index == 0) {
                if (D_0062E674[0] == 0) {
                    w->drawn = 0;
                }
            } else if (*(u16 *)D_0062DCC2 >= 5) {
                if (D_0062E674[0] == *(u16 *)D_0062DCC2 - 5) {
                    w->drawn = 0;
                }
            } else {
                w->drawn = 0;
            }
            break;
        case 6:
            if (w->index == 0) {
                if (D_0062E676[0] == 0) {
                    w->drawn = 0;
                }
            } else if (*(u16 *)gLobbyCount >= 7) {
                if (D_0062E676[0] == *(u16 *)gLobbyCount - 7) {
                    w->drawn = 0;
                }
            } else {
                w->drawn = 0;
            }
            break;
        case 0x11:
        case 0xA:
            if (w->index == 0) {
                if ((s8)D_0062EB07[0] == 0) {
                    w->drawn = 0;
                }
            } else if ((s8)D_0062EB05[0] >= 7) {
                if ((s8)D_0062EB07[0] == (s8)D_0062EB05[0] - 7) {
                    w->drawn = 0;
                }
            } else {
                w->drawn = 0;
            }
            break;
#ifdef VERSION_F2
        case 0x23:
            if (((NetF2Dialog *)w->unk10)->count < 7) {
                w->drawn = 0;
            }
            break;
        case 0x22:
            list = w->unk10;
            if (w->index == 0) {
                if (list->unk_E == 0) {
                    w->drawn = 0;
                }
            } else if (list->count >= 7) {
                if (list->unk_E == list->count - 7) {
                    w->drawn = 0;
                }
            } else {
                w->drawn = 0;
            }
            break;
#endif
        case 2:
            cur = page[0];
            last = w->unkB - 1;
            if (w->index == 0) {
                if (!cur) {
                    w->drawn = 0;
                }
            } else if (cur == last) {
                w->drawn = 0;
            }
            if ((s8)D_0062EB08[0] == 0) {
                w->drawn = 1;
            } else {
                w->drawn = 0;
            }
            break;
        case 0x20:
            break;
        case 0x21:
            w->unk30 = 0;
            /* fallthrough */
        default:
            cur = page[0];
            last = w->unkB - 1;
            if (w->index == 0) {
                if (!cur) {
                    w->drawn = 0;
                }
            } else if (cur == last) {
                w->drawn = 0;
            }
            break;
        }
        /* The pulse: an angle that turns a little each frame. unk9 set restarts it at full brightness. Two pi turns
           the angle into radians for flSin. */
        *(u16 *)&w->fadeSpeed += 0x400;
        *(u16 *)&w->fadeSpeed &= 0x7FFF;
        if (w->unk9 != 0) {
            w->fadeSpeed = 0x4000;
            w->unk9 = 0;
        }
        s = flSin(kTwoPi * (s32)*(u16 *)&w->fadeSpeed / 65536.0f);
        w->colour &= 0xFFFFFF;
        w->colour |= (u32)(255.0f * s) << 24;
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

s32 SoftKeyboard_alive_check(void);
void run_popup_menu_cursor();
/* Opens the pop-up menu when the player presses the menu button (button number 0x8000). Only when the idle-time and
   connection checks are on, the screen allows it (it notes that this frame), no pop-up is open, the on-screen
   keyboard is closed, the frames in which presses are ignored are over (eatFrames is 0), and the menu has items for
   this screen. It puts up the menu's two parts (both run by run_popup_menu_cursor) and marks the pop-up open (byte
   0x42C of the work). Runs every frame from FrontEnd_RunFrame, after the screen.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void open_popup_menu_on_button(s8 *w) {
    u8 *list = select_popup_menu_items();
    u8 *arrow;

    if (w[BY_GAME(0x456, 0x45A)] != 0 && w[BY_GAME(NFU(0x962), NF2(0x98A))] != 0 && SoftKeyboard_alive_check() == 0
        && ((NetFrontWork *)w)->eatFrames == 0
        && input_pressed(0x8000) != 0 && w[0x42C] == 0 && list[0] != 0) {
        arrow = allocate_first_free_overlay_callback();
        if (arrow != 0) {
            arrow[0] = 1;
            arrow[1] = 1;
            *(s16 *)(arrow + 0x22) = 3;
            *(void **)(arrow + 0xC) = run_popup_menu_cursor;
            *(s8 **)(arrow + 0x10) = w;
            arrow[2] = 0;
            *(s32 *)(arrow + 0x34) = -0x1A;
            arrow = allocate_first_free_overlay_callback();
            if (arrow != 0) {
                arrow[0] = 1;
                arrow[1] = 0;
                *(s16 *)(arrow + 0x22) = 4;
                *(void **)(arrow + 0xC) = run_popup_menu_cursor;
                *(s8 **)(arrow + 0x10) = w;
                arrow[2] = 1;
                *(s32 *)(arrow + 0x34) = -0x1A;
                w[0x42C] = 1;
                w[0x438] = 0;
                w[0x430] = 0;
                w[0x42F] = 0;
            }
        }
    }
}

/* Starts an action of a lobby character (File 1's 3D lobby), with its motion (by its number in the lobby's motion
   list), eased in over 15 frames: kind 0 standing (motion 0x64); 1 walking forward (0x65) and 2 walking back (0x66),
   from frame 10; 3 turning on the spot (0x65 again, from a start frame each character has in a table of eight, with
   the motion's "stay in place" switch on); 4 the quick half turn (0x85); 5 moving after a turn (0x67, from frame
   10); 6 and 7 start no motion. In: w, the character; kind, the action (the numbers
   dispatch_eight_lobby_avatar_action_modes runs).
   Called when the player's lobby character walks, shows text or stands.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void set_avatar_action(s8 *w, s32 kind) {
    w[0x54F] = kind;
    w[9] = 0;
    w[0xB] = 0;
    w[0xA] = 0;
    w[0x1F1] &= ~1;
    switch (kind) {
    case 0:
        change_avatar_anim_default((u8 *)w, 0x64);
        break;
    case 1:
        change_avatar_anim((u8 *)w, 0x65, 10.0f, 15.0f);
        break;
    case 2:
        change_avatar_anim((u8 *)w, 0x66, 10.0f, 15.0f);
        break;
    case 3:
        w[0x1F1] |= 1;
        change_avatar_anim((u8 *)w, 0x65, D_005D61A0[(u8)w[0xB98]], 15.0f);
        break;
    case 4:
        change_avatar_anim((u8 *)w, 0x85, 0.0f, 15.0f);
        break;
    case 5:
        change_avatar_anim((u8 *)w, 0x67, 10.0f, 15.0f);
        break;
    case 6:
    case 7:
        break;
    }
}

void msgbox_task_notice();
void msgbox_task_yesno();
void MessageBox_Run();
#ifdef VERSION_F2
void clear_overlay_callback_pool(void);
void ServerMessageBox_Run(s8 *w);
/* Carries out the pop-up menu item the player chose (byte 0x42D) and closes the menu:
     1 back to the lobby (screen 11)  2 member page  3 user search  4 mailbox  5, 10 a notice  6 a yes/no question
     8, 9 pages 6 and 7  11 front end screen 2  12 a message box
   A notice, question or message box keeps the pop-up marked open (byte 0x42C) until it ends.
   Runs once, when the player confirms an item (run_popup_item_if_chosen).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. File 1 opens the member page, search and mailbox through set_screen_page_1,
   reset_frontend_phases_and_set_mode_two and FrontEnd_SetMode3; File 2 through MemberPage_Open,
   UserSearch_OpenFromMenu and Mailbox_Open, and its message box is ServerMessageBox_Run. */
void run_chosen_popup_item(s8 *w) {
    w[0x42C] = 0;
    switch (w[0x42D]) {
    case 2:
        MemberPage_Open();
        clear_overlay_callback_pool();
        break;
#if !defined(NETFRONT_REGIONAL)
    case 1:
        reset_to_frontend_mode_11(w);
        break;
#endif
    case 3:
        UserSearch_OpenFromMenu(w);
        break;
    case 4:
        Mailbox_Open(w);
        break;
    case 5:
    case 10:
        w[0x42C] = 1;
        msgbox_task_notice(w);
        break;
    case 6:
        w[0x42C] = 1;
        msgbox_task_yesno(w);
        break;
    case 8:
        set_screen_page_6(w);
        break;
    case 9:
        set_screen_page_7(w);
        break;
    case 11:
        enter_screen_mode(2);
        break;
    case 12:
        w[0x42C] = 1;
        ServerMessageBox_Run(w);
        break;
    case 0:
    case 7:
        break;
    }
}
#else
/* Carries out the pop-up menu item the player chose (byte 0x42D) and closes the menu:
     1 back to the lobby (screen 11)  2 member page  3 user search  4 mailbox  5, 10 a notice  6 a yes/no question
     8, 9 pages 6 and 7  11 front end screen 2  12 a message box
   A notice, question or message box keeps the pop-up marked open (byte 0x42C) until it ends.
   Runs once, when the player confirms an item (run_popup_item_if_chosen).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. File 1 opens the member page, search and mailbox through set_screen_page_1,
   reset_frontend_phases_and_set_mode_two and FrontEnd_SetMode3; File 2 through MemberPage_Open,
   UserSearch_OpenFromMenu and Mailbox_Open, and its message box is ServerMessageBox_Run.
   Not in the PAL release. */
void run_chosen_popup_item(s8 *w) {
    w[0x42C] = 0;
    switch (w[0x42D]) {
    case 2:
        set_screen_page_1(w);
        break;
    case 1:
        reset_to_frontend_mode_11(w);
        break;
    case 3:
        reset_frontend_phases_and_set_mode_two(w);
        break;
#ifndef VERSION_F1_US   /* the US menu has no such item */
    case 4:
        FrontEnd_SetMode3(w);
        break;
#endif
    case 5:
    case 10:
        w[0x42C] = 1;
        msgbox_task_notice(w);
        break;
    case 6:
        w[0x42C] = 1;
        msgbox_task_yesno(w);
        break;
    case 8:
        set_screen_page_6(w);
        break;
    case 9:
        set_screen_page_7(w);
        break;
    case 11:
        enter_screen_mode(2);
        break;
    case 12:
        w[0x42C] = 1;
        MessageBox_Run(w);
        break;
    case 0:
    case 7:
        break;
    }
}
#endif

/* A notice opened from the pop-up menu: message 0x1F (item 5) or message 0x8A (item 10). After 8 frames (about a
   quarter of a second), cancel or the menu button (0x8010 is cancel 0x10 plus the menu button 0x8000; only one of
   them works on a USB keyboard, see input_pressed) closes it with the back sound, and 8 frames later the pop-up is
   done.
   Runs every frame while the notice is up (run_chosen_popup_item starts it).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void msgbox_task_notice(s8 *w) {
    switch (w[0x430]) {
    case 0:
        /* Step 0: put up the message. */
        w[0x430]++;
        w[0x431] = 8;
        if (w[0x42D] == 5) {
            create_predefined_modal_text_callback(0x1F);
        } else {
            create_predefined_modal_text_callback(-0x76);
        }
        break;
    case 1:
        /* Step 1: wait 8 frames. */
        w[0x431]--;
        if (w[0x431] < 0) {
            w[0x430]++;
        }
        break;
    case 2:
        /* Step 2: a button closes it. */
        if (input_pressed(0x8010) != 0) {
            w[0x430]++;
            w[0x431] = 8;
            request_modal_close_by_id_or_all_marker(0x4C);
            request_bank12_sound_by_event(2);
        }
        break;
    case 3:
        /* Step 3: 8 frames later, done. */
        w[0x431]--;
        if (w[0x431] < 0) {
            clear_task_busy_flag((u8 *)w);
        }
        break;
    }
}

/* One of a box's two answer cursors, as a small job (made by create_two_modal_choice_cursor_callbacks). Each frame
   it moves to the answer the box's cursor is on (each answer's place from a small table). The second cursor (its
   "second" mark set) is a green shine that slides along. It ends itself when its box closes. Runs every frame while
   a yes/no box is up.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void update_modal_choice_cursor(s8 *w) {
    s8 *page = *(s8 **)(w + 0x10);

    if (Widget_ChannelMatches((u8 *)w) != 0) {
        release_overlay_callback_record(w);
        return;
    }
    switch (w[4]) {
    case 0:
        /* Step 0 (first frame): the second cursor gets its green shine. It runs on into steps 1 and 2. */
        w[4]++;
        if ((u8)w[0x38] != 0) {
            *(u16 *)(w + 0x24) |= 0x400;
            *(s32 *)(w + 0x2C) = 0xFF00FF00;
            *(s16 *)(w + 0x3A) = 1;
        }
    case 1:
        w[4]++;
        w[1] = 1;
    case 2:
        /* Step 2, every frame: follow the box's cursor. */
        *(s16 *)(w + 0x26) = D_005DF1A0[w[3]][page[0]];
        *(s16 *)(w + 0x28) = 0x112;
        if ((u8)w[0x38] != 0) {
            *(s16 *)(w + 0x42) = 0;
            *(s16 *)(w + 0x44) = 0x40;
            *(s16 *)(w + 0x46) = 0x40;
            *(s16 *)(w + 0x40) = *(s16 *)(w + 0x40) - *(s16 *)(w + 0x3A);
            *(s16 *)(w + 0x40) &= 0x3F;
        }
        if (D_0062E670[0] != 0) {
            release_overlay_callback_record(w);
        }
        break;
    }
}

/* Out: the lowest level, from 0 to 3, that the n members reach: each member's value picked by mode is held against
   three limits (in limits at 0xD80, File 2 at 0x258), and its level is how many limits it reaches. In: w, the first
   member's record (0x3A8 bytes each).
   The levels sort the members by a value of their play records against the game's three limits (what the values
   and limits stand for is not known yet).
   Called when the game reads the match information before a game (TakeMatchInfo, reread_match_info).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s8 classify_member_field(u8 *w, u8 *limits, s8 n, s8 mode) {
    u8 slot[US_F1(0xD4, 0xD0)];
    s8 least = 3;
    s32 i = 0;
    u16 *limit;
    s8 count;
    s32 j;

    limit = (u16 *)(slot + 0x3C) + mode % 16;
    for (; i < n; w += US_F1(0x3B0, 0x3A8), i++) {
        memset(slot, 0, US_F1(0xD4, 0xD0));
        memcpy(slot, w + US_F1(0x2A4, 0x29C), US_F1(0xD4, 0xD0));
        count = 0;
        for (j = 0; j < 3; j++) {
            if (((s8 *)limits)[j + BY_GAME(0xD80, F2_WEST(0x258, 0x12E8))] <= *limit) {
                count = j + 1;
            }
        }
        if (least > count) {
            least = count;
        }
    }
    return least;
}

/* Draws the pop-up menu: its items, the one under the menu's cursor highlighted, and two lines of help for item n at
   the bottom.
   Runs every frame while the pop-up menu is open (run_popup_menu_cursor).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_popup_menu_and_help(u8 n) {
    s32 i;
    u8 *list;
    s32 item;

    ui_draw_set_size(0x12);
    ui_draw_set_color(0);
    list = select_popup_menu_items();
    for (i = 0; i < list[0]; i++) {
        item = list[1 + i];
        if (D_0062E65F[0] == i) {
            ui_draw_set_color(0xF);
        } else {
            ui_draw_set_color(0);
        }
        draw_lobby_text(0x68, D_005D6320[i], 2, D_005DDFF0[item]);
    }
    ui_draw_set_color(0x15);
    item = list[1 + n];
    draw_lobby_text(0x68, 0x150, 2, D_005DE030[item][0]);
    draw_lobby_text(0x68, 0x166, 2, D_005DE030[item][1]);
}

typedef struct {
    s8 *start;      /* 0x0 */
    u32 flags;      /* 0x4 */
    u8 color;       /* 0x8 */
    u8 size;        /* 0x9 */
    u8 lines;       /* 0xA */
    u8 len;         /* 0xB */
} NetTextSeg;
extern NetTextSeg D_0064AD00[];
void read_markup_tags(NetTextSeg *);

/* Cuts the next part of a tagged text into pieces (segments) for draw_text_segments, at most 30. A tag is a code in
   the text, like the tags of a web page (<BR> for a new line), that changes size, colour or place. Each piece is a
   run of text with the tags before it. A backslash (\) starts a new piece. It stops at a tag that ends a line or the
   text (tag 4 BR, 8 END or 9 LF, by their numbers in the tag list), and notes the end of the text
   (gNetTextDraw.end). Out: the place after the last piece.
   Runs every frame for each line of a tagged text the lobby draws (draw_tagged_text_default_font,
   draw_tagged_text_sized).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 split_text_into_segments(void) {
    NetTextSeg *seg;
    NetTextSeg *last;
    u8 n;
    u8 st;
    s8 ch;

    memset(D_0064AD00, 0, 0x258);
    gNetTextDraw.count = 0;
    seg = D_0064AD00;
    last = D_0064AD00;
    gNetTextDraw.unk22[0] = 0;
    n = 0;
    while (gNetTextDraw.unk22[0] != 4 && gNetTextDraw.unk22[0] != 8 && gNetTextDraw.unk22[0] != 9) {
        for (;;) {
        if (n > 30) {
            gNetTextDraw.end = 1;
            return (s32)seg;
        }
        ch = *gNetTextDraw.text;
        /* A one-byte character: the end of the text, a tag, or a letter. */
        if (!IsSjisLead((s8)*gNetTextDraw.text)) {
            if (ch == 0) {
                gNetTextDraw.end = 1;
                return (s32)seg;
            }
            gNetTextDraw.unk22[0] = 0;
            read_markup_tags(seg);
            st = gNetTextDraw.unk22[0];
            if (st == 0) {
                gNetTextDraw.count += 1;
                if ((s8)*gNetTextDraw.text == 0x5C) {
                    gNetTextDraw.text += 1;
                    seg->flags = 1;
                    n++;
                    last = seg;
                    seg->start = (s8 *)gNetTextDraw.text;
                    seg->len = 1;
                    seg++;
                } else {
                    /* A two-byte Japanese character joins the current piece. */
                    gNetTextDraw.text += 1;
                    last->len += 1;
                }
            } else if (st == 8 || st == 4 || st == 9) {
                if (gNetTextDraw.end != 2 && st == 8) {
                    gNetTextDraw.end = 1;
                }
                return (s32)seg;
            } else {
                if ((s8)*gNetTextDraw.text == 0x5C) {
                    gNetTextDraw.text += 1;
                    seg->len = 1;
                    gNetTextDraw.count += 1;
                } else {
                    seg->len = 0;
                }
                seg->start = (s8 *)gNetTextDraw.text;
                n++;
                last = seg;
                seg++;
            }
            continue;
        } else {
            if (gNetTextDraw.unk20 == 2) {
                gNetTextDraw.unk20 = 1;
                last = seg;
                seg->flags = 1;
                seg->start = (s8 *)gNetTextDraw.text;
                seg->len = 0;
                seg++;
            }
            gNetTextDraw.text += 2;
            last->len += 2;
            gNetTextDraw.count += 2;
        }
        }
    }
    return (s32)seg;
}

/* Draws the pieces split_text_into_segments made, each after its tags: line breaks, line feeds, size, colour, and
   the line's alignment (5 centred, 6 left, 7 right, in a box 396 dots wide). Nothing is drawn once the text has
   ended (end 2). In: n, unused; sizeArg, a letter size (0: the tags' size); lineArg, a line height (0: the size's
   own).
   Runs every frame for each line of a tagged text, right after split_text_into_segments.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_text_segments(s32 n, f32 sizeArg, f32 lineArg) {
    NetTextSeg *seg;
    s32 i;
    s32 bit;
    u32 flags;
    s32 size;

    if (gNetTextDraw.end != 2) {
        size = sizeArg;
        seg = D_0064AD00;
        for (i = 0; i < 30; seg++, i++) {
            if (seg->len == 0 && seg->flags == 0) {
                break;
            }
            /* Act on each of the piece's tags, one bit at a time. */
            flags = seg->flags;
            for (bit = 0; bit < 16; bit++) {
                if (seg->flags & 2) {
                    gNetTextDraw.unk18 = seg->size;
                }
                if (flags & 1) {
                    flags >>= 1;
                    switch (bit) {
                    case -1:
                        break;
                    case 0:
                        switch (gNetTextDraw.unk26) {
                        case 5:
                            gNetTextDraw.x = gNetTextDraw.curX + (198.0f
                                    - (f32)((s32)((u32)gNetTextDraw.count >> 1) * 10) * D_005DE570[gNetTextDraw.unk18]);
                            break;
                        case 6:
                            gNetTextDraw.x = gNetTextDraw.curX;
                            break;
                        case 7:
                            gNetTextDraw.x = gNetTextDraw.curX + (396.0f
                                    - gNetTextDraw.count * (20.0f * D_005DE570[gNetTextDraw.unk18] / 2.0f));
                            break;
                        }
                        break;
                    case 3:
                        gNetTextDraw.x = gNetTextDraw.curX;
                        if (!lineArg) {
                            gNetTextDraw.y += 24.0f * D_005DE570[gNetTextDraw.unk18];
                        } else {
                            gNetTextDraw.y += lineArg;
                        }
                        break;
                    case 4:
                        gNetTextDraw.unk26 = 5;
                        gNetTextDraw.x = gNetTextDraw.curX + (198.0f
                                - 10.0f * (s32)((u32)gNetTextDraw.count >> 1) * D_005DE570[gNetTextDraw.unk18]);
                        break;
                    case 5:
                        gNetTextDraw.unk26 = 6;
                        gNetTextDraw.x = gNetTextDraw.curX;
                        break;
                    case 6:
                        gNetTextDraw.unk26 = 7;
                        gNetTextDraw.x = gNetTextDraw.curX + (396.0f
                                - gNetTextDraw.count * (20.0f * D_005DE570[gNetTextDraw.unk18] / 2.0f));
                        break;
                    case 7:
                        return;
                    case 1:
                        gNetTextDraw.unk18 = seg->size;
                        break;
                    case 2:
                    case 9:
                        ui_draw_set_color(D_005DE560[seg->color]);
                        break;
                    case 8:
                        gNetTextDraw.x = gNetTextDraw.curX;
                        gNetTextDraw.y += seg->lines * (24.0f * D_005DE570[gNetTextDraw.unk18]);
                        break;
                    }
                } else {
                    flags >>= 1;
                    if (flags == 0) {
                        break;
                    }
                }
            }
            /* Then draw the piece's text and move along by its width. */
            if (seg->len != 0 && seg->start != 0) {
                memset(D_0064AA00, 0, 0x300);
                memcpy(D_0064AA00, seg->start, seg->len);
                D_0064AA00[seg->len] = 0;
                if (!sizeArg) {
                    ui_draw_set_size(20.0f * D_005DE570[gNetTextDraw.unk18]);
                } else {
                    ui_draw_set_size(size);
                }
                draw_lobby_text(gNetTextDraw.x, gNetTextDraw.y, gNetTextDraw.unk8, D_0064AA00);
                gNetTextDraw.x += seg->len * (20.0f * D_005DE570[gNetTextDraw.unk18] / 2.0f);
            }
        }
    }
}

#ifndef VERSION_F2
/* The items of the plaza's menu while it is in step 5.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
u8 D_005D62E8[11] = { 7, 3, 5, 10, 12, 11, 6, 7, 7, 7, 7 };

/* The numbers 1, 1 and 2 as text. No code uses this list.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
char *D_005DF188[3] = { D_005F2AF8, D_005F2AF8, D_005F2B00 };
#endif

/* A text this file uses.
   Games: File 2 only.
   Versions: Japanese. */
#ifdef VERSION_F2
char f2_D_005F1268[] = "%s %s";
#endif
