/* FILE 2 ONLY | online > lobby > network settings > network_screens_f2.c */
/* NETWK.BIN, File 2: the network settings screens' own steps: resetting the screens and the two load_overlay_4_or_6
   calls, counting how long a button has been held, starting the screens (their work cleared, their pictures
   loaded), and the DNAS check of the network start (DNAS: Sony's online disc check).
   Games: File 2 only.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "common.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "pad.h"
#include "gamedecl.h"
#include "capcom/lbnet_proto.h"
#include "netwk_cnfwork.h"
#include "engine_files_and_disc_decls.h"
#include "engine_not_sorted_yet_decls.h"
#include "online_lobby_menus_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "capcom/net_mode.h"
#include "net_setup_patch_f1_decls.h" /* match: after the line above: its Net_setBGcolor takes the 0 the check passes */


s32 stub_return_zero(void);

/* Swaps the program part the network screens need into memory. A program part (overlay) is a piece of the game's
   code loaded from the disc only when needed. Mode 0 resets the network screens and loads the web pages' part
   (NETHTTP); mode 1 loads NETDNAS, the part with Sony's disc check (DNAS), for NetSetup_DnasF2; mode 2 loads INSDNAS,
   another DNAS part. Answers 1. The network screens run it when they start and stop their programs; the player sees
   nothing of it but a short load.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Net_ScreensStartStop(s32 mode) {
    if (stub_return_zero() == 0) {
        switch (mode) {
        case 0:
            reset_net_screens(0);
            Net_work_init_all();
            gNetCommonFlags[0] = 0;
            load_overlay_5_and_record();
            break;
        case 1:
            load_overlay_4_or_6(0);
            break;
        case 2:
            load_overlay_4_or_6(1);
            break;
        }
    }
    return 1;
}

/* Answers 1 once one button (bit 0x8000 of the controller's raw button word; which button that is has not been
   checked) has been held for 30 frames in a row, 1 second at 30 a second (*frames counts them, back to 0 when it is
   let go). NetSetup_DnasF2 runs it each frame of the check: holding the button makes the check give up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 count_held_button(s16 *frames) {
    s32 r = 0;

    if (gPadInputPorts->cur & 0x8000) {
        *frames = *frames + 1;
        if (*frames >= 30) {
            r = 1;
        }
    } else {
        *frames = 0;
    }
    return r;
}

/* Always answers 0: a stand-in the game keeps. Net_ScreensStartStop asks it first.
   Called when the network screens start or stop.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
s32 stub_return_zero(void) {
    return 0;
}

/* Clears the network screens' work and loads their pictures: File 2's start_net_screens. Runs when the network screens
   open.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void start_net_screens(void) {
    NetCommonWork *w;

    memset(gNetCnfWork, 0, sizeof(NetCommonWork));
    w = gNetCnfWork;
    NetScreens_LoadTextures(w->tex, w->tex2);
}

/* The DNAS check of the network start, one step a frame: File 2's copy of File 1's NetSetup_Dnas (Monster Hunter 2's
   NetSetup_Dnas). DNAS is Sony's online check that the disc is genuine. The player sees the check's window with its
   progress bar, then either the lobby's next screen or an error. Times are frames at 30 a second.
   It loads the DNAS program (Net_ScreensStartStop 1), waits 30 frames (1 second), fades in the check's screen and
   progress bar, waits 10 and 24 frames more (about 1 second in all), then runs the check (InetDNAS2ConnectNetStart)
   every frame; holding the button count_held_button watches for 1 second sets the check's time to 61, which makes it
   give up. Passed, it fades out and answers 1; failed, the error shows for up to 315 frames (10.5 seconds; confirm
   closes it once the first 105 frames, 3.5 seconds, have passed), then it answers -1. 0 while it runs.
   Step map (net_common_w.step), in the order they run:
     0    load the DNAS program, end any fade, wait 30 frames
     1    clear the check's own step counter, its progress and its state (the state picks how the window looks)
     2, 3 the "screens closed" and "ready" tests (neither waits: both answers are not 0)
     4    fade in over 20 frames, then put up the background, the window, the DNAS picture and the progress bar
     10   after 10 frames: state 1 (checking); then 24 frames more (step 30)
     30   after the 24 frames: on to the check
     5    the check, every frame. Failed: keep the error number, state 2, then steps 15, 9, 8, 100 to 103.
          Passed: state 3, then steps 11 and 20 to 22
     15   after 56 frames (about 2 seconds): state 3
     9    after 45 frames (1.5 seconds): take down the check's pictures, wait 10 frames
     8    after the 10 frames: put up the error window (315 frames to show, confirm allowed after 105)
     100  the error shows (see above)
     101 to 103  fade out over 20 frames, take every picture down, answer -1
     11   after 24 frames (0.8 seconds): take down the progress bar
     20 to 22    fade out over 20 frames, take every picture down, answer 1
   Name: from Monster Hunter 2's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: MH2 0x007D51C0
s32 NetSetup_DnasF2(void) {
    s32 result;
    s32 r;

    result = 0;
    switch (net_common_w.step) {
    case 0:
        /* Step 0: load the DNAS program; wait 30 frames. */
        if (Net_ScreensStartStop(1) != 0) {
            net_common_w.step++;
            Net_setBGcolor(0);
            Net_fade_kill();
            net_common_w.wait = 30;
        }
        break;
    case 1:
        /* Step 1: after the wait, clear the check's step counter (unk3), its progress and its state (unk15). */
        if (--net_common_w.wait == 0) {
            net_common_w.unk3 = 0;
            net_common_w.step++;
            net_common_w.timer = 0;
            net_common_w.unk15 = 0;
        }
        break;
    case 2:
        if (close_net_screens_when_ready() != 0) {
            net_common_w.step++;
        }
        break;
    case 3:
        if (Net_ReadyFlagGet() != 0) {
            net_common_w.step++;
        }
        break;
    case 4:
        /* Step 4: fade in, then put the check's window up. */
        if (Net_fade_execute(0, 20, 0) != 0) {
            net_common_w.timer = 0;
            net_common_w.step = 10;
            net_common_w.wait = 10;
            net_common_w.unk3 = 0;
            net_common_w.unk80 = 0;
            Ncm_spr_BG_set();
            Ncm_spr_set_diarog_b();
            Ncm_spr_DNAS_set();
            Ncm_spr_PRG_BAR_set();
        }
        break;
    case 10:
        /* Step 10: after 10 frames, state 1 and the held-button count cleared; wait 24 frames. */
        if (--net_common_w.wait <= 0) {
            net_common_w.step = 30;
            net_common_w.wait = 24;
            net_common_w.unk15 = 1;
            net_common_w.unkA = 0;
        }
        break;
    case 30:
        /* Step 30: after the 24 frames, run the check. */
        if (--net_common_w.wait <= 0) {
            net_common_w.step = 5;
            net_common_w.wait = 0;
        }
        break;
    case 5:
        /* Step 5: the check itself, with the progress bar (the check moves timer on); a failure keeps the error and
           shows it, a pass goes on to step 11. The held-button count gives up the check after 1 second. */
        if (count_held_button(&net_common_w.unkA) != 0) {
            net_common_w.wait = 61;
        }
        r = InetDNAS2ConnectNetStart((s8 *)&net_common_w.unk3, &net_common_w.wait, &net_common_w.timer);
        if (r < 0) {
            net_common_w.sub = 0;
            net_common_w.step = 15;
            net_common_w.wait = 56;
            net_common_w.unk15 = 2;
            net_common_w.unk3 = 0;
            net_common_w.unk80 = InetDNAS2ConnectGetError();
        } else if (r > 0) {
            net_common_w.sub = 0;
            net_common_w.step = 11;
            net_common_w.wait = 24;
            net_common_w.unk15 = 3;
            net_common_w.unk3 = 0;
        }
        break;
    case 9:
        /* Step 9 (failed): after 45 frames, take down the check's pictures. */
        if (--net_common_w.wait <= 0) {
            net_common_w.step = 8;
            net_common_w.wait = 10;
            net_common_w.timer = 0;
            Ncm_spr_kill(0x4000);
            Ncm_spr_kill(0x8000);
            Ncm_spr_kill(0x2000000);
            Ncm_spr_kill(0x2000);
            Ncm_spr_kill(0x400);
        }
        break;
    case 11:
        /* Step 11 (passed): after 24 frames, take down the progress bar. */
        if (--net_common_w.wait <= 0) {
            net_common_w.step = 20;
            net_common_w.timer = 0;
            net_common_w.wait = 0;
            Ncm_spr_kill(0x2000);
        }
        break;
    case 8:
        /* Step 8 (failed): after 10 frames, put up the error window. */
        if (--net_common_w.wait <= 0) {
            net_common_w.step = 100;
            net_common_w.timer = 315;
            net_common_w.wait = 210;
            Ncm_spr_set_diarog_b();
            Ncm_spr_DNAS_ERR_set();
        }
        break;
    case 15:
        /* Step 15 (failed): after 56 frames, state 3; wait 45 frames. */
        if (--net_common_w.wait <= 0) {
            net_common_w.timer = 0;
            net_common_w.step = 9;
            net_common_w.wait = 45;
            net_common_w.unk15 = 3;
        }
        break;
    case 100:
        /* Step 100: the error shows until its 315 frames run out or, once 105 frames have passed (210 are left),
           confirm is pressed; then fade out. */
        if (--net_common_w.timer <= 0) {
            net_common_w.step++;
        } else if (net_common_w.timer <= net_common_w.wait && is_confirm_pressed() != 0) {
            net_common_w.step++;
        }
        break;
    case 101:
        /* Steps 101 to 103 (failed): fade out, take every picture down, answer -1. */
        if (Net_fade_execute(0, 20, 1) != 0) {
            net_common_w.step++;
        }
        break;
    case 102:
        if (Net_fade_check() != 0) {
            break;
        }
        net_common_w.step++;
        Ncm_spr_kill_all();
        /* fallthrough: on into step 103 */
    case 103:
        result = -1;
        break;
    case 20:
        /* Steps 20 to 22 (passed): fade out, take every picture down, answer 1. */
        if (Net_fade_execute(0, 20, 1) != 0) {
            net_common_w.step++;
        }
        break;
    case 21:
        if (Net_fade_check() != 0) {
            break;
        }
        net_common_w.step++;
        Ncm_spr_kill_all();
        /* fallthrough: on into step 22 */
    case 22:
        result = 1;
        break;
    }
    return result;
}
