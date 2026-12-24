/* FILE 2 ONLY | online > lobby > menus > front_end_setup_f2.c */
/* NETWK.BIN, File 2: setting the online front end up and taking it down: its work, sound, palette and pictures, the
   connecting state, the way into the game start screen and the image heap. */
#include "common.h"
#include "capcom/render_state.h"
#include "netwk_f2.h"
#include "netwk_widget.h"
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "netwk_f2_screens.h"
#include "actor_step.h"
#include "game_setup.h"
#include "engine_not_sorted_yet_decls.h"
#include "engine_pictures_and_textures_decls.h"
#include "engine_starting_up_decls.h"
#include "engine_text_decls.h"
#include "lobby_accounts_and_records_decls.h"
#include "online_lobby_decls.h"
#include "lobby_talking_to_the_server_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "online_lobby_web_pages_pictures_decls.h"
#include "lobby_friends_and_mail_f2_decls.h"
#include "front_end_setup_f2_decls.h"

s32 register_unique_render_callback_up(s32 *);
void LobbyRecord_Clear(void);
void AskRom_SetDictionary(s32, void *);
void Lobby_GetTimeLimit(u8 *);
s32 FrontEnd_RunFrame();
s32 get_boot_state(void);
s32 Widget_ScrollTexture(s32 *);

/* Resets the screen's graphics and turns the font back on.
   File 2 only. */
void Screen_GfxReset(void) {
    close_browser_and_restore_font();
    load_eighth_font_into_own_block();
    set_active_font_render_flag(1);
}

/* Runs the connecting screen.
   File 2 only. */
void Menu_State3Step(void) {
    s8 *w = (s8 *)gNetFront;
    s32 r;

    f2_D_0062E23E[0] = 1;
    switch (gLobbyScreenStep[0]) {
    case 0:
        LobbyConnect_Reset();
        w[0x41B]++;
        break;
    case 1:
        r = poll_lobby_connect();
        if (r < 0) {
            clear_overlay_callback_pool();
            arm_screen_state1_mode7();
        } else if (r != 0) {
            w[0x41A] = 0;
            w[0x41B] = 0;
            w[0x41C] = 0;
            w[0x41D] = 0;
            clear_overlay_callback_pool();
        }
        break;
    case 2:
        break;
    }
    invoke_overlay_callbacks();
}

/* Clears the online front end's two state flags.
   File 2 only. */
void FrontEnd_ClearFlags(void) {
    gLobbyScreen[0] = 0;
    gLobbyScreenStep[0] = 0;
}

/* Sets the online front end up from scratch: clears its work, sets up sound, palette, avatars and overlay callbacks,
   and installs draw_overlay_pool_and_avatars as the render callback.
   File 2 only. */
void FrontEnd_Setup(void) {
    *(s8 *)0x3137A0 = 0;
    memset(gNetFront, 0, 0x79F4);
    FrontEnd_ClearFade();
    fade_screen_out(0, 1);
    set_background_colour(0);
    D_0062E237[0] = 1;
    init_lobby_avatar_workspace();
    clear_overlay_callback_pool();
    Menu_SetUpBackdropWidgets();
    Loading_DrawPictureThrice();
    Lobby_LoadFontAndDictionary();
    reset_net_session_state();
    clear_frame_callbacks();
    register_unique_render_callback_up(draw_overlay_pool_and_avatars);
    Lobby_InitKeyboard();
    reset_typing_engine();
    FriendBuffer_Clear();
    cpn_GetCNData();
    FriendTimers_Fill();
    AccountScreens_Restart();
}

/* Sets the online front end up again without reloading the lobby connection's data.
   File 2 only. */
void FrontEnd_Restart(void) {
    LobbyRecord_Clear();
    *(s8 *)0x3137A0 = 0;
    memset(gNetFront, 0, 0x79F4);
    FrontEnd_ClearFade();
    fade_screen_out(0, 1);
    set_background_colour(0);
    D_0062E237[0] = 1;
    init_lobby_avatar_workspace();
    clear_overlay_callback_pool();
    Menu_SetUpBackdropWidgets();
    Loading_DrawPictureThrice();
    Lobby_LoadFontAndDictionary();
    reset_net_session_state();
    clear_frame_callbacks();
    register_unique_render_callback_up(draw_overlay_pool_and_avatars);
    Lobby_InitKeyboard();
    reset_typing_engine();
    AccountScreens_Restart();
}

/* Loads the front end's picture, font and conversion dictionary, a step a frame.
   File 2 only. */
void FrontEnd_LoadAssets(void) {
    u8 *w = (u8 *)gNetFront;
    s32 assets;

    switch (gLobbyScreenStep[0]) {
    case 0:
        Loading_DrawPictureThrice();
        load_eighth_font_into_own_block();
        set_active_font_render_flag(1);
        ((s8 *)w)[0x41B]++;
        break;
    case 1:
        Loading_DrawPictureThrice();
        assets = load_lobby_dictionary_into_workspace();
        if (assets != 0) {
            AskRom_SetDictionary(D_00313814[0] + 0x32100, (void *)assets);
        } else {
            AskRom_SetDictionary(0, 0);
        }
        w[0x41A] = 1;
        w[0x41B] = 0;
        *(s32 *)(w + 0x550) = 0xE10;
        Lobby_GetTimeLimit(w + 0x554);
        D_0024B38C = 0;
        break;
    }
}

/* Runs one frame of the lobby front end.
   File 2 only. */
s32 Lobby_RunFrontEnd(void) {
    return FrontEnd_RunFrame();
}

/* Frees the lobby's pictures and effects and goes to the game start screen.
   File 2 only. */
void FrontEnd_OpenGameStart(void) {
    free_image_buffer();
    release_models_and_motion_caches();
    clear_overlay_callback_pool();
    clear_frame_callbacks();
    LobbyConnect_ResetRetries();
    gLobbyScreenStep[0] = 0;
    gLobbyScreen[0] = 5;
    *(s32 *)0x86BD9C = 0;
}

/* Returns the low byte of the main program's boot state.
   File 2 only. */
s32 read_boot_state_byte(void) {
    return get_boot_state() & 0xFF;
}

/* SoftkeyTextureSet: soft key texture set.
   Makes the on-screen keyboard's texture (resource 0x4100) the current render texture, if it is loaded. Name:
   Capcom's; Monster Hunter's DispSoftkeyboard calls it at the same place.
   File 2 only. */
void SoftkeyTextureSet(void) {
    s32 tex;

    tex = rescache_lookup_current(0x4100);
    if (tex != 0) {
        flReloadTexture(1, &tex);
        flSetRenderState(RS_TEXTURE, tex);
    }
}

/* SetBlendingMode: set blending mode.
   Does nothing in Outbreak; the keyboard's drawing still calls it as Monster Hunter's does (Capcom's name, from
   Monster Hunter's DispSoftkeyboard).
   File 2 only. */
void SetBlendingMode(s32 mode) {
}

/* Updates and draws the two overlay chains.
   File 2 only. */
void draw_two_overlay_chains(void) {
    Widget_ScrollTexture(D_006357F0);
    Widget_ScrollTexture(D_00635844);
    draw_overlay_rectangles(D_006357F0);
    draw_overlay_rectangles(D_00635844);
}

/* Returns the main program's boot state.
   File 2 only. */
s32 get_boot_state(void) {
    return func_1BBD90();
}

/* Clears the frame callbacks (clear_frame_callbacks): File 2's Lobby_ClearFrameCallbacks.
   File 2 only. */
void Lobby_ClearFrameCallbacksF2(void) {
    clear_frame_callbacks();
}

/* Goes to the screen that reloads the lobby page, at its first step.
   File 2 only. */
void LobbyPage_RequestReload(void) {
    gLobbyScreen[0] = 10;
    memset(D_00696DD0, 0, 0xC);
}

/* Initializes the image heap.
   File 2 only. */
void ImageHeap_Init(void) {
    Img_InitHeap();
}

/* Frees a texture: both its halves when it has two.
   File 2 only. */
void gs_free_texture_handle(s32 handle) {
    u32 high;

    flReleaseTextureHandle_NOWAITDMA(handle & 0xFFFF);
    high = (u32)(handle & 0xFFFF0000) >> 0x10;
    if (high != 0) {
        flReleasePaletteHandle_NOWAITDMA(high);
    }
}
