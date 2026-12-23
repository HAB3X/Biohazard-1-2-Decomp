/* BOTH GAMES | include > game_game_flow_room_change_f2_decls.h */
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
void func_005D1D60(void);
void func_005D2710(void);
void draw_menu_backdrop_and_border(void);

#endif
