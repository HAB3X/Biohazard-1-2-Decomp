/* FILE 2 ONLY | online > lobby > friends and mail > message_targets_f2.c */
/* NETWK.BIN, File 2: the message target dialogs: the name entry's result, the friend picker and its frame. */
#include "common.h"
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

/* Steps the friend picker of the message screen. While a friend's place is being asked for, only that is stepped;
   otherwise the first shown row whose answer has run out starts one. Confirm takes the chosen friend as the target,
   cancel leaves (returns 1), and another button goes to the dialog's part 3 (not traced).
   File 2 only. */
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
            if (f2_D_006AE420[d->top + i].frames <= 0) {
                FriendCheck_SetNext(&tmp_friend_data[d->top + i], (s8)(d->top + i));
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
    if (d->count != 0 && input_pressed(0x20) != 0) {
        d->state++;
        d->step = 0;
        request_bank12_sound_by_event(1);
        strncpy(w->edit.text + 1, tmp_friend_data[d->top + d->sel].id, 8);
        strncpy(w->edit.text + 9, tmp_friend_data[d->top + d->sel].name, 0x10);
    } else if (input_pressed(0x10) != 0) {
        request_bank12_sound_by_event(2);
        return 1;
    } else if (d->count != 0 && input_pressed(0x200) != 0) {
        d->state = 3;
        d->step = 0;
        d->sub = 0;
        request_bank12_sound_by_event(1);
    }
    return -1;
}

/* Takes the name entry's result: updates the friend names of the targets, or fills the chosen one.
   File 2 only. */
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

/* Widget task: places the frame on the chosen line of the dialog; the fourth line has a different, faint frame.
   File 2 only. */
void MsgDialog_DrawLineFrame(NetWidget *w) {
    NetF2Dialog *d = w->unk10;

    if (w->step == 0) {
        w->step++;
        if (w->unk3 != 0 && d->sel != 3) {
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
    if (w->unk3 != 0) {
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

/* Takes the name entry's result for the user search's ids, as MessageTargets_TakeName does for the message screen.
   File 2 only. */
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

/* Steps the yes or no question about the picked target's lobby, by pad or USB keyboard; yes waits 8 frames and
   shows its message.
   File 2 only. */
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
