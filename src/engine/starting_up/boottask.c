/* BOTH GAMES | engine > starting up > boottask.c */
/* The first task: started by the frame loop, it loads SUBMAIN.BIN and starts the game. */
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

#ifdef VERSION_F2
void MemcardInit(void);
#else
void MemcardInit(void);
#endif
void reset_front_end_graphics(void);

void init_boot_task(Task *t);
void run_boot_step(Task *t);

/* The task's function: the set-up on the first frame, then the boot sequence.
   Both games. */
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

/* Loads SUBMAIN.BIN (overlay 0) and starts the memory card, the text and the common sounds; File 1 also starts the
   vibration task.
   Both games. */
void init_boot_task(Task *t) {
    t->step++;
    t->sub = 0;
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
#ifdef VERSION_F2
    flSetRenderState(RS_BG_COLOR, 0xFF000000);
#endif
}

/* Runs a step of loading the DNAS patch until it answers, and keeps the answer.
   File 1 only. */
void UpdatePatch_Poll(void) {
    if (gUpdatePatchResult == 0) {
        gUpdatePatchResult = UpdatePatch_LoadStep();
    }
}

/* Loads overlay 4 and resets the DNAS patch loading.
   File 1 only. */
void load_dnas_overlay_and_reset_patch(void) {
    load_netdnas_overlay();
    PatchLoadinDNAS_Init();
}

/* Starts the front end and loads the demo's shared textures.
   Both games. */
void init_transition_frontend(void) {
    reset_front_end_graphics();
    load_demo_shared_textures();
}

/* NOT USED BY FILE 2: its own is in engine/not_sorted_yet/stubs_f2.c. */
/* The boot sequence: controllers, memory card, hard disk, then the logos, then the title (DEMO.BIN).
   File 1 only. */
void run_boot_sequence(Task *t) {
    switch (t->sub) {
    case 0:
        if ((s8)poll_pad_identify() != -1) {
            t->sub++;
        }
        break;
    case 1:
        if (run_hdd_check_screen(t) == 0) {
            t->sub++;
        }
        break;
    case 2:
        Card_SetUpScreen(0, 0);
        t->sub = 4;
        break;
    case 3:
        t->sub++;
        break;
    case 4:
        if (SaveScreen_Run() == 0) {
            t->count = 0x80;
            AreaFade_Start(8);
            t->sub++;
        }
        break;
    case 5:
        init_transition_frontend();
        load_dnas_overlay_and_reset_patch();
        gUpdatePatchResult = 0;
        t->sub++;
        AreaFade_Start(8);
        break;
    case 6:
        if (UsbKb_RunSetupStep() == 0) {
            t->sub++;
        }
        break;
    case 7:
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
    case 10:
        if (gUpdatePatchResult == 0) {
            UpdatePatch_Poll();
            return;
        }
        start_session_options();
        flSetRenderState(RS_BG_COLOR, 0xFF000000);
        Fade_ResetAll();
        start_front_end_task();
        remove_resident_callback_slot(0);
        break;
    }
    if (t->sub >= 7 && t->sub < 10) {
        UpdatePatch_Poll();
    }
}

/* Runs the boot sequence for the task.
   Both games. */
void run_boot_step(Task *t) {
    run_boot_sequence(t);
}
