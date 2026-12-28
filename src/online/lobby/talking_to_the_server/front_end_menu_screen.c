/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > front_end_menu_screen.c */
/* NETWK.BIN: front end screen 10 of the online screens (the lobby screens are numbered; gNetFront[0] holds the one
   showing). In File 1 it is the lobby's main menu (FrontEnd_GoToScreen10 says so), a 3-by-2 grid of choices from
   menu table 0x1F. In File 2 the same number is a page of two or three scrolling lists; which page
   the player knows it as is not known yet. Start at FrontMenu_Run, which runs the screen's set-up step and then its
   running step.

   Moved here from a file that holds code from Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026
   itsbigcforme67 and the mh1-xbox contributors; LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbsh.c.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#include "common.h"
#include "menu_ver.h"
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "keyboard_functions.h"
#include "online_lobby_friends_and_mail_decls.h"
#include "front_end_menu_screen_decls.h"

void FrontMenu_Setup(NetFrontWork *w);
void FrontMenu_RunStep(NetFrontWork *w);
s32 func_005BF800(NetFrontWork *w);
s32 FrontMenu_FirstStep(void *, s8 *);
s32 FrontMenu_MoveCursor(void *, s8 *);
s32 FrontMenu_NextState(void *, s8 *);
void Screen_MakeKindWidgets(void *, s32);

/* Runs front end screen 10 (in File 1 the lobby's main menu) each frame while it is up (FrontEnd_RunFrame calls it):
   its first frame sets it up (FrontMenu_Setup), the rest run it (FrontMenu_RunStep), as the screen's step (w's step
   byte: 0 set-up, 1 running) says.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void FrontMenu_Run(NetFrontWork *w) {
    switch (w->step) {
    case 0:
        FrontMenu_Setup(w);
        break;
    case 1:
        FrontMenu_RunStep(w);
        break;
    }
}

/* Sets screen 10 up on its first frame: clears the screen's leftover buttons and boxes (clear_overlay_callback_pool)
   and its 32 bytes of step notes, then runs its first step.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void FrontMenu_Setup(NetFrontWork *w) {
    w->step++;
    clear_overlay_callback_pool();
    memset(w->unk8D0, 0, sizeof(w->unk8D0));
    func_005BF800(w);
}

/* Each frame of screen 10 after the first: sets a byte of the screen's notes (unk456) to 1 (what it marks is not known
   yet), then runs the screen's current step. Results 1 (still on the screen) and -1 (no such step) do nothing; when the
   player backs out (-2), the lobby goes to front end screen 2, the plaza screen (File 1 goes to screen 12, the lobby's
   top menu, when byte 3 of the lobby record is 0), with its steps back at 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void FrontMenu_RunStep(NetFrontWork *w) {
    w->unk456 = 1;
    switch (func_005BF800(w)) {
    case 1:
        break;
    case -1:
        break;
    case -2:
        FrontEnd_GoToScreen2();
        break;
    }
}

/* Runs the step of screen 10 (in File 1 the lobby's main menu) held in the screen's step notes: 0 the first step, 1 the
   cursor (File 1 also has 2, the next screen, and 3, a scrolling list). Gives back what the step gives back: 1 going
   on, -2 backed out; -1 for any other step. Runs every frame of screen 10.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 func_005BF800(NetFrontWork *w) {
    s8 *step = (s8 *)w->unk8D0;

    switch (*step) {
    case 0:
        return FrontMenu_FirstStep(w, step);
    case 1:
        return FrontMenu_MoveCursor(w, step);
#ifndef VERSION_F2
    case 2:
        return FrontMenu_NextState(w, step);
    case 3:
        return PagedList_Scroll(w, step);
#endif
    }
    return -1;
}

/* NOT USED BY FILE 2: its own is in online/lobby/menus/menu_screens_f2.c. */
/* Screen 10's first step in File 1 (the lobby's main menu): puts up the menu's buttons from menu table 0x1F, with the
   cursor on the choice made last time (the step notes keep it in byte 4 and the cursor in byte 6; what the 1 and 4
   passed to the table call choose is not known yet), and moves to the next step. Gives back 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 FrontMenu_FirstStep(void *a, s8 *p) {
    p[0]++;
    p[6] = p[4];
    Screen_MakeKindWidgets(a, 0);
    spawn_menu_widgets_from_table(0x1F, 1, p + 6, 4);
    return 1;
}

s32 cursor_nav_byte(s8 *, s32, s32);

#ifdef VERSION_F2
/* File 2's screen 10, each frame: two shoulder buttons (button bits 0x800 back and 0x400 on) switch between its two
   lists (three when the plaza table's last byte, PlazaTable_GetTrailingByte, is set; going round at the ends); cancel
   (0x10) gives back -2; otherwise the pad scrolls the list smoothly: up and down by a line, left and right by two
   lines, and once it has scrolled past 100 (the list's scroll units, in which a line is lineHeight) the list moves on
   one row. Gives back 1 while the screen stays.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 FrontMenu_MoveCursor(void *work, s8 *step) {
    ListScroll *list = (ListScroll *)step;

    /* The back shoulder button: the list before, going round; build its widgets. */
    if (input_pressed(0x800) != 0) {
        list->page--;
        if (PlazaTable_GetTrailingByte() != 0) {
            if (list->page < 0) {
                list->page = 2;
            }
        } else {
            list->page &= 1;
        }
        Screen_BuildWidgets(work, list->page);
        ListWidget_Setup((s32)work, list);
        request_bank12_sound_by_event(0);
    } else if (input_pressed(0x400) != 0) {
        /* The on shoulder button: the next list, going round. */
        list->page++;
        if (PlazaTable_GetTrailingByte() != 0) {
            if (list->page > 2) {
                list->page = 0;
            }
        } else {
            list->page &= 1;
        }
        Screen_BuildWidgets(work, list->page);
        ListWidget_Setup((s32)work, list);
        request_bank12_sound_by_event(0);
    } else if (input_pressed(PAD_BACK) != 0) {
        /* Cancel: back out. */
        request_bank12_sound_by_event(2);
        return -2;
    } else {
        /* Held up (pad bits 0x10001) or down (0x20002): one line; left (0x40004) or right (0x80008): two lines.
           No scrolling past either end. */
        if (test_requested_held_menu_input_mask(0x10001) != 0) {
            list->offset += list->lineHeight;
            if (list->top == 0 && list->offset > 0) {
                list->offset = 0;
            }
        } else if (test_requested_held_menu_input_mask(0x20002) != 0) {
            list->offset -= list->lineHeight;
            if (list->top > list->rows - (s8)list->shown - 1 && list->offset < 0) {
                list->offset = 0;
            }
        } else if (test_requested_held_menu_input_mask(0x40004) != 0) {
            list->offset += (s16)(list->lineHeight * 2);
            if (list->top == 0 && list->offset > 0) {
                list->offset = 0;
            }
        } else if (test_requested_held_menu_input_mask(0x80008) != 0) {
            list->offset -= (s16)(list->lineHeight * 2);
            if (list->top > list->rows - (s8)list->shown - 1 && list->offset < 0) {
                list->offset = 0;
            }
        }
        /* Scrolled far enough: move the list on one row, within its ends. */
        if (list->offset < -100) {
            list->top++;
            if (list->rows - (s8)list->shown < list->top) {
                list->top = list->top - 1;
            }
            list->offset = 0;
        } else if (list->offset > 100) {
            list->top--;
            if (list->top < 0) {
                list->top = 0;
            }
            list->offset = 0;
        }
    }
    return 1;
}
#else
/* File 1's screen 10, its second step: moves the cursor over the menu's 3-by-2 grid; confirm (button bit 0x20)
   keeps the choice and goes on to the next step the next frame; cancel (0x10) gives back -2. Gives back 1 while the
   screen stays. Runs every frame of the main menu.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 FrontMenu_MoveCursor(void *w, s8 *step) {
    switch (step[1]) {
    case 0:
        /* Move the cursor (3 by 2 choices); confirm keeps the choice, cancel backs out. */
        if (cursor_nav_byte(step + 6, 3, 2) == 0) {
            if (input_pressed(PAD_OK) != 0) {
                step[1]++;
                step[2] = 0;
                step[4] = step[6];
                request_bank12_sound_by_event(1);
            } else if (input_pressed(PAD_BACK) != 0) {
                request_bank12_sound_by_event(2);
                return -2;
            }
        }
        break;
    case 1:
        /* The next frame: on to the next step. */
        step[0]++;
        step[1] = 0;
        break;
    }
    return 1;
}
#endif
