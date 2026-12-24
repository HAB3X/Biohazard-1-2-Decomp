/* BOTH GAMES | game > game flow > room change > game_phase_show_results.c */
/* The phase after a scenario: saves the results from the save screen, then goes on to the next phase. */

#include "game_phase_show_results_decls.h"

/* match: `p` is the step byte's address, taken before the switch (the original keeps it in a3) and used by case
   three's increment. */
/* Phase 13, after a scenario: in session mode 1 it hands over to GamePhase_ShowResultsOnline; otherwise it only
   fades the save picture in and out and goes to phase 15.
   Both games. */
void GamePhase_ShowResults(void) {
    GameState *g;
    s8 *p;

    if (get_session_mode_byte() == 1) {
        GamePhase_ShowResultsOnline();
        return;
    }
    g = D_0023AAD4;
    p = &g->step;
    switch (*p) {
    case 0:
        LevelFade_Stop();
        Fade_ResetAll();
        Backdrop_Init(0);
        Letterbox_Start(1, 1);
        VER(func_1CFC50, TexCache_FreeAll)();
#ifdef VERSION_F2
        if (gOptionsScenario[0] == 0x14) {
            if (D_0023AAD4->unk2A != 0) {
                D_00306659[0] = 1;
            } else {
                D_00306659[0] = 3;
            }
            GamePhase_Enter(GAME_PHASE_LEAVE_GAME);
            break;
        }
#endif
        D_0023AAD4->step++;
        break;
    case 1:
        VER(func_836F70, func_7D4190)();
        D_0023AAD4->step++;
    case 2:
        if (VER(func_837040, func_7D4240)() != 0) {
            D_0023AAD4->step++;
        }
        break;
    case 3:
        (*p)++;
    case 4:
        D_0023AAD4->step++;
        D_0023AAD4->step2 = 1;
        break;
    case 5:
        if (--g->step2 == 0) {
            SaveNotice_LoadPicture();
            AreaFade_Start(0xA);
            D_0023AAD4->step2 = 0xA;
            D_0023AAD4->step++;
        }
        break;
    case 6:
        if (--g->step2 == 0) {
            Fade_ResetAll();
            VER(func_1C0940, Card_SetUpScreenF2)(2, VER(1, 5));
            D_0023AAD4->step++;
        }
        SaveNotice_Draw();
        break;
    case 7:
        if (VER(func_1C0C20, SaveScreen_RunF2)() == 0) {
            D_0023AAD4->step++;
            AreaFade_Start(9);
            D_0023AAD4->step2 = 0xA;
        }
        SaveNotice_Draw();
        break;
    case 8:
        if (--g->step2 == 0) {
            Fade_ResetAll();
            SaveNotice_ReleasePicture();
            D_0023AAD4->step2 = 0xA;
            D_0023AAD4->step++;
        } else {
            SaveNotice_Draw();
        }
        break;
    case 9:
#ifdef VERSION_F2
        if (func_34FD70() == 0) {
            D_00306659[0] = 0;
        } else {
            D_00306659[0] = 3;
        }
        if (D_0023AAD4->unk2A != 0) {
            D_00306659[0] = 1;
        }
#else
        if (func_34CA70() == 0) {
            D_00306659[0] = 0;
            D_0030665B[0] = func_34B0C0(0);
        } else {
            D_0030665B[0] = gOptions.scenario;
        }
#endif
        GamePhase_Enter(GAME_PHASE_LEAVE_GAME);
        break;
    }
}
