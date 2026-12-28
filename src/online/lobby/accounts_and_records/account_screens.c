/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > accounts and records > account_screens.c */
/* NETWK.BIN: the lobby's account screens, which come up when the game goes online: they pick which account to use, show
   the account menu when the player has a choice, run the built-in web browser for the account pages, and ask before
   leaving. An account here is one entry of the connection settings' account list (gAccountList): its name, the lobby
   server address the connect code reads from it ("host:port"), its kind and two numbers, a total and an amount used
   (the account page shows both). Accounts that failed to connect are kept in a "tried" list (gBadLobbyServers) so the
   game moves on to the next.

   The screens run as states (gAccountScreensState[0]): 0 first state, 1 the next account, 2 start the wait, 3 the
   account menu, 4 open the account page, 5 leave. The account menu has steps of its own (run_account_menu_step).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "netwk_message_boxes.h"
#include "engine_text_decls.h"
#include "lobby_talking_to_the_server_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "account_screens_decls.h"
#include "capcom/browser.h"

/* Forgets which accounts have been tried already: clears the tried list (gBadLobbyServers: the lobby servers that
   failed, "Ng" in the name being "no good"), its count, and gLobbyRecord[6] (use not known yet). Runs when the player
   picks how to connect (choose_connection_mode) and when the connection-lost screens send the player back
   (enter_screen_mode).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void cnLbc_Init_NgServerId(void) {
    memset(gBadLobbyServers, 0, 0xC8);
    gBadLobbyServerCount = 0;
    gLobbyRecord[6] = 0;
}

/* Builds the list of up to ten accounts (D_008B8FD0) that the account screens choose from, as they open
   (AccountScreens_FirstState). Each account has two numbers, read from the account texts: a total and an amount used;
   the account page shows both, and what they count is not known yet. Kind 0 reads them for each account (into the
   entry's unk10 and unkE), works out what is left (never below 0, into unk12) and sorts the list by it, most first.
   Kind 1 moves the chosen account to the front, keeping the others in order. It also puts the list's cursor
   (D_008B90A4) back on the first account.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void AccountList_Build(s32 which) {
    NetAccount buf[10];
    s32 total[10];
    s32 j;
    NetAccount *cur;
    u8 kind = which;
    s32 used[10];
    s32 left[10];
    NetAccount *dst;
    s32 i;
    s32 n;
    s32 row;

    D_008B90A4[0] = 0;
    /* Kind 0: each account's total, used and left. */
    if (kind == 0) {
        memset(D_008B8FD0, 0, 10 * sizeof(NetAccount));
        for (row = 0; row < gAccountCount; row++) {
            total[row] = atoi(gAccountTexts + row * 0x21 + 0x266C);
            used[row] = atoi(gAccountTexts + row * 0x21 + 0x2522);
            left[row] = total[row] - used[row];
            if (left[row] < 0) {
                left[row] = 0;
            }
        }
        /* One account: copy it. Several: copy each, then sort by what is left (most first). */
        if (gAccountCount == 1) {
            memcpy(D_008B8FD0, gAccountList, 0xC);
            D_008B8FD0[0].unk10 = total[0];
            D_008B8FD0[0].unkE = used[0];
            D_008B8FD0[0].unk12 = left[0];
        } else {
            for (i = 0; i < gAccountCount; i++) {
                dst = &D_008B8FD0[i];
                memcpy(dst, gAccountList + i * 0x104, 0xC);
                dst->unk10 = total[i];
                dst->unkE = used[i];
                dst->unk12 = left[i];
            }
            for (i = 0; i < gAccountCount - 1; i++) {
                u16 *k;
                NetAccount *a;

                for (j = i + 1, a = &D_008B8FD0[i], k = &a->unk12; j < gAccountCount; j++) {
                    NetAccount *b = &D_008B8FD0[j];

                    if (*k < b->unk12) {
                        memcpy(buf, b, sizeof(NetAccount));
                        memcpy(b, a, sizeof(NetAccount));
                        memcpy(a, buf, sizeof(NetAccount));
                    }
                }
            }
        }
    } else if (kind == 1) {
        /* Kind 1: the chosen account first, then the others. */
        memset(buf, 0, sizeof(buf));
        n = 0;
        for (i = 0; i < gAccountCount; i++) {
            cur = &D_008B8FD0[i];
            if (strncmp((char *)gChosenAccount, cur->name, 0xC) == 0) {
                memcpy(buf, cur, sizeof(NetAccount));
                n = 1;
                break;
            }
        }
        for (i = 0; i < gAccountCount; i++) {
            cur = &D_008B8FD0[i];
            if (strncmp((char *)gChosenAccount, cur->name, 0xC) != 0) {
                memcpy(&buf[n], cur, sizeof(NetAccount));
                n++;
            }
        }
        memcpy(D_008B8FD0, buf, sizeof(buf));
    }
}

/* Makes the account the list's cursor is on (entry D_008B90A4 of the list) the chosen one, with its settings text (into
   D_008B90AC), and returns 1. Returns 0 when its total is 0 or, with the tried check on (D_008B90A6 not 0), when it has
   been tried already. Runs as the account screens open and each time they move on to the next account.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 AccountList_ChooseCurrent(void) {
    s32 i;

    if (D_008B8FD0[D_008B90A4[0]].unk10 != 0) {
        if (D_008B90A6[0] != 0) {
            for (i = 0; i < (u8)gBadLobbyServerCount; i++) {
                if (strncmp(((NetAccount *)gBadLobbyServers)[i].name, D_008B8FD0[D_008B90A4[0]].name, 0xC) == 0) {
                    return 0;
                }
            }
        }
        memcpy(gChosenAccount, &D_008B8FD0[D_008B90A4[0]], sizeof(NetAccount));
        memcpy(D_008B90AC, gAccountList + D_008B90A4[0] * 0x104 + 0xD, 0x40);
        return 1;
    }
    return 0;
}

/* Starts the account screens again from their first state: clears their state and makes the lobby show them (lobby
   screen 7, the account screens, run_account_screens_frame). Runs when the front end starts or restarts, after a failed
   connection to the lobby server (LobbyConnect_StepFailed) and from the account page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void AccountScreens_Restart(void) {
    memset(gAccountScreensState, 0, 0xC);
    gLobbyScreen[0] = 7;
}

/* Starts the account screens again at state 1 (the next account) and makes the lobby show them (lobby screen 7, the
   account screens; "mode7" in the name). Runs when an account cannot be used or its connection fails.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void arm_screen_state1_mode7(void) {
    memset(gAccountScreensState, 0, 0xC);
    gAccountScreensState[0] = 1;
    gLobbyScreen[0] = 7;
}

/* Starts the account web page in its second mode: the support page (the browser's "keep account" setting,
   gBrowserKeepAccount, is 2). Runs when the player opens the page from the account menu (AccountScreens_OpenPage).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void AccountPage_StartSecondMode(void) {
    AccountPage_Start();
    gBrowserKeepAccount = 2;
}

/* Sends the account screens to state 5 (leave), with v as the reason: 0 the connection failed, 1 the player did nothing
   for too long, 2 no account is left. The reason is kept 8 bytes into the state (o + 8), where AccountScreens_Leave
   reads it.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Code note: it is "static" (kept to this file), which the original's code needs.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
static void set_substate5_with_val(u8 *o, s32 v) {
    o[0] = 5;
    o[1] = 0;
    *(s32 *)(o + 8) = v;
}

void AccountList_Build(s32);
s32 AccountList_ChooseCurrent(void);
void arm_screen_state1_mode7(void);
s32 run_account_menu_step(s8 *);

/* State 0 of the account screens, as they open. By why they opened (gLobbyEntryKind) it picks an account by itself,
   opens the account menu for the player, or starts the account web page. Why 0: going online, pick the account with the
   most left; 1 and 2 (set by the online front end's menus): let the player choose; 3: back in the lobby after an online
   game (the room's game start sets it). For why 3, D_0023C290 says what the account page needs: 0 nothing, 1 open it
   first (set when the lobby server refused the account, LobbyConnect_StepFailed, or the connection was lost), 2 it was
   opened; D_008B90A6 is the tried check.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void AccountScreens_FirstState(u8 *state) {
    u8 why = gLobbyEntryKind[0];

    /* Why 0: start over and choose the account with the most left. */
    if (why == 0) {
        Lobby_StartOver();
#ifdef VERSION_F2
        fade_screen_out(0, 1);
#endif
        AccountList_Build(0);
        if (AccountList_ChooseCurrent() == 0) {
            arm_screen_state1_mode7();
        }
    } else if (why == 1 || why == 2) {
        /* Why 1 or 2: open the account menu (state 2) with the small looping film behind it. */
        state[0] = 2;
        state[1] = 0;
        clear_overlay_callback_pool();
        memset(gLobbySelection, 0, 0x20);
        run_account_menu_step((s8 *)gLobbySelection);
        Movie_PlaySmallLoop();
        fade_screen_in(0, 0xA);
    } else if (why == 3) {
        /* Why 3: by the account page's state (D_0023C290): 0 choose again, 1 open the page, 2 choose again. */
        if (D_0023C290 == 0) {
            if (D_008B90A6[0] == 0) {
                Lobby_StartOver();
                AccountList_Build(1);
            } else {
                Lobby_StartOver();
                AccountList_Build(0);
                if (AccountList_ChooseCurrent() == 0) {
                    arm_screen_state1_mode7();
                    return;
                }
            }
            fade_screen_out(0, 1);
        } else if (D_0023C290 == 1) {
            AccountPage_Start();
            gBrowserKeepAccount = 1;
            D_0023C290 = 2;
        } else if (D_0023C290 == 2) {
            if (D_008B90A6[0] == 0) {
                Lobby_StartOver();
                AccountList_Build(0);
            } else {
                Lobby_StartOver();
                AccountList_Build(0);
                if (AccountList_ChooseCurrent() == 0) {
                    arm_screen_state1_mode7();
                    return;
                }
            }
            fade_screen_out(0, 1);
        }
    }
}

/* State 1 of the account screens: moves on to the next account after one failed, by why the screens opened: tries the
   next account, opens the account menu when there is a choice, or leaves (reason 2) when none is left. The "Mail" in
   the name is an old guess that does not fit: it has nothing to do with mail. D_0062EB04 is set to 1 before the menu
   opens again (a mark the account menu reads; not named yet).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void MailScreen_NextAccount(s8 *state) {
    u8 why = gLobbyEntryKind[0];

    /* Why 0: the next account in the list; none left: leave. */
    if (why == 0) {
        D_008B90A4[0]++;
        if (D_008B90A4[0] < gAccountCount) {
            if (AccountList_ChooseCurrent() == 0) {
                arm_screen_state1_mode7();
                return;
            }
            Lobby_StartOver();
        } else {
            set_substate5_with_val((u8 *)state, 2);
        }
    } else if (why == 1 || why == 2) {
        /* Why 1 or 2: only one account: leave; else open the account menu again. */
        if (gAccountCount == 1) {
            set_substate5_with_val((u8 *)state, 2);
        } else {
            state[0]++;
            clear_overlay_callback_pool();
            memset(gLobbySelection, 0, 0x20);
            D_0062EB04[0] = 1;
            run_account_menu_step((s8 *)gLobbySelection);
            Movie_PlaySmallLoop();
            fade_screen_in(0, 0xA);
        }
    } else if (why == 3) {
        /* Why 3: the same account again after its page (D_0023C290 1 or 2), else the next one. */
        if (D_0023C290 == 1 || D_0023C290 == 2) {
            D_0023C290 = 0;
        } else {
            D_008B90A4[0]++;
        }
        if (D_008B90A4[0] < gAccountCount) {
            if (AccountList_ChooseCurrent() == 0) {
                arm_screen_state1_mode7();
                return;
            }
            Lobby_StartOver();
        } else {
            set_substate5_with_val((u8 *)state, 2);
        }
    }
}

/* State 2 of the account screens: moves to state 3 and starts the count of frames the player may do nothing.
   Name: worked out from what it does.

   How the games differ: File 1 counts 18,000 frames (0x4650: 10 minutes at 30 a second); File 2 takes the length from a
   setting at D_0062E34C (not named yet).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void AccountScreens_NextAndWait(s8 *arg0) {
    *arg0 += 1;
#ifdef VERSION_F2
    D_0023C1E4 = D_0062E34C[0];
#else
    D_0023C1E4 = 0x4650;
#endif
}

#define ACCOUNT_IDLE_FRAMES 18000   /* File 1: 10 minutes at 30 a second; any pad input starts the count again */
#define ACCOUNT_IDLE_COUNTED BY_GAME(1, D_0062E348[0] != 0)  /* File 2 counts only while this is set */
#define ACCOUNT_ENTRY_SIZE 0x104    /* one entry of the list at gAccountList */
#define ACCOUNT_NAME_SIZE 20        /* the entry's name, copied to gChosenAccount */
#define ACCOUNT_TEXT_SIZE 64        /* the entry's text, which starts 13 bytes in, copied to D_008B90AC */

/* State 3 of the account screens: runs the account menu. It leaves with reason 0 when the network reports a problem,
   and with reason 1 when the player does nothing for too long (any button starts the count again). When the player
   picks an account, its name and text are kept, the lobby starts over and the screen fades out. Result -2 (the player
   chose to leave) goes on to state 4.
   Name: worked out from what it does.

   How the games differ: File 2 takes the count's length from D_0062E34C, counts only while D_0062E348 is set, and reads
   the picked account straight from the cursor.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void AccountScreens_RunMenu(s8 *state) {
    s32 r;
    char *e;

    /* A network problem: leave (reason 0). */
    if (CpInetGetStatus() != 0) {
        set_substate5_with_val((u8 *)state, 0);
        return;
    }
    /* Any pad button, or D_0062DCE8 (another input mark, not named yet), starts the do-nothing count again; when it
       runs out, leave (reason 1). */
    if (gNetPad.unk0 != 0 || D_0062DCE8[0] != 0) {
        D_0023C1E4 = BY_GAME(ACCOUNT_IDLE_FRAMES, D_0062E34C[0]);
    }
    if (ACCOUNT_IDLE_COUNTED && --D_0023C1E4 < 0) {
        set_substate5_with_val((u8 *)state, 1);
        return;
    }
    /* Run the menu. 0: an account was picked; -1: still choosing; -2: leaving. */
    r = run_account_menu_step((s8 *)gLobbySelection);
    switch (r) {
    case 0:
#ifdef VERSION_F2
        e = (char *)gAccountList + D_0062EB06[0] * ACCOUNT_ENTRY_SIZE;
#else
        e = (char *)gAccountList + D_006A7CD0[gLobbySelection[0].unk6][1] * ACCOUNT_ENTRY_SIZE;
#endif
        memcpy(gChosenAccount, e, ACCOUNT_NAME_SIZE);
        memcpy(D_008B90AC, e + 13, ACCOUNT_TEXT_SIZE);
        Lobby_StartOver();
        fade_screen_out(0, 1);
        break;
    case -1:
        break;
    case -2:
        state[0]++;
        state[1] = 0;
        fade_screen_out(0, 10);
        break;
    }
}

void AccountPage_StartSecondMode(void);

/* State 4 of the account screens: once the fade has ended it stops the film and the music, clears the widgets (the
   small screen parts) and starts the account web page in its second mode, the support page the player sees in the
   built-in browser (AccountPage_StartSecondMode). Runs after the player chose to leave the account menu.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void AccountScreens_OpenPage(s8 *w) {
    switch (w[1]) {
    case 0:
        if (is_fade_idle() != 0) {
            w[1]++;
            Movie_EndAndLoadFont();
            stop_music();
        }
        break;
    case 1:
#ifndef VERSION_F2
        FrontEnd_ClearFade();
#endif
        clear_overlay_callback_pool();
        AccountPage_StartSecondMode();
        break;
    }
}

/* State 5 of the account screens: leaves them. It fades out; for any reason but 0 it first shows the support page in
   the browser; then it disconnects, shows the reason's message until the confirm button, and goes back to the front
   end.

   Steps (w->step): 0 fade out; 1 wait for it (reason 0 jumps to 7); 2-4 the support page in the browser; 5-7
   disconnect; 8 fade in with the reason's message; 9 wait; 10 wait for the confirm button; 11 back to the front end.
   Name: worked out from what it does.

   How the games differ: File 1 waits for the disconnect to finish and restores its font after the browser; File 2
   resets the screen with one call and reloads the lobby page at the end.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void AccountScreens_Leave(AccountScreensWork *w) {
    switch (w->step) {
    case 0:
        /* 0: fade out. */
        w->step++;
        fade_screen_out(0, 0xA);
        break;
    case 1:
        /* 1: once faded, stop the film and music; reason 0 skips the support page. */
        if (is_fade_idle() != 0) {
            if (w->reason != 0) {
                w->step++;
            } else {
                w->step = 7;
            }
            Movie_EndAndLoadFont();
            stop_music();
        }
        break;
    case 2:
        w->step++;
        break;
    case 3:
        /* 3: open the support page in the browser. */
        w->step++;
        Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
        memset(gBrowserStartUrl, 0, 0x100);
        gBrowserKeepAccount = 2;
        gBrowserTopMode = 1;
        strcpy(gBrowserStartUrl, D_008B5CCD);
        Browser_Start(0);
        break;
    case 4:
        /* 4: run the browser until the player leaves it. */
        if (Browser_RunFrame() != 0) {
#ifdef VERSION_F2
            Screen_GfxReset();
#else
            close_browser_and_restore_font();
            set_active_font_render_flag(1);
#endif
            w->step++;
        }
        break;
    case 5:
        /* 5 to 7: clear the screen and disconnect. */
        FrontEnd_ClearFade();
        w->step++;
        clear_overlay_callback_pool();
        break;
    case 6:
        w->step++;
#ifndef VERSION_F2
        InetDisconnect_ClearState();
#endif
        break;
    case 7:
#ifdef VERSION_F2
        w->step++;
#else
        if (InetDisconnect_Poll() != 0) {
            w->step++;
        }
#endif
        break;
    case 8:
        /* 8: fade in with the reason's message (the game's ready-made messages 17, 0x11: connection failed; 42, 0x2A:
           did nothing too long; 80, 0x50: the rest). */
        w->step++;
        w->wait = 0x10;
        Movie_PlaySmallLoop();
        fade_screen_in(0, 0xA);
        if (w->reason == 0) {
            create_predefined_modal_text_callback(0x11);
        } else if (w->reason == 1) {
            create_predefined_modal_text_callback(0x2A);
        } else {
            create_predefined_modal_text_callback(0x50);
        }
        break;
    case 9:
        /* 9: a short wait (16 frames). */
        if (is_fade_idle() != 0 && --w->wait < 0) {
            w->step++;
        }
        break;
    case 10:
        /* 10: wait for the confirm button (the action button, 0x20), with its prompt on screen. */
        if (input_pressed(PAD_OK) != 0) {
            fade_screen_out(0, 0xA);
            w->step++;
        } else {
            ui_draw_set_color(4);
            draw_lobby_text(0xD2, 0x11B, 2, BY_GAME(D_005FA8A0, f2_D_005F9240));
        }
        break;
    case 11:
        /* 11: once faded, clear up and go back to the front end. */
        if (is_fade_idle() != 0) {
            D_0023C1E8 = 0;
            clear_overlay_callback_pool();
            Movie_EndAndLoadFont();
            stop_music();
#ifdef VERSION_F2
            LobbyPage_RequestReload();
#else
            gBrowserKeepAccount = 0;
            clr_move_work();
#endif
        }
        return; /* Code note: "return" here, not "break", is needed to rebuild the original's code */
    }
}

#ifdef VERSION_F2
/* The account menu's list: up and down move the cursor through the accounts; confirm (0x20) opens the chosen one when
   its total is not 0 (else a refusal sound); cancel (0x10) goes to the leave question. Returns 0 once an account is
   opened, -2 when leaving, -1 meanwhile. Runs every frame while the account list is up (run_account_menu_step, step 2).
   D_008B90A3 keeps which column the chosen account is in (File 2: always 0).
   Name: worked out from what it does.

   How the games differ: File 2's copy reads the cursor's account straight from the list; File 1's goes through its
   table of the menu's order (D_006A7CD0).

   Games: File 2 only.
   Versions: Japanese. */
s32 AccountFolder_RunMenu(s8 *screen, s8 *state) {
    NetFrontWork *w = (NetFrontWork *)screen;
    NetFriendMenu *m = (NetFriendMenu *)state;

    m->frames++;
    /* Step 0: the list. Steps 1 and 2 wait 8 frames, then answer 0 (opened) or -2 (leaving). */
    switch (m->step) {
    case 0:
        cursor_nav_byte((s8 *)&m->row, (u8)(gAccountCount - 1), 1);
        if (input_pressed(PAD_OK) != 0) {
#if defined(NETFRONT_REGIONAL)
            /* the US and PAL discs take any row */
            m->step++;
            D_008B90A3[0] = 0;
            request_bank12_sound_by_event(1);
            w->unk450 = 0;
            m->wait = 8;
#else
            if (atoi(gAccountTexts + (s8)m->row * 0x21 + 0x266C) != 0) {
                m->step++;
                D_008B90A3[0] = 0;
                request_bank12_sound_by_event(1);
                w->unk450 = 0;
                m->wait = 8;
            } else {
                request_bank12_sound_by_event(2);
            }
#endif
        } else if (input_pressed(PAD_BACK) != 0) {
            m->screen = 4;
            m->step = 0;
            request_bank12_sound_by_event(2);
        }
        break;
    case 1:
        m->wait--;
        if (m->wait < 0) {
            return 0;
        }
        break;
    case 2:
        m->wait--;
        if (m->wait < 0) {
            return -2;
        }
        break;
    }
    return -1;
}
#else
/* The account menu's list, as File 2's copy above (see there).
   Name: worked out from what it does.

   How the games differ: File 1's copy goes through its table of the menu's order (D_006A7CD0) to find the account.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 AccountFolder_RunMenu(s8 *screen, s8 *state) {
    NetFrontWork *w = (NetFrontWork *)screen;
    NetFriendMenu *m = (NetFriendMenu *)state;

    m->frames++;
    /* Step 0: the list. Steps 1 and 2 wait 8 frames, then answer 0 (opened) or -2 (leaving). */
    switch (m->step) {
    case 0:
        cursor_nav_byte(&m->cursor, (u8)(*(s32 *)&D_0023C1DC - 1), 1);
        if (input_pressed(PAD_OK) != 0) {
            if (atoi(gAccountTexts + D_006A7CD0[m->cursor][1] * 0x21 + 0x266C) != 0) {
                m->step++;
                D_008B90A3[0] = D_006A7CD0[m->cursor][0];
                request_bank12_sound_by_event(1);
                w->unk450 = 0;
                m->wait = 8;
            } else {
                request_bank12_sound_by_event(2);
            }
        } else if (input_pressed(PAD_BACK) != 0) {
            m->screen = 4;
            m->step = 0;
            request_bank12_sound_by_event(2);
        }
        break;
    case 1:
        m->wait--;
        if (m->wait < 0) {
            return 0;
        }
        break;
    case 2:
        m->wait--;
        if (m->wait < 0) {
            return -2;
        }
        break;
    }
    return -1;
}
#endif

/* The question "leave?" with Yes and No (the game's ready-made message 33, 0x21), before leaving the account menu: Yes
   leaves (the list then answers -2), No or cancel goes back to the list; 0x4C is the id that closes the box. On the
   confirm button it sets the screen's byte at 0x43F to 1 (use not known yet). Always returns -1. Runs every frame while
   the question is up (run_account_menu_step, step 4).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 confirm_leave_account_menu(s8 *screen, s8 *state) {
    NetFrontWork *w = (NetFrontWork *)screen;
    NetFriendMenu *m = (NetFriendMenu *)state;

    switch (m->step) {
    case 0:
        /* 0: show the question (cursor on No). */
        m->step++;
        m->wait = 0x10;
        m->unkA = 1;
        create_modal_with_choice_cursor(0x21, &m->unkA);
        break;
    case 1:
        if (--m->wait < 0) {
            m->step++;
        }
        break;
    case 2:
        /* 2: confirm takes the answer; cancel goes back to the list; else move the cursor. */
        if (input_pressed(PAD_OK) != 0) {
            request_bank12_sound_by_event(1);
            m->step++;
            w->unk43F = 1;
            m->wait = 0x10;
        } else if (input_pressed(PAD_BACK) != 0) {
            request_bank12_sound_by_event(2);
            m->screen = 2;
            m->step = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        } else {
            cursor_nav_byte(&m->unkA, 1, 3);
        }
        break;
    case 3:
        if (--m->wait < 0) {
            m->step++;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 4:
        /* 4: after the wait, Yes leaves through the list's step 2; No goes back to the list. */
        if (--m->wait < 0) {
            if (m->unkA == 0) {
                m->screen = 2;
                m->step = 2;
                request_bank12_sound_by_event(2);
                w->unk450 = 0;
                m->wait = 8;
            } else {
                m->screen = 2;
                m->step = 0;
            }
        }
        break;
    }
    return -1;
}

/* Makes the account menu's widgets (the small screen parts that draw and run it) from their table (D_005E9C90, which
   ends at an id below 0), then the screen header and the black backdrop. Runs as the account menu starts
   (AccountMenu_Start).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void build_menu_node_list(void) {
    NetNodeDef *d;

    for (d = D_005E9C90; d->id >= 0; d++) {
        u8 *t = allocate_first_free_overlay_callback();

        if (t == 0) {
            return;
        }
        t[0] = 1;
        t[1] = 1;
        ((NetWidget *)t)->pic = d->id;
        *(void (**)(void))(t + 0xC) = d->fn;
    }
    spawn_room_header_widget(0x1F);
    enable_special_black_overlay_pass();
}

void AccountPage_Draw(u8 *);

/* Makes the widget that draws the account page (AccountPage_Draw): it hands the drawing function to the widget code,
   which then calls it once a frame ("register render callback"). Runs as the account menu starts (AccountMenu_Start).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void register_render_callback(void) {
    u8 *t = allocate_first_free_overlay_callback();

    if (t != NULL) {
        t[0] = 1;
        t[1] = 0;
        *(void (**)(u8 *))(t + 0xC) = AccountPage_Draw;
    }
}

/* NOT USED BY FILE 2: its own is in online/lobby/accounts_and_records/account_page_f2.c. */
/* Draws the page of the account the menu's cursor is on: one of its two texts (the first column's or the second's, by
   the account's column in the menu: the entry of D_006A7CD0, column then account), its name centred at the top (each
   letter 20 dots wide), the column's own label (D_0023B808), and its two numbers (used and total) each with its label
   (D_005DE2E0, D_005DE2E4) and the word after it (D_005DE1DC), placed by the pattern D_005FA928. The numbers in the
   calls are places on the 640 by 448 screen. Runs once a frame while the account menu is up (the widget
   register_render_callback made).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void AccountPage_Draw(u8 *w) {
    char buf[32];
    char *rec;
    s32 n;
    s8 *sel = (s8 *)gLobbySelection;
    char *name;

    n = D_006A7CD0[sel[6]][1];
    if (D_006A7CD0[sel[6]][0] == 0) {
        draw_tagged_text_default_font(120.0f, 312.0f, 0.0f, (u8 *)gAccountTexts + n * 0x101 + 0x100D);
    } else {
        draw_tagged_text_default_font(120.0f, 312.0f, 0.0f, (u8 *)gAccountTexts + n * 0x101 + 0x1A17);
    }
    ui_draw_set_color(0);
    ui_draw_set_size(0x14);
    name = (char *)gAccountList + n * 0x104 + 0xD;
    draw_lobby_text(0x140 - (s32)(strlen(name) >> 1) * 0x14 / 2, 0x48, 0, name);
    ui_draw_set_color(0);
    ui_draw_set_size(0x10);
    draw_lobby_text(0xE8, 0x88, 0, D_0023B808[D_006A7CD0[sel[6]][0]]);
    draw_lobby_text(0x158, 0xE8, 0, D_005DE2E0[0][0]);
    rec = gAccountTexts + n * 0x21;
    sprintf(buf, D_005FA928, rec + 0x2522, D_005DE1DC[0][0]);
    draw_lobby_text(0x198, 0xF8, 0, buf);
    draw_lobby_text(0x168, 0xC0, 0, D_005DE2E4[0][0]);
    sprintf(buf, D_005FA928, rec + 0x266C, D_005DE1DC[0][0]);
    draw_lobby_text(0x198, 0xD0, 0, buf);
}

/* Starts the account web page: sends the lobby to the page screen (6) and clears the page's steps (D_006A7D50, 12
   bytes). Runs as the account screens open the page and when the connection-lost screens send the player to it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void AccountPage_Start(void) {
    gLobbyScreen[0] = 6;
    memset(D_006A7D50, 0, 0xC);
}

/* Ends the transfer: File 2 has one routine of its own (Screen_GfxReset) where File 1 makes two calls. */
#ifdef VERSION_F2
#define NET_END_TRANSFER() Screen_GfxReset()
#else
#define NET_END_TRANSFER() do { close_browser_and_restore_font(); set_active_font_render_flag(1); } while (0)
#endif

/* Runs the account web page each frame: starts the built-in web browser on the sign-in page (mode 1), the support page
   (mode 2) or the default page, runs it, and when it ends moves on or disconnects. A page that fails opens the default
   page instead.

   Steps: 0 clear the screen; 1 start the browser; 2 run it; 99 (0x63) the default page after a failure; 3 to 6 close it
   and start the account screens again. The pages' addresses are kept at D_008B5CCD (the account's own page) and
   D_005FA930 (the default page). When the browser answers -1 the game disconnects, with the error -123 (-0x7B) kept in
   D_0023C1E8 for the message the player then sees. NET_END_TRANSFER clears the screen after the browser. Runs every
   frame while the page is up (Lobby_RunFrame).
   Name: worked out from what it does.

   How the games differ: File 2 resets the screen with one call where File 1 makes two (NET_END_TRANSFER), and a browser
   answer of -0x64 reloads the lobby page.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void AccountPage_Run(void) {
    s8 *step = (s8 *)D_006A7D50;

    switch (((s8 *)D_006A7D50)[0]) {
    case 0:
        (*step)++;
        clear_overlay_callback_pool();
        Movie_EndAndLoadFont();
        FrontEnd_ClearFade();
#ifdef VERSION_F2
        D_0062E237[0] = 0;
#endif
        break;
    case 1:
        /* 1: start the browser on the page for this mode. */
        (*step)++;
        FlushCache(0);
        memset(gBrowserStartUrl, 0, 0x100);
        switch (*(u8 *)&gBrowserKeepAccount) {
        case 1:
            Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
            strcpy(gBrowserStartUrl, gSignInUrl);
            gBrowserTopMode = 0;
            Browser_Start(0);
            break;
        case 2:
            Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
            gBrowserTopMode = 1;
            strcpy(gBrowserStartUrl, D_008B5CCD);
            Browser_Start(0);
            break;
        default:
            Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
            gBrowserKeepAccount = 0;
            gBrowserTopMode = 0;
            strcpy(gBrowserStartUrl, D_005FA930);
            Browser_Start(0);
            break;
        }
        break;
    case 2:
        /* 2: run the browser. 1: done (mode 2 or no page: disconnect; else go on); 2: failed; -1: error. */
        switch (Browser_RunFrame()) {
        case 0:
            break;
        case 1:
            if (*(u8 *)&gBrowserKeepAccount == 2 || (*(u8 *)&gBrowserKeepAccount != 2 && gBrowserState->page == 0)) {
                NET_END_TRANSFER();
                gBrowserKeepAccount = 0;
                InetDisconnect_Start();
            } else {
                (*step)++;
                gBrowserKeepAccount = 1;
            }
            break;
        case 2:
            NET_END_TRANSFER();
            gBrowserKeepAccount = 0;
            *step = 0x63;
            break;
        case -1:
            NET_END_TRANSFER();
            gBrowserKeepAccount = 0;
            D_0023C1E8 = -0x7B;
            InetDisconnect_Start();
            break;
#ifdef VERSION_F2
        case -0x64:
            Screen_GfxReset();
            LobbyPage_RequestReload();
            break;
#endif
        }
        break;
    case 0x63:
        /* After a failure: open the default page. */
        *step = 2;
        Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
        memset(gBrowserStartUrl, 0, 0x100);
        strcpy(gBrowserStartUrl, D_005FA930);
        gBrowserTopMode = 0;
        Browser_Start(0);
        break;
    case 3:
        /* 3 to 6: close the browser, clear the fade and start the account screens again. */
        (*step)++;
        NET_END_TRANSFER();
        break;
    case 4:
        FrontEnd_ClearFade();
        *step = 5;
        break;
    case 5:
        *step = 6;
        break;
    case 6:
        AccountScreens_Restart();
        Movie_PlaySmallLoop();
#ifdef VERSION_F2
        D_0062E237[0] = 1;
#endif
        break;
    }
}

void AccountScreens_FirstState(u8 *state);
void MailScreen_NextAccount(s8 *state);
void AccountScreens_NextAndWait(s8 *state);
void AccountScreens_RunMenu(s8 *state);
void AccountScreens_OpenPage(s8 *state);

/* Runs one frame of the account screens by their state (see the top of the file), then runs the widgets (the small
   screen parts). The lobby runs it every frame while it shows the account screens (lobby screen 7, Lobby_RunFrame).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void run_account_screens_frame(void) {
    u8 *s = gAccountScreensState;

    switch ((s8)s[0]) {
    case 0:
        AccountScreens_FirstState(s);
        break;
    case 1:
        MailScreen_NextAccount((s8 *)s);
        break;
    case 2:
        AccountScreens_NextAndWait((s8 *)s);
        break;
    case 3:
        AccountScreens_RunMenu((s8 *)s);
        break;
    case 4:
        AccountScreens_OpenPage((s8 *)s);
        break;
    case 5:
        AccountScreens_Leave((AccountScreensWork *)s);
        break;
    }
    invoke_overlay_callbacks();
}

s32 AccountMenu_Start(s8 *screen, s8 *state);
s32 AccountMenu_BuildStep(s8 *screen, s8 *state);
s32 AccountFolder_RunMenu(s8 *screen, s8 *state);
s32 wait_for_account_notice(s8 *screen, s8 *state);
s32 confirm_leave_account_menu(s8 *screen, s8 *state);

/* Runs the account menu's current step: 0 starts it, 1 builds it, 2 the list, 3 the wait for a notice and 4 the leave
   question. Returns that step's answer, or -1 when there is no step. Runs every frame while the account menu is up.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 run_account_menu_step(s8 *state) {
    s8 *screen = gNetFront;

    switch (((NetFriendMenu *)state)->screen) {
    case 0:
        return AccountMenu_Start(screen, state);
    case 1:
        return AccountMenu_BuildStep(screen, state);
    case 2:
        return AccountFolder_RunMenu(screen, state);
    case 3:
        return wait_for_account_notice(screen, state);
    case 4:
        return confirm_leave_account_menu(screen, state);
    }
    return -1;
}


/* Shows a notice (the game's ready-made message number -101, -0x65) for about 10.5 seconds (316 frames at 30 a second);
   the confirm button closes it once the first second (30 frames) has passed. Then back to the list (screen 2). Always
   -1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 wait_for_account_notice(s8 *screen, s8 *state) {
    NetFriendMenu *m = (NetFriendMenu *)state;

    switch (m->step) {
    case 0:
        m->step++;
        m->wait = 0x13C;
        create_predefined_modal_text_callback(-0x65);
        break;
    case 1:
        m->wait--;
        if (m->wait < 0x11E && input_pressed(PAD_OK) != 0) {
            request_bank12_sound_by_event(1);
            m->screen = 2;
            m->step = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        } else if (m->wait < 0) {
            m->screen = 2;
            m->step = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    }
    return -1;
}

/* Account menu, step 1: builds the menu's widgets and, after 21 frames (0.7 seconds at 30 a second), moves on to the
   list (or to the notice when one is asked for); it then sets the screen's byte at 0x450 (File 1) or 0x454 (File 2) to
   1, a mark the screen reads (not named yet). Always -1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 AccountMenu_BuildStep(s8 *screen, s8 *state) {
    NetFriendMenu *m = (NetFriendMenu *)state;

    switch (m->step) {
    case 0:
        m->step++;
        m->frames = 0;
        m->buildWait = 0x15;
        spawn_menu_widgets_from_table(0x20, 0, (u8 *)state + BY_GAME(6, 7), BY_GAME(D_0023C1DC, *(s8 *)&gAccountCount));
        break;
    case 1:
        m->frames++;
        if (m->buildWait == 0) {
            screen[BY_GAME(0x450, 0x454)] = 1;
            if (m->showNotice == 0) {
                m->screen++;
                m->step = 0;
            } else {
                m->screen = 3;
                m->step = 0;
                m->showNotice = 0;
            }
        } else {
            m->buildWait--;
        }
        break;
    }
    return -1;
}

void build_menu_node_list(void);
void register_render_callback(void);

#ifdef VERSION_F2
void build_menu_node_list();
void register_render_callback();
/* Starts the account menu: makes its widgets and the account page's widget. Always -1.
   Name: worked out from what it does.

   How the games differ: File 2 has no listing to do; File 1's copy (below) first sorts the accounts into the menu's two
   columns.

   Games: File 2 only.
   Versions: Japanese. */
s32 AccountMenu_Start(s8 *screen, s8 *state) {
    NetFriendMenu *m = (NetFriendMenu *)state;

    m->screen++;
    m->row = 0;
    m->choice = 0;
    screen[0x454] = 0;
    clear_overlay_callback_pool();
    build_menu_node_list();
    register_render_callback();
    return -1;
}
#else
/* Starts the account menu: lists the accounts whose kind (a number each account entry keeps at byte 0x100) is 1 or 3 in
   the menu's first column and those whose kind is 2 or 3 in the second, so a kind 3 account shows in both (what the
   columns stand for is not known yet). The list goes in D_006A7CD0 (column, account) and its length in D_0023C1DC. It
   clears the screen's byte at 0x450 (a mark AccountMenu_BuildStep sets), then makes its widgets and the account page's
   widget. Always -1. Runs as the account menu opens (run_account_menu_step, step 0).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 AccountMenu_Start(s8 *screen, s8 *state) {
    s32 count = 0;
    s32 i;
    s32 kind;
    u8 total;
    NetFriendMenu *m = (NetFriendMenu *)state;

    m->screen++;
    m->cursor = 0;
    m->row = 0;
    screen[0x450] = 0;
    *(s32 *)&D_0023C1DC = 0;
    /* First column: kinds 1 and 3. */
    for (i = 0; i < gAccountCount; i++) {
        kind = *(s32 *)(gAccountList + i * 0x104 + 0x100);
        if (kind == 1 || kind == 3) {
            D_006A7CD0[count][0] = 0;
            D_006A7CD0[count][1] = i;
            count++;
        }
    }
    /* Second column: kinds 2 and 3. */
    total = gAccountCount;
    for (i = 0; i < total; i++) {
        kind = *(s32 *)(gAccountList + i * 0x104 + 0x100);
        if (kind == 2 || kind == 3) {
            D_006A7CD0[count][0] = 1;
            D_006A7CD0[count][1] = i;
            count++;
        }
    }
    *(s32 *)&D_0023C1DC = count;
    clear_overlay_callback_pool();
    build_menu_node_list();
    register_render_callback();
    return -1;
}
#endif
