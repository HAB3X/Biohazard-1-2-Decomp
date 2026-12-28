/* FILE 2 ONLY | online > lobby > friends and mail > message_dialogs_f2.c */
/* NETWK.BIN, File 2 (the online part of the game): the friends page in the lobby, where you keep a list of up to 50
   friends (other players by their ids). It asks the server where a friend is, lets you pick a friend, delete one,
   search for one or write them mail. Also the user search's steps (finding which lobby each of up to three ids is in)
   and the widgets (the boxes and lines drawn on screen) of their lists. Waits are in frames (30 a second: 5,400
   frames is 3 minutes).
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#include "netwk_f2_mail.h"
#include "collection_f2.h"
#include "keyboard_functions.h"
#include "lobby_friends_and_mail_f2_decls.h"
#include "online_lobby_friends_and_mail_decls.h"
#include "message_dialogs_f2_decls.h"

void UserSearch_Send(u8 *, void *);
s32 MsgDialog_StepMenu(NetF2Work *, NetF2Dialog *);
void ui_alloc_render_record(NetF2Dialog *, s32);

/* Asks the server where a friend is, and marks the friend's row with the answer. The friend picker starts it, through
   FriendCheck_SetNext, for the first shown row whose timer has run out (no answer in the last 5,400 frames: 3
   minutes); that raises the lobby work's byte unk44F (the same byte as gFriendCheckWaiting). Name: worked out from what
   it does (first given by the PAL server project's labels).
   Runs every frame while a friend picker is up (FriendPicker_Step, MsgTarget_StepFriendPicker), while a check runs.
   Games: File 2 only.
   Versions: Japanese. */
void FriendCheck_Run(void) {
    F2SendState *st = gFriendCheckJob;

    switch (st->step) {
    case 0:
        /* Step 0: wait to be started. */
        if (gNetFront.unk44F != 0) {
            st->step = 1;
        }
        break;
    case 1:
        /* Step 1: send the search, with 1,800 frames to wait for its answer. */
        start_request_timeout();
        st->step = 2;
        st->timer = 0x708;
        gNetFront.request = 0x24;
        gNetFront.unk1044 = 0;
        UserSearch_Send(gFriendCheckId, UserSearch_TakeResults);
        break;
    case 2:
        /* Step 2: the answer (unk1044). 1: not found (mark 2). 2: found; mark 1 when not in a lobby (kind 0), else 3.
           The place kind goes into the next-friend note's place byte (D_006AE41A, byte 0xA of gFriendCheckId). Either
           way the row is not asked again for 5,400 frames (3 minutes). */
        if (gNetFront.unk1044 == 1) {
            D_006AE41A[0] = 2;
            gFriendTimers[gFriendCheckSlot[0]].frames = 0x1518;
            gFriendTimers[gFriendCheckSlot[0]].unk9 = 2;
            st->step = 0;
            gNetFront.unk44F = 0;
        } else if (gNetFront.unk1044 == 2) {
            D_006AE41A[0] = gNetFront.cur.kind;
            gFriendTimers[gFriendCheckSlot[0]].frames = 0x1518;
            if (D_006AE41A[0] == 0) {
                gFriendTimers[gFriendCheckSlot[0]].unk9 = 1;
            } else {
                gFriendTimers[gFriendCheckSlot[0]].unk9 = 3;
            }
            st->step = 0;
            gNetFront.unk44F = 0;
        }
        break;
    }
}

/* Runs the friends page (front end screen 9), once a frame: its dialog's state picks the part to run: 0 build the rows,
   1 the friend picker, 2 the menu, 3 the delete question, 4 take the chosen friend, 5 the user search, 6 write mail. A
   part that answers 1 closes the page. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void FriendPage_Run(NetFrontWork *w) {
    s32 r;
    NetF2Dialog *d;

    switch (w->step) {
    case 0:
        /* Step 0: clear the dialog (runs on into step 1). */
        w->step++;
        memset(D_005FE640, 0, sizeof(NetF2Dialog));
    case 1:
        d = D_005FE640;
        switch (D_005FE640[0].state) {
        case 0:
            r = FriendPage_BuildRows((NetF2Work *)w, d);
            break;
        case 1:
            r = MsgTarget_StepFriendPicker((NetF2Work *)w, d);
            break;
        case 2:
            r = MsgDialog_StepMenu((NetF2Work *)w, d);
            break;
        case 3:
            r = FriendPage_StepDelete((NetF2Work *)w, d);
            break;
        case 4:
            r = MsgTarget_TakeFriend((NetF2Work *)w, d);
            break;
        case 5:
            r = UserSearch_RunInDialog((NetF2Work *)w, d);
            break;
        case 6:
            r = WriteMail_RunThenRestart((NetF2Work *)w, d);
            break;
        }
        switch (r) {
        case 0:
            break;
        case -1:
            break;
        case 1:
            w->unk1 = 0;
            w->step = 0;
            w->step2 = 0;
            w->step3 = 0;
            w->step4 = 0;
            break;
        }
        break;
    }
}

/* The friends page's menu (for the chosen friend): shows it and moves its cursor over two entries (cursor 0 or 1, the
   same as the yes/no cursors); confirm (CTRL_CONFIRM, 0x20) goes on to part 4 after 8 frames (about a quarter of a
   second), cancel (CTRL_MENU_CANCEL, 0x10) goes back to the picker and sets the work's byte unk443 to 1 (what reads it
   is not yet worked out). Answers -1 (the page stays open). Name: worked out from what it does.
   Runs every frame while that menu is up.
   Games: File 2 only.
   Versions: Japanese. */
s32 MsgDialog_StepMenu(NetF2Work *w, NetF2Dialog *d) {
    switch (d->step) {
    case 0:
        spawn_menu_widgets_from_table(0x11, 0, d->unkE, *(s8 *)&d->count);
        d->step++;
        break;
    case 1:
#if !defined(NETFRONT_REGIONAL)
        cursor_nav_byte(d->unkE, 1, 3);
#endif
        if (input_pressed(PAD_OK) != 0) {
            d->step++;
            d->timer = 8;
            request_bank12_sound_by_event(1);
        } else if (input_pressed(PAD_BACK) != 0) {
            d->state = 0;
            d->step = 0;
            w->unk443 = 1;
            request_bank12_sound_by_event(2);
        }
        break;
    case 2:
        d->timer--;
        if (d->timer < 0) {
            d->state = 4;
            d->step = 0;
        }
        break;
    }
    return -1;
}

/* The question "delete this friend?". Yes takes the friend out of the list (the rows after move up), saves the settings
   file and puts the cursor back on the list; a failed save puts the old list back. Answers -1 (the page stays open).
   The work's byte unk45A is cleared while the list is saved and set to 1 when the question ends (what reads it is not
   yet worked out).
   Runs every frame while the question is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 FriendPage_StepDelete(NetF2Work *w, NetF2Dialog *d) {
    s32 r;
    s32 pos;
    s32 next;

    switch (d->step) {
    case 0:
        /* Step 0: put up the question with the friend's id and name, cursor on No; wait 16 frames. */
        d->step++;
        w->yesNoCursor = 1;
        d->timer = 0x10;
        spawn_message_widget_with_data(0x3C, &w->yesNoCursor, &tmp_friend_data[d->top + d->sel]);
        memset(&w->edit, 0, F2_WEST(0x9D, 0xA5));
        strncpy(w->edit.id, tmp_friend_data[d->top + d->sel].id, 8);
        strncpy(w->edit.name, tmp_friend_data[d->top + d->sel].name, 0x10);
        break;
    case 1:
        if (--d->timer <= 0) {
            d->step++;
        }
        break;
    case 2:
        /* Step 2: cancel goes back to the picker; confirm takes the answer; else move the cursor. */
        if (input_cancel_pressed() != 0) {
            request_bank12_sound_by_event(2);
            w->unk45A = 1;
            d->state = 1;
            d->step = 0;
            d->timer = 6;
            request_modal_close_by_id_or_all_marker(0x3C);
        } else if (input_confirm_pressed() != 0) {
            d->step++;
            w->questionUp = 1;
            d->timer = 8;
            request_bank12_sound_by_event(1);
        } else {
            Cursor_NavRepeat(&w->yesNoCursor, 1, 3);
        }
        break;
    case 3:
        /* Step 3: after 8 frames close the question. Yes (0): delete (step 4). No: back (step 6, sub-step 2). */
        d->timer--;
        if (d->timer < 0) {
            d->timer = 6;
            request_modal_close_by_id_or_all_marker(0x3C);
            if (w->yesNoCursor == 0) {
                d->step = 4;
            } else {
                d->step = 6;
                d->sub = 2;
                w->unk45A = 1;
            }
        }
        break;
    case 4:
        /* Step 4: take the row out, clear the last of the 50 rows and copy the list into the settings file. */
        /* Code note: the row and the one after it are kept in two named values; written as one sum the rebuilt code
           comes out in another order from the original's. */
        pos = d->top + d->sel;
        next = pos + 1;
        memcpy(&tmp_friend_data[pos], &tmp_friend_data[next], (0x32 - next) * F2_WEST(0x30, 0x38));
        memset(&tmp_friend_data[0x31], 0, sizeof(NetF2Friend));
        d->step++;
        d->sub = 0;
        w->unk45A = 0;
        copy_temp_friends_to_cnfile();
        break;
    case 5:
        /* Step 5: save the settings file. Failed: read the list back from the file and go back to the picker. Saved: on
           to step 6. */
        if ((r = SaveNetFile_ForLobby()) != 0) {
            if (r < 0) {
                d->sub = 10;
                FriendData_CopyToTemp();
                d->state = 1;
                d->step = 0;
                d->sub = 0;
                w->unk45A = 1;
                FriendMarks_Update(tmp_friend_data);
            } else {
                d->sub = 3;
                restore_friends_from_temp();
                d->step = 6;
                d->sub = 0;
                w->unk45A = 1;
                FriendMarks_Update(tmp_friend_data);
            }
        }
        break;
    case 6:
        /* Step 6: sub-step 0 counts one friend fewer and keeps the cursor on the list (eight rows a page), and shows a
           notice (message -0x7D, the byte 0x83: the friend was deleted) for 0x4C (76) frames, about 2.5 seconds;
           1 closes it; 2 goes back to the picker. */
        switch (d->sub) {
        case 0:
            d->sub++;
            d->count--;
            if ((s8)d->count <= 0) {
                d->count = 0;
                d->top = 0;
                d->sel = 0;
                w->unk443 = 1;
            } else {
                pos = d->sel + d->top * 8;
                if (pos < 8) {
                    d->top = 0;
                    if (d->sel >= d->count) {
                        d->sel = d->count - 1;
                    }
                } else if (d->count - 8 < pos) {
                    d->top--;
                    if ((s8)d->top < 0) {
                        d->top = 0;
                    }
                }
            }
            d->timer = 0x4C;
            create_predefined_modal_text_callback(-0x7D);
            break;
        case 1:
            if (--d->timer <= 0) {
                d->sub++;
                d->timer = 6;
                request_modal_close_by_id_or_all_marker(0x4C);
            }
            break;
        case 2:
            if (--d->timer <= 0) {
                d->state = 1;
                d->step = 0;
            }
            break;
        }
        break;
    }
    return -1;
}

/* Widget task of the friends list, once a frame: widget 0 and 1 mark the chosen row (1 is the glowing mark, in orange,
   its glow stepping each frame), the others are the rows, hidden past the end of the list and under the mark. All sit
   40 dots from the left. Nothing shows with no friends. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void MsgDialog_DrawList(NetWidget *w) {
    NetF2Dialog *d = w->unk10;

    if (d->count != 0) {
        switch (w->index) {
        case 0:
            w->y = D_005EBAF0[d->sel];
            w->drawn = 1;
            break;
        case 1:
            if (w->step == 0) {
                w->flags |= 0x400;
                w->colour = 0xFF804000;
                w->fadeSpeed = 1;
                w->step++;
            }
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->fade = w->fade - w->fadeSpeed;
            w->fade &= 0x3F;
            w->y = D_005EBAF0[d->sel];
            w->drawn = 1;
            break;
        default:
            w->y = D_005EBAEC[w->index];
            if (w->index - 2 == d->sel) {
                w->drawn = 0;
            } else {
                w->drawn = 1;
            }
            if (w->index - 2 >= d->count) {
                w->drawn = 0;
            }
            break;
        }
        w->x = 0x28;
        w->unk42 = 0;
    } else {
        w->drawn = 0;
    }
}

/* Starts the user search: clears where the user was found and the kept answers, reloads the friend list copy, builds
   the screen's widgets and the list's rows (three, unmarked), and moves on.
   Runs when the player opens the user search.
   Games: File 2 only.
   Versions: Japanese. */
s32 f2_func_005CFBF0(NetF2Work *w, NetF2Dialog *d) {
    memset(&w->cur, 0, sizeof(w->cur) + sizeof(w->unk10D2));
    memset(w->entry, 0, sizeof(w->entry));
    FriendData_CopyToTemp();
    clear_overlay_callback_pool();
    List_BuildSearchRows(d, 0);
    ui_alloc_render_record(d, 3);
    ui_alloc_render_record(d, 4);
    d->u.mark[0] = 0;
    d->u.mark[1] = 0;
    d->u.mark[2] = 0;
    d->state++;
    return 0;
}

/* The user search: asks the server which lobby the next of the three ids is in, then marks that row by the answer; with
   no id left it goes back to the list. The work's unk13F0 is which of the three ids it is on (0 to 2), and unk1044
   the server's answer (0 none yet, 1 not found, 2 found). Name: worked out from what it does.
   Runs every frame while the search goes on.
   Games: File 2 only.
   Versions: Japanese. */
void UserSearch_StepAsk(NetF2Work *w, NetF2Dialog *d) {
    switch (d->sub) {
    case 0:
        /* Sub-step 0: skip empty ids; with none of the three left, go back to the list. Else send the search. */
        w->unk1044 = 0;
        for (;;) {
            if (w->unk13F0 > 2) {
                d->state = 1;
                d->step = 0;
                d->sub = 0;
                request_bank12_sound_by_event(4);
                return;
            }
            if (NETF2_TARGET_KEY(w->target[w->unk13F0])[0] != 0) {
                break;
            }
            w->unk13F0++;
        }
        d->sub = 1;
        start_request_timeout();
        w->request = 0x1E;
        LobbyReq_SearchUser(NETF2_TARGET_KEY(w->target[w->unk13F0]), UserSearch_TakeAnswer);
        break;
    case 1:
        /* Sub-step 1: the answer. 1: not found (mark -1, step 3). 2: found (mark 1, step 2). */
        if (w->unk1044 != 0) {
            d->sub = 0;
            d->timer = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
            if (w->unk1044 == 1) {
                d->step = 3;
                d->u.mark[w->unk13F0] = -1;
            } else {
                d->step = 2;
                d->u.mark[w->unk13F0] = 1;
            }
        }
        break;
    }
}

/* Keeps the place the server found (plaza, lobby, room, kind and name) for the current id, and goes on to the next id.
   Runs once the server has answered for an id.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void UserSearch_StepKeepPlace(NetF2Work *w, NetF2Dialog *d) {
    w->entry[w->unk13F0].cls = w->cur.cls;
    w->entry[w->unk13F0].area = w->cur.area;
    w->entry[w->unk13F0].floor = w->cur.floor;
    w->entry[w->unk13F0].unk6 = w->cur.unk6;
    w->entry[w->unk13F0].kind = w->cur.kind;
    memcpy(w->entry[w->unk13F0].name, w->cur.name, 0x81);
    w->unk13F0++;
    d->step = 1;
    d->sub = 0;
}

/* Takes the row you picked as the place to go (its plaza, lobby, room, kind and name, with the user's id and name), and
   asks the yes/no question to go there (message -0x50, the byte 0xB0), with the cursor on no. Name: worked out from
   what it does.
   Runs when the player picks a row of the search's answers.
   Games: File 2 only.
   Versions: Japanese. */
void LobbyChoice_TakeEntry(NetF2Work *w, NetF2Dialog *d) {
    w->cur.cls = w->entry[d->sel].cls;
    w->cur.area = w->entry[d->sel].area;
    w->cur.floor = w->entry[d->sel].floor;
    w->cur.unk6 = w->entry[d->sel].unk6;
    w->cur.kind = w->entry[d->sel].kind;
    memcpy(w->cur.name, w->entry[d->sel].name, 0x81);
    memcpy(w->edit.id, w->target[d->sel].id, 8);
    memcpy(w->edit.name, w->target[d->sel].name, 0x10);
    w->yesNoCursor = 1;
    w->questionUp = 0;
    create_modal_with_choice_cursor(-0x50, &w->yesNoCursor);
    d->step++;
    d->sub = 0;
}
