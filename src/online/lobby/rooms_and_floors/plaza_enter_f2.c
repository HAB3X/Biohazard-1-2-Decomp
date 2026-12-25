/* FILE 2 ONLY | online > lobby > rooms and floors > plaza_enter_f2.c */
/* NETWK.BIN, File 2: choosing an area (a plaza) from the plaza list and entering it, with the checks on who may enter.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_f2.h"
#include "options.h"
#include "keyboard_functions.h"
#include "netwk_message_boxes.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "plaza_enter_f2_decls.h"

s32 PlazaList_CheckEntry(NetF2Work *w, s32 n);

/* The plaza list's choosing step, run every frame while the list is up: the player moves the cursor over the ten areas
   (two columns of five) and picks one; after the entry checks the game asks the server to enter it and shows the
   server's message. PlazaList_Step runs it.

   Step map (w->step2): 0 fade in and build the screen; 1 wait 10 frames; 2 move the cursor, confirm picks; 3 the entry
   checks; 4 ask to enter; 5 wait for the answer; 6 show the server's message; 7 wait for a button, then back to step 2.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void PlazaList_StepChoose(NetF2Work *w) {
    switch (w->step2) {
    case 0:
        /* Step 0: fade the screen in over 10 frames and make its widgets. */
        fade_screen_in(0, 0xA);
        w->step2++;
        w->countdown = 0xA;
        PlazaList_Build();
        break;
    case 1:
        /* Step 1: wait the 10 frames. */
        if (--w->countdown < 0) {
            w->step2++;
            w->countdown = 0;
            w->unk45A = 1;
        }
        break;
    case 2:
        /* Step 2: left and right jump between the columns, up and down move in a column (wrapping round); confirm
           picks. */
        w->unk98A = 1;
        if (input_pressed(0x40004) != 0) {
            if (w->menuCursor > 4) {
                w->menuCursor -= 5;
                request_bank12_sound_by_event(9);
            }
        } else if (input_pressed(0x80008) != 0) {
            if (w->menuCursor < 5) {
                w->menuCursor += 5;
                request_bank12_sound_by_event(9);
            }
        } else if (input_pressed(0x10001) != 0) {
            w->menuCursor--;
            if (w->menuCursor < 0) {
                w->menuCursor = 4;
            } else if (w->menuCursor == 4) {
                w->menuCursor = 9;
            }
            request_bank12_sound_by_event(9);
        } else if (input_pressed(0x20002) != 0) {
            w->menuCursor++;
            if (w->menuCursor == 5) {
                w->menuCursor = 0;
            } else if (w->menuCursor == 0xA) {
                w->menuCursor = 5;
            }
            request_bank12_sound_by_event(9);
        } else if (input_pressed(0x20) != 0) {
            w->step2++;
            w->unk98A = 0;
        }
        break;
    case 3:
        /* Step 3: the entry checks: 1 may enter (a sound, on to step 4), -1 refused (a buzz, back to step 2), 0 still
           asking. */
        w->unk98A = 0;
        switch (PlazaList_CheckEntry(w, w->menuCursor)) {
        case 0:
            break;
        case 1:
            w->step2++;
            w->step3 = 0;
            w->step4 = 0;
            request_bank12_sound_by_event(1);
            break;
        case -1:
            w->step2 = 2;
            w->step3 = 0;
            w->step4 = 0;
            request_bank12_sound_by_event(5);
            break;
        }
        break;
    case 4:
        /* Step 4: ask the server to enter the area (request 1). */
        start_request_timeout();
        w->request = 1;
        cnLBS_PlazaEntry(cnLbc_CheckInFloorOrder(0), PlazaList_TakeEntryAnswer);
        w->step2++;
        break;
    case 5:
        /* Step 5: wait for the answer; with none in 2 minutes, the connection ends. */
        wait_request_or_leave();
        break;
    case 6:
        /* Step 6: show the server's message; buttons count only after 16 frames (about half a second). */
        create_modal_for_tagged_text(0x14, w->message);
        w->step2++;
        w->countdown = 0x10;
        break;
    case 7:
        /* Step 7: on confirm or cancel (0x30), a sound, close the message and back to the list. */
        if (w->countdown != 0) {
            w->countdown--;
        } else if (input_pressed(0x30) != 0) {
            request_bank12_sound_by_event(1);
            w->step2 = 2;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    }
}

/* Checks whether area n may be entered, one step a frame. Answers 1 yes (and notes the area, ClassInfo_by39, as n + 1),
   -1 no, 0 while it still asks the player something. An area that is not open (status 3 is open) is refused at once.
   Some areas bar entry (the area's entry bar byte). Others need the game's files from one place: a kind 2 area needs
   them from the hard disk (HDD), a kind 1 area from the disc. gOptions.unk10[1] says where they come from now (0 no
   HDD, 1 no game partition on it, 2 the HDD, 3 the disc; hdd_source.c sets it). When they come from the wrong place the
   player is asked whether to switch (FloorEntry_AskQuestion); with no HDD a kind 2 area is refused with a message. The
   steps of PlazaList_StepChoose and PlazaList_StepEnterChosen run it.

   Step map (w->step3): 0 the checks; 1 ask to switch to the HDD; 2 ask to switch to the disc; 3 a refusal message,
   closed by confirm or cancel after 16 frames; 4 the "no tries left" message, then step 3.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 PlazaList_CheckEntry(NetF2Work *w, s32 n) {
    u8 k;
    s32 kind;
    s32 r;

    switch (w->step3) {
    case 0:
        /* Step 0: a closed area is refused. */
        if (f2_D_0062CAE0[n].status != 3) {
            return -1;
        }
        k = PlazaTable_GetEntryBar(n);
        w->unk8E4 = 0;
        w->unk8E5 = 0;
        /* The area bars entry: keep the bar and its tries left (the remembered ones when it is the same bar); none
           left: step 4. */
        if (k != 0) {
            /* match: tries left is read as *(u8 *)&; with a u8 array or a plain read mwcc drops the second load */
            if ((k & 0xFF) == (u8)D_003131A0[0]) {
                if (*(u8 *)&D_003131A0[1] <= 0) {
                    w->step3 = 4;
                    w->step4 = 0;
                    break;
                }
                w->unk8E4 = D_003131A0[0];
                w->unk8E5 = *(u8 *)&D_003131A0[1];
            } else {
                w->unk8E4 = k;
                w->unk8E5 = PlazaTable_GetByte2(n);
            }
        }
        /* A kind 2 area needs the files from the HDD (ask to switch, or refuse when there is no HDD); a kind 1
           area run from the HDD asks to switch to the disc. */
        kind = (s8)PlazaTable_GetKind(n);
        if (kind == 2) {
            if (gOptions.unk10[1] != 2) {
                if (gOptions.unk10[1] != 0) {
                    w->step3 = 1;
                    w->step4 = 0;
                } else {
                    w->step3 = 3;
                    w->step4 = 0;
                }
                break;
            }
        } else if (kind == 1) {
            if (gOptions.unk10[1] == 2) {
                w->step3 = 2;
                w->step4 = 0;
                break;
            }
        }
        w->unk98A = 0;
        w->unk98A = 0;
        ClassInfo_by39[0] = n + 1;
        return 1;
    case 1:
        /* Step 1: ask to switch to the HDD; 1 enter, -1 give up, 0 still asking. */
        r = FloorEntry_AskQuestion(w, 1);
        if (r != 0) {
            if (r < 0) {
                return -1;
            }
            w->unk98A = 0;
            ClassInfo_by39[0] = n + 1;
            return 1;
        }
        break;
    case 2:
        /* Step 2: ask to switch to the disc, the same way. */
        r = FloorEntry_AskQuestion(w, 0);
        if (r != 0) {
            if (r < 0) {
                return -1;
            }
            w->unk98A = 0;
            ClassInfo_by39[0] = n + 1;
            return 1;
        }
        break;
    case 3:
        /* Step 3: the refusal message; after 16 frames, confirm or cancel closes it and refuses. */
        switch (w->step4) {
        case 0:
            create_predefined_modal_text_callback(-0x4F);
            w->countdown = 0x10;
            w->step4++;
            break;
        case 1:
            if (--w->countdown < 0) {
                w->countdown = 0;
                w->step4++;
            }
            break;
        case 2:
            if (input_pressed(0x30) != 0) {
                request_modal_close_by_id_or_all_marker(0x4C);
                request_bank12_sound_by_event(1);
                return -1;
            }
            break;
        }
        break;
    case 4:
        /* Step 4: the message for no tries left, then wait in step 3. */
        w->step3 = 3;
        w->step4 = 1;
        create_predefined_modal_text_callback(-0x4B);
        w->countdown = 0x10;
        break;
    }
    return 0;
}
