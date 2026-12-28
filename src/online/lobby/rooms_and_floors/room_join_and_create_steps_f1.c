/* FILE 1 JP/US ONLY | online > lobby > rooms and floors > room_join_and_create_steps_f1.c */
/* Going back to the start of the lobby's room screens. Part of NETWK.BIN, the program the disc loads for the online
   lobby.
   Games: File 1 JP/US only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"

/* FrontEnd_RestartSecondScreen: sends the player back to the start of the plaza menu (front end screen 2, the screen
   inside a plaza), as if just arrived. It closes the chat window and empties its lines (Lb_mix_init_member), puts the
   screen on its first page with all four step numbers at 0, restarts the background exchange with the server, and
   forgets the chosen lobby and room, the lobby list and the cursor's choices. Runs when the server answers the
   front end's start request (FrontEnd_TakeStartAnswer).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void FrontEnd_RestartSecondScreen(void) {
    Lb_mix_init_member();
    D_0062E231[0] = 0;
    gNetFront[0] = 2;
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground((u8 *)gNetFront);
    gLobbyArea[0] = 0;
    gLobbyFloor[0] = 0;
    memset(gLobbyList, 0, F1_US(0x1B30, 0x87F0));
    memset(gLobbySelection, 0, 0x20);
}
