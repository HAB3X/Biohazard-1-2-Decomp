/* FILE 2 ONLY | online > lobby > rooms and floors > lobby_dialogs_f2.c */
/* NETWK.BIN, File 2: the steps and drawing of the lobby's message screens: the mailbox list and the menu on a mail, the
   friend list question and picker, the timed result message, the check before entering a lobby, and leaving a room.
   Words: a "widget" is one thing drawn on the screen with its own small task (NetWidget), run every frame; a "dialog"
   (NetF2Dialog) holds one screen's state, step and cursor. Buttons: input_pressed(0x20) is confirm, 0x10 cancel.
   Positions are in screen dots; times in frames (the front end runs 30 frames a second).
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#include "options.h"
#include "collection_f2.h"
#include "keyboard_functions.h"
#include "netwk_f2_screens.h"
#include "netwk_message_boxes.h"
#include "online_lobby_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "lobby_rooms_and_floors_f2_decls.h"
#include "lobby_dialogs_f2_decls.h"

void release_overlay_callback_record(void);
void Room_RequestLeave(void *);
s32 count_nonempty_names(void *, s32);
s32 cursor_nav_byte(s16 *, s32, s32);
void Cursor_NavRepeatKeyboard(s16 *, s32, s32);
void Menu_MoveListCursor(s16 *, s16 *, u8, s32, s32);
char *strcpy(char *, const char *);

/* Widget task: draws the two captions under a list (two fixed texts of the lobby's text table, 18 dots high, at 44
   and 230 across) while the dialog's page is 0 or 1 (the first two pages); else it hides them. A message screen's
   widget table starts it; it runs every frame while the message screen is up. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void MsgDialog_DrawCaptions(NetWidget *w) {
    u8 *kind = w->unk10;

    switch (w->step) {
    case 0:
        /* Step 0: place it (x 206, y 357), then go straight on to step 1. */
        w->x = 0xCE;
        w->y = 0x165;
        w->drawn = 1;
    case 1:
        /* Step 1, every frame: the captions, or none. */
        if (*kind < 2) {
            ui_draw_set_size(0x12);
            ui_draw_set_color(0);
            draw_lobby_text(0x2C, 0x168, 0, *D_005DCEC8[0]);
            draw_lobby_text(0xE6, 0x168, 0, *D_005DCECC[0]);
            w->drawn = 1;
        } else {
            w->drawn = 0;
        }
        break;
    }
}

/* Moves the cursor over the mailbox, a frame at a time: rows 0 to 7 are the received mails, 8 "write mail" and 9 "user
   search". Confirm on a mail opens its menu (the next state) and marks it read. The mailbox (Mailbox_Run) runs it every
   frame while its list is up. Out: -2 when the player cancels, -1 otherwise. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Mailbox_StepList(NetF2Work *w, NetF2Dialog *d) {
    u8 old = d->sel;

    /* Up and down move; Mailbox_ClampCursor keeps the cursor off the empty mail rows. */
    if (cursor_nav_byte(&d->sel, 9, 2) != 0) {
        d->sel = Mailbox_ClampCursor(d->sel, old);
    } else if (input_pressed(PAD_OK) != 0) {
        request_bank12_sound_by_event(1);
        switch (d->sel) {
        case 8:
            /* Write mail: open the editor (state 6). */
            WriteMail_Open(w);
            d->state = 6;
            d->step = 0;
            d->unk3 = 0;            /* the new state's own sub-step, from 0 */
            break;
        case 9:
            /* User search: open it (state 5). */
            UserSearch_Open(w);
            d->state = 5;
            d->step = 0;
            d->unk3 = 0;
            break;
        default:
            /* A mail: go to its menu after 8 frames (about a quarter of a second), with the menu marked to open
               (unk14), copy the mail to w->edit and mark it read. */
            d->state++;
            d->unk14 = 1;
            d->timer = 8;
            request_bank12_sound_by_event(1);
            w->edit = w->line[d->sel];
            w->line[d->sel].unread = 0;
            break;
        }
    } else if (input_pressed(PAD_BACK) != 0) {
        /* Cancel leaves the mailbox. */
        request_bank12_sound_by_event(2);
        return -2;
    }
    return -1;
}

/* The menu on the mail chosen: 0 blocks the sender (state 7), 1 replies (a new mail to the sender, after 8 frames,
   about a quarter of a second), 2 adds the sender as a friend (state 8); cancel goes back to the list. The mailbox
   (Mailbox_Run) runs it every frame while that menu is up. Up and down move the cursor over the three items
   (Cursor_NavRepeatKeyboard). Always answers -1. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Mailbox_StepMessageMenu(NetF2Work *w, NetF2Dialog *d) {
    Cursor_NavRepeatKeyboard(&d->top, 2, 3);
    if (input_confirm_pressed() != 0) {
        switch (d->top) {
        case 0:
            d->state = 7;
            d->step = 0;
            d->sub = 0;
            break;
        case 1:
            /* Reply: clear the three "to" lines, put the sender in the first, and open the editor. */
            d->state++;
            d->unk14 = 1;
            d->timer = 8;
            request_bank12_sound_by_event(1);
            memset(&w->target[0], 0, sizeof(NetF2Target));
            memset(&w->target[1], 0, sizeof(NetF2Target));
            memset(&w->target[2], 0, sizeof(NetF2Target));
            strcpy(w->target[0].id, w->edit.id);
            strcpy(w->target[0].name, w->edit.name);
            WriteMail_Open(w);
            break;
        case 2:
            d->state = 8;
            d->step = 0;
            d->sub = 0;
            break;
        }
    } else if (input_cancel_pressed() != 0) {
        request_bank12_sound_by_event(2);
        d->state = 0;
        d->step = 0;
    }
    return -1;
}

/* Waits for the server's answer to the dialog's request (kept in w->unk1044, 0 until it comes), then picks the next
   step and sound: 1 is a failure (step 4, with lobby sound 5, the error sound), 2 a success (step 5, lobby sound 4),
   any other a failure with its own message (step 4, sub 3). The user search's "join" (JoinFound_Run) runs it every
   frame while its request is out; when the answer comes it closes every message box (0x4C closes them all). Name:
   worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void MsgDialog_TakeResult(NetF2Work *w, NetF2Dialog *d) {
    u8 r;

    if (w->unk1044 == 0) {
        wait_request_or_leave();
        return;
    }
    d->sub = 0;
    d->timer = 6;
    request_modal_close_by_id_or_all_marker(0x4C);
    r = w->unk1044;
    if (r == 1) {
        d->step = 4;
        d->sub = 0;
        request_bank12_sound_by_event(5);
    } else if (r == 2) {
        d->step = 5;
        d->sub = 0;
        request_bank12_sound_by_event(4);
    } else {
        d->step = 4;
        d->sub = 3;
        request_bank12_sound_by_event(5);
    }
}

/* Shows the dialog's result message: waits the timer out, shows the message for 136 frames (about 4.5 seconds),
   closes it and goes back to the dialog's state 1. Sub 3 shows the result's own fixed message instead (message
   number 136 plus the server's answer). The user search's "join" (JoinFound_Run) runs it every frame while the result
   shows. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void MsgDialog_ShowResult(NetF2Work *w, NetF2Dialog *d) {
    switch (d->sub) {
    case 0:
        /* Sub 0: wait, then open the message for 136 frames. */
        d->timer--;
        if (d->timer <= 0) {
            d->sub++;
            d->timer = 0x88;
            create_modal_for_tagged_text(0x14, w->message);
        }
        break;
    case 1:
        /* Sub 1: when the time is up, close it. */
        if (--d->timer <= 0) {
            d->sub++;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 2:
        /* Sub 2: back to state 1. */
        d->state = 1;
        d->step = 0;
        d->sub = 0;
        break;
    case 3:
        /* Sub 3: the result's own text, for 136 frames. */
        d->sub = 1;
        d->timer = 0x88;
        create_predefined_modal_text_callback((s8)(w->unk1044 + 0x88));
        break;
    }
}

/* Says what stops the player entering the chosen lobby: 0 nothing; 1 no tries left; 2, 3 or 4 a lobby kind that one
   of the player's options (an option value 0, 1 or 2, not named yet) does not allow. It also keeps the lobby's entry
   limit and tries left in the work (unk8E4 and unk8E5) for the message that follows. The user search's "join"
   (JoinFound_StepCheckEntry) runs it when the player chooses a lobby. The class test is the same as
   PlazaList_CheckEntry's; the game has
   it in both places. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Lobby_FindBlocker(NetF2Work *w) {
    u8 n;
    s32 kind;

    w->unk8E4 = 0;
    w->unk8E5 = 0;
    /* A lobby of another class may have an entry limit (n). When n is the limit the game already keeps (the first of
       a kept pair: the limit, then the tries left), no tries left blocks it; else the lobby's own limit and count are
       kept. */
    if (ClassInfo_by39[0] != w->cur.cls) {
        n = PlazaTable_GetEntryBar(w->cur.cls - 1);
        if (n != 0) {
            /* Code note: tries left is read as a byte at its place, to rebuild the original's two reads. */
            if ((n & 0xFF) == (u8)D_003131A0[0]) {
                if (*(u8 *)&D_003131A0[1] <= 0) {
                    return 1;
                }
                w->unk8E4 = D_003131A0[0];
                w->unk8E5 = *(u8 *)&D_003131A0[1];
            } else {
                w->unk8E4 = n;
                w->unk8E5 = PlazaTable_GetByte2(w->cur.cls - 1);
            }
        }
    }
    /* Kind 2 lobbies need the option at 2 (answer 2 when it is 0, else 4); kind 1 lobbies refuse it at 2 (answer 3). */
    kind = (s8)PlazaTable_GetKind(w->cur.cls - 1);
    if (kind == 2) {
        if (gOptions.unk10[1] != 2) {
            return gOptions.unk10[1] != 0 ? 4 : 2;
        }
    } else if (kind == 1) {
        if (gOptions.unk10[1] == 2) {
            return 3;
        }
    }
    return 0;
}

/* Widget task: places the frame around the dialog's chosen line (x 40, or 256 for line 3; the height from a table of
   the lines' rows) and picks its picture (257, or 123 for line 3). The second widget (index not 0) is the frame's
   glow: the next picture, in orange (0xFF804000: solid, red full, green half, no blue), using its own 64-by-64-dot
   image area (mark 0x400) and fading in a loop of 64 steps (about 2 seconds). A message screen's widget table starts
   both; they run every frame while the message screen is up. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void MsgDialog_PlaceFrame(NetWidget *w) {
    NetF2Dialog *d = w->unk10;

    if (w->step == 0) {
        w->step++;
        if (w->index != 0) {
            w->flags |= 0x400;
            w->colour = 0xFF804000;
            w->fadeSpeed = 1;
        }
    }
    w->drawn = 1;
    w->x = 0x28;
    switch (d->sel) {
    case 0:
    case 1:
    case 2:
        w->pic = 0x101;
        break;
    case 3:
        w->x = 0x100;
        w->pic = 0x7B;
        break;
    }
    w->y = D_0024AB10[d->sel];
    if (w->index != 0) {
        w->pic = (u16)w->pic + 1;
        w->unk42 = 0;
        w->unk44 = 0x40;
        w->unk46 = 0x40;
        w->fade = w->fade - w->fadeSpeed;
        w->fade &= 0x3F;
        w->colour = 0xFF804000;
    }
}

/* Widget task: draws the two button captions at the foot of the screen (two fixed texts of the lobby's text table, 408
   down, 18 dots high) until the front end goes to its screen 4 (the room the player joined), when it takes itself
   off. A message screen's widget table starts it; it runs every frame while the message screen is up. Name: worked out
   from what it
   does.
   Games: File 2 only.
   Versions: Japanese. */
void MsgDialog_DrawButtons(NetWidget *w) {
    if (gNetFront[0] == 4) {
        release_overlay_callback_record();
        return;
    }
    switch (w->step) {
    case 0:
        /* Step 0: place it, then go straight on to step 1. */
        w->x = 0x15E;
        w->y = 0x195;
        w->drawn = 1;
        w->unk34 = -0x1A;
    case 1:
        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
        draw_lobby_text(0x50, 0x198, 2, *f2_D_005DCED0[0]);
        draw_lobby_text(0x176, 0x198, 2, *D_005DCED4[0]);
        break;
    }
}

/* The yes/no question when the player picks who a mail goes to: "choose from the friend list?" by what the answers
   do (message -81; its words are in the game's message table). Step 0 counts the friends (up to 50) and opens the
   question; step 1 answers it. Yes goes to state 1, the friend picker, when there is a friend; No goes to state 2;
   cancel answers 1. With no friends the cursor stays on No. The mail editor's recipient step
   (Recipient_Pick) runs it every frame while the question is up. Out: 1 when cancelled, else 0. Name: worked out
   from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 FriendList_StepQuestion(NetF2Work *w, NetF2Dialog *d) {
    switch (d->step) {
    case 0:
        d->count = count_nonempty_names(tmp_friend_data, 0x32);
        d->u.choice = 0;
        d->step++;
        create_modal_with_choice_cursor(-0x51, &d->u.choice);
        break;
    case 1:
        if (input_pressed(PAD_OK) != 0) {
            if (d->u.choice == 0) {
                if (d->count != 0) {
                    d->state = 1;
                    d->step = 0;
                    request_bank12_sound_by_event(1);
                }
            } else {
                d->state = 2;
                d->step = 0;
                request_bank12_sound_by_event(1);
                d->timer = 6;
                request_modal_close_by_id_or_all_marker(0x4C);
            }
        } else if (input_pressed(PAD_BACK) != 0) {
            request_bank12_sound_by_event(2);
            return 1;
        } else if (d->count != 0) {
            cursor_nav_byte(&d->u.choice, 1, 2);
        } else {
            d->u.choice = 1;
        }
        break;
    }
    return 0;
}

/* The list of friends to pick from, a frame at a time. First, for each shown friend (up to 7 on a page) whose timer
   has run out, it asks the server about that friend again, one at a time (FriendCheck_SetNext and FriendCheck_Run;
   what they ask is in their own comments); then the cursor moves, and confirm copies the friend's ID (8 letters) and
   name (16) into to. The mail editor (Recipient_PickFriend) runs it every frame while the picker is up. Out: 1 when
   the picker is done (chosen or cancelled), else 0. Name:
   worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 FriendPicker_Step(NetF2Work *w, NetF2Dialog *d, NetF2Target *to) {
    s32 i;
    s32 m;
    s32 n;

    /* While a check runs (the work's "check is up" mark is set), only run it. Else start the check of the first shown
       friend whose timer ran out, and wait. */
    if (w->unk44F == 0) {
        n = d->count;
        m = n;
        if (m > 7) {
            m = 7;
        }
        for (i = 0; i < m; i++) {
            if (gFriendTimers[d->top + i].frames <= 0) {
                FriendCheck_SetNext(F2_WEST(&tmp_friend_data[d->top + i], (void *)tmp_friend_data[d->top + i].name),
                                    (s8)(d->top + i));
                return 0;
            }
        }
    } else {
        FriendCheck_Run();
        return 0;
    }
    /* Move over the list, 7 rows a page. */
    if (n != 0) {
        Menu_MoveListCursor(&d->top, &d->sel, n, 7, 0);
    }
    /* Confirm: copy the friend chosen into to and clear the entry line. */
    if (input_pressed(PAD_OK) != 0) {
        memset(to, 0, sizeof(NetF2Target));
        strncpy(to->id, tmp_friend_data[d->top + d->sel].id, 8);
        strncpy(to->name, tmp_friend_data[d->top + d->sel].name, 0x10);
        request_bank12_sound_by_event(1);
        memset(w->entry, 0, sizeof(w->entry));
        return 1;
    }
    if (input_pressed(PAD_BACK) != 0) {
        request_bank12_sound_by_event(2);
        return 1;
    }
    return 0;
}

/* Screen step: asks the server to let the player leave the room (request 25, which wait_request_or_leave waits for),
   waits for the answer, then goes back to the front end's step 2 with a lobby timer at 1,800 (one minute at 30 frames
   a second; the plaza list starts it at the same value), and resets the background. The room's waiting screen
   (Room_RunWaiting) runs it every frame while the player leaves a room. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Room_StepLeave(NetF2Work *w) {
    switch (w->step3) {
    case 0:
        start_request_timeout();
        w->request = 0x19;
        Room_RequestLeave(func_005D3450);
        w->step3++;
        break;
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        /* Step 2: the answer came: clear a mark of the room (not named yet) and go back. */
        w->unk13F7 = 0;
        gNetFrontStep[0] = 2;
        D_0062EBA0[0] = 0x708;
        gNetFrontStep2[0] = 0;
        gNetFrontStep3[0] = 0;
        gNetFrontStep4[0] = 0;
        NetFront_ResetBackground(w);
        break;
    }
}
