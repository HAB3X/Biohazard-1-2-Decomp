// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 1 JP/US ONLY | online > lobby > menus > front_subscreen_f1.c */
/* NETWK.BIN, File 1: the lobby's mailbox, the list of messages other players sent you. Open one to reply to it, block
   its sender or add the sender to your friends. func_005A9930 runs it as one of the front end's screens;
   func_005A9A20 holds its steps. Waits are counted in frames.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release (it has no online play). */
#include "common.h"
#include "netwk_front.h"
#include "collection_f2.h"
#include "member_list_decls.h"
#include "online_lobby_menus_f1_decls.h"

/* The mailbox, as one screen of the File 1 lobby: the list of messages other players sent you, and what you can do with
   one. Runs every frame while the front end's second screen is 3 (FrontEnd_RunSecondScreen and the room screens call
   it). Step 0 clears the mailbox's own 0x20-byte block of the front end's work and starts it; step 1 runs it each
   frame until it answers -2 (the player left). The front end then goes back to its first screen; from screen 4 (the
   room's screen) it goes on at the room's sub-step 6.

   Code note: this file is built with a later version of the compiler (named on the file's first line), as the
   original was.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void func_005A9930(NetFrontWork *w) {
    switch (w->step) {
    case 0:
        /* Step 0: clear the mailbox's work and start it. */
        w->step = 1;
        memset(w->unk8D0, 0, 0x20);
        func_005A9A20(w, w->unk8D0);
        break;
    case 1:
        /* Step 1: run the mailbox; on -2 leave it. */
        switch (func_005A9A20(w, w->unk8D0)) {
        case -2:
            w->unk456 = 1;
            w->unk1 = 0;
            /* In a room (screen 4) go back to the room's sub-step 6; elsewhere back to the first step. */
            if (w->unk0 == 4) {
                w->step = 0;
                w->step2 = 6;
                w->step3 = 0;
                w->step4 = 0;
            } else {
                w->step = 0;
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
            }
            break;
        case -1:
        case 0:
        case 1:
        case 2:
        case 3:
            break;
        }
        break;
    case 2:
        break;
    }
}

/* The mailbox's steps, one each frame. You see the list of messages; pick one to open it, then reply, block its sender
   or add the sender to your friends. In: w, the front end's work; sub, the mailbox's own 0x20 bytes of notes (its
   step, its two levels of sub-steps, cursors and a timer). Out: -2 when the player leaves the mailbox, else -1 (still
   open). Runs every frame while the mailbox is open (func_005A9930).
     Step map (m->step):
     0  start: build the list screen
     1  the message list: pick one or leave
     2  wait 8 frames, then open the picked message's menu
     3  the opened message's menu (add the sender to the friends, reply, block the sender)
     4  wait 8 frames, then go to the chosen entry (5, 6 or 7)
     5  reply: type a message on the soft keyboard (an on-screen keyboard) and send it
     6  block: add the sender to the block list (messages from them are no longer kept)
     7  add the sender to the friend list and save it to the memory card
   Waits are counted in frames (30 a second). Buttons: 0x20 is the confirm button, 0x10 the cancel button
   (ctrl_bits.h). Sounds, from the lobby's menu sounds: 0 the cursor moved, 1 confirm, 2 cancel. Message numbers are
   the lobby's ready-made message boxes (create_predefined_modal_text_callback): 0x5C shows while a reply is sent,
   0x73 once it is sent, 0x5E "added" and 0x63 "the list is full"; 0x4C is the number every such box closes by.

   Code note: MatchEntry_Cancel and MatchEntry_Enter are given the front end's work and this screen's notes, as
   member_list.c gives them.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 func_005A9A20(NetFrontWork *w, u8 *sub) {
    MailSubStep *m = (MailSubStep *)sub;
    NetMailView *v = (NetMailView *)w;
    u8 n;
    s32 row;
    s32 res;
    s32 saved;

    switch (m->step) {
    case 0:
        /* Step 0: clear the cursors, keep a spare copy of the friend list (it is changed on the copy and saved later),
           and build the list screen. */
        m->step++;
        m->cur7 = 0;
        m->cur8 = 0;
        m->unkB = 0;
        m->unkC = 0;
        m->unkD = 0;
        FriendData_CopyToTemp();
        Screen_BuildKindWidgets(0);
        alloc_message_browser_text_cb(0);
        break;
    case 1:
        /* Step 1: the message list. With messages, the cursor moves over them; confirm opens the one picked. Picking
           the place after the last message leaves the mailbox. With no messages, confirm leaves. */
        n = v->count;
        if (n) {
            cursor_nav_byte(&m->pick, (u8)(n - 1), 2);
            if (input_pressed(NET_PAD_OK) != 0) {
                if (v->count == m->pick) {
                    request_bank12_sound_by_event(1);
                    return -2;
                }
                m->step++;
                m->unkB = 1;
                m->timer = 8;
                request_bank12_sound_by_event(1);
                /* Open the message: copy it out and mark it read. */
                v->open = v->line[m->pick];
                v->line[m->pick].unread = 0;
                break;
            }
        } else if (input_pressed(NET_PAD_OK) != 0) {
            request_bank12_sound_by_event(2);
            return -2;
        }
        /* Cancel leaves the mailbox. */
        if (input_pressed(NET_PAD_BACK) != 0) {
            request_bank12_sound_by_event(2);
            return -2;
        }
        break;
    case 2:
        /* Step 2: after 8 frames, put up the opened message and its three-entry menu (cursor on the second entry,
           reply). */
        m->timer--;
        if (m->timer < 0) {
            m->step++;
            m->unkB = 0;
            Screen_BuildKindWidgets(1);
            alloc_message_browser_text_cb(1);
            m->cur7 = 1;
            spawn_menu_widgets_from_table(9, 1, &m->cur7, 3);
        }
        break;
    case 3:
        /* Step 3: the opened message's menu. Confirm picks the entry after 8 frames; cancel goes back to the list. */
        Cursor_NavRepeatKeyboard(&m->cur7, 2, 3);
        if (input_confirm_pressed() != 0) {
            m->step++;
            m->unkB = 1;
            m->timer = 8;
            request_bank12_sound_by_event(1);
        } else if (input_cancel_pressed() != 0) {
            request_bank12_sound_by_event(2);
            m->step = 0;
            m->sub1 = 0;
        }
        break;
    case 4:
        /* Step 4: after 8 frames go where the entry leads. */
        m->timer--;
        if (m->timer < 0) {
            m->unkB = 0;
            switch (m->cur7) {
            case 1:
                /* Entry 1: reply. Clear the reply and address it to the sender (their ID and name). */
                memset(&v->sent, 0, 0x9D);
                strcpy(v->sent.id, v->open.id);
                strcpy(v->sent.name, v->open.name);
                m->step = 5;
                m->sub1 = 0;
                break;
            case 2:
                /* Entry 2: block the sender. */
                m->step = 6;
                m->sub1 = 0;
                break;
            case 0:
                /* Entry 0: add the sender to the friends. */
                m->step = 7;
                m->sub1 = 0;
                break;
            }
        }
        break;
    case 5:
        /* Step 5: the reply. Its sub-steps (sub1): 0 build the reply menu (send, write, back); 1 the menu; 2 the soft
           keyboard is open; 3 act on the entry after 8 frames; 9 the question before sending, the sending and its
           answer. Nothing sets sub-steps 4 to 8, so they do not run from here. */
        switch (m->sub1) {
        case 0:
            /* Sub-step 0: put up the reply menu with the cursor on its second entry (write). */
            m->sub1++;
            m->cur8 = 1;
            Screen_BuildKindWidgets(1);
            alloc_message_browser_text_cb(2);
            spawn_menu_widgets_from_table(0xF, 1, &m->cur8, 3);
            break;
        case 1:
            /* Sub-step 1: the reply menu. Confirm picks the entry; cancel moves the cursor to "back" first. */
            Cursor_NavRepeatKeyboard(&m->cur8, 2, 3);
            if (input_pressed(NET_PAD_OK) != 0) {
                m->sub1 = 3;
                m->unkB = 1;
                m->timer = 8;
                request_bank12_sound_by_event(1);
            } else if ((input_cancel_pressed() != 0) && (m->cur8 != 2)) {
                request_bank12_sound_by_event(2);
                m->cur8 = 2;
            }
            break;
        case 2:
            /* Sub-step 2: the soft keyboard is open; when the player finishes or closes it, back to the menu. */
            switch ((s8)SoftKeyboard_move(v->sent.text, D_0062DCD0[0], gNetPadPressed[0] | gNetPadRepeat[0])) {
            case 0:
                break;
            case 1:
            case -1:
                m->sub1 = 1;
                SoftKeyboard_exit();
                request_bank12_sound_by_event(1);
                break;
            }
            break;
        case 3:
            /* Sub-step 3: after 8 frames act on the entry: 0 send (sub-step 9), 1 write (open the soft keyboard for up
               to 0x60 letters), 2 back to the list. */
            m->timer--;
            if (m->timer < 0) {
                m->unkB = 0;
                switch (m->cur8) {
                case 0:
                    m->sub1 = 9;
                    m->sub2 = 0;
                    break;
                case 1:
                    m->sub1 = 2;
                    SoftKeyboard_pos_set(76.0f, 0x118);
                    SoftKeyboard_set(0, 0, 0x60, v->sent.text);
                    break;
                case 2:
                    m->step = 0;
                    m->sub1 = 0;
                    break;
                }
            }
            break;
        case 4:
            /* Sub-steps 4 to 8: wait, then show the server's answer to a send (w->requestResult: 1 failed, the server's
               own message; 2 sent, message 0x73), then go back to the list. No step here leads to them. */
            m->timer--;
            if (m->timer < 0) {
                m->sub1++;
            }
            break;
        case 5:
            switch (w->requestResult) {
            case 0:
                break;
            case 1:
                m->sub1 = 6;
                m->timer = 6;
                request_modal_close_by_id_or_all_marker(0x5C);
                break;
            case 2:
                m->sub1 = 7;
                m->timer = 6;
                request_modal_close_by_id_or_all_marker(0x5C);
                break;
            }
            break;
        case 6:
            m->timer--;
            if (m->timer < 0) {
                m->sub1 = 8;
                m->timer = 0x88;
                create_modal_for_tagged_text(0x14, w->serverMessage);
            }
            break;
        case 7:
            m->timer--;
            if (m->timer < 0) {
                m->sub1++;
                m->timer = 0x88;
                create_predefined_modal_text_callback(0x73);
            }
            break;
        case 8:
            m->timer--;
            if (m->timer < 0) {
                m->step = 0;
                m->sub1 = 0;
                request_modal_close_by_id_or_all_marker(0x4C);
            }
            break;
        case 9:
            /* Sub-step 9: send the reply, in its own steps (sub2): 0 ask "send it?" (yes/no); 1 wait 16 frames; 2 the
               answer; 3 and 4 close the question (8 and 6 frames), then "no" goes back to the reply menu and "yes"
               shows message 0x5C for 76 frames; 5 send; 6 wait for the answer; 7 or 8 show the answer for 76 frames; 9
               and 10 close it and go back to the reply menu. */
            switch (m->sub2) {
            case 0:
                m->sub2++;
                w->unk43C = 1;
                w->unk43F = 0;
                m->timer = 0x10;
                create_modal_with_choice_cursor(-0x7A, &w->unk43C);
                break;
            case 1:
                m->timer--;
                if (m->timer < 0) {
                    m->sub2++;
                }
                break;
            case 2:
                /* Answer: left (the pad's left bits 0x40004, the left arrow key 0x50, or Shift+Tab) picks yes; right
                   (0x80008, the right arrow key 0x4F, or Tab) picks no; confirm takes it; cancel goes back to the reply
                   menu. The key numbers are USB keyboard codes. */
                if (input_pressed(0x40004) != 0 || gNetUsbKey[0] == 0x50 ||
                    (gNetUsbKey[0] == 0x2B && (gNetUsbMods[0] & 0x22))) {
                    if (w->unk43C != 0) {
                        request_bank12_sound_by_event(0);
                    }
                    w->unk43C = 0;
                } else if (input_pressed(0x80008) != 0 || gNetUsbKey[0] == 0x4F || gNetUsbKey[0] == 0x2B) {
                    if (w->unk43C == 0) {
                        request_bank12_sound_by_event(0);
                    }
                    w->unk43C = 1;
                } else if (input_confirm_pressed() != 0) {
                    m->sub2++;
                    w->unk43F = 1;
                    m->timer = 8;
                    request_bank12_sound_by_event(1);
                } else if (input_cancel_pressed() != 0) {
                    m->sub1 = 1;
                    m->sub2 = 0;
                    request_bank12_sound_by_event(2);
                    request_modal_close_by_id_or_all_marker(0x4C);
                }
                break;
            case 3:
                m->timer--;
                if (m->timer < 0) {
                    m->sub2++;
                    w->unk43F = 0;
                    m->timer = 6;
                    request_modal_close_by_id_or_all_marker(0x4C);
                }
                break;
            case 4:
                m->timer--;
                if (m->timer < 0) {
                    if (w->unk43C != 0) {
                        m->sub1 = 1;
                        m->sub2 = 0;
                    } else {
                        m->sub2++;
                        m->timer = 0x4C;
                        create_predefined_modal_text_callback(0x5C);
                    }
                }
                break;
            case 5:
                /* Send the reply to the sender (request 0x1C). */
                m->timer--;
                if (m->timer <= 0) {
                    m->sub2++;
                    UserSearch_SendMessage(w);
                }
                break;
            case 6:
                /* Wait for the answer: 1 failed (show the server's own message), 2 sent (message 0x73). */
                switch ((s8)MemberRequest_GetResult(0)) {
                case 0:
                    break;
                case 1:
                    m->sub2 = 7;
                    m->timer = 6;
                    request_modal_close_by_id_or_all_marker(0x4C);
                    break;
                case 2:
                    m->sub2 = 8;
                    m->timer = 6;
                    request_modal_close_by_id_or_all_marker(0x4C);
                    break;
                }
                break;
            case 7:
                m->timer--;
                if (m->timer <= 0) {
                    m->sub2 = 9;
                    m->timer = 0x4C;
                    create_modal_for_tagged_text(0x14, w->serverMessage);
                }
                break;
            case 8:
                m->timer--;
                if (m->timer <= 0) {
                    m->sub2++;
                    m->timer = 0x4C;
                    create_predefined_modal_text_callback(0x73);
                }
                break;
            case 9:
                m->timer--;
                if (m->timer <= 0) {
                    m->sub2++;
                    m->timer = 6;
                    request_modal_close_by_id_or_all_marker(0x4C);
                }
                break;
            case 10:
                m->timer--;
                if (m->timer <= 0) {
                    m->sub1 = 1;
                    m->sub2 = 0;
                }
                break;
            }
            break;
        }
        break;
    case 6:
        /* Step 6: block the sender. Its sub-steps: 0 check the block list (30 names); a sender already on it gets
           message 5 for 316 frames; 1 ask "block them?"; 2 wait 16 frames; 3 the answer; 4 add them (or go back on
           "no"); 5 and 6 show "added" (0x5E) or "the list is full" (0x63); 7 show the message, then back to the opened
           message's menu. */
        switch (m->sub1) {
        case 0:
            m->sub1++;
            if (find_first_name_row((NetListName *)D_8B5440, 0x1E, v->open.id) != -1) {
                m->sub1 = 7;
                m->timer = 0x13C;
                create_predefined_modal_text_callback(5);
            }
            break;
        case 1:
            m->sub1++;
            m->curA = 1;
            m->timer = 0x10;
            create_modal_with_choice_cursor(0x5D, &m->curA);
            break;
        case 2:
            m->timer--;
            if (m->timer < 0) {
                m->sub1++;
            }
            break;
        case 3:
            Cursor_NavRepeat(&m->curA, 1, 3);
            if (input_confirm_pressed() != 0) {
                w->unk43F = 1;
                m->sub1++;
                m->timer = 8;
                request_bank12_sound_by_event(1);
            } else if (input_cancel_pressed() != 0) {
                request_bank12_sound_by_event(2);
                m->step = 3;
                m->sub1 = 0;
                request_modal_close_by_id_or_all_marker(0x5D);
            }
            break;
        case 4:
            m->timer--;
            if (m->timer < 0) {
                if (m->curA == 0) {
                    m->sub1 = 5;
                    m->timer = 6;
                    request_modal_close_by_id_or_all_marker(0x5D);
                    if (add_name_to_first_free_slot((char (*)[NET_FRIEND_SIZE])D_8B5440, v->open.id) != 0) {
                        m->sub1 = 6;
                    }
                } else {
                    m->step = 3;
                    m->sub1 = 0;
                    request_modal_close_by_id_or_all_marker(0x5D);
                }
            }
            break;
        case 5:
            m->timer--;
            if (m->timer == 0) {
                m->sub1 = 7;
                m->timer = 0x13C;
                create_predefined_modal_text_callback(0x5E);
            }
            break;
        case 6:
            m->timer--;
            if (m->timer == 0) {
                m->sub1++;
                m->timer = 0x13C;
                create_predefined_modal_text_callback(0x63);
            }
            break;
        case 7:
            /* Sub-step 7: the message stays 316 frames; after the first 136 frames confirm or cancel (0x30) closes
               it. */
            m->timer--;
            if ((m->timer < 0) || ((m->timer < 0xB4) && (input_pressed(0x30) != 0))) {
                m->step = 3;
                m->sub1 = 0;
                request_modal_close_by_id_or_all_marker(0x4C);
            }
            break;
        }
        break;
    case 7:
        /* Step 7: add the sender to the friends. Its sub-steps: 0 check the friend list (50 rows); a sender already on
           it with the same name gets message 5; 1 ask "add them?"; 2 wait 16 frames; 3 the answer; 4 close the
           question; 5 write them into the spare copy (a full list gets message 0x16); 6 and 7 save to the memory card;
           8 show message 0x15 (added); 9 and 10 close the message and go back to the opened message's menu. */
        switch (m->sub1) {
        case 0:
            m->sub1++;
            row = find_first_name_row((NetListName *)tmp_friend_data, 0x32, v->open.id);
            if ((row != -1) && (strncmp((char *)tmp_friend_data + row * NET_FRIEND_SIZE + NET_ID_LEN, v->open.name,
                                        0x10) == 0)) {
                m->sub1 = 9;
                m->timer = 0x88;
                create_predefined_modal_text_callback(5);
            }
            break;
        case 1:
            m->sub1++;
            w->unk43C = 1;
            m->timer = 0x10;
            create_modal_with_choice_cursor(0x20, &w->unk43C);
            break;
        case 2:
            m->timer--;
            if (m->timer == 0) {
                m->sub1++;
            }
            break;
        case 3:
            Cursor_NavRepeat(&w->unk43C, 1, 3);
            if (input_confirm_pressed() != 0) {
                m->sub1++;
                w->unk43F = 1;
                m->timer = 8;
                request_bank12_sound_by_event(1);
            } else if (input_cancel_pressed() != 0) {
                m->step = 3;
                m->sub1 = 0;
                request_bank12_sound_by_event(2);
                request_modal_close_by_id_or_all_marker(0x20);
            }
            break;
        case 4:
            m->timer--;
            if (m->timer < 0) {
                request_modal_close_by_id_or_all_marker(0x20);
                if (w->unk43C == 0) {
                    m->sub1++;
                    m->timer = 0x10;
                } else {
                    m->step = 3;
                    m->sub1 = 0;
                }
            }
            break;
        case 5:
                        if (--m->timer <= 0) {
                m->sub1++;
                if (FriendList_PutName(tmp_friend_data, v->open.id, v->open.name) == -1) {
                    m->sub1 = 9;
                    m->timer = 0x88;
                    create_predefined_modal_text_callback(0x16);
                }
            }
            break;
        case 6:
            /* Sub-step 6: put the spare copy into the block saved to the card, then save. */
            m->sub1++;
            m->sub2 = 0;
            copy_temp_friends_to_cnfile();
            MatchEntry_Reset(w, sub);
            break;
        case 7:
            /* Sub-step 7: the save, in its own steps (sub2): 0 leave the match entry first (request 0x17; a failure
               goes back to the menu); 1 save; on success the spare copy becomes the friend list in use, on failure the
               spare copy is thrown away; 2 and 10 enter the match again (request 0x16); 3 done (show "added"); 11
               failed (back to the menu). */
            switch (m->sub2) {
            case 0:
                res = MatchEntry_Cancel(w, sub);
                if (res != 0) {
                    if (res < 0) {
                        FriendData_CopyToTemp();
                        m->step = 3;
                        m->sub1 = 0;
                        m->sub2 = 0;
                        w->unk456 = 1;
                    } else {
                        m->sub2++;
                    }
                }
                break;
            case 1:
                if ((saved = SaveNetFile_ForLobby()) != 0) {
                    MatchEntry_Reset(w, sub);
                    if (saved < 0) {
                        FriendData_CopyToTemp();
                        m->sub2 = 0xA;
                    } else {
                        restore_friends_from_temp();
                        m->sub2 = 2;
                    }
                }
                break;
            case 2:
            case 10:
                if (MatchEntry_Enter(w, sub) != 0) {
                    m->sub2++;
                }
                break;
            case 3:
                m->sub1 = 8;
                m->sub2 = 0;
                w->unk456 = 1;
                break;
            case 11:
                m->step = 3;
                m->sub1 = 0;
                m->sub2 = 0;
                w->unk456 = 1;
                break;
            }
            break;
        case 8:
            /* Sub-step 8: show message 0x15 for 136 frames. */
            m->sub1++;
            m->timer = 0x88;
            create_predefined_modal_text_callback(0x15);
            break;
        case 9:
                        if (--m->timer <= 0) {
                m->sub1++;
                m->sub2 = 0;
                m->timer = 0x10;
                request_modal_close_by_id_or_all_marker(0x4C);
            }
            break;
        case 10:
                        if (--m->timer <= 0) {
                m->step = 3;
                m->sub1 = 0;
                m->sub2 = 0;
                w->unk456 = 1;
                break;
            }
            break;
        }
        break;
    }
    return -1;
}
