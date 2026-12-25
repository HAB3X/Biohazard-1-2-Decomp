/* FILE 2 ONLY | online > lobby > friends and mail > add_friend_f2.c */
/* NETWK.BIN, File 2: adding the sender of a message to the friend list, from the message screen (the mailbox).
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_f2.h"
#include "keyboard_functions.h"
#include "netwk_f2_screens.h"
#include "netwk_message_boxes.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "lobby_friends_and_mail_f2_decls.h"
#include "online_lobby_friends_and_mail_decls.h"
#include "add_friend_f2_decls.h"

s32 find_first_name_row(void *, s32, char *);
int strncmp(const char *, const char *, unsigned int);
void Cursor_NavRepeat(u8 *, s32, s32);
s32 FriendList_PutName(void *, char *, char *);

/* Adds the sender of the message the player is reading to their friend list, then saves the list to the memory card.
   Runs every frame while the player uses the mailbox's "add to friends" choice (Mailbox_Run), one step a frame; the
   player sees a yes/no question, then a message box. Always answers -1 (the mailbox goes on). Frames are 30 a second.

   Step map (d->step):
     0     the sender is already listed with the same ID and name: message 5 (the box shown when the sender is already
           a friend), then to step 9.
     1, 2  ask yes or no (the yes/no question box, number 0x20, the cursor on "no"), and wait 16 frames (about half a
           second).
     3     the player moves the cursor; confirm goes on, cancel closes the box and ends.
     4     after 8 frames: "yes" goes on; "no" ends.
     5     after 16 frames, put the sender in a free row of the spare list (tmp_friend_data); a full list: message 0x16
           (the box shown when the friend list is full), then to step 9.
     6     copy the spare list into the block saved to the card (CNFile).
     7     save it (SaveNetFile_ForLobby, one step a frame). Saved: the spare list becomes the list in use and it ends.
           Not saved: the spare list is set back from the list in use (the new friend is dropped) and step 8 follows.
     8     message 0x15 (the box shown when the save failed).
     9     after the message's 136 frames (about 4.5 seconds), close it.
     10    after 16 more frames, end.
   Each end sets d->state 2 (done); the ends after step 6 also set the work's byte unk45A to 1 (what reads it is not
   yet worked out).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Mailbox_StepAddSenderToFriends(NetF2Work *w, NetF2Dialog *d) {
    s32 i;
    s32 r;

    switch (d->step) {
    case 0:
        /* Already a friend under the same ID and name: say so. */
        d->step++;
        i = find_first_name_row(tmp_friend_data, 0x32, w->edit.id);
        if (i != -1 && strncmp(tmp_friend_data[i].name, w->edit.name, 0x10) == 0) {
            d->step = 9;
            d->timer = 0x88;
            create_predefined_modal_text_callback(5);
        }
        break;
    case 1:
        /* Ask yes or no, with the cursor on "no". */
        d->step++;
        w->yesNoCursor = 1;
        d->timer = 0x10;
        create_modal_with_choice_cursor(0x20, &w->yesNoCursor);
        break;
    case 2:
        d->timer--;
        if (d->timer == 0) {
            d->step++;
        }
        break;
    case 3:
        /* The player answers. */
        Cursor_NavRepeat((u8 *)&w->yesNoCursor, 1, 3);
        if (input_confirm_pressed() != 0) {
            d->step++;
            w->questionUp = 1;
            d->timer = 8;
            request_bank12_sound_by_event(1);
        } else if (input_cancel_pressed() != 0) {
            d->state = 2;
            d->step = 0;
            request_bank12_sound_by_event(2);
            request_modal_close_by_id_or_all_marker(0x20);
        }
        break;
    case 4:
        /* The box closes after 8 frames; "yes" (cursor 0) goes on. */
        d->timer--;
        if (d->timer < 0) {
            request_modal_close_by_id_or_all_marker(0x20);
            if (w->yesNoCursor == 0) {
                d->step++;
                d->timer = 0x10;
            } else {
                d->state = 2;
                d->step = 0;
            }
        }
        break;
    case 5:
        /* Put the sender in the spare list; a full list gets its own message. */
        if (--d->timer <= 0) {
            d->step++;
            if (FriendList_PutName(tmp_friend_data, w->edit.id, w->edit.name) == -1) {
                d->step = 9;
                d->timer = 0x88;
                create_predefined_modal_text_callback(0x16);
            }
        }
        break;
    case 6:
        /* Copy the spare list into the block saved to the memory card. */
        d->step++;
        d->sub = 0;
        copy_temp_friends_to_cnfile();
        break;
    case 7:
        /* Save, a step a frame, until the save answers. */
        switch (d->sub) {
        case 0:
            r = SaveNetFile_ForLobby();
            if (r != 0) {
                if (r < 0) {
                    FriendData_CopyToTemp();
                    d->sub = 1;
                } else {
                    restore_friends_from_temp();
                    d->sub = 2;
                }
            }
            break;
        case 1:
            d->step = 8;
            d->sub = 0;
            w->unk45A = 1;
            FriendMarks_Update(tmp_friend_data);
            break;
        case 2:
            d->state = 2;
            d->step = 0;
            d->sub = 0;
            w->unk45A = 1;
            FriendMarks_Update(tmp_friend_data);
            break;
        }
        break;
    case 8:
        /* The save failed: show message 0x15 (the save-failed box). */
        d->step++;
        d->timer = 0x88;
        create_predefined_modal_text_callback(0x15);
        break;
    case 9:
        /* Close the message after its time. */
        if (--d->timer <= 0) {
            d->step++;
            d->sub = 0;
            d->timer = 0x10;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 10:
        if (--d->timer <= 0) {
            d->state = 2;
            d->step = 0;
            d->sub = 0;
            w->unk45A = 1;
        }
        break;
    }
    return -1;
}
