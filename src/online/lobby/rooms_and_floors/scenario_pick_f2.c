/* FILE 2 ONLY | online > lobby > rooms and floors > scenario_pick_f2.c */
/* The list of scenarios a player can choose when making a room in the lobby. Part of NETWK.BIN, the program the disc
   loads for the online lobby.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_f2.h"
#include "collection_f2.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "lobby_rooms_and_floors_f2_decls.h"
#include "scenario_pick_f2_decls.h"


/* ScenarioPick_Fill: works out which scenarios (levels) the player may choose for an online game, and puts the
   cursor on the first.

   There are 11 scenarios. A scenario is offered when the player's own records say it is unlocked and the plaza
   allows it, or when the plaza forces it on. Each of the three is a mask: a number with one on/off switch (bit) per
   scenario, bit 0 for scenario 1. In: w, the front end's work: its list of picks gets, for each scenario 1 to 11, the
   scenario's number when offered or -1; it also keeps how many are offered and the cursor's place. The loop after it
   looks for the first offered scenario, from scenario 1 up; if none is found in 17 tries the cursor goes to 1. At the
   end it keeps the scenario under the cursor as the choice (w->unk6) and puts the list's cursor at the top.
   Runs when the plaza menu opens (PlazaMenu_StepEnter) and when a room's rules are read (RoomEntry_ReadRules).
   Name: worked out from what it does.

   @bug: with no scenario offered, the search runs on past scenario 11 (to place 18), reading whatever the lobby's
   notes hold after the list, and may put the cursor there. Its wrap-round (back to 11 below 1) can never happen,
   as the place only counts up.

   Games: File 2 only.
   Versions: Japanese. */
void ScenarioPick_Fill(NetF2Work *w) {
    s32 mask;
    s32 i;
    s32 k;
    s32 j;

    memset(w->pick, -1, sizeof(w->pick));
    w->picks = 0;
    /* Offered: unlocked in the player's records and allowed here, or forced on by the lobby. */
    mask = D_00312758[0] >> 1;
    mask &= PlazaTable_GetScenarioMask(ClassInfo_by39[0] - 1);
    mask |= PlazaTable_GetScenarioMask2(ClassInfo_by39[0] - 1);
    for (i = 1; i <= 11; i++) {
        if (mask & (1 << (i - 1))) {
            w->pick[i] = i;
            w->picks++;
        }
    }
    /* Find the first offered scenario (see the @bug above). */
    for (j = 1, k = 0; w->pick[j] < 0; ) {
        j++;
        if (j <= 0) {
            j = 0xB;
        }
        k++;
        if (k > 0x10) {
            j = 1;
            break;
        }
    }
    w->picked = j;
    w->unk6 = w->pick[w->picked];
    w->unk4 = 0;
}
