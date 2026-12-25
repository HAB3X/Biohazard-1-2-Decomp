/* FILE 2 ONLY | online > lobby > rooms and floors > lobby_entry_f2.c */
/* NETWK.BIN, File 2: the steps of the first lobby screens: entering the lobby's floor, the server's notices and the
   file download. Each step function runs every frame while its screen is up, moving through numbered parts; timers
   count frames.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_f2.h"
#include "options.h"
#include "collection_f2.h"
#include "keyboard_functions.h"
#include "lobby_accounts_and_records_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "lobby_rooms_and_floors_f2_decls.h"
#include "lobby_entry_f2_decls.h"

void Lbs_RefreshLobbyList(s32, s32, void *);
void cnLBS_Get_FileDownloadInfo(u8 *, F2DownloadFile **);
void Download_KeepFiles(NetF2Work *);

/* The lobby entry screen's step: asks the server for the plaza list, enters the lobby the floor order names, shows the
   server's message, and after 16 frames waits for the confirm or cancel button (pad bits 0x30). Runs every frame while
   the player enters the lobby.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Lobby_StepEnter(NetF2Work *w) {
    switch (w->step2) {
    case 0:
        /* Part 0: ask for the plaza list (request 7); part 1 waits for the answer. */
        start_request_timeout();
        w->request = 7;
        Lbs_RefreshLobbyList(0, 0xB, LobbyList_TakeAnswerTexts);
        w->step2++;
        w->unk98A = 0;
        break;
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        /* Part 2: enter the first area's floor (request 5); part 3 waits for the answer. */
        gLobbyArea[0] = 1;
        start_request_timeout();
        w->request = 5;
        cnLBS_LobbyEntry(cnLbc_CheckInFloorOrder(1), handle_lobby_enter_answer);
        w->step2++;
        break;
    case 3:
        wait_request_or_leave();
        break;
    case 4:
        /* Part 4: show the server's message; wait 16 frames. */
        create_modal_for_tagged_text(0x14, w->message);
        w->step2++;
        w->countdown = 0x10;
        break;
    case 5:
        /* Part 5: a button closes it and goes on to the next screen step. */
        if (w->countdown != 0) {
            w->countdown--;
        } else if (input_pressed(0x30) != 0) {
            request_bank12_sound_by_event(1);
            w->step = 1;
            w->step2 = 2;
        }
        break;
    }
}

/* Notice step: closes any box and the keyboard, shows notice 1, and once it is up counts down 300 frames, printing the
   frames left divided by 30 as the seconds left (10 at the start) at the top right; then the notice ends. Runs every
   frame while the notice is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Notice_StepCountdown(NetF2Work *w) {
    char buf[32];

    switch (w->unk79CF) {
    case 0:
        w->unk79CF++;
        request_modal_close_by_id_or_all_marker(0x4C);
        SoftKeyboard_exit();
        break;
    case 1:
        w->unk79CF++;
        w->unk76BC = 2;
        create_modal_for_tagged_text(1, w->unk76CE);
        break;
    case 2:
        if (w->unk79D7 != 0) {
            w->unk79CF++;
            w->unk79D4 = 0x12C;
        }
        break;
    case 3:
        /* Part 3: the countdown, drawn each frame. */
        w->unk79D4--;
        if (w->unk79D4 == 0) {
            w->unk79CE++;
            w->unk79CF = 0;
            w->unk79D4 = 0;
        }
        ui_draw_set_color(0);
        ui_draw_set_size(0x14);
        sprintf(buf, f2_D_005EC130, w->unk79D4 / 30);
        draw_lobby_text(0x1F2, 0x4C, 2, buf);
        break;
    }
}

/* Notice step: waits for the confirm button (pad bit 0x20) under a "press the button" line, then after 6 frames answers
   the server's notice (cnLBS_AnswerAdminMessage 1) and goes on. Runs every frame while the notice is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Notice_StepConfirm(NetF2Work *w) {
    switch (w->unk79CF) {
    case 0:
        if (input_pressed(0x20) != 0) {
            w->unk79CF++;
            request_bank12_sound_by_event(1);
            w->unk79D4 = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        ui_draw_set_color(4);
        ui_draw_set_size(0x14);
        draw_lobby_text(0xD2, 0x160, 2, *D_005DCD94[0]);
        break;
    case 1:
        w->unk79D4--;
        if (w->unk79D4 < 0) {
            w->unk79D6 = 1;
            cnLBS_AnswerAdminMessage(1);
            w->unk79CE++;
            w->unk79CF = 0;
        }
        break;
    }
}

/* Download step: asks the server for the files (into the script block, at 0x2100 bytes in), waits for them, keeps them
   (Download_KeepFiles), then goes on to the next notice when the plaza's entry changed, else back to the start. Runs
   every frame while the download goes on.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Download_StepFiles(NetF2Work *w) {
    s32 n;

    switch (w->unk76B2) {
    case 0:
        w->unk76B2++;
        break;
    case 1:
        /* Part 1: ask for the files; part 2 waits for them. */
        w->unk76B2++;
        start_request_timeout();
        async_request_begin((u32)gOptions.script + 0x2100, advance_download_sub_step);
        break;
    case 2:
        wait_request_or_leave();
        break;
    case 3:
        /* Part 3: keep them; a changed plaza entry closes the box and goes on to the next notice step. */
        Download_KeepFiles(w);
        n = ClassInfo_by39[0];
        if (n != 0) {
            if (PlazaTable_IsEntryChanged((u8)n - 1) != 0) {
                request_modal_close_by_id_or_all_marker(0x4C);
                SoftKeyboard_exit();
                w->unk76B1++;
                w->unk76B2 = 0;
                w->unk76B4 = 0;
            } else {
                w->unk76B0 = 0;
                w->unk76B1 = 0;
                w->unk76B2 = 0;
            }
        } else {
            w->unk76B0 = 0;
            w->unk76B1 = 0;
            w->unk76B2 = 0;
        }
        break;
    }
}

/* Shows a notice from the server and waits for the player to press the confirm button.

   What the player sees: on the way into the online lobby, a box with a notice (news from the server; its text
   arrives over the network, in w->message), and under it a "press the button" line. Pressing confirm closes it.
   When the game runs it: once a frame while the notice step of the lobby's entry is up.
   In: w, the lobby entry's notes. Its unk76B2 is this step's own part (0, 1, 2), unk76B4 a countdown, and unk76B1
   the entry's step, moved on when the notice is done. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Notice_StepMessage(NetF2Work *w) {
    switch (w->unk76B2) {
    case 0:
        /* Part 0: put the box up. 0x14 (20) is the box's layout number; the text is the server's. */
        create_modal_for_tagged_text(0x14, w->message);
        w->unk76B2++;
        break;
    case 1:
        /* Part 1: wait for the confirm button (CTRL_CONFIRM, 0x20). When pressed: play the "chosen" sound, start
           a six-frame countdown and close the box (0x4C is its number among the boxes). */
        if (input_pressed(0x20) != 0) {
            w->unk76B2++;
            request_bank12_sound_by_event(1);
            w->unk76B4 = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        /* Each frame, draw the line under the box: colour 4, letters 20 dots high, at 210 across and 352 down. Its
           text is the fixed one at D_005DCD94. */
        ui_draw_set_color(4);
        ui_draw_set_size(0x14);
        draw_lobby_text(0xD2, 0x160, 2, *D_005DCD94[0]);
        break;
    case 2:
        /* Part 2: let the countdown run out (the box needs the frames to close), then go on to the entry's next
           step. */
        w->unk76B4--;
        if (w->unk76B4 < 0) {
            w->unk76B1++;
            w->unk76B2 = 0;
        }
        break;
    }
}

/* Puts the files the lobby server sent somewhere they will last.

   What the player sees: nothing. On the way into the lobby the server can send small files (the game's online
   settings and events). They arrive in the network code's own memory, which is reused, so they are copied out.
   Where to: the block of memory that holds a level's script while a level is played (gOptions.script). No level
   is loaded in the lobby, so that block is free to borrow.
   When the game runs it: once, when the downloads have finished.
   In: w, not used. Out: nothing. gNetFront.file[i] is left pointing at file i.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Download_KeepFiles(NetF2Work *w) {
    u8 n;                   /* how many files came */
    F2DownloadFile *list;   /* the network code's list of them: where each is and its size */
    u8 *p;                  /* where the next file goes */
    s32 i;

    /* Get the list and keep our own copy of each row. */
    cnLBS_Get_FileDownloadInfo(&n, &list);
    for (i = 0; i < n; i++) {
        gDownloadFiles[i] = *list;
        list++;
    }
    /* Wipe the first 0x2100 (8,448) bytes of the borrowed block, then copy the files in one after the other. Each
       starts at an address that divides by 64 (adding 0x3F and clearing the low six bits rounds up to one). */
    memset(gOptions.script, 0, 0x2100);
    p = gOptions.script;
    for (i = 0; i < n; i++) {
        memcpy(p, gDownloadFiles[i].data, gDownloadFiles[i].size);
        gNetFront.file[i] = p;
        p = (u8 *)(((s32)p + gDownloadFiles[i].size + 0x3F) & ~0x3F);
    }
}
