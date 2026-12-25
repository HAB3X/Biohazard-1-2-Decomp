/* FILE 2 ONLY | online > lobby > rooms and floors > plaza_select_f2.c */
/* NETWK.BIN, File 2: the step that enters the plaza menu: asks the plaza for its players, then works out what each
   lobby row shows (gLobbyRowScenarios).
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_f2.h"
#include "collection_f2.h"
#include "netwk_f2_screens.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "plaza_select_f2_decls.h"

void Lbs_RefreshLobbyList(s32, s32, void *);
void cnLBS_Read_PlazaJoinUser(u16, void *);

/* PlazaMenu_StepEnter: the step that opens the plaza menu, the screen inside a plaza that lists its lobbies.

   What the player sees: a short wait, then the plaza's lobbies, each with the scenario played there. When the game
   runs it: every frame during this step (PlazaMenu_Run). The steps (w->step2):
     0  clear the screen's pieces, build the menu, and ask the server for the list of lobbies (awaited request 7)
     1  wait for the answer
     2  after a pause (a countdown from 10: 11 frames, about a third of a second): ask who is in the plaza, work out
        which scenarios may be chosen, and note for each of the menu's rows which scenario it shows
        (gLobbyRowScenarios: 0xFF no lobby in that row, 0 a lobby with no scenario, else the scenario's number).
        Row 0 shows scenario 1 when it has a lobby. Then the plaza's allowed scenarios are counted in number order:
        the k-th allowed scenario goes into row k (k from 1) when that row has a lobby, and is dropped when it has
        none. A row that would show scenario 5 is set to 0 when the player may not choose scenario 5. Then the screen
        moves on to its next step.
   Every frame it also marks the screen as one without a pop-up menu (w->unk45A = 0).
   Name: worked out from what it does.

   @bug: the row counter (n) moves on for every allowed scenario, so with more than 7 allowed it runs past the 8
   rows of gLobbyRowScenarios (up to row 11) and reads and may write the bytes after it.

   Games: File 2 only.
   Versions: Japanese. */
void PlazaMenu_StepEnter(NetF2Work *w) {
    u32 mask;
    s32 i;
    s32 n;

    w->unk45A = 0;
    switch (w->step2) {
    case 0:
        w->step2++;
        w->countdown = 10;
        gLobbyArea[0] = 0;
        clear_overlay_callback_pool();
        memset(gLobbyRowScenarios, 0xFF, 8);
        PlazaMenu_Build(w);
        /* No pop-up menu yet; turn the caption lines under the menus on; clear the mark that, when a page of the
           plaza closes, sends the menu back into the first lobby (MemberPage_Run). */
        w->unk45A = 0;
        w->unk454 = 1;
        w->unk1043[0] = 0;
        start_request_timeout();
        w->request = 7;
        Lbs_RefreshLobbyList(0, 7, LobbyList_TakeAnswer);
        break;
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        if (--w->countdown < 0) {
            cnLBS_Read_PlazaJoinUser(cnLbc_CheckInFloorOrder(0), unused_screen_check);
            w->step++;
            w->step2 = 0;
            ScenarioPick_Fill(w);
            memset(gLobbyRowScenarios, 0xFF, 8);
            if (gLobbyRecords[0].status != 0) {
                gLobbyRowScenarios[0] = 1;
            }
            for (i = 1; i < 6; i++) {
                if (gLobbyRecords[i].status == 0) {
                    gLobbyRowScenarios[i] = 0xFF;
                } else {
                    gLobbyRowScenarios[i] = 0;
                }
            }
            mask = PlazaTable_GetScenarioMask(ClassInfo_by39[0] - 1);
            for (i = 1, n = 1; i <= 11; i++) {
                if (mask & (1 << (i - 1))) {
                    if (gLobbyRowScenarios[n] == 0) {
                        gLobbyRowScenarios[n] = i;
                    }
                    n++;
                }
            }
            for (n = 1; n < 6; n++) {
                if (gLobbyRowScenarios[n] != 0 && gLobbyRowScenarios[n] != 0xFF && gLobbyRowScenarios[n] == 5
                    && w->pick[5] == -1) {
                    gLobbyRowScenarios[n] = 0;
                }
            }
        }
        break;
    }
}
