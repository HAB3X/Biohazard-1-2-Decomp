/* BOTH GAMES | engine > starting up > task.c */
/* The task slots and the code overlays the tasks live in. A task is one job the game runs once a frame (30 a second):
   the title screen, the game itself, the lobby, the start-up checks. There are 16 slots (tcb_w); each holds the job's
   function, its state (TASK_ values in task.h: free, start, run, wait a number of frames, restart) and an optional
   cleanup function run when the slot is cleared. An overlay is one of the program files in PROG/ (DEMO.BIN, GAME.BIN,
   NETWK.BIN and the rest), loaded into the same memory one at a time; slot 4 holds the task of the overlay in use.
   Games: Both games.
   Versions: Japanese. */
#ifdef VERSION_F2   /* File 2's names for these */
#define D_540080 Screen_GfxReset
#endif
#include "sce.h"
#include "task.h"
#include "options.h"
#include "game.h"
#if defined(VERSION_F1_PAL)
#define OVL_ONLINE 9
#define OVL_OFFLINE 4
#elif defined(VERSION_F1_US)
#define OVL_ONLINE 8
#define OVL_OFFLINE 9
#elif defined(VERSION_F2)
#define OVL_ONLINE 9
#define OVL_OFFLINE 8
#else
#define OVL_ONLINE 7
#define OVL_OFFLINE 8
#endif
#include "game_setup.h"
#include "engine_files_and_disc_decls.h"
#include "engine_starting_up_decls.h"

void D_540080(Task *t);          /* DEMO.BIN */

/* Starts the task fn (a task is one job the game runs once a frame, such as the title screen) in task slot number slot,
   the slot cleared first; it runs from the next frame. The start-up code uses it for the first tasks and the front end.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00125200
void Tsk_Execute(void (*fn)(Task *), s16 slot) {
    Task *t = &tcb_w[slot];

    memset(t, 0, sizeof(Task));
    t->state = TASK_RESUME;
    t->fn = fn;
}

/* Replaces the task in slot number slot with fn: runs the old task's cleanup first, clears the slot, and starts fn from
   the next frame. The go_to_ functions below use it to change what the game is doing (the name's "resident callback
   slot" is the task slot).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void replace_resident_callback_slot(void (*fn)(Task *), s16 slot) {
    Task *t = &tcb_w[slot];

    if (t->onKill != NULL) {
        t->onKill();
    }
    memset(t, 0, sizeof(Task));
    t->fn = fn;
    t->state = TASK_START;
}

/* Ends the task in slot number slot (the name's "resident callback slot"): marks it free, runs its cleanup and clears
   the slot. The start-up sequence uses it when it finishes.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void remove_resident_callback_slot(s16 slot) {
    Task *t = &tcb_w[slot];

    t->state = TASK_FREE;
    if (t->onKill != NULL) {
        t->onKill();
    }
    memset(t, 0, sizeof(Task));
}

/* Clears task slots 0 to 11, running the cleanup of each task that is running, held (state 1) or waiting. Slots 12 to
   15 are kept (the code does not say why; they hold jobs that carry on across screens). return_to_front_end uses it
   when the game goes back to the title.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void clear_resident_callback_slots(void) {
    s32 i;
    Task *t;

    for (i = 0, t = tcb_w; i < TASK_MAX; i++, t++) {
        if (i < 12) {
            switch (t->state) {
            case TASK_RUN:
            case 1:
            case TASK_WAIT:
                if (t->onKill != NULL) {
                    t->onKill();
                }
                break;
            }
            memset(t, 0, sizeof(Task));
        }
    }
}

/* Sets the cleanup function (onKill: the one run when the task in slot number slot is ended). The game and lobby tasks
   set theirs when they start.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void set_callback_slot_cleanup(s16 slot, void (*onKill)(void)) {
    Task *t = &tcb_w[slot];

    t->onKill = onKill;
}

/* Asks for two program parts ("overlays": program files loaded from the disc into the same memory one at a time) to be
   loaded at the start of the next frame (run_frame_tasks loads them): ovl at 0x540000 and ovl2 at 0x6C0000 or 0x820000,
   by the numbers in the list below. One already in use or already asked for is skipped; ovl2 -1 asks for no second one.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void request_overlays(s8 ovl, s8 ovl2) {
    if (ovl != gOptions.ovl54 && gPendingMainOverlay != ovl) {
        gPendingMainOverlay = ovl;
    }
    if (ovl2 != -1 && ovl2 != gOptions.ovl82 && gPendingSecondOverlay != ovl2) {
        gPendingSecondOverlay = ovl2;
    }
}

/* Overlays: 0 SUBMAIN, 1 DEMO, 2 GAME, 3 NETWK (at 0x540000), 4 NETDNAS, 5 NETHTTP (0x6C0000), 6 EDITOR, 7 NETAQ,
   8 SINGLE (0x820000). File 2's: 6 INSDNAS (0x6C0000), no 7, 8 SINGLE, 9 NETAQ. */

/* Goes to the front end (the title screen and its menus): the front end's task (in DEMO.BIN) replaces the one in slot
   4, and DEMO.BIN (overlay 1) is loaded. Runs when you leave a game or the network screens.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void go_to_front_end(void) {
    replace_resident_callback_slot(D_540080, 4);
    request_overlays(1, -1);
}

/* Goes to the front end as go_to_front_end does, but without running the old slot 4 task's cleanup. The start-up
   sequence and return_to_front_end use it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void start_front_end_task(void) {
    Tsk_Execute(D_540080, 4);
    request_overlays(1, -1);
}

/* Starts a game: the game's task (GameTask_Run, in GAME.BIN) replaces the one in slot 4, and GAME.BIN is loaded with
   NETAQ.BIN when playing online (session mode 1) or SINGLE.BIN when offline (mode 0). The title screen and the lobby
   use it when a game starts; you then see the loading screen.
   Name: worked out from what it does.

   How the games differ: NETAQ.BIN is overlay 7 in File 1 and 9 in File 2.

   Games: Both games.
   Versions: Japanese. */
void go_to_game(void) {
    s32 online = get_session_mode_byte();

    replace_resident_callback_slot(D_5CD580, 4);
    if (online == 1) {
#ifdef VERSION_F2
        request_overlays(2, 9);
#else
        request_overlays(2, OVL_ONLINE);
#endif
    } else if (online == 0) {
        request_overlays(2, OVL_OFFLINE);
    }
}

/* Goes to the network screens (connecting and the lobby): their task (run_front_end_task, in NETWK.BIN) replaces the
   one in slot 4, and NETWK.BIN and NETAQ.BIN are loaded. The first call, to get_session_mode_byte, has no effect: its
   answer is thrown away. The title screen uses it when you choose to play online.
   Name: worked out from what it does.

   How the games differ: NETAQ.BIN is overlay 7 in File 1 and 9 in File 2.

   Games: Both games.
   Versions: Japanese. */
void go_to_network_screens(void) {
    get_session_mode_byte();
    replace_resident_callback_slot(D_599570, 4);
#ifdef VERSION_F2
    request_overlays(3, 9);
#else
    request_overlays(3, OVL_ONLINE);
#endif
}

/* Goes back to the network screens through their other task (dispatch_net_frontend_reentry, in NETWK.BIN: it comes back
   into the network screens after a game instead of starting them fresh), with NETWK.BIN and NETAQ.BIN (overlays 3 and
   7). The first call, to get_session_mode_byte, has no effect: its answer is thrown away. File 1's GamePhase_LeaveGame
   uses it after an online game.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void go_to_network_screens_second_task(void) {
    get_session_mode_byte();
    replace_resident_callback_slot(D_599730, 4);
    request_overlays(3, 7);
}

/* Answers the "stop the tasks" mark (D_003063A0). While it is not 0, only the tasks in slots 13 to 15 run, and the
   per-frame drawing jobs and the screen fades stop (run_frame_tasks). No code we have found sets it, so it stays 0 and
   everything runs.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 get_callback_scheduler_gate(void) {
    return D_003063A0[0];
}

/* Runs every frame (30 a second) from the main loop (run_system_frame_step): loads the overlays asked for, then runs
   the tasks, the per-frame drawing jobs (functions other code asks to have run each frame) and the screen fades. A
   task's state moves it on: start and resume become run (the task runs from the next frame); run calls the task;
   restart starts it again; wait counts its timer down a frame at a time, then starts it again; free and held (state 1)
   do nothing. While the game is paused, or while in a game (gOptions.inGame) with gGame.unk1C set (a byte in the game
   state; what sets it is not known yet), only slots 0 to 3 and 13 to 15 run; while get_callback_scheduler_gate answers
   not 0, only 13 to 15, with no drawing jobs or fades.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void run_frame_tasks(void) {
    s32 i;
    s32 lo;
    s32 hi;
    Task *t;
    Task *ovl;
    void (*fn)(Task *);

    /* A main overlay was asked for: load it, and start slot 4's task again from the next frame. */
    if (gPendingMainOverlay != -1) {
        load_overlay(gPendingMainOverlay);
        gOptions.ovl54 = gPendingMainOverlay;
        gPendingMainOverlay = -1;
        ovl = &tcb_w[4];
        fn = ovl->fn;
        memset(ovl, 0, sizeof(Task));
        ovl->fn = fn;
        ovl->state = TASK_START;
    }
    /* A second overlay was asked for: load it. */
    if (gPendingSecondOverlay != -1) {
        load_overlay(gPendingSecondOverlay);
        gOptions.ovl82 = gPendingSecondOverlay;
        gPendingSecondOverlay = -1;
    }
    /* Which slots run: all (lo 16, hi -1), or only those below lo and above hi. */
    if (gGamePaused == 0 && (gOptions.inGame == 0 || gGame.unk1C == 0)) {
        lo = 16;
        hi = -1;
    } else {
        lo = 4;
        hi = 12;
    }
    if (get_callback_scheduler_gate() != 0) {
        lo = 0;
        hi = 12;
    }
    /* Each slot that may run, by its state. */
    for (i = 0, t = tcb_w; i < TASK_MAX; i++, t++) {
        if (i < lo || hi < i) {
            switch (t->state) {
            case TASK_FREE:
                break;
            case TASK_START:
                t->state = TASK_RUN;
                break;
            case TASK_RESUME:
                t->state = TASK_RUN;
                break;
            case TASK_RUN:
                t->fn(t);
                break;
            case 1:
                break;
            case TASK_RESTART:
                t->timer = 0;
                t->state = TASK_START;
                break;
            case TASK_WAIT:
                t->timer--;
                if (t->timer < 0) {
                    t->timer = 0;
                } else if (t->timer == 0) {
                    t->state = TASK_START;
                }
                break;
            }
        }
    }
    /* The drawing callbacks and the fades. */
    if (get_callback_scheduler_gate() == 0) {
        DrawCb_ResetAndRun();
        Fade_StepFullAndArea();
    }
}

/* Does nothing (an empty function). init_title_task and return_to_front_end call it.
   Games: Both games.
   Versions: Japanese. */
void func_001B69B0(void) {
}
