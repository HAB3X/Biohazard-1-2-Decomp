/* FILE 2 ONLY | online > lobby > friends and mail > write_mail_f2.c */
/* NETWK.BIN, File 2: writing a mail in the lobby. Its menu has three recipients ("to" lines), the text and send. A
   recipient is picked from the friend list or typed by id; the text is typed on the software keyboard (the on-screen
   keyboard); sending adds a "sent" or "failed" line to the result message. Words: a "widget" is one thing drawn on the
   screen with its own small task (NetWidget), run every frame. Buttons: input_pressed(0x20) is confirm, 0x10 cancel.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "capcom/lbnet_proto.h"
#include "netwk_f2_mail.h"
#include "online_lobby_menus_decls.h"
#include "cri/stdio_2.h"
#include "write_mail_f2_externs.h"
s32 spawn_menu_widgets_from_table(s32, s32, void *, s8);

s32 WriteMail_Step(u8 *w, s32 unk);
s32 WriteMail_StepSetup(s32 unused, u8 *step);
s32 WriteMail_StepMenu(NetF2Work *w, NetF2Dialog *d);
s32 WriteMail_StepConfirmSend(u8 *w, u8 *step);
s32 WriteMail_TypeText(NetF2Work *w, NetF2Dialog *d);
s32 MessageTargets_TakeName(u8 *w, u8 *step);
s32 WriteMail_StepConfirmRemoveRecipient(u8 *w, u8 *step);
s32 cursor_nav_byte(void *, s32, s32);
NetWidget *allocate_first_free_overlay_callback(void);
s32 FriendList_StepQuestion(NetF2Work *w, NetF2Dialog *d, NetF2Target *to);
s32 Recipient_PickFriend(NetF2Work *w, NetF2Dialog *d, NetF2Target *to);
s32 Recipient_TypeId(NetF2Work *w, NetF2Dialog *d, NetF2Target *to);
s32 Recipient_StepOpenFriendList();
s32 FriendRows_Build(void *, s32);


/* Runs write mail inside the mailbox's dialog, a frame at a time; when it ends, the mailbox goes back to its first
   state. Always answers -1. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 WriteMail_RunInDialog(NetF2Work *w, NetF2Dialog *d) {
    if (WriteMail_Step((u8 *)w, 0) != 0) {
        d->state = 0;
        d->step = 0;
    }
    return -1;
}

/* Puts write mail back to its first step (its 0x18-byte state), so it builds its screen again. Name: worked out from
   what it does.
   Runs when the player chooses to write a mail from the mailbox or the friend page.
   Games: File 2 only.
   Versions: Japanese. */
void WriteMail_Open(void) {
    memset(D_005FE670, 0, 0x18);
}

#pragma push
#pragma opt_propagation off /* match: keeps the step pointer in a register */
/* Runs the write mail screen, a frame at a time, by its step: 0 set up, 1 the menu, 2 confirm the send, 3 type the
   text, 4 a recipient, 5 confirm the removal of a recipient. Out: the step's answer (1 when the screen closes). Name:
   worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 WriteMail_Step(u8 *w, s32 unk) {
    u8 *step = D_005FE670;
    s32 r = 0;

    switch (step[0]) {
    case 0:
        r = WriteMail_StepSetup((s32)w, (u8 *)step);
        break;
    case 1:
        r = WriteMail_StepMenu((NetF2Work *)w, (NetF2Dialog *)step);
        break;
    case 2:
        r = WriteMail_StepConfirmSend(w, step);
        break;
    case 3:
        r = WriteMail_TypeText((NetF2Work *)w, (NetF2Dialog *)step);
        break;
    case 4:
        r = MessageTargets_TakeName(w, step);
        break;
    case 5:
        r = WriteMail_StepConfirmRemoveRecipient(w, step);
        break;
    }
    return r;
}

#pragma pop

/* The write mail menu: rows 0 to 2 are the recipients, 3 the text, 4 send (refused with the error sound when there is
   no recipient); cancel leaves (answer 1). Button 0x200 (not yet tied to a named button) on a filled recipient asks
   whether to remove it. Confirm is CTRL_CONFIRM (0x20) and cancel CTRL_MENU_CANCEL (0x10). Runs every frame while the
   menu is up. Out: 1 when the player leaves, else 0. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 WriteMail_StepMenu(NetF2Work *w, NetF2Dialog *d) {
    if (cursor_nav_byte(&d->sel, 4, 2) == 0) {
        if (input_pressed(PAD_OK) != 0) {
            switch (d->sel) {
            case 0:
                /* A recipient: open its choice with the current id and name. */
            case 1:
            case 2:
                d->state = 4;
                d->step = 0;
                MsgTarget_Reset(w);
                request_bank12_sound_by_event(1);
                strcpy(D_006AE3E1, w->target[d->sel].id);
                strcpy(D_006AE3E9, w->target[d->sel].name);
                break;
            case 3:
                /* The text: open the keyboard. */
                d->state = 3;
                request_bank12_sound_by_event(1);
                break;
            case 4:
                /* Send, when there is a recipient. */
                if (MsgTarget_AnySet(w) == 0) {
                    request_bank12_sound_by_event(5);
                } else {
                    d->state++;
                    d->step = 0;
                    request_bank12_sound_by_event(1);
                }
                break;
            }
        } else if (input_pressed(PAD_BACK) != 0) {
            request_bank12_sound_by_event(2);
            return 1;
        } else if (input_pressed(PAD_THIRD) != 0) {
            switch (d->sel) {
            case 0:
            case 1:
            case 2:
                if (NETF2_TARGET_KEY(w->target[d->sel])[0] != 0) {
                    d->state = 5;
                    d->step = 0;
                    request_bank12_sound_by_event(1);
                }
                break;
            }
        }
    }
    return 0;
}

/* Types the mail's text on the software keyboard (up to 0x60, 96, letters), placed at x 76, y 280 (screen dots): step 0
   opens it, step 1 follows it until the player finishes or cancels, then goes back to the menu. Always answers 0. Name:
   worked out from what it does.
   Runs every frame while the player types the mail.
   Games: File 2 only.
   Versions: Japanese. */
s32 WriteMail_TypeText(NetF2Work *w, NetF2Dialog *d) {
    switch (d->step) {
    case 0:
        SoftKeyboard_pos_set(76.0f, 0x118);
        SoftKeyboard_set(0, 0, 0x60, w->unkF6C);
        d->step++;
        break;
    case 1:
        switch ((s8)SoftKeyboard_move(w->unkF6C, gNetPad[0], gNetPadPressed[0] | gNetPadRepeat[0])) {
        case 0:
            break;
        case 1:
        case -1:
            d->state = 1;
            d->step = 0;
            d->sub = 0;
            gNetMenuPartsClose[0] = 1;
            SoftKeyboard_exit();
            request_bank12_sound_by_event(1);
            break;
        }
        break;
    }
    return 0;
}

/* Takes the server's answer to sending the mail (request 0x1D) and adds a line to the result message: the recipient's
   id and name with "sent" on success (result 2), or with the server's own message (its tags taken out) on failure
   (result 1). Name: worked out from what it does.
   Runs when the server answers, once for each recipient.
   Games: File 2 only.
   Versions: Japanese. */
void WriteMail_TakeSendAnswer(NetResult res) {
    char line[128];
    char msg[128];
    char text[128];
    s32 n;

    if ((s8)gNetFront.unk0 != 6 && gNetFront.request == 0x1D) {
        gNetFront.request = 0;
        if (res.val == 0) {
            n = gNetFront.unk13F0;
            if (gNetFront.target[n].name[0] != 0) {
                sprintf(line, f2_D_005FD1E0, gNetFront.target[n].id,
                        gNetFront.target[n].name);
            } else {
                sprintf(line, D_005FD1F8, gNetFront.target[n].id, *D_005DCDC8[0]);
            }
            gNetFront.unk1044 = 2;
            strcat(line, *D_005DCEDC[0]);
        } else {
            n = gNetFront.unk13F0;
            if (gNetFront.target[n].name[0] != 0) {
                sprintf(line, f2_D_005FD1E0, gNetFront.target[n].id,
                        gNetFront.target[n].name, *D_005DCDC8[0]);
            } else {
                sprintf(line, D_005FD1F8, gNetFront.target[n].id, *D_005DCDC8[0]);
            }
            gNetFront.unk1044 = 1;
            cnLBS_Get_ServerMessage(msg);
            memset(text, 0, 0x40);
            Message_StripTags(msg, text);
            strcat(line, text);
        }
        strcat(line, D_005FD208);
        strcat(gNetFront.message, line);
    }
}

/* Builds the write mail screen's widgets from table kind of the screen's table of parts D_0024AB08 (each with its
   picture, task and place), then
   the room header and the black backdrop. Name: worked out from what it does.
   Runs when the write mail screen opens or a recipient is filled.
   Games: File 2 only.
   Versions: Japanese. */
void List_BuildOwnedRows(u8 *owner, s8 kind) {
    WidgetDef *d;
    NetWidget *o;

    clear_overlay_callback_pool();
    for (d = D_0024AB08[kind]; d->kind >= 0; d++) {
        o = allocate_first_free_overlay_callback();
        if (o == 0) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = d->kind;
        o->task = d->fn;
        o->index = d->chan;
        o->unk10 = owner;
        o->x = D_005EBEF0[d->pos].x;
        o->y = D_005EBEF0[d->pos].y;
    }
    spawn_room_header_widget(0xD);
    enable_special_black_overlay_pass();
}

/* Widget task: the two button hints at the bottom of the write mail screen (y 408, size 18). Runs every frame while the
   screen is up. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Footer_DrawMessages(NetWidget *w) {
    switch (w->step) {
    case 0:
        /* Step 0: place it, then go straight on to step 1. */
        w->x = 0x128;
        w->y = 0x195;
        w->drawn = 1;
        w->unk34 = -0x1A;
    case 1:
        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
        draw_lobby_text(0x3E, 0x198, 2, *D_005DCEE4[0]);
        draw_lobby_text(0x140, 0x198, 2, *D_005DCEE8[0]);
        break;
    }
}

/* Answers 1 when any of the three recipients has an id, else 0. Name: worked out from what it does.
   Called every frame of the write mail and user search menus.
   Games: File 2 only.
   Versions: Japanese. */
s32 MsgTarget_AnySet(NetF2Work *w) {
    s32 found = 0;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (NETF2_TARGET_KEY(w->target[i])[0] != 0) {
            found = 1;
        }
    }
    return found;
}

/* Puts the choice of a recipient (Recipient_Pick) back to its first part and clears the recipient being chosen. Name:
   worked out from what it does.
   Called when the player starts choosing a recipient.
   Games: File 2 only.
   Versions: Japanese. */
void MsgTarget_Reset(void) {
    memset(gRecipientDialog, 0, 0x18);
    memset(gMsgTarget, 0, 0x1D);
}

#pragma push
#pragma opt_propagation off /* match: keeps the step pointer in a register */
/* Fills one recipient, a frame at a time: first the question "from the friend list?", then the friend list or typing
   the id. Out: the part's answer (1 when done). Name: worked out from what it does.
   Runs every frame while the player chooses a recipient.
   Games: File 2 only.
   Versions: Japanese. */
s32 Recipient_Pick(NetF2Work *w, NetF2Target *to) {
    NetF2Dialog *d = (NetF2Dialog *)gRecipientDialog;
    s32 r = 0;

    switch (d->state) {
    case 0:
        r = FriendList_StepQuestion(w, d, to);
        break;
    case 1:
        r = Recipient_PickFriend(w, d, to);
        break;
    case 2:
        r = Recipient_TypeId(w, d, to);
        break;
    }
    return r;
}

#pragma pop

/* Picks the recipient from the friend list: step 0 builds the list, step 1 runs the picker. Out: 1 when the picker is
   done, else 0. Runs every frame while the player picks a recipient from the friend list (Recipient_Pick). Name:
   worked out from what it does.

   @bug: r is not set when the step is neither 0 nor 1.

   Games: File 2 only.
   Versions: Japanese. */
s32 Recipient_PickFriend(NetF2Work *w, NetF2Dialog *d, NetF2Target *to) {
    s32 r;

    switch (d->step) {
    case 0:
        r = Recipient_StepOpenFriendList(w, d, to);
        break;
    case 1:
        r = FriendPicker_Step(w, d, to);
        break;
    }
    return r != 0;
}

/* Builds the friend list's rows and widgets for picking, with the cursor at the top, and starts the friends' checks.
   Always answers 0. Name: worked out from what it does.
   Runs when the player chooses to pick a recipient from the friend list.
   Games: File 2 only.
   Versions: Japanese. */
s32 Recipient_StepOpenFriendList(NetF2Work *work, NetF2Dialog *d) {
    clear_overlay_callback_pool();
    FriendRows_Build(d, 1);
    d->step++;
    d->sel = 0;
    d->top = 0;
    spawn_menu_widgets_from_table(0x23, 0, d, d->count);
    FriendCheck_Reset();
    return 0;
}

/* Types the recipient's id: step 0 opens the software keyboard, step 1 follows it. Out: 1 when the keyboard closes,
   else 0. Name: worked out from what it does.
   Runs every frame while the player types a recipient's id.
   Games: File 2 only.
   Versions: Japanese. */
s32 Recipient_TypeId(NetF2Work *w, NetF2Dialog *d, NetF2Target *to) {
    switch (d->step) {
    case 0:
        return MsgTarget_OpenKeyboard(w, d, to);
    case 1:
        return MsgTarget_StepNameEntry(w, d, to);
    }
    return 0;
}

/* Opens the software keyboard (at x 76, y 280 in screen dots) on a recipient's id (6 letters) and goes on a step.
   Always answers 0.
   Runs for one frame when the player chooses to type an id.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 MsgTarget_OpenKeyboard(NetF2Work *w, NetF2Dialog *d, NetF2Target *to) {
    d->step++;
    d->sub = 0;
    SoftKeyboard_pos_set(76.0f, 0x118);
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
    SoftKeyboard_set(1, 0, 0xF, to->name);
#else
    SoftKeyboard_set(1, 6, 6, to->id);
#endif
    return 0;
}

/* Takes the friend or mail sender chosen (w->edit) as the first recipient and opens write mail when the friends page's
   menu cursor (dlg->unkE) is on its first entry, or the user search when it is on the second; the other two
   recipients are cleared. Always answers -1. Name: worked out from what it does.
   Runs when the player chooses "write mail" on a friend or a mail's sender (FriendPage_Run).
   Games: File 2 only.
   Versions: Japanese. */
s32 MsgTarget_TakeFriend(NetF2Work *work, NetF2Dialog *dlg) {
    work->unk443 = 1;
#if defined(NETFRONT_REGIONAL)
    /* the US and PAL discs have no mail: always the player search */
    dlg->state = 5;
    dlg->step = 0;
    UserSearch_Open();
    strncpy(work->target[0].id, work->edit.id, NETF2_ID_LEN);
    strncpy(work->target[0].name, work->edit.name, 0x10);
#else
    if (*(s16 *)dlg->unkE == 0) {
        dlg->state = 6;
        dlg->step = 0;
        WriteMail_Open();
        strncpy(work->target[0].id, work->edit.id, 8);
        strncpy(work->target[0].name, work->edit.name, 0x10);
    } else {
        dlg->state = 5;
        dlg->step = 0;
        UserSearch_Open();
        strncpy(work->target[0].id, work->edit.id, 8);
        strncpy(work->target[0].name, work->edit.name, 0x10);
    }
#endif
    memset(&work->target[1], 0, 0x1D);
    memset(&work->target[2], 0, 0x1D);
    return -1;
}

/* The same as WriteMail_RunInDialog, for the message screens' dialog (message_dialogs_f2.c). Name: worked out from what
   it does.
   Runs every frame while write mail is open from the friend page.
   Games: File 2 only.
   Versions: Japanese. */
s32 WriteMail_RunThenRestart(u8 *w, NetF2Dialog *d) {
    if (WriteMail_Step(w, 0) != 0) {
        d->state = 0;
        d->step = 0;
    }
    return -1;
}

/* Write mail's first step: clears the widgets and builds the screen (table 0), then goes on to the menu. Always answers
   0. Name: worked out from what it does.
   Runs for one frame when write mail opens.
   Games: File 2 only.
   Versions: Japanese. */
s32 WriteMail_StepSetup(s32 unused, u8 *step) {
    *step += 1;
    clear_overlay_callback_pool();
    List_BuildOwnedRows(step, 0);
    ui_alloc_render_record((s32)step, 2);
    return 0;
}

/* Texts this file uses. */
char D_005FD1F8[] = "\201yID:%s\201z<BR>";   /* 【ID:%s】<BR>: the ID in brackets */
char D_005FD208[] = "<BR><BR>";
