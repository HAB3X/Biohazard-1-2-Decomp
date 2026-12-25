/* FILE 2 ONLY | online > lobby > rooms and floors > class_question_f2.c */
/* NETWK.BIN, File 2: the question before entering a floor whose files sit somewhere else. Some plaza floors need the
   game's files from the hard disk (HDD), others from the disc; this asks the player to switch, switches, and shows the
   result.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_f2.h"
#include "keyboard_functions.h"
#include "netwk_f2_screens.h"
#include "netwk_message_boxes.h"
#include "engine_files_and_disc_decls.h"
#include "online_lobby_menus_decls.h"
#include "lobby_friends_and_mail_f2_decls.h"
#include "class_question_f2_decls.h"

/* Asks the player whether to switch where the game reads its files before entering a floor, then switches. The plaza
   list's entry check (PlazaList_CheckEntry) runs it every frame while the question is up: kind 1 switches to the hard
   disk, kind 0 to the disc; kind also picks the question's and the result's wording. Returns 1 when the switch worked
   (enter the floor), -1 when the player said no or the switch failed, 0 while it is still going. Times are frames at 30
   a second.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 FloorEntry_AskQuestion(NetF2Work *w, s32 kind) {
    s32 r = 0;

    /* Step map (w->step4): 0 put the question up; 1 the answer; 2 show the chosen answer for 8 frames, then switch; 3
       wait for the switch; 4 the "switched" message for 3 seconds; 5 and 6 the "could not switch" message, at least 1
       second, then up to 3 more or a button. */
    switch (w->step4) {
    case 0:
        /* Step 0: the question, with the cursor on "no" (1). */
        w->yesNoCursor = 1;
        w->questionUp = 0;
        w->step4++;
        if (kind != 0) {
            create_modal_with_choice_cursor(-0x4A, &w->yesNoCursor);
        } else {
            create_modal_with_choice_cursor(-0x49, &w->yesNoCursor);
        }
        break;
    case 1:
        /* Step 1: left (pad bits 0x40004, the left arrow key 0x50, or Shift+Tab) picks yes; right (0x80008, the right
           arrow key 0x4F, or Tab) picks no. The key numbers are USB keyboard codes. A move plays the cursor sound. */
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
            /* Confirm: yes goes on to the switch; no closes the question and gives up. */
            if (w->yesNoCursor == 0) {
                w->step4++;
                w->questionUp = 1;
                w->countdown = 8;
                w->unk45A = 0;
            } else {
                request_modal_close_by_id_or_all_marker(0x4C);
                r = -1;
            }
            request_bank12_sound_by_event(1);
        } else if (input_cancel_pressed() != 0) {
            /* Cancel gives up. */
            r = -1;
            request_bank12_sound_by_event(2);
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 2:
        /* Step 2: after the 8 frames, close the question and start the switch. */
        if (--w->countdown < 0) {
            w->step4++;
            w->questionUp = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
            begin_resource_root_switch(kind);
        }
        break;
    case 3:
        /* Step 3: 1 still switching; 0 done (music back on, the "switched" message for 90 frames, 3 seconds); -1 failed
           (the "could not switch" message, 30 frames first). */
        switch (service_resource_root_switch()) {
        case 1:
            w->unk98E = 0;
            break;
        case 0:
            w->unk98E = 1;
            start_music_if_idle(3);
            if (kind != 0) {
                create_predefined_modal_text_callback(-0x4C);
            } else {
                create_predefined_modal_text_callback(-0x4D);
            }
            w->step4++;
            w->countdown = 0x5A;
            break;
        case -1:
            w->step4 = 5;
            start_music_if_idle(3);
            create_predefined_modal_text_callback(-0x53);
            w->countdown = 0x1E;
            break;
        }
        break;
    case 4:
        if (--w->countdown < 0) {
            /* Step 4: after the 3 seconds, close the message: enter the floor. */
            r = 1;
            request_modal_close_by_id_or_all_marker(0x4C);
            w->unk45A = r;
        }
        break;
    case 5:
        if (--w->countdown < 0) {
            w->step4++;
            /* Step 5: after the first second, allow up to 90 more frames (3 seconds). */
            w->countdown = 0x5A;
        }
        break;
    case 6:
        /* Step 6: a button (pad bits 0x30) or the end of the 3 seconds closes the message: give up. */
        w->countdown--;
        if (input_pressed(0x30) != 0 || w->countdown < 0) {
            r = -1;
            request_modal_close_by_id_or_all_marker(0x4C);
            w->unk45A = 1;
        }
        break;
    }
    return r;
}
