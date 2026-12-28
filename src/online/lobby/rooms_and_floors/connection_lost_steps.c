/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > rooms and floors > connection_lost_steps.c */
/* NETWK.BIN: the steps shown when the connection ends: the message, the leave sequence and the way back to the front
   end. Front end screen 6 runs them (enter_screen_mode sends the player there with a reason).
   The reasons (the front end's third step counter, set by enter_screen_mode): 0 and 2 go back to the account page
   with no message (2 comes from the pop-up menu's item 11); 1 the player chose to leave (pop-up menu, "leave?");
   3 the time limit ran out; 4 a request to the server failed; 5 and 7 the server's two orders to leave; 6 the
   connection was lost or the server went silent.
   Times are frames at 30 a second.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "menu_ver.h"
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


/* Shows the message for why the connection ended. By reason: 1 (the player chose to leave) message -100, 3 (the time
   limit ran out) message 42, 4 and 6 (a failed request, a lost connection) message 17; their words are in the game's
   message table. 5 and 7 (the server's orders) show the server's own message; 0 and 2 show none.
   The connection-ended steps (ConnEnded_RunSteps, for reason 1) and the error steps (ConnError_RunSteps) call it.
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
#ifdef VERSION_F1_US    /* US File 1 has one more kind that shows the server's text */
    case 8:
#endif
        create_modal_for_tagged_text(0, (s32)gNetFrontServerMessage);
        break;
    }
}

void ConnEnded_RunSteps(NetFrontWork *);
void ConnError_RunSteps(NetFrontWork *);

/* Runs the connection ended steps for the reason the player came to front end screen 6 with (the front end's third step
   counter): 0 to 2 ConnEnded_RunSteps, 3 to 7 ConnError_RunSteps. FrontEnd_RunFrame runs it every frame while screen
   6 is up; the player sees the "connection ended" screens.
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
#ifdef VERSION_F1_US
    case 8: /* SLUS_207.65 has one more way to end (its table at 0x624BC0) */
#endif
        ConnError_RunSteps((NetFrontWork *)o);
        break;
    }
}

void reset_wait_overlay_state(u8 *);
void show_connection_ended_message(s8);
s32 ConnectionEnded_RunLeaveSteps(NetFrontWork *, u8);
/* Despite its name, a picture fade: fades the screen out over 10 frames. File 2 leaves it out while
   read_boot_state_byte
   holds. (The sound is faded by configure_stream_channel_level_ramp.) */
#ifdef VERSION_F2
#define FADE_OUT_SOUND()             \
    if (!read_boot_state_byte()) {          \
        fade_screen_out(0, 0xA);     \
    }
#else
#define FADE_OUT_SOUND() fade_screen_out(0, 0xA)
#endif

/* The connection ended steps for reasons 0 to 2: fades the music out over 16 frames and the screen out over 10,
   shows the message for reason 1 only (the player chose to leave), leaves the lobby and closes the socket (the
   game's line to the server), then shows the account page (reasons 0 and 2) or goes out of online mode (reason 1).
   No step plays a sound for the reason. route_connection_ended_steps runs it every frame while front end screen 6 is
   up with one of these reasons.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void ConnEnded_RunSteps(NetFrontWork *w) {
    switch (w->step4) {
    case 0:
        /* Step 0: fade the music out; with a reason other than 0 also fade the screen out (step 1), else go straight
           to step 2. */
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
        /* Step 2: clear the screen's widgets (and, in File 1, the lobby's 3D figures). For reason 1, show its message,
           fade in and wait 16 frames; else wait 1 frame. */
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
   goes out of online mode and the others reload the lobby page. route_connection_ended_steps runs it every frame
   while front end screen 6 is up with one of these reasons.
   Step 0 jumps straight to step 4, so steps 1 to 3 never run from here.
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
        if (input_pressed(PAD_OK) != 0) {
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
   the confirm button (reason 7 waits 90 frames, 3 seconds, instead). Then reason 7 shows the account page; every
   other reason goes out of online mode (File 2 reloads the lobby page for 4 to 6 instead).
   route_connection_ended_steps runs it every frame while front end screen 6 is up with one of these reasons.
   Step 0 jumps straight to step 4, so steps 1 to 3 never run from here.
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
        if (input_pressed(PAD_OK) != 0) {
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

/* Restarts the leave steps of ConnectionEnded_RunLeaveSteps: clears their step counter and their caption mark (two
   bytes of the front end's work). The connection-ended and error steps call it before the leave steps start. (The
   name comes from a label list; nothing here touches a "wait overlay".)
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

/* Leaves the lobby, in steps: logs out (reasons 0, 2 and 7) or asks the server to shut the lobby connection (1 to 5;
   reason 6 skips the request, the connection being gone), waits up to 900 frames (30 seconds) for the line to
   answer and 30 frames more, then waits until the network connection is down (poll_lobby_network_down) for the
   reasons that need it. Meanwhile it shows the "getting ready to disconnect" caption, then "disconnecting"
   (ConnEnded_DrawCaption). Returns 1 when done. The connection-ended and error steps run it every frame while the
   game leaves the lobby. The request number awaited is the logout's (31 in File 1, 32 in File 2).
   Name: worked out from what it does.
   How the games differ: reasons 1 and 3 to 6 wait for the network in File 1, only 1 and 3 in File 2.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 ConnectionEnded_RunLeaveSteps(NetFrontWork *w, u8 kind) {
    s32 r = 0;

    switch (w->unk429) {
    case 0:
        /* Step 0: start; step 1 follows on the next frame. */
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
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
        case 6:     /* the US and PAL discs leave the lobby for this kind too */
#endif
            w->unk429 = 2;
            w->awaitedRequest = BY_GAME(0x1F, 0x20);
            Lobby_RequestShutDown(handle_logout_answer);
            break;
#if !(defined(NETFRONT_REGIONAL) && defined(VERSION_F2))
        case 6:
            w->unk429 = 3;
            break;
#endif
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
        /* Step 5: done for a logout (in File 2 also for reasons 4 to 6); else wait for the network connection to be
           down, with the second caption. */
        switch (kind) {
        case 0:
        case 2:
        case 7:
#ifdef VERSION_F2
        case 4:
        case 5:
        case 6:
#endif
            r = 1;
            break;
        case 1:
        case 3:
#ifndef VERSION_F2
        case 4:
        case 5:
        case 6:
#endif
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

/* Returns 1 once the network connection has been taken down (InetDisconnectAll, with the two values the lobby keeps
   for it), 0 while it is still closing. ConnectionEnded_RunLeaveSteps' step 5 asks it every frame.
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

/* Closes the socket (the game's line to the server) and returns 2, the answer the callers pass on as "closed".
   Called when a connection attempt starts over (BootTask_Connect, init_net_frontend_reentry).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 close_lobby_socket(void) {
    CpInetTcpAbort(gConnSocket[0]);
    CpInetTcpDelete(gConnSocket);
    return 2;
}

/* Clears the two values InetDisconnect_Poll gives the disconnect routine (its step and its count), so a disconnect
   starts from the beginning. InetDisconnect_Start and disconnect_from_network call it before they disconnect.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void InetDisconnect_ClearState(void) {
    D_0023C1F0 = 0;
    D_0023C1EC = 0;
}

/* Returns 1 once the lobby's network connection has been taken down (InetDisconnectAll), 0 while it is still
   closing. The disconnect screen (InetDisconnect_Run), the page reload, the account screens and the network front
   end ask it every frame while they disconnect.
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

/* Starts the lobby's disconnect task: clears the front end's steps, puts the lobby on its screen 8 (the disconnect
   screen, InetDisconnect_Run) and clears the disconnect values.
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

/* The lobby's disconnect screen (lobby screen 8): drops the connection, waits until it is down (InetDisconnect_Poll),
   and goes on to the account page's way out (lobby screen 9). File 2 shows its "disconnected" message (-99) from the
   start; File 1 shows nothing then. After two errors of the line (-333 at once, or -17 once the line is down) it
   first shows message 80 and waits for the confirm button. Runs every frame while the connection is dropped
   (Lobby_RunFrame).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void InetDisconnect_Run(void) {
    NetFrontWork *w = (NetFrontWork *)gNetFront;

    switch (gNetFrontStep[0]) {
    case 0:
        /* Steps 0 to 2: clear the screen; File 2 shows the "disconnected" message. */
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
        /* Step 3: when the account is kept, close the socket and go to lobby screen 9 at once. Else wait for the line
           to be down; error -333 (at once) or -17 (once down) shows message 80 first (step 4). */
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
        /* Step 4: show message 80. */
        clear_overlay_callback_pool();
        FrontEnd_ClearFade();
        create_predefined_modal_text_callback(0x50);
        w->step++;
        break;
    case 5:
        /* Step 5: wait for the confirm button, then lobby screen 9. */
        if (input_pressed(PAD_OK) != 0) {
            go_to_screen_9();
        }
        invoke_overlay_callbacks();
        break;
    }
}

/* Sends the player to front end screen 6, the "connection ended" screens, with the given reason (mode; the reasons are
   listed at the top of the file): clears the front end's steps and the on-screen keyboard and its busy mark, notes
   the reason in two places (the third step counter and the reason byte), clears the pop-up's cursor (-1), and for
   reason 7 sets up the server's "not allowed" ID (and marks it), else clears it.
   Called wherever the connection ends: the timers, the pop-up menu's "leave", a failed request.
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

/* Draws one of the two captions of the "connection ended" screens: "getting ready to disconnect the line" at x 190
   when other is 0, else "disconnecting the line" at x 220; at y 283 for reasons 1 (the player chose to leave) and 3
   (the time limit), 352 for reason 5 (the server's order) (dots). Other reasons draw nothing.
   ConnectionEnded_RunLeaveSteps runs it every frame while the leave steps go on. Name: worked out from what it does.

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
            y = F2_WEST(0x11B, 352.0f);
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
        draw_lobby_text(JP_US(0xBE, 0xFF), y, 2, D_005FA1B0);
    } else {
        /* The second caption, in the same places. */
        switch (kind) {
        case 1:
        case 3:
            y = F2_WEST(0x11B, 352.0f);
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
        draw_lobby_text(JP_US(0xDC, 0xFF), y, 2, D_005FA1D0);
    }
}
