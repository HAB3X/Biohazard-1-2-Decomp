// cc: mwcps2-3.0b38-030307 -O3
/* FILE 1 JP/US ONLY | online > lobby > talking to the server > cnf_work_f1.c */
/* NETWK.BIN, File 1 (the online part of the game, loaded when you choose Network Play): three screens of the network
   start, run from the front end's mode list (D_005E6AC0: mode 1 the first notice, mode 2 the settings file screen) and
   from the connect step (the error message). Their work is net_common_w (File 2 keeps the same work behind a pointer,
   in its cnf_work_f2.c; netwk_cnfwork.h has the layout): step is the screen's step, sub a step inside it, wait and
   timer count frames down. The texts are the network front end's messages by
   number (Ncm_mssage_disp_req); message 0x35 is drawn on every step. Each function stands alone; read them in any
   order.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
#include "capcom/types_4.h"
#include "common.h"
#include "system.h"
#include "ps2mem.h"
#include "collection_f2.h"
#include "gamedecl.h"
#include "online_lobby_network_settings_decls.h"
#include "lobby_talking_to_the_server_decls.h"
#include "netwk_cnfwork.h"
#include "cnf_work_f1_externs.h"

/* The first notice when you choose Network Play, over the title picture: it fades in over 10 frames (a third of a
   second), waits 10 more and puts up the save game picture, then asks you to accept (confirm button) or go back
   (cancel button). Runs once a frame as the front end's mode 1.
   Answers 0 while it runs, 1 once accepted and -1 once cancelled. Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 TitleNotice_Run(void) {
    s32 r = 0;

    switch (net_common_w.step) {
    case 0:
        /* Step 0: fade in and put up the background, title and dialogue box pictures. */
        AreaFade_Start(0xA);
        net_common_w.step++;
        Ncm_spr_BG_set();
        Ncm_spr_TITLE_set();
        Ncm_spr_set_diarog_m();
        net_common_w.wait = 0xA;
        Net_McWorkInit();
        break;
    case 1:
        /* Step 1: after the wait, show the heading text (message 0x35, which every step of these screens shows) and the
           question (message 1) with the yes/no menu (menu 3), and wait for a button. */
        if (net_common_w.wait > 0) {
            net_common_w.wait--;
            if (net_common_w.wait == 0) {
                Ncm_spr_SVAE_GAME_set();
            }
        } else {
            Ncm_mssage_disp_req(0x35);
            Ncm_mssage_disp_req(1);
            Ncm_menu_disp_req(3);
            if (is_confirm_pressed() != 0) {
                net_common_w.step = 3;
                Ncm_spr_kill(0x10000);
                Net_McWorkInit();
                net_common_w.timer = 0xF;
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x10000);
                net_common_w.timer = 1;
                net_common_w.step = 0xA;
            }
        }
        break;
    case 3:
        /* Step 3: accepted (runs on into step 4, which answers 1). */
        Ncm_mssage_disp_req(0x35);
        if (net_common_w.timer > 0) {
            net_common_w.timer--;
        }
        net_common_w.step++;
    case 4:
        r = 1;
        break;
    case 10:
        /* Step 10: cancelled (runs on into step 11, which answers -1). */
        net_common_w.step++;
    case 11:
        r = -1;
        break;
    }
    return r;
}

/* The network settings file screen of File 1's network start, one step a frame (the front end's mode 2). It looks for
   the settings file on the memory card. When it is there, it asks whether to load it and loads it (NetFile_Load); when
   it is not, it asks whether to make one (NetFile_Create). When you say no, or the card job fails, it says what
   happened and asks whether to stop; no starts again from step 0. Answers 1 once the settings are in, -1 when you
   stopped, 0 while it runs. Monster Hunter's ms_network_net_file has the same steps. Name: worked out from what it
   does.

     Step map: 0 wait, then 1 check the card (0 found -> 3; no card -> 10; else -> 20).
     3, 4 "load the file?": yes -> 6, 7 load -> 8, 100 done; no -> 10.
     20, 21 "make a file?": yes -> 22, 23 make -> 24, 25, 8, 100 done; no -> 10.
     10, 200 check the card again -> 11 "stop?": yes -> 13 stop; no -> 12, back to 0.
     2, 5, 6 count down, then the next step. 0x5A to 0x5C show message 6, wait for confirm, back to 0.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 NetFile_RunScreen(void) {
    s8 *file;
    s32 result;
    s32 r;

    file = (s8 *)CNFile;
    result = 0;
    switch (net_common_w.step) {
    case 0:
        /* Step 0: wait for the timer, then check the card after 10 frames. */
        Ncm_mssage_disp_req(0x35);
        if (net_common_w.timer == 0) {
            net_common_w.sub = 0;
            net_common_w.wait = 10;
            net_common_w.step++;
        } else {
            net_common_w.timer--;
        }
        break;
    case 2:
        /* Steps 2, 5 and 6: count the timer down, then go to the next step. Step 2 shows message 2 first and runs on
           into the count. */
        Ncm_mssage_disp_req(0x35);
        Ncm_mssage_disp_req(2);
    case 5:
    count_down:
        if (net_common_w.timer == 0) {
            net_common_w.step++;
        } else {
            net_common_w.timer--;
        }
        break;
    case 1:
        /* Step 1: message 2 ("checking the memory card") while the card is checked (sub 0 starts the memory card
           code's job, sub 1 waits for its answer, sub 3 picks the next step). */
        Ncm_mssage_disp_req(0x35);
        Ncm_mssage_disp_req(2);
        if (--net_common_w.wait <= 0) {
            switch (net_common_w.sub) {
            case 0:
                net_common_w.cursor = 0;
                net_common_w.sub++;
                net_common_w.unkA = 0;
                net_common_w.unkD = 0;
                net_common_w.unk79 = 0;
                init_card_work();
                start_card_save(gOptionsWorkMemory[0] + 0x40000);
                net_common_w.unkD = 0;
                break;
            case 1:
                /* The card's answer: MC_BAD_SAVE (-251, a save of the wrong size) counts as 0, found. */
                r = run_card_job();
                if (r != -1) {
                    if (r == -251) {
                        r = 0;
                    }
                    net_common_w.cursor = r;
                    if (r == 0) {
                        net_common_w.sub = 0;
                        net_common_w.step = 3;
                        net_common_w.wait = 5;
                        net_common_w.unkD = 0;
                        net_common_w.unk79 = 0;
                        D_0023C0E4 = net_common_w.unkD;
                    } else {
                        net_common_w.sub = 3;
                    }
                }
                break;
            case 2:
                net_common_w.sub = 0;
                break;
            case 3:
                /* No card (MC_NO_CARD, -255): straight to "stop?". Anything else: offer to make a file. */
                if (net_common_w.cursor == -255) {
                    net_common_w.sub = 0;
                    net_common_w.step = 10;
                    net_common_w.wait = 5;
                } else {
                    net_common_w.sub = 0;
                    net_common_w.step = 20;
                    net_common_w.wait = 5;
                }
                break;
            }
        }
        break;
    case 3:
        /* Step 3: after 5 frames, start the card check and put up the yes/no box. */
        Ncm_mssage_disp_req(0x35);
        if (--net_common_w.wait == 0) {
            start_card_check();
            net_common_w.step = 4;
            net_common_w.yesNo = 1;
            net_common_w.wait = 10;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 4:
        /* Step 4: "load the file?" (message 3). Yes: load it. No: go to "stop?". While no choice is made the card check
           runs on; when it answers 0 the screen goes to "stop?" as for no card. */
        Ncm_mssage_disp_req(0x35);
        Ncm_mssage_disp_req(3);
        Ncm_menu_disp_req(4);
        if (net_common_w.wait > 0) {
            net_common_w.wait--;
        } else {
            switch (net_yesno_operation_move()) {
            case 0:
                if (step_card_check() != 0) {
                    break;
                }
                net_common_w.cursor = -255;
                goto cancel;
            case 1:
                net_common_w.step = 6;
                net_common_w.timer = 10;
                Ncm_spr_kill(0x200000);
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Net_McWorkInit();
                break;
            case -1:
                net_common_w.cursor = 0;
            cancel:
                net_common_w.sub = 0;
                net_common_w.step = 10;
                net_common_w.wait = 10;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                if (is_confirm_pressed() != 0) {
                    Ncm_spr_kill(0x200000);
                } else {
                    Ncm_spr_kill2(0x200000);
                }
                func_0058D760();
                break;
            }
        }
        break;
    case 6:
        /* Step 6: wait as step 5 does. */
        /* match: step 6 waits as step 5 does, through a jump (its own copy of the wait does not match) */
        goto count_down;
    case 7:
        /* Step 7: load the file. Done: keep six of its settings bytes in the front end's work (byte 0xC76 and the 5
           from 0xC77; what they set is not known yet). Failed: answer -1. */
        Ncm_mssage_disp_req(0x35);
        switch (NetFile_Load()) {
        case 0:
            break;
        case 1:
            net_common_w.step++;
            net_common_w.unk14 = file[F1_US(0xC76, 0xE06)];
            memcpy(net_common_w.unk23, &file[F1_US(0xC77, 0xE07)], 5);
            break;
        case -1:
            result = -1;
            func_0058D760();
            break;
        }
        break;
    case 8:
        /* Step 8: the settings are in: finish after 10 frames. */
        net_common_w.step = 100;
        net_common_w.timer = 10;
        break;
    case 10:
        /* Step 10: after the wait, check the card again (step 200 waits for the answer). */
        Ncm_mssage_disp_req(0x35);
        Ncm_mssage_disp_req(2);
        if (--net_common_w.wait == 0) {
            net_common_w.step++;
            start_card_save(gOptionsWorkMemory[0] + 0x40000);
            net_common_w.step = 200;
        }
        break;
    case 11:
        /* Step 11: say what happened (message 0x98 for a card that was fine, 4 for no card, 0x97 for anything else) and
           ask whether to stop. Yes: step 13. No: step 12. */
        Ncm_mssage_disp_req(0x35);
        switch (net_common_w.cursor) {
        case 0:
            Ncm_mssage_disp_req(NET_MSG(0x98));
            break;
        case -255:
            Ncm_mssage_disp_req(4);
            break;
        default:
            Ncm_mssage_disp_req(NET_MSG(0x97));
            break;
        }
        Ncm_menu_disp_req(4);
        if (net_common_w.wait > 0) {
            net_common_w.wait--;
        } else {
            switch (net_yesno_operation_move()) {
            case 0:
                break;
            case 1:
                net_common_w.step += 2;
                net_common_w.wait = 10;
                Ncm_spr_kill(0x200000);
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                break;
            case -1:
                net_common_w.step++;
                net_common_w.wait = 10;
                if (is_confirm_pressed() != 0) {
                    Ncm_spr_kill(0x200000);
                } else {
                    Ncm_spr_kill2(0x200000);
                }
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                break;
            }
        }
        break;
    case 12:
        /* Step 12: after the wait, start again from step 0. */
        if (--net_common_w.wait == 0) {
            net_common_w.step = 0;
        }
        break;
    case 13:
        /* Step 13: after the wait, answer -1 (stopped). */
        if (--net_common_w.wait == 0) {
            result = -1;
            net_common_w.step = 0;
        }
        break;
    case 20:
        /* Step 20: after 5 frames, put up the yes/no box. */
        Ncm_mssage_disp_req(0x35);
        if (--net_common_w.wait == 0) {
            net_common_w.step++;
            net_common_w.yesNo = 1;
            net_common_w.wait = 8;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 21:
        /* Step 21: "make a file?" (message 5). Yes: step 22. No: go to "stop?". */
        Ncm_mssage_disp_req(5);
        Ncm_menu_disp_req(4);
        Ncm_mssage_disp_req(0x35);
        if (net_common_w.wait > 0) {
            net_common_w.wait--;
        } else {
            switch (net_yesno_operation_move()) {
            case 0:
                break;
            case 1:
                net_common_w.step++;
                Ncm_spr_kill(0x200000);
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                break;
            case -1:
                net_common_w.sub = 0;
                net_common_w.step = 10;
                net_common_w.wait = 5;
                func_0058D760();
                break;
            }
        }
        break;
    case 22:
        /* Step 22: clear the card work. */
        Ncm_mssage_disp_req(0x35);
        net_common_w.step++;
        Net_McWorkInit();
        break;
    case 23:
        /* Step 23: make the file. Done: keep its settings bytes, as step 7 does. Failed: sub 0x2F answers -1; otherwise
           go to "stop?". */
        Ncm_mssage_disp_req(0x35);
        switch (NetFile_Create()) {
        case 0:
            break;
        case 1:
            net_common_w.step++;
            net_common_w.unk14 = file[F1_US(0xC76, 0xE06)];
            memcpy(net_common_w.unk23, &file[F1_US(0xC77, 0xE07)], 5);
            break;
        case -1:
            if (net_common_w.sub == 0x2F) {
                result = -1;
            } else if (net_common_w.sub == 0x35 && net_common_w.wait == 0) {
                net_common_w.sub = 0;
                net_common_w.step = 10;
                net_common_w.wait = 5;
                net_common_w.cursor = 0;
            } else {
                net_common_w.sub = 0;
                net_common_w.step = 10;
                net_common_w.wait = 5;
            }
            func_0058D760();
            break;
        }
        break;
    case 24:
        /* Steps 24 and 25: on to step 8. */
        net_common_w.step++;
        break;
    case 25:
        net_common_w.step = 8;
        break;
    case 0x5A:
        /* Steps 0x5A to 0x5C: show message 6, wait for confirm, then start again from step 0. */
        Ncm_mssage_disp_req(0x35);
        net_common_w.step++;
        net_common_w.wait = 5;
        break;
    case 0x5B:
        Ncm_mssage_disp_req(0x35);
        if (net_common_w.wait > 0) {
            net_common_w.wait--;
        } else {
            Ncm_mssage_disp_req(6);
            if (is_confirm_pressed() != 0) {
                net_common_w.step++;
                net_common_w.wait = 5;
            }
        }
        break;
    case 0x5C:
        Ncm_mssage_disp_req(0x35);
        if (--net_common_w.wait == 0) {
            net_common_w.step = 0;
        }
        break;
    case 100:
    case 101:
    case 102:
        /* Steps 100 to 102: done: clear the work and the pictures and answer 1. */
        Ncm_mssage_disp_req(0x35);
        net_common_w.step = 0;
        result = 1;
        net_common_w.timer = 10;
        Net_work_init_all();
        Ncm_spr_kill_all();
        break;
    case 200:
        /* Step 200: the card's answer, then step 11. */
        Ncm_mssage_disp_req(0x35);
        Ncm_mssage_disp_req(2);
        r = run_card_job();
        if (r != -1) {
            if (r == -251) {
                r = 0;
            }
            net_common_w.cursor = r;
            net_common_w.step = 11;
            net_common_w.yesNo = 1;
            net_common_w.wait = 8;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    }
    return result;
}

/* The connection error message, one frame at a time: after 20 frames it puts up the dialogue box and shows the message
   for the network library's error code (-2, -3, -5 and -81 to -86 each have their own message; which fault each code
   is, such as no cable, is in the message tables, not here). It closes after 600 frames (20 seconds), or when you
   press confirm once the first 120 frames (4 seconds) have passed. The first wait of 20 frames is two thirds of a
   second. Runs every frame while the connect step has failed (connect_to_network). Answers 1 when it has closed. Name:
   worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 ConnError_Show(void) {
    s32 r = 0;

    switch (net_common_w.sub) {
    case 0:
        /* Step 0: clear every picture but the background and wait 20 frames. */
        net_common_w.sub++;
        net_common_w.timer = 0x14;
        Ncm_spr_kill_all_ex_BG();
        break;
    case 1:
        /* Step 1: put up the dialogue box, with 600 frames to show it. */
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
            net_common_w.timer = 0x258;
            Ncm_spr_set_diarog_b();
        }
        break;
    case 2:
        /* Step 2: the message for the error code; close after 600 frames, or on confirm after the first 120. */
        switch (gConnErrorKind[0]) {
        case -2:
            Ncm_err_mssage_disp_req(3);
            break;
        case -3:
            Ncm_err_mssage_disp_req(4);
            break;
        case -5:
            Ncm_err_mssage_disp_req(5);
            break;
        case -81:
            Ncm_err_mssage_disp_req(1);
            break;
        case -82:
            Ncm_err_mssage_disp_req(2);
            break;
        case -83:
            Ncm_err_mssage_disp_req(6);
            break;
        case -84:
            Ncm_err_mssage_disp_req(7);
            break;
        case -85:
            Ncm_err_mssage_disp_req(8);
            break;
        case -86:
            Ncm_err_mssage_disp_req(0xC);
            break;
        }
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
        } else if (net_common_w.timer <= 0x1E0 && is_confirm_pressed() != 0) {
            net_common_w.sub++;
        }
        break;
    case 3:
        /* Step 3: closed (runs on into step 4, which answers 1). */
        net_common_w.sub++;
    case 4:
        r = 1;
        break;
    }
    return r;
}
