/* FILE 2 ONLY | online > lobby > menus > title_wait_f2.c */
/* NETWK.BIN, File 2: step 0 of the boot network task (NetTask_WaitThenStartOnline in boottask_f2.c): wait 30 frames,
   then start the online side. Afterwards the task goes on to step 1, NetTask_Frame.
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
    u8 unk8;                        /* 0x8: the task's step (1 once the online side has started) */
    u8 unk9;                        /* 0x9: the wait's own step: 0 sets the count, 1 counts it down */
    u8 unkA;                        /* 0xA: frames still to wait */
} F2StartTask;

#define START_WAIT_FRAMES 30
#define ACCOUNT_LIST_SIZE 2600  /* 10 accounts of 260 bytes (the list the account screens pick from) */
#define NET_CNF_FILE_SIZE 7148  /* the settings file in memory (also in cnf_work_f2.c) */
#define BROWSER_AREA_OFFSET 0x2FF000    /* where the browser's work area starts in the work memory */
#define LOBBY_WORK_SIZE 32768   /* D_00672AB0's size: what it holds is not known (unknowns.tsv) */

void LobbyRecord_Clear(void);
void *memset(void *, s32, u32);

/* Lobby_WaitThenStartOnline: after a short pause, gets everything ready for going online.

   When the game runs it: once a frame as the first step of the task that runs the online side. It waits 30 frames.
   Then it loads the lobby's letters and pictures, sets the network's mode (the first time only), gets the on-screen
   keyboard and the lobby's word list ready, wipes the list of accounts, the connection settings and the lobby's
   notes, gives the web page viewer its block of memory, and moves the task to its next step.

   Games: File 2 only.
   Versions: Japanese. */
void Lobby_WaitThenStartOnline(F2StartTask *t) {
    switch (t->unk9) {
    case 0:
        t->unkA = START_WAIT_FRAMES;
        t->unk9++;
        break;
    case 1:
        if (--t->unkA == 0) {
            t->unk9 = 0;
            t->unkA = 0;
            set_session_byte_3243CD();
            t->unk8++;
            set_callback_slot_cleanup(4, Lobby_ClearFrameCallbacksF2);
            load_font_and_start_text_list(7);
            begin_immediate_text_list();
            load_named_assets_pair();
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
            D_00313879[0] = 1;
            memset(D_00672AB0, 0, LOBBY_WORK_SIZE);
        }
        break;
    }
}
