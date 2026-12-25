/* FILE 2 ONLY | online > lobby > rooms and floors > enter_levels_steps_f2.c */
/* NETWK.BIN, File 2: the steps that put up the "entering" message, ask the server to enter the levels and leave the
   screen on its answer (File 1 runs its plaza list at this point instead: PlazaList_RunTask in the shared
   online_front_end_small.c).
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_f2.h"
#include "netwk_f2_screens.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "enter_levels_steps_f2_decls.h"

/* Lobby_StepEnterLevels: takes the player from the lobby's entrance into its areas.

   What the player sees: an "entering" message for a moment, then the list of areas, or an error. When the game runs
   it: once a frame during this step, from the lobby's first screen (FrontEnd_RunFirstStep) and after leaving a room
   (dispatch_room_leave_modal). The steps (w->step3):
     0  put the message up and start a countdown from 46, which lasts 47 frames (about 1.6 seconds at 30 a second)
     1  count down
     2  ask the server to let the player in, and start the clock that gives up on a silent server
     3  wait for the answer (Levels_TakeEnterAnswer stores it in w->unk98F and moves to step 4)
     4  answer 1: go back to the lobby's first screen with every step at 0; answer 2 (refused): go to the
        "connection ended" screen with reason 4, a failed request

   File 1 runs its plaza list here instead (PlazaList_RunTask).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Lobby_StepEnterLevels(NetF2Work *w) {
    switch (w->step3) {
    case 0:
        w->step3++;
        create_modal_for_tagged_text(0x14, w->message);
        w->countdown = 0x2E;
        break;
    case 1:
        if (--w->countdown < 0) {
            w->step3++;
        }
        break;
    case 2:
        w->step3++;
        start_request_timeout();
        w->request = 8;     /* the request being waited for: 8, enter the levels (wait_request_or_leave reads it) */
        w->unk98F = 0;      /* no answer yet */
        LobbyReq_EnterLevels(0, 0, 0, Levels_TakeEnterAnswer);
        break;
    case 3:
        wait_request_or_leave();
        break;
    case 4:
        if (w->unk98F == 1) {
            w->unk0 = 1;
            w->unk1 = 0;
            w->step = 0;
            w->step2 = 0;
            w->step3 = 0;
            w->step4 = 0;
            w->unk12[0] = 0;
        } else if (w->unk98F == 2) {
            enter_screen_mode(4);
        }
        break;
    }
}
