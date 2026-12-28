/* FILE 2 ONLY | online > lobby > accounts and records > name_entry_f2.c */
/* NETWK.BIN, File 2: four question steps of the lobby's mail screens: blocking a mail's sender, the "send this mail?"
   question and the sending to each recipient, and removing a recipient. Each step function runs every frame (60 a
   second on these screens) while its question is up, moving through numbered steps (d->step); timers count frames.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_f2.h"
#include "collection_f2.h"
#include "keyboard_functions.h"
#include "netwk_f2_screens.h"
#include "netwk_message_boxes.h"
#include "sce.h"
#include "online_lobby_decls.h"
#include "online_lobby_menus_decls.h"
#include "lobby_friends_and_mail_f2_decls.h"
#include "name_entry_f2_decls.h"

s32 find_first_name_row(u8 *, s32, char *);
void Mail_RequestSendF2(char *, char *, void *);
s32 send_mail_to_targets(NetF2Work *w, NetF2Dialog *d);

/* The mailbox's "refuse mail from this sender?" question. On yes it adds the sender's id to the refused list
   (D_008B5440, room for 30 names), whose mail is then dropped, and says so; it says so instead when the name is already
   there, or says that the list is full. Each closing message stays about 10.5 seconds (316 frames at 30 a second) and
   can be closed early after about 4.5. Runs every frame while the question is up; answers -1 (the screen goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Mailbox_StepBlockSender(NetF2Work *w, NetF2Dialog *d) {
    s8 *u = (s8 *)w + NF2(0x8F8);        /* u[0xB]: this question's yes/no cursor (0 yes, 1 no) */

    switch (d->step) {
    case 0:
        /* Step 0: already refused: skip to the closing message (316 frames, about 10.5 seconds at 30 a second). */
        d->step++;
        if (find_first_name_row(D_008B5440, 0x1E, w->edit.id) != -1) {
            d->step = 7;
            d->timer = 0x13C;
            create_predefined_modal_text_callback(5);
        }
        break;
    case 1:
        /* Step 1: open the yes/no box with the cursor on "no", and wait 16 frames (about half a second). */
        d->step++;
        u[0xB] = 1;
        d->timer = 0x10;
        create_modal_with_choice_cursor(0x5D, &u[0xB]);
        break;
    case 2:
        d->timer--;
        if (d->timer < 0) {
            d->step++;
        }
        break;
    case 3:
        /* Step 3: left or right moves the cursor; confirm takes the answer, cancel goes back to the mailbox. */
        Cursor_NavRepeat(&u[0xB], 1, 3);
        if (input_confirm_pressed() != 0) {
            w->questionUp = 1;
            d->step++;
            d->timer = 8;
            request_bank12_sound_by_event(1);
        } else if (input_cancel_pressed() != 0) {
            request_bank12_sound_by_event(2);
            d->state = 2;
            d->step = 0;
            request_modal_close_by_id_or_all_marker(0x5D);
        }
        break;
    case 4:
        /* Step 4: after 8 frames, on yes add the name (step 6 when the list is full); on no go back. */
        d->timer--;
        if (d->timer < 0) {
            if (u[0xB] == 0) {
                d->step = 5;
                d->timer = 6;
                request_modal_close_by_id_or_all_marker(0x5D);
                if (add_name_to_first_free_slot(D_008B5440, w->edit.id) != 0) {
                    d->step = 6;
                }
            } else {
                d->state = 2;
                d->step = 0;
                request_modal_close_by_id_or_all_marker(0x5D);
            }
        }
        break;
    case 5:
        /* Step 5: "refused" message. */
        d->timer--;
        if (d->timer == 0) {
            d->step = 7;
            d->timer = 0x13C;
            create_predefined_modal_text_callback(0x5E);
        }
        break;
    case 6:
        /* Step 6: "the list is full" message. */
        d->timer--;
        if (d->timer == 0) {
            d->step++;
            d->timer = 0x13C;
            create_predefined_modal_text_callback(0x63);
        }
        break;
    case 7:
        /* Step 7: the message stays 316 frames (about 10.5 seconds); after the first 136 frames (about 4.5 seconds) the
           action button (0x20) or the 0x10 button closes it early. */
        d->timer--;
        if (d->timer < 0 || (d->timer < 0xB4 && input_pressed(0x30) != 0)) {
            d->state = 2;
            d->step = 0;
            d->timer = 1;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    }
    return -1;
}

/* The write-mail screen's "send this mail?" question (the game's ready-made message -122, -0x7A); on yes it shows
   "sending" (message 92, 0x5C) and sends the mail (send_mail_to_targets). Left on the pad or the USB keyboard's left
   arrow or Shift+Tab picks yes; right, the right arrow or Tab picks no (the code tests the pad's left and right bits,
   0x40004 and 0x80008, and the keyboard's key codes 0x50 and 0x4F). Runs every frame while the question is up; answers
   0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 WriteMail_StepConfirmSend(NetF2Work *w, NetF2Dialog *d) {
    switch (d->step) {
    case 0:
        /* Step 0: open the yes/no box with the cursor on "no"; wait 16 frames. */
        d->step++;
        w->yesNoCursor = 1;
        w->questionUp = 0;
        d->timer = 0x10;
        create_modal_with_choice_cursor(-0x7A, &w->yesNoCursor);
        break;
    case 1:
        if (--d->timer <= 0) {
            d->step++;
        }
        break;
    case 2:
        /* Step 2: move the cursor with a tick sound when it moves; confirm or cancel ends the question. */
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
            d->step++;
            w->questionUp = 1;
            d->timer = 8;
            request_bank12_sound_by_event(1);
        } else if (input_cancel_pressed() != 0) {
            d->state = 1;
            d->step = 0;
            request_bank12_sound_by_event(2);
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 3:
        /* Step 3: an 8-frame pause, then close the box. */
        if (--d->timer < 0) {
            d->step++;
            w->questionUp = 0;
            d->timer = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 4:
        /* Step 4: no goes back to the mail; yes shows "sending". */
        if (--d->timer < 0) {
            if (w->yesNoCursor != 0) {
                d->state = 1;
                d->step = 0;
                d->sub = 0;
            } else {
                d->step++;
                d->sub = 0;
                d->unk6 = 0;
                d->timer = 0x10;
                create_predefined_modal_text_callback(0x5C);
            }
        }
        break;
    case 5:
        /* Step 5: send until every recipient is done. */
        if (send_mail_to_targets(w, d) != 0) {
            d->state = 1;
            d->step = 0;
            d->sub = 0;
        }
        break;
    }
    return 0;
}

/* Sends the written mail to each of the three recipients that has an id, one after another, waiting for the server's
   answer each time; then shows the result text (the opening text D_005FD170, then each recipient's line, then the
   closing text D_005FD190: the words themselves are in the data, not read yet) until the action button (0x20) or the
   0x10 button closes it. The screen's notes hold the replies (unk13F0, unk1044, unkF6C: not named yet).
   WriteMail_StepConfirmSend runs it every frame of its last step; answers 1 when it has finished, else 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 send_mail_to_targets(NetF2Work *w, NetF2Dialog *d) {
    switch (d->sub) {
    case 0:
        /* Part 0: after the wait, start at the first recipient with the message's opening text. */
        if (--d->timer < 0) {
            d->sub++;
            w->unk13F0 = 0;
            d->unk6 = 0;
            memset(w->message, 0, sizeof(w->message));
            strcpy(w->message, D_005FD170);
        }
        break;
    case 1:
        /* Part 1: the next recipient with an id gets the mail; after the third, close the "sending" box. */
        w->unk1044 = 0;
        for (;;) {
            if (w->unk13F0 > 2) {
                d->sub = 3;
                d->timer = 6;
                request_modal_close_by_id_or_all_marker(0x4C);
                return 0;
            }
            if (NETF2_TARGET_KEY(w->target[w->unk13F0])[0] == 0) {
                w->unk13F0++;
                continue;
            }
            d->sub = 2;
            start_request_timeout();
            w->request = 0x1D;
            Mail_RequestSendF2(NETF2_TARGET_KEY(w->target[w->unk13F0]), w->unkF6C, WriteMail_TakeSendAnswer);
            break;
        }
        break;
    case 2:
        /* Part 2: wait for the server's answer (WriteMail_TakeSendAnswer sets unk1044), then the next one. */
        if (w->unk1044 != 0) {
            w->unk13F0++;
            d->unk6++;
            d->sub = 1;
        }
        break;
    case 3:
        /* Part 3: show the result text for 76 frames (about 2.5 seconds at 30 a second). */
        if (--d->timer < 0) {
            d->sub++;
            d->timer = 0x4C;
            strcat(w->message, D_005FD190);
            create_modal_for_tagged_text(0xE, w->message);
        }
        break;
    case 4:
        if (--d->timer < 0) {
            d->sub++;
            d->timer = 0;
        }
        break;
    case 5:
        /* Part 5: wait for a button, then close it. */
        if (input_pressed(0x30) != 0) {
            d->sub++;
            d->timer = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 6:
        if (--d->timer < 0) {
            return 1;
        }
        break;
    }
    return 0;
}

/* The write-mail screen's "remove this recipient?" question (the game's ready-made message -120, -0x78); on yes it
   empties the chosen recipient. The cursor moves left and right the same way as in the "send this mail?" question: left
   (pad, left arrow or Shift+Tab) yes, right (pad, right arrow or Tab) no. Runs every frame while the question is up;
   answers 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 WriteMail_StepConfirmRemoveRecipient(NetF2Work *w, NetF2Dialog *d) {
    switch (d->step) {
    case 0:
        /* Step 0: open the yes/no box with the cursor on "no"; wait 16 frames. */
        d->step++;
        w->yesNoCursor = 1;
        w->questionUp = 0;
        d->timer = 0x10;
        create_modal_with_choice_cursor(-0x78, &w->yesNoCursor);
        break;
    case 1:
        if (--d->timer <= 0) {
            d->step++;
        }
        break;
    case 2:
        /* Step 2: move the cursor with a tick sound when it moves; confirm or cancel ends the question. */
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
            d->step++;
            w->questionUp = 1;
            d->timer = 8;
            request_bank12_sound_by_event(1);
        } else if (input_cancel_pressed() != 0) {
            d->state = 1;
            d->step = 0;
            request_bank12_sound_by_event(2);
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 3:
        /* Step 3: an 8-frame pause, then close the box. */
        if (--d->timer < 0) {
            d->step++;
            w->questionUp = 0;
            d->timer = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 4:
        /* Step 4: no goes back to the mail; yes goes on. */
        if (--d->timer < 0) {
            if (w->yesNoCursor != 0) {
                d->state = 1;
                d->step = 0;
                d->sub = 0;
            } else {
                d->step++;
                d->sub = 0;
                d->unk6 = 0;
                d->timer = 0x10;
            }
        }
        break;
    case 5:
        /* Step 5: empty the recipient and go back to the mail. */
        memset(&w->target[d->sel], 0, sizeof(NetF2Target));
        d->state = 1;
        d->step = 0;
        d->sub = 0;
        break;
    }
    return 0;
}
