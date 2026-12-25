/* FILE 2 ONLY | online > lobby > rooms and floors > lobby_frame_f2.c */
/* NETWK.BIN, File 2: the lobby's frame (File 1's Lobby_RunFrame in the shared online_front_end_short.c has two
   screens fewer and another keyboard call).
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "prompt_wait_step.h"
#include "lobby_accounts_and_records_decls.h"
#include "online_lobby_decls.h"
#include "online_lobby_keyboard_decls.h"
#include "online_lobby_menus_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "lobby_frame_f2_decls.h"

/* Lobby_RunFrame: one frame of the online lobby: reads the controls, then runs whichever lobby screen is up.

   When the game runs it: every frame while the player is in the lobby. It reads the USB keyboard, copies the
   controller's buttons (newly pressed, held, and repeating) for the lobby's use, and runs the screen numbered in
   gLobbyScreen (the lobby's current screen):
     0  load the lobby's pictures          1  the lobby's main screens      3  connect to the lobby server again
     4  start the game                     5  connect (its answer is passed on)
     6  an account's page                  7  the account screens          8  disconnect
     9  the account page's way out: back to the account page, or out of online play (func_005BC370)
     10 reload the lobby page              23 clear the lobby's flags
   Callers: CnfWork_RunLobby and go_to_lobby each frame, and the lobby's task (Lobby_RunTaskFrame).
   Out: screen 5's answer; 0 for every other screen.

   File 1's Lobby_RunFrame (online_front_end_short.c) has two screens fewer and another keyboard call.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Lobby_RunFrame(void) {
    UsbKbd_Poll();
    f2_D_0062E23E[0] = 0;           /* a mark of the lobby, cleared every frame; not named yet */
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
    case 0x17: /* 23 */
        FrontEnd_ClearFlags();
        break;
    }
    return 0;
}
