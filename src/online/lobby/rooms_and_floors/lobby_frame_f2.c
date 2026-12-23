/* FILE 2 ONLY | online > lobby > rooms and floors > lobby_frame_f2.c */
/* NETWK.BIN, File 2: the lobby's frame (File 1's Lobby_RunFrame in the shared online_front_end_short.c has two
   screens fewer and another keyboard call). */
#include "common.h"
#include "capcom/types_4.h"
#include "prompt_wait_step.h"
#include "lobby_accounts_and_records_decls.h"
#include "online_lobby_decls.h"
#include "online_lobby_keyboard_decls.h"
#include "online_lobby_menus_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "lobby_frame_f2_decls.h"

/* The lobby's frame: takes the pad words, then runs the current lobby screen (0 to 10, or 23). Only screen 5
   passes its result on.
   File 2 only. */
s32 Lobby_RunFrame(void) {
    UsbKbd_Poll();
    f2_D_0062E23E[0] = 0;
    gNetPadPressed[0] = gCtrl[0];
    gNetPad[0] = gCtrlCur[0];
    gNetPadRepeat[0] = gCtrlRepeat[0];
    switch (gLobbyScreen[0]) {
    case 6:
        AccountPage_Run();
        break;
    case 7:
        run_account_screens_frame();
        break;
    case 3:
        Menu_State3Step();
        break;
    case 0:
        FrontEnd_LoadAssets();
        break;
    case 1:
        Lobby_RunFrontEnd();
        break;
    case 4:
        FrontEnd_OpenGameStart();
        break;
    case 5:
        return LobbyConnect_RunStep();
    case 8:
        InetDisconnect_Run();
        break;
    case 9:
        func_005BC370();
        break;
    case 10:
        LobbyPage_Reload();
        break;
    case 0x17:
        FrontEnd_ClearFlags();
        break;
    }
    return 0;
}
