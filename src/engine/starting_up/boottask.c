/* BOTH GAMES | engine > starting up > boottask.c */
/* The boot task, the first task the frame loop starts (a task is a job the game runs once a frame): it loads
   SUBMAIN.BIN, checks the controllers, the hard disk and the memory card, shows the three logos and starts the title
   (the front end). Its first frame runs init_boot_task; every frame after that runs the boot sequence.
   Games: Both games.
   Versions: Japanese. */
#ifdef VERSION_F2   /* File 2's names for these */
#define run_boot_sequence Boot_RunStep
#define load_demo_shared_textures load_init_tex_pictures
#endif
#include "capcom/render_state.h"
#include "task.h"
#include "actor_step.h"
#include "gamedecl.h"
#include "engine_controllers_and_keyboard_decls.h"
#include "engine_files_and_disc_decls.h"
#include "engine_memory_cards_decls.h"
#include "engine_not_sorted_yet_decls.h"
#include "engine_sound_decls.h"
#include "engine_starting_up_decls.h"
#include "src/game/game_flow/room_change/game_phases.h"

/* Used by the US and PAL code below only. */
#include "options.h"
void func_0019FEC0(void);

#ifdef VERSION_F2
void MemcardInit(void);
#else
void MemcardInit(void);
#endif
void reset_front_end_graphics(void);

#ifdef VERSION_F1_US
#define LAST_BOOT_STEP 12
#else
#define LAST_BOOT_STEP 10
#endif

void init_boot_task(Task *t);
void run_boot_step(Task *t);
#define NETDNAS_ARG

/* The boot task's function, run once a frame by the frame loop (run_system_frame_step): the set-up on the first frame,
   then the boot sequence.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void run_boot_task(Task *t) {
    switch (t->step) {
    case 0:
        init_boot_task(t);
        break;
    case 1:
        run_boot_step(t);
        break;
    }
}

/* The boot task's first frame: loads SUBMAIN.BIN (overlay 0, a part of the program loaded when needed), starts the
   memory card code, the text and the common sounds, and sets one player. It also names the clean-up job that runs
   when the task ends (BootTask_End in File 1, release_list_screen_assets in File 2).
   Name: worked out from what it does.

   How the games differ: File 1 also starts the vibration task (controller rumble); File 2 sets a black background.

   Games: Both games.
   Versions: Japanese. */
void init_boot_task(Task *t) {
    t->step++;
    t->sub = 0;
#ifdef VERSION_F2_PAL
    func_0019FEC0();
#endif
    load_overlay(0);
#ifdef VERSION_F2
    set_callback_slot_cleanup(0, release_list_screen_assets);
    MemcardInit();
#else
    set_callback_slot_cleanup(0, BootTask_End);
    MemcardInit();
    Tsk_Execute(run_vibration_task, 14);
#endif
    gPlayerCount = 1;
    select_font6_reset_text_workspace();
    load_common_sound_bank();
#if defined(VERSION_F2_PAL)
    gOptions.unkCE = 1;
#elif defined(VERSION_F1_US_V2_00) || defined(VERSION_F1_PAL)
    if (gOptions.unk3 == 2) {
        gOptions.unkCE = 1;
    }
#endif
#ifdef VERSION_F2
    flSetRenderState(RS_BG_COLOR, 0xFF000000);
#endif
}

/* Runs one step of loading the update patch until it gives an answer, and keeps the answer (gUpdatePatchResult). The
   update patch is up to 32 KB of fixes to the game's code, downloaded online and kept in the save; the DNAS code
   decodes it (UpdatePatch_LoadStep). The boot sequence runs it each frame while the logos show.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void UpdatePatch_Poll(void) {
    if (gUpdatePatchResult == 0) {
        gUpdatePatchResult = UpdatePatch_LoadStep();
    }
}

/* Loads NETDNAS.BIN (overlay 4, the DNAS disc check's program) and starts the update patch loading from the beginning.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void load_dnas_overlay_and_reset_patch(void) {
    load_netdnas_overlay(NETDNAS_ARG);
    PatchLoadinDNAS_Init();
}

/* Sets the front end's pictures up again and loads the demo's shared pictures, ready for the title. File 1's boot
   sequence runs it after the memory card check (step 5); File 2's runs it first, once a controller is found (step 0
   or 11), before the hard disk and memory card checks.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void init_transition_frontend(void) {
    reset_front_end_graphics();
    load_demo_shared_textures();
}

/* NOT USED BY FILE 2: its own is in engine/not_sorted_yet/stubs_f2.c. */
/* File 1's boot sequence, one step a frame after the boot task's first frame: the controllers, the hard disk check, the
   memory card check (it loads the save), then three logos of 128 frames each (about 4 seconds at 30 a second), while
   the update patch loads, then the title (DEMO.BIN, the front end task).

   Step map (t->sub): 0 find the controllers; 1 the hard disk check screen; 2 set the memory card screen up (step 3 is
   skipped); 4 the memory card screen; 5 ready the front end and the patch; 6 the USB keyboard; 7, 8 and 9 the three
   logos; 10 wait for the patch, then start the title.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void run_boot_sequence(Task *t) {
    switch (t->sub) {
    case 0:
        /* Step 0: wait until the controllers are found. */
        if ((s8)poll_pad_identify() != -1) {
            t->sub++;
        }
        break;
    case 1:
        /* Step 1: the hard disk check screen, until it ends. */
        if (run_hdd_check_screen(t) == 0) {
            t->sub++;
        }
        break;
    case 2:
        /* Step 2: set the memory card screen up for the start-up check; on to step 4. */
        Card_SetUpScreen(0, 0);
        t->sub = 4;
        break;
    case 3:
        /* Step 3: not reached. */
        t->sub++;
        break;
    case 4:
        /* Step 4: the memory card screen, until it ends; then fade and start the 128-frame count. */
        if (SaveScreen_Run() == 0) {
            t->count = 0x80;
            AreaFade_Start(8);
            t->sub++;
        }
        break;
    case 5:
        /* Step 5: ready the front end, load the disc check program, start the patch loading. */
        init_transition_frontend();
        load_dnas_overlay_and_reset_patch();
        gUpdatePatchResult = 0;
        t->sub++;
        AreaFade_Start(8);
        break;
    case 6:
        /* Step 6: set up a USB keyboard, if one is there. */
        if (UsbKb_RunSetupStep() == 0) {
            t->sub++;
        }
        break;
#ifdef VERSION_F1_US   /* five logos on an unchanged background */
    case 7:
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
            Logo_Draw(1);
            Backdrop_DrawBarsAndFade();
        } else {
            t->sub++;
            t->count = 0x80;
            AreaFade_Start(8);
        }
        break;
    case 8:
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
            Logo_Draw(2);
            Backdrop_DrawBarsAndFade();
        } else {
            t->sub++;
            t->count = 0x80;
            AreaFade_Start(8);
        }
        break;
    case 9:
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
            Logo_Draw(4);
            Backdrop_DrawBarsAndFade();
        } else {
            t->sub++;
            t->count = 0x80;
            AreaFade_Start(8);
        }
        break;
    case 10:
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
            Logo_Draw(5);
            Backdrop_DrawBarsAndFade();
        } else {
            t->sub++;
            t->count = 0x80;
            AreaFade_Start(8);
        }
        break;
    case 11:
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
            Logo_Draw(3);
            Backdrop_DrawBarsAndFade();
        } else {
            t->sub++;
        }
        break;
#else
    case 7:
        /* Step 7: logo 3 on black for 128 frames; a fade starts 20 frames before the end. */
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
            flSetRenderState(RS_BG_COLOR, 0xFF000000);
            Logo_Draw(3);
            Backdrop_DrawBarsAndFade();
        } else {
            t->sub++;
            t->count = 0x80;
            AreaFade_Start(8);
        }
        break;
    case 8:
        /* Step 8: logo 1 on black, the same way; then a white background. */
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
            flSetRenderState(RS_BG_COLOR, 0xFF000000);
            Logo_Draw(1);
            Backdrop_DrawBarsAndFade();
        } else {
            t->sub++;
            t->count = 0x80;
            flSetRenderState(RS_BG_COLOR, -1);
            AreaFade_Start(8);
        }
        break;
    case 9:
        /* Step 9: logo 2 on white, the same way; then back to black. */
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
            flSetRenderState(RS_BG_COLOR, -1);
            Logo_Draw(2);
            Backdrop_DrawBarsAndFade();
        } else {
            flSetRenderState(RS_BG_COLOR, 0xFF000000);
            t->sub++;
        }
        break;
#endif
    case LAST_BOOT_STEP:
        /* Step 10: once the patch has loaded, start the session options and the title (the front end task); the boot
           task ends. */
        if (gUpdatePatchResult == 0) {
            UpdatePatch_Poll();
            return;
        }
        start_session_options();
#ifndef VERSION_F1_US
        flSetRenderState(RS_BG_COLOR, 0xFF000000);
#endif
        Fade_ResetAll();
        start_front_end_task();
        remove_resident_callback_slot(0);
        break;
    }
    /* While the logos show, the patch loads a step a frame. */
    if (t->sub >= 7 && t->sub < LAST_BOOT_STEP) {
        UpdatePatch_Poll();
    }
}

/* Each frame after the boot task's first: runs the boot sequence.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void run_boot_step(Task *t) {
    run_boot_sequence(t);
}
