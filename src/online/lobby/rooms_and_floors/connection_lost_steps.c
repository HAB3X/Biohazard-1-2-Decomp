/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > rooms and floors > connection_lost_steps.c */
/* NETWK.BIN: the steps shown when the connection ends: the message, the leave sequence and the way back to the front
   end. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "netwk_message_boxes.h"
#include "room_change_decls.h"
#include "online_connection_decls.h"
#include "online_lobby_chat_decls.h"
#include "connection_lost_steps_decls.h"


/* Shows the message for why the connection ended: kinds 1, 3, 4 and 6 show their own text, 5 and 7 the server's
   message, 0 and 2 none.
   Called by the connection-ended and error steps.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void show_connection_ended_message(s8 kind) {
    switch (kind) {
    case 0:
    case 2:
        break;
    case 1:
        create_predefined_modal_text_callback(-0x64);
        break;
    case 3:
        create_predefined_modal_text_callback(0x2A);
        break;
    case 4:
    case 6:
        create_predefined_modal_text_callback(0x11);
        break;
    case 5:
    case 7:
        create_modal_for_tagged_text(0, (s32)gNetFrontServerMessage);
        break;
    }
}

void ConnEnded_RunSteps(NetFrontWork *);
void ConnError_RunSteps(NetFrontWork *);

/* Runs the connection ended steps the front end's fourth step byte names: 0 to 2 ConnEnded_RunSteps, 3 to 7
   ConnError_RunSteps.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void route_connection_ended_steps(u8 *o) {
    switch (*(s8 *)(o + 0x10)) {
    case 0:
    case 1:
    case 2:
        ConnEnded_RunSteps((NetFrontWork *)o);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        ConnError_RunSteps((NetFrontWork *)o);
        break;
    }
}

void reset_wait_overlay_state(u8 *);
void show_connection_ended_message(s8);
s32 ConnectionEnded_RunLeaveSteps(NetFrontWork *, u8);
/* The fade-out sound; File 2 leaves it out while read_boot_state_byte holds. */
#ifdef VERSION_F2
#define FADE_OUT_SOUND()             \
    if (!read_boot_state_byte()) {          \
        fade_screen_out(0, 0xA);     \
    }
#else
#define FADE_OUT_SOUND() fade_screen_out(0, 0xA)
#endif

/* The connection ended steps for reasons 0 to 2: fades out, plays the reason's sound, leaves the lobby and closes
   the socket, then shows the account page (reasons 0 and 2) or goes out of online mode (reason 1).
   Runs every frame after the connection to the lobby ends.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void ConnEnded_RunSteps(NetFrontWork *w) {
    switch (w->step4) {
    case 0:
        /* Step 0: once a reason is set, fade the sound out. */
        if (w->unk94B != 0) {
            w->step4++;
            configure_stream_channel_level_ramp(0, 0, 0x10);
            FADE_OUT_SOUND();
        } else {
            w->step4 = 2;
            configure_stream_channel_level_ramp(0, 0, 0x10);
            Movie_EndAndLoadFont();
        }
        break;
    case 1:
        /* Step 1: when the fade ends, close the movie and stop the music. */
        if (is_fade_idle() != 0) {
            Movie_EndAndLoadFont();
            stop_music();
            w->step4 = 2;
        }
        break;
    case 2:
        /* Step 2: clear the screen's callbacks (and, in File 1, the lobby's avatars). */
        w->step4 = 3;
        clear_overlay_callback_pool();
#ifndef VERSION_F2
        clear_lobby_avatar_slots();
#endif
        reset_wait_overlay_state((u8 *)w);
        if (w->unk94B == 1) {
            w->countdown = 0x10;
            show_connection_ended_message(w->unk94B);
            fade_screen_in(0, 1);
        } else {
            w->countdown = 1;
        }
        break;
    case 3:
        /* Step 3: a short wait (runs on into step 4). */
        if (--w->countdown > 0) {
            break;
        }
        w->step4 = 4;
        /* fallthrough */
    case 4:
        /* Step 4: leave the lobby (ConnectionEnded_RunLeaveSteps), then close the socket (the line to the server). */
        if (ConnectionEnded_RunLeaveSteps(w, w->unk94B) != 0) {
            w->step4++;
            CpInetTcpAbort(gConnSocket[0]);
            CpInetTcpDelete(gConnSocket);
        }
        break;
    case 5:
        /* Step 5: fade the sound out again. */
        w->step4++;
        FADE_OUT_SOUND();
        break;
    case 6:
        /* Step 6: when it ends, clear the screen. */
        if (is_fade_idle() != 0) {
            clear_overlay_callback_pool();
#ifndef VERSION_F2
            clear_lobby_avatar_slots();
#endif
            request_modal_close_by_id_or_all_marker(0x4C);
            Movie_EndAndLoadFont();
            stop_music();
            w->step4++;
        }
        break;
    case 7:
        /* Step 7: reasons 0 and 2 show the account page; reason 1 goes out of online mode. */
        if (w->unk94B == 0 || w->unk94B == 2) {
            AccountPage_Start();
        } else if (w->unk94B == 1) {
            gBrowserKeepAccount = 0;
            clr_move_work();
        }
        break;
    }
}

#ifdef VERSION_F2

/* The connection error steps for reasons 3 to 7: shows the message, leaves the lobby, closes the socket and waits for
   the confirm button (reason 7 waits 90 frames, 3 seconds, instead). Then reason 7 shows the account page, reason 3
   goes out of online mode and the others reload the lobby page.
   Runs every frame after a connection error.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void ConnError_RunSteps(NetFrontWork *w) {
    s32 kind;

    switch (w->step4) {
    case 0:
        /* Steps 0 to 5: fade the sound, clear the screen, close the movie, fade in and show the message. */
        w->step4++;
        configure_stream_channel_level_ramp(0, 0, 0x10);
        FrontEnd_ClearFade();
        fade_screen_in(0, 1);
        w->step4 = 4;
        break;
    case 1:
        w->step4++;
        clear_overlay_callback_pool();
        Movie_EndAndLoadFont();
        stop_music();
        break;
    case 2:
        w->step4++;
        w->unk456 = 0;
        break;
    case 3:
        w->unk456 = 1;
        w->step4++;
        fade_screen_in(0, 1);
        break;
    case 4:
        w->step4++;
        reset_wait_overlay_state((u8 *)w);
        break;
    case 5:
        w->step4++;
        clear_overlay_callback_pool();
        w->countdown = 0x10;
        show_connection_ended_message(w->unk94B);
        break;
    case 6:
        /* Step 6: a short wait (runs on into step 7). */
        if (--w->countdown > 0) {
            break;
        }
        w->step4 = 7;
        /* fallthrough */
    case 7:
        /* Step 7: leave the lobby and close the socket; reason 7 goes to step 9 (a wait instead of a button). */
        if (ConnectionEnded_RunLeaveSteps(w, w->unk94B) != 0) {
            if (w->unk94B == 7) {
                w->step4 = 9;
                w->countdown = 0x5A;
            } else {
                w->step4++;
            }
            CpInetTcpAbort(gConnSocket[0]);
            CpInetTcpDelete(gConnSocket);
        }
        break;
    case 8:
        /* Step 8: wait for the confirm button. */
        if (input_pressed(0x20) != 0) {
            w->step4 = 0xA;
            request_bank12_sound_by_event(1);
            fade_screen_out(0, 0xA);
            clear_frame_callbacks();
            break;
        }
        if ((u32)(w->unk94B - 3) <= 1 || w->unk94B == 6) {
            ui_draw_set_color(4);
            ui_draw_set_size(0x14);
            draw_lobby_text(0xD2, 0x11B, 2, D_005DCD94[0][0]);
        }
        break;
    case 9:
        /* Step 9: after the wait, fade out. */
        if (--w->countdown <= 0) {
            w->step4++;
            fade_screen_out(0, 0xA);
            clear_frame_callbacks();
        }
        break;
    case 10:
        /* Step 10: when the fade ends, close the message. */
        if (is_fade_idle() != 0) {
            clear_overlay_callback_pool();
            request_modal_close_by_id_or_all_marker(0x4C);
            w->step4++;
            w->countdown = 4;
        }
        break;
    case 11:
        /* Step 11: after a wait, on to where the reason sends the player. */
        if (--w->countdown != 0) {
            break;
        }
        Movie_EndAndLoadFont();
        w->countdown = 0xA;
        w->step4++;
        /* fallthrough */
    case 12:
        if (--w->countdown <= 0) {
            kind = w->unk94B;
            if (kind == 7) {
                AccountPage_Start();
                clear_frame_callbacks();
                register_unique_render_callback_up(draw_overlay_pool_and_avatars);
            } else if (kind == 3) {
                gBrowserKeepAccount = 0;
                clr_move_work();
            } else {
                gBrowserKeepAccount = 0;
                LobbyPage_RequestReload();
            }
        }
        break;
    }
}
#else
/* The connection error steps for reasons 3 to 7: shows the message, leaves the lobby, closes the socket and waits for
   the confirm button (reason 7 waits 90 frames, 3 seconds, instead). Then reason 7 shows the account page, reason 3
   goes out of online mode and the others reload the lobby page.
   Runs every frame after a connection error.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void ConnError_RunSteps(NetFrontWork *w) {
    switch (w->step4) {
    case 0:
        /* Steps 0 to 5: fade the sound, clear the screen, close the movie, fade in and show the message. */
        w->step4++;
        configure_stream_channel_level_ramp(0, 0, 0x10);
        FrontEnd_ClearFade();
        fade_screen_in(0, 1);
        w->step4 = 4;
        break;
    case 1:
        w->step4++;
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
        Movie_EndAndLoadFont();
        stop_music();
        break;
    case 2:
        w->step4++;
        w->unk456 = 0;
        break;
    case 3:
        w->unk456 = 1;
        w->step4++;
        fade_screen_in(0, 1);
        break;
    case 4:
        w->step4++;
        reset_wait_overlay_state((u8 *)w);
        break;
    case 5:
        w->step4++;
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
        w->countdown = 0x10;
        show_connection_ended_message(w->unk94B);
        break;
    case 6:
        /* Step 6: a short wait (runs on into step 7). */
        if (--w->countdown > 0) {
            break;
        }
        w->step4 = 7;
        /* fallthrough */
    case 7:
        /* Step 7: leave the lobby and close the socket; reason 7 goes to step 9 (a wait instead of a button). */
        if (ConnectionEnded_RunLeaveSteps(w, w->unk94B) != 0) {
            if (w->unk94B == 7) {
                w->step4 = 9;
                w->countdown = 0x5A;
            } else {
                w->step4++;
            }
            CpInetTcpAbort(gConnSocket[0]);
            CpInetTcpDelete(gConnSocket);
        }
        break;
    case 8:
        /* Step 8: wait for the confirm button. */
        if (input_pressed(0x20) != 0) {
            w->step4 = 0xA;
            request_bank12_sound_by_event(1);
            fade_screen_out(0, 0xA);
        }
        if ((u32)(w->unk94B - 3) <= 1 || w->unk94B == 6) {
            ui_draw_set_color(4);
            draw_lobby_text(0xD2, 0x11B, 2, D_005DE1F4[0][0]);
        }
        break;
    case 9:
        /* Step 9: after the wait, fade out. */
        if (--w->countdown <= 0) {
            w->step4++;
            fade_screen_out(0, 0xA);
        }
        break;
    case 10:
        /* Step 10: when the fade ends, close the message. */
        if (is_fade_idle() != 0) {
            clear_overlay_callback_pool();
            clear_lobby_avatar_slots();
            request_modal_close_by_id_or_all_marker(0x4C);
            Movie_EndAndLoadFont();
            w->step4++;
            w->countdown = 4;
        }
        break;
    case 11:
        /* Step 11: after a wait, on to where the reason sends the player. */
        if (--w->countdown <= 0) {
            if (w->unk94B == 7) {
                AccountPage_Start();
            } else {
                gBrowserKeepAccount = 0;
                clr_move_work();
            }
        }
        break;
    }
}
#endif

/* Restarts the leave steps of ConnectionEnded_RunLeaveSteps.
   Called before the leave steps start.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void reset_wait_overlay_state(u8 *o) {
    o[0x429] = 0;
    o[0x42A] = 0;
}

void cnLBS_LogoutLobbyServer();
void Lobby_RequestShutDown();
s32 poll_lobby_network_down(void);
void ConnEnded_DrawCaption(s32, u8);

/* Leaves the lobby from the screen's "leave" question (in steps): logs out (kind 0, 2 and 7) or leaves the lobby (1 to
   5), waits up to 900 frames (30 seconds), then shows the caption (ConnEnded_DrawCaption) until it is confirmed.
   Returns 1 when done.
   Runs every frame while the game leaves the lobby.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 ConnectionEnded_RunLeaveSteps(NetFrontWork *w, u8 kind) {
    s32 r = 0;

    switch (w->unk429) {
    case 0:
        /* Step 0: start (runs on into step 1). */
        w->unk429 = 1;
        break;
    case 1:
        /* Step 1: log out of the lobby server or leave the lobby, by kind, with up to 900 frames for the answer. */
        w->countdown = 0x384;
        switch (kind) {
        case 0:
        case 2:
        case 7:
            w->unk429 = 2;
            w->awaitedRequest = BY_GAME(0x1F, 0x20);
            cnLBS_LogoutLobbyServer(handle_logout_answer);
            break;
        case 1:
        case 3:
        case 4:
        case 5:
            w->unk429 = 2;
            w->awaitedRequest = BY_GAME(0x1F, 0x20);
            Lobby_RequestShutDown(handle_logout_answer);
            break;
        case 6:
            w->unk429 = 3;
            break;
        }
        break;
    case 2:
        /* Step 2: wait for the line to answer, or the time to run out. */
        w->countdown--;
        if (CpInetGetStatus() != 0 || w->countdown < 0) {
            w->unk429 = 3;
        }
        ConnEnded_DrawCaption(0, kind);
        break;
    case 3:
        w->unk429 = 4;
        /* Step 3: wait 30 frames more. */
        w->countdown = 0x1E;
        ConnEnded_DrawCaption(0, kind);
        break;
    case 4:
        if (--w->countdown < 0) {
            w->unk429 = 5;
            /* Step 4: after them, on to the caption. */
            w->unk42A = 0;
        }
        ConnEnded_DrawCaption(0, kind);
        break;
    case 5:
        switch (kind) {
        case 0:
        case 2:
        case 7:
            r = 1;
            break;
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
            if (poll_lobby_network_down() != 0) {
                r = 1;
            } else {
                ConnEnded_DrawCaption(1, kind);
            }
            break;
        }
        break;
    }
    return r;
}

s32 InetDisconnectAll(void *, void *);

/* Returns 1 once the network connection has been taken down (InetDisconnectAll), 0 while it is still closing.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 poll_lobby_network_down(void) {
    if (InetDisconnectAll(D_0062E65A, D_0062E246) == 1) {
        D_0062E65A[0] = 0;
        return 1;
    }
    return 0;
}

/* Closes the socket and returns 2.
   Called when a connection attempt starts over (BootTask_Connect, init_net_frontend_reentry).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 close_lobby_socket(void) {
    CpInetTcpAbort(gConnSocket[0]);
    CpInetTcpDelete(gConnSocket);
    return 2;
}

/* Clears the two values that InetDisconnect_Poll uses.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void InetDisconnect_ClearState(void) {
    D_0023C1F0 = 0;
    D_0023C1EC = 0;
}

/* Returns 1 once the lobby's network connection has been taken down (InetDisconnectAll), 0 while it is still
   closing.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 InetDisconnect_Poll(void) {
    if (InetDisconnectAll(&D_0023C1F0, &D_0023C1EC) == 1) {
        D_0023C1F0 = 0;
        return 1;
    }
    return 0;
}

void InetDisconnect_ClearState(void);

/* Starts the lobby's disconnect task: clears the front end's steps, sets its screen state to 8 and clears the
   disconnect values.
   Runs when the player leaves the network from the account page, or a page reloads.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void InetDisconnect_Start(void) {
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gLobbyScreen[0] = 8;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    InetDisconnect_ClearState();
}

s32 InetDisconnect_Poll(void);

/* The lobby's disconnect task (a step of the front end): drops the connection, waits until it is down
   (InetDisconnect_Poll), shows the message and resets when the confirm button is pressed.
   Runs every frame while the connection is dropped (Lobby_RunFrame).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void InetDisconnect_Run(void) {
    NetFrontWork *w = (NetFrontWork *)gNetFront;

    switch (gNetFrontStep[0]) {
    case 0:
        /* Steps 0 to 2: clear the screen and show the "disconnected" message. */
        w->step++;
        clear_overlay_callback_pool();
#ifdef VERSION_F2
        create_predefined_modal_text_callback(-0x63);
#endif
        break;
    case 1:
        w->step++;
#ifdef VERSION_F2
        invoke_overlay_callbacks();
#endif
        break;
    case 2:
        w->step++;
#ifdef VERSION_F2
        invoke_overlay_callbacks();
#endif
        break;
    case 3:
        /* Step 3: close the socket; when the account is kept, go to screen 9 at once. */
        if (*(u8 *)&gBrowserKeepAccount != 0) {
            CpInetTcpAbort(gConnSocket[0]);
            CpInetTcpDelete(gConnSocket);
            go_to_screen_9();
        } else if (D_0023C1E8 == -0x14D) {
            w->step++;
        } else if (InetDisconnect_Poll() != 0) {
            if (D_0023C1E8 == -0x11) {
                w->step++;
            } else {
                go_to_screen_9();
            }
        }
#ifdef VERSION_F2
        invoke_overlay_callbacks();
#endif
        break;
    case 4:
        /* Step 4: show message 0x50. */
        clear_overlay_callback_pool();
        FrontEnd_ClearFade();
        create_predefined_modal_text_callback(0x50);
        w->step++;
        break;
    case 5:
        /* Step 5: wait for the confirm button, then screen 9. */
        if (input_pressed(0x20) != 0) {
            go_to_screen_9();
        }
        invoke_overlay_callbacks();
        break;
    }
}

/* Switches the front end to screen 6 with the given mode: clears its steps, the keyboard and the busy flag, then sets
   up the server id for mode 7 or clears it for the other modes.
   Called when the front end switches screens: at login, after a patch, entering levels.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void enter_screen_mode(int mode) {
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = mode;
    gNetFront[0] = 6;
    D_0062EB7B[0] = mode;
    D_0062E774[0] = -1;
    gNetFrontStep4[0] = 0;
    gNetFrontSubStep[0] = 0;
    SoftKeyboard_exit();
    clear_task_busy_flag((u8 *)gNetFront);
    if ((u8)mode == 7) {
        D_008B90A6[0] = 1;
        cnLbc_Set_NgServerId();
    } else {
        cnLbc_Init_NgServerId();
    }
}

/* Draws one of the two captions of the "connection ended" screens beside their buttons: D_005FA1B0 at x 190 when other
   is 0, else D_005FA1D0 at x 220; at y 283 for kinds 1 and 3, 352 for kind 5 (pixels). Other kinds draw nothing. Runs
   every frame while such a screen shows its caption. Name: worked out from what it does.

   How the games differ: File 2 sets the letter size (20) first; File 1 keeps the size already set.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void ConnEnded_DrawCaption(s32 other, u8 kind) {
    f32 y;

    /* The first caption. */
    if (other == 0) {
        switch (kind) {
        case 1:
        case 3:
            y = 0x11B;
            break;
        case 5:
            y = 352.0f;
            break;
        default:
            return;
        }
        ui_draw_set_color(4);
#ifdef VERSION_F2
        ui_draw_set_size(0x14);
#endif
        draw_lobby_text(0xBE, y, 2, D_005FA1B0);
    } else {
        /* The second caption, in the same places. */
        switch (kind) {
        case 1:
        case 3:
            y = 0x11B;
            break;
        case 5:
            y = 352.0f;
            break;
        default:
            return;
        }
        ui_draw_set_color(4);
#ifdef VERSION_F2
        ui_draw_set_size(0x14);
#endif
        draw_lobby_text(0xDC, y, 2, D_005FA1D0);
    }
}
