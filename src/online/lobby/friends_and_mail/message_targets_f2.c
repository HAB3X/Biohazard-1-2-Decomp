/* FILE 2 ONLY | online > lobby > friends and mail > message_targets_f2.c */
/* NETWK.BIN, File 2 (the online part of the game): the lobby's mail screens' target dialogs. A target is a player you
   send mail to or search for, by id and name (up to three). This file takes the name entry's answer, runs the friend
   picker and its frames, asks "go to this lobby?" and draws the mail screens' texts. Places are in screen dots; waits
   in frames.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#include "netwk_f2_mail.h"
#include "collection_f2.h"
#include "keyboard_functions.h"
#include "netwk_f2_screens.h"
#include "netwk_message_boxes.h"
#include "lobby_friends_and_mail_f2_decls.h"
#include "message_targets_f2_decls.h"

void ui_alloc_render_record(NetF2Dialog *, s32);
char *strcpy(char *, const char *);
void Menu_MoveListCursor(s16 *, s16 *, u8, s32, s32);

/* The friend picker, once a frame: while a friend's place is being asked for, it only runs that (FriendCheck_Run);
   otherwise the first of the seven shown rows whose answer has run out starts a new ask. Then the cursor moves over the
   list. Confirm (CTRL_CONFIRM, 0x20) takes the chosen friend as the target (with its id and name), cancel
   (CTRL_MENU_CANCEL, 0x10) leaves (answers 1), and button 0x200 (not yet tied to a named button) goes to the delete
   question (part 3). A check is running while the lobby work's byte unk44F (gFriendCheckWaiting) is set. Answers 0
   while it asks, else -1. Runs every frame while the friends page's picker is up (FriendPage_Run). Name: worked out
   from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 MsgTarget_StepFriendPicker(NetF2Work *w, NetF2Dialog *d) {
    s32 i;
    s32 m;
    s32 n;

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
    if (n != 0) {
        Menu_MoveListCursor(&d->top, &d->sel, n, 7, 0);
    }
    if (d->count != 0 && input_pressed(PAD_OK) != 0) {
        d->state++;
        d->step = 0;
        request_bank12_sound_by_event(1);
        strncpy(w->edit.id, tmp_friend_data[d->top + d->sel].id, 8);
        strncpy(w->edit.name, tmp_friend_data[d->top + d->sel].name, 0x10);
    } else if (input_pressed(PAD_BACK) != 0) {
        request_bank12_sound_by_event(2);
        return 1;
    } else if (d->count != 0 && input_pressed(F2_WEST(0x200, 0x20)) != 0) {
        d->state = 3;
        d->step = 0;
        d->sub = 0;
        request_bank12_sound_by_event(1);
    }
    return -1;
}

/* Takes the name entry's answer (Recipient_Pick) for the message screen: rebuilds the list, gives a target with the
   same id the new name, clears the chosen target when the entry was left empty, and otherwise fills the chosen target
   with the id and name typed. Answers 0. Name: worked out from what it does.
   Runs once the player has picked or typed a recipient.
   Games: File 2 only.
   Versions: Japanese. */
s32 MessageTargets_TakeName(NetF2Work *w, NetF2Dialog *d) {
    s32 i;
    s32 found;

    if (Recipient_Pick(w, &gMsgTarget) != 0) {
        clear_overlay_callback_pool();
        List_BuildOwnedRows(d, 0);
        ui_alloc_render_record(d, 2);
        d->state = 1;
        d->step = 0;
        d->sub = 0;
        for (i = 0, found = 0; i < 3; i++) {
            if (strcmp(gMsgTarget.id, w->target[i].id) == 0) {
                if (strcmp(gMsgTarget.name, w->target[i].name) != 0) {
                    strcpy(w->target[i].name, gMsgTarget.name);
                }
                found = 1;
            }
        }
        if (gMsgTarget.id[0] == 0) {
            memset(w->target[d->sel].id, 0, 8);
            memset(w->target[d->sel].name, 0, 0x14);
        }
        if (found == 0) {
            strcpy(w->target[d->sel].id, gMsgTarget.id);
            strcpy(w->target[d->sel].name, gMsgTarget.name);
        }
    }
    return 0;
}

/* Widget task, once a frame: puts the frame on the chosen row of the dialog, 40 dots from the left (row 4 at 256). Rows
   0 to 2 and 4 get a glowing orange frame (its glow steps each frame); row 3 a different, faint blue one. Name: worked
   out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void MsgDialog_DrawLineFrame(NetWidget *w) {
    NetF2Dialog *d = w->unk10;

    if (w->step == 0) {
        w->step++;
        if (w->index != 0 && d->sel != 3) {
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
        w->pic = 0x103;
        break;
    case 4:
        w->x = 0x100;
        w->pic = 0x7B;
        break;
    }
    w->y = f2_D_005EBF00[d->sel];
    if (w->index != 0) {
        if (d->sel != 3) {
            w->pic = (u16)w->pic + 1;
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->fade = w->fade - w->fadeSpeed;
            w->fade &= 0x3F;
            w->colour = 0xFF804000;
        } else {
            w->colour = 0x32003CFF;
            w->pic = 0x89;
        }
    }
}

/* Takes the name entry's answer for the user search's three ids, as MessageTargets_TakeName does for the message screen
   (it rebuilds the search's rows instead). Answers 0. Name: worked out from what it does.
   Runs once the player has picked or typed an id for the user search.
   Games: File 2 only.
   Versions: Japanese. */
s32 UserSearch_TakeNameIds(NetF2Work *w, NetF2Dialog *d) {
    s32 i;
    s32 found;

    if (Recipient_Pick(w, &gMsgTarget) != 0) {
        d->state = 1;
        d->step = 0;
        d->sub = 0;
        clear_overlay_callback_pool();
        List_BuildSearchRows(d, 0);
        ui_alloc_render_record(d, 3);
        ui_alloc_render_record(d, 4);
        for (i = 0, found = 0; i < 3; i++) {
            if (strcmp(gMsgTarget.id, w->target[i].id) == 0) {
                if (strcmp(gMsgTarget.name, w->target[i].name) != 0) {
                    strcpy(w->target[i].name, gMsgTarget.name);
                }
                found = 1;
            }
        }
        if (gMsgTarget.id[0] == 0) {
            memset(w->target[d->sel].id, 0, 8);
            memset(w->target[d->sel].name, 0, 0x14);
        }
        if (found == 0) {
            strcpy(w->target[d->sel].id, gMsgTarget.id);
            strcpy(w->target[d->sel].name, gMsgTarget.name);
        }
    }
    return 0;
}

/* The question "go to this target's lobby?", once a frame, by pad or USB keyboard. Left (or the keyboard's left arrow,
   or Shift and Tab) picks yes, right (right arrow or Tab) picks no; cancel moves to no. Confirm on yes closes the
   question and, after 8 frames (about a quarter of a second), shows message 0x34 for 0x2E (46) frames (about 1.5
   seconds); confirm on no goes back to the list. Runs every frame while that question is up, after the user search
   found the target (JoinFound_Run). (The "kbd_menu3" in the label is not explained by the code.) Name: worked out
   from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
void name_entry_kbd_menu3(NetF2Work *w, NetF2Dialog *d) {
    switch (d->sub) {
    case 0:
        if (input_pressed(0x40004) != 0 || gNetUsbKey[0] == 0x50 ||
            (gNetUsbKey[0] == 0x2B && (gNetUsbMods[0] & 0x22))) {
            if (w->yesNoCursor != 0) {
                request_bank12_sound_by_event(0);
            }
            w->yesNoCursor = 0;
        } else if (input_pressed(0x80008) != 0 || gNetUsbKey[0] == 0x4F || gNetUsbKey[0] == 0x2B) {
            if (w->yesNoCursor == 0) {
                request_bank12_sound_by_event(0);
            }
            w->yesNoCursor = 1;
        } else if (input_confirm_pressed() != 0) {
            if (w->yesNoCursor == 0) {
                d->sub++;
                w->questionUp = 1;
                d->timer = 8;
                request_bank12_sound_by_event(1);
                request_modal_close_by_id_or_all_marker(0x4C);
                w->unk45A = 0;
            } else {
                d->state = 1;
                d->step = 0;
                d->sub = 0;
                request_bank12_sound_by_event(2);
                request_modal_close_by_id_or_all_marker(0x4C);
            }
        } else if (input_cancel_pressed() != 0) {
            if (w->yesNoCursor == 0) {
                request_bank12_sound_by_event(2);
            }
            w->yesNoCursor = 1;
        }
        break;
    case 1:
        /* Sub-step 1: after 8 frames, go on and show message 0x34. */
        d->timer--;
        if (d->timer <= 0) {
            d->step++;
            d->sub = 0;
            d->timer = 0x2E;
            create_predefined_modal_text_callback(0x34);
        }
        break;
    }
}

#pragma push
#pragma optimization_level 4
/* Widget task of the mail screens' texts, once a frame, by the widget's number: 0 the received list (number, the
   sender's id and name, the unread count and the two rows below), 1 the mail being read, 2 the mail being written (its
   targets, its body and the send row), 3 the targets and the next row, 4 each target's lobby. Long text is cut into
   lines of 0x30 (48) bytes, which is 24 full-width (two-byte) letters, 22 dots apart. The body being written is the
   work's unkF6C. The screen's widget maker (ui_alloc_render_record) sets it up when a mail screen opens.

   Code note, match: the original was built at optimization level 4 for this function (the #pragma lines),
   and its targets' loop starts `k = 0, line = 0` in that order; ours does the same so it rebuilds byte for byte.

   Games: File 2 only.
   Versions: Japanese. */
void func_005CDE80(NetWidget *o) {
    char buf[128];
    s32 k;
    NetF2Work *w = (NetF2Work *)gNetFront;
    NetF2Dialog *d = o->unk10;
    s16 *y;
    s16 *x;
    s32 on;
    s32 n;
    s32 len;
    DrawItem *e;
    s32 i;
    s32 line;

    switch (o->index) {
    case 0:
        /* Widget 0, the received list: "none" when empty; else each mail's number, id and name (the chosen row bigger
           and lit), then the unread count at the top and the two rows below the list. */
        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
        if (w->mailCount == 0) {
            draw_lobby_text(0xDD, 0xA7, 0, *D_005DCDC4[0]);
        } else {
            for (k = 0; k < w->mailCount; k++) {
                if (d->sel == k) {
                    on = 1;
                    ui_draw_set_size(0x12);
                    ui_draw_set_color(0xF);
                } else {
                    on = 0;
                    ui_draw_set_size(0x10);
                    ui_draw_set_color(0);
                }
                sprintf(buf, D_005FD0F0, k + 1);
                y = &f2_D_005EBE00[on][k];
                x = gMailListColumnX[on];
                draw_lobby_text(x[2], *y, 0, buf);
                ui_draw_set_size(0x14);
                ui_draw_set_color(0x15);
                draw_lobby_text(x[0], *y, 0, *D_005DCDE8[0]);
                ui_draw_set_color(0x10);
                draw_lobby_text(x[0] + 0x28, *y, 0, w->line[k].id);
                ui_draw_set_color(0x15);
                draw_lobby_text(gMailListColumnX[on][1], *y, 0, *D_005DCDEC[0]);
                ui_draw_set_color(0xD);
                draw_lobby_text(gMailListColumnX[on][1] + 0x28, *y, 0, w->line[k].name);
            }
        }
        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
        draw_lobby_text(0x1C8, 0x17, 2, *D_005DCE98[0]);
        for (k = 0, n = 0; k < w->mailCount; k++) {
            if (w->line[k].unread != 0) {
                n++;
            }
        }
        sprintf(buf, D_005FD0F8, n);
        draw_lobby_text(0x1FE, 0x17, 2, buf);
        e = D_005DC254[0];
        for (i = 0; i < 2; i++) {
            if (d->sel == i + 8) {
                ui_draw_set_color(0xF);
            } else {
                ui_draw_set_color(0);
            }
            len = strlen(e->ptr);
            draw_lobby_text(0x140 - (s32)((u32)len / 2 * 18) / 2, f2_D_005EBE00[0][i + 8], 0, e->ptr);
            e++;
        }
        break;
    case 1:
        /* Widget 1, the mail being read: the sender's id and name, then up to four lines of text. */
        ui_draw_set_size(0x14);
        ui_draw_set_color(0x15);
        draw_lobby_text(D_005EBDD8[0][0], D_005EBDD8[0][1], 0, *D_005DCDE8[0]);
        ui_draw_set_color(0x10);
        draw_lobby_text(D_005EBDD8[0][0] + 0x28, D_005EBDD8[0][1], 0, w->edit.id);
        ui_draw_set_color(0x15);
        draw_lobby_text(D_005EBDD8[1][0], D_005EBDD8[1][1], 0, *D_005DCDEC[0]);
        ui_draw_set_color(0xD);
        draw_lobby_text(D_005EBDD8[1][0] + 0x28, D_005EBDD8[1][1], 0, w->edit.name);
        ui_draw_set_size(0x14);
        ui_draw_set_color(0);
        len = strlen(w->edit.text);
        for (i = 0; i < 4; i++) {
            memset(buf, 0, sizeof(buf));
            if (len <= 0) {
                break;
            }
            if (len < 0x30) {
                strncpy(buf, &w->edit.text[i * 0x30], len);
            } else {
                strncpy(buf, &w->edit.text[i * 0x30], 0x30);
            }
            len -= 0x30;
            draw_lobby_text(D_005EBDD8[2][0], D_005EBDD8[2][1] + 22.0f * i, 0, buf);
        }
        break;
    case 2:
        /* Widgets 2 and 3: each target's id and name (32 dots apart); widget 2 adds the body and the send row, widget 3
           the next row; the chosen row lit. */
    case 3:
        for (k = 0; k < 3; k++) {
            if (w->target[k].id[0] != 0) {
                ui_draw_set_size(0x14);
                ui_draw_set_color(0x15);
                draw_lobby_text(D_005EBDD8[0][0], D_005EBDD8[0][1] + k * 0x20, 0, *D_005DCDE8[0]);
                ui_draw_set_color(0x10);
                draw_lobby_text(D_005EBDD8[0][0] + 0x28, D_005EBDD8[0][1] + k * 0x20, 0, w->target[k].id);
                ui_draw_set_color(0x15);
                draw_lobby_text(D_005EBDD8[1][0], D_005EBDD8[1][1] + k * 0x20, 0, *D_005DCDEC[0]);
                ui_draw_set_color(0xD);
                strlen(w->target[k].name);
                draw_lobby_text(D_005EBDD8[1][0] + 0x28, D_005EBDD8[1][1] + k * 0x20, 0, w->target[k].name);
            }
        }
        if (o->index == 2) {
            ui_draw_set_size(0x14);
            ui_draw_set_color(0);
            len = strlen(w->unkF6C);
            for (i = 0; i < 4; i++) {
                memset(buf, 0, sizeof(buf));
                if (len <= 0) {
                    break;
                }
                if (len < 0x30) {
                    strncpy(buf, &w->unkF6C[i * 0x30], len);
                } else {
                    strncpy(buf, &w->unkF6C[i * 0x30], 0x30);
                }
                len -= 0x30;
                draw_lobby_text(D_005EBDD8[2][0], D_005EBDD8[2][1] + 22.0f * i, 0, buf);
            }
            sprintf(buf, f2_D_005FD100);
            if (d->sel == 4) {
                ui_draw_set_color(0xF);
            } else {
                ui_draw_set_color(0);
            }
        } else {
            sprintf(buf, D_005FD108);
            if (d->sel == 3) {
                ui_draw_set_color(0xF);
            } else {
                ui_draw_set_color(0);
            }
        }
        ui_draw_set_size(0x12);
        draw_lobby_text(0x124, 0x168, 0, buf);
        break;
    case 4:
        /* Widget 4: for each target found, its id and name, then the name of its lobby below. */
        ui_draw_set_size(0x14);
        ui_draw_set_color(0);
        for (k = 0, line = 0; k < 3; k++) {
            if (w->entry[k].name[0] != 0) {
                ui_draw_set_size(0x12);
                if (w->target[k].name[0] != 0) {
                    sprintf(buf, D_005FD110, w->target[k].id, w->target[k].name);
                } else {
                    sprintf(buf, D_005FD120, w->target[k].id, w->target[k].name);
                }
                draw_lobby_text(D_005EBDD8[2][0], D_005EBDD8[2][1] + 22.0f * line, 0, buf);
                draw_tagged_text_default_font((u8 *)w->entry[k].name, D_005EBDD8[2][0],
                                              D_005EBDD8[2][1] + 22.0f * (line + 1), 0.0f);
                line += 2;
            }
        }
        break;
    }
}
#pragma pop
