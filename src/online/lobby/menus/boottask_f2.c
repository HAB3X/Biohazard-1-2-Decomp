/* FILE 2 ONLY | online > lobby > menus > boottask_f2.c */
/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in
   src/engine/starting_up/boottask.c, renamed and pointed at File 2's own callees and data. The
   declarations and notes below are that file's.
   Games: File 2 only.
   Versions: Japanese. */
#include "task.h"
#include "common.h"
#include "netwk_f2.h"
#include "netwk_widget.h"
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "netwk_f2_screens.h"
#include "keyboard_functions.h"
#include "gamedecl.h"
#include "engine_starting_up_decls.h"
#include "online_game_session_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "online_lobby_menus_f2_decls.h"
#include "boottask_f2_decls.h"

void Lobby_RunTaskFrame(Task *t);
void NetTask_Frame(Task *t);
void BootTask_Connect(Task *t);

s32 CnfWork_Start(s32);

/* NetTask_WaitThenStartOnline: the task that runs the network settings screens. Step 0 waits a moment and gets the
   online side ready (Lobby_WaitThenStartOnline); step 1 then runs every frame (NetTask_Frame). In: t, the task.
   No call to it and no table naming it was found in the code; it is a task, started by its address.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void NetTask_WaitThenStartOnline(Task *t) {
    switch (t->step) {
    case 0:
        Lobby_WaitThenStartOnline(t);
        break;
    case 1:
        NetTask_Frame(t);
        break;
    }
}

/* NetTask_ConnectAndRun: the task that runs the online lobby. Step 0 connects (BootTask_Connect); step 1 then runs
   the lobby every frame (Lobby_RunTaskFrame). In: t, the task.
   No call to it and no table naming it was found in the code; it is a task, started by its address.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void NetTask_ConnectAndRun(Task *t) {
    switch (t->step) {
    case 0:
        BootTask_Connect(t);
        break;
    case 1:
        Lobby_RunTaskFrame(t);
        break;
    }
}

/* BootTask_Connect: gets the lobby going after the network settings are chosen.

   In: t, the task; its sub is the part reached. Part 0 sets the scenario to "none" and carries straight on. Part 1
   names the job to run when the task ends (Lobby_ClearFrameCallbacksF2, which stops the lobby's every-frame jobs),
   loads the lobby's letters, sets the network's mode (the first time only), opens the lobby's file of pictures and
   sounds, and leaves any earlier online session. Part 2 waits until the old connection is closed, then moves the
   task to its next step, stores two values for the network screens and sets the lobby's screens up.
   Runs every frame of NetTask_ConnectAndRun's step 0, until the lobby is connected.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void BootTask_Connect(Task *t) {
    s32 r;

    switch (t->sub) {
    /* Part 0: no scenario chosen yet. */
    case 0:
        t->sub++;
        gOptionsScenario[0] = 0xFFFF;
        /* fallthrough */
    case 1:
        set_callback_slot_cleanup(4, Lobby_ClearFrameCallbacksF2);
        load_font_and_start_text_list(7);
        /* D_0023C270: the "network mode set" mark (network_front_end.c tests it too). */
        if (D_0023C270 == 0) {
            configure_network_backend();
            D_0023C270 = 1;
        }
        open_lobby_afs();
        leave_online_session();
        t->sub++;
        break;
    case 2:
        if ((r = close_lobby_socket()) != 0) {
            t->step++;
            t->sub = 0;
            /* 100 into D_0031F866 (a count the connecting screen raises by 2 each frame a button is held; what 100
               starts is not known yet), and the closing's answer into D_0031F868. */
            D_0031F866[0] = 0x64;
            D_0031F868[0] = r;
            FrontEnd_Setup();
        }
        break;
    }
}

/* NetTask_Frame: one frame of the network settings screens: reads the USB keyboard, then runs the screens.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void NetTask_Frame(Task *t) {
    kbdExecServer_flag_clear();
    kbdExecServer();
    CnfWork_Start((s32)t);
}
