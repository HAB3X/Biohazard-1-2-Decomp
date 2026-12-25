/* FILE 2 ONLY | online > lobby > menus > overlay_dialogs_f2.c */
/* NETWK.BIN, File 2: the two boxes the lobby can show over whatever screen the player is on: the server's notice
   (w->unk76BC asks for it) and the file download (w->unk76B0), and a one-minute timer. FrontEnd_RunFrame runs all three
   every frame (30 a second). Neither box opens on the front end's screens 0 (its start), 5 (the game start), 6 (the
   connection has ended) or 7 (the personal data screen), nor while w->unk45A is 0 or w->unk455 is set.
   Games: File 2 only.
   Versions: Japanese. */
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "common.h"
#include "netwk_f2_screens.h"
#include "lobby_rooms_and_floors_f2_decls.h"

void Dialog_ClearSteps(NetF2Work *);
void Dialog_EndToFrontEnd(NetF2Work *);
s32 reset_to_frontend_mode_11(NetF2Work *);

/* Shows the server's notice box when one is waiting (w->unk76BC), no download box is up and the screen allows it (see
   the top of the file): it closes any small message box first, then runs the notice's step (w->unk79CE): 0 the
   countdown, 1 waiting for the player to confirm, 2 closing it. Answers 1 when it ran, so the screen under it waits; 0
   when it did not.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 NoticeDialog_Run(NetF2Work *w) {
    if (w->unk76B0 != 0) {
        return 0;
    }
    if (w->unk76BC == 0) {
        return 0;
    }
    if ((s8)w->unk45A == 0) {
        return 0;
    }
    if ((s8)w->unk0 == 0) {
        return 0;
    }
    if ((s8)w->unk0 == 6) {
        return 0;
    }
    if ((s8)w->unk0 == 7) {
        return 0;
    }
    if ((s8)w->unk0 == 5) {
        return 0;
    }
    if ((s8)w->unk455 != 0) {
        return 0;
    }
    /* A small message box is up (box 0x4C): close it first. */
    if ((s8)w->unk42C[0] == 1) {
        clear_task_busy_flag((u8 *)w);
        request_modal_close_by_id_or_all_marker(0x4C);
    }
    /* The notice's step. */
    switch (w->unk79CE) {
    case 0:
        Notice_StepCountdown(w);
        break;
    case 1:
        Notice_StepConfirm(w);
        break;
    case 2:
        Dialog_ClearSteps(w);
        break;
    }
    return 1;
}

/* Ends the server's notice: clears its request (w->unk76BC) and its step counters.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Dialog_ClearSteps(NetF2Work *work) {
    work->unk76BC = 0;
    work->unk79CE = 0;
    work->unk79CF = 0;
    work->unk79D6 = 0;
    work->unk79D0[2] = 0;
}

/* Shows the file download box when one is waiting (w->unk76B0) and the screen allows it (see the top of the file; not
   on screen 0xC either): it closes any small message box first, then runs the download's step (w->unk76B1): 0 fetch the
   files (Download_StepFiles), 1 show its message, 2 end. Answers 1 when it ran, so the screen under it waits; 0 when it
   did not.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 DownloadDialog_Run(NetF2Work *w) {
    if (w->unk76B0 == 0) {
        return 0;
    }
    if ((s8)w->unk45A == 0) {
        return 0;
    }
    if ((s8)w->unk0 == 0) {
        return 0;
    }
    if ((s8)w->unk0 == 6) {
        return 0;
    }
    if ((s8)w->unk0 == 7) {
        return 0;
    }
    if ((s8)w->unk0 == 5) {
        return 0;
    }
    if ((s8)w->unk0 == 0xC) {
        return 0;
    }
    if ((s8)w->unk455 != 0) {
        return 0;
    }
    /* A small message box is up (box 0x4C): close it first. */
    if ((s8)w->unk42C[0] == 1) {
        clear_task_busy_flag((u8 *)w);
        request_modal_close_by_id_or_all_marker(0x4C);
    }
    switch (w->unk76B1) {
    case 0:
        Download_StepFiles(w);
        break;
    case 1:
        Notice_StepMessage(w);
        break;
    case 2:
        Dialog_EndToFrontEnd(w);
        break;
    }
    return 1;
}

/* Ends the download box (and a notice still waiting), then sends the front end back to its lobby state
   (reset_to_frontend_mode_11).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Dialog_EndToFrontEnd(NetF2Work *work) {
    work->unk76B0 = 0;
    work->unk76B1 = 0;
    work->unk76B2 = 0;
    if (work->unk76BC != 0) {
        work->unk79CE = 0;
        work->unk79CF = 0;
        work->unk79D6 = 0;
        work->unk79D0[2] = 0;
    }
    reset_to_frontend_mode_11(work);
}

/* While the room's timer is on (w->unk13F7, set when the player enters a room), counts down 1,800 frames (a minute at
   30 a second), then sets w->unk13F6 and starts again.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void tick_minute_flag(NetF2Work *w) {
    if (w->unk13F7 != 0) {
        w->unk13F4--;
        if (w->unk13F4 < 0) {
            w->unk13F4 = 0x708;
            w->unk13F6 = 1;
        }
    }
}
