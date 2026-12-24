/* BOTH GAMES | include > front_end_setup_f2_decls.h */
#ifndef FRONT_END_SETUP_F2_DECLS_H
#define FRONT_END_SETUP_F2_DECLS_H

#include "common.h"

void invoke_overlay_callbacks(void);
void FriendBuffer_Clear(void);
void Menu_SetUpBackdropWidgets(void);
extern u8 D_0024B38C;
extern s32 D_00635844[];
void draw_overlay_rectangles();
s32 func_1BBD90();
s32 flReleaseTextureHandle_NOWAITDMA(u32 handle);
extern s8 gLobbyScreenStep[];
extern s8 D_0062E237[];
void cpn_GetCNData(void);
void Loading_DrawPictureThrice(void);
void Lobby_LoadFontAndDictionary(void);
void FrontEnd_ClearFade(void);
extern s32 draw_overlay_pool_and_avatars[];
void init_lobby_avatar_workspace(void);
void Lobby_InitKeyboard(void);
void AccountScreens_Restart(void);
void fade_screen_out(s32 id, s32 a1);
s32 load_lobby_dictionary_into_workspace(void);
s32 flReloadTexture(s32, s32 *);
s32 rescache_lookup_current(s32);
extern s32 D_006357F0[];
extern u8 D_00696DD0[];
void reset_typing_engine(void);
void release_models_and_motion_caches(void);

#endif
