/* FILE 1 JP/US ONLY | online > lobby > friends and mail > member_lookup_screens_f1.c */
/* NETWK.BIN, File 1: the member page and the user search: finding a member by name or from the saved list, then
   joining their room. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "netwk_message_boxes.h"
#include "lobby_rooms_and_floors_f1_decls.h"
#include "online_lobby_friends_and_mail_decls.h"
#include "member_lookup_screens_f1_decls.h"
#include "ctrl_bits.h"

/* Gives the answer to the last member request (search, enter or send): 0 still waiting, 1 failed, 2 done. The
   request's answer comes later than the request ("async" in the fan label), so the waiting steps ask this every frame
   (MemberSearch_WaitAnswer, MessageEntry_AskSend, poll_member_room_join_async_result).
   Name: worked out from what it does (first given by a fan's label list).

   Code note: it is "static" (only this file can call it), as in the original, so the rebuilt callers match.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
static s8 get_member_lookup_async_result_byte() {
    return gMemberRequestResult[0];
}

void RoomHeader_MakeWidgets(u8 *, s32);

/* Opens the user search, the lobby screen for finding another player by their member ID. It clears the last search's
   answer, copies the saved friend list to a working copy, and puts up the four-entry menu. In: w, the front end's
   work (gNetFront); m, the search's own state (m->screen its phase). Out: -1, still running.
   Runs for one frame when the player picks the user search (phase 0 of dispatch_member_lookup_phases).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 init_member_lookup_modal(u8 *w, NetFriendMenu *m) {
    /* Go on to phase 1, the menu. */
    m->screen++;
    /* Clear the last search's answer: the member's place and message (0x20A bytes from 0xFA8). */
    memset(w + NFU(0xFA8), 0, 0x20A);
    /* Work on a copy of the saved friends (tmp_friend_data). */
    FriendData_CopyToTemp();
    /* Remove the last screen's parts, then add the header and the menu. */
    clear_overlay_callback_pool();
    RoomHeader_MakeWidgets(w, 0);
    spawn_menu_widgets_from_table(0x10, 0, (u8 *)&m->cursor, 4);
    return -1;
}

s32 UserSearch_IsIdLengthValid(NetFrontWork *);

/* The user search's menu. Its four entries: pick a saved member, type a member ID, send that member a message, find the
   member. The last two need a 6-character ID first. When the game runs it: every frame of phase 1. In: w, the front
   end's work; m, the search's state. Out: -2 when the player backs out, else -1. Step 0: the cursor moves; confirm
   picks the entry (or buzzes), cancel leaves. Step 1: after 8 frames the chosen entry opens (phases 2 to 5).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 UserSearch_RunMenu(u8 *w, NetFriendMenu *m) {
    switch (m->step) {
    case 0:
        /* Step 0: move the cursor over the four entries. */
        m->unkC = 0;
        cursor_nav_byte(&m->cursor, F1_US(3, 2), 3);
        /* Confirm: entries 2 and 3 buzz (sound 5) until a 6-character ID is typed; else flash the entry and wait 8
           frames (sound 1, the confirm sound). */
        if (input_pressed(PAD_OK) != 0) {
            if ((m->cursor == 2 || m->cursor == 3) && UserSearch_IsIdLengthValid((NetFrontWork *)w) == 0) {
                request_bank12_sound_by_event(5);
            } else {
                m->step++;
                m->sub = 0;
                m->unkB = 1;
                m->wait = 8;
                request_bank12_sound_by_event(1);
            }
        } else if (input_pressed(PAD_BACK) != 0) {
            /* Cancel: the cancel sound, and leave the user search. */
            request_bank12_sound_by_event(2);
            return -2;
        }
        break;
    case 1:
        /* Step 1: count down the 8 frames, then open the chosen entry as the next phase. */
        m->wait--;
        if (m->wait < 0) {
            switch (m->cursor) {
            case 0:
                /* Pick a saved member (phase 2). */
                m->screen = 2;
                m->step = 0;
                m->sub = 0;
                break;
            case 1:
                /* Type a member ID (phase 3). */
                m->screen = 3;
                m->step = 0;
                m->sub = 0;
                break;
#ifdef VERSION_F1_US
            case 2:
                m->screen = 5;
                m->step = 0;
                m->sub = 0;
                break;
#else
            case 2:
                /* Write a message (phase 4); close the menu's parts first. */
                m->screen = 4;
                m->step = 0;
                m->sub = 0;
                gNetMenuPartsClose[0] = 1;
                break;
            case 3:
                /* Find the member (phase 5). */
                m->screen = 5;
                m->step = 0;
                m->sub = 0;
                break;
#endif
            }
        }
        break;
    }
    return -1;
}

void init_saved_member_list(u8 *, NetFriendMenu *);
void navigate_saved_members(u8 *, NetFriendMenu *);
void apply_saved_member_selection(u8 *, NetFriendMenu *);

/* Phase 2 of the user search: the list of saved members (friends). It runs the list's current step: 0 sets it up, 1
   moves through it, 2 takes the member picked, 3 deletes one. In: w, the front end's work; m, the search's state
   (m->step the list's step). Out: -1, still running.
   Runs every frame while the saved member list is up (phase 2).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 dispatch_saved_member_list(u8 *w, NetFriendMenu *m) {
    switch (m->step) {
    case 0:
        init_saved_member_list(w, m);
        break;
    case 1:
        navigate_saved_members(w, m);
        break;
    case 2:
        apply_saved_member_selection(w, m);
        break;
    case 3:
        SavedMembers_StepDelete(w, m);
        break;
    }
    return -1;
}

/* Sets up the saved member list: counts the saved names (up to 50), puts the cursor on the first, and builds the list
   (none when no names are saved). In: w, the front end's work; m, the search's state.
   Runs when the player opens the saved member list from the user search's menu.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void init_saved_member_list(u8 *w, NetFriendMenu *m) {
    /* Go on to step 1, moving through the list. */
    m->step++;
    m->sub = 0;
    /* Count the saved names; cursor, first row shown and the row's small menu all at the top. */
    m->rowCount = count_nonempty_names((ObSlot30 *)tmp_friend_data, 0x32);
    m->cursor = 0;
    m->row = 0;
    m->choice = 0;
    /* Swap the screen's parts for the list's header and rows. */
    clear_overlay_callback_pool();
    RoomHeader_MakeWidgets(w, 1);
    if (m->rowCount != 0) {
        spawn_menu_widgets_from_table(0x11, 0, (u8 *)&m->choice, m->rowCount);
    }
}

void init_member_id_keyboard(NetFrontWork *, NetFriendMenu *);
void MemberId_ReadKeyboard(NetFrontWork *, NetFriendMenu *);

/* Phase 3 of the user search: typing a member ID on the on-screen keyboard. Step 0 opens the keyboard, step 1 reads it.
   In: w, the front end's work; m, the search's state (m->step the step). Out: -1, still running.
   Runs every frame while the player types a member ID (phase 3).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 dispatch_member_id_keyboard(void *w, NetFriendMenu *m) {
    switch (m->step) {
    case 0:
        init_member_id_keyboard(w, m);
        break;
    case 1:
        MemberId_ReadKeyboard(w, m);
        break;
    }
    return -1;
}

/* Opens the on-screen keyboard for a member ID of exactly 6 characters, typed into w->memberId.
   Runs when the player chooses to type a member ID.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void init_member_id_keyboard(NetFrontWork *w, NetFriendMenu *m) {
    m->step++;
    m->sub = 0;
    SoftKeyboard_pos_set(76.0f, 0x118);
    SoftKeyboard_set(1, F1_US(6, 0), F1_US(6, 0xF), w->memberId);
}

/* Reads the member ID keyboard each frame. When the player confirms, it looks the ID up in the saved friends and copies
   that friend's comment beside it. Confirm or cancel then closes the keyboard and goes back to the menu. In: w, the
   front end's work; m, the search's state.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MemberId_ReadKeyboard(NetFrontWork *w, NetFriendMenu *m) {
    s32 i;
    NetPadState *pad = &gNetPad;
    /* The keyboard's answer: 0 still typing, 1 confirmed, -1 cancelled. */
    s32 r = SoftKeyboard_move(w->memberId, pad->unk0, pad->unk8 | pad->unk10);

    switch ((s8)r) {
    case 0:
        break;
    case 1:
        /* Confirmed: clear the old comment; if the ID is a saved friend, copy their comment (16 bytes). */
        memset(w->memberId + 8, 0, 0x14);
        i = find_first_name_row((NetListName *)tmp_friend_data, 0x32, w->memberId);
        if (i != -1) {
            strncpy(w->memberId + 8, (char *)&((NetListName *)tmp_friend_data)[i].name[NET_ID_LEN], 0x10);
        }
    case -1:
        /* Falls through from case 1: either way, back to the menu (phase 1) and close the keyboard. */
        m->screen = 1;
        m->step = 0;
        m->sub = 0;
        SoftKeyboard_exit();
        break;
    }
}

void MessageEntry_BuildMenu();
void MessageEntry_Choose();
void MessageEntry_TypeText();
void MessageEntry_AskSend();
void MemberMenu_Return();

/* Phase 4 of the user search: writing a message to the member. It runs the current step: 0 builds the menu, 1 the
   three-way choice (send, type the text, back), 2 types the text, 3 asks and sends, 4 goes back to the search menu. In:
   w, the front end's work; m, the search's state (m->step the step). Out: -1, still running.
   Runs every frame while the message screen is up (phase 4).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 MessageEntry_Run(void *w, NetFriendMenu *m) {
    switch (m->step) {
    case 0:
        MessageEntry_BuildMenu();
        break;
    case 1:
        MessageEntry_Choose();
        break;
    case 2:
        MessageEntry_TypeText();
        break;
    case 3:
        MessageEntry_AskSend();
        break;
    case 4:
        MemberMenu_Return();
        break;
    }
    return -1;
}

/* Builds the message screen's three-entry menu (send, type the text, back), with the cursor on the middle entry. In:
   the first value is not used (the original passes the front end's work); o, the search's state.
   Runs when the message screen opens or its keyboard closes.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MessageEntry_BuildMenu(s32 a0, u8 *o) {
    ((s8 *)o)[1]++;
    o[2] = 0;
    o[6] = 1;
    spawn_menu_widgets_from_table(0x12, 0, o + 6, 3);
}

s8 get_member_lookup_async_result_byte();
void UserSearch_SendMessage(NetFrontWork *);

/* Asks "Send this message?" and, on yes, sends it. When the game runs it: every frame of the message screen's step 3.
   In: w, the front end's work; m, the search's state (m->sub the step, m->wait a frame counter). The yes/no cursor is
   w[0x43C] (1 no, 0 yes). Steps: 0 open the question (message -0x7A, the byte 0x86: "Send this message?"); 1 wait 16
   frames (about half a second); 2 the player picks yes or no; 3 wait, close the question; 4 yes: show "Sending"
   (message 0x5C); no: back to the three-way choice; 5 send it; 6 wait for the server; 7 failed: show the server's
   message; 8 done: show "Sent" (message 0x73); 9 close the box after 76 frames (about 2.5 seconds; a failure's
   message stays 136 frames, about 4.5 seconds); 10 back to the three-way choice.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MessageEntry_AskSend(s8 *w, NetFriendMenu *m) {
    switch (m->sub) {
    case 0:
        /* Step 0: open the yes/no question (cursor on no) and wait 16 frames. */
        m->sub++;
        w[0x43C] = 1;
        w[0x43F] = 0;
        m->wait = 0x10;
        create_modal_with_choice_cursor(-0x7A, w + 0x43C);
        break;
    case 1:
        /* Step 1: count down the wait. */
        m->wait--;
        if (m->wait <= 0) {
            m->sub++;
        }
        break;
    case 2:
        /* Step 2: left (or the keyboard's Left Arrow, USB key code 0x50, or Shift with Tab, 0x2B; gNetUsbMods bits
           0x22 are the two Shift keys) moves to yes; right (Right Arrow, 0x4F, or Tab) moves to no. The codes are
           written as the letters 'P', 'O' and '+' that have the same numbers. */
        if (input_pressed(0x40004) != 0 || gNetUsbKey[0] == 'P' || (gNetUsbKey[0] == '+'
                && (gNetUsbMods[0] & 0x22) != 0)) {
            if (w[0x43C] != 0) {
                request_bank12_sound_by_event(0);
            }
            w[0x43C] = 0;
        } else if (input_pressed(0x80008) != 0 || gNetUsbKey[0] == 'O' || gNetUsbKey[0] == '+') {
            if (w[0x43C] == 0) {
                request_bank12_sound_by_event(0);
            }
            w[0x43C] = 1;
        } else if (input_confirm_pressed() != 0) {
            /* Confirm: flash the answer, wait 8 frames. */
            m->sub++;
            w[0x43F] = 1;
            m->wait = 8;
            request_bank12_sound_by_event(1);
        } else if (input_cancel_pressed() != 0) {
            /* Cancel: back to the three-way choice and close the question. */
            m->step = 1;
            m->sub = 0;
            request_bank12_sound_by_event(2);
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 3:
        /* Step 3: after the wait, close the question. */
        m->wait--;
        if (m->wait < 0) {
            m->sub++;
            w[0x43F] = 0;
            m->wait = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 4:
        /* Step 4: no goes back to the choice; yes shows "Sending" for 76 frames. */
        m->wait--;
        if (m->wait < 0) {
            if (w[0x43C] != 0) {
                m->step = 1;
                m->sub = 0;
            } else {
                m->sub = 5;
                m->wait = 0x4C;
                create_predefined_modal_text_callback(0x5C);
            }
        }
        break;
    case 5:
        /* Step 5: send the message. */
        m->wait--;
        if (m->wait <= 0) {
            m->sub++;
            UserSearch_SendMessage((NetFrontWork *)w);
        }
        break;
    case 6:
        /* Step 6: wait for the server's answer (1 failed, 2 sent), then close the box. */
        switch ((s8)get_member_lookup_async_result_byte(0)) {
        case 0:
            break;
        case 1:
            m->sub = 7;
            m->wait = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
            break;
        case 2:
            m->sub = 8;
            m->wait = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
            break;
        }
        break;
    case 7:
        /* Step 7: failed: show the server's message for 76 frames. */
        m->wait--;
        if (m->wait <= 0) {
            m->sub = 9;
            m->wait = 0x4C;
            create_modal_for_tagged_text(0x14, w + 0x5C8);
        }
        break;
    case 8:
        /* Step 8: sent: show "Sent" for 76 frames. */
        m->wait--;
        if (m->wait <= 0) {
            m->sub++;
            m->wait = 0x4C;
            create_predefined_modal_text_callback(0x73);
        }
        break;
    case 9:
        /* Step 9: close the box. */
        m->wait--;
        if (m->wait <= 0) {
            m->sub++;
            m->wait = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 10:
        /* Step 10: back to the three-way choice. */
        m->wait--;
        if (m->wait <= 0) {
            m->step = 1;
            m->sub = 0;
        }
        break;
    }
}

/* Goes back from the message screen to the user search's menu, with the cursor on its third entry (send a message). It
   first closes the message screen's parts, then on the next frame builds the menu. In: w, the front end's work; m,
   the search's state.
   Runs over two frames when the player leaves the message screen.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MemberMenu_Return(u8 *w, NetFriendMenu *m) {
    switch (m->sub) {
    case 0:
        /* First frame: close the message screen's parts. */
        m->sub++;
        gNetMenuPartsClose[0] = 1;
        break;
    case 1:
        /* Next frame: back to phase 1 with the cursor on entry 2, and build the menu. It sets the lobby work's byte
           0x456 to 1 (what reads it is not yet worked out). */
        w[0x456] = 1;
        m->screen = 1;
        m->step = 0;
        m->sub = 0;
        m->cursor = 2;
        spawn_menu_widgets_from_table(0x10, 0, (u8 *)&m->cursor, 4);
        break;
    }
}

void MemberSearch_Start(u8 *, NetFriendMenu *);
void MemberSearch_StartJoin(s32, u8 *);
void MemberSearch_WaitAnswer(u8 *, NetFriendMenu *);
void MemberSearch_ShowError(u8 *, NetFriendMenu *);

/* Phase 5 of the user search: finding the member on the server. It runs the current step: 0 shows "Searching" and asks,
   1 waits for the answer, 2 found: goes on to the join, 3 not found: shows the error. In: w, the front end's work;
   m, the search's state. Out: -1, still running.
   Runs every frame while the search for the member runs (phase 5).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 MemberSearch_Run(u8 *w, NetFriendMenu *m) {
    switch (m->step) {
    case 0:
        MemberSearch_Start(w, m);
        break;
    case 1:
        MemberSearch_WaitAnswer(w, m);
        break;
    case 2:
        MemberSearch_StartJoin((s32)w, (u8 *)m);
        break;
    case 3:
        MemberSearch_ShowError(w, m);
        break;
    }
    return -1;
}

void UserSearch_RequestMember(NetFrontWork *);

/* Shows "Searching" (message 0x64) for 46 frames (about 1.5 seconds), then asks the server where the member is
   (UserSearch_RequestMember). In: w, the front end's work; m, the search's state.
   Runs every frame of that wait, after the player asks to find a member.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MemberSearch_Start(u8 *w, NetFriendMenu *m) {
        switch (m->sub) {
    case 0:
        /* Step 0: show "Searching" and start the 46-frame wait. */
        m->sub++;
        m->wait = 0x2E;
        create_predefined_modal_text_callback(0x64);
        break;
    case 1:
        /* Step 1: after the wait, send the search and go on to step 1 of the phase (wait for the answer). */
        m->wait--;
        if (m->wait <= 0) {
            m->step++;
            m->sub = 0;
#ifdef VERSION_F1_US
            m->wait = 0x384; /* SLUS_207.65 waits up to 900 frames for the answer */
#endif
            UserSearch_RequestMember((NetFrontWork *)w);
        }
        break;
    }
}

/* Waits for the search's answer. Not found: close the box, buzz (sound 5) and go to the error step. Found: close the
   box, play sound 4 and go on to the join. In: w, the front end's work; m, the search's state.
   Runs every frame until the server answers.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MemberSearch_WaitAnswer(u8 *w, NetFriendMenu *m) {
    switch ((s8)get_member_lookup_async_result_byte(0)) {
    case 0:
        break;
    case 1:
        /* Failed: the error step (3) after 6 frames. */
        m->step = 3;
        m->sub = 0;
        m->wait = 6;
        request_modal_close_by_id_or_all_marker(0x4C);
        request_bank12_sound_by_event(5);
        break;
    case 2:
        /* Found: the join step (2) after 6 frames. */
        m->step = 2;
        m->sub = 0;
        m->wait = 6;
        request_modal_close_by_id_or_all_marker(0x4C);
        request_bank12_sound_by_event(4);
        break;
    }
}

/* The member was found: move on to phase 6, the join question, and close the search's parts. In: the first value is
   not used (the original passes the front end's work); o, the search's state.
   Runs for one frame, once the member is found.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MemberSearch_StartJoin(s32 a0, u8 *o) {
    o[0] = 6;
    o[1] = 0;
    o[2] = 0;
    gNetMenuPartsClose[0] = 1;
}

/* The member was not found: after the wait, shows the server's message for 76 frames (about 2.5 seconds), then goes
   back to the search menu. In: w, the front end's work; m, the search's state.
   Runs every frame while the error shows.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MemberSearch_ShowError(u8 *w, NetFriendMenu *m) {
        switch (m->sub) {
    case 0:
        /* Step 0: after the wait, show the server's message. */
        m->wait--;
        if (m->wait <= 0) {
            m->sub++;
            m->wait = 0x4C;
            /* Code note: w goes in a third time though create_modal_for_tagged_text does not use it; the original does
               this, so ours must. */
            create_modal_for_tagged_text(0x14, (s32)w + NFU(0x5C8), w);
        }
        break;
    case 1:
        /* Step 1: after 76 frames, back to the menu (phase 1) and close the box. */
        m->wait--;
        if (m->wait <= 0) {
            m->screen = 1;
            m->step = 0;
            m->sub = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    }
}

void MemberSearch_AskJoin();
void MemberJoin_MoveCursor();
void show_member_join_progress();
void request_found_member_join();
void poll_member_room_join_async_result();
void show_join_failure();
/* The state of a screen waiting to enter the chosen room (validate_found_member_room's second argument). */
typedef struct {
    u8 unk0[2];
    s8 step;                        /* 0x2 */
    u8 unk3[0x11];
    s16 msg;                        /* 0x14: the message when entry is refused */
    u8 unk16[2];
    s32 wait;                       /* 0x18 */
} RoomEnterStep;
void validate_found_member_room(NetFrontWork *, RoomEnterStep *);

/* Phase 6 of the user search: going to the member found. It runs the current step: 0 and 1 ask whether to follow the
   member, 2 shows "Entering", 3 sends the request, 4 waits for the answer, 5 shows a failure and 6 checks the room
   before going in. In: w, the front end's work; m, the search's state (m->step the step). Out: -1, still running.
   Runs every frame while the player goes to the member found (phase 6).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 MemberJoin_Run(void *w, NetFriendMenu *m) {
    switch (m->step) {
    case 0:
        MemberSearch_AskJoin();
        break;
    case 1:
        MemberJoin_MoveCursor();
        break;
    case 2:
        show_member_join_progress();
        break;
    case 3:
        request_found_member_join();
        break;
    case 4:
        poll_member_room_join_async_result();
        break;
    case 5:
        show_join_failure();
        break;
    case 6:
        validate_found_member_room((NetFrontWork *)w, (RoomEnterStep *)m);
        break;
    }
    return -1;
}

/* Says whether the player can follow the member found: 1 when the member is on the same lobby level as us
   (ClassInfo_by39, the number chosen at the first lobby level), that number is 2, the kind of place the search found
   them in is 3 (foundPlaceKind; 3 is the only kind that lets a player follow), and the member is in an area (or on a
   floor) other than ours. Else 0. What level 2 and place kind 3 are called on screen is not yet worked out. In: w, the
   front end's work; m, passed but not used. Called when the join question is built and when the player confirms it.
   Name: worked out from what it does.

   Code note: it is "static" (only this file can call it), as in the original, so the rebuilt callers match.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
static s32 MemberSearch_CanFollow(NetFrontWork *w, NetFriendMenu *m) {
    s32 r = 0;
    u16 level = w->foundLevel;
    s32 sub;

    /* Same level, level 2, and the place kind 3. */
    if (ClassInfo_by39[0] == level && level == 2 && w->foundPlaceKind == 3) {
        /* An area, and not the one we are in already. */
        sub = w->foundArea;
        if (sub != 0 && ((u16)sub != gLobbyArea[0] || w->foundFloor != gLobbyFloor[0])) {
            r = 1;
        }
    }
    return r;
}

s32 MemberSearch_CanFollow(NetFrontWork *w, NetFriendMenu *m);

/* Starts the join question ("Go to this member?"): two entries, cursor on the first. The menu's look comes from the
   lobby's menu tables: table 0x13 when the player can follow the member, table 0x15 when they cannot (its entries are
   not yet checked on screen). In: w, the front end's work; m, the search's state.
   Runs for one frame before the question comes up.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MemberSearch_AskJoin(NetFrontWork *w, NetFriendMenu *m) {
    m->step++;
    m->sub = 0;
    m->cursor = 0;
    m->unkC = 1;
    if (MemberSearch_CanFollow(w, m) == 0) {
        spawn_menu_widgets_from_table(0x15, 1, (u8 *)&m->cursor, 2);
    } else {
        spawn_menu_widgets_from_table(0x13, 1, (u8 *)&m->cursor, 2);
    }
}

/* The join question's two entries: follow the member, or not. Left and right move the cursor. Confirm on the first
   entry follows the member (or buzzes when we cannot); confirm on the second goes back through the failure step. Cancel
   puts the cursor on the second entry. In: w, the front end's work; m, the search's state.
   Runs every frame while the question is up.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MemberJoin_MoveCursor(NetFrontWork *w, NetFriendMenu *m) {
    /* Left and right move between the two entries (button 0x80008 is right, CTRL_RIGHT 0x8 plus 0x80000; 0x40004 is
       left). */
    if (m->cursor == 0) {
        if (input_pressed(0x80008) != 0) {
            m->cursor = 1;
            request_bank12_sound_by_event(0);
        }
    } else {
        if (input_pressed(0x40004) != 0) {
            m->cursor = 0;
            request_bank12_sound_by_event(0);
        }
    }
    /* Confirm. */
    if (input_confirm_pressed() != 0) {
        if (m->cursor == 0) {
            /* First entry: follow the member after 8 frames, or buzz when we cannot. */
            if (MemberSearch_CanFollow(w, m) != 0) {
                m->step++;
                m->sub = 0;
                request_bank12_sound_by_event(1);
                m->wait = 8;
            } else {
                request_bank12_sound_by_event(5);
            }
        } else {
            /* Second entry: back out through the failure step's last part (step 5, sub-step 2). */
            m->step = 5;
            m->sub = 2;
            request_bank12_sound_by_event(1);
            m->wait = 8;
        }
    } else if (input_cancel_pressed() != 0) {
        /* Cancel: move the cursor to the second entry. */
        if (m->cursor == 0) {
            m->cursor = 1;
            request_bank12_sound_by_event(2);
        }
    }
}

typedef struct { u8 unk0; s8 unk1; u8 unk2; u8 pad3[0x15]; s32 unk18; } ObStepTimer;

/* After the wait, shows "Entering" (message 0x34) for 46 frames (about 1.5 seconds) and goes on to the request step.
   In: w, not read; m, the search's state.
   Runs every frame of that wait, after the player chooses to follow.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void show_member_join_progress(void *w, ObStepTimer *p) {
    p->unk18--;
    if (p->unk18 <= 0) {
        p->unk1++;
        p->unk2 = 0;
        p->unk18 = 0x2E;
        create_predefined_modal_text_callback(0x34);
    }
}

#define F(T, p, o) (*(T *)((u8 *)(p) + (o)))
void UserSearch_RequestEnter(s32, u8 *);

/* After the wait, asks the server to take us to the member's level, area and floor (UserSearch_RequestEnter), and goes
   on to the next step. In: the front end's work (passed on to the request); o, the search's state.
   Runs for one frame after "Entering" shows.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void request_found_member_join(s32 a0, u8 *o) {
    F(s32, o, 0x18)--;
    if (F(s32, o, 0x18) <= 0) {
        ((s8 *)o)[1]++;
        o[2] = 0;
        UserSearch_RequestEnter(a0, o);
    }
}

/* Waits for the server's answer to the enter request. Failed: close the box and go to the failure step. Done: go on to
   the room check. In: w, not read; m, the search's state.
   Runs every frame until the server answers.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void poll_member_room_join_async_result(u8 *w, NetFriendMenu *m) {
    switch ((s8)get_member_lookup_async_result_byte(0)) {
    case 0:
        break;
    case 1:
        m->step = 5;
        m->sub = 0;
        m->wait = 6;
        request_modal_close_by_id_or_all_marker(0x4C);
        break;
    case 2:
        m->step = 6;
        m->sub = 0;
        break;
    }
}

void RoomDetails_TakeAnswer(NET_RES_T);
void MemberEnter_TakeAreaAnswer(NET_RES_T);
void UserSearch_OpenMemberFloor(NetFrontWork *);

/* Checks the member's room before the player goes in. It asks for the room's details, then refuses when we are not on a
   room screen, the room is for another disc number, or its hard disk rule does not fit us. A refusal shows its message
   and takes the player back to the floor list. When the game runs it: every frame of the join's step 6. In: w, the
   front end's work; s, the search's state. Steps: 0 ask for the room's details; 1 wait; 2 check the room; 3 wait up to
   1,800 frames to get in; 4 to 8 show the refusal and leave the area; 9 open the floor list. Refusal messages: 0xAA not
   on a room screen or the member on no floor, 0xA5 another disc number, 0xA8 the room bars games run from the hard
   disk, 0xA6 the room wants them, 0xA9 no way in.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void validate_found_member_room(NetFrontWork *w, RoomEnterStep *s) {
    s32 attr;
    u32 disc;

    switch (s->step) {
    case 0:
        /* Step 0: ask for the room's details (request 8). */
        start_request_timeout();
        w->awaitedRequest = 8;
        cnLBS_Read_RoomAllocation(0, 0x80, RoomDetails_TakeAnswer);
        s->step++;
        break;
    case 1:
        /* Step 1: wait for the answer (RoomDetails_TakeAnswer moves the step on). */
        wait_request_or_leave();
        break;
    case 2:
        /* Step 2: check the room. */
        cnLbc_CheckInFloorOrder(2);
        cnLBS_Get_RoomProperty(gMemberFoundFloor[0], &attr);
        /* Not on a room screen, or the member is on no floor: message 0xAA. */
        if (w->unk0 != 4 || w->foundFloor == 0) {
            s->step = 4;
            s->msg = 0xAA;
            break;
        }
        /* The room's disc number (the four bits at bits 20 to 23 of the room's property, a number 0 to 15); not ours
           (D_00306645): message 0xA5. */
        disc = (u32)(attr & 0xF00000) >> 20;
        if (disc != D_00306645[0]) {
            s->step = 4;
            s->msg = 0xA5;
            w->unk49D = disc;
            break;
        }
        /* gHardDiskState is 2 when the game runs installed on the hard disk. The property's mark 0x10000: the room
           bars that (message 0xA8); mark 0x20000: the room wants it (message 0xA6). */
        if (attr & 0x10000) {
            if (gHardDiskState[0] == 2) {
                s->step = 4;
                s->msg = 0xA8;
                break;
            }
        } else if ((attr & 0x20000) && gHardDiskState[0] != 2) {
            s->step = 4;
            s->msg = 0xA6;
            break;
        }
        /* All checks passed: wait up to 1,800 frames (a minute) to get in; unk974 counts the frames left. */
        s->step++;
        w->unk974 = 0x708;
        break;
    case 3:
        /* Step 3: the room's answer to our entry (the lobby work's byte unk979, set when the server answers): 0 we
           are in, 1 refused; or the time ran out. */
        w->unk974--;
        if (w->unk979 == 0) {
            UserSearch_OpenMemberFloor(w);
        } else if ((s8)(s32)w->unk979 == 1) {
            s->step = 4;
            s->msg = 0xA9;
        } else if (w->unk974 <= 0) {
            s->step = 4;
            s->msg = 0xA9;
        }
        break;
    case 4:
        /* Step 4: close the box. */
        s->step++;
        s->wait = 4;
        request_modal_close_by_id_or_all_marker(0x4C);
        break;
    case 5:
        /* Step 5: show the refusal for 136 frames and leave the area (request 0x13). */
        s->wait--;
        if (s->wait <= 0) {
            s->step++;
            s->wait = 0x88;
            create_predefined_modal_text_callback((s8)s->msg);
            start_request_timeout();
            w->awaitedRequest = 0x13;
            NET_ROOMS_STEP(w);
            Room_RequestLeave(MemberEnter_TakeAreaAnswer);
        }
        break;
    case 6:
        /* Step 6: wait for the server. */
        wait_request_or_leave();
        break;
    case 7:
        /* Step 7: close the box. */
        s->wait--;
        if (s->wait <= 0) {
            s->step++;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 8:
        /* Step 8: a last short wait. */
        s->wait--;
        if (s->wait <= 0) {
            s->step++;
        }
        break;
    case 9:
        /* Step 9: back to the floor list. */
        init_dir3_room_frontend();
        break;
    }
}

/* The server's answer to the room details request (8). Done: the room check goes on. Failed: the join goes to its
   failure step and keeps the server's message. A late answer (the front end left, screen 6, or waits for another
   request) is ignored. In: res, the answer (0 done, 2 not finished yet, else failed).
   Runs when the server answers.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void RoomDetails_TakeAnswer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && (u8)(u8)gNetFrontAwaitedRequest[0] == 8) {
        NetLobbySel *s = gLobbySelection;

        if (res.val != 2) {
            if (res.val == 0) {
                gNetFrontAwaitedRequest[0] = 0;
                s->unk2++;
                s->unk3 = 0;
            } else {
                gNetFrontAwaitedRequest[0] = 0;
                s->unk1 = 5;
                s->unk2 = 0;
                s->unk18 = 6;
                request_modal_close_by_id_or_all_marker(0x4C);
                cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            }
        }
    }
}

/* The server's answer to the leave-area request (0x13) after a refusal. Done: closes the lobby list (gLobbyListOpen
   0), moves the lobby's selection byte D_0062EB02 on one, and takes as ours the member's level and area that the
   search kept earlier (gMemberFoundLevel, gMemberFoundArea; this answer brings none). Failed: the error screen
   (mode 4). A late answer is ignored. In: res, the answer (0 done).
   Runs when the server answers.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MemberEnter_TakeAreaAnswer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && (u8)gNetFrontAwaitedRequest[0] == 0x13) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gLobbyListOpen[0] = 0;
            D_0062EB02[0]++;
            ClassInfo_by39[0] = gMemberFoundLevel[0];
            gLobbyArea[0] = gMemberFoundArea[0];
        } else {
            enter_screen_mode(4);
        }
    }
}

/* Says whether the typed member ID is exactly 6 characters long: 1 yes, 0 no.
   Called from the user search's menu (UserSearch_RunMenu) when the player confirms "send a message" or "find"
   (entries 2 and 3), which need an ID; a wrong length buzzes.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 UserSearch_IsIdLengthValid(NetFrontWork *w) {
    if (w->memberId[0] != 0 && strlen(w->memberId) == 6) {
        return 1;
    }
    return 0;
}

void MessageSend_TakeAnswer(NET_RES_T);
void Mail_RequestSend(char *, char *, void (*)(NET_RES_T));

/* Sends the typed message to the typed member ID (request 0x1C). The answer comes to MessageSend_TakeAnswer. In: w, the
   front end's work.
   Runs when the player confirms "send" on the message screen.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void UserSearch_SendMessage(NetFrontWork *w) {
    w->step = 2;
    w->step2 = 0;
    /* Clear the answer (0: waiting). */
    w->requestResult = 0;
    start_request_timeout();
    w->awaitedRequest = 0x1C;
    Mail_RequestSend(w->memberId, w->messageText, MessageSend_TakeAnswer);
}

/* The server's answer to the send message request (0x1C): notes 2 (sent) or 1 (failed, and keeps the server's message).
   A late answer is ignored. In: res, the answer (0 done).
   Runs when the server answers.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MessageSend_TakeAnswer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && (u8)gNetFrontAwaitedRequest[0] == 0x1C) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep[0] = 1;
        gNetFrontStep2[0] = 0;
        if (res.val == 0) {
            gMemberRequestResult[0] = 2;
        } else {
            gMemberRequestResult[0] = 1;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

void MemberSearch_TakeAnswer(NET_RES_T);

/* Asks the server where the member with the typed ID is (request 0x1D). The answer comes to MemberSearch_TakeAnswer.
   In: w, the front end's work.
   Runs once the "Searching" wait ends.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void UserSearch_RequestMember(NetFrontWork *w) {
    w->step = 2;
    w->step2 = 0;
    w->requestResult = 0;
    start_request_timeout();
    w->awaitedRequest = 0x1D;
    LobbyReq_SearchUser(w->memberId + NET_KEY_OFS, MemberSearch_TakeAnswer);
}

void cnLBS_Get_SerchUserPlaceMessage(u8 *);

/* The server's answer to the member search (0x1D). Found: notes 2 and keeps the member's level, area, floor, place kind
   and message. Not found: notes 1 and keeps the server's message. A late answer is ignored. In: res, the answer (0
   found).
   Runs when the server answers.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MemberSearch_TakeAnswer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && (u8)gNetFrontAwaitedRequest[0] == 0x1D) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep[0] = 1;
        gNetFrontStep2[0] = 0;
        if (res.val == 0) {
            gMemberRequestResult[0] = 2;
            /* The member's place goes to gNetFront.foundLevel, foundArea, foundFloor and foundPlaceKind. */
            cnLBS_Get_SerchUserPlace(gMemberFoundLevel, gMemberFoundArea, gMemberFoundFloor, gMemberFoundPlaceKind);
            cnLBS_Get_SerchUserPlaceMessage(gMemberFoundMessage);
        } else {
            gMemberRequestResult[0] = 1;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

void MemberEnter_TakeAnswer(NET_RES_T);

/* Asks the server to take us to the member's level, area and floor (request 0x1E). The answer comes to
   MemberEnter_TakeAnswer. In: obj, the front end's work; o, not read.
   Runs once the "Entering" wait ends.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void UserSearch_RequestEnter(s32 obj, u8 *o) {
    NetFrontWork *w = (NetFrontWork *)obj;

    w->step = 2;
    w->step2 = 0;
    w->requestResult = 0;
    /* The room entry's answer: -1 not yet (validate_found_member_room waits on it). */
    w->unk979 = -1;
    start_request_timeout();
    w->awaitedRequest = 0x1E;
    LobbyReq_EnterLevels(w->foundLevel, w->foundArea, w->foundFloor, MemberEnter_TakeAnswer);
}

/* The server's answer to the enter request (0x1E). Done: notes 2 and makes the member's level, area and floor ours.
   Failed: notes 1 and keeps the server's message. A late answer is ignored. In: res, the answer (0 done).
   Runs when the server answers.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MemberEnter_TakeAnswer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && (u8)gNetFrontAwaitedRequest[0] == 0x1E) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep[0] = 1;
        gNetFrontStep2[0] = 0;
        if (res.val == 0) {
            gMemberRequestResult[0] = 2;
            ClassInfo_by39[0] = gMemberFoundLevel[0];
            gLobbyArea[0] = gMemberFoundArea[0];
            gLobbyFloor[0] = gMemberFoundFloor[0];
        } else {
            gMemberRequestResult[0] = 1;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* We are in: makes the member's level, area and floor ours, then opens the floor list (when the member is on no floor)
   or the room screen. In: w, the front end's work.
   Runs once the room check has passed; the player sees the member's floor or room.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void UserSearch_OpenMemberFloor(NetFrontWork *w) {
    ClassInfo_by39[0] = w->foundLevel;
    gLobbyArea[0] = w->foundArea;
    gLobbyFloor[0] = w->foundFloor;
    if (w->foundFloor == 0) {
        init_dir3_room_frontend();
    } else {
        init_joined_room_frontend_plain();
    }
}

/* Clears the match entry request's step and answer, ready for the next one.
   Called before each match entry request, and when a saved member is deleted.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MatchEntry_Reset(void) {
    gMatchEntryStep = 0;
    gMatchEntryResult = 0;
}

void MatchEntry_TakeCancelAnswer();

/* Takes the player out of the match they had entered (request 0x17). When the game runs it: every frame until it
   answers. In: w, the front end's work. Out: 0 while waiting, 1 done, -1 failed, 2 not on the room screen (screen 4).
   It clears the lobby work's byte 0x456 while the request runs and sets it to 1 when it ends (what reads it is not
   yet worked out).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 MatchEntry_Cancel(s8 *w) {
    switch (gMatchEntryStep) {
    case 0:
        /* Step 0: on the room screen, send the request; elsewhere answer 2 at once. */
        w[0x456] = 0;
        if (w[0] == 4) {
            start_request_timeout();
            w[0x42B] = 0x17;
            Lobby_AskMatchEntry(0, MatchEntry_TakeCancelAnswer);
            gMatchEntryStep++;
        } else {
            w[0x456] = 1;
            return 2;
        }
        break;
    case 1:
        /* Step 1: wait (MatchEntry_TakeCancelAnswer moves the step on). */
        wait_request_or_leave((NetFrontWork *)w);
        break;
    case 2:
        /* Step 2: give the answer. */
        return gMatchEntryResult;
    }
    return 0;
}

void MatchEntry_TakeEnterAnswer();

/* Puts the player into the room's match (request 0x16). When the game runs it: every frame until it answers. In: w, the
   front end's work. Out: 0 while waiting, 1 done, -1 failed, 2 not on the room screen (screen 4). It sets the lobby
   work's byte 0x456 to 1 when it ends (what reads it is not yet worked out).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 MatchEntry_Enter(s8 *w) {
    switch (gMatchEntryStep) {
    case 0:
        /* Step 0: on the room screen, send the request; elsewhere answer 2 at once. */
        if (w[0] == 4) {
            start_request_timeout();
            w[0x42B] = 0x16;
            Lobby_AskMatchEntry(1, MatchEntry_TakeEnterAnswer);
            gMatchEntryStep++;
        } else {
            w[0x456] = 1;
            return 2;
        }
        break;
    case 1:
        /* Step 1: wait (MatchEntry_TakeEnterAnswer moves the step on). */
        wait_request_or_leave((NetFrontWork *)w);
        break;
    case 2:
        /* Step 2: give the answer. */
        w[0x456] = 1;
        return gMatchEntryResult;
    }
    return 0;
}

/* The server's answer to the match entry request (0x16): moves MatchEntry_Enter on with 1 (done) or -1 (failed). A late
   answer is ignored. In: res, the answer (0 done).
   Runs when the server answers.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MatchEntry_TakeEnterAnswer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && (u8)gNetFrontAwaitedRequest[0] == 0x16) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gMatchEntryStep++;
            gMatchEntryResult = 1;
        } else {
            gMatchEntryStep++;
            gMatchEntryResult = -1;
        }
    }
}

/* The server's answer to the match cancel request (0x17): moves MatchEntry_Cancel on with 1 (done) or -1 (failed). A
   late answer is ignored. In: res, the answer (0 done).
   Runs when the server answers.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MatchEntry_TakeCancelAnswer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && (u8)gNetFrontAwaitedRequest[0] == 0x17) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gMatchEntryStep++;
            gMatchEntryResult = 1;
        } else {
            gMatchEntryStep++;
            gMatchEntryResult = -1;
        }
    }
}

/* The member page: adds players from the chat to the friend list. When the game runs it: every frame while the page is
   open. When the page ends it goes back to the screen it came from: the room list (screen 14), the room (screen 4), or
   else the lobby list (step 4) when it was open, otherwise that screen's first step. In: w, the front end's work
   (w[0xE] the step).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void run_member_page(u8 *w) {
    switch (*(s8 *)(w + 0xE)) {
    case 0:
        /* Step 0: fill the list from the chat's players. */
        w[0xE] = 1;
        MemberList_FillFromChat(w);
        break;
    case 1:
        /* Step 1: run the page until it ends (MemberPage_AddFriends gives 0). */
        if (MemberPage_AddFriends(w) == 0) {
            w[1] = 0;
            /* Back to the room list (screen 14) at the room picked: its cursor (byte 0x8D6) and choice (0x8D8) at 0,
               its first row shown (0x8D7) at the room picked (byte 0x448). */
            if (*(s8 *)w == 0xE) {
                w[0xE] = 3;
                w[0xF] = 0;
                w[0x10] = 0;
                w[0x11] = 0;
                w[NFU(0x8D6)] = 0;
                w[NFU(0x8D7)] = *(s8 *)(w + 0x448);
                w[NFU(0x8D8)] = 0;
            } else if (*(s8 *)w == 4) {
                /* Back to the room (screen 4), at its step 6. */
                w[0xE] = 0;
                w[0xF] = 6;
                w[0x10] = 0;
                w[0x11] = 0;
            } else {
                /* Back to the lobby list (step 4) when it was open, else to step 0. */
                if (((NetFrontWork *)w)->lobbyListOpen != 0) {
                    w[0xE] = 4;
                } else {
                    w[0xE] = 0;
                }
                w[0xF] = 0;
                w[0x10] = 0;
                w[0x11] = 0;
            }
        }
        break;
    }
}

/* Shows why the join failed: after the wait, the server's message for 136 frames (about 4.5 seconds), then back to the
   search menu with the cursor on its fourth entry, "find" (entry 3, counting from 0). In: screen, the front end's
   work; m, the search's state.
   Runs every frame while the reason shows.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void show_join_failure(NetFrontWork *screen, NetFriendMenu *m) {
    switch (m->sub) {
    case 0:
        /* Step 0: after the wait, show the server's message. */
        m->wait--;
        if (m->wait <= 0) {
            m->sub++;
            m->wait = 0x88;
            create_modal_for_tagged_text(0x14, screen->serverMessage);
        }
        break;
    case 1:
        /* Step 1: after 136 frames, close the box. */
        m->wait--;
        if (m->wait <= 0) {
            m->sub = 2;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 2:
        /* Step 2: after a wait, close the join question's parts. */
        m->wait--;
        if (m->wait <= 0) {
            m->sub++;
            gNetMenuPartsClose[0] = 1;
        }
        break;
    case 3:
        /* Step 3: back to the menu (phase 1) on entry 3, "find". */
        m->screen = 1;
        m->step = 0;
        m->sub = 0;
        m->cursor = 3;
        spawn_menu_widgets_from_table(0x10, 0, &m->cursor, 4);
        break;
    }
}

/* The message screen's typing step: the on-screen keyboard for the message (up to 96 characters). Confirm or cancel
   closes it and goes back to the three-way choice. In: screen, the front end's work; m, the search's state.
   Runs every frame while the keyboard is up.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MessageEntry_TypeText(NetFrontWork *screen, NetFriendMenu *m) {
    switch (m->sub) {
    case 0:
        /* Step 0: open the keyboard on the message. */
        m->sub++;
        SoftKeyboard_pos_set(76.0f, 0x118);
        SoftKeyboard_set(0, 0, 0x60, screen->messageText);
        break;
    case 1:
        /* Step 1: read the keyboard (0 typing, 1 confirmed, -1 cancelled). */
        switch ((s8)SoftKeyboard_move(screen->messageText, gNetPad.unk0, gNetPad.unk8 | gNetPad.unk10)) {
        case 0:
            break;
        case 1:
        case -1:
            m->step = 0;
            m->sub = 0;
            gNetMenuPartsClose[0] = 1;
            SoftKeyboard_exit();
            request_bank12_sound_by_event(1);
            break;
        }
        break;
    }
}

/* Puts up the user search's header: the parts in list kind (0 the menu, 1 the saved member list), each at its
   place on screen; the list ends with a negative entry. Then the header's title part and the dark backdrop. (Our
   name says "room header"; it builds this screen's header the way the room screens build theirs.)
   In: the first value is not used; kind, which list.
   Runs when the user search's menu or saved member list opens.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void RoomHeader_MakeWidgets(u8 *unused, int kind) {
    u8 *entry = kUserSearchHeaderParts[kind];
    u8 *w;

    /* One part per 12-byte entry: its picture's number (bytes 0-1), its place (bytes 2-3: a row of the x and y list
       D_005E9BE0), its number among the parts (byte 5) and its task, the code it runs every frame (bytes 8-11). */
    while (*(s16 *)entry >= 0) {
        w = allocate_first_free_overlay_callback();
        if (w == 0) {
            return;
        }
        w[0] = 1;
        w[1] = 1;
        *(s16 *)(w + 0x22) = *(s16 *)entry;
        *(s32 *)(w + 0xC) = *(s32 *)(entry + 8);
        w[3] = *(s8 *)(entry + 5);
        *(s16 *)(w + 0x26) = D_005E9BE0[*(s16 *)(entry + 2)][0];
        *(s16 *)(w + 0x28) = D_005E9BE0[*(s16 *)(entry + 2)][1];
        entry += 0xC;
    }
    /* The title part: 0x12 for the menu, 9 for the saved list. */
    switch (kind) {
    case 0:
        spawn_room_header_widget(0x12);
        break;
    case 1:
        spawn_room_header_widget(9);
        break;
    }
    enable_special_black_overlay_pass();
}

/* The saved member list's step 1: the cursor moves through the rows (7 on screen) and through the row's two-entry
   menu (choice 0 or 1). Confirm takes the row after 8 frames (about a quarter of a second); cancel goes back to the
   search menu. In:
   screen, the front end's work; m, the search's state.
   Runs every frame while the list is up.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void navigate_saved_members(u8 *screen, NetFriendMenu *m) {
    /* With names saved: move the row cursor, and the choice in the row's menu. */
    if (m->rowCount != 0) {
        Menu_MoveListCursor((s8 *)&m->row, &m->cursor, (u8)m->rowCount, 7, 0);
        cursor_nav_byte(&m->choice, 1, 3);
    }
    /* Confirm: flash, wait 8 frames. */
    if (m->rowCount != 0 && input_pressed(PAD_OK) != 0) {
        m->step++;
        m->sub = 0;
        m->unkB = 1;
        m->wait = 8;
        request_bank12_sound_by_event(1);
    } else if (input_pressed(PAD_BACK) != 0) {
        /* Cancel: back to the search menu (phase 1, cursor on entry 0). */
        request_bank12_sound_by_event(2);
        m->screen = 1;
        m->step = 0;
        m->sub = 0;
        m->cursor = 0;
        clear_overlay_callback_pool();
        RoomHeader_MakeWidgets(screen, 0);
        spawn_menu_widgets_from_table(0x10, 0, &m->cursor, 4);
    }
}

/* The message screen's three-way choice: send (entry 0), type the text (entry 1), or go back (entry 2). Confirm opens
   the entry after a wait; cancel moves the cursor to "back". In: screen, the front end's work; m, the search's
   state.
   Runs every frame while the choice is up.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MessageEntry_Choose(u8 *screen, NetFriendMenu *m) {
    switch (m->sub) {
    case 0:
        /* Sub-step 0: move the cursor; confirm flashes and waits 8 frames. */
        cursor_nav_byte(&m->cursor, 2, 3);
        if (input_pressed(PAD_OK) != 0) {
            m->sub++;
            m->unkB = 1;
            m->wait = 8;
            request_bank12_sound_by_event(1);
        } else if (input_pressed(PAD_BACK) != 0) {
            /* Cancel: the cursor to "back". */
            if (m->cursor != 2) {
                request_bank12_sound_by_event(2);
                m->cursor = 2;
            }
        }
        break;
    case 1:
        /* Sub-step 1: after the wait, open the entry: type (step 2), send (step 3), back (step 4). */
        m->wait--;
        if (m->wait < 0) {
            switch (m->cursor) {
            case 1:
                m->step = 2;
                m->sub = 0;
                m->unk3 = 0;
                break;
            case 0:
                m->step = 3;
                m->sub = 0;
                m->unk3 = 0;
                break;
            case 2:
                m->step = 4;
                m->sub = 0;
                m->unk3 = 0;
                break;
            }
        }
        break;
    }
}

/* The saved member list's step 2: after the wait, does what the row's menu chose. Choice 0 takes that friend's ID and
   comment as the member to look up and goes back to the search menu. Choice 1 goes on to step 3 (delete the friend).
   In: screen, the front end's work; m, the search's state.
   Runs every frame of the wait after a pick.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void apply_saved_member_selection(u8 *screen, NetFriendMenu *m) {
    m->wait--;
    if (m->wait < 0) {
        switch (m->choice) {
        case 0:
            /* Choice 0: clear the ID, comment and message (0x9D bytes from 0xF09). */
            memset(screen + NFU(0xF09), 0, US_F1(0xA5, 0x9D));
            /* Copy the friend's ID (8 bytes), then their comment (16 bytes); a friend's entry is 48 bytes. */
            strncpy((char *)screen + NFU(0xF0A), (char *)tmp_friend_data + (m->row + m->cursor) * NET_FRIEND_SIZE,
                    NET_ID_LEN);
            strncpy((char *)screen + NFU(0xF12), (char *)tmp_friend_data + (m->row + m->cursor) * NET_FRIEND_SIZE
                    + NET_ID_LEN, 0x10);
            m->screen = 1;
            m->step = 0;
            m->sub = 0;
            m->cursor = 0;
            clear_overlay_callback_pool();
            RoomHeader_MakeWidgets(screen, 0);
            spawn_menu_widgets_from_table(0x10, 0, &m->cursor, 4);
            break;
        case 1:
            /* Choice 1: delete the friend. */
            m->step = 3;
            m->sub = 0;
            m->unk3 = 0;
            break;
        }
    }
}

s32 dispatch_member_lookup_phases(s8 *, NetFriendMenu *);

/* Runs the user search each frame while it is open. The first frame clears its state; then its phases run until one
   answers -2 (the player backed out). It then goes back to the screen it was opened from: the room (screen 4), the room
   list (screen 14), or else the lobby list (step 4) when it was open, otherwise that screen's first step. In: o, the
   front end's work (o[0xE] the step; the search's state at 0x8D0).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void service_member_lookup_modal(u8 *o) {
    s8 *w = (s8 *)o;

    switch (w[0xE]) {
    case 0:
        /* First frame: clear the search's 32-byte state and run phase 0. */
        w[0xE] = 1;
        memset(w + NFU(0x8D0), 0, 0x20);
        dispatch_member_lookup_phases(w, (NetFriendMenu *)(w + NFU(0x8D0)));
        break;
    case 1:
        /* Later frames: run the current phase. */
    case 2:
        switch (dispatch_member_lookup_phases(w, (NetFriendMenu *)(w + NFU(0x8D0)))) {
        case -2:
            w[1] = 0;
            /* Back to the room (screen 4), at its step 6. */
            if (w[0] == 4) {
                w[0xE] = 0;
                w[0xF] = 6;
                w[0x10] = 0;
                w[0x11] = 0;
            } else if (w[0] == 0xE) {
                /* Back to the room list (screen 14) at the room picked: its cursor (byte 0x8D6) and choice (0x8D8)
                   at 0, its first row shown (0x8D7) at the room picked (byte 0x448). */
                w[0xE] = 3;
                w[0xF] = 0;
                w[0x10] = 0;
                w[0x11] = 0;
                w[NFU(0x8D6)] = 0;
                w[NFU(0x8D7)] = w[0x448];
                w[NFU(0x8D8)] = 0;
            } else {
                /* Back to the lobby list (step 4) when it was open, else to step 0. */
                if (((NetFrontWork *)w)->lobbyListOpen != 0) {
                    w[0xE] = 4;
                } else {
                    w[0xE] = 0;
                }
                w[0xF] = 0;
                w[0x10] = 0;
                w[0x11] = 0;
            }
            break;
        case -1:
            break;
        }
        break;
    }
}

s32 init_member_lookup_modal(u8 *w, NetFriendMenu *m);
s32 dispatch_saved_member_list(u8 *w, NetFriendMenu *m);
s32 dispatch_member_id_keyboard(void *w, NetFriendMenu *m);
s32 MessageEntry_Run(void *w, NetFriendMenu *m);
s32 MemberSearch_Run(u8 *w, NetFriendMenu *m);
s32 MemberJoin_Run(void *w, NetFriendMenu *m);
s32 UserSearch_RunMenu();

/* Runs the user search's current phase (m->screen): 0 set up, 1 the menu, 2 the saved member list, 3 the ID keyboard, 4
   the message, 5 the search, 6 the join. In: screen, the front end's work; m, the search's state. Out: the phase's
   answer: -2 when the player backed out, else -1.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 dispatch_member_lookup_phases(s8 *screen, NetFriendMenu *m) {
    switch (m->screen) {
    case 0:
        return init_member_lookup_modal((u8 *)screen, m);
    case 1:
        return UserSearch_RunMenu(screen, m);
    case 2:
        return dispatch_saved_member_list((u8 *)screen, m);
    case 3:
        return dispatch_member_id_keyboard(screen, m);
    case 4:
        return MessageEntry_Run(screen, m);
    case 5:
        return MemberSearch_Run((u8 *)screen, m);
    case 6:
        return MemberJoin_Run(screen, m);
    }
    return -1;
}

/* The parts of the user search's header (RoomHeader_MakeWidgets): for its menu, then for the saved member list. Each
   has its picture, place, a byte not known yet, its own number, and its task. Picture -1 ends a list. */
NetRowDef D_005E9B10[5] = {
    { 0x71, 0, 0, 0, { 0, 0 }, (s32)MailView_Draw },
    { 0x7E, 0, 0, 0, { 0, 0 }, (s32)FriendWidget_Light },
    { 0x7F, 0, 0, 1, { 0, 0 }, (s32)FriendWidget_Light },
    { 0x80, 0, 0, 2, { 0, 0 }, (s32)FriendWidget_Light },
    { -1, 0, 0, 0, { 0, 0 }, 0 },
};

NetRowDef D_005E9B50[11] = {
    { 0x76, 0, 0, 0, { 0, 0 }, (s32)FriendList_DrawSaved },
    { 0x69, 0, 0, 0, { 0, 0 }, (s32)func_005B9290 },
    { 0x6A, 0, 0, 1, { 0, 0 }, (s32)func_005B9290 },
    { 0x68, 1, 0, 2, { 0, 0 }, (s32)func_005B9290 },
    { 0x68, 2, 0, 3, { 0, 0 }, (s32)func_005B9290 },
    { 0x68, 3, 0, 4, { 0, 0 }, (s32)func_005B9290 },
    { 0x68, 4, 0, 5, { 0, 0 }, (s32)func_005B9290 },
    { 0x68, 5, 0, 6, { 0, 0 }, (s32)func_005B9290 },
    { 0x68, 6, 0, 7, { 0, 0 }, (s32)func_005B9290 },
    { 0x68, 7, 0, 8, { 0, 0 }, (s32)func_005B9290 },
    { -1, 0, 0, 0, { 0, 0 }, 0 },
};
