/* FILE 2 ONLY | online > lobby > rooms and floors > lobby_entry_f2.c */
/* NETWK.BIN, File 2: the steps of the first lobby screens: floor entry, notices and the file download. */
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

/* a downloaded file as cnLBS_Get_FileDownloadInfo lists it */

void Lbs_RefreshLobbyList(s32, s32, void *);
void cnLBS_Get_FileDownloadInfo(u8 *, F2DownloadFile **);
void Download_KeepFiles(NetF2Work *);

/* Screen step: asks the server for the plaza, enters the lobby the floor order names, shows the server's message
   and waits for the confirm or cancel button.
   File 2 only. */
void Lobby_StepEnter(NetF2Work *w) {
    switch (w->step2) {
    case 0:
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
        create_modal_for_tagged_text(0x14, w->message);
        w->step2++;
        w->countdown = 0x10;
        break;
    case 5:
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

/* Notice step: shows message 1, then counts down 300 frames (ten seconds) printing the seconds left, then moves on.
   File 2 only. */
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

/* Notice step: waits for the confirm button, then sends cnLBS_AnswerAdminMessage(1) and moves on.
   File 2 only. */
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

/* Download step: asks for the files (Download_KeepFiles unpacks them); goes on when the player may read them.
   File 2 only. */
void Download_StepFiles(NetF2Work *w) {
    s32 n;

    switch (w->unk76B2) {
    case 0:
        w->unk76B2++;
        break;
    case 1:
        w->unk76B2++;
        start_request_timeout();
        async_request_begin((u32)gOptions.script + 0x2100, advance_download_sub_step);
        break;
    case 2:
        wait_request_or_leave();
        break;
    case 3:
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

/* Notice step: shows message 0x14 and waits for the confirm button.
   File 2 only. */
void Notice_StepMessage(NetF2Work *w) {
    switch (w->unk76B2) {
    case 0:
        create_modal_for_tagged_text(0x14, w->message);
        w->unk76B2++;
        break;
    case 1:
        if (input_pressed(0x20) != 0) {
            w->unk76B2++;
            request_bank12_sound_by_event(1);
            w->unk76B4 = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        ui_draw_set_color(4);
        ui_draw_set_size(0x14);
        draw_lobby_text(0xD2, 0x160, 2, *D_005DCD94[0]);
        break;
    case 2:
        w->unk76B4--;
        if (w->unk76B4 < 0) {
            w->unk76B1++;
            w->unk76B2 = 0;
        }
        break;
    }
}

/* Copies the downloaded files into the first 8,448 bytes of the script buffer, each on a 64-byte boundary, and
   keeps where each one is.
   File 2 only. */
void Download_KeepFiles(NetF2Work *w) {
    u8 n;
    F2DownloadFile *list;
    u8 *p;
    s32 i;

    cnLBS_Get_FileDownloadInfo(&n, &list);
    for (i = 0; i < n; i++) {
        gDownloadFiles[i] = *list;
        list++;
    }
    memset(gOptions.script, 0, 0x2100);
    p = gOptions.script;
    for (i = 0; i < n; i++) {
        memcpy(p, gDownloadFiles[i].data, gDownloadFiles[i].size);
        gNetFront.file[i] = p;
        p = (u8 *)(((s32)p + gDownloadFiles[i].size + 0x3F) & ~0x3F);
    }
}
