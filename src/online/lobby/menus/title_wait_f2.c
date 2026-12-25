/* FILE 2 ONLY | online > lobby > menus > title_wait_f2.c */
/* NETWK.BIN, File 2: step 0 of the boot network task (NetTask_WaitThenStartOnline in boottask_f2.c): wait 30 frames
   (1 second), then start the online side. Afterwards the task goes on to step 1, NetTask_Frame.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "options.h"
#include "room_change_decls.h"
#include "engine_starting_up_decls.h"
#include "engine_text_decls.h"
#include "online_game_session_decls.h"
#include "online_lobby_menus_decls.h"
#include "online_lobby_menus_f2_decls.h"
#include "title_wait_f2_decls.h"

typedef struct {
    u8 unk0[8];
    u8 taskStep;                     /* 0x8: the task's step (1 once the online side has started) */
    u8 waitStep;                     /* 0x9: the wait's own step: 0 sets the count, 1 counts it down */
    u8 waitFrames;                   /* 0xA: frames still to wait */
} F2StartTask;

#define START_WAIT_FRAMES 30
#define ACCOUNT_LIST_SIZE 2600  /* 10 accounts of 260 bytes (the list the account screens pick from) */
#define NET_CNF_FILE_SIZE 7148  /* the settings file in memory (also in cnf_work_f2.c) */
#define BROWSER_AREA_OFFSET 0x2FF000    /* where the browser's work area starts in the work memory */
#define LOBBY_WORK_SIZE 32768   /* D_00672AB0's size: what it holds is not known (unknowns.tsv) */

void LobbyRecord_Clear(void);
void *memset(void *, s32, u32);

/* Lobby_WaitThenStartOnline: after a short pause, gets everything ready for going online.

   When the game runs it: once a frame as the first step of the task that runs the online side, after the player
   picks network play; the player sees a short pause. It waits 30 frames (1 second at 30 a second).
   Then it loads the lobby's letters and pictures, sets the network's mode (the first time only), gets the on-screen
   keyboard and the lobby's word list ready, wipes the list of accounts, the connection settings and the lobby's
   notes, gives the web page viewer its block of memory, and moves the task to its next step.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Lobby_WaitThenStartOnline(F2StartTask *t) {
    switch (t->waitStep) {
    case 0:
        t->waitFrames = START_WAIT_FRAMES;
        t->waitStep++;
        break;
    case 1:
        /* Count down; at 0, start the online side. */
        if (--t->waitFrames == 0) {
            t->waitStep = 0;
            t->waitFrames = 0;
            /* Set an options mark to 1 (set_session_byte_3243CD; what reads the mark is not known yet) and move
               the task on. Then tell the task what to do when it is ended: clear the lobby's every-frame jobs. */
            set_session_byte_3243CD();
            t->taskStep++;
            set_callback_slot_cleanup(4, Lobby_ClearFrameCallbacksF2);
            load_font_and_start_text_list(7);
            begin_immediate_text_list();
            load_named_assets_pair();
            /* The network's mode is set only once per power-on: a mark remembers it was done. */
            if (D_0023C270 == 0) {
                configure_network_backend();
                D_0023C270 = 1;
            }
            Lobby_InitKeyboard();
            LobbyRecord_Clear();
            load_lobby_dictionary_into_workspace();
            memset(gAccountList, 0, ACCOUNT_LIST_SIZE);
            memset(CNFile, 0, NET_CNF_FILE_SIZE);
            Browser_SetWorkArea((u8 *)(gOptions.workMemory + BROWSER_AREA_OFFSET));
            /* Set a mark of the online side (what reads it is not known yet). Then wipe the lobby's 32 KB of
               notes. */
            D_00313879[0] = 1;
            memset(D_00672AB0, 0, LOBBY_WORK_SIZE);
        }
        break;
    }
}
