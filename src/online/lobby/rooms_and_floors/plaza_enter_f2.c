/* FILE 2 ONLY | online > lobby > rooms and floors > plaza_enter_f2.c */
/* NETWK.BIN, File 2: choosing a plaza (the lobby server's top level; the screen calls plazas "areas") from the plaza
   list and entering it, with the checks on who may enter. Frames are at 30 a second.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_f2.h"
#include "options.h"
#include "keyboard_functions.h"
#include "netwk_message_boxes.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "plaza_enter_f2_decls.h"

s32 PlazaList_CheckEntry(NetF2Work *w, s32 n);

/* The plaza list's choosing step, run every frame while the list is up: the player moves the cursor over the ten
   plazas (two columns of five) and picks one; after the entry checks the game asks the server to enter it. When the
   server refuses, its message is shown. PlazaList_Step runs it.

   Step map (w->step2): 0 fade in and build the screen; 1 wait 10 frames (a third of a second); 2 move the cursor,
   confirm picks; 3 the entry checks; 4 ask to enter; 5 wait for the answer; 6 show the server's message; 7 wait for
   a button, then back to step 2.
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
        /* Step 1: wait the 10 frames, then mark the screen as one with a pop-up menu (w->unk45A = 1). */
        if (--w->countdown < 0) {
            w->step2++;
            w->countdown = 0;
            w->unk45A = 1;
        }
        break;
    case 2:
        /* Step 2: the pop-up menu may open while choosing (w->unk98A = 1). Left (0x40004) and right (0x80008) jump
           between the columns, up (0x10001) and down (0x20002) move in a column (wrapping round), each with sound 9
           (this list's cursor sound); confirm (0x20) picks. */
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
        } else if (input_pressed(PAD_OK) != 0) {
            w->step2++;
            w->unk98A = 0;
        }
        break;
    case 3:
        /* Step 3: the entry checks: 1 may enter (the confirm sound, sound 1, on to step 4), -1 refused (the buzz,
           sound 5, back to step 2), 0 still asking. */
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
        /* Step 4: ask the server to enter the plaza (awaited request 1). */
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
        /* Step 6: show the server's message in a message box (box kind 0x14); buttons count only after 16 frames
           (about half a second). */
        create_modal_for_tagged_text(0x14, w->message);
        w->step2++;
        w->countdown = 0x10;
        break;
    case 7:
        /* Step 7: on confirm or cancel (0x30), the confirm sound, close the message and back to the list. */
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

/* Checks whether plaza n (counted from 0) may be entered, one step a frame. Answers 1 yes (and notes n + 1 as the
   chosen plaza), -1 no, 0 while it still asks the player something. A plaza that is not open (status 3 is open) is
   refused at once. Some plazas limit how many times a player may play there (the plaza's limit byte; the tries are
   counted when a game starts); when the player's tries for that limit are used up, entry is refused with a message.
   Some plazas need the game's files from one place: a kind 2 plaza needs them from the hard disk (HDD), a kind 1
   plaza from the disc. The game's setting for where they come from now is 0 no HDD, 1 no game partition on it, 2 the
   HDD, 3 the disc (hdd_source.c sets it). When they come from the wrong place the player is asked whether to switch
   (FloorEntry_AskQuestion); with no HDD a kind 2 plaza is refused with a message. The steps of PlazaList_StepChoose
   and PlazaList_StepEnterChosen run it.

   Step map (w->step3): 0 the checks; 1 ask to switch to the HDD; 2 ask to switch to the disc; 3 the "no hard disk"
   message (ready-made message -0x4F), closed by confirm or cancel after 16 frames (about half a second); 4 the "no
   tries left" message (ready-made message -0x4B), then step 3's wait.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 PlazaList_CheckEntry(NetF2Work *w, s32 n) {
    u8 k;
    s32 kind;
    s32 r;

    switch (w->step3) {
    case 0:
        /* Step 0: a closed plaza is refused. */
        if (f2_D_0062CAE0[n].status != 3) {
            return -1;
        }
        k = PlazaTable_GetEntryBar(n);
        w->unk8E4 = 0;
        w->unk8E5 = 0;
        /* The plaza has a limit (k): note the limit and its tries left. The game remembers one limit and its tries
           left in two bytes of the main program (D_003131A0); when it is this one, those tries count, and none left
           goes to step 4. Otherwise the plaza's own count of tries (PlazaTable_GetByte2) is used. */
        if (k != 0) {
            /* Code note: reading tries left as *(u8 *)& keeps the second read the original has. */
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
        /* A kind 2 plaza needs the files from the HDD (ask to switch, or refuse when there is no HDD); a kind 1
           plaza run from the HDD asks to switch to the disc. */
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
