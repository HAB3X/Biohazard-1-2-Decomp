/* FILE 2 ONLY | online > lobby > menus > boottask_f2.c */
/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in
   src/engine/starting_up/boottask.c, renamed and pointed at File 2's own callees and data. The
   declarations and notes below are that file's. */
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

/* A network task: runs Lobby_WaitThenStartOnline, then NetTask_Frame.
   File 2 only. */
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

/* The task func_001B7A10 puts in slot 4: connects (BootTask_Connect), then runs Lobby_RunTaskFrame.
   File 2 only. */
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

/* The task's first step: sets the network up, connects, then keeps the result in D_0031F868 and goes on.
   File 2 only. */
void BootTask_Connect(Task *t) {
    s32 r;

    switch (t->sub) {
    case 0:
        t->sub++;
        gOptionsScenario[0] = 0xFFFF;
        /* fallthrough */
    case 1:
        set_callback_slot_cleanup(4, Lobby_ClearFrameCallbacksF2);
        load_font_and_start_text_list(7);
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
            D_0031F866[0] = 0x64;
            D_0031F868[0] = r;
            FrontEnd_Setup();
        }
        break;
    }
}

/* Step 1 of the boot task's network task, every frame: reads the USB keyboard (kbdExecServer_flag_clear lets
   kbdExecServer read it again), then runs the network settings screens.
   File 2 only. */
void NetTask_Frame(Task *t) {
    kbdExecServer_flag_clear();
    kbdExecServer();
    CnfWork_Start((s32)t);
}
