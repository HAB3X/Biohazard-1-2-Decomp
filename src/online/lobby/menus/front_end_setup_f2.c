/* FILE 2 ONLY | online > lobby > menus > front_end_setup_f2.c */
/* NETWK.BIN, File 2 (the online part of the game): setting the online front end up and taking it down. The front end is
   the lobby's screens, before a game starts. Here: its work block cleared, its sound, colours, pictures, font and
   Japanese typing dictionary loaded, the "connecting" screen, the way into the game start screen, and the image heap
   (the memory the lobby's web pictures are loaded into). gNetFront is the front end's work block; gLobbyScreen and
   gLobbyScreenStep (bytes 0x41A and 0x41B of it) say which lobby screen is up and which step of it runs. Frames are 30
   a second.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Closes the lobby's web page view and turns the lobby's font back on (the eighth font, loaded into its own memory).
   The account and lobby page screens call it when they leave a web page.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
void Screen_GfxReset(void) {
    close_browser_and_restore_font();
    load_eighth_font_into_own_block();
    set_active_font_render_flag(1);
}

/* The "connecting" screen, one step a frame: step 0 starts the connection to the lobby server, step 1 waits for it.
   When it fails the lobby goes to its error screen (screen 1, mode 7); once connected, gLobbyScreen,
   gLobbyScreenStep and the two bytes after them go back to 0 (the front end starts again from its first screen).
   Lobby_RunFrame runs it every frame while this screen is up.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
void Menu_State3Step(void) {
    s8 *w = (s8 *)gNetFront;
    s32 r;

    /* Ask for the loading picture this frame (the lobby's frame clears the mark every frame; the drawing step shows
       the picture while it is set). */
    f2_D_0062E23E[0] = 1;
    switch (gLobbyScreenStep[0]) {
    case 0:
        /* Step 0: start the connection, then go to step 1. */
        LobbyConnect_Reset();
        w[0x41B]++;
        break;
    case 1:
        /* Step 1: ask how it went: below 0 failed, 0 still working, above 0 connected. */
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
        /* Step 2: nothing. */
        break;
    }
    /* Every frame: run the boxes drawn over the screen. */
    invoke_overlay_callbacks();
}

/* Sets gLobbyScreen and gLobbyScreenStep to 0, so the lobby starts from its first screen. Lobby_RunFrame uses it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void FrontEnd_ClearFlags(void) {
    gLobbyScreen[0] = 0;
    gLobbyScreenStep[0] = 0;
}

/* Sets the online front end up from scratch when you go online: clears its work (0x79F4 bytes), fades the screen to
   black, loads the backdrop, the font and dictionary and the keyboard, clears the list of blocked names, reads the
   connection's data (cpn_GetCNData), starts the friend timers (FriendTimers_Fill) and opens the account screens.
   BootTask_Connect and CnfWork_RunLobby run it once, when the lobby starts.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void FrontEnd_Setup(void) {
    /* gOptions.inGame (the byte at 0x3137A0): 0 while you are in the lobby, not in a game. */
    *(s8 *)F2_REG(0x3137A0, 0x300940, 0x343560) = 0;
    /* Clear the front end's work and fade to black. */
    memset(gNetFront, 0, F2_REG(0x79F4, 0x63A4, 0x54DC));
    FrontEnd_ClearFade();
    fade_screen_out(0, 1);
    set_background_colour(0);
    /* Turn the moving backdrop on (byte 0x447 of the front end's work); then the avatars (the lobby's player
       figures), the boxes drawn over the screen and the backdrop. */
    D_0062E237[0] = 1;
    init_lobby_avatar_workspace();
    clear_overlay_callback_pool();
    Menu_SetUpBackdropWidgets();
    Loading_DrawPictureThrice();
    /* The font and the Japanese typing dictionary, then the session's state. */
    Lobby_LoadFontAndDictionary();
    reset_net_session_state();
#if defined(NETFRONT_REGIONAL)
    { void FrontTexts_Setup(void); FrontTexts_Setup(); }
#endif
    clear_frame_callbacks();
    /* Draw the boxes and avatars every frame from now on. */
    register_unique_render_callback_up(draw_overlay_pool_and_avatars);
    /* The keyboard and typing, the blocked names, the connection's data, the friend timers, then the account
       screens. */
    Lobby_InitKeyboard();
    reset_typing_engine();
    FriendBuffer_Clear();
    cpn_GetCNData();
    FriendTimers_Fill();
    AccountScreens_Restart();
}

/* Sets the online front end up again when the lobby page is reloaded (LobbyPage_Reload): the same as FrontEnd_Setup,
   but first it clears the lobby's record of the player (LobbyRecord_Clear), and it keeps the blocked names, the
   connection's data and the friend timers.
   Runs when the lobby page is reloaded.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void FrontEnd_Restart(void) {
    /* The lobby's record of the player first. */
    LobbyRecord_Clear();
    /* Not in a game; clear the front end's whole work (0x79F4 bytes) and fade to black. */
    *(s8 *)F2_REG(0x3137A0, 0x300940, 0x343560) = 0;
    memset(gNetFront, 0, F2_REG(0x79F4, 0x63A4, 0x54DC));
#if defined(NETFRONT_REGIONAL)
    { void FrontTexts_Setup(void); FrontTexts_Setup(); }
#endif
    FrontEnd_ClearFade();
    fade_screen_out(0, 1);
    set_background_colour(0);
    /* The moving backdrop on, the avatars, the boxes over the screen and the backdrop. */
    D_0062E237[0] = 1;
    init_lobby_avatar_workspace();
    clear_overlay_callback_pool();
    Menu_SetUpBackdropWidgets();
    Loading_DrawPictureThrice();
    /* The font and dictionary, the session's state, and the boxes and avatars drawn every frame. */
    Lobby_LoadFontAndDictionary();
    reset_net_session_state();
    clear_frame_callbacks();
    register_unique_render_callback_up(draw_overlay_pool_and_avatars);
    /* The keyboard and typing, then the account screens; the blocked names, connection data and friend timers stay. */
    Lobby_InitKeyboard();
    reset_typing_engine();
    AccountScreens_Restart();
#if defined(NETFRONT_REGIONAL)
    gLobbyScreen[0] = 0;
    gLobbyScreenStep[0] = 0;
#endif
}

/* Loads the front end's font and Japanese typing dictionary, one step a frame, with the loading picture drawn each
   frame. Step 0 loads the font; step 1 loads the dictionary (none: typing works without it), then goes to the first
   lobby screen and starts the two timers: the server silence limit at 0xE10 frames (2 minutes) and the idle limit
   (Lobby_GetTimeLimit). Lobby_RunFrame runs it while the lobby starts.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void FrontEnd_LoadAssets(void) {
    u8 *w = (u8 *)gNetFront;
    s32 assets;

    switch (gLobbyScreenStep[0]) {
    case 0:
        /* Step 0: the font. */
        Loading_DrawPictureThrice();
        load_eighth_font_into_own_block();
        set_active_font_render_flag(1);
        ((s8 *)w)[0x41B]++;
        break;
    case 1:
        /* Step 1: the dictionary (into a work area 0x32100 bytes into the game's big work memory), then screen 1 and
           the timers. */
        Loading_DrawPictureThrice();
        assets = load_lobby_dictionary_into_workspace();
        if (assets != 0) {
            AskRom_SetDictionary(D_00313814[0] + F2_WEST(0x32100, 0x38000), (void *)assets);
        } else {
            AskRom_SetDictionary(0, 0);
        }
        /* Lobby screen 1, its first step; the silence timer (2 minutes) and the idle limit. */
        w[0x41A] = 1;
        w[0x41B] = 0;
        *(s32 *)(w + NF2(0x550)) = 0xE10;
        Lobby_GetTimeLimit(w + NF2(0x554));
        /* No web page is closing (gBrowserLeaving). */
        D_0024B38C = 0;
        break;
    }
}
#if defined(NETFRONT_REGIONAL)
/* the US and PAL discs hold the session socket's lock for the frame
   Games: File 2 only.
   Versions: The USA and PAL releases only. */
void Lobby_RunFrontEnd(void) {
    void SessionSocket_LockIfRunning(void);
    void SessionSocket_UnlockIfRunning(void);

    SessionSocket_LockIfRunning();
    FrontEnd_RunFrame();
    SessionSocket_UnlockIfRunning();
}
#else

/* Runs one frame of the lobby's screens (FrontEnd_RunFrame). Lobby_RunFrame calls it every frame while you are in the
   lobby. Answers what FrontEnd_RunFrame answers.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese; not in the USA and PAL releases. */
s32 Lobby_RunFrontEnd(void) {
    return FrontEnd_RunFrame();
}
#endif

/* Leaves the lobby for the game start screen (lobby screen 5, at its first step): frees the lobby's web pictures,
   models and the boxes drawn over the screen, and resets the connection's retry count. Lobby_RunFrame calls it when a
   game is about to start.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void FrontEnd_OpenGameStart(void) {
    /* Free what the lobby's screens used. */
    free_image_buffer();
    release_models_and_motion_caches();
    clear_overlay_callback_pool();
    clear_frame_callbacks();
    LobbyConnect_ResetRetries();
    /* On to the game start screen. */
    gLobbyScreenStep[0] = 0;
    gLobbyScreen[0] = 5;
    /* A word of the main program at 0x86BD9C back to 0; what it holds is not known yet. */
    *(s32 *)F2_REG(0x86BD9C, 0x8AB05C, 0x874F7C) = 0;
}

/* Answers the main program's start-up state (get_boot_state), cut to one byte (0 to 255). The login and
   connection-lost screens ask it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 read_boot_state_byte(void) {
    return get_boot_state() & 0xFF;
}

/* Makes the on-screen keyboard's picture (resource 0x4100) the texture to draw with, when it is loaded.
   DispSoftkeyboard calls it before it draws the keyboard.
   Name: from Monster Hunter G's symbols (mh1-xbox's MHG symbol list).
   Games: File 2 only.
   Versions: Japanese. */
void SoftkeyTextureSet(void) {
    s32 tex;

    tex = rescache_lookup_current(0x4100);
    if (tex != 0) {
        flReloadTexture(1, &tex);
        flSetRenderState(RS_TEXTURE, tex);
    }
}

/* Does nothing in Outbreak; the keyboard's drawing (DispSoftkeyboard) still calls it, as Monster Hunter's does.
   Name: from Monster Hunter G's symbols (mh1-xbox's MHG symbol list).
   Games: File 2 only.
   Versions: Japanese. */
void SetBlendingMode(s32 mode) {
}

/* Scrolls and draws the two moving backdrop pictures behind File 2's online screens (the two backdrop pieces
   Menu_SetUpBackdropWidgets sets up). draw_overlay_pool_and_avatars runs it every frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_two_overlay_chains(void) {
    Widget_ScrollTexture(D_006357F0);
    Widget_ScrollTexture(D_00635844);
    draw_overlay_rectangles(D_006357F0);
    draw_overlay_rectangles(D_00635844);
}

/* Answers the main program's start-up state (a main program function, not named yet, keeps it).
   read_boot_state_byte uses it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 get_boot_state(void) {
    return func_1BBD90();
}

/* Clears the list of functions the game runs every frame (clear_frame_callbacks): File 2's Lobby_ClearFrameCallbacks.
   The online start (BootTask_Connect) uses it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Lobby_ClearFrameCallbacksF2(void) {
#if defined(NETFRONT_REGIONAL)
    { void free_image_buffer(void); free_image_buffer(); }
#endif
    clear_frame_callbacks();
}

/* Goes to lobby screen 10, which reloads the lobby page. It clears that screen's 12 bytes of steps (its step map),
   so the screen starts from its beginning; gLobbyScreenStep is left as it is. The account screens and the
   connection error steps use it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void LobbyPage_RequestReload(void) {
    gLobbyScreen[0] = 10;
    memset(D_00696DD0, 0, 0xC);
}

/* Sets up the image heap (Img_InitHeap), the memory the lobby's web pictures load into. The picture loaders use it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void ImageHeap_Init(void) {
    Img_InitHeap();
}

/* Frees a texture in the graphics chip's memory: the low half of handle is the picture, the high half its palette (the
   colour table, 0 when it has none). The picture loaders (load_png_texture, load_bmp_texture) use it.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
void gs_free_texture_handle(s32 handle) {
    u32 high;

    flReleaseTextureHandle_NOWAITDMA(handle & 0xFFFF);
    high = (u32)(handle & 0xFFFF0000) >> 0x10;
    if (high != 0) {
        flReleasePaletteHandle_NOWAITDMA(high);
    }
}
