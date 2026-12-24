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

   There are 11 scenarios. A scenario is offered when the player's own records say it is unlocked and the lobby
   allows it, or when the lobby forces it on (two tables of bits, one bit a scenario). In: w, the lobby's notes:
   pick[1..11] gets the scenario's number or -1, picks the count, picked the cursor. The loop after it looks for the
   first offered scenario; if none is found in 16 tries the cursor goes to 1.

   Games: File 2 only.
   Versions: Japanese. */
void ScenarioPick_Fill(NetF2Work *w) {
    s32 mask;
    s32 i;
    s32 k;
    s32 j;

    memset(w->pick, -1, sizeof(w->pick));
    w->picks = 0;
    mask = D_00312758[0] >> 1;
    mask &= PlazaTable_GetScenarioMask(ClassInfo_by39[0] - 1);
    mask |= PlazaTable_GetScenarioMask2(ClassInfo_by39[0] - 1);
    for (i = 1; i <= 11; i++) {
        if (mask & (1 << (i - 1))) {
            w->pick[i] = i;
            w->picks++;
        }
    }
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
