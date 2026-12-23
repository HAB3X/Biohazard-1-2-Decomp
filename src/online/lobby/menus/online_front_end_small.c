/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > menus > online_front_end_small.c */
/* NETWK.BIN: short functions of the online front end. */
#include "common.h"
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
/* File 1 JP/US only. */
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
typedef struct { char from[8]; char x[0x14]; char msg[0x100]; u8 a, b, c, d; } ChatMsg;
void cnLBS_Get_ChatMessage(ChatMsg *);

void cnLBS_Get_RecvMessage(void *, void *, void *);
s32 Lobby_ReadPlazaJoinedUsers(u16, void *);
s32 Lobby_ReadLobbyJoinedUsers(u16, void *);
s32 Lobby_ReadRoomName(u16, void *);
s32 Lobby_ReadRoomJoinedUsers(u16, void *);

void cnLBS_Get_MatchEntryJoinUser(u16, void *, void *);
typedef struct { s32 kind; s32 val; } ChatBinHead;
typedef struct { u8 head[8]; ChatBinHead h; u8 rest[0x300]; } ChatBin;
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
typedef struct { s8 end; s8 size; s8 color; s8 c; s16 x; s16 y; void *ptr; } DrawItem;
typedef struct { u8 pad0; s8 unk1; s8 unk2; char name[0x41]; s32 key; } LbEntry;

/* Clears the lobby's small record and its counter.
   File 1 JP/US + File 2 only. */
void LobbyRecord_Clear(void) {
    memset(gLobbyRecord, 0, BY_GAME(0x9C, 0xA4));
    D_0023C290 = 0;
}

typedef struct {
    s8 unk0;
    u8 pad1[0x33];
    u8 *unk34;      /* 0x34 model; its +0x820 is the matrix block */
    u8 pad38[0x18];
    u8 unk50[0x64]; /* 0x50 */
    f32 unkB4[3];   /* 0xB4 scale */
} LbPlayerView;

/* Sets the lobby screen mode (gLobbyScreen, the one Lobby_RunFrame switches on) to 4 and clears gLobbyScreenStep.
   File 1 JP/US + File 2 only. */
void enter_lobby_screen_mode_4(void) {
    gLobbyScreenStep[0] = 0;
    gLobbyScreen[0] = 4;
}

void invoke_overlay_callbacks(void);

/* Connects to the lobby server, one step a frame: resets the connection, then polls it. On a failure it clears the
   overlay callbacks and arms screen state 1 mode 7; once connected it clears the four lobby screen bytes (mode, step
   and the two after them). Runs the overlay callbacks every frame.
   File 1 JP/US only. */
void LobbyServer_ConnectStep(void) {
    s8 *w = gNetFront;
    s32 r;

    switch (gLobbyScreenStep[0]) {
    case 0:
        LobbyConnect_Reset();
        w[0x41B]++;
        break;
    case 1:
        r = poll_lobby_connect();
        if (r < 0) {
            clear_overlay_callback_pool();
            arm_screen_state1_mode7();
        } else if (r != 0) {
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
    invoke_overlay_callbacks();
}

void FrontEnd_ClearFade(void);
void init_lobby_avatar_workspace(void);
void draw_overlay_pool_and_avatars(void);
void Lobby_InitKeyboard(void);
void FriendBuffer_Clear(void);

/* Resets the lobby front end: clears its work area and the options byte, sets up the avatar workspace, overlay
   pool, loading picture, session state and keyboard, and registers the overlay drawing callback.
   File 1 JP/US only. */
void FrontEnd_Reset(void) {
    *(u8 *)&gOptions = 0;
    memset(gNetFront, 0, 0xB8B4);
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
    func_0059A980();
    FriendBuffer_Clear();
    cpn_GetCNData();
    AccountScreens_Restart();
}

/* Calls FrontEnd_RunFrame.
   File 1 JP/US only. */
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

/* The online front end's frame: waits on the network (FrontEnd_WaitTimers), runs the screen's task (w->unk0) or,
   while a dialog is up (unk42C), the dialog's, and counts down the message timer.
   File 1 JP/US + File 2 only. */
void FrontEnd_RunFrame(void) {
    NetFrontWork *w = (NetFrontWork *)gNetFront;

    if (cnLBS_RecvData(gConnSocket[0]) != 0) {
        w->unk53C = 0xE10;
    }
    if (FrontEnd_WaitTimers(w) == 0) {
        LobbyTimers_CountDown(w);
#ifdef VERSION_F2
        tick_minute_flag((u8 *)w);
        FriendTimers_CountDown();
#endif
        if (w->eatFrames != 0) {
            w->eatFrames--;
        }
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
                invoke_overlay_callbacks();
#ifndef VERSION_F2
                update_camera();
#endif
                open_popup_menu_on_button(w);
            } else {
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
        if (w->unk982 != 0) {
            w->unk982--;
            if (w->unk982 == 0) {
                w->unk981 = 0;
            }
        }
        w->unk420++;
    }
}

/* Marks the screen object as reset (first byte 1, two fields cleared) and closes the soft keyboard.
   File 1 JP/US + File 2 only. */
void reset_screen_object_and_close_keyboard(u8 *o) {
    o[0] = 1;
    o[0xE] = 0;
    o[0xF] = 0;
    SoftKeyboard_exit();
}

/* Calls FrontEnd_RunFirstStep with the same work area.
   File 1 JP/US only. */
void FrontEnd_RunFirstStepTask(u8 *o) {
    FrontEnd_RunFirstStep(o);
}

/* Calls TopMenu_RunStep.
   File 1 JP/US only. */
void TopMenu_RunStepTask(void) {
    TopMenu_RunStep();
}

/* Runs the first step of the lobby front end (the other steps do nothing here): the enter-levels step in File 2,
   PlazaList_RunTask in File 1.
   File 1 JP/US + File 2 only. */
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
/* The plaza list's task: clears the plaza info, asks for the list (PlazaList_OnAnswer) and then enters the plaza the
   floor order gives (FrontEnd_TakeStartAnswer).
   File 1 JP/US only. */
void PlazaList_RunTask(NetFrontWork *w) {
    s32 i;

    switch (w->step2) {
    case 0:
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
        start_request_timeout();
        w->awaitedRequest = 3;
        Lbs_StartPlazaBurst(0, 3, PlazaList_OnAnswer);
        w->step2++;
        break;
    case 2:
        wait_request_or_leave();
        break;
    case 3:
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
        wait_request_or_leave();
        break;
    }
}

/* The answer to the plaza list request: when the front end still waits for it (request 3) and it did not fail with
   2, a 0 fills each plaza's entry (its number, status and joined users) and goes on to step 3; any other answer
   goes on to step 3 too, with the server's message.
   File 1 JP/US only. */
void PlazaList_OnAnswer(NetResult res) {
    s32 i;

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 3 && res.val != 2) {
        if (res.val == 0) {
            Cnet_GetPlazaCount(gPlazaCount);
            for (i = 0; i < gPlazaCount[0]; i++) {
                u8 *e = gPlazaList + i * 0x15C;

                *(u16 *)e = i + 1;
                cnLBS_Get_PlazaStatus(i + 1, e + 0xE);
                Lobby_ReadPlazaJoinedUsers(i + 1, e + 2);
            }
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep2[0] = 3;
            gNetFrontStep3[0] = 0;
        } else {
            gNetFrontStep2[0] = 3;
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* On the answer to awaited lobby request 1: clears the request; on result 0 starts the front end and fades in,
   otherwise resets the three step counters.
   File 1 JP/US only. */
void FrontEnd_TakeStartAnswer(NetResult res) {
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
            gNetFrontStep2[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
            gNetFrontSubStep[0] = 0;
        }
    }
}

/* Makes the screen object o a kind-7 screen and clears its step counters.
   File 1 JP/US only. */
void Screen_ObjInitKind7(u8 *o) {
    o[0] = 7;
    o[1] = 0;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

/* Returns the front end to its screen 11.
   File 1 JP/US only. */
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

/* The personal data screen: saves a copy of the data, runs its steps (LobbyPage_RunBrowserStep) and, if the data
   changed, sends it to the server; then shows message 0x14 for up to 300 frames.
   File 1 JP/US + File 2 only. */
void PersonalData_Run(NetFrontWork *w) {
    w->unk964 = 1;
    switch (w->step) {
    case 0:
        w->step++;
        fade_screen_out(0, 0xA);
        configure_stream_channel_level_ramp(0, 0, 8);
        break;
    case 1:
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
        w->step++;
        clear_overlay_callback_pool();
        w->countdown = 0;
        create_modal_for_tagged_text(0x14, w->unk5C8);
        fade_screen_in(0, 0xA);
        break;
    case 6:
        if (w->countdown++ >= 0x12C || (w->countdown >= 0x1E && input_pressed(0x30) != 0)) {
            w->step++;
            fade_screen_out(0, 0xA);
        }
        break;
    case 7:
        if (is_fade_idle() != 0) {
            w->step++;
            clear_overlay_callback_pool();
        }
        break;
    case 8:
#ifdef VERSION_F2
        PlazaScreen_Open();
#else
        return_to_front_end_mode_11();
#endif
        break;
    }
}

/* Answer to a lobby request: on success jumps to step 8; otherwise moves one step on and fetches the server's
   message.
   File 1 JP/US + File 2 only. */
void FrontEnd_OnAnswerStep8(CNET_RES res) {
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
/* Runs the step byte 0x963 of o selects.
   File 1 JP/US + File 2 only. */
int LobbyPage_RunBrowserStep(u8 *o) {
    switch (*(s8 *)(o + BY_GAME(0x963, 0x98B))) {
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

/* Moves the lobby page on to its next step, clears one of its flags, sets another and returns 0.
   File 1 JP/US + File 2 only. */
s32 LobbyPage_BrowserBegin(u8 *w) {
    ((s8 *)w)[BY_GAME(0x963, 0x98B)]++;
    w[BY_GAME(0x456, 0x45A)] = 0;
    gBrowserLeaving = 0;
    w[BY_GAME(0x449, 0x44D)] = 1;
    return 0;
}

/* Clears the overlay pool, calls Movie_EndAndLoadFont, stops the music and moves the lobby page on one step; returns 0.
   File 1 JP/US + File 2 only. */
s32 LobbyPage_BrowserPrepare(u8 *w) {
    clear_overlay_callback_pool();
    Movie_EndAndLoadFont();
    stop_music();
#ifdef VERSION_F2
    ((s8 *)w)[0x447] = 0;
#endif
    ((s8 *)w)[BY_GAME(0x963, 0x98B)]++;
    return 0;
}

/* Moves the screen on a step, starts a screen fade and opens the in-game browser.
   File 1 JP/US + File 2 only. */
s32 start_browser_from_front_end(u8 *w) {
    ((s8 *)w)[BY_GAME(0x963, 0x98B)]++;
    gBrowserTopMode = 0;
    FlushCache(0);
    Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
    Browser_Start(1);
    fade_screen_in(0, 0xA);
    return 0;
}

/* Moves the screen on one step once no screen fade is running.
   File 1 JP/US + File 2 only. */
s32 wait_for_fade_then_advance(u8 *w) {
    if (is_fade_idle() == 0) {
        return 0;
    }
    ((s8 *)w)[BY_GAME(0x963, 0x98B)]++;
    return 0;
}

#ifdef VERSION_F2
/* Runs the browser page one frame; on a result of 0 it waits, on 1 or -1 it resets the screen graphics and moves
   on, on any other result it first asks for the lobby page to reload. Returns 0.
   File 2 only. */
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
/* Runs the browser page one frame; on a result of 0 it waits, on 1 or -1 it resets the screen graphics and moves
   on, on any other result it first asks for the lobby page to reload. Returns 0.
   File 1 JP/US only. */
s32 LobbyPage_RunBrowserFrame(NetFrontWork *w) {
    switch (Browser_RunFrame()) {
    case 0:
        break;
    case 1:
    case -1:
        close_browser_and_restore_font();
        set_active_font_render_flag(1);
        w->unk963++;
        break;
    }
    return 0;
}
#endif

/* Moves the front end screen on one step.
   File 1 JP/US + File 2 only. */
s32 advance_screen_step(u8 *w) {
    ((s8 *)w)[BY_GAME(0x963, 0x98B)]++;
    return 0;
}

/* Clears three lobby flags, loads the lobby dictionary into the workspace and hands it (or 0, 0 when it did not
   load) to AskRom_SetDictionary; returns 1.
   File 1 JP/US + File 2 only. */
s32 func_00541210(u8 *w) {
    s32 r;

    w[BY_GAME(0x963, 0x98B)] = 0;
    w[BY_GAME(0x456, 0x45A)] = 1;
    w[BY_GAME(0x449, 0x44D)] = 0;
    r = load_lobby_dictionary_into_workspace();
    if (r != 0) {
        AskRom_SetDictionary(gScreenWorkMem[0] + BY_GAME(0x47640, 0x32100), r);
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
/* Runs the step byte 0xe of o selects.
   File 1 JP/US only. */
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

/* Moves the front end on to its next step, or straight to step 7 when byte 0x439 is set, and zeroes the two sub-
   steps.
   File 1 JP/US only. */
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

/* The front end's top menu: step 0 opens its four-entry list (at 0x8D0); step 1 waits for FrontEnd_RunSubMenu and
   goes to screen 2 or 6, FrontEnd_GoToScreen10 or Screen_ObjInitKind7 by the entry chosen (0x8D6).
   File 1 JP/US only. */
void TopMenu_Run(u8 *w) {
    switch ((s8)w[0xF]) {
    case 0:
        clear_overlay_callback_pool();
        memset(w + 0x8D0, 0, 0x20);
        ((s8 *)w)[0xF]++;
        FourLine_BuildWidgets(w);
        Caption_Spawn(3, 1, w + 0x8D6);
        enable_special_black_overlay_pass();
        w[0x456] = 1;
        w[0x450] = 1;
        FrontEnd_ClearFade();
        fade_screen_in(0, 1);
        break;
    case 1:
        if (FrontEnd_RunSubMenu(w) == 1) {
            switch ((s8)w[0x8D6]) {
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
            case 2:
                FrontEnd_GoToScreen10(w);
                break;
            case 3:
                w[0x456] = 0;
                Screen_ObjInitKind7(w);
                break;
            }
        }
        break;
    }
}

/* Lobby screen step: fades the screen out with the sound, then after 16 frames goes to step 3 and clears the sound
   channels and overlays.
   File 1 JP/US only. */
void TopMenu_FadeToCharSelect(NetFrontWork *w) {
    switch (w->step2) {
    case 0:
        fade_screen_out(0, 0xA);
        configure_stream_channel_level_ramp(0, 0, 8);
        w->step2++;
        w->countdown = 0x10;
        break;
    case 1:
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

/* A front end screen's task: opens CharSelect_Step's dialog; when it is accepted, remembers the room's settings and
   goes on through func_005D4A70's, when refused, leaves for screen 1.
   File 1 JP/US only. */
void CharSelect_RunTask(NetFrontWork *w) {
    s32 r;

    switch (w->step2) {
    case 0:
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
        r = CharSelect_Step();
        if (r != 0) {
            if (r < 0) {
                w->step2 = 5;
                w->step3 = 0;
                w->countdown = 8;
            } else {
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
        load_named_assets_pair();
        select_lobby_song((u8 *)w, w->unk6);
        w->step = 4;
        w->step2 = 0;
        break;
    case 5:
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
/* A front end screen's task: fades out, lists the entries resolve_current_selection_entry finds among the eight
   (leaving when there is none), lets the player pick one or cancel, keeps the pick as the boot information's
   character with its saved choice, then runs the opening pictures and goes on to step 4.
   File 1 JP/US only. */
void CharList_RunTask(NetFrontWork *w) {
    s32 i;

    switch (w->step2) {
    case 0:
        switch (w->step3) {
        case 0:
            w->step3++;
            w->countdown = 10;
            fade_screen_out(0, 10);
            break;
        case 1:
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
            if (--w->countdown < 0) {
                w->step2++;
                w->step3 = 0;
            }
            break;
        }
        break;
    case 2:
        w->unk962 = 1;
        if (input_pressed(0x20) != 0) {
            w->step2 = 3;
            request_bank12_sound_by_event(1);
            w->unk962 = 0;
            fade_screen_out(0, 10);
            w->countdown = 10;
            configure_stream_channel_level_ramp(0, 0, 8);
        } else if (input_pressed(0x10) != 0) {
            w->step2 = 4;
            request_bank12_sound_by_event(2);
            w->unk962 = 0;
            fade_screen_out(0, 10);
        } else {
            cursor_nav_byte(&((NetListedView *)w)->cur, (u8)(w->picks - 1), 2);
        }
        break;
    case 3:
        if (--w->countdown < 0) {
            w->step2 = 5;
            clear_overlay_callback_pool();
            Movie_EndAndLoadFont();
            w->unkC = D_002F88B8[0] = w->pick[((NetListedView *)w)->cur];
            w->unk8 = D_002F88BC[0] = read_session_selection_count(w->unkC);
            w->unk9 = 0;
            Session_PickVariant(resolve_session_profile_blob_workspace());
            w->unk6 = D_002F88B6[0];
            D_002F88B6[0] = LobbyDialog_GetGrow();
            D_002F88B3[0] = func_0034B0C0(LobbyDialog_GetGrow());
        }
        break;
    case 4:
        if (--w->countdown < 0) {
            w->step = 0;
            w->step2 = 0;
            clear_overlay_callback_pool();
            Movie_PlaySmallLoop();
        }
        break;
    case 5:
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
        w->step = 4;
        w->step2 = 0;
        load_named_assets_pair();
        select_lobby_song((u8 *)w, w->unk6);
        break;
    }
}
#endif

/* A front end screen's task: asks yes or no (message -0x61); yes goes back to the room's settings and on through
   func_005D4A70, no and cancel leave for the first screen.
   File 1 JP/US only. */
void RoomSettings_AskReturn(NetFrontWork *w) {
    switch (w->step2) {
    case 0:
        Movie_PlaySmallLoop();
        stop_music();
        w->step2++;
        w->unk43C = 0;
        create_modal_with_choice_cursor(-0x61, &w->unk43C);
        w->unk456 = 1;
        break;
    case 1:
        if (input_pressed(0xC000C) != 0) {
            request_bank12_sound_by_event(0);
            w->unk43C ^= 1;
        } else if (input_pressed(0x20) != 0) {
            request_bank12_sound_by_event(1);
            if (w->unk43C == 0) {
                w->step2 = 2;
                fade_screen_out(0, 1);
            } else {
                w->step2 = 3;
            }
        } else if (input_pressed(0x10) != 0) {
            w->step2 = 3;
            request_bank12_sound_by_event(2);
        }
        break;
    case 2:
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
        w->unk439 = 0;
        w->step = 0;
        w->step2 = 0;
        w->step3 = 0;
        break;
    case 4:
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
        load_named_assets_pair();
        select_lobby_song((u8 *)w, w->unk6);
        w->step = 4;
        w->step2 = 0;
        break;
    }
}

/* Runs the sub-menu at offset 0x8D0 of the work area, or returns -1 when that sub-menu's first byte is set.
   File 1 JP/US only. */
s32 FrontEnd_RunSubMenu(u8 *w) {
    if (((s8 *)w)[0x8D0] != 0) {
        return -1;
    }
    return Menu_RunFourLines(w, w + 0x8D0);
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

/* A four-line menu: moves its cursor and, on confirm, accepts the line (line 1 only when one of the eight selection
   entries is set, else the refusal sound), then returns 1 two frames later.
   File 1 JP/US only. */
s32 Menu_RunFourLines(u8 *w, NetTopList *m) {
    switch (m->step) {
    case 0:
        w[0x962] = 1;
        if (cursor_nav_byte((u8 *)&m->cursor, 3, 2) == 0) {
            if (input_pressed(0x20) != 0) {
                s32 i;
                s32 ok = 1;

                if (m->cursor == 1) {
                    ok = 0;
                    for (i = 0; i < 8; i++) {
                        if ((s8)resolve_current_selection_entry(i) >= 0) {
                            ok = 1;
                        }
                    }
                }
                if (!ok) {
                    request_bank12_sound_by_event(5);
                } else {
                    m->step++;
                    m->wait = 2;
                    w[0x962] = 0;
                    request_bank12_sound_by_event(1);
                }
            } else {
                input_pressed(0x10);
            }
        }
        break;
    case 1:
        if (--m->wait < 0) {
            return 1;
        }
        break;
    }
    return 0;
}

void TopMenu_DrawEntries(void);
void BlinkMark_Update();

/* The four-line screen's widgets: for each line its mark (type 0x11) and two blinking marks (0x10, 0x19) over
   w->unk8D0, then the frame and its task. Gives up when the widgets run out.
   File 1 JP/US only. */
void FourLine_BuildWidgets(u8 *w) {
    NetWidget *o;
    s32 i;

    for (i = 0; i < 4; i++) {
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
    for (i = 0; i < 4; i++) {
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = 0x10;
        o->unk3 = i;
        o->x = 0xC0;
        o->y = D_0023B3F0[i];
        o->unk10 = ((NetFrontWork *)w)->unk8D0;
        o->task = (void *)BlinkMark_Update;
        o->channel = 1;
    }
    for (i = 0; i < 4; i++) {
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = 0x19;
        o->unk3 = i;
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
    o->pic = 5;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 0;
    o->task = (void *)TopMenu_DrawEntries;
}

/* Draws the four menu entries in the big font, the selected one (the number at offset 0x8D6) in colour 0xF and the
   rest in colour 0.
   File 1 JP/US only. */
void TopMenu_DrawEntries(void) {
    s32 i;
    s8 *w = gNetFront;

    ui_draw_set_size(0x18);
    for (i = 0; i < 4; i++) {
        if (i == w[0x8D6]) {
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

/* A blinking mark's record: the first frame sets its colour and flags, then each frame scrolls its pattern; the mark
   shows (unk1) while its owner's chosen line (unk10->unk6) is the mark's line (unk3).
   File 1 JP/US only. */
void BlinkMark_Update(NetBlinkMark *m) {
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
    if (m->unk10->unk6 == m->unk3) {
        m->unk1 = 1;
    } else {
        m->unk1 = 0;
    }
}

/* Creates the widgets of the sub-menu table (each pointing at the sub-menu at offset 0x8D0) and then widget set
   0x21, and turns on the black overlay pass.
   File 1 JP/US only. */
void SubMenu_BuildWidgets(u8 *w) {
    WidgetDef *d;

    for (d = D_005D60F0; d->kind >= 0; d++) {
        u8 *obj = alloc_menu_widget_obj(d);

        if (obj == 0) {
            return;
        }
        *(u8 **)(obj + 0x10) = w + 0x8D0;
    }
    spawn_menu_widgets_from_table(0x21, 1, w + 0x8D7, *(s8 *)(w + 0x51E));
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

/* Draws a friend row's name (w->0x10 byte 7 picks the id): the name resolve_profile_record_name gives or a blank, then
   the count
   read_first_selection_entry_signed_byte gives (at most 99) and the caption D_005DE2D8.
   File 1 JP/US only. */
void func_00542270(u8 *w) {
    char buf[128];
    s8 id = D_0062E6CE[((s8 *)*(u8 **)(w + 0x10))[7]][0];
    s8 slot;
    s32 count;

    *(s16 *)(w + 0x22) = id + 0x2B;
    ui_draw_set_color(0);
    ui_draw_set_size(0x12);
    slot = resolve_current_selection_entry(id);
    if (slot >= 0) {
        sprintf(buf, D_005ED620, resolve_profile_record_name(slot));
    } else {
        sprintf(buf, D_005ED630);
    }
    draw_lobby_text(0xF8 - (s32)strlen(buf) * 9 / 2, 0x11F, 0, buf);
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
    draw_lobby_text(0x95, 0x17C, 0, D_005DE2D8[0][0]);
}

/* Runs the administrator's message, when one waits (w[0xB57C]) and the screen allows it (not screens 0, 5, 6 or 7,
   nor while busy): closes any open message box, then steps the message (OverlayDialog_Countdown, AdminMessage_Show,
   LobbyWork_ClearFlags). Returns 1 when it ran.
   File 1 JP/US only. */
s32 AdminMessage_Check(u8 *w) {
    if (w[0xB57C] == 0) {
        return 0;
    }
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
    if ((s8)w[0x42C] == 1) {
        clear_task_busy_flag(w);
        request_modal_close_by_id_or_all_marker(0x4C);
    }
    if ((s8)w[0x43E] != 0 && w[0xB57C] != 2) {
        return 0;
    }
    switch (w[0xB88E]) {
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

/* The overlay dialog's countdown: opens it (create_modal_for_tagged_text on the text at 0xB58E), waits for the flag
   0xB897, then
   counts 300 frames down on screen in seconds and moves the dialog on.
   File 1 JP/US only. */
void OverlayDialog_Countdown(u8 *w) {
    char buf[32];

    switch (w[0xB88F]) {
    case 0:
        w[0xB88F]++;
        break;
    case 1:
        w[0xB88F]++;
        w[0xB57C] = 2;
        create_modal_for_tagged_text(1, w + 0xB58E);
        break;
    case 2:
        if (w[0xB897] != 0) {
            w[0xB88F]++;
            *(s16 *)(w + 0xB894) = 0x12C;
        }
        break;
    case 3:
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

/* The administrator's message: shows the prompt until confirm is pressed, then closes the message box and, 6 frames
   later, answers the server (cnLBS_AnswerAdminMessage) and goes on to the next step.
   File 1 JP/US only. */
void AdminMessage_Show(u8 *w) {
    switch (w[0xB88F]) {
    case 0:
        if (input_pressed(0x20) != 0) {
            w[0xB88F]++;
            request_bank12_sound_by_event(1);
            *(s16 *)(w + 0xB894) = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        ui_draw_set_color(4);
        ui_draw_set_size(0x14);
        draw_lobby_text(0xD2, 0x160, 2, *D_005DE1F4[0]);
        break;
    case 1:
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

/* Clears five flag bytes in the lobby workspace.
   File 1 JP/US only. */
void LobbyWork_ClearFlags(u8 *w) {
    w[0xB57C] = 0;
    w[0xB88E] = 0;
    w[0xB88F] = 0;
    w[0xB896] = 0;
    w[0xB892] = 0;
}

/* Clears the background request flags in the front end work and restarts the lobby background and its burst effect.
   File 1 JP/US + File 2 only. */
void NetFront_ResetBackground(u8 *w) {
    memset(w + BY_GAME(0x457, 0x45B), 0, 3);
    w[BY_GAME(0x451, 0x455)] = 0;
    w[BY_GAME(0x961, 0x989)] = 0;
    w[0x42B] = 0;
    cnLBS_Init_LobbyBgProcess();
    cnLBS_Init_LobbyBgBurstProcess();
}

typedef struct { u8 unk0[BY_GAME(0x94F, 0x977)]; u8 unk94F; s32 unk950; s32 unk954; s32 unk958; } NetFrontTimer;

void switch_front_subscreen(u8 *w, s32 kind);
void enter_room_leave_flow(void);
void init_auto_room_exit(void);

/* Runs whichever screen overlays the front end; 1 while one does.
   File 1 only. */
#ifdef VERSION_F2
void switch_front_subscreen(u8 *w, s32 kind);
void enter_room_leave_flow(void);
void RoomEntry_Restart(u8 *w, s32 kind);
/* While w[0x45A] is set, acts on the front end's request flags: the game start screen, a member's notice, or leaving
   the plaza, the lobby or the room, by the screen it is on. Returns 1 when it started one of them.
   File 2 only. */
s32 FrontEnd_HandleRequests(u8 *w) {
    if ((s8)w[0x45A] != 0) {
        if ((s8)w[0x455] != 0) {
            start_game_start_screen();
            return 1;
        }
        if ((s8)w[0x989] == 1) {
            open_member_notice_screen(w, 0);
            return 1;
        }
        if ((s8)w[0x989] == 2) {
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
/* File 1's version, with its own offsets and screens; screen 0xD leaves the room automatically.
   File 1 JP/US only. */
s32 FrontEnd_HandleRequests(u8 *w) {
    if ((s8)w[0x456] != 0) {
        if ((s8)w[0x451] != 0) {
            start_game_start_screen();
            return 1;
        }
        if ((s8)w[0x961] == 1) {
            open_member_notice_screen(w, 0);
            return 1;
        }
        if ((s8)w[0x961] == 2) {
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

/* Counts down the screen's two timers while it waits on the network: leaves for another screen mode (returning 1)
   once one runs out, the connection drops or gBrowserLeaving asks; before the request is sent (unk456), only flags
   gBrowserLeaving.
   File 1 JP/US + File 2 only. */
s32 FrontEnd_WaitTimers(NetFrontWork *w) {
    w->unk53C--;
    if (w->unk0 != 6) {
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
                enter_screen_mode(5);
                return 1;
            }
            if (w->unk546 == 2) {
                enter_screen_mode(7);
                return 1;
            }
        } else if (w->unk449 == 1) {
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

/* Counts the lobby timers down: every 30 frames steps the first counter, which at zero sets the second to 4; when
   the second reaches below zero it is reloaded with 20 and a flag is raised.
   File 1 JP/US + File 2 only. */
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
/* Draws the string s at (x, y) in one of three text layers chosen by align (0, 1 or 2).
   File 2 only. */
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
/* Draws the string s at (x, y) in one of three text layers chosen by align (0, 1 or 2).
   File 1 JP/US only. */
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

/* Draws a line of text at x, y without shadow, first setting the draw order for left (0), centre (1) or right (2)
   alignment.
   File 1 JP/US only. */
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

/* Sets the second font's colour to entry i of the colour table.
   File 1 JP/US + File 2 only. */
void ui_draw_set_color(s16 i) {
    set_second_font_color(D_005D6080[i]);
}

/* Sets the width and height of the lobby text to a.
   File 1 JP/US + File 2 only. */
void ui_draw_set_size(s32 a) {
    set_font_glyph_sizes(a, a);
}

/* Starts the screen fade id lasting a1 frames in mode 0.
   File 1 JP/US + File 2 only. */
void fade_screen_in(s32 id, s32 a1) {
    Net_fade_execute(id, a1, 0);
}

/* Starts the screen fade id lasting a1 frames in mode 1.
   File 1 JP/US + File 2 only. */
void fade_screen_out(s32 id, s32 a1) {
    Net_fade_execute(id, a1, 1);
}

/* Returns 1 when no screen fade is running.
   File 1 JP/US + File 2 only. */
s32 is_fade_idle(void) {
    return !Net_fade_check();
}

/* Clears the fade work area.
   File 1 JP/US + File 2 only. */
void FrontEnd_ClearFade(void) {
    clear_fade_work();
}

/* Copies the temporary friend list (0x960 bytes) into the saved friend file.
   File 1 JP/US + File 2 only. */
void copy_temp_friends_to_cnfile(void) {
    memcpy(CNFile, tmp_friend_data, 0x960);
}

/* Copies the temporary friend list (0x960 bytes) back into the friend data.
   File 1 JP/US + File 2 only. */
void restore_friends_from_temp(void) {
    memcpy(Friend_data, tmp_friend_data, 0x960);
}

/* Copies the friend list into the temporary friend buffer.
   File 1 JP/US + File 2 only. */
void FriendData_CopyToTemp(void) {
    memcpy(tmp_friend_data, Friend_data, 0x960);
}

/* Clears the 0x5A0-byte friend buffer.
   File 1 JP/US + File 2 only. */
void FriendBuffer_Clear(void) {
    memset(D_008B5440, 0, 0x5A0);
}

/* Copies name into the first empty entry of a 30-entry name table; returns 0, or 1 if the table is full.
   File 1 JP/US + File 2 only. */
s32 add_name_to_first_free_slot(char (*tbl)[0x30], const char *name) {
    s32 i;

    for (i = 0; i < 30; i++) {
        if (tbl[i][0] == 0) {
            strcpy(tbl[i], name);
            return 0;
        }
    }
    return 1;
}

/* The task of screen 15's choice widget: shows picture 0x1E while the two-state choice it points to is 0, else 0x1F.
   File 1 JP/US + File 2 only. */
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

/* Screen 15: two arrows, a list over w->unk8D0 and a frame, with the screen's text; SubMenu_RunTwoState finishes it and
   keeps the choice in D_008B90A3.
   File 1 JP/US + File 2 only. */
void TwoStateScreen_Run(NetFrontWork *w) {
    NetWidget *o;
    s32 i;

    switch (w->step) {
    case 0:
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
        o->pic = 0x1E;
        o->unk10 = w->unk8D0;
        o->task = (void *)TwoStateWidget_PickPicture;
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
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
    ui_draw_set_color(0);
    ui_draw_set_size(0x14);
    draw_lobby_text(0x10E, 0x6AD, 2, D_005ED648);
    ui_draw_set_size(0x10);
    draw_lobby_text(0xE8, 0x88, 2, D_005ED658);
    draw_lobby_text(0x168, 0xC0, 2, D_005ED660);
    draw_lobby_text(0x198, 0xD0, 2, D_005ED670);
    draw_lobby_text(0x158, 0xE8, 2, D_005ED678);
    draw_lobby_text(0x198, 0xF8, 2, D_005ED670);
    draw_lobby_text(0x122, 0x118, 2, D_005ED688);
    ui_draw_set_size(0x14);
    draw_lobby_text(0x78, 0x138, 2, D_005ED690);
    draw_lobby_text(0x78, 0x14E, 2, D_005ED6B0);
    draw_lobby_text(0x78, 0x164, 2, D_005ED6D0);
}

/* Runs a two-state sub-menu: moves its cursor, and once the confirm button is pressed returns 1.
   File 1 JP/US + File 2 only. */
s32 SubMenu_RunTwoState(u8 *w) {
    NetSubMenu *m = (NetSubMenu *)(w + BY_GAME(0x8D0, 0x8F8));

    switch (m->state) {
    case 0:
        if (cursor_nav_byte(&m->cursor, 1, 3) == 0) {
            if (input_pressed(0x20) != 0) {
                m->state = 1;
                m->unk18 = 2;
            } else {
                input_pressed(0x10);
            }
        }
        break;
    case 1:
        return 1;
    }
    return 0;
}

#ifndef VERSION_F2   /* File 2 has its own copies, in front_end_setup_f2.c */
/* SoftkeyTextureSet: soft key texture set.
   Makes the on-screen keyboard's texture (resource 0x4100) the current render texture. Name: Capcom's; Monster
   Hunter's DispSoftkeyboard calls it at the same place.
   File 1 JP/US only. */
void SoftkeyTextureSet(void) {
    s32 tex = rescache_lookup_current(0x4100);

    flReloadTexture(1, &tex);
    flSetRenderState(4, tex);
}

/* SetBlendingMode: set blending mode.
   Does nothing in Outbreak; the keyboard's drawing still calls it as Monster Hunter's does (Capcom's name, from
   Monster Hunter's DispSoftkeyboard).
   File 1 JP/US only. */
void SetBlendingMode(s32 mode) {
}
#endif

/* Lb_eat_to_eat: lobby code from Monster Hunter, eat to eat.
   Keeps the lobby's system menu shut for 4 frames, so the button press that closed the keyboard does not open it too
   (it "eats" the press; Capcom's name, from Monster Hunter's lobby). SoftKeyboard_exit calls it.
   File 1 JP/US + File 2 only. */
void Lb_eat_to_eat(void) {
    ((NetFrontWork *)gNetFront)->eatFrames = 4;
}

/* Returns the profile's signed mode byte.
   File 1 JP/US + File 2 only. */
s8 read_profile_signed_mode_byte(void) {
    return read_profile_blob_signed_mode_byte();
}

/* Moves the cursor of a list of entries 0 to max with the pad (axis 0 and 2: up and down, else left and right; the
   key codes of gNetUsbKey too): axis 0 and 1 wrap, 2 and 3 stop at the ends. 1 when it moved (sound 0).
   File 1 JP/US + File 2 only. */
s32 cursor_nav_byte(u8 *cursor, s32 max, s32 which) {
    u8 axis = which;
    s32 back;
    s32 forward;
    s32 backKey;
    s32 forwardKey;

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

/* cursor_nav_byte for a halfword cursor.
   File 1 JP/US + File 2 only. */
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

/* match: the locals are declared in the order the registers want (found by search), the repeat counter is read into a
   u16 local
   (the original masks it), and the two step blocks follow the key tests in the order forward, back. */
/* cursor_nav_byte with auto repeat: a fresh press waits 0x14 frames, a held one steps every 10 (D_0023C038 counts
   the up and down axis, D_0023C03A the other).
   File 1 JP/US + File 2 only. */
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
    if (input_pressed(back) != 0 || gNetUsbKey[0] == backKey) {
        *rep = 0x14;
        goto stepBack;
    }
    if (input_pressed(forward) != 0 || gNetUsbKey[0] == forwardKey) {
        *rep = 0x14;
        goto stepForward;
    }
    if ((t = *rep) != 0) {
        *rep = t - 1;
        return 0;
    }
    if (test_requested_held_menu_input_mask(back) != 0 || D_0062DCE8[0] == backKey) {
        *rep = 10;
        goto stepBack;
    }
    if (test_requested_held_menu_input_mask(forward) != 0 || D_0062DCE8[0] == forwardKey) {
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

/* cursor_nav_byte with its own repeat counters (D_0023C03C, D_0023C03E) that also reads the USB keyboard: the arrow
   keys, and Tab (with Shift: back). which 0 and 2 move with up and down, 1 and 3 with left and right; 0 and 1 wrap
   round from one end of 0..max to the other, 2 and 3 stop at the ends. Returns 1 when the cursor moved.
   File 1 JP/US + File 2 only. */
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

/* Moves a cursor through a list of count entries that shows lines at a time (top is the first shown, row the cursor
   among them), with the up and down pad bits and auto repeat. 1 when it moved. File 2's version takes a fifth
   argument: below 2 the cursor wraps round from one end of the list to the other, from 2 on it stops at the ends.
   File 2 only. */
#ifdef VERSION_F2
s32 Menu_MoveListCursor(s8 *top, u8 *row, u8 count, s32 lines, s32 mode) {
    s32 last;
    s32 n;

    if (input_pressed(0x10001) != 0) {
        gListCursorDelay = 0x14;
        goto up;
    }
    if (input_pressed(0x20002) != 0) {
        gListCursorDelay = 0x14;
        goto down;
    }
    if (gListCursorDelay != 0) {
        gListCursorDelay--;
        return 0;
    }
    if (test_requested_held_menu_input_mask(0x10001) != 0) {
        gListCursorDelay = 5;
        goto up;
    }
    if (test_requested_held_menu_input_mask(0x20002) != 0) {
        gListCursorDelay = 5;
        goto down;
    }
    return 0;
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
/* File 1's version: the same with no fifth argument; the cursor stops at the ends of the list.
   File 1 JP/US only. */
s32 Menu_MoveListCursor(s8 *top, u8 *row, s32 count, s32 lines) {
    s32 last;

    if (input_pressed(0x10001) != 0) {
        gListCursorDelay = 0x14;
        goto up;
    }
    if (input_pressed(0x20002) != 0) {
        gListCursorDelay = 0x14;
        goto down;
    }
    if (gListCursorDelay != 0) {
        gListCursorDelay--;
        return 0;
    }
    if (test_requested_held_menu_input_mask(0x10001) != 0) {
        gListCursorDelay = 5;
        goto up;
    }
    if (test_requested_held_menu_input_mask(0x20002) != 0) {
        gListCursorDelay = 5;
        goto down;
    }
    return 0;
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

/* 1 when the confirm button (pad 0x20) or the Enter key is pressed.
   File 1 JP/US + File 2 only. */
s32 input_confirm_pressed(void) {
    if ((gNetPadRepeat[0] | gNetPadPressed[0]) & 0x20 || gNetUsbKey[0] == 0x28) {
        return 1;
    }
    return 0;
}

/* 1 when the cancel button (pad 0x10) or the Escape key is pressed.
   File 1 JP/US + File 2 only. */
s32 input_cancel_pressed(void) {
    if (((gNetPadRepeat[0] & 0xF000F) | gNetPadPressed[0]) & 0x10 || gNetUsbKey[0] == 0x29) {
        return 1;
    }
    return 0;
}

/* 1 when one of the pad bits in mask was pressed, or the keyboard key that stands for the first of them.
   @bug: the keyboard is tried only for the first button group of mask in the else-if chain below, but callers pass two
   groups (0x30 at sixteen places in the C alone, also 0x210, 0x8010 and 0xC000C), so for 0x30 the Escape key never
   counts, only Return.
   File 1 JP/US + File 2 only. */
s32 input_pressed(s32 mask) {
    if (((gNetPadRepeat[0] & 0xF000F) | gNetPadPressed[0]) & mask) {
        return 1;
    }
    if (mask & 0x20) {
        if (gNetUsbKey[0] == 0x28) {
            return 1;
        }
    } else if (mask & 0x10) {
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
/* True when any button of the mask is down on the network pad.
   File 1 JP/US only. */
s32 test_requested_held_menu_input_mask(s32 arg0) {
    return (gNetPad[0] & arg0) != 0;
}

/* 1 when a typed key is a character: not a control key (below 4), not a function or editing key, or on the pad's
   0x200.
   File 1 JP/US + File 2 only. */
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
    case 0x35:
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

/* Clears the 8 lobby avatar records and gives each its index as slot and character number.
   File 1 JP/US only. */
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

/* Starts the lobby avatar id in the given state: in slot, or when slot is negative in the first free slot from 1
   to 7 (it stops early when an avatar with that id is already there).
   File 1 JP/US only. */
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

/* Clears an avatar record and sets it up: slot, character, scale 1, start position from the lobby spot, a fresh
   matrix and its model data, and the pad for the player's own character.
   File 1 JP/US only. */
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

/* Clears the lobby avatar whose id is kind and keeps its slot number. */
//! @bug when which is 0 or more and no avatar has that id, clear_lobby_avatar goes on to clear the 0x10E0 bytes just
//! past the eighth avatar. The one call in the disc code (File 1's netwk, 0x0054E43C) passes -1, so the shipped game
//! never takes that path.
// File 1 JP/US only.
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

/* Runs the lobby's up to 8 characters: moves each, lets the walls push it back (not while step 7 of act 1), and
   prints its position while the debug flag 0x76 is on.
   File 1 JP/US only. */
void update_lobby_avatars(void) {
    s32 i;
    DrawObjFull *o;
    f32 pos[4];

    for (i = 0, o = (DrawObjFull *)gScreenWorkMem[0]; i < 8; i++, o = (DrawObjFull *)((u8 *)o + 0x10E0)) {
        if (o->active != 0) {
            copy_mapped_input_to_actor(o);
            Avatar_StickToButtons(o);
            dispatch_avatar_init_or_action((u8 *)o);
            if (o->act[0] != 1 || o->motionKind != 7) {
                AvatarGrid_SlideStep(o->pos, o->prevPos, pos, gScreenWorkMem[0] + 0x14A40);
                *(NetPos *)o->pos = *(NetPos *)pos;
            }
            if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x76) != 0) {
                disabled_positioned_debug_text_sink(0x2F, i * 4 + 0x14, D_005ED6F0, o->pos[0]);
                disabled_positioned_debug_text_sink(0x2F, i * 4 + 0x15, D_005ED6F0, o->pos[1]);
                disabled_positioned_debug_text_sink(0x2F, i * 4 + 0x16, D_005ED6F0, o->pos[2]);
            }
            publish_avatar_scale_and_root(o);
            Avatar_UpdateHangingBones(o);
        }
    }
}

/* For a live avatar, writes its scale into the model's matrix and its root position.
   File 1 JP/US only. */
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

/* Runs an avatar by its mode (0 sets it up idle, 1 copies a position and runs its action), then updates its
   animation and motion.
   File 1 JP/US only. */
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

/* Puts an avatar into its idle pose: the first call shows its parts (all but the second), sets its scale and size
   for its model and the default animation; the next sets action 7.
   File 1 JP/US only. */
void init_avatar_idle(u8 *w) {
    s32 i;

    switch (w[9]) {
    case 0:
        for (i = 0; i < *(u16 *)(*(u8 **)(w + 0x34) + 0x812); i++) {
            w[0xF4 + i] = 1;
        }
        w[0xF5] = 0;
        w[1] = 1;
        w[0x524] = 5;
        *(f32 *)(w + 0xBA8) = 1.0f;
        *(NetScale *)(w + 0xB4) = D_005D6120[w[0xB98]];
        *(f32 *)(w + 0xAA8) = D_005D6180[w[0xB98]];
        w[9] = 1;
        change_avatar_anim_default(w, 0x64);
        break;
    case 1:
        w[8] = 1;
        w[9] = 0;
        set_avatar_action((s8 *)w, 7);
        break;
    }
}

/* Runs the avatar's control step for its action mode (only mode 0 exists).
   File 1 JP/US only. */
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
/* Runs the step byte 0x54f of o selects.
   File 1 JP/US only. */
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

/* While the avatar stands: starts an interaction, half turn, walk or turn from the pad, else steers its heading.
   File 1 JP/US only. */
void run_avatar_idle_action(u8 *o) {
    if (select_avatar_interaction(o) == 0 && select_avatar_half_turn(o) == 0 && select_avatar_walk_action(o, 0) == 0
            && select_avatar_turn_action(o) == 0) {
        rotate_avatar_heading(o);
    }
}

/* Runs an avatar's walk: tries an interaction, a half turn or a walk step first, otherwise goes to a turn or back
   to idle, and turns its heading.
   File 1 JP/US only. */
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

/* While the avatar turns: starts an interaction, half turn or walk from the pad, else stops the turn once left and
   right are released and steers its heading.
   File 1 JP/US only. */
void run_avatar_turn_action(u8 *o) {
    if (select_avatar_interaction(o) == 0 && select_avatar_half_turn(o) == 0 && select_avatar_walk_action(o, 0) == 0) {
        if (!(F(s32, o, 0xF80) & 0xC)) {
            set_avatar_action((s8 *)o, 0);
        }
        rotate_avatar_heading(o);
    }
}

void change_avatar_anim(u8 *, s32, f32, f32);

/* Plays an avatar's half turn: starts the turn animation, flips its heading by half a circle and goes back to the
   idle action when the animation ends.
   File 1 JP/US only. */
void run_avatar_half_turn(u8 *w) {
    switch (w[0xA]) {
    case 0:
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

/* While the avatar walks: chooses walk action 1 or 2 from the pad, stops it when no direction bit is left and
   steers its heading.
   File 1 JP/US only. */
void run_avatar_direction_action(u8 *o) {
    if (select_avatar_walk_action(o, 0) == 0) {
        if (!(F(s32, o, 0xF80) & 0xF000F)) {
            set_avatar_action((s8 *)o, 0);
        }
        rotate_avatar_heading(o);
    }
}

/* Starts walk action 1 or 2 when pad bit 1 or 2 is set (in the held bits when held is set, else in the new bits);
   returns 1 if it did.
   File 1 JP/US only. */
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

/* Starts the avatar's turn action (3) when a turn button (bits 0xC) is held; returns 1 if it did.
   File 1 JP/US only. */
s32 select_avatar_turn_action(u8 *o) {
    if (*(s32 *)(o + 0xF80) & 0xC) {
        set_avatar_action((s8 *)o, 3);
        return 1;
    }
    return 0;
}

/* Starts the half-turn action (4) when pad bit 2 is new and bit 0x10 is held; returns 1 if it did.
   File 1 JP/US only. */
s32 select_avatar_half_turn(u8 *o) {
    if (F(s32, o, 0xF80) & 2 && F(s32, o, 0xF78) & 0x10) {
        set_avatar_action((s8 *)o, 4);
        return 1;
    }
    return 0;
}

/* Starts the interaction action (6) when the confirm button is held and an interaction trigger is near; returns 1
   if it did.
   File 1 JP/US only. */
s32 select_avatar_interaction(u8 *o) {
    if ((F(s32, o, 0xF78) & 0x20) && find_nearby_interaction_trigger(o) != 0) {
        set_avatar_action((s8 *)o, 6);
        return 1;
    }
    return 0;
}

/* the distance between a and b in the horizontal plane (y ignored) */

/* File 1 JP/US only. */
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

/* the distance between a and b in the horizontal plane (y ignored)
   File 1 JP/US only. */
f32 distance_between_points_ignoring_y(f32 *a, f32 *b) {
    VEC3 v;

    v.x = b[0] - a[0];
    v.y = b[1] - a[1];
    v.z = b[2] - a[2];
    /* match: y is cleared through the array view; as v.y the compiler would keep &v.y in a register for both stores. */
    ((s32 *)&v)[1] = 0;
    return flvecCalcLength(&v.x);
}

/* Turns the avatar's heading one step: pad bit 8 turns it one way, bit 4 the other.
   File 1 JP/US only. */
void rotate_avatar_heading(u8 *o) {
    s32 b = F(s32, o, 0xF80);

    if (b & 8) {
        F(s16, o, 0x92) -= 0x222;
    } else if (b & 4) {
        F(s16, o, 0x92) += 0x222;
    }
}

/* Switches the avatar to motion mot (from frame 0, blended over 15 frames) unless it plays it already, and
   restarts its animation layers.
   File 1 JP/US only. */
void change_avatar_anim_default(u8 *o, s32 mot) {
    if (F(u16, o, 0x1F2) != mot) {
        o[0xB9B] = 0;
        o[0xB9D] = 0;
        Avatar_SetMotion(o, mot, 0.0f, 15.0f);
        set_animation_layer_flags(o);
    }
}

/* Switches the avatar to motion mot from frame a, blended over b frames, unless it plays it already, and restarts
   its animation layers.
   File 1 JP/US only. */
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

/* Updates an avatar's animation (frame events, track advance), clears its movement when the flag is up, then
   applies root motion to its position and commits the displacement.
   File 1 JP/US only. */
void update_avatar_anim_and_motion(u8 *w) {
    if (w[0xB9B] != 0) {
        w[0xB9D] = 1;
    }
    Avatar_RunMotionEvents(w);
    if (w[0xB9D] == 0 || w[0xB9B] == 0) {
        advance_avatar_tracks(w, *(f32 *)(w + 0xBA8));
    }
    if (*(s8 *)(w + 0x1F1) & 1) {
        *(s32 *)(w + 0x4E4) = 0;
        *(s32 *)(w + 0x4E8) = 0;
        *(s32 *)(w + 0x4EC) = 0;
    }
    apply_root_motion_to_position((DrawObjFull *)w);
    commit_avatar_displacement((DrawObjFull *)w);
}

/* The avatar's motion events: its step sounds, at frames that depend on the motion (0x65, 0x66, 0x85, 0x86) and on
   the character, and the event latch at frame 30 of motions 0xC1, 0xC4 and 0xC7.
   File 1 JP/US only. */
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

/* Sets the avatar's event latch once its animation passes frame a.
   File 1 JP/US only. */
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


/* The same code as GAME.BIN's Char_RotatedDisplacement: turns the character's root travel
   into the world and adds it to the character's position.
   File 1 JP/US only. */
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

/* Moves the lobby character by its pending moves: unkD8 turned by its rotation and unkE4 as it is; then rebuilds
   its matrix and its forward vector (unkA8).
   File 1 JP/US only. */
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

/* Advances layer's blend: mixes the motion in (and, on layer 0, the root position). Returns the
   blend frames left (0 when not blending).
   match: the layer's address is formed before the frame-count test, and the plain blend goes through pointers to the
   current and saved positions.
   The same code as GAME.BIN's blend_actor_motion_track (game/player/player_3.c).
   File 1 JP/US only. */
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

/* The same code as consume_model_root_translation_delta, other symbols.
   File 1 JP/US only. */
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
/* The same code as GAME.BIN's Char_CopyMotionTrackBones (game/not_sorted_yet/motions_shots_and_room_part_tasks.c,
   built -O4,p).
   File 1 JP/US only. */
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
/* Starts motion (in ms) on layer of o from frame start, blending over blend frames. 1 when
   there's no such motion (layer 2's is then cleared).
   match: the index-table read (the 0x7D0 entries behind ids) is written as a byte-address sum so the operands join
   in the original's order; the type test is a switch. The same code as GAME.BIN's
   Actor_StartMotionTrack (game/player/player_3.c), without the 0x4000 check, and the frame counts are left as they
   are when D_0023BB98 is 1.
   File 1 JP/US only. */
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

/* The same code as Actor_AdvanceTrackFrame, other symbols.
   File 1 JP/US only. */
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


/* Returns x unchanged.
   File 1 JP/US only. */
static inline f32 Value(f32 x) {
    return x;
}

/* The same code as GAME.BIN's advance_track_and_extract_motion: steps layer's motion by speed
   and, on layer 0, adds the root's travel.
   File 1 JP/US only. */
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

/* Moves the avatar's animation layers on by speed frames (layer 0 last) and returns layer 0's result.
   File 1 JP/US only. */
s32 advance_avatar_tracks(u8 *w, f32 speed) {
    s8 i;

    for (i = 1; i < w[0x524]; i++) {
        advance_avatar_anim_track((DrawObjFull *)w, i, speed);
    }
    return (s8)advance_avatar_anim_track((DrawObjFull *)w, 0, speed);
}

/* Sets two flags (bytes 0x1F0 and 0x370 of each 0x20-byte block) on each of the avatar's animation layers.
   File 1 JP/US only. */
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

/* The same code as GAME.BIN's Motion_PassesFrame: whether layer's motion passes frame in this step.
   File 1 JP/US only. */
s32 animation_event_crosses_frame(u8 *o, s32 layer, f32 frame, f32 speed) {
    NetMotLayer *l = (NetMotLayer *)(o + (u8)layer * 0x20 + 0x1E4);

    if (l->flags & 0x10) {
        return 0;
    }
    if (gOptions.halfRate == 1) {
        speed *= 2.0f;
    }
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

/* Plays a random actor sound for the avatar when its motion on layer 1 passes frame n.
   File 1 JP/US only. */
void play_random_sound_at_frame(s32 n, u8 *o) {
    if (animation_event_crosses_frame(o, 1, n, F(f32, o, 0xBA8)) != 0) {
        request_bank12_random_actor_sound(o);
    }
}

/* Plays sound a0 at the avatar unless gLobbyDialogGrow is 1 or 3.
   File 1 JP/US only. */
void play_actor_sound_unless_dialog(s32 a0, u8 *a1) {
    if (gLobbyDialogGrow[0] != 1 && gLobbyDialogGrow[0] != 3) {
        request_bank12_actor_sound(a0, a1 + 8);
    }
}

/* The same code as get_yaw_between_points, other symbols.
   File 1 JP/US only. */
u16 func_005469A0(const f32 *a, const f32 *b) {
    f32 x = b[0] - a[0];
    f32 z = b[2] - a[2];

    if (z == 0.0f) {
        z = kTinyX;
    }
    return flConvertRtoS(flArcTan2(x, z));
}

/* Sets the request flag and the value a in the task made by create_avatar_hold_task, if there is one.
   File 1 JP/US only. */
void request_avatar_hold(s32 a) {
    u8 *p = D_0062EAFC[0];
    if (p != NULL) {
        p[5] = 1;
        *(s32 *)(p + 0x10) = a;
    }
}

/* Creates the overlay task that keeps the avatars' hold action running, unless that task already exists.
   File 1 JP/US only. */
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

/* Runs the popup menu's chosen item once the cursor widget has set byte 0x438.
   File 1 JP/US + File 2 only. */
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

/* The popup menu's cursor widget (w->unk10 the front work): lets the cursor move over the menu's items
   (select_popup_menu_items: their count, then each item's value), circle confirms, cross or 0x8000 leaves; the
   second widget (w->channel set) follows the cursor until an item is chosen.
   File 1 JP/US + File 2 only. */
void run_popup_menu_cursor(NetWidget *w) {
    NetFrontWork *f = (NetFrontWork *)w->unk10;

    if (f->unk42C == 0) {
        release_overlay_callback_record(w);
        return;
    }
    switch (w->step) {
    case 0:
        w->step++;
        break;
    case 1:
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
        draw_popup_menu_and_help(f->unk42F);
        if (cursor_nav_byte(&f->unk42F, (u8)(select_popup_menu_items()[0] - 1), 2) == 0) {
            if (input_pressed(0x20) != 0) {
                w->step++;
                request_bank12_sound_by_event(1);
            } else if (input_pressed(0x10) != 0 || input_pressed(0x8000) != 0) {
                f->unk438 = 1;
                w->step = 4;
                f->unk42D = 7;
                request_bank12_sound_by_event(2);
            }
        }
        break;
    case 3:
        draw_popup_menu_and_help(f->unk42F);
        f->unk438 = 1;
        {
            u8 *list = select_popup_menu_items();

            f->unk42D = list[(s8)f->unk42F + 1];
        }
        w->step++;
        break;
    case 4:
        release_overlay_callback_record(w);
        break;
    case 10:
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

/* Clears flag 0x42C of the front end work, which is set while the popup menu or one of its message boxes is open.
   File 1 JP/US + File 2 only. */
void clear_task_busy_flag(u8 *o) {
    o[0x42C] = 0;
}

#ifdef VERSION_F2
/* File 2 only. */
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
/* File 2 only. */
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
/* Returns the popup menu's item table for the current lobby screen, from one of two tables chosen by a flag.
   File 2 only. */
u8 *select_popup_menu_items(void) {
    if (gAccountCount > 1) {
        return D_005D4220[gNetFront[0]];
    }
    return D_005D4310[gNetFront[0]];
}
#else
/* Returns the popup menu's item table for the current lobby screen, from one of two tables chosen by a flag.
   File 1 JP/US only. */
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

/* A message box widget: shows its message (at 0xA57C or 0x4BF4 of the work, else
   create_predefined_modal_text_callback), waits 16 frames, then for button 0x8010 (sound 2), and closes 8 frames
   later.
   File 1 JP/US only. */
void MessageBox_Run(u8 *w) {
    NetMsgBox *m = (NetMsgBox *)w;

    switch (m->step) {
    case 0:
        m->step++;
        m->timer = 0x10;
        if ((s8)w[0xA57C] != 0) {
            create_modal_for_tagged_text(0x14, w + 0xA57C);
        } else if ((s8)w[0x4BF4] != 0) {
            create_modal_for_tagged_text(0x14, w + 0x4BF4);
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
        if (input_pressed(0x8010) != 0) {
            m->step++;
            m->timer = 8;
            request_modal_close_by_id_or_all_marker(0x4C);
            request_bank12_sound_by_event(2);
        }
        ui_draw_set_size(0x14);
        ui_draw_set_color(0x15);
        draw_lobby_text(0xDC, 0x160, 2, *D_005DE244[0]);
        break;
    case 3:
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

/* A yes/no box over the screen (message 0x21, cursor unk435, 1 first): waits 4 frames, then circle answers (unk43F)
   and cross cancels; with 0 (yes) chosen it leaves to screen mode 1.
   File 1 JP/US + File 2 only. */
void msgbox_task_yesno(NetFrontWork *w) {
    switch (w->unk430) {
    case 0:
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
        if (input_pressed(0x20) != 0) {
            request_bank12_sound_by_event(1);
            w->unk430++;
            w->unk43F = 1;
            w->unk436 = 4;
        } else if (input_pressed(0x10) != 0) {
            request_bank12_sound_by_event(2);
            request_modal_close_by_id_or_all_marker(0x21);
            clear_task_busy_flag((u8 *)w);
        } else {
            cursor_nav_byte(&w->unk435, 1, 3);
        }
        break;
    case 3:
        if (--w->unk436 < 0) {
            w->unk430++;
            w->unk436 = 4;
            request_modal_close_by_id_or_all_marker(0x21);
        }
        break;
    case 4:
        if (--w->unk436 < 0) {
            if ((s8)w->unk435 == 0) {
                enter_screen_mode(1);
            }
            clear_task_busy_flag((u8 *)w);
        }
        break;
    }
}

/* Clears the pool of overlay callback tasks and resets the counters that go with it.
   File 1 JP/US + File 2 only. */
void clear_overlay_callback_pool(void) {
    gNetBlackOverlay[0] = 0;
    D_0062E66E[0] = 0;
#ifdef VERSION_F2
    D_0062E237[0] = 1;
#endif
    gModalCloseId[0] = -1;
    memset(gOverlayCallbacks, 0, BY_GAME(0x1300, 0x1500));
}

/* Marks the first unused slot of the 64-entry overlay callback pool as used and returns it, or null when the pool
   is full.
   File 1 JP/US + File 2 only. */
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

/* Clears one overlay callback record so the pool can use it again.
   File 1 JP/US + File 2 only. */
void release_overlay_callback_record(void *p) {
    memset(p, 0, BY_GAME(0x4C, 0x54));
}

/* Calls the function of every used slot in the overlay callback pool.
   File 1 JP/US + File 2 only. */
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
/* Draws the menu tasks by layer (0x30: 1, then 0, then 2 over the black cover), the software keyboard and the
   loading picture; File 2 draws no avatars here.
   File 2 only. */
void draw_overlay_pool_and_avatars(void) {
    s32 i;
    MenuTask *t;
    MenuTask *u;
    MenuTask *v;
    s32 k;
    s32 m;

    begin_render_pass_once();
    flSetRenderState(0x6C, 1);
    flSetRenderState(0x63, 0x10000);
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
    flSetRenderState(0x63, 0);
    flSetRenderState(0x6C, 1);
    if (SoftKeyboard_alive_check() != 0 && gNetFrontVars.hideKeyboard == 0) {
        DispSoftkeyboard(0);
    }
    if (f2_D_0062E23E[0] != 0) {
        Loading_DrawPicture();
    }
}
#else
/* Draws the menu tasks with a layer of their own (0x30 not 0), the lobby's avatars, then the other tasks, the black
   cover and the software keyboard.
   File 1 JP/US only. */
void draw_overlay_pool_and_avatars(void) {
    s32 i;
    MenuTask *t;
    MenuTask *u;
    s32 k;

    begin_render_pass_once();
    flSetRenderState(0x6C, 1);
    flSetRenderState(0x63, 0x10000);
    for (t = gOverlayCallbacks, i = 0; i < 64; i++, t++) {
        if ((t->active & t->shown) && t->layer != 0) {
            draw_overlay_rectangles(t);
        }
    }
    submit_visible_lobby_avatars();
    flSetRenderState(0x6C, 1);
    Sprite2D_FillScreenRect(0, 0);
    flSetRenderState(0x63, 0x10000);
    for (u = gOverlayCallbacks, k = 0; k < 64; k++, u++) {
        if ((u->active & u->shown) && u->layer == 0) {
            draw_overlay_rectangles(u);
        }
    }
    flSetRenderState(0x63, 0);
    flSetRenderState(0x6C, 1);
    if (gNetBlackOverlay[0] != 0) {
        draw_black_overlay_chain();
    }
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

/* Draws the entries of an overlay's list as textured sprites or solid rectangles.
   File 1 JP/US + File 2 only. */
void draw_overlay_rectangles(MenuTask *task) {
    NetOverlayTask *t = (NetOverlayTask *)task;
    NetOverlayEntry *e = D_005D9FC0[t->list];
    s16 w, h, x, y;
    s16 tw, th;
    u16 entryFlags;

    for (;;) {
        if (!(e->flags & 0x2000)) {
            flSetRenderState(0x5E, 0x32);
        } else {
            flSetRenderState(0x5E, 0x12);
        }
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
        if (!((entryFlags ^ t->flags) & 0x200)) {
            tw = e->w;
            th = e->h;
        } else {
            tw = t->w;
            th = t->h;
        }
        if (!(entryFlags & 0x800)) {
            NetSpriteDesc d;
            s32 tex;
            u16 f;

            tex = rescache_lookup_current(e->tex + 0x4000);
            flReloadTexture(1, &tex);
            flSetRenderState(4, tex);
            d.x = t->ox + e->x;
            d.y = t->oy + e->y;
            d.w = tw;
            d.h = th;
            if (t->flags & 0x80) {
                d.color = t->color;
            } else {
                d.color = (t->color & 0xFFFFFF) | 0xFF000000;
            }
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
            if (e->flags & 0x1000) {
                flSetRenderState(0x6C, 0);
                Sprite2D_DrawTexRectGame(&d);
            } else {
                flSetRenderState(0x6C, 1);
                emit_scaled_sprite_with_depth(&d, t->z);
            }
        } else {
            NetBoxQuad q;

            flSetRenderState(0x6C, 1);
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
        if (e->more == 0) {
            break;
        }
        e++;
    }
}

/* Draws the black boxes of the list D_005DA054.
   File 1 JP/US + File 2 only. */
void draw_black_overlay_chain(void) {
    NetBoxEntry *e = D_005DA054[0];

    for (;;) {
        NetBoxQuad q;

        if (!(e->flags & 0x2000)) {
            flSetRenderState(0x5E, 0x32);
        } else {
            flSetRenderState(0x5E, 0x12);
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

/* Sets the render state, then draws each of the eight lobby avatars that is active and visible, unless D_0062E67A
   is set.
   File 1 JP/US only. */
void submit_visible_lobby_avatars(void) {
    s32 i;

    flSetRenderState(0x5E, 0x32);
    flSetRenderState(0xD, 0);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x67, -1);
    flSetRenderState(0x63, 0);
    flSetRenderState(0x6C, 1);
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

/* Draws a lobby avatar's model with its skin matrices (kept in the lobby work area at +0x12A40): each part that has a
   packet group and is shown, with its materials. The same steps as the game's model drawing (Model_DrawParts in
   ingame.c) without its sorted and glowing parts.
   File 1 JP/US only. */
void Lobby_DrawAvatarModel(void *obj, u8 *shown) {
    DrawObjFull *o = obj;
    Mat44 m;
    s32 i;
    Slot1468 *model;
    s32 j;
    ModelPart *part;

    model = (Slot1468 *)o->model;
    flmatMakeTrans(&m, 0.0f, 0.0f, 0.0f);
    flmatSetXYZ33(&m, 0.0f, 0.0f, 0.0f);
    flSetRenderState(0x19, (u32)&m);
    flSetRenderState(0x5E, 0x32);
    if (model->unk818 != NULL) {
        flSetSkinTransMatrixList(gScreenWorkMem[0] + 0x12A40, *model->blocks);
    } else {
        flSetSkinTrans(*model->blocks);
    }
    for (i = 0; i < model->nparts; i++) {
        part = &((ModelPart *)model->buf)[i];
        if (part->group == -1 || part->group == 0 || shown[i] == 0) {
            continue;
        }
        for (j = 0; j < ((ModelPart *)model->buf)[i].nmats; j++) {
            flSetRenderState((u8)(j + 0x3A), (u32)gMaterials[model->ids[((ModelPart *)model->buf)[i].mats[j]]]);
        }
        if (model->unk818 != NULL) {
            flSetMatrixList(model->unk818 + i * 0x42, gScreenWorkMem[0] + 0x12A40);
        }
        flExecuteClay(((ModelPart *)model->buf)[i].group, 0);
    }
}

/* Reads the lobby dictionary's image file into the workspace (File 1: +0x47640, File 2: +0x32100).
   File 1 JP/US + File 2 only. */
s32 load_lobby_dictionary_into_workspace(void) {
    char path[128];
    char *dead;
    char *file;
    s32 dst;

    sprintf(path, D_005ED800);
#ifdef VERSION_F2
    dst = gScreenWorkMem[0] + 0x32100;
#else
    dst = gScreenWorkMem[0] + 0x47640;
#endif
    /* match: the chained assignment through a local nothing reads makes the compiler form the buffer's address after
       the offset constants */
    dead = file = path;
    return gfx_decode_image_dispatch(file, dst, 0x10001, 0);
}

/* Selects lobby song i: keeps its table entry (D_005DB040) in the work at +0x8C8 and loads sound bank i.
   File 1 JP/US only. */
void select_lobby_song(u8 *o, s32 i) {
    *(s32 *)(o + 0x8C8) = 0;
    *(u8 **)(o + 0x8C8) = D_005DB040[i];
    load_lobby_sound_bank(i);
}

void load_scene_grid_header_and_fixed_bitmap(u8 *, char *);

/* Loads the lobby room's files: the room texture key, the grid header and bitmap and the lights, each named by the
   room's number.
   File 1 JP/US only. */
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

/* Sets up the lobby's avatar workspace: the model part arena, packet groups, memory handles, motion stores and the
   default camera.
   File 1 JP/US + File 2 only. */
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
    p = (u8 *)gScreenWorkMem[0];
    for (i = 0; i < 8; i++, p += 0x10E0) {
        memset(p, 0, 0x10E0);
        p[3] = i;
        p[0xB98] = i;
    }
    memset((void *)((u32)gScreenWorkMem[0] + 0x14A40), 0, 0x930);
#endif
}

/* Releases the motion records of the 8 lobby avatars and compacts the memory.
   File 1 JP/US only. */
void LobbyAvatars_ReleaseMotions(void) {
    s8 i;

    for (i = 0; i < 8; i++) {
        release_char_motion_record(gAvatarMotions[i]);
    }
    flCompact();
}

int gfx_decode_image_dispatch(char *, int, int, int);
void decode_motion_groups_20(s32 *, u8 *, s32 *, s32, s32);

/* Sets up the model slot of a lobby character (w[3] the slot, w[0xB98] the kind) and starts loading it.
   File 1 JP/US only. */
void load_avatar_model_resources(u8 *w) {
    Slot1468 *m;

    Loading_Request();
    w[0x54D] = 0;
    if (gOptions.useArchives == 0) {
        load_texture_list_file(w[0xB98], w[3] * 8 + 0x1000);
    }
    set_current_asset_registry_key(w[3] * 8 + 0x1000);
    flSetRenderState(0x15, 2);
    flSetRenderState(1, 0x800);
    flSetRenderState(0x12, 0x8000);
    flSetRenderState(0xC, 0);
    flSetRenderState(0x66, 1);
    flSetRenderState(0x62, 1);
    flSetRenderState(0, 0);
    flSetRenderState(2, 0);
    m = (Slot1468 *)((u32)gScreenWorkMem[0] + 0x8700);
    m += w[3];
    m->buf = record_pool_reserve(0x20, 0);
    m->blocks = (u32 *)m->blockTable;
    m->unk4 = (u32 *)m->unkA20;
    m->unk818 = m->unkC20;
    if (gOptions.useArchives == 0) {
        load_model_by_file_name(w[0xB98], -1, m, 2);
    } else {
        Avatar_LoadModelFile(w[3], w, m);
    }
}

/* Loads the avatar's motion file for its character and, if that worked, replaces the avatar slot's motion record
   with it.
   File 1 JP/US only. */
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

/* Copies the lobby camera spot's position, target and four more camera values into the camera globals.
   File 1 JP/US only. */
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

/* Each frame: with debug display 0x2B on, lets the debug camera move and prints the camera's values on lines 0x30 to
   0x33; otherwise sends the camera to the renderer.
   File 1 JP/US only. */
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

/* Reads the current USB keyboard key state into the lobby's keyboard snapshot.
   File 1 JP/US only. */
void populate_lobby_keyboard_snapshot_adapter(void) {
    hk_get_key_state(D_0062DCE8);
}

/* Starts archive member a0 on stream channel 0 when that channel's status is 0 or 5.
   File 1 JP/US + File 2 only. */
void start_music_if_idle(s32 a0) {
    s32 r = query_stream_channel(0, 0);

    if (r == 0 || r == 5) {
        start_ADXT_archive_member(0, a0, 0);
    }
}

/* Stops stream channel 0.
   File 1 JP/US + File 2 only. */
void stop_music(void) {
    stop_stream_channel(0);
}

/* Adds an overlay callback record of kind 38 and switches it on.
   File 1 JP/US only. */
void create_overlay_draw_item_26(void) {
    u8 *t = allocate_first_free_overlay_callback();

    if (t != NULL) {
        t[0] = 1;
        t[1] = 1;
        F(s16, t, 0x22) = 0x26;
        F(s32, t, 0x30) = 1;
    }
}


/* Takes the first unused of the eight pool nodes, marks it used and returns it; returns null when all eight are in
   use.
   File 1 JP/US only. */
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

/* Takes a node from the pool and fills it with the 0x34-byte record src and two bytes a and b; returns null when
   the pool is full.
   File 1 JP/US only. */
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

/* Turns a world position (x and z) into a cell of the 50-unit scene grid g; stores the cell and returns 1 when it
   lies inside the grid.
   File 1 JP/US only. */
s32 xz_to_grid_coords(s32 *cell, f32 *pos, NetGridMap *g) {
    f32 x;
    f32 z;

    if (pos == 0) {
        return 0;
    }
    x = (pos[0] - g->x) / 50.0f;
    z = (pos[2] - g->z) / 50.0f;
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
    if (x < 0.0f || !(x < g->w) || z < 0.0f || !(z < g->h)) {
        return 0;
    }
    return 1;
}

/* Reads the image file `name` into work memory and copies its header and 0x480 bytes of grid data into `dst`.
   File 1 JP/US only. */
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

/* Runs the start-up step that byte 0xE of o selects (identity request, notice, configuration choice, timed message,
   connection mode and the later steps up to 9).
   File 1 JP/US + File 2 only. */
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
    char warnText[0x300];           /* 0xA57C / 0x66B0: the login warning */
    u8 unk_0xA87C[BY_GAME(0xB57C - 0xA87C, 0x76BC - 0x69B0)];
    u8 unk_0xB57C[0x31C];           /* 0xB57C / 0x76BC */
} NetSessionTextWork;

/* The start-up's login step: registers the lobby server's notice handlers and the first data the login sends (the
   game's version and the network device's state), then fades in and logs in to the lobby server with the account's
   key and password.
   File 1 JP/US + File 2 only. */
void LobbyLogin_RunStep(NetSessionTextWork *w) {
    s16 vendor = 0;
    s16 product = 0;
    s16 kbReady = 0;
    s16 speed = 0;
    CNET_LOGIN login;
    CNET_FIRSTDATA first;

    switch (w->step) {
    case 0:
        cnLBS_Init_LoginLobbyServer();
        memset(w->unk_0xB57C, 0, sizeof(w->unk_0xB57C));
        memset(&w->warnLevel, 0, 0x1004);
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
        cnLBS_Set_CallBackNoticeEvent(0x24, Room_OtherLeftCallback);
        cnLBS_Set_CallBackNoticeEvent(0x25, RoomMember_Leave);
        cnLBS_Set_CallBackNoticeEvent(0xC, ChatBinary_OnReceive);
#ifdef VERSION_F2
        cnLBS_Set_CallBackNoticeEvent(0x2B, PlazaSettings_TakeChanged);
#endif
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
        if (D_003065A1[0] != 0) {
            kbReady |= 4;
        }
#endif
        strncpy(first.version, D_002F87F0, 0xA);
        first.state[4] = 0;
        first.state[5] = 0;
        first.state[0] = vendor;
        first.state[1] = product;
        first.state[2] = kbReady;
        first.state[3] = speed;
        first.state[6] = 0;
        first.state[7] = 0;
        cnLBS_Set_LoginFirstData(&first);
#ifdef VERSION_F2
        BattleResult_RecordF2(w);
#else
        record_battle_result(w);
        Movie_PlaySmallLoop();
        start_music_if_idle(0x3D);
#endif
        break;
    case 1:
        clear_overlay_callback_pool();
        create_predefined_modal_text_callback(0x51);
        fade_screen_in(0, 0xA);
        enable_special_black_overlay_pass();
        w->step++;
        break;
    case 2:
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

/* Shows a three-line notice until the confirm button is pressed, then hands back to the caller by setting its mode
   to 2 and restarting.
   File 1 JP/US + File 2 only. */
void show_three_line_notice(u8 *obj) {
    NoticeWidget *w = (NoticeWidget *)obj;

    switch (w->step) {
    case 0:
        w->step++;
        break;
    case 1:
        if (input_pressed(0x20)) {
            w->step++;
        }
        ui_draw_set_color(0);
        draw_lobby_text(0xDC, 0x104, 2, D_005F2860);
        draw_lobby_text(0xD2, 0x11B, 2, D_005F2880);
        draw_lobby_text(0xD2, 0x132, 2, gPressCircleText);
        break;
    case 2:
        w->step++;
        break;
    case 3:
        w->unk_0xE = 2;
        w->step = 0;
        break;
    }
}

/* Whether a notice of the given level (0 to 4) may be shown for the account state in gLobbyEntryKind (0 to 3): level 0
   always, level 4 for every state, the levels between for the states listed in each case. What the states mean is not
   known.
   File 1 JP/US + File 2 only. */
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

/* The start-up's login warning step: shows the server's warning message when its level calls for it (after the
   seconds it asks to wait, until the confirm button), else hands it to the message screen, then tells the server it
   was seen.
   File 1 JP/US + File 2 only. */
void LoginWarning_RunStep(NetSessionTextWork *w) {
    switch (w->step) {
    case 0:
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
        if (is_fade_idle() != 0) {
            w->step++;
            clear_overlay_callback_pool();
            enable_special_black_overlay_pass();
            fade_screen_in(0, 0xA);
        }
        break;
    case 2:
        if (is_fade_idle() != 0) {
            w->step++;
            w->timer = 0x1E;
        }
        break;
    case 3:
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
            if (input_pressed(0x20) != 0) {
                w->step++;
                request_bank12_sound_by_event(1);
            }
            ui_draw_set_color(4);
#ifdef VERSION_F2
            ui_draw_set_size(0x14);
#endif
            draw_lobby_text(0xD2, 0x160, 2, gPressCircleText);
        }
        break;
    case 5:
        w->step++;
        fade_screen_out(0, 0xA);
        break;
    case 6:
        if (is_fade_idle() != 0) {
            w->step++;
            start_request_timeout();
            cnLBS_Answer_LoginWarningMessage(1);
        }
        break;
    case 7:
        wait_request_or_leave();
        break;
    }
}

/* The start-up's patch step: reads the patch information, fades out, runs the network screens that apply the patch
   until they finish (or fail), then reports the patch done to the server and goes back to the lobby screen.
   File 1 JP/US + File 2 only. */
void LobbyPatch_RunStep(s8 *w) {
    s32 r;

    switch (w[0xF]) {
    case 0:
        w[0xF]++;
        w[BY_GAME(0x456, 0x45A)] = 0;
        cnLBS_Get_PatchInformation(w + BY_GAME(0xB898, 0x79D8));
        ms_net_patch_set_init();
        fade_screen_out(0, 0xA);
        break;
    case 1:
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
        w[0xF]++;
        load_missing_lobby_textures(0, 0, 0);
        clear_frame_callbacks();
        register_unique_render_callback_up(draw_overlay_pool_and_avatars);
        break;
    case 4:
        w[0xF]++;
        w[BY_GAME(0x456, 0x45A)] = 1;
        start_request_timeout();
        cnLBS_Answer_PatchFinish();
        break;
    case 5:
        wait_request_or_leave();
        break;
    case 6:
        w[0xF]++;
        load_missing_lobby_textures(0, 0, 0);
        clear_frame_callbacks();
        register_unique_render_callback_up(draw_overlay_pool_and_avatars);
        break;
    case 7:
        w[BY_GAME(0x456, 0x45A)] = 1;
        enter_screen_mode(1);
        break;
    }
}

/* The start-up's account step: reads the accounts the login server returned (ids, handles and mini data) into the
   configuration list, lets the player choose one (or goes straight to the dictionary step when there is none), and
   logs in to it with this save's play statistics.
   File 1 JP/US + File 2 only. */
void AccountChoice_RunStep(NetFrontWork *w) {
    NetMiniData mini;
    s32 i;
    s32 slot;
    u8 *rec;
    ConfigList *list;

    switch (w->step2) {
    case 0:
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
        w->step2++;
        memset(w->unk8D0, 0, sizeof(w->unk8D0));
        clear_overlay_callback_pool();
        enable_special_black_overlay_pass();
        fade_screen_in(0, 0xA);
        break;
    case 2:
        if (is_fade_idle() != 0) {
            w->step2++;
        }
        break;
    case 3:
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
        fade_screen_out(0, 0xA);
        w->step2++;
        clear_overlay_callback_pool();
        enable_special_black_overlay_pass();
        break;
    case 5:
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
    case 8:
        wait_request_or_leave();
        break;
    case 7:
        w->step2++;
        start_request_timeout();
        memset(&mini, 0, sizeof(mini));
        build_play_statistics(&mini);
        mini.id = D_008B90A8[0];
        mini.kind = D_008B90AA[0];
        mini.sub = D_008B90A7[0];
        mini.scenario = D_00306645[0];
        w->unkC = mini.id;
        w->unk9 = mini.kind;
        w->unk8 = mini.sub;
        cnLBS_Send_LoginUserAccount(D_008B9120, D_008B9128, &mini);
        break;
    }
}

void create_modal_for_tagged_text(u8, void *);

/* Shows a tagged text message for up to 300 frames with a fade; the confirm button (once under 240 frames are
   left) or the timer ends it and the screen fades out.
   File 1 JP/US + File 2 only. */
void show_timed_message(s8 *w) {
    switch (w[0xF]) {
    case 0:
        w[0xF]++;
        *(s16 *)(w + 0x16) = 0x12C;
        create_modal_for_tagged_text(0, w + BY_GAME(0x5C8, 0x5E4));
        enable_special_black_overlay_pass();
        fade_screen_in(0, 0xA);
        break;
    case 1:
        (*(s16 *)(w + 0x16))--;
        if (*(s16 *)(w + 0x16) > 0) {
            if (*(s16 *)(w + 0x16) < 0xF0 && input_pressed(0x20) != 0) {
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
/* Leaves the lobby's connect screen: step 1 enters screen mode 0 the first time (unless there is one account only),
   else sends the widget on to state 6.
   File 2 only. */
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
/* Leaves the lobby's connect screen: step 1 records from AccountList_GetKinds which way it was reached (D_008B90A3,
   gLobbyEntryKind), then enters screen mode 0 the first time, else sends the widget on to state 6.
   File 1 JP/US only. */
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

/* Steps the top information notice: asks the server for it, shows its message when this player's level says so,
   and waits for the confirm (circle) button.
   File 1 JP/US + File 2 only. */
void TopInfo_StepNotice(NetSessionTextWork *w) {
    switch (w->step) {
    case 0:
        w->step++;
        start_request_timeout();
        cnLBS_Read_TopInformation(FrontEnd_OnAnswerSubStepOr7);
        break;
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        w->step++;
        cnLBS_Get_TopInformation(&w->level);
        break;
    case 3:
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
        if (is_fade_idle()) {
            w->step++;
            w->timer = 0x4C;
            create_modal_for_tagged_text(0x14, w->message);
        }
        break;
    case 5:
        if (w->timer != 0) {
            w->timer--;
            if ((s8)w->timer < 0) {
                w->timer = 0;
            }
        } else {
            if (input_pressed(0x20)) {
                w->step++;
                request_bank12_sound_by_event(1);
                fade_screen_out(0, 0xA);
            }
            ui_draw_set_color(4);
#ifdef VERSION_F2
            ui_draw_set_size(0x14);
#endif
            draw_lobby_text(0xD2, 0x160, 2, gPressCircleText);
        }
        break;
    case 6:
        if (!is_fade_idle()) {
            break;
        }
        clear_overlay_callback_pool();
        enable_special_black_overlay_pass();
        /* fall through: step 7 leaves the same way */
    case 7:
        w->unk_0xE = 7;
        w->step = 0;
        break;
    }
}

/* The start-up's last login step: sends this save's mini data, downloads the file list, asks for the personal
   records of the profiles that have one, then (for a new account) starts the avatar scene and the contact list, and
   tells the server the login is finished before handing over to the lobby.
   File 1 JP/US + File 2 only. */
void LoginFinish_RunStep(NetFrontWork *w) {
    NetMiniData mini;
    u32 i;
    s32 n;

    switch (w->step2) {
    case 0:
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
            if (--w->countdown < 0) {
                w->step3++;
            }
            break;
        case 2:
            start_request_timeout();
            w->awaitedRequest = BY_GAME(0xC, 0xD);
            memset(&mini, 0, sizeof(mini));
            build_play_statistics(&mini);
            mini.id = D_008B90A8[0];
            mini.kind = D_008B90AA[0];
            mini.sub = D_008B90A7[0];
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
            wait_request_or_leave();
            break;
        }
        break;
    case 1:
        w->step2++;
        start_request_timeout();
        async_request_begin(gOptionsWorkMemory[6] + BY_GAME(0x17640, 0x2100),
                            BY_GAME(Download_TakeList, Download_TakeFiles));
        break;
    case 2:
        wait_request_or_leave();
        break;
    case 3:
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
        wait_request_or_leave();
        break;
    case 5:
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

/* Runs the step of the configuration chooser: 0 sets it up, 1 chooses, 2 confirms a named configuration, 3 a
   default one; -1 for any other step.
   File 1 JP/US + File 2 only. */
s32 dispatch_config_selection_modes(u8 *w) {
    s8 *step = (s8 *)(w + BY_GAME(0x8D0, 0x8F8));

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

/* Step 0 of the configuration chooser: with step[4] set, or no configuration saved (gLoginUsers), it goes straight on
   to naming a new one (step 3); otherwise it lays out the list and its menu widgets and goes on to choosing (step 1).
   File 1 JP/US + File 2 only. */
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

/* Step 1 of the configuration chooser: moves the cursor over the three configurations; on confirm it copies the
   chosen one's name into D_0062E124 and, two frames later, goes on to confirm it (step 2) when it has a user id,
   else to naming it (step 3; sub step 4 when it already has a name).
   File 1 JP/US + File 2 only. */
s32 choose_config_and_route(void *w, s8 *s) {
    switch (s[1]) {
    case 0:
        if (cursor_nav_byte((u8 *)s + BY_GAME(6, 7), 2, 2) == 0 && input_pressed(0x20) != 0) {
            s[1]++;
            *(s32 *)(s + 0x18) = 2;
            request_bank12_sound_by_event(1);
            strcpy(D_0062E124, gLoginUsers.names[s[BY_GAME(6, 7)]]);
        }
        break;
    case 1:
        if (--*(s32 *)(s + 0x18) < 0) {
            s[1]++;
        }
        break;
    case 2: {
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

/* Shows an error notice for 60 frames, closes the modal with id 0x4C, waits 60 more frames, then returns 1.
   File 1 JP/US + File 2 only. */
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

/* A box of count buttons over the front end (cursor unk43C): circle confirms (unk43F), cross by kind: 0 closes the
   box at once, 1 moves the cursor to the last button, 2 nothing. Returns 1 once closed.
   File 1 JP/US + File 2 only. */
s32 run_confirm_choice_box(NetFrontWork *w, NetConfirm *c, u8 count, u8 kind) {
    switch (c->step) {
    case 0:
        c->step++;
        c->wait = 0x10;
        break;
    case 1:
        if (--c->wait < 0) {
            c->step++;
        }
        break;
    case 2:
        if (input_pressed(0x20) != 0) {
            c->step++;
            request_bank12_sound_by_event(1);
            w->unk43F = 1;
            c->wait = 8;
        } else if (input_pressed(0x10) != 0) {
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
        if (--c->wait < 0) {
            c->step++;
            w->unk443 = 1;
            c->wait = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 4:
        if (--c->wait < 0) {
            return 1;
        }
        break;
    case 5:
        if (--c->wait < 0) {
            w->unk43C = -1;
            return 1;
        }
        break;
    }
    return 0;
}

/* Creates the menu widgets of layout id from its two lists (D_005DE3F0 and D_005DE4C0), each placed by its position
   entry in D_005DE4F0, and clears the dialog's answer (gModalCloseId to -1).
   File 1 JP/US + File 2 only. */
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

/* Answer to the lobby request awaited as 0xC (File 1) or 0xD (File 2): when it ends with success or -1, clears it
   and moves the second step counter on one.
   File 1 JP/US + File 2 only. */
void FrontEnd_OnAnswerSubStepOn(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0xC, 0xD)) {
        if (res.val == 0 || res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        }
    }
}

/* Raises the server-message block flag (gServerMessageBlocked) on lobby screens 0xB and 0xD, or on screen 4 when byte 3
   of the server record is set.
   File 1 JP/US only. */
void ServerMessage_BlockOnScreens(void) {
    if (((s8 *)gLobbyRecord)[3] == 0) {
        if (gNetFront[0] == 0xB || gNetFront[0] == 0xD) {
            gServerMessageBlocked[0] = 1;
        }
    } else if (gNetFront[0] == 4) {
        gServerMessageBlocked[0] = 1;
    }
}

/* The answer to a request: sets gServerNoticeFlag to 1 and reads the server's message.
   File 1 JP/US + File 2 only. */
void flag_server_notice_1(CNET_RES res) {
    if (gNetFront[0] != 6) {
        gServerNoticeFlag[0] = 1;
        cnLBS_Get_ServerMessage(gNetFrontServerMessage);
    }
}

/* Fetches one chat message from the lobby server and adds it to the chat log.
   File 1 JP/US only. */
void Chat_FetchMessage(CNET_RES res) {
    ChatMsg m;

    cnLBS_Get_ChatMessage(&m);
    ChatLog_AddMessage(m.from, m.x, m.msg, m.a, m.b, m.c, m.d);
}

/* Clears the notice record, reads the session's received text message into it and marks it set.
   File 1 JP/US + File 2 only. */
void capture_session_text_notice(CNET_RES res) {
    u8 buf[32];

    memset(D_006397AC, 0, 0x31C);
    cnLBS_Get_RecvMessage(buf, D_006397AD, D_006397BE);
    D_006397AC[0] = 1;
}

/* In lobby mode 5, fetches the server's message and sets the notice state to 2.
   File 1 JP/US + File 2 only. */
void mark_mode5_notice_state2(CNET_RES res) {
    if (gNetFront[0] != 6 && gNetFront[0] == 5) {
        cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        gNetFrontVars.failState = 2;
    }
}

/* The answer to a request: sets gServerNoticeFlag to 2 and reads the server's message.
   File 1 JP/US + File 2 only. */
void flag_server_notice_2(CNET_RES res) {
    if (gNetFront[0] != 6) {
        gServerNoticeFlag[0] = 2;
        cnLBS_Get_ServerMessage(gNetFrontServerMessage);
    }
}

/* Stores the joined-users record of the room just received (cnet's last receive number) in the plaza list.
   File 1 JP/US only. */
void store_plaza_joined_users(void) {
    u16 n;

    cnetGet_Room_LastRecvNumber(&n);
    Lobby_ReadPlazaJoinedUsers(n, gPlazaList + (n - 1) * 0x15C + 2);
}

/* Stores the joined-users record of the room just received in the lobby list.
   File 1 JP/US only. */
void store_lobby_joined_users(void) {
    u16 n;

    cnetGet_Room_LastRecvNumber(&n);
    Lobby_ReadLobbyJoinedUsers(n, gLobbyList + (n - 1) * 0x15C + 2);
}

/* Stores the name of the room just received in its PlazaInfo entry.
   File 1 JP/US only. */
void store_room_name(void) {
    u16 n;

    cnetGet_Room_LastRecvNumber(&n);
    Lobby_ReadRoomName(n, PlazaInfo + (n - 1) * 0x15C + 0x18);
}

/* Stores the joined users of the room just received in its PlazaInfo entry.
   File 1 JP/US only. */
void store_room_joined_users(void) {
    u16 n;

    cnetGet_Room_LastRecvNumber(&n);
    Lobby_ReadRoomJoinedUsers(n, PlazaInfo + (n - 1) * 0x15C + 2);
}

/* Stores the lobby status of the room just received in its PlazaInfo entry.
   File 1 JP/US only. */
void store_lobby_status(void) {
    u16 n;

    cnetGet_Room_LastRecvNumber(&n);
    cnLBS_Get_RoomPasswordInfo(n, PlazaInfo + (n - 1) * 0x15C + 0xF);
}

/* A session callback that does nothing.
   File 1 JP/US only. */
void empty_registered_session_callback(void) {
}

/* In lobby mode 3, the first time only, sets the latch and fetches the server's message.
   File 1 JP/US + File 2 only. */
void latch_mode3_event(CNET_RES res) {
    if (gNetFront[0] != 6 && gNetFront[0] == 3 && D_0062E688[0] == 0) {
        D_0062E688[0] = 1;
        cnLBS_Get_ServerMessage(gNetFrontServerMessage);
    }
}

/* On lobby screens 3, 4 and 13 (14 in File 2), once and while no block flag is set, latches the event and fetches
   the server message.
   File 1 JP/US + File 2 only. */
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

/* In lobby mode 4, reads the last received room number and the user who joined the match entry.
   File 1 JP/US only. */
void MatchEntry_ReadJoin(CNET_RES res) {
    u16 n;

    if (gNetFront[0] == 4) {
        cnetGet_Room_LastRecvNumber(&n);
        cnLBS_Get_MatchEntryJoinUser(n, D_0062E682, D_0062E684);
    }
}

/* Reads the chat binary: kind 0 stores its value in D_0062EBA9; kind 1 on screen 0xE (0xC in File 2) is passed to
   Chat_AppendChunk.
   File 1 JP/US + File 2 only. */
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

/* The lobby server's answers while logging in (res.val -1 for a refusal, res.id which answer). Answer 4 asks for the
   login warning, 1 moves on to step 3 (straight on, or by step 7 when the account state gLobbyEntryKind is set), 2
   keeps the decided user ID, handle and mini data and copies the ID and handle aside, 5, 3 and 0 move to steps 1, 8 and
   5. File 2 also takes answer 12: the two values of the server's notice, as counts of half seconds (x 30 frames, not
   below 0), around Lobby_GetTimeLimit. A refusal with id 7 or 8 shows the server's message (the notice kind 1 or 2) and
   id 9 goes to screen mode 4.
   Both games: File 2 adds answer 12, which makes its switch a chain of tests instead of a jump table.
   File 1 JP/US + File 2 only. */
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

/* Answer to a lobby request: on success moves the second step counter on one; otherwise sets it to 7.
   File 1 JP/US + File 2 only. */
void FrontEnd_OnAnswerSubStepOr7(CNET_RES res) {
    if (gNetFront[0] != 6) {
        if (res.val == 0) {
            gNetFrontStep2[0]++;
        } else {
            gNetFrontStep2[0] = 7;
        }
    }
}

/* Calls Cnet_GetAnnexPlayerCount with gAnnexPlayerCount.
   File 1 JP/US only. */
void Annex_ReadPlayerCount(void) {
    Cnet_GetAnnexPlayerCount(gAnnexPlayerCount);
}

void LobbyRecord_CopyPersonal(void *);

typedef struct { char id[8]; char handle[0x14]; u8 prop[0xF0]; } NetLeaver;
void cnLBS_Get_RoomLeaveUser(NetLeaver *);

/* A lobby callback: someone else left the room. It does not read the result.
   File 1 JP/US + File 2 only. */
void Room_OtherLeftCallback(NetResult r) {
    NetLeaver u;
    s32 i;
    u8 *e;

    if (gNetFront[0] != BY_GAME(0xE, 0xC)) {
        return;
    }
    cnLBS_Get_RoomLeaveUser(&u);
    for (i = 0; i < 4; i++) {
        e = (u8 *)gNetFront + i * 0x3A8;
        if (*(s8 *)(e + BY_GAME(0x2C24, 0x2E6C)) == 0) {
            strcpy((char *)e + BY_GAME(0x2C24, 0x2E6C), u.id);
            strcpy((char *)e + BY_GAME(0x2C2C, 0x2E74), u.handle);
            memcpy(e + BY_GAME(0x2C40, 0x2E88), u.prop, 0xF0);
            break;
        }
    }
    for (i = 0, e = (u8 *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048)); i < 4; i++, e += 0x820) {
        if (*(s8 *)(e + 4) == 0) {
            strcpy((char *)e + 4, u.id);
            e[0] = 1;
            e[1] = 1;
            break;
        }
    }
}

#ifdef VERSION_F2
/* the front end work moved up by i rooms, so that rec[0] is listed room i */
#define ROOM_AT(i) ((NetListedView *)(gNetFront + (i) * sizeof(NetRoomRec)))

/* Takes a player who joins our room (File 1's Room_TakeJoiner): on screen 5 it only tells the joiner 2. On screens
   4 and 0xE, when one of the members already plays the same character (kinds alike and ids the same, or id 0x5B of
   one kind against id 6 of the other), it tells the joiner 1 (refused); otherwise it tells it 0, puts it in the
   first free member place and, on screen 0xE, sends the room's property to the lobby again.
   File 2 only. */
void RoomMembers_TakeJoiner(void) {
    s32 msg[2];
    NetLeaver u;
    struct {
        u8 unused[16];         /* match: the frame keeps 0x10 bytes below the copy */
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
        /* match: the four tests jump to one answer, as the original's do */
        clash:
            if (D_0062EB7E[0] != 0) {
                msg[1] = 1;
                LobbyReq_ChatData(&u, msg, 8, 0);
            }
            return;
        }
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
                attr |= D_003065A1[0] == 2 ? 0x20000 : 0x10000;
                cnLBS_Set_RoomProperty(attr, 0);
            }
        }
    }
}
#endif

/* On a server answer: with result 0 calls LobbyRecord_CopyPersonal, otherwise fetches the server message; either way it
   resets step 3 and advances step 2.
   File 1 JP/US + File 2 only. */
void PersonalRecord_OnAnswer(NetResult res) {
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

/* Answer to a lobby request: on success jumps to step 8 of the second counter; otherwise moves on one step and
   fetches the server's message.
   File 1 JP/US + File 2 only. */
void FrontEnd_OnAnswerSubStep8(CNET_RES res) {
    if (gNetFront[0] != 6) {
        if (res.val == 0) {
            gNetFrontStep2[0] = 8;
        } else {
            gNetFrontStep2[0]++;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* Starts a wait of 0xE10 frames and clears its time-out flag.
   File 1 JP/US + File 2 only. */
void start_request_timeout(void) {
    D_0062EB74[0] = 0;
    D_0062EB70[0] = 0xE10;
}

/* Counts the wait down by one frame; when it runs out sets the flag, enters screen mode 4 and returns 1.
   File 1 JP/US + File 2 only. */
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
    char id[3][8];
    char handle[3][17];
    char name[16];
    u8 unk6D;
    u8 pad6E[4];
    s16 error;
    u8 pad74[0x10];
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
extern s8 D_008B90AA[], D_008B90AB[];
extern u8 D_008B90A7[];
extern s16 D_008B90A8[];
void cnLBS_Set_BattleResult(void *src);
#ifndef VERSION_F2
/* GAME.BIN's get_stored_times, MatchPlayer_GetState and get_network_auxiliary_flag_byte, which NETWK.BIN's link
   knows only by address. */
#define get_stored_times func_822DA0
#define MatchPlayer_GetState func_8242F0
#define get_network_auxiliary_flag_byte func_824370
s8 MatchPlayer_GetState(s8 id);

/* Fills in the record of the match just played (BattleResult) and hands it to the lobby client to send; also copies
   the stage numbers to the screen (w) and sets unk439 when, in account state 3, a time is stored and
   get_network_auxiliary_flag_byte is 0.
   File 1 only: File 2's twin (BattleResult_RecordF2) also checks the boot information and fills more fields.
   File 1 JP/US only. */
void record_battle_result(ResultScreen *w) {
    BattleResult r;
    char handle[17];
    char id[9];
    s8 a;
    s8 b;
    s32 i;
    s32 n;
    s32 k;

    memset(&r, 0, sizeof(r));
    r.unk6D = D_008B910C[0];
    memcpy(r.name, D_008B9110, 16);
    get_stored_times(&r.time0, &r.time1);
    r.played = r.time0 != 0;
    r.unk1 = D_008B90A3[0];
    w->unkC = r.unk3 = D_008B90A8[0];
    w->unk9 = D_008B90AA[0];
    if (D_008B90AA[0] != 0) {
        r.unk3 += 8;
    }
    w->unk8 = D_008B90A7[0];
    r.unk2 = D_008B90AB[0];
    r.error = mcsls_get_error_code();
    for (i = 0, n = 0; i < 4; i++) {
        memset(id, 0, 9);
        memset(handle, 0, 17);
        MatchPlayer_Get(i, &a, &b, id, handle);
        if (id[0] != 0 && strcmp(id, (char *)D_008B9120) != 0) {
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

/* File 2's record_battle_result: fills in the record of the match just played and hands it to the lobby client to
   send. The times and the played flag are cleared when the game was started with one of the boot flags 1, 2 or 8 or
   with the online option at 0x25 set.
   match: the screen is taken as a plain pointer and given its type in a local; the boot information is read as
   bytes through a pointer declared last (its flags at 1, the online option at 0x25). With BootInfo's members the
   code is two instructions longer. The state MatchPlayer_GetStateByCode returns is tested as a signed byte (the
   caller narrows it before the test).
   File 2 only. */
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
    w->unkC = r.unk3 = D_008B90A8[0];
    w->unk9 = D_008B90AA[0];
    if (D_008B90AA[0] != 0) {
        r.unk3 += 8;
    }
    w->unk8 = D_008B90A7[0];
    r.unk2 = D_008B90AB[0] - 1;
    r.unk6E = D_0086BDF0[0];
    r.unk6F = D_0086BDF1[0];
    r.error = get_session_status_code();
    r.sendPeaks[0] = gMcsPeakQueueSize;
    r.sendPeaks[1] = gMcsSendPeaks[0];
    r.sendPeaks[2] = gMcsSendPeaks[1];
    r.sendPeaks[3] = gMcsSendPeaks[2];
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

/* Which kinds the accounts (gAccountList, 0x104 bytes each, gAccountCount of them) have: 1 for state 1 or 3, 2 for
   state 2 or 3.
   File 1 JP/US only. */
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

/* Allocates an overlay callback slot that runs Caption_DrawFromTable to draw a caption from a table, a code and a row
   pointer.
   File 1 JP/US + File 2 only. */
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

/* Draws the caption text for a table, a code and the row's index (0 when there is no row).
   File 1 JP/US + File 2 only. */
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

/* Draws caption text number index of table at the place of D_005DE510 (x) and D_005DE514 (y), while D_0062E680 is
   set.
   File 1 JP/US + File 2 only. */
void draw_caption_text(u8 table, u8 place, u8 index) {
    if ((s8)D_0062E680[0] != 0) {
        draw_tagged_text_sized(D_005DE510[place][0], D_005DE514[place][0], 0.0f, 0.0f, 22.0f,
                (u8 *)D_005DE180[table][index]);
    }
}

#ifdef VERSION_F2
/* File 2 only. */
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
/* File 1 JP/US only. */
NetMenuPos D_005DF090[63] = {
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
    { 120, 160 }, { 480, 160 }, { 11000, 95 },
};
#endif

/* the text drawer's work */
s32 split_text_into_segments(void);
void draw_text_segments(s32, f32, f32);

/* IsSjisLead: is Shift-JIS text lead.
   a Shift-JIS lead byte
   File 1 JP/US + File 2 only. */
static inline int IsSjisLead(s32 c) {
    u8 b = c;

    return (b >= 0x80 && b < 0xA0) || (b >= 0xE0 && b < 0x100);
}
/* Draws up to 26 pieces of text from (x, y), if it starts with a single-byte character (not a Shift-JIS lead).
   File 1 JP/US + File 2 only. */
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

/* draw_tagged_text_default_font with the glyph size (a) and the line height (b) given.
   File 1 JP/US + File 2 only. */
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

/* Opens list page id's widgets from its two tables, each watching obj, until the widget pool runs out.
   File 1 JP/US + File 2 only. */
void spawn_menu_widgets_from_table(s32 id, s32 unk38, void *obj, s32 unkB) {
    WidgetDef *d;
    NetWidget *o;

    D_0062E673[0] = 0;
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

/* Takes a free overlay pool entry and fills it from the widget definition d (kind, update function, channel); NULL
   when the pool is full.
   File 1 JP/US + File 2 only. */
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

/* A line of a list page (w->channel the page, w->unk3 the line), lit while the page has chosen it; page 8 only has
   gLobbyCount lines.
   File 1 JP/US + File 2 only. */
void draw_choice_row(NetWidget *w) {
    s8 *page = w->unk10;
    NetListLine *line;

    switch (w->step) {
    case 0:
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
        if (D_0062E673[0] == 2) {
            w->step = 2;
            w->unk5[0] = 0;
        } else if (D_0062E673[0] == 1) {
            release_overlay_callback_record(w);
        } else {
            if (w->channel == 8 && w->unk3 >= *(u16 *)gLobbyCount) {
                return;
            }
            line = D_005DDBD0[w->channel];
            if (line != NULL) {
                line += w->unk3;
                ui_draw_set_size(line->size);
                if (page[0] == w->unk3) {
                    ui_draw_set_color(0xF);
                    w->drawn = 1;
                } else {
                    ui_draw_set_color(0);
                    w->drawn = 0;
                }
                draw_lobby_text(line->x, line->y, line->align, line->text);
            } else {
                if (page[0] == w->unk3) {
                    w->drawn = 1;
                } else {
                    w->drawn = 0;
                }
            }
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

/* A line of a list page's text: w[2] the page, w[3] the line; lit (w[1]) while it is the chosen one (D_0062E677).
   Page 6 numbers its lines from D_0062E676.
   File 1 JP/US + File 2 only. */
void draw_scrolled_choice_row(s8 *w) {
    char buf[80];
    s8 chosen;
    NetListLine *line;

    switch (w[4]) {
    case 0:
        w[4]++;
        w[1] = 0;
    case 1:
        if (D_0062E673[0] == 2) {
            w[4] = 2;
            w[5] = 0;
        } else if (D_0062E673[0] == 1) {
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

/* Widget_CbIconAnim: widget callback icon motion.
   The animated icon beside a list page's lines: lit while the page has chosen its line, its frame moving back by
   unk3A each frame.
   File 1 JP/US + File 2 only. */
void Widget_CbIconAnim(NetWidget *w) {
    s8 *page = w->unk10;

    switch (w->step) {
    case 0:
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
        if (D_0062E673[0] == 2) {
            w->step = 2;
            w->unk5[0] = 0;
        } else if (D_0062E673[0] == 1) {
            release_overlay_callback_record(w);
        } else {
            if (page[0] == w->unk3) {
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

/* A label of a list page (w[2] the page, w[3] the label); labels 2 to 8 are the names of the found players' rows.
   File 1 JP/US + File 2 only. */
void draw_choice_labels(s8 *w) {
    s8 *page = *(s8 **)(w + 0x10);
    NetListLine *line;
    s32 n;

    switch (w[4]) {
    case 0:
        w[4]++;
        w[1] = 0;
    case 1:
        if (D_0062E673[0] == 2) {
            w[4] = 2;
            w[5] = 0;
        } else if (D_0062E673[0] == 1) {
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
                if (n < D_005FFF94[0]) {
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

/* Opens a modal message with a choice cursor for message a (b goes to the choice callbacks); File 2 picks another
   choice variant for messages 0x86, 0x88 and 0xAF.
   File 1 JP/US + File 2 only. */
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

/* Opens a two-choice dialog of the given kind: an overlay record that func_005511B0 runs, and its two choice cursors
   (create_two_modal_choice_cursor_callbacks). Clears the dialog's answer (gModalCloseId to -1).
   File 1 JP/US only. */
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
/* Adds the two cursor records (pictures 0x77 and 0x78) of a two-choice dialog of the given kind for its owner; both
   run update_modal_choice_cursor.
   File 1 JP/US only. */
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

/* Allocates an overlay task that draws a tagged-text modal for the given argument, and resets the modal counters.
   File 1 JP/US + File 2 only. */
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

/* Tells whether a widget belongs to the active channel: true if its channel equals the active one, or if the
   active one is 0x4C.
   File 1 JP/US + File 2 only. */
s32 Widget_ChannelMatches(u8 *o) {
    s8 v = gModalCloseId[0];
    if (v == o[2]) {
        return 1;
    }
    return v == 0x4C;
}

void draw_tagged_text_default_font(u8 *, f32, f32, f32);
s32 Widget_ChannelMatches(u8 *o);

/* A widget showing the page at w->unk10 (w->channel == 1: with the received handle above it) until the page's channel
   changes.
   File 1 JP/US + File 2 only. */
void draw_tagged_text_modal(NetWidget *w) {
    switch (w->step) {
    case 0:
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
            draw_lobby_text(0x140 - (s32)strlen((char *)D_006397AD) * 0x14 / 2 / 2, 0x4C, 2, D_006397AD);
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
/* Draws the windows for choosing and confirming the player's ID and handle name (File 1's
   draw_id_and_handle_windows, with the chosen row at the selection's byte 7 and the windows of kinds 3, 5 and 8
   moved by -0x1A): their rows of text ("ID:", "HN:", and the text for an empty one), then the status line.
   File 2 only. */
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
        if (gModalCloseId[0] == 0x4C) {
            w->step++;
            w->unk5[0] = 0;
            /* match: the answer is read again here because it is volatile (declared as File 1's file does) */
            if (gModalCloseId[0] != -1) {
                D_0062E66E[0] = 0;
            }
            return;
        } else if (w->unk3 != 0) {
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

/* Draws the text items starting at e one after another up to the item marked as last.
   File 1 JP/US + File 2 only. */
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

/* Draws the text item e with the string p in place of its own.
   File 1 JP/US + File 2 only. */
void draw_text_item(DrawItem *e, void *p) {
    ui_draw_set_color(e->color);
    ui_draw_set_size(e->size);
    draw_lobby_text(e->x, e->y, e->c, p);
}

/* Adds an overlay entry on channel chan that draws the room header label.
   File 1 JP/US + File 2 only. */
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
/* The room header's label record: takes its picture from D_005DF1B0 by the record's index and frees itself when
   there is none; a text label (picture bit 0x8000) draws D_008B90AC at (0x30, 0x38) instead.
   File 1 JP/US only. */
void draw_header_label(u8 *obj) {
    NetWidget *w = (NetWidget *)obj;
    u16 id;

    switch (w->step) {
    case 0:
        w->step++;
        w->drawn = 1;
        id = D_005DF1B0[w->unk3];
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

/* Turns on the special black overlay pass.
   File 1 JP/US + File 2 only. */
void enable_special_black_overlay_pass(void) {
    gNetBlackOverlay[0] = 1;
}

void ProgressBar_Draw(NetWidget *w);

/* Creates two overlay tasks for the progress bar and sets the bar's start value to 0 and its end to 100.
   File 1 JP/US + File 2 only. */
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

/* Dismisses the progress gauge by setting its value to 255.
   File 1 JP/US + File 2 only. */
void progress_gauge_dismiss(void) {
    gNetFrontVars.progress = 255.0f;
}

/* The bar and percentage shown while the progress counts up to 200: widget 0 the frame, widget 1 the bar, its width
   D_00239EB4 per unit, and the number in full width digits below.
   match: the progress is read again after each store into the widget because it is a member of gNetFrontVars, an
   object bigger than 8 bytes (match-rest, 2026-12-23).
   File 1 JP/US + File 2 only. */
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
        w->drawn = 1;
        w->flags = 0x200;
        w->x = D_0023B590[w->channel].x;
        w->y = D_0023B590[w->channel].y;
        w->unk3C = D_0023B598[w->channel].x;
        w->unk3E = D_0023B598[w->channel].y;
    case 1:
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
            draw_lobby_text(0x140 - len * 0x14 / 2 / 2, 0x136, 2, text);
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

/* Returns the work area at gScreenWorkMem[0] + 0x15540, which the functions below read as 0x48-byte records with names
   and labels. "Profile" is a guess: the same area also holds a file the lobby downloads (see unknowns.tsv).
   File 1 JP/US only. */
s32 resolve_session_profile_blob_workspace(void) {
    return gScreenWorkMem[0] + 0x15540;
}

typedef struct { u8 unk0[3]; char unk3[0x41]; s32 unk44; } ObRec48;

#ifdef VERSION_F2
s32 func_001C1EC0(s32);
/* Formats the name and number of profile record i (0 to 0xB) into a text buffer and returns it; returns 0 when i
   is above 0xB.
   File 2 only. */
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
/* Formats the name and number of profile record i (0 to 0xB) into a text buffer and returns it; returns 0 when i
   is above 0xB.
   File 1 JP/US only. */
char *resolve_profile_record_name(s8 i) {
    ObRec48 *r = (ObRec48 *)resolve_session_profile_blob_workspace();

    if (r[i].unk44 >= 0) {
        return r[i].unk3;
    }
    return 0;
}
#endif

typedef struct { u8 unk0[0x44]; s32 unk44; } ObRec48b;

/* Returns the text of profile record i from the session's profile data, or 0 when the record has none.
   File 1 JP/US only. */
char *resolve_profile_record_resource(s8 i) {
    ObRec48b *t = (ObRec48b *)resolve_session_profile_blob_workspace();
    char *text = (char *)t + 0xE08;

    return t[i].unk44 >= 0 ? text + t[i].unk44 : 0;
}

/* Returns byte 2 of leaderboard entry i when its key is set, otherwise 0.
   File 1 JP/US only. */
s8 read_profile_record_byte_two_when_valid(s8 i) {
    LbEntry *e = (LbEntry *)(i * (s32)sizeof(LbEntry) + resolve_session_profile_blob_workspace());

    if (e->key >= 0) {
        return e->unk2;
    }
    return 0;
}

#ifdef VERSION_F2
/* Returns byte 1 of profile record i when the record is in use, else 0 (File 2 has no such byte and always returns
   0).
   File 2 only. */
s8 read_profile_record_byte_one_when_valid(s8 i) {
    return 0;
}
#else
/* Returns byte 1 of profile record i when the record is in use, else 0 (File 2 has no such byte and always returns
   0).
   File 1 JP/US only. */
s8 read_profile_record_byte_one_when_valid(s8 i) {
    LbEntry *e = (LbEntry *)(i * (s32)sizeof(LbEntry) + resolve_session_profile_blob_workspace());

    if (e->key >= 0) {
        return e->unk1;
    }
    return 0;
}
#endif

/* Returns the address of label record i inside the session profile blob.
   File 1 JP/US only. */
u8 *resolve_profile_label_record(s8 i) {
    return (u8 *)resolve_session_profile_blob_workspace() + i * 32 + 0xDA8;
}

/* Returns the profile blob's signed mode byte (File 2 has none and returns 0).
   File 1 JP/US + File 2 only. */
s32 read_profile_blob_signed_mode_byte(void) {
#ifdef VERSION_F2
    return 0;
#else
    return ((s8 *)resolve_session_profile_blob_workspace())[0xD83];
#endif
}

/* Returns the count byte of selection entry i in the system save.
   File 1 JP/US only. */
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
/* The chosen entry of slot i's list; with none chosen, 4 if the list is not empty and -1 if it is.
   File 1 JP/US only. */
s32 resolve_current_selection_entry(s8 i) {
    SlotList *e = &((SlotWork *)gSystemSave)->slots[i];
    u8 sel = ((SlotWork *)gSystemSave)->slots[i].sel;

    if (sel == 0) {
        if (e->list[0] != 0) {
            goto present;   /* written so: a plain if/else compiles to a conditional move here */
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

/* Picks the next session variant into D_002F88B6 for the selected slot list: with nothing chosen, D_00306645 * 16;
   at the list's last step, a random one of the chosen record's last ids; else a random id of the record not chosen
   before (any of its ids when all were).
   File 1 only. */
/* right length, 21 of 104 words differ: the chosen index sits in v1 and the slot list in a0, the original has a2/v1.
   Declaration orders, types and access forms searched. The original computes the slot's address (+ 0x4154) after
   reading sel through the base; six access views tried.
   File 1 JP/US only. */
#ifdef NON_MATCHING
void Session_PickVariant(s32 blob) {
    s32 k;
    SlotList *e;
    s32 sel;
    VariantRec *rec;
    s32 n;
    s8 *ids;
    s32 i;
    s32 j;
    s8 r;
    s8 left[16];

    k = get_selected_room_field(0);
    sel = ((SlotWork *)gSystemSave)->slots[k].sel;
    e = &((SlotWork *)gSystemSave)->slots[k];
    if (sel == 0) {
        r = D_00306645[0] << 4;
    } else {
        rec = &((VariantRec *)blob)[e->list[sel]];
        if (e->unk0[1] - 1 <= sel) {
            r = rec->last[random_number(1) % rec->nlast] - 1;
        } else {
            ids = rec->ids;
            n = 0;
            for (i = 0; i < rec->n; i++) {
                for (j = 0; j < sel; j++) {
                    if (e->list[1 + j] == ids[i] - 1) {
                        break;
                    }
                }
                if (j == sel) {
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
#endif

/* Returns a signed byte of selection entry i in the system save.
   File 1 JP/US only. */
s8 read_first_selection_entry_signed_byte(s8 i) {
    return ((s8 *)(gSystemSave + i * 12))[0x4157];
}

void ui_draw_set_color(s16);

/* Sets the lobby text colour to kind (the switch passes every kind on unchanged).
   File 1 JP/US only. */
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

/* Sets the lobby text size to 20 by 20.
   File 1 JP/US only. */
void set_text_cell_20(void) {
    set_font_glyph_sizes(0x14, 0x14);
}

/* Does nothing and returns 0.
   File 1 JP/US + File 2 only. */
s32 Softkey_free_0(void) {
    return 0;
}

#ifndef VERSION_F2   /* File 2's Softkey_free_1 is its own copy, in soft_keyboard_steps_f2.c */
/* Does nothing and returns 0.
   File 1 JP/US only. */
s32 Softkey_free_1(void) {
    return 0;
}
#endif

/* Remembers the soft keyboard, clears its flag byte and, in File 2, sets the USB keyboard's repeat rate and
   empties its read buffer.
   File 1 JP/US + File 2 only. */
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

/* sk_key_repeat: soft keyboard, key repeat.
   Key repeat for the on-screen keyboard: the buttons newly pressed (trig), or, after 10 frames and then every 3
   (File 2: 2), those of them still held. sk_key_repeat(0, 0) stops the repeat.
   File 1 JP/US + File 2 only. */
u32 sk_key_repeat(u32 held, u32 trig) {
    u32 r = trig & 0xF0CFF;

    if (r != 0) {
        ((NetPadRepeat *)lpSKey)->repeatKeys = r;
        ((NetPadRepeat *)lpSKey)->repeatWait = 0xA;
    } else if ((trig = held & 0xF0CFF) == 0) {
        r = 0;
        ((NetPadRepeat *)lpSKey)->repeatKeys = 0;
    } else {
        ((NetPadRepeat *)lpSKey)->repeatWait--;
        r = 0;
        if (((NetPadRepeat *)lpSKey)->repeatWait <= 0) {
            ((NetPadRepeat *)lpSKey)->repeatWait = BY_GAME(3, 2);
            r = ((NetPadRepeat *)lpSKey)->repeatKeys &= trig;
        }
    }
    return r;
}

/* Types a key: while the pad has the keyboard (skbActive 1), the on-screen key goes to the symbol list's own input
   (symbolMode), or to sk_moji_input while converting or while the cursor is on the grid; while the USB keyboard has
   it, hk_kbd_input_sub types the USB key instead. Offsets: skbActive, symbolMode, converting, offGrid (keyboard.h).
   File 1 JP/US + File 2 only. */
// src: MH1 0x00209B80 (the code of sk_cmd_input; calls sk_key_repeat, sk_moji_input, hk_kbd_input_sub,
// sk_yn_kigou_func)
// File 1 JP/US + File 2 only.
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
   Types the example phrase of the keyboard's phrase palette into the text; File 2 sounds 5 when the phrase is empty.
   File 2 only. */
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
/* Types the example phrase of the keyboard's phrase palette into the text. */
// sk_reibun_input: soft keyboard, input fixed phrase.
//! @bug sk_reibun_input hands the phrase pointer to strcpy without testing it for zero; File 2 tests it and sounds 5,
//! which shows the later code knew the pointer could be empty.
// File 1 JP/US only.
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

/* A marker beside a list line: set up, then each frame shown (drawn flag 1) while the watched page's chosen line
   (page[0]) is not this widget's line (w[3]), and hidden when it is; on page 6 also hidden for lines past the list's
   end.
   File 1 JP/US + File 2 only. */
void show_unchosen_entry_marker(s8 *w) {
    s8 *page = *(s8 **)(w + 0x10);

    switch (w[4]) {
    case 0:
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
        if (D_0062E673[0] == 2) {
            w[4] = 2;
            w[5] = 0;
        } else if (D_0062E673[0] == 1) {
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

/* A choice arrow beside a list: set up, then each frame hidden while D_0062E673 is set (and removed), or by kind:
   hidden when the list's chosen line (page[0]) is the arrow's end (0 for unk3 0, else unkB - 1); the lists of kinds
   6, 8, 10 and 17 use their own first-line and count values instead (hidden at the top, or when no more lines are
   below), and kind 2 is shown only while D_0062EB08 is 0; its brightness follows a sine wave. File 2 adds kinds 0x22
   and 0x23, which read a list dialog's count and first line.
   File 1 JP/US + File 2 only. */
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
        w->step++;
        w->unk8 = 0x14;
        w->unk9 = 0;
        *(s8 *)&w->unkA = -1;
        w->fadeSpeed = 0;
        w->flags |= 0x80;
        /* fallthrough */
    case 1:
        w->drawn = 1;
        if (D_0062E673[0] != 0) {
            release_overlay_callback_record(w);
            break;
        }
        switch (w->channel) {
        case 8:
            if (w->unk3 == 0) {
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
            if (w->unk3 == 0) {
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
            if (w->unk3 == 0) {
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
            if (w->unk3 == 0) {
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
            if (w->unk3 == 0) {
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
            if (w->unk3 == 0) {
                if (!cur) {
                    w->drawn = 0;
                }
            } else if (cur == last) {
                w->drawn = 0;
            }
            break;
        }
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
/* Opens the popup menu when the pad's 0x8000 button is pressed (and none is open, no keyboard, the page has items):
   allocates its two widgets, which run run_popup_menu_cursor, and sets flag 0x42C.
   File 1 JP/US + File 2 only. */
void open_popup_menu_on_button(s8 *w) {
    u8 *list = select_popup_menu_items();
    u8 *arrow;

    if (w[BY_GAME(0x456, 0x45A)] != 0 && w[BY_GAME(0x962, 0x98A)] != 0 && SoftKeyboard_alive_check() == 0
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

/* Sets the avatar's action number to kind and starts that action's motion.
   File 1 JP/US only. */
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
/* Carries out the popup menu's chosen item (byte 0x42D): the member page, user search, mailbox, a message box, a
   transaction or a screen change; a message box also sets flag 0x42C until it ends.
   File 2 only. */
void run_chosen_popup_item(s8 *w) {
    w[0x42C] = 0;
    switch (w[0x42D]) {
    case 2:
        MemberPage_Open();
        clear_overlay_callback_pool();
        break;
    case 1:
        reset_to_frontend_mode_11(w);
        break;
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
/* Carries out the popup menu's chosen item (byte 0x42D): the member page, user search, mailbox, a message box, a
   transaction or a screen change; a message box also sets flag 0x42C until it ends.
   File 1 JP/US only. */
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
    case 4:
        FrontEnd_SetMode3(w);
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
        MessageBox_Run(w);
        break;
    case 0:
    case 7:
        break;
    }
}
#endif

/* A message that waits, takes a button and closes.
   File 1 JP/US + File 2 only. */
void msgbox_task_notice(s8 *w) {
    switch (w[0x430]) {
    case 0:
        w[0x430]++;
        w[0x431] = 8;
        if (w[0x42D] == 5) {
            create_predefined_modal_text_callback(0x1F);
        } else {
            create_predefined_modal_text_callback(-0x76);
        }
        break;
    case 1:
        w[0x431]--;
        if (w[0x431] < 0) {
            w[0x430]++;
        }
        break;
    case 2:
        if (input_pressed(0x8010) != 0) {
            w[0x430]++;
            w[0x431] = 8;
            request_modal_close_by_id_or_all_marker(0x4C);
            request_bank12_sound_by_event(2);
        }
        break;
    case 3:
        w[0x431]--;
        if (w[0x431] < 0) {
            clear_task_busy_flag((u8 *)w);
        }
        break;
    }
}

/* A marker beside a list widget: lights up and scrolls its shine until the page closes.
   File 1 JP/US only. */
void update_modal_choice_cursor(s8 *w) {
    s8 *page = *(s8 **)(w + 0x10);

    if (Widget_ChannelMatches((u8 *)w) != 0) {
        release_overlay_callback_record(w);
        return;
    }
    switch (w[4]) {
    case 0:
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

/* The fewest of the n players' three flags set against the entry that mode picks, at most 3.
   File 1 JP/US + File 2 only. */
s8 classify_member_field(u8 *w, u8 *limits, s8 n, s8 mode) {
    u8 slot[208];
    s8 least = 3;
    s32 i = 0;
    u16 *limit;
    s8 count;
    s32 j;

    limit = (u16 *)(slot + 0x3C) + mode % 16;
    for (; i < n; w += 0x3A8, i++) {
        memset(slot, 0, 0xD0);
        memcpy(slot, w + 0x29C, 0xD0);
        count = 0;
        for (j = 0; j < 3; j++) {
            if (((s8 *)limits)[j + BY_GAME(0xD80, 0x258)] <= *limit) {
                count = j + 1;
            }
        }
        if (least > count) {
            least = count;
        }
    }
    return least;
}

/* Draws the popup menu's list of items, the chosen one highlighted, and item n's two lines of help.
   File 1 JP/US + File 2 only. */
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

/* Splits the text at the cursor into at most 30 segments of start pointer and byte length; returns the next free
   segment.
   File 1 JP/US + File 2 only. */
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

/* Draws the parsed segments (up to 30): applies each one's layout flags (alignment, size, colour, line breaks), then
   the text.
   File 1 JP/US + File 2 only. */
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
