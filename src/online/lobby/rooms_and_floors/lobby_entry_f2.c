/* FILE 2 ONLY | online > lobby > rooms and floors > lobby_entry_f2.c */
/* NETWK.BIN, File 2: the steps of the first lobby screens: entering the lobby's floor, the server's notices and the
   file download. Each step function runs every frame while its screen is up, moving through numbered parts; timers
   count frames.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "menu_ver.h"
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

/* The lobby entry screen's step: asks the server for the plaza list, enters the lobby (the first floor the server's
   floor order gives), shows the server's message, and after 16 frames (about half a second) waits for the confirm or
   cancel button. Runs every frame while the player enters the lobby, from the plaza list's step (PlazaList_Step).
   The request numbers name the answer being waited for (wait_request_or_leave reads them): 7 the plaza list, 5 the
   lobby entry.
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
        w->unk98A = 0;      /* cleared as the list is asked for; what it marks is not known yet */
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

/* Notice step 0, the server's notice with a countdown: closes any box and the on-screen keyboard, shows the notice's
   text in box layout 1, and once it is up counts down 300 frames (10 seconds), printing the whole seconds left at the
   top right. The count drops before it is drawn, so the player first sees 9, then down to 0; then the notice moves on
   to its confirm step. NoticeDialog_Run runs it every frame while a notice from the server is waiting, over whatever
   lobby screen is up.
   Its notes: w->unk79CF is this step's own part (0 to 3), w->unk79D4 the countdown, w->unk79CE the notice's step.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Notice_StepCountdown(NetF2Work *w) {
    char buf[32];

    switch (w->unk79CF) {
    case 0:
        /* Part 0: close any box (0x4C closes them all) and the keyboard. */
        w->unk79CF++;
        request_modal_close_by_id_or_all_marker(0x4C);
        SoftKeyboard_exit();
        break;
    case 1:
        /* Part 1: put the notice's text up; the notice is now showing (2). */
        w->unk79CF++;
        w->unk76BC = 2;
        create_modal_for_tagged_text(1, w->unk76CE);
        break;
    case 2:
        /* Part 2: wait until a mark says the box is up (w->unk79D7; nothing in the C sets it yet), then start the
           300-frame count. */
        if (w->unk79D7 != 0) {
            w->unk79CF++;
            w->unk79D4 = 0x12C;
        }
        break;
    case 3:
        /* Part 3: the countdown, drawn each frame at 498 across and 76 down, 20 dots high. At 0, on to the notice's
           next step. */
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

/* Notice step 1: waits for the confirm button under a "press the button" line, then after 7 frames (the count runs
   from 6 to below 0, about a quarter of a second) tells the server the notice was read (cnLBS_AnswerAdminMessage 1)
   and goes on. NoticeDialog_Run runs it every frame while the notice is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Notice_StepConfirm(NetF2Work *w) {
    switch (w->unk79CF) {
    case 0:
        /* Part 0: confirm closes the box and starts the count; each frame, draw the line under the box. */
        if (input_pressed(PAD_OK) != 0) {
            w->unk79CF++;
            request_bank12_sound_by_event(1);
            w->unk79D4 = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        ui_draw_set_color(4);
        ui_draw_set_size(0x14);
        draw_lobby_text(F2_US(0xD2, 0xA0), 0x160, 2, *D_005DCD94[0]);
        break;
    case 1:
        /* Part 1: after the count, answer the server, mark it answered and go on to the notice's next step. */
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

/* Download step 0: asks the server for the files (they land in the level-script memory, 8,448 bytes in), waits for
   them, keeps them (Download_KeepFiles), then, when the files changed the entry for the plaza the player is in, goes
   on to the download's message step; else the download ends. DownloadDialog_Run runs it every frame while a download
   is waiting; the player sees the download box.
   Its notes: w->unk76B2 is this step's own part (0 to 3), w->unk76B1 the download's step, w->unk76B0 the mark that a
   download is waiting (cleared when it ends), w->unk76B4 the next step's countdown.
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
        async_request_begin((u32)gOptions.script + F2_WEST(0x2100, 0x8000), advance_download_sub_step);
        break;
    case 2:
        wait_request_or_leave();
        break;
    case 3:
        /* Part 3: keep them. When the player is in a plaza and its entry changed: close the box and the keyboard and
           go on to the download's message step. Otherwise the download is over (all three cleared). */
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
   DownloadDialog_Run runs it as the download's step 1, after a download changed the plaza's entry.
   In: w, the lobby entry's notes: this step's own part (0, 1, 2), a countdown, and the download's step, moved on
   when the notice is done. Out: nothing.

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
        /* Part 1: wait for the confirm button. When pressed: play the "chosen" sound, start a countdown of 7 frames
           (6 down to below 0) and close the box (0x4C closes every box). */
        if (input_pressed(PAD_OK) != 0) {
            w->unk76B2++;
            request_bank12_sound_by_event(1);
            w->unk76B4 = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        /* Each frame, draw the "press the button" line under the box: colour 4, letters 20 dots high, at 210 across
           and 352 down. */
        ui_draw_set_color(4);
        ui_draw_set_size(0x14);
        draw_lobby_text(F2_US(0xD2, 0xA0), 0x160, 2, *D_005DCD94[0]);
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
   In: w, not used. Out: nothing. Afterwards the front end's file list holds where each file now starts.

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
    /* Wipe the first 8,448 bytes of the borrowed block, then copy the files in one after the other. Each starts at a
       place in memory that is a whole number of 64-byte blocks in (the sum rounds the end of the file before up to
       the next such place). */
    memset(gOptions.script, 0, 0x2100);
    p = gOptions.script;
    for (i = 0; i < n; i++) {
        memcpy(p, gDownloadFiles[i].data, gDownloadFiles[i].size);
        gNetFront.file[i] = p;
        p = (u8 *)(((s32)p + gDownloadFiles[i].size + 0x3F) & ~0x3F);
    }
}
