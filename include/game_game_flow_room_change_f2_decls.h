/* FILE 2 ONLY | include > game_game_flow_room_change_f2_decls.h */
#ifndef GAME_GAME_FLOW_ROOM_CHANGE_F2_DECLS_H
#define GAME_GAME_FLOW_ROOM_CHANGE_F2_DECLS_H

#include "common.h"

extern s16 D_0024ADA8;
/* GAME.BIN, File 2: functions between 0x5C0000 and 0x640000. Those under NON_MATCHING behave like the original but do
not match yet. */
extern char D_007526E0[];
extern char D_00752700[];
s32 func_1D6FA0(s32 at);
void func_1D6FE0(s32 at);
void func_1AEDF0(void);
void func_1B7A10(void);
void flPS2VramFullClear(void);
void func_1AC0D0(void);
extern ScreenSprite D_0071B8A8[];
extern ScreenSprite D_0071C280[];
extern ScreenSprite D_0071C28C[];
extern u8 D_0071C390[];
extern char D_00752520[];
extern char D_00752550[];
extern char D_00752580[];
void func_001DAC80(void);
void Results_AddToSystemSave(u8 block);
void ResultScreen_DrawPlayersDifficulty(void);
void ResultScreen_DrawStatsPage(void);
void draw_menu_backdrop_and_border(void);

extern GameState *D_0023AAD0;   /* the game state (File 2 at 0x249AC0) */

void LevelFade_Stop(void);
void Fade_ResetAll(void);
void Backdrop_Init(u32 color);
void Letterbox_Start(s32 a, s32 b);
void TexCache_FreeAll(void);
s32 ResultScreen_RunOnline(void);
void SaveNotice_LoadPicture(void);
void AreaFade_Start(s32);
void Card_SetUpScreenF2(s32 mode, s32 kind);
s32 SaveScreen_RunF2();
void GamePhase_Enter(s8 state);
void SaveNotice_Draw(void);
void SaveNotice_ReleasePicture(void);

extern u8 gLobbyRecord[];
#endif
