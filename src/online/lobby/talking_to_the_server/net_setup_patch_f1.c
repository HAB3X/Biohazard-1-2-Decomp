/* FILE 1 JP/US ONLY | online > lobby > talking to the server > net_setup_patch_f1.c */
/* NETWK.BIN (the online program), File 1: the online disc check (DNAS, Sony's check that the disc is genuine before the
   game goes online) at the start of network play, and the check that lets the player cancel it by holding Start. The
   same code is in Monster Hunter 2's decomp (mh2-decomp, CC0, src/lobby/net_setup_patch.c); the check's name is
   Capcom's, from Monster Hunter 1's symbols (Monster Hunter G has the same code). Start with NetSetup_Dnas.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release (it has no online play). */
#include "capcom/common_9.h"
#include "capcom/pad_2.h"
#include "capcom/net_mode.h"
#include "netwk_cnfwork.h"
#include "net_setup_patch_f1_decls.h"

/* Counts the frames Start is held on the first controller (heldFrames goes back to 0 when it is let go). Answers 1 from
   the 30th frame (1 second at 30 frames a second), else 0; the disc check then cancels. NetSetup_Dnas runs it every
   frame while the check connects.
   Name: from Monster Hunter 1's symbols (Monster Hunter G has the same code).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH2 0x007D5150
// src: MHG 0x002128D0
s32 start_cancel_check(s16 *heldFrames) {
    s32 ret;

    ret = 0;
    if (LoginPad_Held(0) & PAD_START) {
        *heldFrames += 1;
        if (*heldFrames >= 30) {
            ret = 1;
        }
    } else {
        *heldFrames = 0;
    }
    return ret;
}

/* The online disc check (DNAS, Sony's check that the disc is genuine before the game goes online) when network play
   starts, one step a frame. The player sees the screen fade in, a window with a progress bar while the game connects,
   then either the screen fading out (passed: gives back 1) or an error window until they press a button or 10.5 seconds
   pass, then a fade out (failed: gives back -1). Holding Start for a second cancels the check. Gives back 0 while it
   runs. Runs when File 1 starts network play (the network set-up's table of steps calls it). Monster Hunter 2's decomp
   has the same steps.
   The disc check's notes (net_common_w) hold: the step; a frame count (wait) and a timer; the connection's own step
   counter (unk3); the window's state (unk15: set to 0, 1, 2 and 3 as the check goes on; what each shows is not known
   yet); the error number (unk80); and the frames Start is held (unkA).
   Step map (frames at 30 a second): 0 load the disc check's program; 1 wait a second; 2 wait for the network screens to
   close; 3 wait until ready; 4 fade in (20 frames) and show the window, the disc check's pictures and the progress bar;
   10 wait a third of a second; 5 connect; passed: 11, then 20 to 22; failed: 15, 9, 8, then the error 100 to 103.
   Name: from Monster Hunter 2's decomp.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH2 0x007D51C0
s32 NetSetup_Dnas(void) {
    s32 result;
    s32 r;

    result = 0;
    switch (net_common_w.step) {
    case 0:
        /* Step 0: load the disc check's program (mode 1 of Net_LoadOverlay loads overlay 4, NETDNAS); then a black
           background, no fade, and a 1-second wait. */
        if (Net_LoadOverlay(1) != 0) {
            net_common_w.step++;
            Net_setBGcolor(0);
            Net_fade_kill();
            net_common_w.wait = 30;
        }
        break;
    case 1:
        /* Step 1: after the wait, clear the connection's step and progress and set state 0. */
        if (--net_common_w.wait == 0) {
            net_common_w.unk3 = 0;
            net_common_w.step++;
            net_common_w.timer = 0;
            net_common_w.unk15 = 0;
        }
        break;
    case 2:
        /* Step 2: wait for the network screens to close. */
        if (close_net_screens_when_ready() != 0) {
            net_common_w.step++;
        }
        break;
    case 3:
        /* Step 3: wait until the network code says it is ready. */
        if (Net_ReadyFlagGet() != 0) {
            net_common_w.step++;
        }
        break;
    case 4:
        /* Step 4: fade in over 20 frames, then show the background, the large window, the disc check's window and the
           progress bar. */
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
        /* Step 10: a third of a second (10 frames) later, start connecting (state 1). */
        if (--net_common_w.wait <= 0) {
            net_common_w.step = 5;
            net_common_w.unk15 = 1;
            net_common_w.wait = 0;
            net_common_w.unkA = 0;
        }
        break;
    case 5:
        /* Step 5: one step of the connection each frame. Holding Start a second sets the connection's time count
           (wait) to 30; the connection gives up once that count passes 60. */
        if (start_cancel_check(&net_common_w.unkA) != 0) {
            net_common_w.wait = 30;
        }
        r = func_007437E0((s8 *)&net_common_w.unk3, &net_common_w.wait, &net_common_w.timer, 0);
        /* Failed: note the error (D_0023C244) and wait about 2 seconds (56 frames) in state 2. */
        if (r < 0) {
            net_common_w.sub = 0;
            net_common_w.step = 15;
            net_common_w.wait = 56;
            net_common_w.unk15 = 2;
            net_common_w.unk3 = 0;
            net_common_w.unk80 = D_0023C244;
        } else if (r > 0) {
            /* Passed: wait 0.8 seconds (24 frames) in state 3. */
            net_common_w.sub = 0;
            net_common_w.step = 11;
            net_common_w.wait = 24;
            net_common_w.unk15 = 3;
            net_common_w.unk3 = 0;
        }
        break;
    case 9:
        /* Step 9: after 1.5 seconds, take the disc check's window (0x4000, 0x8000), the progress bar (0x2000), the
           large window (0x400) and part 0x2000000 off the screen. */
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
        /* Step 11: after the wait, take the progress bar off and go to the fade out (step 20). */
        if (--net_common_w.wait <= 0) {
            net_common_w.step = 20;
            net_common_w.timer = 0;
            net_common_w.wait = 0;
            Ncm_spr_kill(0x2000);
        }
        break;
    case 8:
        /* Step 8: a third of a second later, show the large window with the error: it stays up to 10.5 seconds (315
           frames); a button closes it after the first 3.5 (when 210 or fewer are left). */
        if (--net_common_w.wait <= 0) {
            net_common_w.step = 100;
            net_common_w.timer = 315;
            net_common_w.wait = 210;
            Ncm_spr_set_diarog_b();
            Ncm_spr_DNAS_ERR_set();
        }
        break;
    case 15:
        /* Step 15: after the wait, a 1.5-second wait (45 frames) in state 3, then step 9. */
        if (--net_common_w.wait <= 0) {
            net_common_w.timer = 0;
            net_common_w.step = 9;
            net_common_w.wait = 45;
            net_common_w.unk15 = 3;
        }
        break;
    case 100:
        /* Step 100: the error shows until its time ends or the player confirms. */
        if (--net_common_w.timer <= 0) {
            net_common_w.step++;
        } else if (net_common_w.timer <= net_common_w.wait && is_confirm_pressed() != 0) {
            net_common_w.step++;
        }
        break;
    case 101:
        /* Step 101: fade out over 20 frames. */
        if (Net_fade_execute(0, 20, 1) != 0) {
            net_common_w.step++;
        }
        break;
    case 102:
        /* Step 102: when the fade has finished, take every picture off; runs on into step 103. */
        if (Net_fade_check() != 0) {
            break;
        }
        net_common_w.step++;
        Ncm_spr_kill_all();
    case 103:
        /* Step 103: failed: answer -1. */
        result = -1;
        break;
    case 20:
        /* Step 20: passed: fade out over 20 frames. */
        if (Net_fade_execute(0, 20, 1) != 0) {
            net_common_w.step++;
        }
        break;
    case 21:
        /* Step 21: when the fade has finished, take every picture off; runs on into step 22. */
        if (Net_fade_check() != 0) {
            break;
        }
        net_common_w.step++;
        Ncm_spr_kill_all();
    case 22:
        /* Step 22: answer 1. */
        result = 1;
        break;
    }
    return result;
}
