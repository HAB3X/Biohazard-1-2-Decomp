/* BOTH GAMES | game > game flow > room change > game_phase_show_results.c */
/* The phase after a scenario: saves the results from the save screen, then goes on to the next phase. */

#include "game_phase_show_results_decls.h"

/* Phase 13, the end of a scenario. Runs once a frame from GameTask_RunPhase. In online play it hands over to
   GamePhase_ShowResultsOnline (the results screen). Offline the player sees only the save picture fade in, the
   memory card save screen, and the picture fade out; then the game leaves for the title screen (phase 15).
   Step map (the step lives in D_0023AAD4->step; step2 counts frames, 30 a second):
   0 stop the fades and clear the screen;
   1-2 start func_836F70's job and wait for func_837040 (not known yet);
   3-4 run on into a one-frame wait;
   5 load the save picture, start area fade 10 and wait 10 frames (a third of a second);
   6 set up the save screen;
   7 run it until it returns 0, then start fade 9;
   8 a third of a second later release the picture;
   9 tell the title screen where to go and leave the game.
   Name: worked out from what it does.
   Written this way so it rebuilds the original exactly; the game plays the same. match: `p` is the step byte's
   address, taken before the switch (the original keeps it in a3) and used by case three's increment.
   Games: Both games.
   Versions: Japanese. */
void GamePhase_ShowResults(void) {
    GameState *g;
    s8 *p;

    /* Online play has its own results screen. */
    if (get_session_mode_byte() == 1) {
        GamePhase_ShowResultsOnline();
        return;
    }
    g = D_0023AAD4;
    p = &g->step;
    switch (*p) {
    /* Stop the fades, clear the backdrop and show the black bars. */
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
    /* Step 1 runs on into this wait. */
    case 2:
        if (VER(func_837040, func_7D4240)() != 0) {
            D_0023AAD4->step++;
        }
        break;
    /* Steps 3 and 4 run on into each other; step 5 follows on the next frame. */
    case 3:
        (*p)++;
    case 4:
        D_0023AAD4->step++;
        D_0023AAD4->step2 = 1;
        break;
    /* Load the save picture and start fading it in. */
    case 5:
        if (--g->step2 == 0) {
            SaveNotice_LoadPicture();
            AreaFade_Start(0xA);
            D_0023AAD4->step2 = 0xA;
            D_0023AAD4->step++;
        }
        break;
    /* Faded in: set up the memory card save screen. */
    case 6:
        if (--g->step2 == 0) {
            Fade_ResetAll();
            VER(func_1C0940, Card_SetUpScreenF2)(2, VER(1, 5));
            D_0023AAD4->step++;
        }
        SaveNotice_Draw();
        break;
    /* Run the save screen until it is done, then start the fade out. */
    case 7:
        if (VER(func_1C0C20, SaveScreen_RunF2)() == 0) {
            D_0023AAD4->step++;
            AreaFade_Start(9);
            D_0023AAD4->step2 = 0xA;
        }
        SaveNotice_Draw();
        break;
    /* Faded out: free the picture. */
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
    /* D_00306659 0 sends the title screen to its intro; D_0030665B takes the scenario (or func_34B0C0(0)). */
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
