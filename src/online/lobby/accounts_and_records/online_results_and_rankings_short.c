/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > accounts and records > online_results_and_rankings_short.c */
/* Short functions of the online lobby (NETWK.BIN): the chat line, the lobby and room lists, the steps of entering and
   making a room, the hand-over screen's member page, and the answers to many server requests (each run when the server
   replies; most move the screen on a step, or show the server's message when it failed). The front end's work is
   NetFrontWork (netwk_front.h): the screen in byte 1, then the step counters.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "menu_ver.h"
#include "netwk_ver.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "netwk_message_boxes.h"
#include "ctrl_bits.h"
#include "online_lobby_chat_decls.h"
#include "online_lobby_decls.h"
#include "online_lobby_types.h"
#include "cri/string_2.h"
#include "results_and_rankings_short_decls.h"
#ifdef VERSION_F2
#include "menu_screens_f2.h"
#endif

typedef struct {
    u32 unk0, unk4, unk8, unkC, unk10, unk14;
    u8 unk18, unk19, unk1A;
} NetPadState;
extern NetPadState gNetPad;

/* Opens the chat line when the player starts typing (a key that makes a letter, or the controller's button bit 0x200,
   both tested by is_typing_key_pressed). It sets the chat line's "open" byte (D_0062E243, byte 0x13 of the lobby's
   work) and puts its step (D_0062E244, byte 0x14) back to 0, so run_chat_line sets the line up on the next frame.
   Answers 1 when it opened the line, else 0.
   Runs every frame on File 1's plaza menu, room member screens and hand-over member page, after run_chat_line finds
   no chat line open.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 open_chat_line_on_key(void) {
    if (is_typing_key_pressed() != 0) {
        D_0062E244[0] = 0;
        D_0062E243[0] += 1;
        return 1;
    }
    return 0;
}

typedef struct { u8 pad[0xE74 + F2_WEST(0, 0x190)]; s32 unkE74; s32 unkE78; s32 unkE7C; } NetScroll;

s32 SoftKeyboard_move();
unsigned strlen(const char *);
/* Sends the typed text (D_0062E778) as a chat message to the channel the lobby's byte D_00306645 names, plus one.
   run_chat_line calls it when the player sends a line.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
static inline void SendChat(void) {
    cnLBS_Send_ChatMessage((u8)(D_00306645[0] + 1), D_0062E778, (u16)strlen(D_0062E778));
}

/* NOT USED BY FILE 2: its own is in online/lobby/chat/chat_line_f2.c. */
/* File 1's chat line, run every frame on the lobby's plaza, room and hand-over screens. While the on-screen keyboard
   is open (D_0062E243 set by open_chat_line_on_key) it runs the keyboard and answers 1, so the screen ignores the
   controller. Otherwise the controller's button bit 0x100 shows or hides the chat window, and cancel hides it; it
   then answers 1 when cancel hid the window, else 1 while the window is shown and 0 when it is not.
   (Button bit 0x100 is not yet tied to a named controller button; include/ctrl_bits.h lists the named ones.)
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 run_chat_line(void) {
    /* The keyboard is open (D_0062E243 set; D_0062E244 is its step: 0 not yet set up). */
    if (D_0062E243[0] != 0) {
        if (D_0062E244[0] == 0) {
            /* First frame: an empty line (128 bytes), the keyboard placed at x 76, y 280 on screen, at most 36 letters,
               and its opening sound. */
            D_0062E244[0]++;
            memset(D_0062E778, 0, 0x80);
            SoftKeyboard_pos_set(76.0f, 0x118);
            SoftKeyboard_set(0, 0, 0x24, D_0062E778);
            request_bank1_sound_no_owner(0, 0x42);
        } else {
            /* The keyboard has gone: mark it closed. */
            if (!SoftKeyboard_alive_check()) {
                D_0062E243[0] = 0;
                D_0062E244[0] = 0;
                return 1;
            }
            /* Run the keyboard (held buttons, and pressed or repeating ones). It answers 0 every frame it stays open;
               on a chat line Enter also answers 0 but first copies the typed text into D_0062E778. So 0 with text:
               send it and close. 0 with nothing typed: neither send nor close (the keyboard stays up). 1: entered;
               send it unless it is blank (Chat_CanSend also checks it), then close. -1: cancelled; just close. */
            switch ((s8)SoftKeyboard_move(D_0062E778, gNetPad.unk0, gNetPad.unk8 | gNetPad.unk10)) {
            case 0:
                if (strlen(D_0062E778) != 0) {
                    SendChat();
                    memset(D_0062E778, 0, 0x80);
                    D_0062E243[0] = 0;
                    D_0062E244[0] = 0;
                    SoftKeyboard_exit();
                }
                break;
            case 1:
                if (Chat_CanSend(D_0062E778) != 0 && strlen(D_0062E778) != 0) {
                    SendChat();
                }
                D_0062E243[0] = 0;
                D_0062E244[0] = 0;
                /* Case 1 runs on into case -1 to close the keyboard. */
                /* fallthrough */
            case -1:
                SoftKeyboard_exit();
                break;
            }
        }
        return 1;
    }
    /* No keyboard: button bit 0x100 shows or hides the chat window (with the confirm or cancel sound); with the
       window shown, cancel hides it. */
    if (input_pressed(0x100) != 0) {
        gChatFocus[0] ^= 1;
        if (gChatFocus[0] == 0) {
            request_bank12_sound_by_event(2);
        } else {
            request_bank12_sound_by_event(1);
        }
    } else if (gChatFocus[0] != 0 && input_pressed(PAD_BACK) != 0) {
        gChatFocus[0] = 0;
        request_bank12_sound_by_event(2);
        return 1;
    }
    return gChatFocus[0];
}

/* Moves the chat log on to its next line when a new chat message arrives (ChatLog_AddMessage calls it). The log keeps
   50 lines in a ring: unkE74 is the newest line, unkE7C the oldest and unkE78 the first line the window shows. When
   the newest catches up with the oldest, the oldest is dropped. If the chat window has the focus and its view starts
   at the line being dropped, the view moves on with it, so the player keeps seeing the newest chat.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void advance_chat_window_line(void) {
    NetScroll *s = (NetScroll *)(gScreenWorkMem[0] + BY_GAME(0xD7640, F2_WEST(0xC2100, 0xC8000)));

    /* The newest line moves on one, wrapping after 50 (0x32). */
    s->unkE74++;
    if (s->unkE74 >= 0x32) {
        s->unkE74 -= 0x32;
    }
    /* It reached the oldest line: drop that line, and move the view with it while the window has the focus. */
    if (s->unkE74 == s->unkE7C) {
        s32 old = s->unkE7C;

        s->unkE7C = old + 1;
        if (s->unkE7C >= 0x32) {
            s->unkE7C -= 0x32;
        }
        if (gChatFocus[0] != 0 && old == s->unkE78) {
            s->unkE78 = s->unkE7C;
        }
    }
}

/* Reads the chat window's Up key, with key repeat: answers 1 to move the view up one line, 5 to move it up a page,
   0 for nothing. Up is the controller's up (button bits 0x10001: CTRL_MENU_UP 0x1
   plus bit 0x10000) or the keyboard's Up Arrow (USB key code 0x52);
   Page Up (USB code 0x4B) moves a page. A fresh press acts at once, then a held key waits 20 frames (two thirds of a
   second; the game runs 30 frames a second) and repeats every 4 frames. The wait is counted in D_0023C1BC.
   Called every frame by the chat window's drawing (ChatWindow_DrawRows) while the window has the focus.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 List_ReadUpKey(void) {
    NetPadState *pad = &gNetPad;

    /* Newly pressed (unk8 the buttons, unk1A the key): act now and wait 20 frames before repeating. */
    if (gNetPad.unk8 & 0x10001) {
        D_0023C1BC = 0x14;
        return 1;
    }
    if (pad->unk1A == 0x52) {
        D_0023C1BC = 0x14;
        return 1;
    }
    if (pad->unk1A == 0x4B) {
        D_0023C1BC = 0x14;
        return 5;
    }
    /* Still waiting: count down. */
    if (D_0023C1BC != 0) {
        D_0023C1BC--;
        return 0;
    }
    /* Held (unk0 the buttons, unk18 the key): repeat every 4 frames. */
    if (pad->unk0 & 0x10001) {
        D_0023C1BC = 4;
        return 1;
    }
    if (pad->unk18 == 0x52) {
        D_0023C1BC = 4;
        return 1;
    }
    if (pad->unk18 == 0x4B) {
        D_0023C1BC = 4;
        return 5;
    }
    return 0;
}

/* The server's answer to the "leave the lobby" request that ConnectionEnded_RunLeaveSteps sends when the connection
   is ending (request 0x1F; File 2 0x20). If the leave steps are waiting at their step 2 (D_0062E659, byte 0x429 of
   the lobby's work), it moves them on to step 3, so the ending screen goes on.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_logout_answer(void) {
    if (gNetFrontAwaitedRequest[0] == BY_GAME(0x1F, 0x20)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (D_0062E659[0] == 2) {
            D_0062E659[0] += 1;
        }
    }
}

void init_dir3_room_frontend(void);

void RoomList_DrawWidgets(NetWidget *o);

/* Puts up File 1's lobby list: one helper widget (a small object that draws itself every frame) whose task is
   RoomList_DrawWidgets, the list's row widgets (from table 6, one per lobby, gLobbyCount of them), its header and the
   black background. The helper widget starts in use and drawn, with picture number 60 (0x3C).
   PlazaMenu_RunSteps calls it when the lobby list opens.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void LobbyList_Show(void) {
    u8 *t = allocate_first_free_overlay_callback();

    /* Only when a free widget slot was found. */
    if (t != 0) {
        t[0] = 1;
        t[1] = 1;
        *(s16 *)(t + 0x22) = 0x3C;
        *(s32 *)(t + 0x30) = 1;
        t[2] = 0;
        *(void **)(t + 0xC) = (void *)RoomList_DrawWidgets;
        spawn_menu_widgets_from_table(6, 0, D_0062E677, gLobbyCount[0]);
        spawn_room_header_widget(6);
        enable_special_black_overlay_pass();
    }
}

/* The task (the code a widget runs every frame) of the lobby list's widgets, while File 1's lobby list is up. Each
   widget's channel says what it is: channel 1 and 2 widgets are row marks placed at their row's height (from the
   table D_005E97C8); channel 2 also gets the colour 0xFF804000 and fades. A channel 0 widget draws the header: its
   caption, the chosen lobby's joined-users count (gLobbyList's count for the first row shown plus the cursor) and the
   caption under it. A widget is drawn only while its number is below the number of lobbies. Step 2 frees the widget.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void RoomList_DrawWidgets(NetWidget *o) {
    char buf[80];
    NetListLine *line;
    s32 n;

    switch (o->step) {
    case 0:
        /* Step 0, first frame: place the widget by its channel, then run on into step 1. */
        o->step++;
        o->y = 0;
        o->x = 0;
        switch (o->channel) {
        case 2:
            o->colour = 0xFF804000;
            o->fadeSpeed = 1;
            /* fallthrough */
        case 1:
            o->y = D_005E97C8[o->index];
            break;
        }
        /* fallthrough */
    case 1:
        /* Step 1, every frame: drawn only for a lobby that exists; channel 0 draws the header text. */
        o->drawn = 0;
        if (o->index < *(u16 *)gLobbyCount) {
            o->drawn = 1;
            if (o->channel == 0) {
                line = D_005DDFC4[0];
                n = D_0062E676[0] + (s8)D_0062E677[0];
                ui_draw_set_size(line[0].size);
                ui_draw_set_color((s8)line[0].unk2);
                draw_lobby_text(line[0].x, line[0].y, line[0].align, line[0].text);
                sprintf(buf, D_005FA390, D_0062BED2[n].unk0, line[1].text);
                draw_lobby_text(line[1].x, line[1].y, line[1].align, buf);
                ui_draw_set_size(line[2].size);
                ui_draw_set_color((s8)line[2].unk2);
                draw_lobby_text(line[2].x, line[2].y, line[2].align, line[2].text);
            }
        }
        break;
    case 2:
        release_overlay_callback_record(o);
        break;
    }
}

/* The server's answer to "enter this lobby" (request 5), sent by File 1's plaza menu (PlazaMenu_RunSteps) and File
   2's Lobby_StepEnter when the player picks a lobby. Answers are ignored on the connection-lost screens (screen 6)
   or when that request is not awaited. Success opens the lobby's room list (init_dir3_room_frontend); a failure
   puts the plaza menu back to its first step and closes every message box (0x4C closes them all).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_lobby_enter_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 5) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            init_dir3_room_frontend();
        } else {
            gNetFrontStep[0] = 0;
            gNetFrontStep2[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
    }
}

#ifdef VERSION_F2
extern u8 gLobbyRecords[], gLobbySelection[], gLobbyArea[], gLobbyFloor[];
/* Opens the room list (File 2's screen 2) from its first step: zeroes the step counters, the area, the floor, the
   lobby records and the selection, and resets the background. Runs when the player enters a lobby, and when leaving
   a room or a search sends them back to the room list. ("dir3" in the fan label is not explained by the code.)
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void init_dir3_room_frontend(void) {
    D_0062E231[0] = 0;
    gNetFront[0] = 2;
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground((u8 *)gNetFront);
    gLobbyArea[0] = 0;
    gLobbyFloor[0] = 0;
    memset(gLobbyRecords, 0, F2_WEST(0x1464, 0x828));
    memset(gLobbySelection, 0, 0x20);
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
    ListRefresh_Start(gNetFront, 1);
#endif
}
#else
/* Opens File 1's room list (screen 3) from its first step: closes the on-screen keyboard, resets the member list
   (Lb_mix_init_member), zeroes byte 1 of the lobby's work and the step counters, resets the background, zeroes the
   floor and clears the plaza records (PlazaInfo, 0x28C8 bytes). Runs when the player enters a lobby, and when leaving
   a room or a member search sends them back to the room list. ("dir3" in the fan label is not explained by the code.)
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void init_dir3_room_frontend(void) {
    SoftKeyboard_exit();
    Lb_mix_init_member();
    D_0062E231[0] = 0;
    gNetFront[0] = 3;
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground((u8 *)gNetFront);
    gLobbyFloor[0] = 0;
    memset(PlazaInfo, 0, 0x28C8);
}
#endif

/* Sends the room list to its step 4 (dispatch_room_leave_modal: the message and leaving step) and closes every
   message box and the keyboard. how picks where step 4 starts: 0 its sub-step 0 at part 2; 1 sub-step 0 (File 2:
   sub-step 3); 2 sub-step 2; 3 sub-step 2 at part 2. It also clears byte 1 (back to the room list itself), two
   flags of the page (bytes 0x962 and 0x443) and sets two cursors (bytes 0x458, 0x459; File 2 0x45C, 0x45D) to 2.
   Called by FrontEnd_HandleRequests and the room entry screens when a server notice or an error must be shown.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void switch_front_subscreen(s8 *w, s32 how) {
    switch (how) {
    case 0:
        w[0xE] = 4;
        w[0xF] = 0;
        w[0x10] = 2;
        w[0x11] = 0;
        break;
    case 1:
        w[0xE] = 4;
        w[0xF] = BY_GAME(0, 3);
        w[0x10] = 0;
        w[0x11] = 0;
        break;
    case 2:
        w[0xE] = 4;
        w[0xF] = 2;
        w[0x10] = 0;
        w[0x11] = 0;
        break;
    case 3:
        w[0xE] = 4;
        w[0xF] = 2;
        w[0x10] = 2;
        w[0x11] = 0;
        break;
    }
    w[1] = 0;
    w[BY_GAME(NFU(0x962), NF2(0x98A))] = 0;
    NetFront_ResetBackground((u8 *)w);
    request_modal_close_by_id_or_all_marker(0x4C);
    w[0x443] = 1;
    w[BY_GAME(0x458, 0x45C)] = 2;
    w[BY_GAME(0x459, 0x45D)] = 2;
    SoftKeyboard_exit();
}

/* Shows message box number `message` (kept in gLobbyMessage) through the room list's step 4 (step 4, part 1), from
   its first frame. The answer handlers below call it when the server refuses a request: 0x14 shows the server's
   own message, 0x48 a failure notice.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void show_lobby_message(s8 message) {
    gLobbyMessage[0] = message;
    gNetFrontStep3[0] = 0;
    gNetFrontStep[0] = 4;
    gNetFrontStep2[0] = 1;
    gNetFrontStep4[0] = 0;
}

void start_room_list_request();
void run_room_entry_steps();
void run_room_list_phase(u8 *);
void func_005A9930(u8 *);

/* One frame of the room list, run every frame by FrontEnd_RunFrame while the player is in a lobby. Unless
   FrontEnd_HandleRequests deals with a server notice this frame, it runs the page byte 1 of the lobby's work names:
   0 the room list itself, 1 the member page, 2 the user search, 3 the mailbox (File 1: func_005A9930), and in
   File 2 also 9 the friends page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void run_lobby_subscreen(u8 *w) {
    if (FrontEnd_HandleRequests(w) == 0) {
        switch (*(s8 *)(w + 1)) {
        case 0:
            run_room_list_phase(w);
            break;
#ifdef VERSION_F2
        case 1:
            MemberPage_Run(w);
            break;
        case 2:
            if (UserSearch_Step(w) != 0) {
                UserSearch_Close(w, 1);
            }
            break;
        case 3: {
            s32 r = Mailbox_Run(w);

            if (r == 1 || r == -2) {
                Mailbox_Close(w);
            }
            break;
        }
        case 9:
            FriendPage_Run(w);
            break;
#else
        case 1:
            run_member_page(w);
            break;
        case 2:
            service_member_lookup_modal(w);
            break;
        case 3:
            func_005A9930(w);
            break;
#endif
        }
    }
}

/* Runs the room list's current step (byte 0xE of the lobby's work), every frame: 0 asking the server for the list,
   1 the list itself (pick a room), 2 joining the room picked, 3 making a new room, 4 a message or leaving.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void run_room_list_phase(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        start_room_list_request(o);
        break;
    case 1:
        select_room_status_route(o);
        break;
    case 2:
        dispatch_room_join_frontend_seven_phases(o);
        break;
    case 3:
        run_room_entry_steps(o);
        break;
    case 4:
        dispatch_room_leave_modal(o);
        break;
    }
}

void select_room_as_host();
/* Runs the parts of making a new room (the room list's step 3), every frame, by byte 0xF: 0 ask the server to make
   the room, 1 read the rules and fill the scenario pick list, 2 the room entry screen, 3 typing the room's text,
   4 sending the room's settings.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void run_room_entry_steps(u8 *o) {
    switch (*(s8 *)(o + 0xf)) {
    case 0:
        select_room_as_host(o);
        break;
    case 1:
        RoomEntry_ReadRules(o);
        break;
    case 2:
        RoomEntryScreen_Run(o);
        break;
    case 3:
        RoomSearch_EditText(o);
        break;
    case 4:
        Room_Make(o);
        break;
    }
}

void cnLBS_Get_ServerMessage(void *);
void show_lobby_message(s8);

void CharChoice_Build(NetFrontWork *);
void handle_room_create_answer(NET_RES_T);

/* The first part of making a room. Frame 0 builds the character choice for the new room (CharChoice_Build), starts
   the request timer and asks the server to make a room in the floor picked (cnLBS_RoomCreate, request 9; File 2 10);
   later frames wait for the answer (handle_room_create_answer) or a timeout.
   Runs every frame of the room list's step 3, part 0, after the player chooses to make a room.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void select_room_as_host(NetFrontWork *w) {
    switch (w->step3) {
    case 0:
        CharChoice_Build(w);
        w->step3++;
        start_request_timeout();
        w->unk94E = 0;
        w->awaitedRequest = BY_GAME(9, 10);
        cnLBS_RoomCreate((u16)cnLbc_CheckInFloorOrder(2), handle_room_create_answer);
        break;
    case 1:
        wait_request_or_leave();
        break;
    }
}

void func_005AF970(NET_RES_T);
void Lobby_ReadRoomName(u16, u8 *);

/* The second part of making a room, after the server made it. Step 0 shows the waiting message (box 0x76) for 16
   frames (about half a second); step 1 asks the server for the floor's room rules (request 0xA; File 2 0xB); step 2
   waits; step 3 copies the areas the answer lists into gNetAreaList (cleared first, 0x29555 bytes), with each area's
   name, members and links, puts up the room entry widgets and fills the scenario pick list. File 1 builds that list
   itself: scenarios 0 to 4 that the save marks as unlocked.
   Runs every frame of the room list's step 3, part 1, once the server has made the room.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void RoomEntry_ReadRules(NetFrontWork *w) {
    s32 id = cnLbc_CheckInFloorOrder(2);
    s32 i;
    s32 k;
    NetSnapRoom *s;
    NetAreaList *r;
    u8 *n;
    s32 j;
    NetSnapList list;

    switch (w->step3) {
    case 0:
        w->step3++;
        w->countdown = 0x10;
        create_predefined_modal_text_callback(0x76);
        break;
    case 1:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            start_request_timeout();
            w->awaitedRequest = BY_GAME(0xA, 0xB);
            cnLBS_Read_RoomRuleAllocation(id, func_005AF970);
        }
        break;
    case 2:
        wait_request_or_leave();
        break;
    case 3:
        w->step2++;
        w->step3 = 0;
        ((NetListedView *)w)->cur = 0;
        w->unk94C = 1;
        snapshot_area_data_block(id, &list);
        memset(gNetAreaList, 0, 0x29555);
        *(u8 *)gNetAreaList = list.data[0];
        gNetPasswordBoxOn[0] = list.data[1];
        gNetAreaCount[0] = list.data[2];
#ifdef VERSION_F2
        if (*(u8 *)gNetAreaList == 0) {
            Lobby_ReadRoomName(id, PlazaInfo[id - 1].name);
        }
#endif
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
        clear_overlay_callback_pool();
        spawn_room_entry_widgets(2);
#ifdef VERSION_F2
        ScenarioPick_Fill(w);
#else
        memset(w->pick, -1, sizeof(w->pick));
        w->picks = 0;
        for (i = 0; i <= 4; i++) {
            if (gSystemSave.file[0].unk1CC8[i >> 5] & (1 << (i % 32))) {
                w->pick[w->picks] = i;
                w->picks++;
            }
        }
        w->picked = 0;
        w->unk6 = w->pick[0];
        w->unk4 = 0;
#endif
        break;
    }
}

/* The server's answer to "make a room" (select_room_as_host). Success marks that the room holds a match (D_0062EB7E,
   byte 0x94E of the lobby's work) and goes on to reading the rules; a refusal (-1) shows the server's own message
   (box 0x14).
   Runs once, when the server answers select_room_as_host's request.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_room_create_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(9, 10)) {
        if (res.val == 0) {
            gNetFrontAwaitedRequest[0] = 0;
            D_0062EB7E[0] = 1;
            gNetFrontStep2[0] = 1;
            gNetFrontStep3[0] = 0;
        } else if (res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            show_lobby_message(0x14);
        }
    }
}

/* The server's answer to "read the floor's room rules" (request 0xA; File 2 0xB), sent by RoomEntry_ReadRules while
   a room is being made. Success moves on to copying the rules; a refusal shows a failure notice (box 0x48).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_005AF970(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0xA, 0xB)) {
        if (res.val == 0) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0]++;
        } else if (res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            show_lobby_message(0x48);
        }
    }
}

/* The server's answer to the new room's settings (request 0xB), sent by Room_Make while a room is being made: goes
   on to the next part. Ignored on the connection-lost screens (screen 6).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void RoomSettings_OnResult(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xB)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}

/* The server's answer to the new room's attributes (its extra settings; request 0xD), sent by Room_Make: goes on to
   the next part.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void RoomAttributes_OnResult(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xD)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}

/* The server's answer to sending the player's short record (the brief play record other players see in the room;
   request 0xC, File 2 0xD), sent by Room_Enter and Room_Make: goes on to the next part, whether it arrived or not.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_short_record_send_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0xC, 0xD)) {
        if (res.val == 0 || res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0]++;
        }
    }
}

/* The server's answer to "send the chosen room's rules" (request 0xE; File 2 0xF), sent by ChosenRoom_Open when the
   player opens a room: goes on to the next part, or shows a failure notice (box 0x48).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_room_rules_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0xE, 0xF)) {
        if (res.val == 0) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0]++;
        } else if (res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            show_lobby_message(0x48);
        }
    }
}

/* The server's answer to "send the chosen room's members" (request 0xF; File 2 0x10), sent by ChosenRoom_Open: goes
   on to the next part. (It tests for screen 6 a second time before moving on; the second test changes nothing.)
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_room_members_answer(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == BY_GAME(0xF, 0x10))) {
        gNetFrontAwaitedRequest[0] = 0;
        if (gNetFront[0] != 6) {
            gNetFrontStep3[0] += 1;
        }
    }
}

/* The server's answer to "leave the lobby" (request 0x11; File 2 0x12), sent by schedule_leave_after_error after an
   error: success goes back to the front end's second screen (FrontEnd_ResetToSecondScreen); a failure puts the
   current screen back to its first part and closes every message box.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_leave_lobby_answer(NET_RES(r)) {
    NET_RES_TAKE(r)
    if (gNetFront[0] != 6 && (u8)gNetFrontAwaitedRequest[0] == BY_GAME(0x11, 0x12)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (r.val == 0) {
            FrontEnd_ResetToSecondScreen();
        } else {
            gNetFrontStep2[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
    }
}

/* The server's answer to "leave the room" (request 0x12; File 2 0x13), sent by Room_LeaveAfterError: success opens
   the room list again; a failure sends the front end to its screen 4 (enter_screen_mode(4)).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_005AFC50(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x12, 0x13)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
#ifdef VERSION_F2
            RoomList_Enter(gLobbyFloor[0]);
#else
            init_dir3_room_frontend();
#endif
        } else {
            enter_screen_mode(4);
        }
    }
}


/* The server's answer to "leave the room" (request 0x13), sent by Room_Enter when entering a room fails part way:
   success puts the room list back to its first part and clears the room picked (D_0062EBA9, byte 0x979, set to -1:
   none); a failure sends the front end to its screen 4.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void func_005AFCC0(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 0x13) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep2[0] = 0;
            D_0062EBA9[0] = -1;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
        } else {
            enter_screen_mode(4);
        }
    }
}

/* The server's answer to "enter this room" (request 0x10; File 2 0x11), sent by Room_Enter when the player joins a
   room: goes on to the next part, or shows the server's own message (box 0x14).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_room_enter_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x10, 0x11)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep3[0]++;
        } else {
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            show_lobby_message(0x14);
        }
    }
}

/* The server's answer to the match data that Room_SendMatchData sends: moves that screen's sub-step (byte 0x12 of the
   lobby's work) on one, unless the connection-lost screens (screen 6) are up.
   Runs once, when the server answers.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void advance_screen_sub_step(void) {
    if (gNetFront[0] != 6) {
        gNetFrontSubStep[0] += 1;
    }
}

#ifdef VERSION_F2
#define MEMBER_VIEW_STEP MemberList_ShiftShown /* File 2's function for the same step */
#else
#define MEMBER_VIEW_STEP MemberView_Step
#endif
#ifdef VERSION_F1_US
#define SHOWN_NAME unk288
#else
#define SHOWN_NAME name
#endif

/* The hand-over screen's member page (the screen before a match where the room's players are listed), every frame
   while it is up. It builds the room's detail or the match details, shows the picked member's record (copied from the
   four members' records whenever the member shown changes), and runs the three-entry menu under it: the second entry
   goes on to the next phase, the third swaps the two views, cancel jumps the cursor to the second. The record's text
   scrolls when it is longer than five lines; in the other view button bits 0x80 and 0x40 turn its four pages.
   Memory used: the four members' records at gScreenWorkMem + 0xD8588 (File 2 0xC3048), the record shown at
   + 0xDA608 (0xC50C8) and the room's details for the match at + 0xDD6C0 (0xC9180).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Handoff_RunMemberScreen(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetPlayerRec *shown;
    NetPlayerRec *p;
    s32 i;

    switch (w->step2) {
    case 0:
        /* Step 0: build the room's detail (step3 0) or the match details; show the picked member's record. Then wait
           11 frames, set the page's flag bytes unk456 and unk43A (what reads them is not yet worked out) and put the
           record's scroll line (D_0023C1C8) and the other view's (unk97E) back to the top. */
        if (w->step3 == 0) {
            RoomDetail_Build(w);
        } else {
#ifdef VERSION_F2
            MatchDetails_BuildF2((NetF2Work *)w);
#else
            MatchDetails_Build(w);
#endif
        }
        w->step2++;
        w->countdown = 0xA;
        w->unk456 = 1;
        *(s16 *)w->unk43A = 1;
        D_0023C1C8 = 0;
        w->unk97E = 0;
        p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
        shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDA608, 0xDA648), 0xC50C8));
        p += l->cur;
        memcpy(shown, p, sizeof(NetPlayerRec));
        memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDD6C0, 0xDD740), 0xC9180)), l->rec[l->cur].info,
               F1_US(0xD0, 0xD4));
        memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
        break;
    case 1:
        /* Step 1: count the 11 frames down (10 to below 0; about a third of a second), then set flag unk450. */
        w->countdown--;
        if (w->countdown < 0) {
            w->step2++;
            w->unk450 = 1;
        }
        break;
    case 2:
        /* Step 2: keep the shown record up to date, then run the menu (unless a chat line is open). unk962 stays set
           while this step runs. */
        w->unk962 = 1;
        if (w->step3 == 0) {
            p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
            shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDA608, 0xDA648), 0xC50C8));
            if (shown->unk3 == 0) {
                for (i = 0; i < 4; i++, p++) {
                    if (p->name[0] != 0 && strcmp(shown->name, p->name) == 0 && p->unk3 != 0) {
                        memcpy(shown, p, sizeof(NetPlayerRec));
                        break;
                    }
                }
            }
            D_0023C1C4 = func_00822DD0(shown->unk20);
#ifdef VERSION_F2
            softkbd_try_open();
#endif
            if (run_chat_line() == 0) {
#ifndef VERSION_F2
                if (open_chat_line_on_key() != 0) {
                    break;
                }
#endif
                if (cursor_nav_byte(&l->choice, 2, 3) == 0) {
                    if (D_0023C1C4 > 5) {
                        cursor_nav_short(&D_0023C1C8, (u16)(D_0023C1C4 - 5), 2);
                    }
                    if (input_pressed(NET_PAD_OK) != 0) {
                        switch (l->choice) {
                        case 0:
                            break;
                        case 1:
                            w->step++;
                            w->step2 = 2;
                            w->step3 = 0;
                            w->unk962 = 0;
                            *(s16 *)w->unk43A = 0;
                            request_bank12_sound_by_event(1);
                            return;
                        case 2:
                            w->step2 = 0;
                            w->step3 ^= 1;
                            l->unk8D8 = l->choice;
#ifdef VERSION_F2
                            if (l->rec[l->cur].SHOWN_NAME[0] == 0) {
                                l->cur = 0;
                            }
                            p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
                            p += l->cur;
                            if (w->step3 == 0) {
                                shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDA608, 0xDA648), 0xC50C8));
                                memcpy(shown, p, sizeof(NetPlayerRec));
                                memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDD6C0, 0xDD740), 0xC9180)),
                                       l->rec[l->cur].info,
                                       F1_US(0xD0, 0xD4));
                                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                            }
#else
                            p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
                            shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDA608, 0xDA648), 0xC50C8));
                            p += l->cur;
                            memcpy(shown, p, sizeof(NetPlayerRec));
                            memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDD6C0, 0xDD740), 0xC9180)),
                                   l->rec[l->cur].info, F1_US(0xD0, 0xD4));
                            memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
#endif
                            request_bank12_sound_by_event(1);
                            break;
                        }
                        w->countdown = 1;
                    } else if (input_pressed(NET_PAD_BACK) != 0) {
                        if (l->choice != 1) {
                            request_bank12_sound_by_event(2);
                            l->choice = 1;
                        }
                    } else if (MEMBER_VIEW_STEP(w) != 0) {
                        D_0023C1C8 = 0;
                        p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
                        shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDA608, 0xDA648), 0xC50C8));
                        p += l->cur;
                        memcpy(shown, p, sizeof(NetPlayerRec));
                        memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDD6C0, 0xDD740), 0xC9180)),
                               l->rec[l->cur].info, F1_US(0xD0, 0xD4));
                        memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                    }
                }
            }
        } else {
            if (MEMBER_VIEW_STEP(w) != 0) {
                p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
                shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDA608, 0xDA648), 0xC50C8));
                p += l->cur;
                memcpy(shown, p, sizeof(NetPlayerRec));
                memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDD6C0, 0xDD740), 0xC9180)), l->rec[l->cur].info,
                       F1_US(0xD0, 0xD4));
                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
            } else if (input_pressed(0x80) != 0) {
                (*(s8 *)&w->unk97B)++;
                *(s8 *)&w->unk97B &= 3;
                w->unk97E = 0;
            } else if (input_pressed(0x40) != 0) {
                (*(s8 *)&w->unk97B)--;
                *(s8 *)&w->unk97B &= 3;
                w->unk97E = 0;
            } else if (gMemberLineCount[0] <= 9
                       || cursor_nav_byte((s8 *)&w->unk97E, (u8)(gMemberLineCount[0] - 9), 2) == 0) {
                cursor_nav_byte(&l->choice, 2, 3);
                if (input_pressed(NET_PAD_OK) != 0) {
                    switch (l->choice) {
                    case 0:
                        break;
                    case 1:
                        w->step++;
                        w->step2 = 2;
                        w->step3 = 0;
                        w->unk962 = 0;
                        *(s16 *)w->unk43A = 0;
                        request_bank12_sound_by_event(1);
                        return;
                    case 2:
                        w->step2 = 0;
                        w->step3 ^= 1;
                        l->unk8D8 = l->choice;
#ifdef VERSION_F2
                        if (l->rec[l->cur].SHOWN_NAME[0] == 0) {
                            l->cur = 0;
                        }
                        p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
                        p += l->cur;
                        if (w->step3 != 0) {
                            shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDA608, 0xDA648), 0xC50C8));
                            memcpy(shown, p, sizeof(NetPlayerRec));
                            memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDD6C0, 0xDD740), 0xC9180)),
                                   l->rec[l->cur].info, F1_US(0xD0, 0xD4));
                            memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                        }
#else
                        p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
                        shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDA608, 0xDA648), 0xC50C8));
                        p += l->cur;
                        memcpy(shown, p, sizeof(NetPlayerRec));
                        memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDD6C0, 0xDD740), 0xC9180)),
                               l->rec[l->cur].info, F1_US(0xD0, 0xD4));
                        memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
#endif
                        request_bank12_sound_by_event(1);
                        break;
                    }
                    w->countdown = 1;
                } else if (input_pressed(NET_PAD_BACK) != 0 && l->choice != 1) {
                    request_bank12_sound_by_event(2);
                    l->choice = 1;
                }
            }
            PlayRecord_FillPage(w);
        }
        if (l->picked.SHOWN_NAME[0] == 0) {
            D_0023C1C8 = 0;
            p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
            shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDA608, 0xDA648), 0xC50C8));
            p += l->cur;
            memcpy(shown, p, sizeof(NetPlayerRec));
            memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDD6C0, 0xDD740), 0xC9180)), l->rec[l->cur].info,
                   F1_US(0xD0, 0xD4));
            memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
        }
        break;
    }
}

void cnLBS_Get_MatchEntryJoinUser(u16, u16 *, u16 *);

void Lobby_ReadRoomJoinedUsers(u16, u8 *);

void cnLBS_Get_RoomMemberList(u16, u8 *, u8 *, u8 *);

typedef struct { char name[0x3A8]; } NetSlotName;
typedef struct { u8 unk0[BY_GAME(0x2C24, F2_WEST(0x2E6C, 0x30AC))]; NetSlotName slots[4]; } NetSlotsView;

/* Finds the next of the room's four member slots after slot i that holds a player other than the one named in
   D_00631CF4 (the name that slot is compared with; what writes it is not yet worked out), going up when dir is set and
   down when not, and wrapping from slot 3 back to slot 0 (and the other way). Answers i itself when no slot fits.
   The member page calls it when the player moves to the next or previous member (MemberView_Step, File 2's
   MemberList_ShiftShown).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 RoomSlot_FindNextListed(s32 i, s32 dir) {
    s32 n = 0;
    s32 start = i;

    do {
        if (dir == 0) {
            i--;
        } else {
            i++;
        }
        i &= 3;
        if (((NetSlotsView *)gNetFront)->slots[i].name[0] != 0 &&
            strcmp(D_00631CF4, ((NetSlotsView *)gNetFront)->slots[i].name) != 0) {
            goto found;
        }
        n++;
    } while (n <= 4);
    i = start;
found:
    return i;
}

/* How long the server's message stays up before the hand-over screen closes, in frames (about 2.5 seconds). */
#define HANDOFF_MESSAGE_FRAMES 76

/* Ends the hand-over screen (the screen between the room and the game). From step 0 it shows the server's message for a
   moment, then resets the screen and closes the keyboard. From step 2 it asks the server to let us out of the annex
   (where players wait before a match) and waits for the answer. Runs every frame while the hand-over screen is in this
   part (dispatch_handoff_phases, File 2's Room_SubpageDispatcher).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_005B3B30(NetFrontWork *w) {
    switch (w->step2) {
    case 0:
        w->step2++;
        w->countdown = HANDOFF_MESSAGE_FRAMES;
        create_modal_for_tagged_text(MODAL_SERVER_MESSAGE, w->serverMessage);
        break;
    case 1:
        w->countdown--;
        if (w->countdown < 0) {
            reset_screen_object_and_close_keyboard((u8 *)gNetFront);
        }
        break;
    case 2:
        w->step2++;
        start_request_timeout();
        w->awaitedRequest = BY_GAME(0x21, 0x22);
        Annex_RequestExit(complete_handoff_exit);
        break;
    case 3:
        wait_request_or_leave();
        break;
    }
}

/* The server's answer to "send the room's member list", asked when the player enters or refreshes a room
   (Room_EnterScreen, refresh_joined_room_directory). It clears gRoomMembers (0xEA0 bytes: four slots of 0x3A8) and, on
   success, reads each of the four slots' id, name and record into the lobby's work.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_room_member_slots_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    s32 i;

    if (gNetFront[0] != 6) {
        memset(gRoomMembers, 0, F2_WEST(0xEA0, 0xEC0));
        if (res.val == 0) {
            for (i = 0; i < 4; i++) {
                u8 *r = (u8 *)gNetFront + i * F2_WEST(0x3A8, 0x3B0);

                cnLBS_Get_RoomMemberList(i, r + BY_GAME(0x2C24, F2_WEST(0x2E6C, 0x309C)), r
                                         + BY_GAME(0x2C2C, F2_WEST(0x2E74, 0x30AC)),
                        r + BY_GAME(0x2C40, F2_WEST(0x2E88, 0x30C0)));
            }
        }
    }
}

void cnLBS_Get_RoomProperty(u16, u8 *);

/* The server's answer to "send the room's property" (a 4-byte value the server keeps for the room), asked when the
   room screen refreshes (refresh_joined_room_directory). It keeps the value in the floor's plaza record (PlazaInfo,
   byte 0x14; D_006294B8 is the same place) and copies its first byte into gLobbyDialogGrow; on a failure the value is
   0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_room_property_answer(NET_RES(r)) {
    NET_RES_TAKE(r)
    if (gNetFront[0] != 6) {
        u32 n = gLobbyFloor[0];

        if (r.val == 0) {
            cnLBS_Get_RoomProperty(n, (u8 *)&PlazaInfo[n - 1] + 0x14);
            gLobbyDialogGrow[0] = D_006294B8[n][0];
        } else {
            *(s32 *)D_006294B8[n] = 0;
        }
    }
}

/* The server's answer to "how many players are in this room", asked when the player enters or refreshes a room. It
   keeps the count in the floor's plaza record (PlazaInfo's joined count; D_006294A6 is the same place); 0 on a
   failure.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_room_user_count_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6) {
        s32 n = gLobbyFloor[0];

        if (res.val == 0) {
            Lobby_ReadRoomJoinedUsers(n, (u8 *)&PlazaInfo[n - 1].joined);
        } else {
            D_006294A6[n].unk0 = 0;
        }
    }
}

/* The server's answer to "who has entered this room's match", asked when the player enters or refreshes a room. It
   reads the room's number from the answer (the 2 bytes at byte 6 of the result) and keeps the match's two player
   counts the server gives (D_0062E682 and D_0062E684, bytes 0x452 and 0x454 of the lobby's work); both 0 on a
   failure.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_match_entry_answer(NET_RES(res)) {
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


/* The server's answer to "send our room's name", asked when the room screen refreshes: keeps the name in the floor's
   plaza record (PlazaInfo's name; D_00629618 is the same place), empty on a failure.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_room_name_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6) {
        s32 i = cnLbc_CheckInFloorOrder(2) - 1;

        if (res.val == 0) {
            Lobby_ReadRoomName(i + 1, PlazaInfo[i].name);
        } else {
            D_00629618[i].unk0 = 0;
        }
    }
}

void cnLBS_Get_RoomJoinInfo(u16, u16 *, u16 *, u16 *, u16 *, u16 *);

/* The server's answer to "send our room's join information", asked when the player enters or refreshes a room: keeps
   the five numbers the server gives (PlazaInfo's ri[0] to ri[4]; what each counts is not yet worked out), all 0 on a
   failure.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_room_join_info_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6) {
        s32 i = cnLbc_CheckInFloorOrder(2) - 1;

        if (res.val == 0) {
            cnLBS_Get_RoomJoinInfo(i + 1, &PlazaInfo[i].ri[0], &PlazaInfo[i].ri[1], &PlazaInfo[i].ri[2],
                                   &PlazaInfo[i].ri[3], &PlazaInfo[i].ri[4]);
        } else {
            PlazaInfo[i].ri[0] = 0;
            PlazaInfo[i].ri[1] = 0;
            PlazaInfo[i].ri[2] = 0;
            PlazaInfo[i].ri[3] = 0;
            PlazaInfo[i].ri[4] = 0;
        }
    }
}

/* The server's answer to "send our room's rules" (request 0x15; File 2 0x16), asked when the room screen refreshes:
   goes on to the next part, whether the rules came or not.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Room_TakeRulesAnswer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x15, 0x16)) {
        if (res.val == 0) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0]++;
        } else if (res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0]++;
        }
    }
}

/* The server's answer to setting the room's property to 1 (request 0x16; File 2 0x17), sent by
   JoinedRoom_AskMatchEntry when the host opens the room's match for entry. Success goes on to the next part; a
   failure jumps to part 7, sub-step 2, of the joined-room screen.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void RoomPropertyOn_OnResult(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x16, 0x17)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep3[0]++;
        } else {
            gNetFrontStep2[0] = 7;
            gNetFrontStep3[0] = 2;
        }
    }
}

/* The server's answer to setting the room's property back to 0 (request 0x17; File 2 0x18), sent by
   JoinedRoom_CancelMatchEntry when the host closes the match's entry. Success goes on to the next part; a failure jumps
   to part 6 of the joined-room screen.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void RoomPropertyOff_OnResult(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x17, 0x18)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep3[0]++;
        } else {
            gNetFrontStep2[0] = 6;
            gNetFrontStep3[0] = 0;
        }
    }
}

/* The server's answer to "leave the room" (request 0x18; File 2 0x19), sent by Room_ShowMessageThenLeave after a
   message: success opens the room list again; a failure puts the screen back to its first part and closes every
   message box.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Room_TakeLeaveAnswer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x18, 0x19)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
#ifdef VERSION_F2
            RoomList_Enter(gLobbyFloor[0]);
#else
            init_dir3_room_frontend();
#endif
        } else {
            gNetFrontStep[0] = 0;
            gNetFrontStep2[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
    }
}

/* The server's answer to Room_RequestTiming (request 0x20; File 2 0x21), the request sent before a match starts to
   line up the players' start time. Success goes on to the next step; a failure shows the server's own message
   (box 0x14) through step 4.
   Runs once, when the server answers.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_timing_value_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x20, 0x21)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep2[0] = 0;
            gNetFrontStep[0]++;
        } else {
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            gNetFrontStep2[0] = 0;
            gNetFrontStep[0] = 4;
            gLobbyMessage[0] = 0x14;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
        }
    }
}

/* Sends the lobby to its screen 9 (the account page's way out, func_005BC370) from its first step. Runs when the
   connection is dropped (InetDisconnect_Run) or File 2's lobby page reloads (LobbyPage_Reload).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void go_to_screen_9(void) {
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gLobbyScreen[0] = 9;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
}

/* The lobby's screen 9, run every frame by Lobby_RunFrame while it is up: when the player chose to keep the account
   (gBrowserKeepAccount set) it opens the account page again (AccountPage_Start); else it frees the online screens'
   moving objects (clr_move_work) as the lobby closes.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_005BC370(void) {
    if (gBrowserKeepAccount != 0) {
        AccountPage_Start();
        return;
    }
    clr_move_work();
}

#ifdef VERSION_F2
/* The room list's step 0, every frame, File 2: part 0 clears the room entry's frame count (byte 0x974), makes the row
   widgets, shows the waiting message (box 0x76) and sets byte 0x45A; part 1 clears the 30 plaza records (0x15C bytes
   each), numbers them 1 to 30 and asks the server for the floor's rooms (request 9; 0xB7 is the most it may send);
   part 2 waits for the answer.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void start_room_list_request(s8 *w) {
    s32 i;

    switch (w[0xF]) {
    case 0:
        w[0xF]++;
        w[F2_WEST(0x974, 0x97C)] = 0;
        alloc_room_browser_rows();
        create_predefined_modal_text_callback(0x76);
        w[0x45A] = 1;
#if defined(NETFRONT_REGIONAL)
        ListRefresh_Stop(w);
#endif
        break;
    case 1:
        w[0xF]++;
        memset(PlazaInfo, 0, 0x28C8);
        for (i = 29; i >= 0; i--) {
            *(u16 *)((u8 *)PlazaInfo + i * 0x15C) = i + 1;
        }
        start_request_timeout();
        w[0x42B] = 9;
        cnLBS_Read_RoomAllocation(0, 0xB7, consume_room_browse_results);
        break;
    case 2:
        wait_request_or_leave();
        break;
    }
}
#else
/* The room list's step 0, every frame, File 1: part 0 clears the list's first row shown (byte 0x444), byte 0x445 and
   the chosen entry (0x94C), makes the row widgets and shows the waiting message (box 0x76); part 1 clears the 30
   plaza records (0x15C bytes each), numbers them 1 to 30 and asks the server for the floor's rooms (request 8; 0xB7
   is the most it may send); part 2 waits for the answer.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void start_room_list_request(s8 *w) {
    s32 i;

    switch (w[0xF]) {
    case 0:
        w[0xF]++;
        w[0x445] = 0;
        w[0x444] = 0;
        w[NFU(0x94C)] = 0;
        alloc_room_browser_rows();
        create_predefined_modal_text_callback(0x76);
        break;
    case 1:
        w[0xF]++;
        memset(PlazaInfo, 0, 0x28C8);
        for (i = 29; i >= 0; i--) {
            *(u16 *)((u8 *)PlazaInfo + i * 0x15C) = i + 1;
        }
        start_request_timeout();
        w[0x42B] = 8;
        cnLBS_Read_RoomAllocation(0, 0xB7, consume_room_browse_results);
        break;
    case 2:
        wait_request_or_leave();
        break;
    }
}
#endif

void cnLBS_Get_PlazaStatus(u16, u8 *);
void Lobby_ReadPlazaJoinedUsers(u16, u8 *);
void Cnet_GetAnnexMember(u16, u8 *, u8 *, u8 *);
/* The server's answer to "send the plaza list" (request 3), sent by File 1's plaza menu (PlazaMenu_RunSteps) when it
   opens. An answer of 2 (still coming) is ignored. Success reads the number of plazas and, for each, numbers it and
   takes its status and its joined-users count (Lobby_ReadPlazaJoinedUsers); it takes no name. Either way it puts the
   plaza menu back to its first step; a failure also keeps the server's message.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void handle_plaza_list_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    s32 i;
    u8 *plaza;

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 3 && res.val != 2) {
        if (res.val == 0) {
            Cnet_GetPlazaCount(gPlazaCount);
            for (i = 0; i < gPlazaCount[0]; i++) {
                plaza = gPlazaList + i * 0x15C;
                *(u16 *)plaza = i + 1;
                cnLBS_Get_PlazaStatus(i + 1, plaza + 0xE);
                Lobby_ReadPlazaJoinedUsers(i + 1, plaza + 2);
            }
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep[0] = 0;
            gNetFrontStep2[0] = 0;
            gNetFrontStep3[0] = 0;
        } else {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep[0] = 0;
            gNetFrontStep2[0] = 0;
            gNetFrontStep3[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* The server's answer to "send the annex's members" (the side room before a match), asked by Annex_RequestLists. It
   clears gRoomMembers (0xEA0 bytes) and, on success, reads each of the four slots' id, name and record into the
   lobby's work (from byte 0x2C24, one slot every 0x3A8 bytes), then fills the four member rows at gScreenWorkMem +
   0xD8588 (0x820 bytes each): the name at byte 4, and bytes 0 and 1 set to 1 (in use, shown) when there is a name.
   Then it moves the screen on a part.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void handle_room_member_names_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    s32 i;
    u8 *row;
    u8 *slot;

    if (gNetFront[0] != 6) {
        memset(gRoomMembers, 0, F2_WEST(0xEA0, 0xEC0));
        if (res.val == 0) {
            row = (u8 *)(gScreenWorkMem[0] + 0xD8588);
            for (i = 0; i < 4; i++, row += 0x820) {
                slot = (u8 *)gNetFront + i * F2_WEST(0x3A8, 0x3B0);
                Cnet_GetAnnexMember(i, slot + 0x2C24, slot + 0x2C2C, slot + 0x2C40);
                memset(row, 0, 0x820);
                strcpy((char *)row + 4, (char *)slot + 0x2C24);
                if ((s8)row[4] != 0) {
                    row[0] = 1;
                    row[1] = 1;
                }
            }
            gNetFrontStep2[0]++;
        }
    }
}

void Cnet_GetLobbyCount();
void Cnet_GetLobbyStatusAt(u16, u8 *);
void Lobby_ReadLobbyJoinedUsers(u16, u8 *);
void Lobby_CopyExplanation(u16, u8 *);
/* The server's answer to "send the lobby list" (request 7), sent by File 1's plaza menu when the player picks a
   plaza. An answer of 2 (still coming) is ignored. Success reads the number of lobbies and, for each, numbers it and
   takes its status, joined-users count and explanation (no name), then moves the menu to step 4 (the lobby list); a
   failure keeps the server's message.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void handle_lobby_list_answer(NET_RES(res)) {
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
            gNetFrontStep[0] = 4;
            gNetFrontStep2[0] = 0;
        } else {
            gNetFrontAwaitedRequest[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* The rows cycle_scenario_choices moves through. */
#define ROW_FIRST BY_GAME(0, 1)
#define ROW_LAST BY_GAME(4, 0xB)

/* On the room entry screen (RoomEntryScreen_Run, every frame), moves the scenario cursor left or right through the
   scenarios that can be picked, wrapping round, with a click sound when it moves. Left is button bits 0x40004 (the
   controller's left, CTRL_LEFT 0x4, plus bit 0x40000), right 0x80008 (CTRL_RIGHT 0x8 plus 0x80000). Each row holds a
   scenario number, or less than 0 when that row has none; it skips those, giving up after 16 tries. The scenario
   under the cursor is copied into byte 6 of the lobby's work.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void cycle_scenario_choices(u8 *w) {
    s32 row = *(s16 *)(w + BY_GAME(NFU(0x520), NF2(0x534)));
    s32 tries;

    if (input_pressed(0x40004) != 0) {
        row--;
        tries = 0;
        if (row < ROW_FIRST) {
            row = ROW_LAST;
        }
        for (; *(s16 *)(w + BY_GAME(NFU(0x49E), NF2(0x4B2)) + row * 2) < 0;) {
            if (--row < ROW_FIRST) {
                row = ROW_LAST;
            }
            if (++tries > 0x10) {
                row = ROW_FIRST;
                break;
            }
        }
        if (*(s16 *)(w + BY_GAME(NFU(0x520), NF2(0x534))) != row) {
            request_bank12_sound_by_event(0);
        }
        *(s16 *)(w + BY_GAME(NFU(0x520), NF2(0x534))) = row;
    } else if (input_pressed(0x80008) != 0) {
        row++;
        tries = 0;
        if (row > ROW_LAST) {
            row = ROW_FIRST;
        }
        for (; *(s16 *)(w + BY_GAME(NFU(0x49E), NF2(0x4B2)) + row * 2) < 0;) {
            if (++row > ROW_LAST) {
                row = ROW_FIRST;
            }
            if (++tries > 0x10) {
                row = ROW_FIRST;
                break;
            }
        }
        if (*(s16 *)(w + BY_GAME(NFU(0x520), NF2(0x534))) != row) {
            request_bank12_sound_by_event(0);
        }
        *(s16 *)(w + BY_GAME(NFU(0x520), NF2(0x534))) = row;
    }
    *(s16 *)(w + 6) = ((s16 *)(w + BY_GAME(NFU(0x49E), NF2(0x4B2))))[*(s16 *)(w + BY_GAME(NFU(0x520), NF2(0x534)))];
}
#undef ROW_FIRST
#undef ROW_LAST

/* The server's answer to "how much time is left in this room" (Lobby_AskRoomTimeLeft's callback), asked by
   Room_RequestLists on the room screen: reads the room's time left into gRoomRestTime, or clears it on a failure.
   (The fan label says "count"; the code reads the time left.)
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_room_count_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6) {
        s32 id = gLobbyFloor[0];

        if (res.val == 0) {
            Room_GetRestTime(id, (u16 *)gRoomRestTime);
        } else {
            gRoomRestTime[0] = 0;
        }
    }
}
