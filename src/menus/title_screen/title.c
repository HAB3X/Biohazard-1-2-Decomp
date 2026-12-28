// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | menus > title screen > title.c */
/* The title screen and everything reached from its main menu, in DEMO.BIN (the program that runs the front end). In
   order of the file: the title task and its frame step; the intro (logos, the opening movie, "PRESS START", the attract
   movies that play when nobody touches the pad); the main menu; the first sub-menu and File 1's select screen (the
   memory card question, then the scenario, character, partner and difficulty steps); the COLLECTION's loading and
   its movies; the records and options entries; the hard disk install page; and the sliding puzzle.

   Words used below. A "frame" is one picture the game draws, 30 a second; every step function here runs once a frame.
   The "title work" (TitleWork, gTitleWork) and the "select work" (SelectWork) are the blocks of memory where these
   screens keep their notes between frames. A "state", "sub" and "step" are three levels of "where am I": the state is
   the screen, the sub the part of it, the step the stage inside that part. Fade 8 fades the picture in from black and
   fade 7 fades it out to black (AreaFade_Start). Feature 0xE (disabled_feature_query_zero) switches the movies off, and
   feature 0x52 the menu's animated pictures; that function always answers 0, so both are always on. On the
   Japanese discs O confirms and X cancels; triangle opens the event lists on the select screen.

   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "menu_ver.h"
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
#define SCREEN_MORE 8
#else
#define SCREEN_MORE 0
#endif
#include "capcom/render_state.h"
#include "ctrl_bits.h"
#include "options.h"
#include "task.h"
#include "sce.h"
#include "system.h"
#include "ps2mem.h"
#include "demopages.h"
#include "demoui.h"
#include "actor_step.h"
#include "cri.h"
#include "crow_actions.h"
#include "game_setup.h"
#include "mcjob.h"
#include "engine_files_and_disc_decls.h"
#include "engine_memory_cards_decls.h"
#include "engine_memory_decls.h"
#include "engine_not_sorted_yet_decls.h"
#include "engine_sound_decls.h"
#include "engine_text_decls.h"
#include "engine_decls.h"
#include "engine_maths_decls.h"
#include "shared_decls.h"
#include "src/engine/memory_cards/card_jobs.h"
#include "partner_ai_file2.h"
#include "ui_page_cb.h"
#include "menus_results_decls.h"
#include "sprite2d.h"
#include "menus_title_screen_types.h"
#include "menus_title_screen_decls.h"
#include "boottask_f2_decls.h"
#include "game_start_decls.h"
#include "engine_drawing_decls.h"
#include "title_decls.h"

/* Used by the US and PAL code below only. */
extern u8 D_00301D83[];
extern char D_00556B90[];           /* the picture's path, from its file */
char **Prize_GetPictureFiles(void);
void load_online_overlay(s32 second);   /* US File 1: regional/ */
s32 flReloadTexture(s32 n, s32 *handles);

/* DEMO.BIN: the title screen and its menus, attract mode. Its task runs in slot 4. */

/* Two buttons the menus' control bits (ctrl_bits.h) have no name for: START, and triangle, which opens the select
   screen's event lists (the debug partner screen's help text names it). */
#define TITLE_BTN_TRIANGLE 0x200
#define TITLE_BTN_START 0x8000

/* Menu sounds (request_bank_twelve_sound_by_event), named for when these screens play them. */
#define SOUND_BACK 1
#define SOUND_MOVE 2
#define SOUND_ANSWER 3
#define SOUND_DONE 5
#define SOUND_WHEEL_TURN 6
#define SOUND_SCENARIO_CHOSEN 7

#define gTitleWork D_0023BE34    /* the title screen's work, in the Options work memory */
extern TitleWork *gTitleWork;

void run_title_frame(Task *t);
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
#define START_SOUND 0x20
#else
#define START_SOUND JP_WEST(0, 0x20)
#endif
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
#define MENU_LEAVE_TIME 0x32
#else
#define MENU_LEAVE_TIME 0x14
#endif

/* Puts the title back on its main menu (state 1) with the cursor on the entry the player last chose, and clears the
   "start the game" mark (launch); it also clears one note and sets another (unk6C to 0, unk6 to 1) that nothing in
   the C code reads, so what they do is not known yet. Every screen of the main menu calls it
   when the player backs out.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void return_to_main_menu(TitleWork *w) {
    w->launch = 0;
    w->savedChoice = w->cursor;
    w->unk6C = 0;
    w->state = 1;
    w->sub = 0;
    w->timer = 0;
    w->unk6 = 1;
}

/* Skips the title and opens the select screen at once (state 2, the chosen entry's screen, at its sub-step 5, the
   select screen itself), used when a finished game comes back to the
   select screen. Clears the players' earlier choices in gBootInfo but keeps the title cursor.
   Name: worked out from what it does.

   How the games differ: File 2 puts the cursor on the first entry; File 1 keeps the one saved in gBootInfoTitleCursor.

   Games: Both games.
   Versions: Japanese. */
void open_select_screen_directly(TitleWork *w) {
    w->state = 2;
    w->sub = 5;
    w->chosenEntry = 0;
#ifdef VERSION_F2
    w->savedChoice = 0;
#else
    w->savedChoice = gBootInfoTitleCursor[0];
#endif
    memset(&gBootInfo, 0, sizeof(gBootInfo));
    gBootInfoTitleCursor[0] = w->savedChoice;
}

/* Runs when the title task ends: frees the menu's shared pictures (stored under numbers 1 to 6) and stops the jobs
   the drawing code runs every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void release_title_keys_and_effects(void) {
    release_common_ui_keys_1_to_6();
    clear_frame_callbacks();
}

#ifdef VERSION_F2_PAL
void reserve_image_buffer(void);
#endif

/* The title task's first frame (the title task is the job the game runs every frame while the title is up). Loads the
   extra program code the title needs, clears the title's working memory, and picks where to start: the intro (state
   0), the main menu after a game, or the select screen. Two notes in memory say which. The first (D_003065C3) sends
   the title to its main menu when it is set; no C code sets it yet. The second (D_00306659) is left by the game that
   just ended or by the online screens: 1 the main menu, 3 the select screen, 0 or 2 the intro. In: t, the title task;
   its step goes to 1 so that run_title_frame runs from the next frame.
   Name: worked out from what it does.

   How the games differ: File 1 loads the network program (NETDNAS) and the title's sounds; File 2 loads one of its
   extra program parts (overlay 4 or 6: code loaded into memory only while needed) and its own start-up sounds
   (func_001DAC60, File 2's form of load_start_sound_bank).

   Games: Both games.
   Versions: Japanese. */
void init_title_task(Task *t) {
#ifdef VERSION_F2
#ifdef VERSION_F2_PAL
    reserve_image_buffer();
#endif
    load_overlay_4_or_6(1);
    func_001DAC60();
#elif defined(VERSION_F1_US)
    /* The US discs load the first of their two online overlays here, and forget how the last game was started. */
    load_online_overlay(1);
    load_start_sound_bank();
    memset(&gBootInfo, 0, sizeof(gBootInfo));
#elif defined(VERSION_F1_PAL)
    load_start_sound_bank();
    memset(&gBootInfo, 0, sizeof(gBootInfo));
#else
    load_netdnas_overlay();
    load_start_sound_bank();
#endif
    /* The title work lives in the screen work memory. Clear it so nothing is left from the last visit. */
    gTitleWork = (TitleWork *)gScreenWorkMem[0];
    memset(gTitleWork, 0, sizeof(TitleWork));
    /* The main menu has 5 entries, or 6 when gHardDiskState is set: the sixth is the hard disk install. */
    if (gHardDiskState[0] == 0) {
        gTitleWork->entryCount = 5;
    } else {
        gTitleWork->entryCount = 6;
    }
    gTitleWork->unk4 = 0;
    gTitleWork->state = 0;
    gTitleWork->sub = 0;
    func_001B69B0();    /* an empty function: does nothing */
    gOptions.inGame = 0;
    /* When the first note is set, clear it and go straight to the main menu. */
    if (D_003065C3[0] != 0) {
        D_003065C3[0] = 0;
        gTitleWork->state = 1;
        return_to_main_menu(gTitleWork);
    }
    t->step++;
    /* When the task ends, free the menu pictures (release_title_keys_and_effects). */
    set_callback_slot_cleanup(4, release_title_keys_and_effects);
    load_demo_common_textures(gTitleWork->tex);
#ifdef VERSION_F2
    gTitleWork->savedChoice = 0;
#endif
    /* The second note says where a game sent the player back to: 1 the main menu (reload the font first), 0 or 2 the
       intro, 3 the select screen. */
    switch (D_00306659[0]) {
    case 1:
        gOptionsFontLoaded[0] = 0;
        load_font_and_start_text_list(6);
        return_to_main_menu(gTitleWork);
        D_00306659[0] = 0;
        break;
    case 0:
    case 2:
        D_00306659[0] = 0;
        break;
    case 3:
        open_select_screen_directly(gTitleWork);
        break;
    }
#ifdef VERSION_F2_PAL
    set_text_no_shadow(0);
#endif
}

/* The title task's job, once a frame while the title is up (the task is the job the game's task list runs each
   frame; its step is how far it has got): step 0 sets the title up (init_title_task), step 1 runs it
   (run_title_frame). No call by name is found; the game's task list holds it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Title_RunTaskStep(Task *t) {
    switch (t->step) {
    case 0:
        init_title_task(t);
        break;
    case 1:
        run_title_frame(t);
        break;
    }
}

/* --- the title loop --- */

void run_title_intro(TitleWork *w);
void run_main_menu(TitleWork *w);
void run_chosen_menu_entry(TitleWork *w);
void run_splash_screen(TitleWork *w);
void run_opening_movie_and_title(TitleWork *w);
void run_attract_movies(TitleWork *w);

/* One frame of the title screen. Copies the first controller's buttons into the title work (held, just pressed,
   repeating, and the same with the left stick counted as the direction buttons), then runs the current state: 0 the
   intro, 1 the main menu, 2 the screen of the chosen entry.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void run_title_frame(Task *t) {
    /* The controller reading keeps the left stick's four directions just above the buttons (values 0x10000 to
       0x80000); moving them down into the direction buttons' places lets the stick work as the direction buttons. */
    gTitleWork->held = gCtrlCur[0][0];
    gTitleWork->pressed = gCtrl[0][0];
    gTitleWork->repeat = (u16)gCtrlRepeat[0][0] | gTitleWork->pressed;
    gTitleWork->heldStick = (u16)((u32)(gCtrlCur[0][0] & 0xF0000) >> 16) | gTitleWork->held;
    gTitleWork->pressedStick = (u16)((u32)(gCtrl[0][0] & 0xF0000) >> 16) | gTitleWork->pressed;
    gTitleWork->any = gTitleWork->repeat | ((u16)((u32)(gCtrlRepeat[0][0] & 0xF0000) >> 16) | gTitleWork->pressedStick);
    switch (gTitleWork->state) {
    case 0:
        run_title_intro(gTitleWork);
        break;
    case 1:
        run_main_menu(gTitleWork);
        break;
    case 2:
        run_chosen_menu_entry(gTitleWork);
        break;
    }
}

/* State 0: the logos and the attract mode. */

/* State 0, the intro: runs its current part.
   Name: worked out from what it does.

   How the games differ: File 1's parts are 0 the logo splash, 1 the attract movies, 2 the opening movie and title. File
   2 adds a first movie of its own (func_0054FE60: the opening film, with the music demo/opening.adx) and moves the
   others: 1 opening and title, 2 attract, 3 splash.

   Games: Both games.
   Versions: Japanese. */
void run_title_intro(TitleWork *w) {
    switch (w->sub) {
#ifdef VERSION_F2   /* File 2 has a screen of its own first */
    case 0:
        func_0054FE60(w);
        break;
    case 1:
        run_opening_movie_and_title(w);
        break;
    case 2:
        run_attract_movies(w);
        break;
    case 3:
        run_splash_screen(w);
        break;
#else
    case 0:
        run_splash_screen(w);
        break;
    case 2:
        run_opening_movie_and_title(w);
        break;
    case 1:
        run_attract_movies(w);
        break;
#endif
    }
}

/* Sends the intro back to its first part (the logo splash) and clears the step and the part's counters (the timer,
   the "PRESS START" pulse, and two notes, unk3 and unkA, that nothing in the C code reads).
   Runs at the attract movies' step 3, when the second of the two demo movies has run to its end. START during them
   goes to restart_intro_at_opening_movie instead.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static void Title_RestartAtSub0(TitleWork *w) {
    w->sub = 0;
    w->step = 0;
    w->unk3 = 0;
    w->timer = 0;
    w->unkA = 0;
    w->pulsePhase = 0;
}

#ifdef VERSION_F2
/* Sends File 2's intro to its fourth part (the logo splash) and clears the step and the counters.
   Name: worked out from what it does.

   Runs at File 2's attract movies' step 3, when the second of the two demo movies has run to its end. START during
   them goes to Title_RestartAtSub1F2 instead.
   Code note: kept static (private to this file), as File 1's Title_RestartAtSub0 is, so run_attract_movies rebuilds
   the original.
   Games: File 2 only.
   Versions: Japanese. */
static void Title_RestartAtSub3(TitleWork *w) {
    w->sub = 3;
    w->step = 0;
    w->unk3 = 0;
    w->timer = 0;
    w->unkA = 0;
    w->pulsePhase = 0;
}

/* Sends File 2's intro to its second part (the opening movie and title), clears the step and the counters, and forgets
   that START was pressed.
   Runs when File 2's first movie ends or is skipped, and when the attract movies end after the first demo movie or
   the player presses START during them.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Title_RestartAtSub1F2(TitleWork *w) {
    w->sub = 1;
    w->step = 0;
    w->unk3 = 0;
    w->timer = 0;
    w->unkA = 0;
    w->pulsePhase = 0;
    w->skip = 0;
}
#endif

/* Sends the intro back to the opening movie and title, clearing the step and the counters.
   Name: worked out from what it does.

   How the games differ: File 1 goes to part 2 and forgets that START was pressed; File 2 goes to its part 0 (its own
   first movie) and keeps the START note.

   Runs when the splash or the attract movies end, and (File 1) when the player presses START during the attract
   movies.
   Games: Both games.
   Versions: Japanese. */
void restart_intro_at_opening_movie(TitleWork *w) {
#ifdef VERSION_F2   /* File 2: back to the first screen, keeping skip */
    w->sub = 0;
#else
    w->sub = 2;
#endif
    w->step = 0;
    w->unk3 = 0;
    w->timer = 0;
    w->unkA = 0;
    w->pulsePhase = 0;
#ifndef VERSION_F2
    w->skip = 0;
#endif
}

/* Out: 1 when the player pressed START this frame (the START button's value 0x8000 in the pressed buttons), and it
   notes the press in w->skip; else 0. The title screen and the attract movies call it every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 check_and_latch_start_pressed(TitleWork *w) {
    if (w->pressed & TITLE_BTN_START) {
        w->skip = 1;
        return 1;
    }
    return 0;
}

/* Draws one title picture: sprite s (a flat 2D picture) from the texture tex (a picture loaded for the graphics
   chip), with see-through edges, and without noting its depth, so later pictures always cover it. Does nothing when
   the texture is not loaded (tex 0).
   Called every frame for each picture of the title, the main menu and its sub-menus.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_title_picture(s32 tex, Sprite2D *s) {
    if (tex != 0) {
        begin_render_pass_once();
        flSetRenderState(RS_BLEND_OP, 0);
        flSetRenderState(RS_ALPHA_TEST, 5);
        flSetRenderState(RS_ALPHA_REF, 0);
        flSetRenderState(RS_TEX_FILTER, 0);
        flSetRenderState(RS_ZWRITE, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(RS_TEXTURE, tex);
        set_blend_mode(4, 5);
        Sprite2D_DrawTexRectScreen(s);
    }
}

#ifdef VERSION_F2
#else
/* Games: File 1 only.
   Versions: Japanese. */
Sprite2D gTitleSprites[14] = {
    { 50, 96, 540, 256, 0xFFFFFFFF, 0, 0, 512, 256 },
    { 0, 48, 640, 352, 0xFFFFFFFF, 0, 0, 512, 352 },
    { 80, 96, 479, 160, 0xFFFFFFFF, 0, 352, 479, 512 },
    { 156, 400, 336, 16, 0xFFFFFFFF, 0, 384, 336, 400 },
    { 256, 256, 128, 20, 0xFFFFFFFF, 0, 432, 128, 452 },
    { 244, 280, 152, 20, 0xFFFFFFFF, 0, 452, 152, 472 },
    { 252, 304, 136, 20, 0xFFFFFFFF, 256, 456, 392, 476 },
    { 236, 328, 168, 20, 0xFFFFFFFF, 256, 384, 424, 404 },
    { 278, 352, 84, 20, 0xFFFFFFFF, 156, 452, 240, 472 },
    { 256, 376, 128, 20, 0xFFFFFFFF, 128, 432, 256, 452 },
    { 270, 280, 108, 20, 0xFFFFFFFF, 256, 476, 364, 496 },
    { 280, 304, 88, 20, 0xFFFFFFFF, 364, 476, 452, 496 },
    { 292, 304, 56, 20, 0xFFFFFFFF, 452, 476, 508, 496 },
    { 212, 320, 220, 20, 0xFFFFFFFF, 0, 492, 220, 511 },
};
#endif

/* Draws title picture src in the given colour (0xAARRGGBB: the first byte is how solid it is), copying the sprite into
   s first.
   Name: worked out from what it does.

   Code note: copying from this table entry makes the compiler copy it four bytes at a time, as the original does.

   Called every frame by the logo and "PRESS START" drawing.
   Games: Both games.
   Versions: Japanese. */
static inline void DrawPicAt(s32 tex, Sprite2D *s, Sprite2D *src, u32 color) {
    *s = *src;
    s->color = color;
    draw_title_picture(tex, s);
}

#ifdef VERSION_F1_PAL
/* As DrawPicAt, with the picture in the middle of the screen: PAL File 1's "PRESS START".
   Games: File 1 PAL only.
   Games: File 1 only.
   Versions: The PAL release only. */
static inline void DrawPicCentred(s32 tex, Sprite2D *s, Sprite2D *src, u32 color) {
    *s = *src;
    s->color = color;
    s->x = (640 - s->w) / 2;
    draw_title_picture(tex, s);
}
#endif

/* Draws the title pictures: which 0 is the company logo of the splash; 1 is the title screen itself, in three parts (a
   dark background, the grey logo, and the white text).
   Runs every frame of the splash and the main menu.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_title_logo(TitleWork *w, s32 which) {
    Sprite2D s;

    switch (which) {
    case 0:
        DrawPicAt(w->tex[gTitleTexIds[0]], &s, &gTitleSprites[0], 0xFFFFFFFF);
        break;
    case 1:
        DrawPicAt(w->tex[gTitleTexIds[1]], &s, &gTitleSprites[1], 0xFF555555);
        DrawPicAt(w->tex[gTitleTexIds[2]], &s, &gTitleSprites[2], 0xFFCCCCCC);
        DrawPicAt(w->tex[gTitleTexIds[3]], &s, &gTitleSprites[3], 0xFFFFFFFF);
        break;
    }
}

/* Intro part 0: the logo splash. Fades in, shows the logo for 160 frames, about 5 seconds (START cuts it to the last
   20, two thirds of a second), fades out, and goes on to the opening movie.
   Runs every frame of the splash, the first thing the player sees after start-up.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void run_splash_screen(TitleWork *w) {
    switch (w->step) {
    case 0:
        /* Step 0: 160 frames (0xA0) on the clock, fade in. */
        w->timer = 0xA0;
        AreaFade_Start(8);
        w->step++;
        break;
    case 1:
        /* Step 1: count down with the logo on screen. START jumps to 20 frames left; at 20 frames left the fade out
           starts. */
        if (w->timer > 0x15 && check_and_latch_start_pressed(w) != 0) {
            w->timer = 0x14;
        } else if (--w->timer <= 0) {
            w->step++;
        }
        if (w->timer == 0x14) {
            AreaFade_Start(7);
        }
        draw_title_logo(w, 0);
        break;
    case 2:
        /* Step 2: clear the fades and go on to the opening movie. */
        Fade_ResetAll();
        restart_intro_at_opening_movie(w);
        break;
    }
}

/* --- sub 2: the opening movie, then the title screen; after a while the attract movie --- */

s32 disabled_feature_query_zero(s32 slot);
s32 Movie_GetState(void);    /* SUBMAIN: movie state, 2 finished */

/* Sends File 1's intro to part 1 (the attract movies) and clears the step and the part's counters (the timer, the
   "PRESS START" pulse, and the unread notes unk3 and unkA).
   Runs when nobody presses START on the title screen for 32 seconds (960 frames at 30 a second).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Title_RestartAtSub1(TitleWork *w) {
    w->sub = 1;
    w->step = 0;
    w->unk3 = 0;
    w->timer = 0;
    w->unkA = 0;
    w->pulsePhase = 0;
}

/* Goes to the main menu (state 1) from the intro, clearing the step, the counters (the timer, the "PRESS START"
   pulse, and the unread notes unk3 and unkA) and the START note, and setting the note unk6 to 1 (nothing in the C
   code reads it).
   Runs when the player presses START on the title screen.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void enter_main_menu_state(TitleWork *w) {
    w->state = 1;
    w->sub = 0;
    w->step = 0;
    w->unk3 = 0;
    w->timer = 0;
    w->unkA = 0;
    w->pulsePhase = 0;
    w->skip = 0;
    w->unk6 = 1;
}

/* Draws "PRESS START", fading in and out: its see-through level follows a sine wave, one swing every 43 frames (about
   1.4 seconds).
   Runs every frame while the title screen waits for START.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_press_start(TitleWork *w) {
    Sprite2D s;
    u32 a;

    /* Move the wave on by 0x300 a frame; 0x8000 is half a turn of the wave, so it stays between 0 and 1. kGpTwoPi
       (two pi, one full turn) turns the count into an angle for flSin. */
    w->pulsePhase = (w->pulsePhase + 0x300) & 0x7FFF;
    a = 255.0f * flSin(kGpTwoPi * (f32)(u32)(u16)w->pulsePhase / 65536.0f);
    a = (a << 24) | 0xFFFFFF;
#ifdef VERSION_F1_PAL
    DrawPicCentred(w->tex[gPressStartTexId[0]], &s, &gTitleSprites[13], a);
#else
    DrawPicAt(w->tex[gPressStartTexId[0]], &s, &gTitleSprites[13], a);   /* the "PRESS START" picture */
#endif
}

/* Stops the movie and sets how long to wait for it to close: 10 frames (a third of a second), or 1 when movies are
   switched off.
   Called when a title movie ends or is skipped, and when a menu entry starts.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void stop_movie_and_set_wait(TitleWork *w) {
    if (disabled_feature_query_zero(0xE) == 0) {
        Movie_Destroy();
        w->timer = 0xA;
    } else {
        w->timer = 1;
    }
}

/* Starts the opening movie (Movie_PlayTitle), unless movies are switched off (feature 0xE).
   Runs when the opening part of the intro starts.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void start_opening_movie_if_enabled(void) {
    if (disabled_feature_query_zero(0xE) == 0) {
        Movie_PlayTitle();
    }
}

/* A drawing job that draws nothing. run_opening_movie_and_title puts it on the list of jobs the drawing code runs
   every frame as the opening movie starts, and takes it off when that part ends.
   Runs every frame while the opening movie plays.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Render_EmptyCallback(void) {
}

#ifdef VERSION_F2
void Title_RestartAtSub2(TitleWork *w);
void stop_stream_channel(s32 stream);
#define MOVIE_FADE 0
#else
#define MOVIE_FADE 1
#endif

#ifdef VERSION_F2

/* Watches the buttons for File 2's secret code on the title screen. Once the player has more than 800,000 points
   (gShopPoints above 0xC3500), the last five buttons pressed are kept; when they equal the code in gButtonCode, a sound
   plays and the new-game unlocks are set (set_new_game_flags). Out: 1 on the frame the code is entered, else 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Title_CheckButtonCode(TitleWork *w) {
    s32 i;

    if (gShopPoints[0] < 0xC3501) {
        return 0;
    }
    /* f2_unk224[1] (the second of four bytes only File 2's title work has) is this check's own step number. */
    switch (w->f2_unk224[1]) {
    case 0:
        /* Step 0: clear the remembered buttons, once. */
        w->f2_unk224[1]++;
        memset(gLastButtons, 0, 5);   /* @bug: clears only 5 bytes of the 10-byte store of the last five buttons
                                         (two bytes a button): the first two and half of the third are cleared;
                                         the old fourth and fifth stay */
    case 1:
        if (w->pressed != 0) {
            /* Step 1: on each new press, move the last four buttons down and add the new one at the end. */
            for (i = 0; i < 4; i++) {
                gLastButtons[i] = gLastButtons[i + 1];
            }
            gLastButtons[4] = w->pressed;
            /* Any button that differs from the code: not yet. */
            for (i = 0; i < 5; i++) {
                if (gLastButtons[i] != gButtonCode[i]) {
                    return 0;
                }
            }
            w->f2_unk224[1]++;
            request_bank_twelve_sound_by_event(0x1A);
            set_new_game_flags();
            w->f2_unk224[1] = 0;
            return 1;
        }
        break;
    case 2:
        break;
    }
    return 0;
}
#endif

/* Intro part 2 (File 2: part 1): the opening movie, then the title screen with "PRESS START". After 32 seconds (0x3C0
   frames, 960 at 30 a second) without START the intro moves on to the attract movies; START goes to the main menu.
   Runs every frame of that part of the intro.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void run_opening_movie_and_title(TitleWork *w) {
    switch (w->step) {
    case 0:
        /* Step 0: start the movie. File 1 waits 20 frames; File 2 plays its own music and waits 150. */
#ifdef VERSION_F2   /* File 2 plays a sound of its own over the movie */
        func_0054FAA0();    /* File 2's start_opening_movie_if_enabled: the opening movie, unless movies are off */
        prepare_stream_channel_afs_start(0, 0, (s32)kTitleMusicFileF2, 0);
        w->timer = 0x96;
#else
        start_opening_movie_if_enabled();
        w->timer = 0x14;
#endif
        w->step++;
        break;
    case 1:
        /* Step 1: wait until the movie ends (or the time runs out), then hold 20 frames. */
        w->timer--;
        if (disabled_feature_query_zero(0xE) != 0) {
            if (w->timer <= 0) {
                w->timer = 0x14;
                w->step++;
            }
        } else if (Movie_GetState() == 2 || w->timer <= 0) {
#ifdef VERSION_F2
            conditionally_release_stream_start_wait(0);
#endif
            w->timer = 0x14;
            w->step++;
        }
        AreaFade_Start(8);
        break;
    case 2:
        /* Step 2: after the 20 frames, put 0x3C0 frames (960: 32 seconds) on the clock for the title screen. */
        if (--w->timer == 0) {
            w->timer = 0x3C0;
            w->step++;
        }
        break;
    case 3:
        /* Step 3: the title screen. START (now or noted earlier) fades out and goes to step 5; with no press the clock
           runs down, the picture fades out over the last 20 frames, and step 4 follows. */
#ifdef VERSION_F2
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        Title_CheckButtonCode(w);
#else
        /* File 2: the secret button code sets the title's clock to 160 frames (about 5 seconds), cutting it short
           when more was left. */
        if (Title_CheckButtonCode(w) != 0) {
            w->timer = 0xA0;
        }
#endif
#endif
        if (w->skip != 0) {
            if (w->timer > 0x14) {
                w->timer = 0x14;
                configure_stream_channel_level_ramp(MOVIE_FADE, 0, 0x14);
                AreaFade_Start(7);
            } else if (w->timer < 2) {
                w->timer = 1;
            }
            request_bank_twelve_sound_by_event(START_SOUND);
            w->step = 5;
            break;
        }
        if (w->timer <= 1 || check_and_latch_start_pressed(w) == 0) {
            if (--w->timer <= 0) {
                stop_movie_and_set_wait(w);
#ifdef VERSION_F2
                stop_stream_channel(0);
#endif
                w->step++;
            } else if (w->timer == 0x14) {
                configure_stream_channel_level_ramp(MOVIE_FADE, 0, 0x14);
                AreaFade_Start(7);
            }
        }
        draw_press_start(w);
        break;
    case 4:
        /* Step 4: nobody pressed START: on to the attract movies. */
        if (--w->timer <= 0) {
            Fade_ResetAll();
#ifdef VERSION_F2
            Title_RestartAtSub2(w);
            unregister_render_callback(Render_EmptyCallbackF2);
#else
            Title_RestartAtSub1(w);
            unregister_render_callback(Render_EmptyCallback);
#endif
        }
        break;
    case 5:
        /* Step 5: START was pressed: stop the music and the movie, wait 10 frames. */
        if (--w->timer <= 0) {
            stop_three_stream_channels();
            stop_movie_and_set_wait(w);
            w->timer = 0xA;
            w->step++;
        }
        break;
    case 6:
        /* Step 6: on to the main menu. */
        if (--w->timer <= 0) {
            Fade_ResetAll();
            enter_main_menu_state(w);
        }
        break;
    }
}

#ifdef VERSION_F2
#define ATTRACT_ADX0 kAttractMusicFile1F2
#define ATTRACT_ADX1 kAttractMusicFile2F2
#else
#define ATTRACT_ADX0 kBattleMusicFile
#define ATTRACT_ADX1 kHintMusicFile
#endif
#if defined(VERSION_F2_PAL) || defined(VERSION_F1_PAL)
/* A movie's length is in frames at 60 Hz; the 50 Hz picture shows fewer of them. */
#define SHORTEN_AT_50_HZ(w)                     \
    if (gPictureAt50Hz[0] == 1) {               \
        (w)->timer = 0.84f * (w)->timer;        \
    }
extern u8 gPictureAt50Hz[];
#else
#define SHORTEN_AT_50_HZ(w)
#endif

/* The attract movies, played when nobody presses START: one of two demo movies with its own music, taking turns each
   time (w->demo). START or the end of the movie goes back to the opening.
   Name: worked out from what it does.

   How the games differ: this is intro part 1 in File 1 and part 2 in File 2, with different music files and lengths;
   File 2 also draws a picture over its movie (Title_DrawPictureB).

   Runs every frame while they play.
   Games: Both games.
   Versions: Japanese. */
void run_attract_movies(TitleWork *w) {
    switch (w->step) {
    case 0:
        /* Step 0: start this turn's movie and its music, and pick the other movie for next time. */
        w->step++;
        if (disabled_feature_query_zero(0xE) != 0) {
            w->timer = 1;
        } else {
            w->timer = 0x96;
            Movie_PlayDemo(w->demo);
            if (w->demo == 0) {
                prepare_stream_channel_afs_start(MOVIE_FADE, 0, (s32)ATTRACT_ADX0, 0);
            } else {
                prepare_stream_channel_afs_start(MOVIE_FADE, 0, (s32)ATTRACT_ADX1, 0);
            }
        }
        w->demo ^= 1;
        AreaFade_Start(8);
        break;
    case 1:
        /* Step 1: wait for the movie to start, then put its length on the clock. */
        w->timer--;
        if (disabled_feature_query_zero(0xE) != 0) {
            if (w->timer <= 0) {
                w->timer = 0x3C0;
                w->step++;
            }
#ifdef VERSION_F2
        } else if (Movie_GetState() == 2 || w->timer <= 0) {
            if (w->demo == 1) {
                w->timer = 0x349;       /* 841 frames: about 28 seconds */
            } else {
                w->timer = 0x2B0;       /* 688 frames: about 23 seconds */
            }
            SHORTEN_AT_50_HZ(w)
            conditionally_release_stream_start_wait(0);
            register_unique_render_callback_up(Title_DrawPictureB);
#else
        } else if (Movie_GetState() == 2 || w->timer <= 0) {
            if (w->demo == 1) {
                w->timer = 0x20A;       /* 522 frames: about 17 seconds */
            } else {
                w->timer = 0x45F;       /* 1119 frames: about 37 seconds */
            }
            SHORTEN_AT_50_HZ(w)
            conditionally_release_stream_start_wait(1);
#endif
            w->step++;
        }
        AreaFade_Start(8);
        break;
    case 2:
        /* Step 2: the movie plays. START fades out (step 4); the clock running out fades out at 20 frames left (step
           3). */
        if (w->skip != 0) {
            if (w->timer > 0x14) {
                w->timer = 0x14;
                configure_stream_channel_level_ramp(MOVIE_FADE, 0, 0x14);
                AreaFade_Start(7);
            } else if (w->timer < 2) {
                w->timer = 1;
            }
            w->step = 4;
            break;
        }
        if (w->timer <= 1 || check_and_latch_start_pressed(w) == 0) {
            if (--w->timer <= 0) {
                stop_movie_and_set_wait(w);
                w->step++;
            } else if (w->timer == 0x14) {
                configure_stream_channel_level_ramp(MOVIE_FADE, 0, 0x14);
                AreaFade_Start(7);
            }
        }
        break;
    case 3:
        /* Step 3: the movie ran to its end: back to the opening, or after the second movie to the logo splash. */
        if (--w->timer <= 0) {
            Fade_ResetAll();
#ifdef VERSION_F2
            unregister_render_callback(Title_DrawPictureB);
            if (w->skip == 1) {
                Title_RestartAtSub1F2(w);
            } else if (w->demo == 0) {
                Title_RestartAtSub3(w);
            } else {
                Title_RestartAtSub1F2(w);
            }
#else
            if (w->skip == 1) {
                restart_intro_at_opening_movie(w);
            } else if (w->demo == 0) {
                Title_RestartAtSub0(w);
            } else {
                restart_intro_at_opening_movie(w);
            }
#endif
        }
        break;
    case 4:
        /* Step 4: START was pressed: stop the music and the movie. */
        if (--w->timer <= 0) {
            stop_three_stream_channels();
            stop_movie_and_set_wait(w);
#ifdef VERSION_F2
            unregister_render_callback(Title_DrawPictureB);
#endif
            w->timer = 2;
            w->step++;
        }
        break;
    case 5:
        /* Step 5: back to the opening. */
        if (--w->timer <= 0) {
            Fade_ResetAll();
#ifdef VERSION_F2
            Title_RestartAtSub1F2(w);
#else
            restart_intro_at_opening_movie(w);
#endif
        }
        break;
    }
}

#ifdef VERSION_F2

/* File 2's intro part 0: the first movie the player sees after the logos, the game's opening film (PS2opening.sfd,
   started by Movie_StartOpeningOnce), with the music "demo/opening.adx". START or the end of the movie goes on to the
   opening movie and title.
   Runs every frame while that movie plays.
   Games: File 2 only.
   Versions: Japanese. */
void func_0054FE60(TitleWork *w) {
    switch (w->step) {
    case 0:
        /* Step 0: start the movie and the music, fade in. */
        w->step++;
        if (disabled_feature_query_zero(0xE) != 0) {
            w->timer = 1;
        } else {
            w->timer = 0x96;
            Movie_StartOpeningOnce();
            prepare_stream_channel_afs_start(0, 0, (s32)kOpeningMusicFileF2, 0);
        }
        AreaFade_Start(8);
        break;
    case 1:
        /* Step 1: wait for the movie to start, then put 0x1842 frames (6,210: about 3.5 minutes) on the clock. */
        w->timer--;
        if (disabled_feature_query_zero(0xE) != 0) {
            if (w->timer <= 0) {
                w->timer = 0x3C0;
                w->step++;
            }
        } else if (Movie_GetState() == 2 || w->timer <= 0) {
            conditionally_release_stream_start_wait(0);
            w->timer = 0x1842;
            SHORTEN_AT_50_HZ(w)
            w->step++;
        }
        AreaFade_Start(8);
        break;
    case 2:
        /* Step 2: the movie plays; START fades out and goes to step 4. */
        if (w->skip != 0) {
            if (w->timer > 0x14) {
                w->timer = 0x14;
                configure_stream_channel_level_ramp(0, 0, 0x14);
                AreaFade_Start(7);
            } else if (w->timer < 2) {
                w->timer = 1;
            }
            w->step = 4;
            break;
        }
        if (w->timer <= 1 || check_and_latch_start_pressed(w) == 0) {
            w->timer--;
            if (w->timer == 0) {
                stop_movie_and_set_wait(w);
                w->step++;
            }
        }
        break;
    case 3:
        /* Step 3: the movie has closed: on to the opening. */
        if (Movie_IsRunning() == 0) {
            stop_three_stream_channels();
            Fade_ResetAll();
            Title_RestartAtSub1F2(w);
        }
        break;
    case 4:
        /* Step 4: START was pressed: stop the music and the movie. */
        if (--w->timer <= 0) {
            stop_three_stream_channels();
            stop_movie_and_set_wait(w);
            w->timer = 2;
            w->step++;
        }
        break;
    case 5:
        /* Step 5: on to the opening. */
        if (--w->timer <= 0) {
            Fade_ResetAll();
            Title_RestartAtSub1F2(w);
        }
        break;
    }
}
#endif

/* --- state 1: the main menu --- */

void Menu_StartMovieIfEnabled(TitleWork *w);
void draw_main_menu_entries(TitleWork *w);
void Title_BlinkChoice(TitleWork *w);
void Title_DrawMenuLabels(TitleWork *w, s32 a, s32 n);

/* How the two main menus differ. OPENS_AT_ONCE: the entries whose screen opens on the confirm frame, with no fade
   out first (File 1: entry 0; File 2: entries 0 and 2). SEL_SETTLED: File 2's cursor moves only once the highlight
   has caught up with it. HIGHLIGHT_ENTRY: what a cursor move does to the highlight. */
#ifdef VERSION_F2
void Menu_StartMovieIfEnabledF2(TitleWork *w);   /* File 2's Menu_StartMovieIfEnabled */
#define OPENS_AT_ONCE(e) ((e) == 0 || (e) == 2)
#define SEL_SETTLED(w) ((w)->sel == (w)->cursor)
#define HIGHLIGHT_ENTRY(w) is_hdd_option_disabled(w)
#else
#define OPENS_AT_ONCE(e) ((e) == 0)
#define SEL_SETTLED(w) 1
#define HIGHLIGHT_ENTRY(w) Title_BlinkChoice(w)
#endif

#ifdef VERSION_F1_PAL
/* The PAL disc has no online play: the cursor passes over entry 1. */
#define SKIP_ONLINE_ENTRY(w, step)              \
    if ((w)->cursor == 1) {                     \
        (w)->cursor step;                       \
    }
#else
#define SKIP_ONLINE_ENTRY(w, step)
#endif

/* State 1, the main menu. Starts the menu's background movie, fades in, animates the menu pictures in, then lets the
   player move the cursor up and down and choose. Cancel, or 60 seconds (0x708: 1800 frames at 30 a second) without a
   button, goes back to
   the intro. Out: nothing; a choice sets w->chosenEntry and goes to state 2, which runs that entry's screen.
   Name: worked out from what it does.

   How the games differ: File 2's entries 0 and 2 go on at once (File 1: only entry 0); File 2's cursor waits until the
   highlight has caught up; entry 1 plays sound 0x10 in File 2 and 0x11 in File 1.

   Steps (w->sub):
     0     start the movie, fade in
     1, 2  wait 20 + 20 frames
     3     the menu pictures animate in (draw_main_menu_entries, until its step 4)
     4     10 more frames
     5     the player moves and chooses                 -> state 2, 6 (entry chosen) or 8 (back)
     6, 7  an entry was chosen: close the movie, then state 2
     8, 9  back: close the movie, then the intro's opening part

   Games: Both games.
   Versions: Japanese. */
void run_main_menu(TitleWork *w) {
    u16 nav = w->any;

    switch (w->sub) {
    case 0:
        /* Sub 0: start the background movie and fade in, with the cursor on the last entry chosen. */
#ifdef VERSION_F2
        Menu_StartMovieIfEnabledF2(w);
#else
        Menu_StartMovieIfEnabled(w);
#endif
        w->timer = 0x14;
        w->cursor = w->chosenEntry;
        w->step = 0;
        w->sub = 1;
        AreaFade_Start(8);
        break;
    case 1:
        /* Sub 1: wait 20 frames. */
        if (--w->timer == 0) {
            w->sub++;
            w->timer = 0x14;
        }
        AreaFade_Start(8);
        break;
    case 2:
        /* Sub 2: wait 20 more frames. */
        if (--w->timer == 0) {
            w->sub++;
        }
        break;
    case 3:
        /* Sub 3: let the menu pictures animate in (feature 0x52 would switch the animation off; it is never on). */
        if (disabled_feature_query_zero(0x52) != 0) {
            w->sub++;
            break;
        }
        draw_main_menu_entries(w);
        if (w->step == 4) {
            w->sub++;
        }
        break;
    case 4:
        /* Sub 4: hold 10 frames. */
        if (disabled_feature_query_zero(0x52) == 0) {
            draw_main_menu_entries(w);
        }
        if (++w->timer >= 10) {
            w->sub++;
            w->timer = 0;
        }
        break;
    case 5:
        /* Sub 5: the menu is ready for the player. */
        if (++w->timer >= 0x708 || (w->pressed & PAD_BACK)) {
            /* back to the title (cancel, or 60 seconds untouched) */
            request_bank_twelve_sound_by_event(1);
            w->sub = 8;
            w->timer = 0x14;
            AreaFade_Start(7);
        } else if (w->pressed & PAD_OK) {
            w->chosenEntry = w->cursor;
            if (OPENS_AT_ONCE(w->cursor)) {
                w->savedChoice = 0;
                w->state = 2;
                w->sub = 0;
                w->step = 0;
                w->timer = 0;
                w->unk6 = 0;
            } else {
                w->timer = MENU_LEAVE_TIME;
                w->sub++;
                AreaFade_Start(7);
            }
            switch (w->chosenEntry) {
            case 0:
                request_bank_twelve_sound_by_event(0x10);
                start_pad0_vibration(3);
                break;
            case 1:
#ifdef VERSION_F2
                request_bank_twelve_sound_by_event(0x10);
#else
                request_bank_twelve_sound_by_event(0x11);
#endif
                start_pad0_vibration(3);
                break;
            default:
                request_bank_twelve_sound_by_event(4);
                break;
            }
            if (OPENS_AT_ONCE(w->cursor)) {
                return;
            }
        } else {
            /* Any button held restarts the 60 seconds. */
            if (w->held != 0) {
                w->timer = 0;
            }
            /* Down moves the cursor to the next entry, up to the previous one. */
            if (w->cursor < w->entryCount - 1 && SEL_SETTLED(w) && (nav & CTRL_MENU_DOWN)) {
                request_bank_twelve_sound_by_event(2);
                HIGHLIGHT_ENTRY(w);
                w->cursor++;
                SKIP_ONLINE_ENTRY(w, ++)
            } else if (w->cursor > 0 && SEL_SETTLED(w) && (nav & CTRL_MENU_UP)) {
                HIGHLIGHT_ENTRY(w);
                w->cursor--;
                SKIP_ONLINE_ENTRY(w, --)
                request_bank_twelve_sound_by_event(2);
            }
        }
        if (disabled_feature_query_zero(0x52) == 0) {
            draw_main_menu_entries(w);
        }
        break;
    case 6:
        /* Sub 6: an entry was chosen and the screen has faded out: close the movie, wait 10 frames. */
        if (--w->timer == 0) {
            Movie_Destroy();
            w->sub++;
            w->timer = 10;
        }
        if (disabled_feature_query_zero(0x52) == 0) {
            draw_main_menu_entries(w);
        }
        break;
    case 7:
        /* Sub 7: go to state 2, the chosen entry's screen. */
        if (--w->timer == 0) {
            Frame_RunSystemFrames(3);
            Fade_ResetAll();
            w->savedChoice = 0;
            w->state = 2;
            w->sub = 0;
            w->step = 0;
            w->timer = 0;
            w->unk6 = 0;
        }
        break;
    case 8:
        /* Sub 8: going back: close the movie, wait 10 frames. */
        if (--w->timer == 0) {
            Movie_Destroy();
            w->sub++;
            w->timer = 10;
        }
        if (disabled_feature_query_zero(0x52) == 0) {
            draw_main_menu_entries(w);
        }
        break;
    case 9:
        /* Sub 9: back to the intro's opening part. */
        if (--w->timer == 0) {
            Frame_RunSystemFrames(3);
            Fade_ResetAll();
            w->state = 0;
#ifdef VERSION_F2
            w->sub = 1;
#else
            w->sub = 2;
#endif
            w->step = 0;
            w->timer = 0;
            w->unk6 = 0;
        }
        return;
    }
    /* With the animated pictures switched off, draw the plain title and the entries as text instead. */
    if (disabled_feature_query_zero(0x52) != 0) {
        draw_title_logo(w, 1);
        Title_DrawMenuLabels(w, 0, w->entryCount);
    }
}

/* Starts the main menu's background movie (Movie_StartMenuLoop), unless movies are switched off.
   Name: worked out from what it does.

   Runs when the main menu opens.
   Code note: it takes the title's working memory and does not use it, as the original does.

   Games: File 1 only.
   Versions: Japanese. */
void Menu_StartMovieIfEnabled(TitleWork *w) {
    if (disabled_feature_query_zero(0xE) == 0) {
        Movie_StartMenuLoop();
    }
}

/* Starts the blink of the entry under the cursor, unless the menu's animated pictures are off (developer switch 0x52)
   or it is already blinking.
   Called through HIGHLIGHT_ENTRY each time the player moves the cursor on File 1's main menu (File 2 calls
   is_hdd_option_disabled there instead).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Title_BlinkChoice(TitleWork *w) {
    if (disabled_feature_query_zero(0x52) == 0 && w->step != 5) {
        w->sel = w->cursor;
        w->blink = 0;
        w->step = 5;
        w->items[w->sel + 4].color = -1;
    }
}


#ifdef VERSION_F1_PAL
void draw_menu_caption(void);   /* regional/ */
#endif


/* Draws the main menu's pictures and animates them, one frame at a time: the background and frame fade to their
   colours, the entries appear grey, and the entry under the cursor flashes white three times over 5 frames (about a
   sixth of a second) and then stays white. When the cursor moves, the new entry flashes the same way. Steps 1 and 2
   (a frame opening up and a flash across it) are in the code but never reached: step 0 goes straight to step 3.
   run_main_menu calls it every frame while the main menu shows.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_main_menu_entries(TitleWork *w) {
    s32 i;
    s32 j;

    switch (w->step) {
    case 0:
        /* Step 0: set the pictures up from the title's sprite table (3 the logo, 4 on the entries), the entries grey.
           It goes straight to step 3; steps 1 and 2 (the frame opening and the flash) are not reached from here. */
        for (i = 0; i < 10; i++) {
            w->itemTex[i] = 0;
            w->visible[i] = 0;
        }
        for (j = 3, i = 3; i < 10; i++, j++) {
            w->itemTex[i] = w->tex[gTitleTexIds[j]];
            w->items[i] = gTitleSprites[j];
            if (i == 3) {
                w->items[i].color = -1;
                w->visible[i] = JP_PAL_F1(1, 0);
            } else {
                w->items[i].color = 0xFF555555;
            }
        }
        w->sel = w->cursor;
        w->blink = 0;
        for (i = 4; i < 10; i++) {
#ifdef VERSION_F1_PAL
            if (i == 5) {
                w->items[i].color = 0;
                w->visible[i] = 0;
            } else {
                w->items[i].color = 0xFF555555;
                w->visible[i] = 1;
            }
            w->items[i].x = (s16)(0x280 - w->items[i].w) / 2;
#else
            w->items[i].color = 0xFF555555;
            w->visible[i] = 1;
#endif
        }
        w->step = 3;
        break;
    case 1:
        /* Step 1: the frame grows 20 lines a frame until it is 160 high. */
        w->items[1].y -= 10;
        w->items[1].h += 20;
        if (w->items[1].h >= 0xA0) {
            w->items[1].h = 0xA0;
        }
        if (w->items[1].y < 0x61) {
            w->items[1].y = 0x60;
            w->items[1].h = 0xA0;
            w->visible[2] = 1;
            w->step++;
        }
        break;
    case 2: {
        /* Step 2: the flash fades and spreads out, then goes. */
        s32 a = (w->items[2].color >> 24) & 0xFF;

        a -= 0x10;

        if (a <= 0) {
            w->visible[2] = 0;
            a = 0;
            w->step++;
        }
        w->items[2].color = (a << 24) | 0xFFFFFF;
        w->items[2].x -= 16;
        w->items[2].w += 32;
        if (w->items[2].h != 0) {
            w->items[2].y += 10;
            w->items[2].h -= 20;
            if (w->items[2].h <= 0) {
                w->items[2].h = 0;
            }
        }
        break;
    }
    case 3: {
        /* Step 3: the background and the frame fade down to their colours; then the entries appear. */
        s32 c = (u8)w->items[0].color - 0x22;

        if (c < 0x56) {
            c = 0x55;
        }
        w->items[0].color = 0xFF000000 | (c << 16) | (c << 8) | c;
        c = (u8)w->items[1].color - 10;
        if (c < 0xCE) {
            c = 0xCD;
        }
        w->items[1].color = 0xFF000000 | (c << 16) | (c << 8) | c;
        if (w->items[0].color == 0xFF555555 || w->items[1].color == 0xFFCDCDCD) {
            w->items[0].color = 0xFF555555;
            w->items[1].color = 0xFFCCCCCC;
            w->step++;
            w->sel = w->cursor;
            w->blink = 0;
            for (i = 4; i < 10; i++) {
#ifdef VERSION_F1_PAL
                if (i == 5) {
                    w->items[i].color = 0;
                    w->visible[i] = 0;
                } else {
                    w->items[i].color = 0xFF555555;
                    w->visible[i] = 1;
                }
#else
                w->items[i].color = 0xFF555555;
                w->visible[i] = 1;
#endif
            }
        }
        break;
    }
    case 4:
        /* Step 4: the entry under the cursor blinks (white, grey) for 5 frames, then stays white. */
        w->blink++;
        if (w->blink & 1) {
            w->items[w->sel + 4].color = -1;
        } else {
            w->items[w->sel + 4].color = 0xFF555555;
        }
        if (w->blink == 5) {
            w->items[w->sel + 4].color = -1;
            w->step++;
        }
        break;
    case 5:
        /* Step 5: wait for the cursor to move; then blink the new entry. */
        if (w->sel != w->cursor) {
            for (i = 4; i < 10; i++) {
                w->items[i].color = 0xFF555555;
            }
            w->sel = w->cursor;
            w->blink = 0;
            w->step--;
        }
        break;
    }
    /* Draw every visible picture, stopping after the last entry the menu has. */
    for (i = 0; i < 10; i++) {
        if (w->visible[i] && w->itemTex[i] != 0) {
            if (i - 4 >= w->entryCount) {
#ifdef VERSION_F1_PAL
                break;
#else
                return;
#endif
            }
            draw_title_picture(w->itemTex[i], &w->items[i]);
        }
    }
#ifdef VERSION_F1_PAL
    draw_menu_caption();
#endif
}

void draw_text_at_cursor(u8 *s);

/* Writes the main menu's entry names as text, centred, from entry first for n entries, the one under the cursor in
   another colour (yellow; the others grey). Letters are 28 dots square (0x1C) and 14 dots apart; the first line is 286
   dots (0x11E) from the top and each next one 24 dots (0x18) lower; the screen is 640 dots (0x280) wide. Used when
   the animated menu pictures are switched off.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Title_DrawMenuLabels(TitleWork *w, s32 first, s32 n) {
    u8 buf[128];
    s32 i;
    s32 x;
    s32 y;
    s32 len;

    set_active_font_draw_order(-2);
    set_font_square_size(0x1C);
    set_active_font_palette_index(0);
    for (y = 0x11E, i = first; i < first + n; y += 0x18, i++) {
        strcpy((char *)buf, get_mode_and_difficulty_label(i));
        len = strlen((char *)buf);
        x = (0x280 - len * 14) / 2;
        if (i == w->cursor + first) {
            set_active_font_packed_rgba(0x80008080);
        } else {
            set_active_font_packed_rgba(0x80808080);
        }
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(buf);
    }
}


/* --- state 2: the chosen menu entry --- */

void run_single_player_entry(TitleWork *w);
void request_launch_of_entry_one(TitleWork *w);
void run_menu_entry_2(TitleWork *w);
void run_menu_entry_3(TitleWork *w);
void run_menu_entry_4(TitleWork *w);
void HddInstall_RunScreen(TitleWork *w);
void start_chosen_game(TitleWork *w);

/* State 2: runs the screen of the main-menu entry the player chose: 0 the game start sub-menu, 1 the network game, 2
   the COLLECTION (File 1: a shop of prizes bought with points), 3 the records, 4 the options, 5 the hard disk install.
   When that screen sets the launch mark (w->launch: "start the game now"), the chosen game starts.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void run_chosen_menu_entry(TitleWork *w) {
    switch (w->chosenEntry) {
    case 0:
        run_single_player_entry(w);
        break;
    case 1:
        request_launch_of_entry_one(w);
        break;
    case 2:
        run_menu_entry_2(w);
        break;
    case 3:
        run_menu_entry_3(w);
        break;
    case 4:
        run_menu_entry_4(w);
        break;
    case 5:
        HddInstall_RunScreen(w);
        break;
    }
    if (w->launch != 0) {
        start_chosen_game(w);
    }
}

/* --- menu entry 0: the first sub-menu (two choices; the second needs the save's first unlock mark) --- */

void load_then_run_select_screen(TitleWork *w);
void draw_start_submenu(TitleWork *w);

/* Main menu entry 0: a sub-menu with two choices, then what the choice opens.
   Name: worked out from what it does.

   How the games differ: in File 1 both choices open the select screen; choice 1 needs the first unlock mark (value 1)
   of gSaveUnlockFlags, the save's record of what the player has opened up (what sets it is not known yet), and sets
   mark 1 of gBootInfo.flags, which skips the memory card question. File 2 runs its own select task for choice 0 and
   its memory card load screen (func_00550C90) for choice 1, and draws the sub-menu from a drawing job
   (Title_DrawMenuParts).

   Steps (w->sub):
     0      clear the players' earlier choices        (runs on into 1)
     1      wait 10 frames
     2      the player chooses                            -> 3 (chosen) or 6 (back)
     3, 4   close the movie, wait                         (each runs on into the next)
     5      run the chosen screen
     6, 7   back: close the movie, then the main menu

   Games: Both games.
   Versions: Japanese. */
void run_single_player_entry(TitleWork *w) {
    switch (w->sub) {
    case 0:
        /* Sub 0: clear gBootInfo (the players' choices) and put the cursor on the last choice. Runs on into sub 1. */
        memset(&gBootInfo, 0, sizeof(gBootInfo));
        w->unk6 = 1;
        w->cursor = w->savedChoice;
        w->timer = 0;
#ifdef VERSION_F2
        register_unique_render_callback_up(Title_DrawMenuParts);
#endif
        w->sub++;
    case 1:
        /* Sub 1: wait 10 frames. */
        if (++w->timer >= 10) {
            w->sub++;
            w->timer = 0;
        }
        break;
    case 2:
        /* Sub 2: cancel or 60 seconds untouched (0x708: 1800 frames at 30 a second) goes back; confirm picks the entry
           under the cursor. */
        if (++w->timer >= 0x708 || (w->pressed & PAD_BACK)) {
            request_bank_twelve_sound_by_event(1);
            w->sub = 6;
            w->timer = 0x14;
            AreaFade_Start(7);
            break;
        }
        /* Any button held restarts the 60 seconds. */
        if (w->held != 0) {
            w->timer = 0;
        }
        if (w->pressed & PAD_OK) {
            gBootInfo.flags = 0;
#ifdef VERSION_F2
            w->savedChoice = w->cursor;
            w->sub++;
            w->timer = 0x14;
            w->step = 0;
            w->unk3 = 0;
            request_bank_twelve_sound_by_event(4);
            AreaFade_Start(7);
#else
            if (w->cursor == 1) {
                if (!(gSaveUnlockFlags[0] & 1)) {
                    break;
                }
                w->savedChoice = w->cursor;
                gBootInfo.flags |= 1;
                w->sub++;
                w->timer = 0x14;
                w->step = 0;
                w->unk3 = 0;
                request_bank_twelve_sound_by_event(4);
                AreaFade_Start(7);
            } else {
                w->savedChoice = w->cursor;
                w->sub++;
                w->timer = 0x14;
                w->step = 0;
                w->unk3 = 0;
                request_bank_twelve_sound_by_event(4);
                AreaFade_Start(7);
            }
#endif
        /* Down moves to choice 1, up back to choice 0. */
        } else if (w->cursor <= 0 && (w->any & CTRL_MENU_DOWN)) {
            w->cursor++;
            request_bank_twelve_sound_by_event(2);
        } else if (w->cursor > 0 && (w->any & CTRL_MENU_UP)) {
            w->cursor--;
            request_bank_twelve_sound_by_event(2);
        }
        break;
    case 3:
        /* Sub 3: once the fade out is done, close the movie and wait 5 frames. Runs on into sub 4. */
        if (--w->timer != 0) {
            break;
        }
        stop_movie_and_set_wait(w);
        w->timer = 5;
        w->sub++;
    case 4:
        /* Sub 4: the wait. Runs on into sub 5. */
        if (--w->timer != 0) {
            break;
        }
        w->sub++;
    case 5:
        /* Sub 5: run the screen the choice opened. */
        switch (w->savedChoice) {
#ifdef VERSION_F2
        case 0:
            Title_RunSelectTask(w);
            break;
        case 1:
            func_00550C90(w);
            break;
#else
        case 0:
            load_then_run_select_screen(w);
            break;
        case 1:
            load_then_run_select_screen(w);
            break;
#endif
        case 2:
            break;
        }
        break;
    case 6:
        /* Sub 6: going back: close the movie, wait 10 frames. */
        if (--w->timer == 0) {
            Movie_Destroy();
            w->sub++;
            w->timer = 10;
        }
        break;
    case 7:
        /* Sub 7: back to the main menu. */
        if (--w->timer != 0) {
            return;
        }
        Frame_RunSystemFrames(3);
        Fade_ResetAll();
        return_to_main_menu(w);
#ifdef VERSION_F2
        unregister_render_callback(Title_DrawMenuParts);
#endif
        return;
    }
#ifndef VERSION_F2
    /* While the player is choosing, draw the sub-menu. */
    if (w->sub != 0 && w->sub < 3) {
        draw_start_submenu(w);
        return;
    }
#endif
}

void load_select_screen(TitleWork *w);
void run_select_state_machine(TitleWork *w);

/* Opens the select screen: on its first frame loads its pictures (load_select_screen), then runs it each frame. The
   player sees the scenario wheel come up after choosing to start a game.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void load_then_run_select_screen(TitleWork *w) {
    switch (w->step) {
    case 0:
        clear_frame_callbacks();
        load_select_screen(w);
        w->step++;
        break;
    case 1:
        run_select_state_machine(w);
        break;
    }
}

/* Draws File 1's game start sub-menu: the logo and the two choices, the one under the cursor blinking and then white.
   Choice 1 shows picture 11 when the first unlock mark (value 1) of gSaveUnlockFlags, the save's record of what the
   player has opened up, is on, and picture 12 (locked) when not.
   Runs every frame while that sub-menu is up.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void draw_start_submenu(TitleWork *w) {
    s32 i;
    s32 k;

    switch (w->step) {
    case 0:
        /* Step 0: set up the logo and the two choices, grey. */
        for (i = 0; i < 13; i++) {
            w->itemTex[i] = 0;
            w->visible[i] = 0;
        }
        w->itemTex[3] = w->tex[gTitleLogoTexId[0]];
        w->items[3] = gTitleSprites[3];
        w->items[3].color = -1;
        w->visible[3] = JP_PAL_F1(1, 0);
        w->itemTex[4] = w->tex[(&gTitleTexIds[0])[10]];
        w->items[4] = gTitleSprites[10];
        w->items[4].color = 0xFF555555;
        w->visible[4] = 1;
#ifdef VERSION_F1_PAL
        w->items[4].x = (s16)(0x280 - w->items[4].w) / 2;
#endif
        k = (gSaveUnlockFlags[0] & 1) ? 11 : 12;
        w->itemTex[5] = w->tex[(&gTitleTexIds[0])[k]];
        w->items[5] = gTitleSprites[k];
        w->items[5].color = 0xFF555555;
        w->visible[5] = 1;
#ifdef VERSION_F1_PAL
        w->items[5].x = (s16)(0x280 - w->items[5].w) / 2;
#endif
        w->sel = w->cursor;
        w->blink = 0;
        w->step = 1;
        break;
    case 1:
        /* Step 1: the choice under the cursor blinks for 5 frames, then stays white. */
        w->blink++;
        if (w->blink & 1) {
            w->items[w->sel + 4].color = -1;
        } else {
            w->items[w->sel + 4].color = 0xFF555555;
        }
        if (w->blink == 5) {
            w->items[w->sel + 4].color = -1;
            w->step++;
        }
        break;
    case 2:
        /* Step 2: wait for the cursor to move, then blink the new choice. */
        if (w->sel != w->cursor) {
            for (i = 4; i < 6; i++) {
                w->items[i].color = 0xFF555555;
            }
            w->sel = w->cursor;
            w->blink = 0;
            w->step--;
        }
        break;
    }
    for (i = 0; i < 6; i++) {
        if (w->visible[i] && w->itemTex[i] != 0) {
            draw_title_picture(w->itemTex[i], &w->items[i]);
        }
    }
#ifdef VERSION_F1_PAL
    draw_menu_caption();
#endif
}

#ifdef VERSION_F2

/* Draws File 2's collection sub-menu: the logo and two choices, each with its own picture: 0 the collection itself,
   1 the screen that offers COLLECTION or DATA CONVERT. The one under the cursor blinks and then stays white. It
   works as draw_start_submenu does.
   Runs every frame while that sub-menu is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Title_DrawPictureMenu(TitleWork *w) {
    s32 i;
    switch (w->step) {
    case 0:
        /* Step 0: set up the logo and the two choices, grey. */
        for (i = 0; i < 16; i++) {
            w->itemTex[i] = 0;
            w->visible[i] = 0;
        }
        w->itemTex[3] = w->tex[gTitleLogoTexId[0]];
        w->items[3] = gTitleSprites[3];
        w->items[3].color = -1;
        w->visible[3] = 1;
        w->itemTex[4] = w->tex[gCollectionChoiceTexIdA[0]];
        w->items[4] = gCollectionChoiceSpriteA;
        w->items[4].color = 0xFF555555;
        w->visible[4] = 1;
        w->itemTex[5] = w->tex[gCollectionChoiceTexIdB[0]];
        w->items[5] = gCollectionChoiceSpriteB;
        w->items[5].color = 0xFF555555;
        w->visible[5] = 1;
        w->sel = w->cursor;
        w->blink = 0;
        w->step = 1;
        break;
    case 1:
        /* Step 1: the choice under the cursor blinks for 5 frames, then stays white. */
        w->blink++;
        if (w->blink & 1) {
            w->items[w->sel + 4].color = -1;
        } else {
            w->items[w->sel + 4].color = 0xFF555555;
        }
        if (w->blink == 5) {
            w->items[w->sel + 4].color = -1;
            w->step++;
        }
        break;
    case 2:
        /* Step 2: wait for the cursor to move, then blink the new choice. */
        if (w->sel != w->cursor) {
            for (i = 4; i < 6; i++) {
                w->items[i].color = 0xFF555555;
            }
            w->sel = w->cursor;
            w->blink = 0;
            w->step--;
        }
        break;
    }
    for (i = 0; i < 6; i++) {
        if (w->visible[i] && w->itemTex[i] != 0) {
            draw_title_picture(w->itemTex[i], &w->items[i]);
        }
    }
}
#endif


#ifdef VERSION_F2

/* Draws File 2's game start sub-menu: the logo and two choices (0 the select screen, 1 the memory card load screen),
   each centred across the screen, the one under the cursor blinking and then white. The same as
   Title_DrawPictureMenu except for the pictures and the centring.
   Runs every frame while that sub-menu is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Title_DrawTwoEntryMenu(TitleWork *w) {
    s32 i;

    switch (w->step) {
    case 0:
        /* Step 0: set up the logo and the two choices, centred and grey. */
        for (i = 0; i < 13; i++) {
            w->itemTex[i] = 0;
            w->visible[i] = 0;
        }
        w->itemTex[3] = w->tex[gTitleLogoTexId[0]];
        w->items[3] = gTitleSprites[3];
        w->items[3].color = -1;
        w->items[3].x = (0x280 - w->items[3].w) / 2;
        w->visible[3] = 1;
        w->itemTex[4] = w->tex[gStartChoiceTexIdA[0]];
        w->items[4] = gStartChoiceSpriteA;
        w->items[4].color = 0xFF555555;
        w->items[4].x = (0x280 - w->items[4].w) / 2;
        w->visible[4] = 1;
        w->itemTex[5] = w->tex[gStartChoiceTexIdB[0]];
        w->items[5] = gStartChoiceSpriteB;
        w->items[5].color = 0xFF555555;
        w->items[5].x = (0x280 - w->items[5].w) / 2;
        w->visible[5] = 1;
        w->sel = w->cursor;
        w->blink = 0;
        w->step = 1;
        break;
    case 1:
        /* Step 1: the choice under the cursor blinks for 5 frames, then stays white. */
        w->blink++;
        if (w->blink & 1) {
            w->items[w->sel + 4].color = -1;
        } else {
            w->items[w->sel + 4].color = 0xFF555555;
        }
        if (w->blink == 5) {
            w->items[w->sel + 4].color = -1;
            w->step++;
        }
        break;
    case 2:
        /* Step 2: wait for the cursor to move, then blink the new choice. */
        if (w->sel != w->cursor) {
            for (i = 4; i < 6; i++) {
                w->items[i].color = 0xFF555555;
            }
            w->sel = w->cursor;
            w->blink = 0;
            w->step--;
        }
        break;
    }
    for (i = 0; i < 6; i++) {
        if (w->visible[i] && w->itemTex[i] != 0) {
            draw_title_picture(w->itemTex[i], &w->items[i]);
        }
    }
}
#endif

#ifdef VERSION_F2
void Title_DrawTwoEntryMenu(TitleWork *w);
void Title_DrawPictureMenu(TitleWork *w);

/* File 2's drawing job for the collection sub-menu (a drawing job is a small function the drawing code calls every
   frame). It draws the sub-menu while the player is choosing: the entry's sub-steps 1 (a short wait) and 2 (the
   choice).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Title_DrawPictureMenuCb(void) {
    if (gTitleWork->sub != 0 && gTitleWork->sub < 3) {
        Title_DrawPictureMenu(gTitleWork);
    }
}

/* File 2's drawing job for the game start sub-menu (a drawing job is a small function the drawing code calls every
   frame). It draws the sub-menu and the memory card message box while the player is choosing: the entry's sub-steps
   1 (a short wait) and 2 (the choice).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Title_DrawMenuParts(void) {
    TitleWork *w = gTitleWork;

    if (w->sub != 0 && w->sub < 3) {
        Title_DrawTwoEntryMenu(w);
        CardMessageBox_Draw(w);
    }
}
#endif
#ifdef VERSION_F1_PAL
/* The screens' text in the language set. */
char **get_scenario_text_lines(s32 file);
char **get_costume_names(void);
char **get_character_text(void);
char **get_suspended_game_question(void);
char **get_difficulty_names(void);
char **get_partner_choice_text(void);
char **get_no_items_text(void);
char *get_plain_yes_no_label_unchecked(s32 no);
void func_1B5090(const char *s);
extern u16 gOptionsScenario[];         /* the scenario */
extern u8 gSuspendedScenario[];        /* the scenario of the game the card holds (0: none) */
s32 func_0034B080(u8 c);
void draw_scenario_step(void);
void draw_character_step(void);
void draw_partner_step(void);
void draw_difficulty_step(void);
#define DRAW_STEP(call)
#define LAST_BREAK return   /* match: the last case returns by itself */
#define SELECT_BACK 0x20
#define DRAW_TEXT(s) func_1B5090(s)
#define CHARACTER_TEXT text
#define COSTUME_NAMES get_costume_names()
#else
#define DRAW_STEP(call) call
#define COSTUME_NAMES gSelectCostumeNames
#endif



/* --- the player select screen (select.tex) --- */


#define UI_SET(e, def)              \
    do {                            \
        (e)->used = 1;              \
        (e)->page = (def)->page;    \
        (e)->b = (def)->b;          \
        (e)->c = (def)->c;          \
        (e)->d = (def)->d;          \
        (e)->x = (def)->x;          \
        (e)->y = (def)->y;          \
        (e)->w = (def)->w;          \
        (e)->h = (def)->h;          \
        (e)->u0 = (def)->u0;        \
        (e)->v0 = (def)->v0;        \
        (e)->u1 = (def)->u1;        \
        (e)->v1 = (def)->v1;        \
        (e)->bx = (e)->x;           \
        (e)->by = (e)->y;           \
        (e)->bw = (e)->w;           \
        (e)->bh = (e)->h;           \
    } while (0)

#ifdef VERSION_F2
#ifdef VERSION_F2
#else
s32 D_00559540[27] = {
    0, 0x00010500, 0x00020A00, 0x00030F00, 0x00041400, 0x00051900, 0x00071E00, 0x00092300, 0x000A2800,
    0x000B2D00, 0x000C3200, 0x000D3700, 0x000E3C00, 0x000F4100, 0x00104600, 0x00114B00, 0x00125000, 0x00125900,
    0x0012DA80, 0x00135C00, 0x0013DD80, 0x00145F00, 0x0014E080, 0x00156200, 0x0015E380, 0x00166500, 0x00166880,
};
#endif
#else
/* Games: File 1 only.
   Versions: Japanese. */
s32 gSelectTextureIds[27] = {
    0x0, 0x10500, 0x20A00, 0x30F00, 0x41400, 0x51900, 0x71E00,
    0x92300, 0xA2800, 0xB2D00, 0xC3200, 0xD3700, 0xE3C00, 0xF4100,
    0x104600, 0x114B00, 0x125000, 0x125900, 0x12DA80, 0x135C00, 0x13DD80,
    0x145F00, 0x14E080, 0x156200, 0x15E380, 0x166500, 0x166880,
};
#endif
void *rescache_alloc_load_variantA(s32 id, u32 addr);

#ifdef VERSION_F2
#else
/* Games: File 1 only.
   Versions: Japanese. */
char *gPrizePictureFiles[68] = {
    "prize01.tm2", "prize02.tm2", "gallery01.tm2", "gallery02.tm2",
    "gallery03.tm2", "gallery04.tm2", "gallery05.tm2", "gallery06.tm2",
    "gallery07.tm2", "gallery08.tm2", "gallery09.tm2", "gallery10.tm2",
    "gallery11.tm2", "gallery12.tm2", "gallery13.tm2", "gallery14.tm2",
    "gallery15.tm2", "gallery16.tm2", "gallery17.tm2", "gallery18.tm2",
    "gallery19.tm2", "gallery20.tm2", "gallery21.tm2", "gallery22.tm2",
    "gallery23.tm2", "gallery24.tm2", "scr54_55.tm2", "scr56_57.tm2",
    "scr58_59.tm2", "scr60_61.tm2", "scr62_63.tm2", "scr64_65.tm2",
    "scr66_67.tm2", "scr68_69.tm2", "scr70_71.tm2", "scr72_73.tm2",
    "prize03.tm2", "costume01.tm2", "costume02.tm2", "costume03.tm2",
    "costume04.tm2", "costume05.tm2", "costume06.tm2", "costume07.tm2",
    "costume08.tm2", "costume09.tm2", "costume10.tm2", "costume11.tm2",
    "costume12.tm2", "costume13.tm2", "costume14.tm2", "costume15.tm2",
    "costume16.tm2", "costume17.tm2", "costume18.tm2", "costume19.tm2",
    "costume20.tm2", "costume21.tm2", "costume22.tm2", "costume23.tm2",
    "costume24.tm2", "costume25.tm2", "costume26.tm2", "costume27.tm2",
    "costume28.tm2", "costume29.tm2", "costume30.tm2", "costume31.tm2",
};
#endif
void run_collection_menu_task(TitleWork *w);

void request_launch_of_entry_one(TitleWork *w);
/* The PAL disc has these two as functions of this file only. */
#ifdef VERSION_F1_PAL
static void go_to_character_step(SelectWork *s);
static void go_to_difficulty_step(SelectWork *s);
#else
#define LAST_BREAK break
#define SELECT_BACK PAD_BACK
#define DRAW_TEXT(s) draw_text_at_cursor((u8 *)(s))
#define CHARACTER_TEXT gCharacterProfiles
#endif

#if defined(VERSION_F1_US)
extern u16 gOptionsScenario[];        /* the scenario */
#endif

/* Loads the 68 (0x44) pictures of File 1's COLLECTION from data\rom\tex\etc\prize\ (prizes, gallery pictures,
   screenshots and costumes) and keeps each one under resource number 0x2600 on.
   Runs when the player opens the COLLECTION from the main menu.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void load_prize_pictures(void) {
#ifdef VERSION_F1_PAL
    char **files;
#endif
    char name[256];
    u32 buf;
    s32 i;
    char *p;

#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    gOptionsScenario[0] = 0xFFFF;   /* the US and PAL discs first say that no scenario is chosen */
#endif
#ifdef VERSION_F1_PAL
    buf = gOptionsWorkMemory[0];
    files = Prize_GetPictureFiles();
    i = 0;
#else

    i = 0;
    buf = gOptionsWorkMemory[0];
#endif
    p = name;
    do {
#ifdef VERSION_F1_PAL
        sprintf(name, D_00556B90, *files);
#else
        sprintf(name, kTwoStringsFormat, kPrizeFolder, gPrizePictureFiles[i]);
#endif
        if (gfx_decode_image_dispatch(p, (void *)buf, 0x10001, 0) != 0) {
            rescache_alloc_load_variantA(i + 0x2600, buf);
        }
        i++;
#ifdef VERSION_F1_PAL
        files++;
#endif
    } while (i < 0x44);
}

/* Frees them. */
void release_prize_pictures(void);

#ifdef VERSION_F2   /* File 2 has a two-way screen at this address, drawn from a render callback */
void Title_DrawPictureMenuCb(void);
void Collection_RunTask(TitleWork *w);

/* File 2's main menu entry 2, the collection: a sub-menu of two choices, then the screen chosen (0 the collection, 1
   the screen that offers COLLECTION or DATA CONVERT, CollectionChoice_RunTask). Cancel, or 60 seconds (1800 frames
   at 30 a second) without a button, goes back to the main menu. It works as run_single_player_entry does.
   Runs every frame after the player picks it on the main menu.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void run_menu_entry_2(TitleWork *w) {
    switch (w->sub) {
    case 0:
        /* Sub 0: clear the players' choices and start drawing the sub-menu. Runs on into sub 1. */
        memset(&gBootInfo, 0, sizeof(gBootInfo));
        w->unk6 = 1;
        w->cursor = w->savedChoice;
        w->timer = 0;
        register_unique_render_callback_up(Title_DrawPictureMenuCb);
        w->sub++;
    case 1:
        /* Sub 1: wait 10 frames. */
        if (++w->timer >= 10) {
            w->sub++;
            w->timer = 0;
        }
        break;
    case 2:
        /* Sub 2: cancel or 60 seconds untouched goes back; confirm picks; down and up move between the two. */
        if (++w->timer >= 0x708 || (w->pressed & PAD_BACK)) {
            request_bank_twelve_sound_by_event(1);
            w->sub = 6;
            w->timer = 0x14;
            AreaFade_Start(7);
            break;
        }
        if (w->held != 0) {
            w->timer = 0;
        }
        if (w->pressed & PAD_OK) {
            w->sub++;
            w->timer = 0x14;
            w->step = 0;
            w->unk3 = 0;
            w->savedChoice = w->cursor;
            request_bank_twelve_sound_by_event(4);
            AreaFade_Start(7);
        } else if ((w->any & CTRL_MENU_DOWN) && w->cursor == 0) {
            w->cursor = 1;
            request_bank_twelve_sound_by_event(2);
        } else if ((w->any & CTRL_MENU_UP) && w->cursor == 1) {
            w->cursor = 0;
            request_bank_twelve_sound_by_event(2);
        }
        break;
    case 3:
        /* Sub 3: once the fade out is done, close the movie and stop drawing the sub-menu. Runs on into sub 4. */
        if (--w->timer != 0) {
            break;
        }
        stop_movie_and_set_wait(w);
        unregister_render_callback(Title_DrawPictureMenuCb);
        w->timer = 5;
        w->sub++;
    case 4:
        /* Sub 4: wait 5 frames. Runs on into sub 5. */
        if (--w->timer != 0) {
            break;
        }
        w->sub++;
    case 5:
        /* Sub 5: run the screen chosen. */
        switch (w->cursor) {
        case 0:
            Collection_RunTask(w);
            break;
        case 1:
            CollectionChoice_RunTask(w);
            break;
        }
        break;
    case 6:
        /* Sub 6: going back: close the movie, wait 10 frames. */
        if (--w->timer == 0) {
            Movie_Destroy();
            w->sub++;
            w->timer = 10;
        }
        break;
    case 7:
        /* Sub 7: back to the main menu. */
        if (--w->timer != 0) {
            return;
        }
        Frame_RunSystemFrames(3);
        Fade_ResetAll();
        return_to_main_menu(w);
        unregister_render_callback(Title_DrawPictureMenuCb);
        return;
    }
}
#else
/* File 1's main menu entry 2, the COLLECTION: shows "loading", loads its pictures and sounds, runs it
   (run_collection_menu_task) until it sets sub 3, then frees the pictures and goes back to the main menu.
   Runs every frame after the player picks it on the main menu.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void run_menu_entry_2(TitleWork *w) {
    switch (w->sub) {
    case 0:
        /* Sub 0: draw the loading picture. Runs on into sub 1. */
        Loading_DrawPictureThrice();
        w->sub++;
    case 1:
        /* Sub 1: load the prize pictures and the shop's sounds. */
        load_prize_pictures();
        load_shop_sound_bank();
        clear_collection_menu_context();
        w->sub++;
        break;
    case 2:
        /* Sub 2: run the COLLECTION. */
        run_collection_menu_task(w);
        break;
    case 3:
        /* Sub 3: done: free the pictures, back to the main menu. */
        release_prize_pictures();
        return_to_main_menu(w);
        break;
    }
}
#endif

/* Gets File 1's select screen ready: black background, its working memory cleared, its 27 pictures from select.tex
   (stored under number 0x4200), and the memory card picture save.tm2. Keeps the title cursor and gBootInfo.flags,
   which the select screen puts back after it rebuilds its lists.
   Runs when the player starts a single-player game from the main menu.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void load_select_screen(TitleWork *w) {
    SelectWork *s;
    u32 buf;

    set_background_colour(0);
    s = D_003065FC[0];
    memset(s, 0, sizeof(SelectWork));
    load_selection_textures_key_4200(gSelectTextureIds, s->tex, 0x1B);
    s->titleCursor = gBootInfoTitleCursor[0];
    s->bootFlags = gBootInfo.flags;
    set_current_asset_registry_key(0x4200);
    if (rescache_lookup_current(0x421B) == 0) {
        buf = gOptionsWorkMemory[0];
        if (gfx_decode_image_dispatch(kSavePictureFile, (void *)buf, 1, 0) != 0) {
            rescache_alloc_load_variantA(0x421B, buf);
            s->saveTex = rescache_lookup_current(0x421B);
        }
    }
}

void build_select_lists(TitleWork *w);
void Title_LeaveSelectScreen(TitleWork *w);
void draw_save_picture(SelectWork *s);
void run_scenario_step(TitleWork *w, SelectWork *s);
void run_character_step(TitleWork *w, SelectWork *s);
void run_partner_step(TitleWork *w, SelectWork *s);
void run_difficulty_step(TitleWork *w, SelectWork *s);

/* Moves the select screen's movie clock on; at 0x1A5E0 (108,000 counts) the movie stops, and 10 counts later it starts
   again. */
#define SELECT_MOVIE(s)                                 \
    do {                                                \
        (s)->movieTimer++;                              \
        if ((s)->movieTimer >= 0x1A5E0) {               \
            Movie_Destroy();                            \
            (s)->moviePlaying = 2;                      \
        }                                               \
        if ((s)->movieTimer >= 0x1A5EA) {               \
            Movie_StartSelectLoop();                            \
            (s)->moviePlaying = 1;                      \
            (s)->movieTimer = 0;                        \
        }                                               \
    } while (0)

#ifdef VERSION_F1_US
/* What the US select screen also calls. */
void PatchLoadinDNAS_Init(void);
s32 UpdatePatch_LoadStep(void);
s32 func_0034B080(u8 c);
#endif

#ifndef VERSION_F2
/* File 1's select screen, one frame at a time. First the memory card: if a suspended game is saved, the player is asked
   whether to resume it. Then the four steps of the select itself: scenario, character, partner, difficulty. After 5
   minutes (9000 frames at 30 a second) without a button on those steps the screen goes back to the main menu.

   States (s->state):
     0      start: skip the card when the sub-menu's second choice set gBootInfo.flags mark 1, or a game sent us
            back here
     1, 2   load the save from the card (SaveScreen_Run)    -> 3 (a suspended game) or 5
     3      "Suspended data exists. Resume from it? Resuming erases it. (No erases it too.)" Yes / No
     4      erase the suspended game from the card
     5      fade out: resume the suspended game, or go on
     6, 7   build the lists, start the background movie
     8      the scenario step     9 the character step     10 the partner step     11 the difficulty step
     12-14  back to the main menu
   The background movie restarts when its clock reaches 0x1A5E0 (108,000). On steps 8 to 11 the clock goes up twice a
   frame (in SELECT_MOVIE and again at the end), so that is every 54,000 frames: 30 minutes at 30 a second.

   Runs every frame of the select screen.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void run_select_state_machine(TitleWork *w) {
#ifdef VERSION_F1_PAL
    char buf[16];
    s32 y;
    s32 i;
    char **text;
    SelectWork *s;

    s = D_003065FC[0];
#else
    SelectWork *s = D_003065FC[0];
#endif
#ifdef VERSION_F1_US
    s32 i;
    s32 y;
#endif

    s->held = gMenuPadHeld[0];
    s->pressed = gMenuPad.pressed;
    s->nav = gMenuPadRepeat[0] | s->pressed;
    /* On the four select steps, count frames without a button; 9000 of them (5 minutes) fade the music and leave. */
    if (s->state >= 8 && s->state < 12) {
        s->idle++;
        if (s->held != 0) {
            s->idle = 0;
        }
        if (s->idle >= 9000) {
            request_bank_twelve_sound_by_event(1);
            configure_stream_channel_level_ramp(0, 0, 0x14);
            s->state = 12;
            s->sel = 0;
            s->sub = 0;
        }
    }
    switch (s->state) {
    case 0:
        /* State 0: decide whether to read the memory card. */
        Frame_RunSystemFrames(3);
        Fade_ResetAll();
        /* D_00306659 3: a finished game sent the player back here (init_title_task reads the same note). */
        if (D_00306659[0] == 3) {
            D_00306659[0] = 0;
#if !defined(VERSION_F1_US) && !defined(VERSION_F1_PAL)
            if (!(gBootInfo.flags & 1)) {
                gHasSuspendedGame[0] = 0;
                gBootInfo.resume = 0;
            }
#endif
            s->state = 6;
        } else if (gBootInfo.flags & 1) {
            s->state = 6;
        } else {
#if !defined(VERSION_F1_US) && !defined(VERSION_F1_PAL)
            gHasSuspendedGame[0] = 0;
#endif
            AreaFade_Start(10);
            s->timer = 10;
            s->state++;
        }
        break;
    case 1:
        /* State 1: after 10 frames, open the card screen to load the save. */
        if (--s->timer == 0) {
#ifdef VERSION_F1_PAL
            s->pal_unk8570 = gOptions.language;
            gHasSuspendedGame[0] = 0;
#endif
            Card_SetUpScreen(3, 2);
            s->state++;
        }
        break;
    case 2:
#ifdef VERSION_F1_US
        /* The US discs load the DNAS data first (step 20), and only then look at what the card held. */
        if (SaveScreen_Run() == 0) {
            s->state = 20;
            PatchLoadinDNAS_Init();
        }
#elif defined(VERSION_F1_PAL)
        /* The PAL disc asks what the card held only once the save screen is done. */
        if (SaveScreen_Run() == 0) {
            if (McActResult() == 0) {
                gOptionsScenario[0] = 0;
                if (gSuspendedScenario[0] != 0) {
                    gOptionsScenario[0] = gSuspendedScenario[0];
                    gHasSuspendedGame[0] = 1;
                    gBootInfo.suspended = 1;
                    s->state++;
                    s->sel = 0;
                } else {
                    s->state = 5;
                    s->sel = 0;
                    AreaFade_Start(9);
                    s->timer = 10;
                }
            } else {
                s->state = 5;
                s->sel = 0;
                AreaFade_Start(9);
                s->timer = 10;
            }
        }
#else
        /* State 2: wait for the card screen to finish. A suspended game goes to the question (3); else fade out (5). */
        if (SaveScreen_Run() == 0) {
            if (gBootInfo.suspended != 0) {
                s->state++;
                s->sel = 0;
            } else {
                s->state = 5;
                s->sel = 0;
                AreaFade_Start(9);
                s->timer = 10;
            }
        }
#endif
        break;
    case 3:
#ifdef VERSION_F1_US
        /* The US discs keep watching the card while the question is up, and drop the question when the card goes. */
        if (McActConChk(0) == 0) {
            play_bank_sound_default(1, 0);
            gHasSuspendedGame[0] = 0;
            gBootInfo.resume = 0;
            gBootInfo.suspended = 0;
            s->state = 5;
            AreaFade_Start(9);
            s->timer = 10;
            s->sel = 1;
        } else {
            McActMain();
            if ((s->nav & 8) && s->sel == 0) {
                play_bank_sound_default(2, 0);
                s->sel = 1;
            } else if ((s->nav & 4) && s->sel == 1) {
                play_bank_sound_default(2, 0);
                s->sel = 0;
            } else if (s->pressed & PAD_OK) {
                play_bank_sound_default(0, 0);
                Card_SetUpScreen(3, 4);
                s->state = 4;
                break;
            }
        }
        y = 0x90;
        set_active_font_draw_order(-2);
        set_font_square_size(0x14);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(0x64, y);
        for (i = 0; i < 5; i++) {
            draw_text_at_cursor((u8 *)gSuspendQuestionLines[i]);
            y += 0x14;
            set_active_font_cursor_xy(0x64, y);
        }
        set_active_font_cursor_xy(0x118, y + 0x14);
#else
        /* State 3: the question. Right and left move between Yes and No; confirm erases the suspended game (4). */
        if ((s->nav & CTRL_MENU_RIGHT) && s->sel == 0) {
            play_bank_sound_default(2, 0);
            s->sel = 1;
        } else if ((s->nav & CTRL_MENU_LEFT) && s->sel == 1) {
            play_bank_sound_default(2, 0);
            s->sel = 0;
        } else if (s->pressed & PAD_OK) {
            play_bank_sound_default(0, 0);
#ifdef VERSION_F1_PAL
            if (gBootInfo.suspended == 1) {
                if (s->sel == 1) {
                    gBootInfo.resume = 0;
                    gBootInfo.suspended = 0;
                } else {
                    gBootInfo.resume = 1;
                }
            } else {
                gBootInfo.resume = 0;
                gBootInfo.suspended = 0;
            }
            s->state = 5;
            s->sel = 0;
            AreaFade_Start(9);
            s->timer = 10;
#else
            Card_SetUpScreen(3, 4);
            s->state = 4;
#endif
            break;
        }
#ifdef VERSION_F1_PAL
        y = 0x90;
        set_active_font_draw_order(-2);
        set_font_square_size(0x14);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(0x64, y);
        text = get_suspended_game_question();
        for (i = 0; i < 5; i++) {
            func_1B5090(text[i]);
            y += 0x14;
            set_active_font_cursor_xy(0x64, y);
        }
        set_active_font_cursor_xy(0x8C, y - 0x14);
        if (s->sel == 0) {
            set_active_font_packed_rgba(0x80000080);
            strcpy(buf, get_plain_yes_no_label_unchecked(0));
            func_1B5090(buf);
            set_active_font_packed_rgba(0x80808080);
            sprintf(buf, kSlashNoWord, get_plain_yes_no_label_unchecked(1));
            func_1B5090(buf);
        } else {
            set_active_font_packed_rgba(0x80808080);
            sprintf(buf, kYesSlashWord, get_plain_yes_no_label_unchecked(0));
            func_1B5090(buf);
            set_active_font_packed_rgba(0x80000080);
            strcpy(buf, get_plain_yes_no_label_unchecked(1));
            func_1B5090(buf);
        }
        break;
#else
        /* Write the four lines of the question and Yes / No, the chosen answer in red. */
        set_active_font_draw_order(-2);
        set_font_square_size(0x14);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(0x64, 0x90);
        draw_text_at_cursor((u8 *)gSuspendQuestionLines[0]);
        set_active_font_cursor_xy(0x64, 0xA4);
        draw_text_at_cursor((u8 *)gSuspendQuestionLines[1]);
        set_active_font_cursor_xy(0x64, 0xB8);
        draw_text_at_cursor((u8 *)gSuspendQuestionLines[2]);
        set_active_font_cursor_xy(0x64, 0xCC);
        draw_text_at_cursor((u8 *)gSuspendQuestionLines[3]);
        set_active_font_cursor_xy(0x118, 0xE0);
#endif
        if (s->sel == 0) {
            set_active_font_packed_rgba(0x80000080);
            draw_text_at_cursor((u8 *)kYesWord);
            set_active_font_packed_rgba(0x80808080);
            draw_text_at_cursor((u8 *)kSlashNoWord);
        } else {
            set_active_font_packed_rgba(0x80808080);
            draw_text_at_cursor((u8 *)kYesSlashWord);
            set_active_font_packed_rgba(0x80000080);
            draw_text_at_cursor((u8 *)kNoWord);
        }
        break;
#endif
    case 4:
        /* State 4: wait for the card screen. Resume only when the card worked, a game was suspended and the answer was
           Yes. */
        if (SaveScreen_Run() == 0) {
            if (McActResult() == 0) {
                if (gBootInfo.suspended == 1) {
                    if (s->sel == 1) {
                        gBootInfo.resume = 0;
                        gBootInfo.suspended = 0;
                    } else {
                        gBootInfo.resume = 1;
                    }
                } else {
                    gBootInfo.resume = 0;
                    gBootInfo.suspended = 0;
                }
            } else {
                gBootInfo.resume = 0;
                gBootInfo.suspended = 0;
            }
            s->state = 5;
            s->sel = 0;
            AreaFade_Start(9);
            s->timer = 10;
        }
        break;
    case 5:
        /* State 5: after the fade, resume the suspended game at once, or go on to the select steps. */
        if (--s->timer == 0) {
            if (gBootInfo.resume != 0) {
                Frame_RunSystemFrames(3);
                Fade_ResetAll();
                Title_LeaveSelectScreen(w);
                gBootInfo.suspended = 0;
                gBootInfo.resume = 1;
                w->launch = 1;
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
                gBootInfo.scenario = gOptionsScenario[0];
                gBootInfo.file = func_0034B080(gBootInfo.scenario);
#endif
                return;
            }
            s->state = 6;
        }
        break;
    case 6:
        /* State 6: build the lists from the save, put back the cursor and flags, load the event list, start the movie.
           */
        build_select_lists(w);
        gBootInfoTitleCursor[0] = s->titleCursor;
        gBootInfo.flags = s->bootFlags;
        load_item_message_event_list(gOptionsWorkMemory[0] + 0x33F000);
        s->state++;
        s->sel = 0;
        if (disabled_feature_query_zero(0xE) != 0) {
            s->timer = 1;
        } else {
            s->timer = 0x96;
            Movie_StartSelectLoop();
            s->moviePlaying = 1;
        }
        break;
    case 7:
        /* State 7: wait for the movie, then start the select music (stream 0x45). */
        s->timer--;
        if (Movie_GetState() == 2 || s->timer <= 0) {
            s->timer = 0;
            s->state++;
            request_stream_or_prior_transition(0, 0x45, 0);
        }
        AreaFade_Start(8);
        break;
    case 8:
        /* State 8: the scenario step. */
        run_scenario_step(w, s);
        if (s->state == 8 && s->moviePlaying != 0) {
            SELECT_MOVIE(s);
        }
        break;
    case 9:
        /* State 9: the character step. */
        run_character_step(w, s);
        if (s->state == 9 && s->moviePlaying != 0) {
            SELECT_MOVIE(s);
        }
        break;
    case 10:
        /* State 10: the partner step. */
        run_partner_step(w, s);
        if (s->state == 10 && s->moviePlaying != 0) {
            SELECT_MOVIE(s);
        }
        break;
    case 11:
        /* State 11: the difficulty step. */
        run_difficulty_step(w, s);
        break;
    case 12:
        /* States 12 to 14: fade out, close the movie, free the pictures, back to the main menu. */
        s->state++;
        s->timer2 = 0x14;
        AreaFade_Start(7);
        break;
    case 13:
        Movie_Destroy();
        s->timer2 = 10;
        s->state++;
        break;
    case 14:
        if (--s->timer2 == 0) {
            Title_LeaveSelectScreen(w);
            Fade_ResetAll();
            return_to_main_menu(w);
            return;
        }
        return;
#ifdef VERSION_F1_US
    case 20:
        if (UpdatePatch_LoadStep() != 0) {
            if (McActResult() == 0 && gHasSuspendedGame[0] != 0) {
                if (gOptionsScenario[0] != 0) {
                    gBootInfo.suspended = 1;
                    s->state = 3;
                    s->sel = 0;
                    McActCheckSet();
                    McActMain();
                } else {
                    s->state = 5;
                    s->sel = 0;
                    AreaFade_Start(9);
                    s->timer = 10;
                }
            } else {
                s->state = 5;
                s->sel = 0;
                AreaFade_Start(9);
                s->timer = 10;
            }
        }
        break;
#endif
    }
    /* The same clock again, with its own step (movieStep): with SELECT_MOVIE above it goes up twice a frame. */
    if (s->state >= 8 && s->state < 12 && s->moviePlaying != 0) {
        s->movieTimer++;
        switch (s->movieStep) {
        case 0:
            if (s->movieTimer >= 0x1A5E0) {
                Movie_Destroy();
                s->moviePlaying = 2;
                s->movieStep = 1;
            }
            break;
        case 1:
            if (s->movieTimer >= 0x1A5EA) {
                Movie_StartSelectLoop();
                s->moviePlaying = 1;
                s->movieTimer = 0;
                s->movieStep = 0;
            }
            break;
        }
    }
#ifdef VERSION_F1_US
    if ((s->state > 0 && s->state < 6) || s->state == 20) {
        draw_save_picture(s);
    }
#else
    /* While the memory card is in use, draw the card picture. */
    if (s->state > 0 && s->state < 6) {
        draw_save_picture(s);
    }
#endif
}
#endif /* File 1 only: File 2 keeps no suspended-game question here (gBootInfo.suspended) */


/* Leaving the select screen: stops the music and frees its pictures (28 of them, 0x1C; File 2: 36, 0x24).
   Runs when the player leaves the select screen, either way.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Title_LeaveSelectScreen(TitleWork *w) {
    stop_three_stream_channels();
#ifdef VERSION_F2
    release_selection_textures(0x24);
#else
#ifdef VERSION_F1_PAL
    clear_frame_callbacks();
#endif
    release_selection_textures(0x1C);
#endif
}

/* Draws the memory card picture (save.tm2) on the select screen while the card is in use, when it was loaded.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void draw_save_picture(SelectWork *s) {
    if (s->saveTex != 0) {
        begin_render_pass_once();
        flSetRenderState(RS_BLEND_OP, 0);
        flSetRenderState(RS_ALPHA_TEST, 5);
        flSetRenderState(RS_ALPHA_REF, 0);
        flSetRenderState(RS_TEX_FILTER, 0);
        flSetRenderState(RS_ZWRITE, 0);
        flReloadTexture(1, &s->saveTex);
        flSetRenderState(RS_TEXTURE, s->saveTex);
        set_blend_mode(4, 5);
        Sprite2D_DrawTexRectScreen(&gSavePictureSprite);
    }
}

#ifdef VERSION_F2
#ifdef VERSION_F2
#else
UiDef D_005589C0[18] = {
    { 6, 0, 0, 0, 0, 0, 56, 128, 0, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 56, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 112, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 168, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 224, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 280, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 336, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 392, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 448, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 0, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 56, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 112, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 168, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 224, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 280, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 336, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 392, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 448, 0, 56, 128 },
};
#endif
#ifdef VERSION_F2
#else
UiDef D_00559120[5] = {
    { 26, 2, 0, 0, 184, 72, 56, 32, 0, 0, 56, 32 },
    { 4, 4, 0, 0, 160, 76, 106, 18, 0, 190, 96, 18 },
    { 4, 0, 0, 0, 176, 144, 72, 16, 96, 190, 72, 16 },
    { 25, 3, 0, 0, 184, 72, 56, 32, 0, 0, 32, 32 },
    { 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};
#endif
#ifdef VERSION_F2
#else
UiDef D_00559190[27] = {
    { 7, 0, 0, 0, 288, 112, 352, 320, 0, 0, 256, 256 },
    { 5, 0, 0, 0, 56, 32, 72, 32, 128, 192, 72, 32 },
    { 5, 0, 0, 0, 128, 32, 384, 32, 200, 192, 16, 32 },
    { 5, 0, 1, 0, 512, 32, 72, 32, 128, 192, 72, 32 },
    { 0, 0, 0, 0, 192, 34, 256, 32, 0, 224, 256, 32 },
    { 2, 0, 0, 0, 56, 112, 256, 32, 0, 192, 256, 32 },
    { 15, 0, 0, 0, 88, 112, 192, 32, 0, 0, 192, 32 },
    { 15, 0, 0, 0, 88, 112, 192, 32, 0, 32, 192, 32 },
    { 16, 0, 0, 0, 63, 180, 242, 24, 0, 0, 32, 32 },
    { 1, 0, 0, 0, 56, 176, 256, 32, 0, 224, 256, 32 },
    { 1, 0, 0, 0, 56, 176, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 180, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 224, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 228, 256, 32, 0, 0, 256, 32 },
    { 2, 0, 0, 0, 56, 112, 256, 32, 0, 192, 256, 32 },
    { 15, 0, 0, 0, 104, 112, 160, 32, 0, 64, 160, 32 },
    { 15, 0, 0, 0, 104, 108, 160, 32, 0, 92, 160, 32 },
    { 1, 0, 0, 0, 56, 176, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 180, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 176, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 180, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 224, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 228, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 272, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 280, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 320, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 328, 256, 32, 0, 0, 256, 32 },
};
#endif
#ifdef VERSION_F2
#else
UiDef D_00558430[5] = {
    { 2, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 4, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 0, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 3, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 1, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
};
#endif
#else

/* Games: File 1 only.
   Versions: Japanese. */
UiDef gWheelPictures[18] = {
    { 6, 0, 0, 0, 0, 0, 56, 128, 0, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 56, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 112, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 168, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 224, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 280, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 336, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 392, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 448, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 0, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 56, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 112, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 168, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 224, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 280, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 336, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 392, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 448, 0, 56, 128 },
};

/* Games: File 1 only.
   Versions: Japanese. */
UiDef gWheelArrowPictures[5] = {
    { 26, 2, 0, 0, 184, 72, 56, 32, 0, 0, 56, 32 },
    { 4, 4, 0, 0, 160, 76, 106, 18, 0, 190, 96, 18 },
    { 4, 0, 0, 0, 176, 144, 72, 16, 96, 190, 72, 16 },
    { 25, 3, 0, 0, 184, 72, 56, 32, 0, 0, 32, 32 },
    { 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

/* Games: File 1 only.
   Versions: Japanese. */
UiDef gEventListPictures[27] = {
    { 7, 0, 0, 0, 288, 112, 352, 320, 0, 0, 256, 256 },
    { 5, 0, 0, 0, 56, 32, 72, 32, 128, 192, 72, 32 },
    { 5, 0, 0, 0, 128, 32, 384, 32, 200, 192, 16, 32 },
    { 5, 0, 1, 0, 512, 32, 72, 32, 128, 192, 72, 32 },
    { 0, 0, 0, 0, 192, 34, 256, 32, 0, 224, 256, 32 },
    { 2, 0, 0, 0, 56, 112, 256, 32, 0, 192, 256, 32 },
    { 15, 0, 0, 0, 88, 112, 192, 32, 0, 0, 192, 32 },
    { 15, 0, 0, 0, 88, 112, 192, 32, 0, 32, 192, 32 },
    { 16, 0, 0, 0, 63, 180, 242, 24, 0, 0, 32, 32 },
    { 1, 0, 0, 0, 56, 176, 256, 32, 0, 224, 256, 32 },
    { 1, 0, 0, 0, 56, 176, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 180, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 224, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 228, 256, 32, 0, 0, 256, 32 },
    { 2, 0, 0, 0, 56, 112, 256, 32, 0, 192, 256, 32 },
    { 15, 0, 0, 0, 104, 112, 160, 32, 0, 64, 160, 32 },
    { 15, 0, 0, 0, 104, 108, 160, 32, 0, 92, 160, 32 },
    { 1, 0, 0, 0, 56, 176, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 180, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 176, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 180, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 224, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 228, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 272, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 280, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 320, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 328, 256, 32, 0, 0, 256, 32 },
};

/* Games: File 1 only.
   Versions: Japanese. */
UiDef gSaveFileFrames[5] = {
    { 2, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 4, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 0, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 3, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 1, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
};
#endif
s32 func_0034B080(u8 c);

/* The parts of the save data the select screen reads: the files that exist, each file's items, score and costume
   slots. */
typedef struct {
    u8 pad0[0x16];
    u16 score;              /* 0x16 */
    u8 pad18[0x58 - 0x18];
    u16 slot[8][4];         /* 0x58 */
} SaveFileRec;
typedef struct {
#ifdef VERSION_F1_PAL       /* the PAL disc's save is shorter */
    u8 pad0[0x4C8];
    s32 itemBits[5][2];     /* 0x4C8: per file, a bit per item */
    u8 pad4F0[0x66C - 0x4F0];
    SaveFileRec file[5];    /* 0x66C */
    u8 pad964[0x2340 - 0x964];
    s32 fileBits[1];        /* 0x2340: a bit per file that exists */
#else
    u8 pad0[0x51C];
    s32 itemBits[5][2];     /* 0x51C: per file, a bit per item */
    u8 pad544[0x23A4 - 0x544];
    SaveFileRec file[5];    /* 0x23A4 */
    u8 pad269C[0x4078 - 0x269C];
    s32 fileBits[1];        /* 0x4078: a bit per file that exists */
#endif
} SelectSave;
#define SELECT_SAVE ((SelectSave *)&gSystemSave)

/* The per-file lists of the select screen sit at fixed distances from each other; one pointer into the first reaches
   the entry of file place n in all of them. */
typedef struct {
    u8 pad0[0x28];
    s32 shown;              /* 0x28: the file's place on the screen is filled */
    u8 pad2C[0xB8 - 0x2C];
    s32 file;               /* 0xB8: save file number */
    u8 padBC[0x144 - 0xBC];
    s32 score;              /* 0x144 */
    u8 pad148[0x1D0 - 0x148];
    s32 scenarioNo;             /* 0x1D0 */
} SelectColumn;
/* The item count sits too far into the struct for a 16-bit offset: the original adds the whole offset to the column
   pointer. */
/* Code note: written as a raw distance, as the original's machine code adds it in one piece. */
#define SELECT_ITEM_COUNT(col) (*(s32 *)((u8 *)(col) + 0x8290))

/* Sets File 1's select screen up from the save. Clears the players' earlier picks, puts up the screen's pictures from
   their tables, and lists the scenarios ("files") the save has opened, each with its score (at most 9999), the events
   found in it, its scroll bar, the percentage of events found, and which of its eight costume slots hold something.
   Then it picks the scenario the wheel starts on. After the sub-menu's second choice: the first. Else, while the fifth
   scenario is not opened: always the newest. Once it is: the fifth while it has never been played (score 0); after
   that the scenario of the last game played (D_0030665B, the scenario's number), or the first when that one is not
   listed. The scroll bar: a list of more than 12 events gets a bar 200 dots long in all, a
   handle of 12/count of it, and a step per line, so that the handle reaches the bottom at the last line.
   Runs when the select screen opens.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void build_select_lists(TitleWork *w) {
    SelectWork *s;
    BootInfo *opt;
    UiElem *e;
    UiDef *d;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    SelectColumn *row;
    s32 m;
    s32 c;
    s32 v;
    f32 f;
    s32 cnt;
    SelectColumn *col;

    gBootInfo.scenario = 0;
    opt = &gBootInfo;
    s = D_003065FC[0];
    for (i = 0; i < 4; i++) {
        opt->playerCharacter[i] = 0;
        opt->playerModel[i] = 0;
        opt->playerCostume[i] = 0;
    }
    /* One player, no partners, until the player picks them. */
    opt->playerCount = 1;
    opt->partnerCount = 0;
    /* Put up the screen's pictures: the main set at element 35, the wheel arrows and frames at 128, the item list at
       256. */
    e = &s->elems[35];
    d = gSelectPictures;
    for (i = 6; i < 128; i++, d++, e++) {
        if (d->page == 0xFF) {
            break;
        }
        UI_SET(e, d);
        e->color = -1;
    }
    e = &s->elems[128];
    d = gWheelPictures;
    for (i = 0; i < 93; i++, d++, e++) {
        if (d->page == 0xFF) {
            break;
        }
        UI_SET(e, d);
        e->color = -1;
    }
    d = gWheelArrowPictures;
    for (i = 0; i < 4; i++, d++, e++) {
        if (d->page == 0xFF) {
            break;
        }
        UI_SET(e, d);
        e->color = -1;
    }
    e = &s->elems[256];
    d = gEventListPictures;
    for (i = 0; i < 27; i++, d++, e++) {
        if (d->page == 0xFF) {
            break;
        }
        UI_SET(e, d);
        e->color = -1;
    }
    /* Every place on the wheel starts empty. */
    for (i = 0; i < 35; i++) {
        s->file[i] = -1;
        s->score[i] = 0;
        s->scenarioNo[i] = -1;
    }
    n = 0;
    /* For each of the five scenarios the save has opened (a bit in fileBits): its place on the wheel, its score, its
       events found and the scroll bar. */
    for (i = 0; i <= 4; i++) {
        s32 word = SELECT_SAVE->fileBits[i >> 5];
        if (word & (1 << (i % 32))) {
            /* The file number sits 0xB8 (184) bytes into a column: step back that far to reach the column's start. */
            col = (SelectColumn *)((u8 *)&s->file[n] - 0xB8);
            col->file = i;
            /* func_0034B0C0: the scenario number at this place in the scenario list. */
            col->scenarioNo = func_0034B0C0(i);
            v = SELECT_SAVE->file[i].score;
            if (v > 9999) {
                v = 9999;
            }
            col->score = v;
            SELECT_ITEM_COUNT(col) = 0;
            k = 0;
            for (j = 0; j < 64; j++) {
                if (SELECT_SAVE->itemBits[i][j >> 5] & (1 << (j & 0x1F))) {
                    s->items[n][k] = j;
                    k++;
                    SELECT_ITEM_COUNT(col)++;
                }
            }
            cnt = SELECT_ITEM_COUNT(col);
            if (cnt < 13) {
                f = 0.0f;
            } else {
                f = 12.0f / (f32)cnt;
            }
            if (cnt - 12 <= 0) {
                s->itemBarStep[n] = 0;
                s->itemBarHeight[n] = 0;
            } else {
                s->itemBarHeight[n] = 200.0f * f;
                s->itemBarStep[n] = (200 - s->itemBarHeight[n]) / (s16)(SELECT_ITEM_COUNT(col) - 12);
                s->itemBarHeight[n] +=
                    (s16)(200 - (s->itemBarHeight[n] + s->itemBarStep[n] * (SELECT_ITEM_COUNT(col) - 12)));
            }
            n++;
        }
        /* The percentage of this scenario's events the player has found. */
        s->eventsFoundPercent[i] = Stats_GetItemsFoundPercent(i & 0xFF) & 0xFF;
        /* Which of the eight costume slots of this scenario hold anything (shown lit). */
        for (j = 0; j < 8; j++) {
            if (SELECT_SAVE->file[i].slot[j][0] != 0 || SELECT_SAVE->file[i].slot[j][1] != 0
                    || SELECT_SAVE->file[i].slot[j][2] != 0 || SELECT_SAVE->file[i].slot[j][3] != 0) {
                s->costumeSlotUsed[i][j] = 1;
            } else {
                s->costumeSlotUsed[i][j] = 0;
            }
        }
    }
    s->files = n;
    /* Where the wheel starts (see the opening comment). func_0034B080 gives the wheel place of a scenario number. */
    if (!(gBootInfo.flags & 1)) {
        if (s->file[n - 1] == 4) {
            if (s->score[n - 1] == 0) {
                s->cur = n - 1;
            } else {
                c = D_0030665B[0];
                for (k = 0; k < n; k++) {
                    if (s->scenarioNo[k] == c) {
                        break;
                    }
                }
                if (k >= n) {
                    s->cur = 0;
                } else {
#ifdef VERSION_F1_PAL
                    s->cur = k;
#else
                    s->cur = func_0034B080(c);
#endif
                }
            }
        } else {
            s->cur = n - 1;
        }
    } else {
        s->cur = 0;
    }
    /* Give each listed scenario its picture (a plain one for numbers past 4), the first one lit. */
    m = 0;
    for (i = 0; i < 35; i++) {
        row = (SelectColumn *)((s32 *)s + i);
        c = row->file;
        if (c != -1) {
            if (c < 5) {
                d = &gSaveFileFrames[c];
            } else {
                /* Fill the rest of the wheel with the plain picture. */
                d = &gEmptySaveFile;
            }
            e = &s->elems[m];
            UI_SET(e, d);
            if (i == 0) {
                e->color = -1;
            } else {
                e->color = 0xFF808080;
            }
            row->shown = 1;
            m++;
        }
    }
    d = &gEmptySaveFile;
    for (e = &s->elems[m]; m < 35; m++, e++) {
        UI_SET(e, d);
        e->color = 0xFF808080;
        s->shown[m] = -1;
    }
}

void step_scenario_wheel_turn(SelectWork *s, s32 dir);
void ScenarioWheel_FadeArrow(UiElem *e, s32 n);
#ifndef VERSION_F1_PAL
void go_to_character_step(SelectWork *s);
#endif
void hide_scenario_wheel_arrows(SelectWork *s);
void show_scenario_wheel(SelectWork *s);
void show_scenario_item_list(SelectWork *s);
#ifndef VERSION_F1_PAL
void draw_scenario_step(SelectWork *s);
#endif

#ifdef VERSION_F2
#ifdef VERSION_F2
#else
s16 D_005593B0[35] = {
    112, 392, 554, 716, 800, 800, 800, 800, 800, 800, 800, 800,
    800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800,
    800, 800, 800, 800, 800, 800, 800, 800, 800, -220, -66,
};
s16 D_00559400[35] = {
    80, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
    156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
    156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
};
s16 D_00559450[35] = {
    256, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
    154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
    154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
};
s16 D_005594A0[35] = {
    192, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
    116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
    116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
};
#endif
#else
/* Games: File 1 only.
   Versions: Japanese. */
s16 gWheelX[35] = {
    112, 392, 554, 716, 800, 800, 800, 800, 800, 800, 800, 800,
    800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800,
    800, 800, 800, 800, 800, 800, 800, 800, 800, -220, -66,
};
/* Games: File 1 only.
   Versions: Japanese. */
s16 gWheelY[35] = {
    80, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
    156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
    156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
};
/* Games: File 1 only.
   Versions: Japanese. */
s16 gWheelWidth[35] = {
    256, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
    154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
    154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
};
/* Games: File 1 only.
   Versions: Japanese. */
s16 gWheelHeight[35] = {
    192, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
    116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
    116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
};
#endif

/* Puts the scenario pictures on the wheel, the chosen one (s->cur) in front and the others along the row from the place
   tables (gWheelX x, gWheelY y, gWheelWidth width, gWheelHeight height). The wheel has 35 places, as many as the
   select screen's scenario lists hold; only the opened scenarios fill some of them. Pictures off the screen are
   hidden; only the front one is bright.
   Runs every frame of the scenario step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static void place_scenarios_on_wheel(SelectWork *s) {
    UiElem *e;
    s32 k;
    s32 t = s->cur;
    s16 *px = gWheelX;
    s16 *py = gWheelY;
    s16 *pw = gWheelWidth;
    s16 *ph = gWheelHeight;

    for (k = 0; k < SCENARIO_SLOTS; k++) {
        e = &s->elems[t];
        e->visible = 1;
        e->bx = *px++;
        e->by = *py++;
        e->bw = *pw++;
        e->bh = *ph++;
        if (e->bx < 0) {
            if (e->bx + e->bw <= 0) {
                e->visible = 0;
            }
        } else if (e->bx >= 0x280) {
            e->visible = 0;
        }
        if (t == s->cur) {
            e->color = -1;
        } else {
            e->color = 0xFF808080;
        }
        if (++t == SCENARIO_SLOTS) {
            t = 0;
        }
    }
}

/* match: level 4 for the wheel's turn; at the file's level 3 it is 148 instructions against 149. */
#pragma push
#pragma optimization_level 4
/* Starts a turn of the scenario wheel by one place (dir 1: backwards). For each picture it works out where it goes and
   how far it moves each frame: 8 frames across, 4 for the change of size.
   Runs when the player presses left or right on the scenario step.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static void start_scenario_wheel_turn(SelectWork *s, s32 dir) {
    s32 i;
    s32 v;

    if (dir == 1) {
        for (i = 0; i < SCENARIO_SLOTS; i++) {
            v = s->order[i] + 1;
            if (v == SCENARIO_SLOTS) {
                v = 0;
            }
            s->nextOrder[i] = v;
        }
    } else {
        for (i = 0; i < SCENARIO_SLOTS; i++) {
            v = s->order[i] - 1;
            if (v < 0) {
                v += SCENARIO_SLOTS;
            }
            s->nextOrder[i] = v;
        }
    }
    for (i = 0; i < SCENARIO_SLOTS; i++) {
        s->fx[i] = (s16)gWheelX[s->order[i]];
        s->tx[i] = (s16)gWheelX[s->nextOrder[i]];
        s->angle[i] = 0;
        if (dir == 1) {
            s->dx[i] = (s->tx[i] - s->fx[i]) / 8.0f;
        } else {
            s->dx[i] = -1.0f * ((s->fx[i] - s->tx[i]) / 8.0f);
        }
        s->speed[i] = 0x1000;
        s->dy[i] = (f32)((s16)gWheelY[s->nextOrder[i]] - (s16)gWheelY[s->order[i]]) / 8.0f;
        s->dh[i] = (f32)((s16)gWheelHeight[s->nextOrder[i]] - (s16)gWheelHeight[s->order[i]]) / 4.0f;
        s->dw[i] = (f32)((s16)gWheelWidth[s->nextOrder[i]] - (s16)gWheelWidth[s->order[i]]) / 4.0f;
        s->elems[i].color = (s->elems[i].color & 0xFF000000) | 0x808080;
    }
}
#pragma pop

/* Frames: the picture's fade in or out, and one turn of the wheel. */
#define WHEEL_FADE_FRAMES 20
#define WHEEL_TURN_FRAMES 8

/* Select step 8 (File 1): the player chooses a scenario on the wheel. Each scenario ("file") shows its story text; the
   triangle button shows the events found in it instead. Confirm sets gBootInfo.file and gBootInfo.scenario
   (that file's scenario number) and goes on to the character step; cancel goes back to the main menu.

   Steps (s->sel):
   0  set the wheel up        1  the player chooses          2  the wheel turns (8 frames, about a quarter of a second)
     3  the event list           4  fade out                   5  go on, or back to the main menu

   Runs every frame of the scenario step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void run_scenario_step(TitleWork *w, SelectWork *s) {
    s32 i;
    s32 k;
    s32 v;
    UiElem *e;
    s32 *p;

    switch (s->sel) {
    case 0:
        /* Step 0: start the wheel at s->cur, show the scenario pictures, hide the list, fade in. */
        for (i = 0; i < SCENARIO_SLOTS; i++) {
            s->order[i] = i;
            s->nextOrder[i] = i;
        }
        /* The scenario at s->cur starts in front: turn the wheel on by one place, s->cur times. */
        for (i = 0; i < s->cur; i++) {
            for (k = 0; k < SCENARIO_SLOTS; k++) {
                p = &s->order[k];
                v = *p - 1;
                if (v < 0) {
                    v += SCENARIO_SLOTS;
                }
                *p = v;
                s->nextOrder[k] = v;
            }
        }
        place_scenarios_on_wheel(s);
        for (e = &s->elems[SELECT_PIC_WHEEL_PAGE], i = SELECT_PIC_WHEEL_PAGE; i < SELECT_PIC_EVENT_LIST; i++, e++) {
            e->visible = 1;
        }
        for (e = &s->elems[SELECT_PIC_EVENT_LIST], i = SELECT_PIC_EVENT_LIST; i < SELECT_PIC_LIST_HEADINGS; i++, e++) {
            e->visible = 0;
        }
        s->elems[SELECT_PIC_ARROW_LEFT].visible = 0;
        s->elems[SELECT_PIC_ARROW_RIGHT].visible = 0;
        s->unk24 = 0;
        s->sel++;
        s->timer2 = WHEEL_FADE_FRAMES;
        AreaFade_Start(8);
        Vram_DeleteAllTextures();
#ifdef VERSION_F1_PAL
        register_unique_render_callback_up(draw_scenario_step);
#endif
        break;
    case 1:
        /* Step 1: wait for the fade, then read the buttons. */
        if (s->timer2 != 0) {
            s->timer2--;
        } else if (s->pressed & TITLE_BTN_TRIANGLE) {
            s->sel = 3;
            show_scenario_item_list(s);
            request_bank_twelve_sound_by_event(SOUND_MOVE);
            break;
        /* Cancel: fade out and leave (s->unk24 set to 1: "the player is leaving", read by steps 4 and 5). */
        } else if (s->pressed & SELECT_BACK) {
            hide_scenario_wheel_arrows(s);
            request_bank_twelve_sound_by_event(SOUND_BACK);
            s->unk24 = 1;
            s->sel = 4;
            s->timer2 = WHEEL_FADE_FRAMES;
            AreaFade_Start(7);
            configure_stream_channel_level_ramp(0, 0, WHEEL_FADE_FRAMES);
            break;
        /* Confirm: fade out and go on. */
        } else if (s->pressed & PAD_OK) {
            hide_scenario_wheel_arrows(s);
            request_bank_twelve_sound_by_event(SOUND_SCENARIO_CHOSEN);
            s->sel = 4;
            s->timer2 = WHEEL_FADE_FRAMES;
            AreaFade_Start(7);
            break;
        /* Right turns to the next scenario, left to the one before. */
        } else if ((s->nav & CTRL_MENU_RIGHT) && s->cur != s->files - 1) {
            s->sub = 0;
            goto turn;
        } else if ((s->nav & CTRL_MENU_LEFT) && s->cur != 0) {
            s->sub = 1;
            goto turn;
        }
        /* The two arrows pulse, and each hides at its end of the wheel. */
        ScenarioWheel_FadeArrow(&s->elems[SELECT_PIC_ARROW_LEFT], SELECT_PIC_ARROW_LEFT);
        ScenarioWheel_FadeArrow(&s->elems[SELECT_PIC_ARROW_RIGHT], SELECT_PIC_ARROW_RIGHT);
        s->elems[SELECT_PIC_ARROW_LEFT].visible = 1;
        s->elems[SELECT_PIC_ARROW_RIGHT].visible = 1;
        if (s->cur == 0) {
            s->elems[SELECT_PIC_ARROW_LEFT].visible = 0;
        }
        if (s->cur == s->files - 1) {
            s->elems[SELECT_PIC_ARROW_RIGHT].visible = 0;
        }
        break;
    case 2:
        /* Step 2: the wheel turns; after 8 frames the new scenario is in front. */
        step_scenario_wheel_turn(s, s->sub);
        if (--s->timer2 == 0) {
            if (s->sub == 0) {
                s->cur++;
            } else {
                s->cur--;
            }
            for (i = 0; i < SCENARIO_SLOTS; i++) {
                s->order[i] = s->nextOrder[i];
            }
            place_scenarios_on_wheel(s);
            s->sel--;
        }
        break;
    case 3:
        /* Step 3: the event list. The list button goes back; up and down scroll it, 12 lines at a time on screen. */
        if (s->pressed & TITLE_BTN_TRIANGLE) {
            s->sel = 1;
            show_scenario_wheel(s);
            request_bank_twelve_sound_by_event(SOUND_MOVE);
        } else if (s->nav & CTRL_MENU_UP) {
            if (s->scroll > 0) {
                s->scroll--;
                request_bank_twelve_sound_by_event(SOUND_MOVE);
            }
        } else if (s->nav & CTRL_MENU_DOWN) {
            if (s->scroll + 12 < s->itemCount[s->file[s->cur]]) {
                s->scroll++;
                request_bank_twelve_sound_by_event(SOUND_MOVE);
            }
        }
        break;
    case 4:
        /* Step 4: after the fade, close the movie when leaving (s->unk24 1). */
        if (--s->timer2 == 0) {
            if (s->unk24 == 1) {
                if (disabled_feature_query_zero(0xE) != 0) {
                    s->timer2 = 1;
                } else {
                    Movie_Destroy();
                    s->timer2 = 10;
                }
            } else {
                s->timer2 = 1;
            }
            s->sel++;
            return;
        }
        break;
    case 5:
        /* Step 5: leave for the main menu, or keep the chosen scenario and go to the character step. */
        if (--s->timer2 == 0) {
#ifdef VERSION_F1_PAL
            unregister_render_callback(draw_scenario_step);
#endif
            if (s->unk24 == 1) {
                Title_LeaveSelectScreen(w);
                Fade_ResetAll();
                return_to_main_menu(w);
            } else {
                gBootInfo.file = s->file[s->cur];
                /* The scenario number at this place in the scenario list. */
                gBootInfo.scenario = func_0034B0C0(gBootInfo.file);
                go_to_character_step(s);
            }
        }
        return;
    }
    DRAW_STEP(draw_scenario_step(s));
    return;
/* A turn starts: hide the arrows, play the sound, 8 frames.
   match: one shared ending that both ways of turning jump to; as a helper called twice it is 352 instructions against
   341. */
turn:
    hide_scenario_wheel_arrows(s);
    request_bank_twelve_sound_by_event(SOUND_WHEEL_TURN);
    s->timer2 = WHEEL_TURN_FRAMES;
    start_scenario_wheel_turn(s, s->sub);
    DRAW_STEP(draw_scenario_step(s));
    s->sel = 2;
}
#ifdef VERSION_F1_PAL
static
#endif


/* Goes to the select screen's character step (state 9), at its start.
   Runs when the player confirms a scenario or backs out of the partner step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void go_to_character_step(SelectWork *s) {
    s->state = 9;
    s->sel = 0;
    s->sub = 0;
}

/* Hides the scenario wheel's two arrows (elements 36 and 37) and stops their pulsing.
   Called when the player cancels or confirms on the scenario step, and as a turn of the wheel starts (File 2's
   run_scenario_stepF2 too). The opening step and the event list hide the arrows themselves.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void hide_scenario_wheel_arrows(SelectWork *s) {
    s->elems[SELECT_PIC_ARROW_LEFT].anim = 0;
    s->elems[SELECT_PIC_ARROW_RIGHT].anim = 0;
    s->elems[SELECT_PIC_ARROW_LEFT].visible = 0;
    s->elems[SELECT_PIC_ARROW_RIGHT].visible = 0;
}


/* Back from the event list to the scenario wheel: puts the wheel back, shows its pictures and hides the list's. The
   numbers below are the screen's pictures ("elements", in the order of the select screen's layout table): 0 to 34
   the scenario pictures, 35 to 61 the wheel page's other pictures (36 and 37 its two arrows), 62 to 98 the event
   list's pictures.
   Runs when the player closes the event list.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void show_scenario_wheel(SelectWork *s) {
    s32 i;
    UiElem *e;

    place_scenarios_on_wheel(s);
    for (e = &s->elems[36], i = 0; i < 59; i++, e++) {
        e->visible = 1;
    }
    for (e = &s->elems[62], i = 62; i < 99; i++, e++) {
        e->visible = 0;
    }
    for (e = &s->elems[35], i = 35; i < 62; i++, e++) {
        e->visible = 1;
    }
    s->elems[36].visible = 0;
    s->elems[37].visible = 0;
}

/* Shows the chosen scenario's event list in place of the wheel: hides the wheel's pictures, shows the list's and the
   scenario's own heading (83 to 87), sizes the scroll bar and starts at the top.
   Runs when the player presses the item-list button on the scenario step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void show_scenario_item_list(SelectWork *s) {
    s32 i;
    UiElem *e;

    for (e = &s->elems[35], i = 35; i < 62; i++, e++) {
        e->visible = 0;
    }
    for (e = &s->elems[0], i = 0; i < 6; i++, e++) {
        e->visible = 0;
    }
    for (e = &s->elems[36], i = 36; i < 59; i++, e++) {
        e->visible = 0;
    }
    for (e = &s->elems[62], i = 62; i < 99; i++, e++) {
        e->visible = 1;
    }
    for (e = &s->elems[83], i = 83; i < 88; i++, e++) {
        /* 0x53 is 83: heading 83 + n belongs to file n. */
        if (i - 0x53 == s->file[s->cur]) {
            e->visible = 1;
        } else {
            e->visible = 0;
        }
    }
    s->elems[67].bh = s->itemBarHeight[s->file[s->cur]];
    s->scroll = 0;
}

/* Code note: the wheel's turn is built with the compiler's speed-up level 4, as the original was. */
#pragma push
#pragma optimization_level 4

/* One frame of a turn of the scenario wheel: each picture still moving slides on, grows or shrinks toward its new
   place, stands on the same floor line (0x110: 272 dots from the top), and is hidden once it is off the screen. The
   one that lands in front turns bright.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void step_scenario_wheel_turn(SelectWork *s, s32 dir) {
    s32 i;
    UiElem *e = s->elems;
    s16 t;

#ifdef VERSION_F2
    for (i = 0; i < 35; i++) {
        if (e->used == 0) {
            continue;   /* @bug: e stays on this element, so no later one moves either */
        }
#else
    for (i = 0; i < 35; i++, e++) {
#endif
        e->visible = 1;
        if (s->fx[i] < 800.0f && !(s->fx[i] <= -300.0f)) {
            if (!(s->tx[i] < 800.0f)) {
                e->visible = 0;
            }
            s->angle[i] = (s->angle[i] + s->speed[i]) & 0x7FFF;
            s->fx[i] += s->dx[i];
            if (!(s->dx[i] < 0.0f)) {
                if (!(s->fx[i] < s->tx[i])) {
                    s->fx[i] = s->tx[i];
                    s->dx[i] = 0.0f;
                    s->speed[i] = 0;
                    if (s->fx[i] == (f32)(s16)gWheelX[0]) {
                        s->elems[i].color = -1;
                    }
                }
            } else if (s->fx[i] <= s->tx[i]) {
                s->fx[i] = s->tx[i];
                s->dx[i] = 0.0f;
                s->speed[i] = 0;
                if (s->fx[i] == (f32)(s16)gWheelX[0]) {
                    s->elems[i].color = -1;
                }
            }
            e->bx = s->fx[i];
            e->bw = (f32)e->bw + s->dw[i];
            if (!(s->dw[i] < 0.0f)) {
                if (e->bw >= (s16)gWheelWidth[s->nextOrder[i]]) {
                    s->dw[i] = 0.0f;
                    e->bw = gWheelWidth[s->nextOrder[i]];
                }
            } else if (e->bw <= (s16)gWheelWidth[s->nextOrder[i]]) {
                s->dw[i] = 0.0f;
                e->bw = gWheelWidth[s->nextOrder[i]];
            }
            e->bh = (f32)e->bh + s->dh[i];
            if (!(s->dh[i] < 0.0f)) {
                if (e->bh >= (s16)gWheelHeight[s->nextOrder[i]]) {
                    s->dh[i] = 0.0f;
                    e->bh = gWheelHeight[s->nextOrder[i]];
                }
            } else if (e->bh <= (s16)gWheelHeight[s->nextOrder[i]]) {
                s->dh[i] = 0.0f;
                e->bh = gWheelHeight[s->nextOrder[i]];
            }
            e->by = 0x110 - e->bh;
        }
        t = e->bx;
        if (t < 0) {
            if (t + e->bw <= 0) {
                e->visible = 0;
            }
        } else if (t >= 0x280) {
            e->visible = 0;
        }
#ifdef VERSION_F2
        e++;
#endif
    }
}
#pragma pop

/* Makes a wheel arrow pulse: it fades in, stays for 16 frames (about half a second), fades out, and starts again. Only
   pictures 0x24 and 0x25 (the scenario wheel's arrows) pulse.
   Runs every frame for each wheel arrow.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void ScenarioWheel_FadeArrow(UiElem *e, s32 n) {
    if (n == 0x24 || n == 0x25) {
        switch (e->anim) {
        case 0:
            e->visible = 1;
            e->alpha = 0;
            e->phase = 0;
            e->anim++;
            break;
        case 1:
            e->alpha = 255.0f * flSin(kWheelTwoPi * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha >= 0xFF) {
                e->alpha = 0xFF;
                e->timer = 0x10;
                e->phase = 0x4000;
                e->anim++;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        case 2:
            if (--e->timer == 0) {
                e->anim++;
            }
            break;
        case 3:
            e->alpha = 255.0f * flSin(kWheelTwoPi * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha <= 0) {
                e->alpha = 0;
                e->phase = 0;
                e->anim = 1;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        }
        e->color = (e->alpha << 24) | 0xFFFFFF;
    }
}

void draw_select_pictures(SelectWork *s, UiElem *e, s32 n);   /* draws n pictures */

#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
#endif
#ifdef VERSION_F1_PAL
/* Draws the scenario step, as the copy below does for the other releases of File 1.
   Games: File 1 only.
   Versions: The PAL release only. */
void draw_scenario_step(void) {
    /* match: this order of the locals */
    s32 t;
    UiElem tmp;
    char buf[16];
    UiElem *e;
    char **lines;
    s32 file;
    SelectWork *s;
    s32 i;
    s32 y;

    s = D_003065FC[0];
#else

/* Draws the scenario step: the scenario pictures around the one in front (the picture of a scenario that is not opened
   yet animates), the screen's other pictures, and the chosen scenario's story text. With the event list up, it draws
   the list instead: the scroll bar, the lit costume slots, up to 12 events, and the percentage found. The text (story
   or list) is drawn only while one of the first five wheel places is in front (s->cur below 5).
   Runs every frame of the scenario step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void draw_scenario_step(SelectWork *s) {
    UiElem tmp;
    char buf[16];
    UiElem *e;
    char **lines;
    s32 file;
    s32 t;
    s32 i;
    s32 y;
#endif

    /* With the list up: its scroll bar and the eight costume slots (lit when they hold anything). */
    if (s->sel == 3) {
        s->elems[67].visible = 1;
        s->elems[67].bh = s->itemBarHeight[s->file[s->cur]];
        e = &s->elems[67];
        if (s->elems[67].bh != 0) {
            e->by = s->itemBarStep[s->file[s->cur]] * s->scroll + 0x9A;
            draw_select_pictures(s, e, 1);
        }
        s->elems[67].visible = 0;
        for (e = &s->elems[90], i = 0; i < 8; i++, e++) {
            if (s->costumeSlotUsed[s->file[s->cur]][i] != 0) {
                e->color = -1;
            } else {
                e->color = 0xFF404040;
            }
        }
    }
    /* The six pictures from two before the chosen one; a scenario not opened yet (picture 5) shows one of its eight
       moving frames. */
    t = s->cur - 2;
    if (t < 0) {
        t += 35;
    }
    for (i = 0; i < 6; i++) {
        e = &s->elems[t];
        if (s->sel == 3) {
            e->visible = 0;
        } else {
            if (e->page == 5) {
                e->frame = (e->frame + 1) & 7;
                tmp = *e;
                tmp.page = e->frame + 0x11;
                draw_select_pictures(s, &tmp, 1);
            } else {
                draw_select_pictures(s, e, 1);
            }
            if (++t == 35) {
                t = 0;
            }
        }
    }
    draw_select_pictures(s, &s->elems[35], 0x40);
    /* Text: the event list with its percentage, or the scenario's story lines. */
    if (s->cur < 5) {
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
#ifdef VERSION_F1_US
        /* The US discs keep the item lists by wheel place, not by file, and write them without the text's shadow
           and further left. */
        if (s->sel == 3) {
            if (s->itemCount[s->cur] == 0) {
                set_font_square_size(0x14);
                set_active_font_no_shadow(1);
                set_active_font_cursor_xy(0x90, 0xEA);
                draw_text_at_cursor((u8 *)kNoEventsText);
                set_active_font_no_shadow(0);
            } else {
                set_font_square_size(0x14);
                set_active_font_no_shadow(1);
                for (i = s->scroll, y = 0x90; i < s->itemCount[s->cur]; y += 0x14, i++) {
                    if (i - s->scroll > 11) {
                        break;
                    }
                    set_active_font_cursor_xy(0x38, y);
                    draw_text_at_cursor((u8 *)decode_event_list_text(s->file[s->cur], (u8)s->items[s->cur][i]));
                }
                set_active_font_cursor_xy(0x1F4, 0x6E);
                sprintf(buf, kFoundPercentFormat, s->eventsFoundPercent[s->file[s->cur]]);
                draw_text_at_cursor((u8 *)buf);
                set_active_font_no_shadow(0);
            }
            return;
        }
#elif defined(VERSION_F1_PAL)
        if (s->sel == 3) {
            if (s->itemCount[s->cur] == 0) {
                set_font_square_size(0x14);
                set_active_font_cursor_xy(0x90, 0xEA);
                func_1B5090(get_no_items_text()[0]);
            } else {
                set_font_square_size(0x14);
                for (i = s->scroll, y = 0x90; i < s->itemCount[s->cur]; y += 0x14, i++) {
                    if (i - s->scroll > 11) {
                        break;
                    }
                    set_active_font_cursor_xy(0x38, y);
                    func_1B5090((char *)decode_event_list_text(s->file[s->cur], (u8)s->items[s->cur][i]));
                }
                set_active_font_cursor_xy(0x1F4, 0x6E);
                sprintf(buf, kFoundPercentFormat, s->eventsFoundPercent[s->file[s->cur]]);
                func_1B5090((char *)buf);
            }
            return;
        }
#else
        if (s->sel == 3) {
            file = s->file[s->cur];
            if (s->itemCount[file] == 0) {
                set_font_square_size(0x14);
                set_active_font_cursor_xy(0x90, 0xEA);
                draw_text_at_cursor((u8 *)kNoEventsText);
            } else {
                set_font_square_size(0x14);
                for (i = s->scroll, y = 0x90; i < s->itemCount[s->file[s->cur]]; y += 0x14, i++) {
                    if (i - s->scroll > 11) {
                        break;
                    }
                    set_active_font_cursor_xy(0x90, y);
                    file = s->file[s->cur];
                    draw_text_at_cursor((u8 *)decode_event_list_text(file, (u8)s->items[file][i]));
                }
                set_active_font_cursor_xy(0x1F4, 0x6E);
                sprintf(buf, kFoundPercentFormat, s->eventsFoundPercent[s->file[s->cur]]);
                draw_text_at_cursor((u8 *)buf);
            }
            return;
        }
#endif
        set_font_square_size(0x14);
        set_active_font_cursor_xy(0x54, 0x12A);
#ifdef VERSION_F1_PAL
        for (lines = get_scenario_text_lines(s->file[s->cur]); *lines != NULL;) {
            func_1B5090(*lines++);
#else
        for (lines = get_scenario_description_lines(s->file[s->cur]); *lines != NULL;) {
            draw_text_at_cursor((u8 *)*lines++);
#endif
        }
        if (disabled_feature_query_zero(0) != 0) {
#ifdef VERSION_F1_PAL
            func_1B5090(gDebugStartRooms[s->file[s->cur]]);
#else
            draw_text_at_cursor((u8 *)gDebugStartRooms[s->file[s->cur]]);
#endif
        }
    }
}



u32 gTexRectPacketHead[20] = {
    0x70000004, 0x00000000, 0x00000000, 0x00000000, 0x00008001,
    0x64000000, 0x00535310, 0x00000000, 0x00000156, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};    /* textured sprite packet */

/* Draws a textured rectangle at depth z, so that pictures on the select screen can sit in front of or behind each
   other. It is the main program's Sprite2D_DrawTexRectScreen with the depth passed in: z 0 is the far plane, and a
   negative z counts back from the near end. Nothing is drawn while drawing is switched off (flPs2State.drawOff).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Sprite2D_DrawTexRectAtDepth(Sprite2D *s, s32 z) {
#ifdef VERSION_F2_PAL
    u64 *p;     /* match: PAL steps through the packet's words */
#endif
    s32 ox;
    s32 oy;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    f32 sx;
    u32 c;

    if (flPs2State.drawOff == 0) {
        /* The graphics chip's drawing area is 0x1000 (4096) dots wide and high; the screen sits in its middle, so
           its corner is (4096 - the screen's width) / 2 dots in. The chip counts places in sixteenths of a dot.
           Code note: the lines in this order rebuild the original. */
        ox = (0x1000 - flPs2State.width) / 2 * 16;
        oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
        sx = flPs2State.width / 640.0f;
        x = 16.0f * (s->x * sx);
        y = s->y * 16;
        w = 16.0f * (s->w * sx);
        h = s->h * 16;
        /* When the screen shows one half-picture per frame (every other line), halve the heights. */
        if (flPs2State.field == 0) {
            y >>= 1;
            h >>= 1;
        }
        x += ox;
        y += oy;
        /* Build the drawing order (a short list of numbers the graphics chip reads) in the processor's small quick
           memory: the fixed start (gTexRectPacketHead), a fixed setting word (0x535310, not decoded yet), the colour,
           then the two corners with their texture places and the depth; then add it to the list the chip draws
           from. */
        flPS2_Mem_move16_16A((u128 *)gTexRectPacketHead, (u128 *)PS2_SPR(0x70000000), 3);
#ifdef VERSION_F2_PAL
        p = (u64 *)PS2_SPR(0x70000018);
        p[0] = 0x535310;
        p++;
        p++;
        c = convert_color_to_half_intensity(s->color, 0);
        p[0] = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                       ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
        p[1] = (s64)(s->u0 * 16 + 8) | ((s64)(s->v0 * 16 + 8) << 16);
        p++;
        p++;
        p[0] = ((u64)(u32)z << 32) | ((s64)x | ((s64)y << 16));
        p[1] = (s64)(s->u1 * 16 + 8) | ((s64)(s->v1 * 16 + 8) << 16);
        p++;
        p++;
        p[0] = ((u64)(u32)z << 32) | ((s64)(x + w) | ((s64)(y + h) << 16));
#else
        *(u64 *)PS2_SPR(0x70000018) = 0x535310;
        c = convert_color_to_half_intensity(s->color, 0);
        *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                       ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
        *(u64 *)PS2_SPR(0x70000030) = (s64)(s->u0 * 16 + 8) | ((s64)(s->v0 * 16 + 8) << 16);
        *(u64 *)PS2_SPR(0x70000038) = ((u64)(u32)z << 32) | ((s64)x | ((s64)y << 16));
        *(u64 *)PS2_SPR(0x70000040) = (s64)(s->u1 * 16 + 8) | ((s64)(s->v1 * 16 + 8) << 16);
        *(u64 *)PS2_SPR(0x70000048) = ((u64)(u32)z << 32) | ((s64)(x + w) | ((s64)(y + h) << 16));
#endif
        flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    }
}

u32 gColourGridColours[56] = {
    0xFF5A5A5A, 0xFF5A5A00, 0xFF005A5A, 0xFF005A00, 0xFF5A005A, 0xFF5A0000, 0xFF00005A,
    0xFF3C3C3C, 0xFF3C3C00, 0xFF003C3C, 0xFF003C00, 0xFF3C003C, 0xFF3C0000, 0xFF00003C,
    0xFF1E1E1E, 0xFF1E1E00, 0xFF001E1E, 0xFF001E00, 0xFF1E001E, 0xFF1E0000, 0xFF00001E,
    0xFF0F0F0F, 0xFF141408, 0xFF081414, 0xFF081408, 0xFF140814, 0xFF140808, 0xFF080814,
    0xFF0A0A0A, 0xFF0F0F05, 0xFF050F0F, 0xFF050F05, 0xFF0F050F, 0xFF0F0505, 0xFF05050F,
    0xFF070707, 0xFF070700, 0xFF000707, 0xFF000700, 0xFF070007, 0xFF070000, 0xFF000007,
    0xFF040404, 0xFF040400, 0xFF000404, 0xFF000400, 0xFF040004, 0xFF040000, 0xFF000004,
    0xFF010101, 0xFF010100, 0xFF000101, 0xFF000100, 0xFF010001, 0xFF010000, 0xFF000001,
};        /* 8 rows of 7 colours */

/* Draws the brightness chart of the options' BRIGHTNESS ADJUST screen (step_brightness_screen): 8 rows of 7
   colour boxes, each 92 by 16 dots (0x5C by 0x10; gColourGridColours, each row darker than the one above), and a
   red line across at screen lines 192 and 193 (0xC0, 0xC1).
   The screen asks the player to set the brightness so that the colours below the line can no longer be seen.

   Runs every frame of the BRIGHTNESS ADJUST screen.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Title_DrawColourGrid(void) {
    s16 x;
    s16 y;
    Rect2D r;
    Rect2D line;
    u32 *c;
    s32 row;
    s32 col;

    y = 0x60;
    c = gColourGridColours;
    for (row = 0; row < 8; row++) {
        x = 0;
        for (col = 0; col < 7; col++) {
            r.x0 = x;
            r.y0 = y;
            r.x1 = r.x0 + 0x5C;
            r.y1 = r.y0 + 0x10;
            r.color = *c++;
            Sprite2D_DrawRectScreen(&r);
            x += 0x5C;
        }
        y += 0x10;
    }
    line.x0 = 0;
    line.color = 0xFFFF0000;
    line.y0 = 0xC0;
    line.x1 = 0x280;
    line.y1 = 0xC0;
    Sprite2D_DrawRectGame(&line);
    line.y0 = 0xC1;
    line.y1 = 0xC1;
    Sprite2D_DrawRectGame(&line);
}
#ifdef VERSION_F2_PAL    /* match: the same with the sprite's fields through pointers */
/* Draws n of the select screen's pictures, as the copy below does for the other releases.
   Games: File 2 only.
   Versions: The PAL release only. */
void draw_select_pictures(SelectWork *s, UiElem *e, s32 n) {
    s32 i;
    Sprite2D sp;
    s16 *v0p;
    Rect2D r;
    Tri2D tri;
    s32 tex;
    s16 *yp;
    u32 *cp;
    s16 *wp;
    s16 *u1p;
    s16 *hp;
    s16 *u0p;
    s16 *v1p;

    begin_render_pass_once();
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    for (i = 0; i < n; i++, e++) {
        if (e->visible == 0) {
            continue;
        }
        tex = s->tex[e->page];
        switch (e->b) {
        case 0:
            flSetRenderState(0x63, 0);
            flSetRenderState(0x6C, 0);
            set_blend_mode(4, 5);
            break;
        case 1:
            flSetRenderState(0x63, 0);
            flSetRenderState(0x6C, 0);
            set_blend_mode(4, 1);
            break;
        case 2:
            flSetRenderState(0x6C, 1);
            flSetRenderState(0x63, 0x10000);
            flSetRenderState(0x5E, 0x12);
            break;
        case 3:
        case 4:
            flSetRenderState(0x6C, 1);
            flSetRenderState(0x63, 0x10000);
            set_blend_mode(4, 5);
            break;
        }
        if (tex != 0) {
            flReloadTexture(1, &tex);
            flSetRenderState(4, tex);
            cp = &sp.color;
            yp = &sp.y;
            wp = &sp.w;
            hp = &sp.h;
            *cp = e->color;
            sp.x = e->bx;
            *yp = e->by;
            *wp = e->bw;
            *hp = e->bh;
            if (sp.x < 0x280 && sp.x + *wp > 0 && *yp < 0x1E0 && *yp + *hp > 0) {
                if (e->c == 1) {
                    u1p = &sp.u1;
                    u0p = &sp.u0;
                    v0p = &sp.v0;
                    v1p = &sp.v1;
                    *u1p = e->u0;
                    *u0p = *u1p + e->u1 - 1;
                    *v0p = e->v0;
                    *v1p = *v0p + e->v1 - 1;
                } else {
                    u1p = &sp.u1;
                    u0p = &sp.u0;
                    v0p = &sp.v0;
                    v1p = &sp.v1;
                    *u0p = e->u0;
                    *v0p = e->v0;
                    *u1p = *u0p + e->u1 - 1;
                    *v1p = *v0p + e->v1 - 1;
                }
                if (e->d == 0) {
                    switch (e->b) {
                    case 2:
                        Sprite2D_DrawTexRectAtDepth(&sp, -0x18);
                        break;
                    case 3:
                        Sprite2D_DrawTexRectAtDepth(&sp, -0x20);
                        break;
                    case 4:
                        Sprite2D_DrawTexRectAtDepth(&sp, -0x10);
                        break;
                    default:
                        Sprite2D_DrawTexRectScreen(&sp);
                        break;
                    }
                } else {
                    s16 y;
                    s16 u;
                    s16 v;

                    tri.color = *cp;
                    tri.x0 = sp.x;
                    tri.y0 = y = *yp;
                    tri.u0 = u = *u0p;
                    tri.v0 = v = *v1p;
                    tri.x1 = sp.x + *wp;
                    tri.y1 = y;
                    tri.u1 = *u1p;
                    tri.v1 = v;
                    tri.x2 = sp.x;
                    tri.y2 = y + *hp;
                    tri.u2 = u;
                    tri.v2 = *v0p;
                    Sprite2D_DrawTexTriScreen(&tri);
                    tri.x0 = sp.x + *wp;
                    tri.y0 = *yp + *hp;
                    tri.u0 = *u1p;
                    tri.v0 = *v0p;
                    Sprite2D_DrawTexTriScreen(&tri);
                }
            }
        } else {
            r.x0 = e->bx;
            r.y0 = e->by;
            r.x1 = r.x0 + e->bw;
            r.y1 = r.y0 + e->bh;
            r.color = e->color;
            Sprite2D_DrawRectScreen(&r);
        }
    }
}
#else

/* Draws n of the select screen's pictures (elements), starting at e, skipping hidden ones. Three small fields of each
   picture (named b, c and d; no better names yet) say how. b, its kind, picks how it is blended and its depth: 0 and
   1 flat on the screen; 2, 3 and 4 at 24, 32 and 16 depth steps back from the nearest the graphics chip draws
   (-0x18, -0x20, -0x10), so they overlap in the right order. c set draws it mirrored left to right; d set draws it
   upside down (as two triangles). A picture
   with no texture is drawn as a plain coloured box.
   Called every frame by each step of the select screen.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 2's PAL release. */
void draw_select_pictures(SelectWork *s, UiElem *e, s32 n) {
    Sprite2D sp;
    Tri2D tri;
    Rect2D r;
    s32 tex;
    s32 i;

    begin_render_pass_once();
    flSetRenderState(RS_ALPHA_TEST, 5);
    flSetRenderState(RS_ALPHA_REF, 0);
    for (i = 0; i < n; i++, e++) {
        if (e->visible == 0) {
            continue;
        }
        tex = s->tex[e->page];
        /* The blending for this kind of picture: 0 normal, 1 added light, 2 to 4 with depth. */
        switch (e->b) {
        case 0:
            flSetRenderState(RS_TEX_FILTER, 0);
            flSetRenderState(RS_ZWRITE, 0);
            set_blend_mode(4, 5);
            break;
        case 1:
            flSetRenderState(RS_TEX_FILTER, 0);
            flSetRenderState(RS_ZWRITE, 0);
            set_blend_mode(4, 1);
            break;
        case 2:
            flSetRenderState(RS_ZWRITE, 1);
            flSetRenderState(RS_TEX_FILTER, 0x10000);
            flSetRenderState(RS_BLEND, 0x12);
            break;
        case 3:
        case 4:
            flSetRenderState(RS_ZWRITE, 1);
            flSetRenderState(RS_TEX_FILTER, 0x10000);
            set_blend_mode(4, 5);
            break;
        }
        if (tex != 0) {
            flReloadTexture(1, &tex);
            flSetRenderState(RS_TEXTURE, tex);
            sp.color = e->color;
            sp.x = e->bx;
            sp.y = e->by;
            sp.w = e->bw;
            sp.h = e->bh;
            /* Draw only pictures that are at least partly on the 640 by 480 screen. */
            if (sp.x < 0x280 && sp.x + sp.w > 0 && sp.y < 0x1E0 && sp.y + sp.h > 0) {
                /* Mirrored: swap the texture's left and right edges. */
                if (e->c == 1) {
                    sp.u1 = e->u0;
                    sp.u0 = sp.u1 + e->u1 - 1;
                    sp.v0 = e->v0;
                    sp.v1 = sp.v0 + e->v1 - 1;
                } else {
                    sp.u0 = e->u0;
                    sp.v0 = e->v0;
                    sp.u1 = sp.u0 + e->u1 - 1;
                    sp.v1 = sp.v0 + e->v1 - 1;
                }
                /* The right way up: one rectangle, at the depth of its kind. */
                if (e->d == 0) {
                    switch (e->b) {
                    case 2:
                        Sprite2D_DrawTexRectAtDepth(&sp, -0x18);
                        break;
                    case 3:
                        Sprite2D_DrawTexRectAtDepth(&sp, -0x20);
                        break;
                    case 4:
                        Sprite2D_DrawTexRectAtDepth(&sp, -0x10);
                        break;
                    default:
                        Sprite2D_DrawTexRectScreen(&sp);
                        break;
                    }
                } else {
                    /* Upside down: two triangles with the texture's top and bottom swapped. */
                    tri.color = sp.color;
                    tri.x0 = sp.x;
                    tri.y0 = sp.y;
                    tri.u0 = sp.u0;
                    tri.v0 = sp.v1;
                    tri.x1 = sp.x + sp.w;
                    tri.y1 = sp.y;
                    tri.u1 = sp.u1;
                    tri.v1 = sp.v1;
                    tri.x2 = sp.x;
                    tri.y2 = sp.y + sp.h;
                    tri.u2 = sp.u0;
                    tri.v2 = sp.v0;
                    Sprite2D_DrawTexTriScreen(&tri);
                    tri.x0 = sp.x + sp.w;
                    tri.y0 = sp.y + sp.h;
                    tri.u0 = sp.u1;
                    tri.v0 = sp.v0;
                    Sprite2D_DrawTexTriScreen(&tri);
                }
            }
        } else {
            /* No texture: a plain box in the picture's colour. */
            r.x0 = e->bx;
            r.y0 = e->by;
            r.x1 = r.x0 + e->bw;
            r.y1 = r.y0 + e->bh;
            r.color = e->color;
            Sprite2D_DrawRectScreen(&r);
        }
    }
}
#endif

/* --- select step 9: the character (and costume) --- */

static void go_to_scenario_step(SelectWork *s);
static void go_to_partner_step(SelectWork *s);
void hide_character_item_list(SelectWork *s);
void show_character_item_list(SelectWork *s);
static void CharScreen_PlacePictures(UiElem *e, s32 n);
static void place_character_portraits(TitleWork *w, SelectWork *s);
void start_character_wheel_turn(TitleWork *w, SelectWork *s);
void step_character_wheel_turn(TitleWork *w, SelectWork *s);
void reset_character_wheel(TitleWork *w, SelectWork *s);
void CharWheel_FadeArrow(UiElem *e, s32 n);
#ifndef VERSION_F1_PAL
void draw_character_step(TitleWork *w, SelectWork *s);
#endif

/* Hides the character wheel's two arrows and the eight characters' highlights, and stops their pulsing. The numbers
   are places in the select screen's list of pictures ("elements"): the character step's own start at 128.
   Name: worked out from what it does.

   How the games differ: File 2's arrows are one element further on (152 and 153; File 1: 151 and 152).

   Called when the character step opens or the wheel starts to turn.
   Games: Both games.
   Versions: Japanese. */
void Title_HideArrowsAndHighlights(SelectWork *s) {
    s32 i;

#ifdef VERSION_F2   /* File 2 has one more element before these */
    s->elems[152].anim = 0;
    s->elems[153].anim = 0;
    s->elems[152].visible = 0;
    s->elems[153].visible = 0;
#else
    s->elems[151].anim = 0;
    s->elems[152].anim = 0;
    s->elems[151].visible = 0;
    s->elems[152].visible = 0;
#endif
    for (i = 0; i < 8; i++) {
        s->elems[128 + i].anim = 0;
        s->elems[128 + i].visible = 0;
    }
}


/* Goes to the select screen's scenario step (state 8), at its start.
   Runs when the player backs out of the character step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static void go_to_scenario_step(SelectWork *s) {
    s->state = 8;
    s->sel = 0;
    s->sub = 0;
}

/* Goes to the select screen's partner step (state 10), at its start.
   Runs when the player confirms a character or backs out of the difficulty step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static void go_to_partner_step(SelectWork *s) {
    s->state = 10;
    s->sel = 0;
    s->sub = 0;
}

/* Hides the event list on the character step (pictures 56 to 92 of the character set).
   Runs when the player closes the event list on the character step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void hide_character_item_list(SelectWork *s) {
    s32 i;
    UiElem *e = &s->elems[56 + 128];

    for (i = 56; i < 93; i++) {
        e->visible = 0;
        e++;
    }
}

/* Shows the event list on the character step: its pictures, the chosen scenario's heading (77 to 81), the scroll bar
   sized for it, and the list from the top.
   Runs when the player presses the item-list button on the character step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void show_character_item_list(SelectWork *s) {
    s32 i;
    UiElem *e = &s->elems[56 + 128];

    for (i = 56; i < 93; i++) {
        e->visible = 1;
        e++;
    }
    e = &s->elems[77 + 128];
    for (i = 77; i < 82; i++) {
        if (i - 0x4D == s->file[s->cur]) {
            e->visible = 1;
        } else {
            e->visible = 0;
        }
        e++;
    }
    s->elems[189].bh = s->itemBarHeight[s->file[s->cur]];
    s->scroll = 0;
}

/* Sets up picture n of the character step when the step opens: whether it shows at first, and where. Pictures 0 to 8
   (the highlights) start hidden; 9 to 17 (the portraits) go to their places on the wheel; 23 and 24 (0x17, 0x18: the
   arrows) are made 30 by 30 dots and keep whatever showing they had; the frames, names and boxes listed show; the
   rest start hidden. (The code writes the numbers past 17 in hex.)
   Runs when the character step opens.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static void CharScreen_PlacePictures(UiElem *e, s32 n) {
    switch (n) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        e->visible = 0;
        e->bx = gCharWheelPlaces[2][0];
        e->by = gCharWheelPlaces[2][1];
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        n -= 9;
        e->visible = 1;
        e->bx = gCharWheelPlaces[n][0];
        e->by = gCharWheelPlacesY[n][0];
        break;
    case 0x12:
        e->visible = 1;
        break;
    case 0x17:
    case 0x18:
        e->bw = 0x1E;
        e->bh = 0x1E;
        break;
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x2B:
    case 0x2C:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x5D:
    case 0x5E:
    case 0x5F:
    case 0x36:
    case 0x37:
    case 0x60:
        e->visible = 1;
        break;
    default:
        e->visible = 0;
        break;
    }
}

/* Puts the characters' portraits on the wheel, the one under the cursor in the middle (two places in from the left),
   and records each portrait's place number (0 to 8) in s->wheel, which the wheel's turns move on. The wheel has 8
   places, or 9 when an extra character is unlocked.
   Runs when the character step opens and after each turn of the wheel.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static void place_character_portraits(TitleWork *w, SelectWork *s) {
    UiElem *e;
    UiDef *d;
    s32 i;
    s32 t;
    s32 end = 0x11;
    s32 n;
    s32 k;

    if (s->extraCount != 0) {
        end = 0x12;
        n = 9;
    } else {
        n = 8;
    }
    t = w->cursor - 2;
    if (t < 0) {
        t += n;
    }
    e = &s->elems[137];
    for (i = 9; i < end; i++) {
        d = &gWheelPictures[t + 9];
        if (d->page == 0xFF) {
            break;
        }
        t++;
        e->u0 = d->u0;
        e->v0 = d->v0;
        e++;
        if (t >= n) {
            t = 0;
        }
        k = i - 9;
        s->wheel[k] = k;
    }
    s->elems[146].page = gWheelPictures[18].page;
}


/* Makes a character wheel arrow pulse: it fades in, stays for 16 frames (about half a second), fades out, and starts
   again. Only pictures 0x17 and 0x18 (the arrows) pulse. The same as ScenarioWheel_FadeArrow for the other wheel.
   Runs every frame for each wheel arrow.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void CharWheel_FadeArrow(UiElem *e, s32 n) {
    if (n == 0x17 || n == 0x18) {
        switch (e->anim) {
        case 0:
            e->visible = 1;
            e->alpha = 0;
            e->phase = 0;
            e->anim++;
            break;
        case 1:
            e->alpha = 255.0f * flSin(kWheelTwoPi * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha >= 0xFF) {
                e->alpha = 0xFF;
                e->timer = 0x10;
                e->phase = 0x4000;
                e->anim++;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        case 2:
            if (--e->timer == 0) {
                e->anim++;
            }
            break;
        case 3:
            e->alpha = 255.0f * flSin(kWheelTwoPi * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha <= 0) {
                e->alpha = 0;
                e->phase = 0;
                e->anim = 1;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        }
        e->color = (e->alpha << 24) | 0xFFFFFF;
    }
}


/* Code note: built with the compiler's speed-up level 4, as the original was. */
#pragma push
#pragma optimization_level 4
/* One frame of a turn of the character wheel: each portrait slides along a sine curve toward its new place. The
   portrait that goes off one end jumps to the other end and then slides in. s->unk7 is 1 while that portrait is still
   on its way out (start_character_wheel_turn sets it) and 0 once it has jumped; portraits stop at their new places only
   once it is 0. The turn takes 8 frames (about a quarter of a second).
   Runs every frame while the character wheel turns, after the player presses left or right on the character step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void step_character_wheel_turn(TitleWork *w, SelectWork *s) {
#ifdef VERSION_F1_US
    /* match: the disc's code needs this order of the locals */
    s32 i;
    s32 last;
    UiElem *e;
    s32 n;
#else
    s32 i;
    UiElem *e;
    s32 last;
    s32 n;
#endif

    if (s->extraCount != 0) {
        last = 8;
        n = 9;
    } else {
        last = 7;
        n = 8;
    }
    for (i = 0; i < n; i++) {
        e = &(&s->elems[128])[i + 9];
        s->cangle[i] = (s->cangle[i] + s->cspeed[i]) & 0x7FFF;
        s->cfx[i] += s->cdx[i] * flSin(kWheelTwoPi * (f32)(u16)s->cangle[i] / 65536.0f);
        /* Turning right: the portrait at the far right edge (650) jumps to just off the left edge. */
        if (s->sub == 0) {
            if (s->wheel[i] == last && (f32)0x28A <= s->cfx[i]) {
                s->cfx[i] = -1.0f * (f32)e->w;
                s->unk7 = 0;
            }
            if (s->unk7 == 0 && !(s->cfx[i] < s->ctx[i])) {
                s->cfx[i] = s->ctx[i];
                s->cdx[i] = 0.0f;
                s->cspeed[i] = 0;
            }
        } else {
            /* Turning left: the portrait past the left edge jumps to the far right. */
            if (s->wheel[i] == 0 && !(-1.0f * (f32)e->w < s->cfx[i])) {
                s->cfx[i] = 0x28A;
                s->unk7 = 0;
            }
            if (s->unk7 == 0 && s->cfx[i] <= s->ctx[i]) {
                s->cfx[i] = s->ctx[i];
                s->cdx[i] = 0.0f;
                s->cspeed[i] = 0;
            }
        }
        e->bx = s->cfx[i];
    }
}
#pragma pop

/* The save as File 1 lays it out: File 2 compiles run_character_step too but never runs it. */
#define SAVE_F1 ((SystemSaveF1 *)&gSystemSave)

/* Select step 9 (File 1): the player chooses a character on the wheel, and a costume (or which extra character) with up
   and down. Confirm plays the character's voice and goes on to the partner step with the two partners the scenario
   gives that character; cancel goes back to the scenario step. Triangle shows the scenario's event list.

   Steps (s->sel):
     0  set the screen up (or come back from the partner step)
     1  the player chooses                                     -> 2, 3, 4 or 6
     2  the wheel turns (8 frames)
     3  confirmed: show only the chosen character for 8 frames
     4  fade out                     5  go on, or back to the scenario step
     6  the event list

   Runs every frame of the character step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void run_character_step(TitleWork *w, SelectWork *s) {
    s32 n;
    s32 j;
    s32 k;
    s32 v;
    s32 c;
    u8 *pair;
    UiElem *e;
    s32 bits;
    s32 *wp;
    s32 *wq;
    s32 i;

    /* The cursor's shine moves one step each frame, over a cycle of 32. */
    s->blink--;
    if (s->blink < 0) {
        s->blink += 0x20;
    }
    s->frames++;
    switch (s->sel) {
    case 0:
        /* Step 0: back from the partner step: show the wheel as it was. Else build the lists and set the wheel up.
           s->unk24 is 1 once the player backs out (cancel), 0 until then; steps 3 to 5 read it. */
        gBootInfo.playerCount = 1;
        s->unk24 = 0;
        if (s->back != 0) {
            Title_HideArrowsAndHighlights(s);
            for (e = &s->elems[128 + 9], v = 9; v < 56; v++, e++) {
                e->visible = 1;
            }
            gBootInfo.playerModel[0] = 0;
            gBootInfo.partnerCount = 0;
            s->back = 0;
            s->timer2 = 1;
            s->sel++;
            s->frames = 0;
        } else {
            /* The extra characters the save has unlocked (one bit each of 128). */
            s->extraCount = 0;
            for (v = 0; v < 128; v++) {
                if (SAVE_F1->extraCharacters[v >> 5] & (1 << (v % 32))) {
                    s->extras[s->extraCount] = v;
                    s->extraCount++;
                }
            }
            /* Each of the eight characters' costumes: the first always, the other two when unlocked. */
            for (n = 0; n < 8; n++) {
                s->costumes[n] = 0;
                s->costume[n][0] = 1;
                bits = SAVE_F1->costumeBits[n];
                for (j = 0; j < 2; j++) {
                    if (bits & (1 << j)) {
                        s->costume[n][j + 1] = 1;
                    } else {
                        s->costume[n][j + 1] = 0;
                    }
                }
                for (j = 0; j < 3; j++) {
                    if (s->costume[n][j] != 0) {
                        s->costumes[n]++;
                    }
                }
            }
            for (e = &s->elems[128], k = 0; k < 56; k++, e++) {
                CharScreen_PlacePictures(e, k);
            }
            w->cursor = 0;
            w->subSel = 0;
            place_character_portraits(w, s);
            reset_character_wheel(w, s);
            s->timer2 = 0x14;
            AreaFade_Start(8);
            s->sel++;
            s->frames = 0;
            Vram_DeleteAllTextures();
        }
#ifdef VERSION_F1_PAL
        unregister_render_callback(draw_difficulty_step);
        unregister_render_callback(draw_partner_step);
        register_unique_render_callback_up(draw_character_step);
#endif
        break;
    case 1:
        /* Step 1: after the fade in, read the buttons. Triangle opens the event list. */
        if (s->timer2 != 0) {
            s->timer2--;
        } else if (s->pressed & TITLE_BTN_TRIANGLE) {
            s->sel = 6;
            show_character_item_list(s);
            request_bank_twelve_sound_by_event(2);
        } else {
            n = (s->extraCount != 0) ? 9 : 8;
            c = w->cursor;
            /* Left and right turn the wheel by one place, going round at the ends. */
            if (s->nav & CTRL_MENU_LEFT) {
                c++;
                if (n - 1 < c) {
                    c = 0;
                }
                s->sub = 0;
            } else if (s->nav & CTRL_MENU_RIGHT) {
                c--;
                if (c < 0) {
                    c = n - 1;
                }
                s->sub = 1;
            }
            if (c != w->cursor) {
                Title_HideArrowsAndHighlights(s);
                request_bank_twelve_sound_by_event(5);
                s->unk7 = 0;
                start_character_wheel_turn(w, s);
                s->timer = 8;
                s->sel++;
                s->frames = 0;
            } else {
                if (w->cursor == 8) {
                    v = s->extraCount;
                } else {
                    v = s->costumes[w->cursor];
                }
                /* Up and down pick the costume (or, at place 8, which extra character), going round. */
                if (w->cursor == 8 || v != 1) {
                    if (s->nav & CTRL_MENU_UP) {
                        if (w->subSel != 0) {
                            w->subSel--;
                        } else {
                            w->subSel = v - 1;
                        }
                        request_bank_twelve_sound_by_event(2);
                    }
                    if (s->nav & CTRL_MENU_DOWN) {
                        if (w->subSel != v - 1) {
                            w->subSel++;
                        } else {
                            w->subSel = 0;
                        }
                        request_bank_twelve_sound_by_event(2);
                    }
                }
                /* Cancel: fade out and go back. */
                if (s->pressed & SELECT_BACK) {
                    Title_HideArrowsAndHighlights(s);
                    request_bank_twelve_sound_by_event(1);
                    s->unk24 = 1;
                    s->sel = 4;
                    s->timer2 = 0x14;
                    AreaFade_Start(7);
                } else if (s->pressed & PAD_OK) {
                    /* Confirm: the character's voice (sound 8 + the cursor's place: one voice per character), a
                       flash, and step 3. */
                    Title_HideArrowsAndHighlights(s);
                    request_bank_twelve_sound_by_event(w->cursor + 8);
                    s->sel = 3;
                    AreaFade_Start(4);
                    s->timer2 = 8;
                } else if (s->sel == 1) {
                    /* Nothing pressed: the arrows and the highlights pulse. */
                    CharWheel_FadeArrow(&s->elems[151], 0x17);
                    CharWheel_FadeArrow(&s->elems[152], 0x18);
                    s->elems[151].visible = 1;
                    s->elems[152].visible = 1;
                    for (n = 0; n < 8; n++) {
                        CharWheel_FadeArrow(&(&s->elems[128])[n], n);
                        (&s->elems[128])[n].visible = 1;
                    }
                }
            }
        }
        break;
    case 2:
#ifdef VERSION_F1_PAL
        n = (s->extraCount != 0) ? 9 : 8;
#else
        /* Step 2: the wheel turns; after 8 frames the cursor and the places move on by one. */
        if (s->extraCount != 0) {
            n = 9;
        } else {
            n = 8;
        }
#endif
        if (--s->timer == 0) {
            if (s->sub == 0) {
                v = w->cursor - 1;
                if (v < 0) {
                    v += n;
                }
                w->cursor = v;
                for (i = 0; i < n; i++) {
                    wp = &s->wheel[i];
                    s->wheel[i]++;
                    if (n - 1 < s->wheel[i]) {
                        *wp = 0;
                    }
                }
            } else {
                v = w->cursor + 1;
                if (v >= n) {
                    v = 0;
                }
                w->cursor = v;
                /* Code note: two working names (wp, wq) for the same places, in this order, as the original's
                   machine code has them. */
                for (i = 0; i < n; i++) {
                    wp = (s32 *)s + i;
                    wq = &s->wheel[i];
                    ((SelectWork *)wp)->wheel[0]--;
                    if (((SelectWork *)wp)->wheel[0] < 0) {
                        *wq += n;
                    }
                }
            }
            w->subSel = 0;
            s->sel--;
        } else {
            step_character_wheel_turn(w, s);
        }
        break;
    case 3:
        /* Step 3: confirmed: for 8 frames show only the chosen character's pictures (18 to 22). */
        if (--s->timer2 == 0) {
            if (s->unk24 == 1) {
                s->timer2 = 0x14;
                AreaFade_Start(7);
                s->sel++;
            } else {
                s->timer2 = 1;
                s->sel = 5;
            }
#ifdef VERSION_F1_PAL
        }
        if (s->unk24 != 1) {
            for (e = &s->elems[128], i = 0; i < 128; i++, e++) {
                switch (i) {
                case 18:
                case 19:
                case 20:
                case 21:
                case 22:
                    e->visible = 1;
                    break;
                default:
                    e->visible = 0;
                    break;
                }
            }
        }
#else
        } else if (s->unk24 != 1) {
            for (e = &s->elems[128], i = 0; i < 128; i++, e++) {
                switch (i) {
                case 18:
                case 19:
                case 20:
                case 21:
                case 22:
                    e->visible = 1;
                    break;
                default:
                    e->visible = 0;
                    break;
                }
            }
        }
#endif
        break;
    case 4:
        /* Step 4: after the fade, close the movie unless going back. */
        if (--s->timer2 == 0) {
            if (s->unk24 == 1) {
                s->timer2 = 1;
            } else if (disabled_feature_query_zero(0xE) != 0) {
                s->timer2 = 1;
            } else {
                Movie_Destroy();
                s->timer2 = 10;
            }
#ifdef VERSION_F1_PAL
            s->sel++;
        }
        if (s->unk24 != 1) {
            for (e = &s->elems[128], i = 0; i < 128; i++, e++) {
                switch (i) {
                case 18:
                case 19:
                case 20:
                case 21:
                case 22:
                    e->visible = 1;
                    break;
                default:
                    e->visible = 0;
                    break;
                }
            }
        }
#else
            s->sel++;
            return;
        }
#endif
        break;
    case 5:
        /* Step 5: back to the scenario step, or keep the choice in gBootInfo and go on. */
        if (--s->timer2 == 0) {
            if (s->unk24 == 1) {
#ifdef VERSION_F1_PAL
                unregister_render_callback(draw_character_step);
#endif
                go_to_scenario_step(s);
            } else {
                /* An extra character: its character and model from its record (gNpcIdRecords, 12 bytes each). */
                if (w->cursor == 8) {
                    gBootInfo.playerCharacter[0] = gNpcIdRecords[s->extras[w->subSel] * 12 + 2];
                    gBootInfo.playerCostume[0] = 0;
                    gBootInfo.playerModel[0] = *(u16 *)(gNpcIdRecords + s->extras[w->subSel] * 12) + 1;
                } else {
                    k = 0;
                    gBootInfo.playerCharacter[0] = w->cursor;
                    for (j = 0; j < 3; j++) {
                        if (s->costume[w->cursor][j] != 0) {
                            if (k == w->subSel) {
                                break;
                            }
                            k++;
                        }
                    }
                    gBootInfo.playerCostume[0] = j;
                }
                gBootInfo.partnerCount = 0;
                for (i = 0; i < 4; i++) {
                    gBootInfo.partnerCharacter[i] = 0;
                    gBootInfo.partnerCostume[i] = 0;
                    gBootInfo.partnerModel[i] = 0;
                }
                /* Two partners, the pair this scenario gives this character (gScenarioPartnerPairs). */
                gBootInfo.partnerCount = 2;
                pair = gScenarioPartnerPairs[gBootInfo.file];
                pair += gBootInfo.playerCharacter[0] * 2;
                gBootInfo.partnerCharacter[0] = pair[0];
                gBootInfo.partnerCharacter[1] = pair[1];
                DRAW_STEP(draw_character_step(w, s));
#ifdef VERSION_F1_PAL
                go_to_partner_step(s);
            }
            if (s->unk24 != 1) {
                for (e = &s->elems[128], i = 0; i < 128; i++, e++) {
                    switch (i) {
                    case 18:
                    case 19:
                    case 20:
                    case 21:
                    case 22:
                        e->visible = 1;
                        break;
                    default:
                        e->visible = 0;
                        break;
                    }
                }
            }
        }
        break;
#else
                go_to_partner_step(s);
                return;
            }
        }
        return;
#endif
    case 6:
        /* Step 6: the event list. Triangle goes back; up and down scroll it. */
        if (s->pressed & TITLE_BTN_TRIANGLE) {
            s->sel = 1;
            hide_character_item_list(s);
            request_bank_twelve_sound_by_event(2);
        } else if (s->nav & CTRL_MENU_UP) {
            if (s->scroll > 0) {
                s->scroll--;
                request_bank_twelve_sound_by_event(2);
            }
        } else if (s->nav & CTRL_MENU_DOWN) {
            if (s->scroll + 12 < s->itemCount[s->cur]) {
                s->scroll++;
                request_bank_twelve_sound_by_event(2);
            }
        }
        LAST_BREAK;
    }
    DRAW_STEP(draw_character_step(w, s));
}

#pragma push
#pragma optimization_level 4
/* Sets the character wheel at rest with the first character in front: the cursor and the costume back to 0, each
   portrait's place on the wheel, and its place on the screen.
   Name: worked out from what it does.

   match: (kept this way to rebuild the original exactly) the working names are declared in this order.

   Runs when the character step opens.
   Games: File 1 only.
   Versions: Japanese. */
void reset_character_wheel(TitleWork *w, SelectWork *s) {
    s32 i;
    s32 front;
    s32 *wp;
    s32 last = 7;
    s32 n;
    s32 t;
    s32 place;

    if (s->extraCount != 0) {
        last = 8;
        n = 9;
    } else {
        n = 8;
    }
    w->cursor = 0;
    w->subSel = 0;
    front = w->cursor;
    for (i = 0; i < n; i++) {
        wp = &s->wheel[i];
        s->wheel[i] = i - front;
        if (s->wheel[i] < 0) {
            *wp += n;
        }
    }
    t = w->cursor;
    for (i = 0; i < n; i++) {
        place = t + 9;
        s->elems[128 + place].bx = gCharWheelPlaces[i][0];
        t++;
        if (last < t) {
            t = 0;
        }
    }
}
#pragma pop

/* match: (kept this way to rebuild the original exactly) built with the compiler's speed-up level 4, as File 2's
   func_0055B3B0 and the network program's init_char_carousel (the same code) are. */
#pragma push
#pragma optimization_level 4
/* Starts a turn of the character wheel by one place (sub 0: to the right). For each portrait it works out its place now
   and its next place, and how fast it moves. The portrait at the end goes round off the screen (650 dots across), and
   s->unk7 is set to 1 to note that one is going round (step_character_wheel_turn clears it when it jumps).
   Runs when the player presses left or right on the character step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void start_character_wheel_turn(TitleWork *w, SelectWork *s) {
    s32 i;
    s32 last = 7;
    s32 n;
    s32 to;
    UiElem *e;
    f32 d;

    if (s->extraCount != 0) {
        last = 8;
        n = 9;
    } else {
        n = 8;
    }
    for (i = 0; i < n; i++) {
        if (s->sub == 0) {
            to = s->wheel[i] + 1;
            if (last < to) {
                to = 0;
            }
        } else {
            to = s->wheel[i] - 1;
            if (to < 0) {
                to = last;
            }
        }
        s->cfx[i] = gCharWheelPlaces[s->wheel[i]][0];
        s->ctx[i] = gCharWheelPlaces[to][0];
        s->cangle[i] = 0;
        /* The character step's pictures start at element 128; the portraits are its pictures 9 on. Code note:
           written as 128, then + (i + 9), as the original's machine code adds them. */
        e = &s->elems[128] + (i + 9);
        if (s->sub == 0) {
            if (s->wheel[i] == last) {
                d = (650.0f + e->w - s->cfx[i]) + (s->ctx[i] + e->w);
                s->unk7 = 1;
            } else {
                d = s->ctx[i] - s->cfx[i];
            }
            s->cdx[i] = 2.0f * (d / 8.0f);
        } else {
            if (s->wheel[i] == 0) {
                d = s->cfx[i] + ((650.0f - s->ctx[i]) + e->w);
                s->unk7 = 1;
            } else {
                d = s->cfx[i] - s->ctx[i];
            }
            s->cdx[i] = -1.0f * (2.0f * (d / 8.0f));
        }
        s->cspeed[i] = 0x1000;
    }
    s->elems[151].visible = 0;
    s->elems[152].visible = 0;
}
#pragma pop
#ifdef VERSION_F1_PAL
/* Draws the character step, as the copy below does for the other releases of File 1.
   Games: File 1 only.
   Versions: The PAL release only. */
void draw_character_step(void) {
    /* match: this order of the locals */
    s32 j;
    s32 x;
    char buf[16];
    UiElem *e;
    s32 size;
    s32 many;
    s32 n;
    s32 i;
    SelectWork *s;
    s32 k;
    TitleWork *w;
    s32 y;
    s16 *pos;
    char **text;

    s = D_003065FC[0];
    w = gTitleWork;
#else



/* Draws the character step: the wheel, the chosen character's big picture and profile (five lines of text), the
   cursor's shine, and the costume name (or the extra character's name) when there is a choice. With the event list up
   (step 6), it draws the list instead: the scroll bar, the costume slots, up to 12 events and the percentage found.
   Runs every frame of the character step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void draw_character_step(TitleWork *w, SelectWork *s) {
    char buf[16];
    UiElem *e;
    s16 *pos;
    s32 many;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s32 x;
    s32 y;
    s32 size;
#endif

    /* The event list: its scroll bar, its pictures, the eight costume slots and the text. */
    if (s->sel == 6) {
        s->elems[189].visible = 1;
        s->elems[189].bh = s->itemBarHeight[s->file[s->cur]];
        e = &s->elems[189];
        if (s->elems[189].bh != 0) {
            e->by = s->itemBarStep[s->file[s->cur]] * s->scroll + 0x9A;
            draw_select_pictures(s, e, 1);
        }
        s->elems[189].visible = 0;
        e = &s->elems[184];
        for (i = 56; i < 93; i++, e++) {
            if (i < 84 || i > 91) {
                draw_select_pictures(s, e, 1);
            }
        }
        for (e = &s->elems[212], i = 0; i < 8; i++, e++) {
            if (s->costumeSlotUsed[s->cur][i] != 0) {
                e->color = -1;
            } else {
                e->color = 0xFF404040;
            }
            draw_select_pictures(s, e, 1);
        }
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
#ifdef VERSION_F1_US
        /* The US discs name the file of this wheel place, and write the list without the text's shadow and further
           left. */
        if (s->itemCount[s->cur] == 0) {
            set_font_square_size(0x14);
            set_active_font_no_shadow(1);
            set_active_font_cursor_xy(0x90, 0xEA);
            draw_text_at_cursor((u8 *)kNoEventsText);
            set_active_font_no_shadow(0);
        } else {
            set_font_square_size(0x14);
            set_active_font_no_shadow(1);
            for (i = s->scroll, y = 0x90; i < s->itemCount[s->cur]; y += 0x14, i++) {
                if (i - s->scroll > 11) {
                    break;
                }
                set_active_font_cursor_xy(0x38, y);
                draw_text_at_cursor((u8 *)decode_event_list_text(s->file[s->cur], (u8)s->items[s->cur][i]));
            }
            set_active_font_cursor_xy(0x1F4, 0x6E);
            sprintf(buf, kFoundPercentFormat, s->eventsFoundPercent[s->file[s->cur]]);
            draw_text_at_cursor((u8 *)buf);
            set_active_font_no_shadow(1);
        }
#elif defined(VERSION_F1_PAL)
        if (s->itemCount[s->cur] == 0) {
            set_font_square_size(0x14);
            set_active_font_cursor_xy(0x90, 0xEA);
            func_1B5090(get_no_items_text()[0]);
        } else {
            set_font_square_size(0x14);
            for (i = s->scroll, y = 0x90; i < s->itemCount[s->cur]; y += 0x14, i++) {
                if (i - s->scroll > 11) {
                    break;
                }
                set_active_font_cursor_xy(0x38, y);
                func_1B5090((char *)decode_event_list_text(s->file[s->cur], (u8)s->items[s->cur][i]));
            }
            set_active_font_cursor_xy(0x1F4, 0x6E);
            sprintf(buf, kFoundPercentFormat, s->eventsFoundPercent[s->file[s->cur]]);
            func_1B5090((char *)buf);
        }
#else
        if (s->itemCount[s->cur] == 0) {
            set_font_square_size(0x14);
            set_active_font_cursor_xy(0x90, 0xEA);
            draw_text_at_cursor((u8 *)kNoEventsText);
        } else {
            set_font_square_size(0x14);
            for (i = s->scroll, y = 0x90; i < s->itemCount[s->cur]; y += 0x14, i++) {
                if (i - s->scroll > 11) {
                    break;
                }
                set_active_font_cursor_xy(0x90, y);
                draw_text_at_cursor((u8 *)decode_event_list_text(s->cur, (u8)s->items[s->cur][i]));
            }
            set_active_font_cursor_xy(0x1F4, 0x6E);
            sprintf(buf, kFoundPercentFormat, s->eventsFoundPercent[s->cur]);
            draw_text_at_cursor((u8 *)buf);
        }
#endif
        return;
    }
#ifdef VERSION_F1_PAL
    for (i = 0, many = 0; i < 8; i++) {
        if (s->costumes[i] > 1) {
            many = 1;
            break;
        }
    }
    if (s->extraCount > 1) {
        many = 1;
    }
#else
    /* When any character has more than one costume, the costume arrows are drawn too, so the labels move to the places
       kept for that case (gCostumeArrowPlaces). */
    for (i = 0, many = 0; i < 9; i++) {
        if (s->costumes[i] > 1) {
            many = 1;
            break;
        }
    }
#endif
    e = &s->elems[153];
    pos = many == 0 ? gCostumeArrowPlaces[0] : gCostumeArrowPlaces[1];
    for (i = 0; i < 5; i++, e++, pos++) {
        if (*pos == 0) {
            e->visible = 0;
        } else {
            e->bx = *pos;
        }
    }
#ifdef VERSION_F1_PAL
    if ((s->unk24 != 1 && s->sel >= 3) || s->state != 9) {
#else
    /* Confirmed: draw only the chosen character's picture and its frame. */
    if (s->unk24 != 1 && s->sel >= 3) {
#endif
        e = &s->elems[146];
        if (w->cursor != 8) {
            e->page = gCharacterPicturesAfterWheel[0].page;
            e->page += w->cursor;
            e->visible = 1;
        } else {
            e->visible = 0;
        }
        draw_select_pictures(s, e, 1);
        draw_select_pictures(s, &s->elems[147], 1);
        draw_select_pictures(s, &s->elems[148], 1);
        draw_select_pictures(s, &s->elems[149], 1);
        draw_select_pictures(s, &s->elems[150], 1);
        return;
    }
    if (s->extraCount != 0) {
        n = 9;
    } else {
        n = 8;
    }
    e = &s->elems[146];
    if (w->cursor != 8) {
        e->page = gCharacterPicturesAfterWheel[0].page;
        e->page += w->cursor;
        e->visible = 1;
    } else {
        e->visible = 0;
    }
    for (e = &s->elems[128], i = 0; i < n; i++, e++) {
        e->visible = 0;
    }
    /* Light the portrait under the cursor and its highlight; the others grey. */
    e = &s->elems[137];
    for (i = 0; i < n; i++, e++) {
        if (s->sel == 2) {
            e->color = 0xFF808080;
        } else {
            k = i - 2;
            if (k < 0) {
                k += n;
            }
            if (k == w->cursor) {
                e->color = -1;
                s->elems[128 + w->cursor].visible = 1;
            } else {
                e->color = 0xFF808080;
            }
        }
    }
    draw_select_pictures(s, &s->elems[128], 0x36);
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    /* The profile: five lines, each with a dark shadow 2 dots down and right. */
    for (i = 0, pos = gProfileLinePlaces[0]; i < 5; i++) {
        x = pos[0];
        y = pos[1];
        size = pos[2];
        pos += 3;
        set_font_square_size(size);
#ifdef VERSION_F1_PAL
        text = get_character_text();
#endif
        if (w->cursor == 8) {
            if (i != 0) {
                set_active_font_packed_rgba(0x80000000);
                set_active_font_cursor_xy(x + 2, y + 2);
                DRAW_TEXT(CHARACTER_TEXT[i + w->cursor * 5]);
                set_active_font_packed_rgba(0x80808080);
                set_active_font_cursor_xy(x, y);
                DRAW_TEXT(CHARACTER_TEXT[i + w->cursor * 5]);
            } else {
                set_active_font_packed_rgba(0x80000000);
                set_active_font_cursor_xy(x + 2, y + 2);
                draw_text_at_cursor((u8 *)get_alternate_character_name(s->extras[w->subSel]));
                set_active_font_packed_rgba(0x80808080);
                set_active_font_cursor_xy(x, y);
                draw_text_at_cursor((u8 *)get_alternate_character_name(s->extras[w->subSel]));
            }
        } else {
            set_active_font_packed_rgba(0x80000000);
            set_active_font_cursor_xy(x + 2, y + 2);
            DRAW_TEXT(CHARACTER_TEXT[i + w->cursor * 5]);
            set_active_font_packed_rgba(0x80808080);
            set_active_font_cursor_xy(x, y);
            DRAW_TEXT(CHARACTER_TEXT[i + w->cursor * 5]);
        }
    }
    s->elems[221].visible = 1;
    s->elems[224].visible = 1;
    draw_select_pictures(s, &s->elems[221], 1);
    e = &s->elems[224];
    e->v0 = s->blink;
    draw_select_pictures(s, e, 1);
    s->elems[222].visible = 1;
    draw_select_pictures(s, &s->elems[222], 1);
    flSetRenderState(RS_ZWRITE, 0);
    /* When the wheel is still: the costume name or the extra character's name, with its arrows. */
    if (s->sel != 2) {
        if (w->cursor == 8) {
            if (s->extraCount != 0) {
                if (s->extraCount > 1) {
                    draw_select_pictures(s, &s->elems[182], 2);
                }
                y = gCostumeNamePlace[1];
                strcpy(buf, get_alternate_character_name(s->extras[w->subSel]));
                x = strlen(buf);
                x = (0x48 - x * 9) / 2;
                set_active_font_cursor_xy(x + 0xB0, y);
                set_font_square_size(0x12);
                DRAW_TEXT(buf);
            }
        } else if (s->costumes[w->cursor] > 1) {
            draw_select_pictures(s, &s->elems[182], 2);
            set_active_font_cursor_xy(gCostumeNamePlace[0], gCostumeNamePlace[1]);
            set_font_square_size(0x12);
            k = 0;
            for (j = 0; j < 3; j++) {
                if (s->costume[w->cursor][j] != 0) {
                    if (k == w->subSel) {
                        break;
                    }
                    k++;
                }
            }
            DRAW_TEXT(COSTUME_NAMES[j]);
        }
    }
}

/* --- select step 10: the partners (gBootInfo.partnerCount: 0 or 2 non-player partners, which game setup reads as its
   count) --- */

void go_to_difficulty_step(SelectWork *s);
#ifndef VERSION_F1_PAL
void draw_partner_step(TitleWork *w, SelectWork *s);
#endif
void change_debug_number(TitleWork *w);

/* Select step 10 (File 1): asks whether the player wants partners. Yes gives the two partners the character step chose
   (gBootInfo.partnerCount 2); No plays alone (0). Confirm goes on to the difficulty step; cancel goes back to the
   character step. Until the save's partner-question unlock mark (value 4 in gSaveUnlockFlags) is set, the question
   is skipped and the player always gets partners.

   Steps (s->sel): 0 set up; 1 and 2 the boxes open (3 frames, a tenth of a second, apart); 3 the player chooses; 4 and
   5 the boxes close; 6 go on or back.

   A debug screen (feature 0x52, which the discs never turn on) sets the partners up by hand instead: each partner's
   character, costume and a number.

   Runs every frame of the partner step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void run_partner_step(TitleWork *w, SelectWork *s) {
    s32 i;
    char buf[32];
    s32 y;
    s32 n;
    s16 v;
    BootInfo *opt = &gBootInfo;
    s32 x;
    UiElem *e;

    /* The debug screen (never on the discs). */
    if (disabled_feature_query_zero(0x52) != 0) {
        x = y = 0x20;
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_font_square_size(0x14);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor((u8 *)kPartnerSelectTitle);
        switch (s->sel) {
        case 0:
            /* Step 0: no partners, the cursor at the top. */
            opt->partnerCount = 0;
            w->cursor = 0;
            w->subSel = 0;
            s->sel++;
            break;
        case 1:
            /* Step 1: "Triangle: choose partners, X: choose difficulty". */
            set_active_font_cursor_xy(x + 0x20, 0x60);
            set_active_font_packed_rgba(0x80008000);
            draw_text_at_cursor((u8 *)kTriangleMark);
            set_active_font_packed_rgba(0x80808080);
            draw_text_at_cursor((u8 *)kToPartnerSelectText);
            set_active_font_cursor_xy(x + 0x20, 0x74);
            set_active_font_packed_rgba(0x80808000);
            draw_text_at_cursor((u8 *)kCrossMark);
            set_active_font_packed_rgba(0x80808080);
            draw_text_at_cursor((u8 *)kToDifficultyText);
            if (s->pressed & TITLE_BTN_TRIANGLE) {
                opt->partnerCount = 2;
                s->sel++;
                break;
            }
            if (s->pressed & SELECT_BACK) {
                s->sel = 3;
                break;
            }
            break;
        case 2:
            /* Step 2: L and R move between the lines (character, costume, number, go on); left and right pick the
               partner; up and down change the value. */
            if (s->pressed & SELECT_BACK) {
                go_to_character_step(s);
                break;
            }
            if (w->pressed & (CTRL_MENU_LEFT | CTRL_MENU_RIGHT)) {
                w->subSel ^= 1;
            }
            if (w->pressed & 0x400) {      /* L and R (0x400, 0x800) move between the lines */
                w->cursor = (w->cursor + 1) & 3;
            }
            if (w->pressed & 0x800) {
                w->cursor = (w->cursor - 1) & 3;
            }
            switch (w->cursor) {
            case 0:
                if (s->nav & CTRL_MENU_UP) {
                    opt->partnerCharacter[w->subSel] = (opt->partnerCharacter[w->subSel] + 1) & 7;
                }
                if (s->nav & CTRL_MENU_DOWN) {
                    opt->partnerCharacter[w->subSel] = (opt->partnerCharacter[w->subSel] - 1) & 7;
                }
                break;
            case 1:
                n = (opt->partnerCharacter[w->subSel] < 5) ? 2 : 3;
                if (s->nav & CTRL_MENU_DOWN) {
                    if (opt->partnerCostume[w->subSel] != 0) {
                        opt->partnerCostume[w->subSel]--;
                    } else {
                        opt->partnerCostume[w->subSel] = n - 1;
                    }
                }
                if (s->nav & CTRL_MENU_UP) {
                    opt->partnerCostume[w->subSel]++;
                    if (opt->partnerCostume[w->subSel] == n) {
                        opt->partnerCostume[w->subSel] = 0;
                    }
                }
                break;
            case 2:
                change_debug_number(w);
                break;
            case 3:
                if (s->pressed & PAD_OK) {
                    s->sel++;
                    return;
                }
                break;
            }
            i = 0;
            /* Write the two partners' lines, the line under the cursor in red. */
            goto next;      /* Code note: the loop starts at its test, as in the original */
        again:
            {
                y = 0x40;
                x = i * 0x78 + 0x40;
                set_active_font_packed_rgba(0x80008080);
                set_active_font_cursor_xy(x, y);
                draw_text_at_cursor((u8 *)gDebugPartnerNames[i]);
                set_active_font_cursor_xy(x, 0x54);
                if (w->cursor == 0 && w->subSel == i) {
                    set_active_font_packed_rgba(0x80000080);
                } else {
                    set_active_font_packed_rgba(0x80808080);
                }
                draw_text_at_cursor((u8 *)gDebugPartnerNames[opt->partnerCharacter[i] + 2]);
                set_active_font_cursor_xy(x, 0x68);
                if (w->cursor == 1 && w->subSel == i) {
                    set_active_font_packed_rgba(0x80000080);
                } else {
                    set_active_font_packed_rgba(0x80808080);
                }
                sprintf(buf, kNumberFormat, opt->partnerCostume[i]);
                draw_text_at_cursor((u8 *)buf);
                y += 0x3C;
                set_active_font_cursor_xy(x, y);
                if (w->cursor == 2 && w->subSel == i) {
                    set_active_font_packed_rgba(0x80000080);
                } else {
                    set_active_font_packed_rgba(0x80808080);
                }
                v = opt->partnerModel[i];
                if (v == 0) {
                    strcpy(buf, kNoNumberText);
                } else {
                    sprintf(buf, kNumberFormat, v - 1);
                }
                draw_text_at_cursor((u8 *)buf);
                if (i == 0) {
                    y += 0x14;
                    set_active_font_cursor_xy(x, y);
                    if (w->cursor == 3) {
                        set_active_font_packed_rgba(0x80000080);
                    } else {
                        set_active_font_packed_rgba(0x80808080);
                    }
                    draw_text_at_cursor((u8 *)kGoToDifficultyText);
                    set_active_font_packed_rgba(0x80808080);
                    draw_text_at_cursor((u8 *)kOnThisLineText);
                    set_active_font_packed_rgba(0x80000080);
                    draw_text_at_cursor((u8 *)kCircleMark);
                    set_active_font_packed_rgba(0x80808080);
                    draw_text_at_cursor((u8 *)kPressText);
                }
            }
            i++;
        next:
            if (i < 2) {
                goto again;
            }
            set_font_square_size(0x10);
            set_active_font_cursor_xy(0x40, y + 0x50);
            set_active_font_packed_rgba(0x80808000);
            draw_text_at_cursor((u8 *)kPartnerDebugHelp);
            draw_text_at_cursor((u8 *)kBackHelp);
            set_font_square_size(0x14);
            set_active_font_cursor_xy(0x28, w->cursor * 0x14 + 0x54);
            set_active_font_packed_rgba(0x80008000);
            draw_text_at_cursor((u8 *)kCursorMark);
            break;
        case 3:
            /* Step 3: on to the difficulty step. */
            go_to_difficulty_step(s);
            break;
        }
    } else {
    switch (s->sel) {
    case 0:
        /* Step 0: show the boxes. Coming back from the difficulty step: put the cursor on the last answer. */
        s->unk24 = 0;
        for (e = &s->elems[256], i = 0; i < 8; i++, e++) {
            e->visible = 1;
        }
        for (i = 0; i < 5; i++) {
            s->anim[i] = 0;
            s->open[i] = 0;
        }
        if (s->back != 0) {
            /* Without the partner-question unlock (value 4) this step was skipped on the way in: skip it on the way
               back too. */
            if (!(gSaveUnlockFlags[0] & 4)) {
                s->back = 1;
                go_to_character_step(s);
                DRAW_STEP(draw_partner_step(w, s));
                return;
            }
            s->back = 0;
            if (gBootInfo.partnerCount != 0) {
                w->rowSel = 0;
            } else {
                w->rowSel = 1;
            }
        } else {
            w->rowSel = 0;
        }
        /* With that bit clear: always two partners, straight on. */
        if (!(gSaveUnlockFlags[0] & 4)) {
            gBootInfo.partnerCount = 2;
            go_to_difficulty_step(s);
        } else {
            s->anim[0] = 1;
            s->timer2 = 3;
            s->sel++;
        }
#ifdef VERSION_F1_PAL
        unregister_render_callback(draw_character_step);
        unregister_render_callback(draw_difficulty_step);
        register_unique_render_callback_up(draw_partner_step);
#endif
        break;
    case 1:
        /* Step 1: after 3 frames, open the next box. */
        if (--s->timer2 == 0) {
            s->anim[3] = 1;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 2:
        /* Step 2: after 3 more frames, open the answers. */
        if (--s->timer2 == 0) {
            s->anim[1] = 1;
            s->anim[2] = 1;
            s->anim[4] = 1;
            s->sel++;
        }
        break;
    case 3:
        /* Step 3: up and down move between Yes and No; confirm and cancel close the boxes. */
        if ((s->nav & CTRL_MENU_UP) && w->rowSel != 0) {
            w->rowSel--;
            request_bank_twelve_sound_by_event(2);
        } else if ((s->nav & CTRL_MENU_DOWN) && w->rowSel == 0) {
            w->rowSel++;
            request_bank_twelve_sound_by_event(2);
        } else if (s->pressed & PAD_OK) {
            request_bank_twelve_sound_by_event(4);
            s->anim[4] = 2;
            s->anim[1] = 2;
            s->anim[2] = 2;
            s->timer2 = 3;
            s->sel++;
        } else if (s->pressed & SELECT_BACK) {
            request_bank_twelve_sound_by_event(1);
            s->unk24 = 1;
            s->anim[4] = 2;
            s->anim[1] = 2;
            s->anim[2] = 2;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 4:
        /* Steps 4 and 5: close the boxes one by one, 3 frames apart. */
        if (--s->timer2 == 0) {
            s->anim[3] = 2;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 5:
        if (--s->timer2 == 0) {
            s->anim[0] = 2;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 6:
        /* Step 6: go back to the character step, or keep the answer and go on to the difficulty step. */
        if (--s->timer2 == 0) {
            if (s->unk24 != 0) {
                s->back = 1;
                go_to_character_step(s);
            } else {
                if (w->rowSel == 0) {
                    gBootInfo.partnerCount = 2;
                } else {
                    gBootInfo.partnerCount = 0;
                }
                go_to_difficulty_step(s);
            }
        }
        break;
    }
    DRAW_STEP(draw_partner_step(w, s));
    }
}
#ifdef VERSION_F1_PAL
static
#endif
/* Goes to the select screen's difficulty step (state 11), at its start.
   Runs when the player answers the partner question.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void go_to_difficulty_step(SelectWork *s) {
    s->state = 11;
    s->sel = 0;
    s->sub = 0;
}
#ifndef VERSION_F1_PAL

/* --- select step 11: the difficulty (gBootInfo.difficulty) --- */

void draw_difficulty_step(TitleWork *w, SelectWork *s);
#endif

/* Leaves the select screen with the choices made. */
#define SELECT_ANIM_OUT(s, w, a, next)  \
    do {                                \
        (s)->anim[a] = 2;               \
        (s)->anim[2] = 2;               \
        (s)->anim[1] = 2;               \
        (s)->timer2 = 3;                \
        (s)->sel = (next);              \
    } while (0)

#pragma optimization_level 4
/* Select step 11 (File 1): the player chooses the difficulty: EASY and NORMAL at first, HARD and VERY HARD once
   unlocked (the marks worth 4 and 8 in gSystemSave.unlockBytes[7], the system save's eighth unlock byte). The cursor
   starts on NORMAL.
   Confirm fades out and starts the game (w->launch); cancel goes back to the partner step.

   Steps (s->sel): 0 set up; 1 to 4 the boxes open one by one, 3 frames apart (only as many rows as are unlocked); 5 the
   player chooses; 6 to 9 the boxes close; 10 go back, or keep the difficulty and fade out; 11 and 12 close the movie
   and start the game.

   A debug screen (feature 0x52, never on the discs) picks one of the four with left and right instead.
   Name: worked out from what it does.

   match: (kept this way to rebuild the original exactly) built with the compiler's speed-up level 4;
   go_to_partner_step and go_to_scenario_step are kept private to this file.

   Games: File 1 only.
   Versions: Japanese. */
void run_difficulty_step(TitleWork *w, SelectWork *s) {
    BootInfo *opt = &gBootInfo;
    UiElem *e;
    s32 i;

    /* The debug screen (never on the discs). */
    if (disabled_feature_query_zero(0x52) != 0) {
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_font_square_size(0x14);
        set_active_font_cursor_xy(0x20, 0x20);
        draw_text_at_cursor((u8 *)kDifficultySelectTitle);
        switch (s->sel) {
        case 0:
            w->cursor = opt->difficulty;
            s->sel++;
            break;
        case 1:
            if (!(w->pressed & CTRL_MENU_DOWN)) {
                if (w->pressed & CTRL_MENU_RIGHT) {
                    w->cursor = (w->cursor + 1) & 3;
                }
                if (w->pressed & CTRL_MENU_LEFT) {
                    w->cursor = (w->cursor - 1) & 3;
                }
            }
            if (w->pressed & SELECT_BACK) {
                go_to_partner_step(s);
                return;
            }
            if (w->pressed & PAD_OK) {
                s->sel = 3;
            }
            break;
        case 2:
            break;
        case 3:
            opt->difficulty = w->cursor;
            Frame_RunSystemFrames(3);
            Title_LeaveSelectScreen(w);
            w->launch = 1;
            return;
        }
        set_active_font_cursor_xy(0x48, 0x5C);
        if (s->sel == 1) {
            set_active_font_packed_rgba(0x80000080);
        } else {
            set_active_font_packed_rgba(0x80808080);
        }
        draw_text_at_cursor((u8 *)kDifficultyLabel);
        set_active_font_packed_rgba(0x80008080);
        draw_text_at_cursor((u8 *)gDebugSelectDifficultyNames[w->cursor]);
        /* The help lines: up and down choose, left and right set the value, O starts the game, X goes back. */
        set_font_square_size(0x10);
        set_active_font_cursor_xy(0x40, 0xAC);
        set_active_font_packed_rgba(0x80808000);
        draw_text_at_cursor((u8 *)kDifficultyHelp);
        draw_text_at_cursor((u8 *)kDifficultyButtonsHelp);
        return;
    }
    switch (s->sel) {
    case 0:
        /* Step 0: the rows: 2, plus one for each unlock mark. 0x301D83 is the system save's eighth unlock byte
           (gSystemSave.unlockBytes[7]): value 4 unlocks HARD, 8 VERY HARD. s->unk24 (1: the player backs out)
           starts at 0. The boxes start to open. */
        s->unk24 = 0;
        w->rowSel = 1;
        w->rows = 2;
        if ((*(u8 *)0x301D83) & 4) {
            w->rows++;
        }
        if ((*(u8 *)0x301D83) & 8) {
            w->rows++;
        }
        for (e = &s->elems[256], i = 0; i < 8; i++, e++) {
            e->visible = 1;
        }
        for (i = 0; i < 8; i++) {
            s->anim[i] = 0;
            s->open[i] = 0;
        }
        s->anim[0] = 1;
        s->timer2 = 3;
        s->sel++;
#ifdef VERSION_F1_PAL
        unregister_render_callback(draw_partner_step);
        register_unique_render_callback_up(draw_difficulty_step);
#endif
        break;
    case 1:
        /* Steps 1 to 4: open the next box every 3 frames; stop after the last unlocked row. */
        if (--s->timer2 == 0) {
            s->anim[3] = 1;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 2:
        if (--s->timer2 == 0) {
            s->anim[4] = 1;
            s->anim[1] = 1;
            s->anim[2] = 1;
            s->timer2 = 3;
            s->sel++;
            if (w->rows < 3) {
                s->sel = 5;
            }
        }
        break;
    case 3:
        if (--s->timer2 == 0) {
            s->anim[5] = 1;
            s->timer2 = 3;
            s->sel++;
            if (w->rows < 4) {
                s->sel = 5;
            }
        }
        break;
    case 4:
        if (--s->timer2 == 0) {
            s->anim[6] = 1;
            s->sel++;
        }
        break;
    case 5:
        /* Step 5: up and down move; confirm or cancel fades the music and closes the boxes (from the last row). */
        if ((s->nav & CTRL_MENU_UP) && w->rowSel != 0) {
            w->rowSel--;
            request_bank_twelve_sound_by_event(2);
        } else if ((s->nav & CTRL_MENU_DOWN) && w->rowSel != w->rows - 1) {
            w->rowSel++;
            request_bank_twelve_sound_by_event(2);
        } else if (s->pressed & PAD_OK) {
            request_bank_twelve_sound_by_event(4);
            configure_stream_channel_level_ramp(0, 0, 0x1C);
            switch (w->rows) {
            case 2:
                SELECT_ANIM_OUT(s, w, 4, 8);
                break;
            case 3:
                SELECT_ANIM_OUT(s, w, 5, 7);
                break;
            default:
                SELECT_ANIM_OUT(s, w, 6, s->sel + 1);
                break;
            }
        } else if (s->pressed & SELECT_BACK) {
            request_bank_twelve_sound_by_event(1);
            s->unk24 = 1;
            switch (w->rows) {
            case 2:
                SELECT_ANIM_OUT(s, w, 4, 8);
                break;
            case 3:
                SELECT_ANIM_OUT(s, w, 5, 7);
                break;
            default:
                SELECT_ANIM_OUT(s, w, 6, s->sel + 1);
                break;
            }
        }
        break;
    case 6:
        /* Steps 6 to 9: close the boxes one by one, 3 frames apart. */
        if (--s->timer2 == 0) {
            s->anim[5] = 2;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 7:
        if (--s->timer2 == 0) {
            s->anim[4] = 2;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 8:
        if (--s->timer2 == 0) {
            s->anim[3] = 2;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 9:
        if (--s->timer2 == 0) {
            s->anim[0] = 2;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 10:
        /* Step 10: back to the partner step, or keep the difficulty and fade out. */
        if (--s->timer2 == 0) {
            if (s->unk24 != 0) {
                s->back = 1;
                go_to_partner_step(s);
            } else {
#ifdef VERSION_F1_PAL
                unregister_render_callback(draw_difficulty_step);
#endif
                gBootInfo.difficulty = w->rowSel;
#ifdef VERSION_F1_PAL
                /* with VERY HARD but not HARD to choose, the third row is VERY HARD */
                if (w->rowSel == 2 && w->rows == 3 && (*(u8 *)D_00301D83 & 8)) {
                    gBootInfo.difficulty++;
                }
#endif
                s->timer2 = 0x14;
                AreaFade_Start(7);
                s->sel++;
            }
        }
        break;
    case 11:
        /* Step 11: close the movie, wait 5 frames. */
        if (--s->timer2 == 0) {
            Movie_Destroy();
            s->timer2 = 5;
            s->sel++;
        }
        break;
    case 12:
        /* Step 12: free the select screen's pictures and start the game. */
        if (--s->timer2 == 0) {
            Frame_RunSystemFrames(3);
            Fade_ResetAll();
            Title_LeaveSelectScreen(w);
            w->launch = 1;
            return;
        }
        break;
    }
    DRAW_STEP(draw_difficulty_step(w, s));
}
#pragma optimization_level reset

/* Moves n of the select screen's boxes on by one frame: a box opening (anim 1) grows by a fifth, a box closing (anim 2)
   shrinks by a fifth, each between 0 and 1.
   Nothing calls it now: the functions that draw the partner and difficulty steps write the same loop out (see their
   code notes).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void SelectOpen(SelectWork *s, s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        if (s->anim[i] == 1 && s->open[i] < 1.0f) {
            s->open[i] += kPointTwo;
            if (!(s->open[i] < 1.0f)) {
                s->open[i] = 1.0f;
            }
        }
        if (s->anim[i] == 2) {
            f32 *o = &s->open[i];
            f32 v = *o;
            if (!(v <= 0.0f)) {
                *o = v - kPointTwo;
                if (*o <= 0.0f) {
                    *o = 0.0f;
                }
            }
        }
    }
}

/* match: (kept this way to rebuild the original exactly) built with the compiler's level 4 for small code. The copied
   picture's page, colour and width are written through places set up once, and the rows' opening loop is written out
   in full (the shared SelectOpen form builds differently). */
#pragma push
#pragma optimization_level 4
#pragma optimize_for_size on
#ifdef VERSION_F1_PAL
/* Draws the partner step, as the copy below does for the other releases of File 1.
   Games: File 1 only.
   Versions: The PAL release only. */
void draw_partner_step(void) {
    /* match: this order of the locals */
    s32 x;
    s32 i;
    s32 *an;
    UiElem *e;
    char **text;
    SelectWork *s;
    TitleWork *w;
    s32 len;
    s32 *page;
    UiElem tmp;
    u32 *color;
    s16 *bw;

    s = D_003065FC[0];
    w = gTitleWork;
#else
/* Draws the partner step: the player's character, the boxes (opening and closing, a fifth a frame), and while the
   player chooses, the cursor on Yes or No with its shine and the two answers' words (gPartnerChoiceNames).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void draw_partner_step(TitleWork *w, SelectWork *s) {
#ifdef VERSION_F1_US
    /* match: the disc's code needs this order of the locals */
    UiElem *e;
    u32 *color;
    s16 *bw;
    s32 len;
    s32 *page;
    UiElem tmp;
    s32 i;
    s32 x;
    s32 *an;
#else
    UiElem *e;
    s32 x;
    s16 *bw;
    s32 len;
    s32 *page;
    UiElem tmp;
    s32 i;
    u32 *color;
    s32 *an;
#endif
#endif

    /* Open or close each box by a fifth this frame. */
    for (i = 0; i < 5; i++) {
        an = &s->anim[i];
        if (*an == 1 && s->open[i] < 1.0f) {
            if (!((s->open[i] += kPointTwo) < 1.0f)) {
                s->open[i] = 1.0f;
            }
        }
        if (*an == 2 && s->open[i] > 0.0f) {
            if ((s->open[i] -= kPointTwo) <= 0.0f) {
                s->open[i] = 0.0f;
            }
        }
    }
    s->blink2--;
    if (s->blink2 < 0) {
        s->blink2 += 0x20;
    }
    /* The player's character (its picture follows the character chosen) and the frames. */
    e = &s->elems[256];
    for (i = 0, page = &tmp.page; i < 5; i++, e++) {
        if ((gBootInfo.playerModel[0] == 0 || i != 0) && e->visible != 0) {
            if (i == 0) {
                tmp = *e;
                *page += gBootInfo.playerCharacter[0];
                draw_select_pictures(s, &tmp, 1);
            } else {
                draw_select_pictures(s, e, 1);
            }
        }
    }
    color = &tmp.color;
    bw = &tmp.bw;
    /* The boxes: two fade in and out, the others grow in width. */
    for (; i < 8; i++, e++) {
        if (e->visible != 0) {
            tmp = *e;
            if (i - 5 == 1 || i - 5 == 2) {
                *color = ((u32)(255.0f * s->open[i - 5]) << 24) | 0xFFFFFF;
            } else {
                *bw = (f32)*bw * s->open[i - 5];
            }
            draw_select_pictures(s, &tmp, 1);
        }
    }
    /* The cursor's shine on the chosen answer. */
    if (s->sel == 3) {
        tmp = s->elems[264];
        tmp.visible = 1;
        if (w->rowSel == 0) {
            tmp.by = s->elems[266].by + 4;
        } else {
            tmp.by = s->elems[268].by + 4;
        }
        tmp.color = 0xFF804000;
        tmp.b = 1;
        tmp.u0 = s->blink2;
        draw_select_pictures(s, &tmp, 1);
    }
    /* The two answer boxes, as wide as they are open. */
    tmp = s->elems[266];
    tmp.visible = 1;
    tmp.bw = (f32)tmp.bw * s->open[3];
    draw_select_pictures(s, &tmp, 1);
    tmp = s->elems[268];
    tmp.visible = 1;
    tmp.bw = (f32)tmp.bw * s->open[4];
    draw_select_pictures(s, &tmp, 1);
    if (s->sel == 3) {
        tmp = s->elems[265];
        tmp.visible = 1;
        if (w->rowSel == 0) {
            tmp.by = s->elems[266].by;
        } else {
            tmp.by = s->elems[268].by;
        }
        draw_select_pictures(s, &tmp, 1);
    }
#ifdef VERSION_F1_PAL
    text = get_partner_choice_text();
    if (s->sel == 3) {
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_font_square_size(0x18);
        set_active_font_packed_rgba(0x80808080);
        len = measure_text_width((const u8 *)(text[0]));
        x = (0x100 - len * 12) / 2;
        set_active_font_cursor_xy(x + 0x38, 0xB6);
        func_1B5090(text[0]);
        len = measure_text_width((const u8 *)(text[1]));
        x = (0x100 - len * 12) / 2;
        set_active_font_cursor_xy(x + 0x38, 0xE6);
        func_1B5090(text[1]);
    }
#else
    if (s->sel == 3) {
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_font_square_size(0x18);
        set_active_font_packed_rgba(0x80808080);
        len = strlen(gPartnerChoiceNames[0]);
        x = (0x100 - len * 12) / 2;
        set_active_font_cursor_xy(x + 0x38, 0xB6);
        draw_text_at_cursor((u8 *)gPartnerChoiceNames[0]);
        len = strlen(gPartnerChoiceNames[1]);
        x = (0x100 - len * 12) / 2;
        set_active_font_cursor_xy(x + 0x38, 0xE6);
        draw_text_at_cursor((u8 *)gPartnerChoiceNames[1]);
    }
#endif
}
#pragma pop
#ifdef VERSION_F1_PAL
/* Draws the difficulty step, as the copy below does for the other releases of File 1.
   Games: File 1 only.
   Versions: The PAL release only. */
void draw_difficulty_step(void) {
    SelectWork *s = D_003065FC[0];
    TitleWork *w = gTitleWork;
#else

/* Draws the difficulty step: the player's character, the heading boxes, the four row boxes (each as wide as it is
   open), and while the player chooses, the cursor with its shine and the names of the unlocked difficulties
   (gSelectDifficultyNames: EASY, NORMAL, HARD, VERY HARD).

   Code note: written as draw_partner_step is, for the same reason.

   Runs every frame while the difficulty step is on screen (state 11); the cursor's shine goes round once every 0x20
   (32) frames, about a second. Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void draw_difficulty_step(TitleWork *w, SelectWork *s) {
#endif
    UiElem tmp;
    UiElem *e;
    s32 y;
    s32 i;
    s32 x;
    s32 *page;
    s16 *vis;
    u32 *color;
    s16 *bw;
    s32 len;
    s32 *an;
#ifdef VERSION_F1_PAL
    char **names;
#endif

    /* Open or close each box by a fifth this frame. */
    for (i = 0; i < 8; i++) {
        an = &s->anim[i];
        if (*an == 1 && s->open[i] < 1.0f) {
            if (!((s->open[i] += kPointTwo) < 1.0f)) {
                s->open[i] = 1.0f;
            }
        }
        if (*an == 2 && s->open[i] > 0.0f) {
            if ((s->open[i] -= kPointTwo) <= 0.0f) {
                s->open[i] = 0.0f;
            }
        }
    }
    s->blink2--;
    if (s->blink2 < 0) {
        s->blink2 += 0x20;
    }
    e = &s->elems[256];
    for (i = 0, page = &tmp.page; i < 5; i++, e++) {
        if ((gBootInfo.playerModel[0] == 0 || i != 0) && e->visible != 0) {
            if (i == 0) {
                tmp = *e;
                *page += gBootInfo.playerCharacter[0];
                draw_select_pictures(s, &tmp, 1);
            } else {
                draw_select_pictures(s, e, 1);
            }
        }
    }
    e = &s->elems[270];
    for (i = 14, vis = &tmp.visible, color = &tmp.color, bw = &tmp.bw; i < 17; i++, e++) {
        tmp = *e;
        *vis = 1;
        if (i - 14 == 1 || i - 14 == 2) {
            *color = ((u32)(255.0f * s->open[i - 14]) << 24) | 0xFFFFFF;
        } else {
            *bw = (f32)*bw * s->open[i - 14];
        }
        draw_select_pictures(s, &tmp, 1);
    }
    /* The cursor's shine on the chosen row. */
    if (s->sel == 5) {
        tmp = s->elems[264];
        *vis = 1;
        tmp.by = s->elems[275 + w->rowSel * 2].by + 4;
        *color = 0xFF804000;
        tmp.b = 1;
        tmp.u0 = s->blink2;
        draw_select_pictures(s, &tmp, 1);
    }
    /* The four row boxes, as wide as they are open. */
    tmp = s->elems[275];
    *vis = 1;
    *bw = (f32)*bw * s->open[3];
    draw_select_pictures(s, &tmp, 1);
    tmp = s->elems[277];
    *vis = 1;
    *bw = (f32)*bw * s->open[4];
    draw_select_pictures(s, &tmp, 1);
    tmp = s->elems[279];
    *vis = 1;
    *bw = (f32)*bw * s->open[5];
    draw_select_pictures(s, &tmp, 1);
    tmp = s->elems[281];
    *vis = 1;
    *bw = (f32)*bw * s->open[6];
    draw_select_pictures(s, &tmp, 1);
    if (s->sel == 5) {
        tmp = s->elems[265];
        *vis = 1;
        tmp.by = s->elems[275 + w->rowSel * 2].by;
        draw_select_pictures(s, &tmp, 1);
    }
#ifdef VERSION_F1_PAL
    names = get_difficulty_names();
#endif
    if (s->sel == 5) {
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_font_square_size(0x18);
        set_active_font_packed_rgba(0x80808080);
        for (y = 0xB0, i = 0; i < w->rows; y += 0x30, i++) {
#ifdef VERSION_F1_PAL
            if (i == w->rows - 1 && w->rows == 3 && (*(u8 *)D_00301D83 & 8)) {
                i++;
            }
            len = measure_text_width((const u8 *)(names[i]));
#else
            len = strlen(gSelectDifficultyNames[i]);
#endif
            x = (0x100 - len * 12) / 2;
            set_active_font_cursor_xy(x + 0x38, y + 6);
#ifdef VERSION_F1_PAL
            func_1B5090(names[i]);
#else
            draw_text_at_cursor((u8 *)gSelectDifficultyNames[i]);
#endif
        }
    }
}


/* The title is done: leaves for what the player chose. Entry 0 starts an offline game (go_to_game) with the select
   screen's choices; entry 1 goes to the network screens (go_to_network_screens). Any other entry goes back to the main
   menu. Both free the menu's pictures and stop its drawing jobs first.
   Runs once, when the main menu's choice is made.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void start_chosen_game(TitleWork *w) {
    /* Two notes for the game that follows: D_003065C2 is 0 for a game on this console and 1 for the network (the
       network screens set it to 1 too); D_0023BB98 is a mark the game's room, model and message code tests, cleared
       here (what it marks is not known yet). */
    switch (w->chosenEntry) {
    case 0:
        gBootInfoTitleCursor[0] = w->savedChoice;
        release_common_ui_keys_1_to_6();
        clear_frame_callbacks();
#ifdef VERSION_F2_PAL
        free_image_buffer();
#endif
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        D_003065C2[0] = 0;
        D_0023BB98 = 0;
#else
        D_0023BB98 = 0;
        D_003065C2[0] = 0;
#endif
        go_to_game();
        break;
    case 1:
        release_common_ui_keys_1_to_6();
        clear_frame_callbacks();
        D_003065C2[0] = 1;
        D_0023BB98 = 0;
        go_to_network_screens();
        break;
    default:
        return_to_main_menu(w);
        break;
    }
}
#ifdef VERSION_F1_PAL
#define ADJUST_MAX 16
#else
#define ADJUST_MAX 10
#endif

#define gDemoWork D_0023BE40    /* the work of the screen opened from the main menu (options, records, COLLECTION) */
extern DemoWork *gDemoWork;

/* Puts the options the options screen kept (16 bytes of its work) back into the game's saved options and applies them.
   Name: worked out from what it does.

   How the games differ: the kept options start 12 bytes (0xC) into the screen's work memory (gDemoWork) in File 1
   and 20 bytes (0x14) in File 2.

   Runs when the player leaves an options screen (brightness, controller, screen position).
   Games: Both games.
   Versions: Japanese. */
void Title_ApplyDemoOptions(void) {
#ifdef VERSION_F2
    memcpy(gSavedOptions, (u8 *)gDemoWork + 0x14, 0x10);
#elif defined(VERSION_F1_PAL)
    /* The PAL disc's options end with the language. */
    memcpy(gSavedOptions, (u8 *)D_0023BE40 + 0xC, 9);
#elif defined(VERSION_F1_US_V2_00)
    /* US File 1 v2.00 keeps 8 bytes of options. */
    memcpy(gSavedOptions, (u8 *)D_0023BE40 + 0xC, 8);
#else
    memcpy(gSavedOptions, (u8 *)gDemoWork + 0xC, 0x10);
#endif
    apply_saved_options();
}

void run_entry_three_page(TitleWork *w);
void stop_stream_channel(s32 n);
void Movie_PlayOpening(void);
void ADXT_EntryAfs(void *adxt, s32 patid, s32 fid);

/* Main menu entry 1, the network game: sets the launch mark (w->launch, "start now") at once, so the title leaves for
   the network screens at the end of this frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void request_launch_of_entry_one(TitleWork *w) {
    w->launch = 1;
}

/* Main menu entry 3: runs the records screen (run_entry_three_page).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void run_menu_entry_3(TitleWork *w) {
    run_entry_three_page(w);
}

/* Frees the 68 prize pictures (resource numbers 0x2600 on) and tidies the memory they used.
   Runs when the player leaves the COLLECTION.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void release_prize_pictures(void) {
    release_assets_by_key_range(0x2600, 0x44);
    flCompact();
}

/* Stops the COLLECTION's movie and its music, by the way the music was started (gDemoMusicState): 2, read straight
   from the disc as it plays on music channel 1 (stop_stream_channel); 1, played on the second music player
   (Stream_StopChannel); 0, no music.
   Runs when a COLLECTION movie ends or the player leaves it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Title_StopDemoMusicAndMovie(void) {
    if (gDemoMusicState == 2) {
        stop_stream_channel(1);
    } else if (gDemoMusicState != 0) {
        gDemoMusicState = 0;
        Stream_StopChannel(1);
    }
    Movie_Destroy();
}

/* Moves a list's cursor by `step` lines with the up and down buttons (in pad, the buttons pressed or repeating),
   staying inside the list of n. Plays
   the cursor sound when it moved. Out: the new cursor.
   Called every frame by the options screens' lists.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Title_MoveListCursor(u16 pad, s32 cur, s32 n, s32 step) {
    s32 old = cur;

    if ((pad & CTRL_MENU_UP) && cur - step >= 0) {
        cur -= step;
    }
    if ((pad & CTRL_MENU_DOWN) && cur + step < n) {
        cur += step;
    }
    if (cur != old) {
        request_bank_twelve_sound_by_event(2);
    }
    return cur;
}

/* Moves a list's cursor by `step` with the left and right buttons (in pad, the buttons pressed or repeating), going
   round at the ends. Plays the
   cursor sound when it moved. Out: the new cursor.
   Called every frame by the options screens' left-and-right settings.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Title_MoveListCursorWrap(u16 pad, s32 cur, s32 n, s32 step) {
    s32 old = cur;

    if (pad & CTRL_MENU_LEFT) {
        cur -= step;
        if (cur < 0) {
            cur += n;
        }
    }
    if (pad & CTRL_MENU_RIGHT) {
        cur += step;
        if (cur >= n) {
            cur -= n;
        }
    }
    if (cur != old) {
        request_bank_twelve_sound_by_event(2);
    }
    return cur;
}

/* Demo scene 0: plays the opening movie and gets its music ("E3-Bio_Mix.adx") ready, paused, on the second music
   player. Out: 0, or -1 when the music file is not on the disc.
   Runs when the player picks the opening in the COLLECTION's movie viewer.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 DemoCut_StartOpening(void) {
    s32 id;

    gOptions.unk3C = 1;
    Movie_PlayOpening();
    id = lookup_sound_archive_name(kOpeningMusicFile);
    if (id == -1) {
        return -1;
    }
    ADXT_EntryAfs(gAdxt[1], 3, id);
    restart_stream_backend(1);
    pause_ADXT_channel(1);
    gDemoMusicState = 1;
    return 0;
}

/* Demo scene 0x46: plays the ending movie and gets its music ("demo/s414000a.adx") ready, paused, on the second music
   player. Out: 0, or -1 when the music file is not on the disc.
   Runs when the player picks the ending in the COLLECTION's movie viewer.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 DemoCut_StartEnding(void) {
    s32 id;

    gOptions.unk3C = 1;
    Movie_PlayEnding(1);
    id = lookup_sound_archive_name(kEndingMusicFile);
    if (id == -1) {
        return -1;
    }
    ADXT_EntryAfs(gAdxt[1], 3, id);
    restart_stream_backend(1);
    pause_ADXT_channel(1);
    gDemoMusicState = 1;
    return 0;
}

/* The demo's cut scenes: a room, the movie's two numbers, and the voices and music queued after it
   (three bytes each, -1 ends the list). */

typedef struct MwPly MwPly;
extern struct {
    MwPly *ply;
} *gMovie;                  /* the movie player (src/engine/movies/movie.c's Movie) */
s32 Movie_CreateFixedPlayer(s32 a, s32 b);

/* Starts movie n of the COLLECTION's movie viewer (run_collection_prerecorded_movie): 0 is the opening, 0x46 the
   ending, and 1 to 0x45 the game's cut scenes (gCutScenes). A cut scene loads its room's files, opens its movie, queues
   the voices that go with it ("NN_N_N" movie names), and gets its music ready ("demo\sRRNNNNx.adx"). Out: 0, or -1 when
   there is no such scene, the movie player cannot be made, or none of its voices is on the disc.
   Runs when the player picks a movie in the COLLECTION's movie viewer.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 DemoCut_Start(s32 n) {
    char buf[128];
    DemoCut *c;
    s32 count;
    s32 room;
    s8 *s;
    s32 id;
    s32 a;
    s32 b;
    char *p;
    s32 movie;
    s32 scene;

    gDemoMusicPart = 0;
    if (n == 0) {
        return DemoCut_StartOpening();
    }
    if (n == 0x46) {
        return DemoCut_StartEnding();
    }
    if (n < 0 || n > 0x46) {
        return -1;
    }
    /* The scene's record: its room, its movie and scene numbers, and its voice and music lists. */
    c = gCutScenes;
    c += n;
    movie = c->movie;
    scene = c->scene;
    if (movie == 0 || scene == 0) {
        return -1;
    }
    room = c->room;
    gOptionsScenario[0] = room;
    load_scenario_movie_archive();
    load_scenario_env_archive(gOptionsScenario[0]);
    gOptionsMovieKind[0] = 1;
    if (Movie_CreateFixedPlayer(movie, scene) == -1) {
        return -1;
    }
    count = 0;
    /* Queue each voice (three numbers each, -1 ends the list); id 0x63 joins the next part on. */
    for (s = c->voices; (id = s[0]) != -1;) {
        a = s[1];
        b = s[2];
        s += 3;
        if (id == 0x63) {
            Movie_QueueContinue();
            count++;
        } else {
            sprintf(buf, kVoiceFileFormat, id, a, b);
            id = Movie_FindMessageMovieId(buf);
            if (id != -1) {
                mwPlyEntryAfs(gMovie->ply, 2, id);
                count++;
            }
        }
    }
    if (count == 0) {
        Movie_Destroy();
        return -1;
    }
    gDemoMusicState = 0;
    count = 0;
    /* Each music part: its file name from the room and the three numbers, the last as a letter. */
    for (s = c->tracks; (id = s[0]) != -1;) {
        a = s[1];
        b = s[2];
        s += 3;
        sprintf(buf, kMusicFileFormat, room, id, a);
        p = &buf[strlen(buf)];
        p[0] = b + 'a';
        p[1] = 0;
        strcat(buf, kAdxExtension);
        id = lookup_sound_archive_name(buf);
        if (id >= 0) {
            ADXT_EntryAfs(gAdxt[1], 3, id);
            count++;
        }
    }
    if (count != 0) {
        restart_stream_backend(1);
        pause_ADXT_channel(1);
        gDemoMusicState = 1;
    }
    /* Start the movie with its parts joined end to end. */
    mwPlyStartSeamless(gMovie->ply);
    mwPlyReleaseSeamless(gMovie->ply);
    return 0;
}


/* Watches a COLLECTION movie while it plays. Out: 1 once the movie has stopped (and its music with it), else 0.
   gDemoMusicState says how the music runs: 0 no music, 1 on the second music player (the cut scenes, the opening and
   the ending set this), 2 read straight from the disc; no C code sets 2 yet. For 2, gDemoMusicPart counts how far the
   start has got (0 waiting for the music, 1 waiting for the movie, 2 both running), and only 2 is checked here.
   Runs every frame while the COLLECTION's movie viewer plays a movie (run_collection_prerecorded_movie).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 is_demo_cutscene_done(void) {
    switch (gDemoMusicState) {
    case 0:
    case 1:
        if (Movie_IsRunning() == 0) {
            if (gDemoMusicState != 0) {
                gDemoMusicState = 0;
                Stream_StopChannel(1);
            }
            return 1;
        }
        break;
    case 2:
        switch (gDemoMusicPart) {
        case 0:
        case 1:
            break;
        case 2:
            if (Movie_IsRunning() == 0) {
                if (gDemoMusicState != 0) {
                    gDemoMusicState = 0;
                    stop_stream_channel(1);
                }
                return 1;
            }
            break;
        }
        break;
    }
    return 0;
}

/* Watches a COLLECTION movie while it starts. Out: 1 once the movie is playing, with its music started; else 0.
   For music read straight from the disc (gDemoMusicState 2, which no C code sets yet), the ending movie starts only
   when that music is ready: gDemoMusicPart 0 waits for the music, 1 for the movie, and 2 has both running (see
   is_demo_cutscene_done).
   Runs every frame while the COLLECTION's movie viewer waits for a movie to start (at most 150 frames, 5 seconds).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 is_demo_stream_ready(void) {
    switch (gDemoMusicState) {
    case 0:
    case 1:
        if (Movie_GetState() == 2) {
            if (gDemoMusicState != 0) {
                restore_channel_level_and_unpause(1);
            }
            return 1;
        }
        break;
    case 2:
        switch (gDemoMusicPart) {
        case 0:
            if (query_stream_channel_start_ready(1) == 0) {
                break;
            }
            Movie_PlayEnding(1);
            gDemoMusicPart++;
        case 1:
            if (Movie_GetState() == 2) {
                conditionally_release_stream_start_wait(1);
                gDemoMusicPart++;
            }
            return 1;
        }
        break;
    }
    return 0;
}

void Options_RunScreen(TitleWork *w);

/* Main menu entry 4: runs the options screen.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void run_menu_entry_4(TitleWork *w) {
    Options_RunScreen(w);
}

/* Changes the number of partner w->subSel on the developers' partner screen (the numbers are kept in D_002F88CC)
   with up and down: by 1, by 10 while a button the code knows only by its value (0x100; no name for it yet) is held,
   by 100 while triangle (0x200) is held, going round between 0 and 999. The screen is for developers and never
   appears on the discs (feature 0x52). The partner step (run_partner_step) runs it every frame while its cursor is
   on the number line.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void change_debug_number(TitleWork *w) {
    s32 i = w->subSel;
    s32 v = D_002F88CC[i];

    if (w->repeat & CTRL_MENU_UP) {
        if (w->held & 0x100) {
            v += 10;
        } else if (w->held & 0x200) {
            v += 100;
        } else {
            v += 1;
        }
        if (v >= 1000) {
            v -= 1000;
        }
    }
    if (w->repeat & CTRL_MENU_DOWN) {
        if (w->held & 0x100) {
            v -= 10;
        } else if (w->held & 0x200) {
            v -= 100;
        } else {
            v -= 1;
        }
        if (v < 0) {
            v += 1000;
        }
    }
    D_002F88CC[i] = v;
}

#ifndef VERSION_F2   /* File 2 has its own (lists_f2.c's Title_SaveDemoOptionsF2) */
void Title_RestoreDemoOptions(void);

/* Keeps a copy of the game's options when the options screen opens, putting any out-of-range value back to its default
   (button type 0 to 5, else 0; volumes at most 7; screen position within 10 dots, else 0; brightness 56 to 164,
   0x38 to 0xA4, else 128), and keeps vibration and sound to 0 or 1 (off or on). The button type is kept in the
   screen work's unk2C. Then it writes the checked copy back into the options
   (Title_RestoreDemoOptions).
   Runs when the options screen or the save data screen opens.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Title_SaveDemoOptions(void) {
    gDemoWork->unk2C = gOptions.buttonType;
    gDemoWork->vibration = gOptions.vibration;
    gDemoWork->sound = gOptions.sound;
    gDemoWork->seVol = gOptions.seVol;
    gDemoWork->bgmVol = gOptions.bgmVol;
    gDemoWork->adjustX = gOptions.adjustX;
    gDemoWork->adjustY = gOptions.adjustY;
    gDemoWork->brightness = gOptions.brightness;
#ifdef VERSION_F1_PAL
    gDemoWork->language = gOptions.language;
#endif
    if (gDemoWork->unk2C > 5) {
        gDemoWork->unk2C = 0;
    }
    gDemoWork->vibration &= 1;
    gDemoWork->sound &= 1;
    if (gDemoWork->bgmVol > 7) {
        gDemoWork->bgmVol = 7;
    }
    if (gDemoWork->seVol > 7) {
        gDemoWork->seVol = 7;
    }
    if (gDemoWork->adjustX < -ADJUST_MAX || gDemoWork->adjustX > ADJUST_MAX) {
        gDemoWork->adjustX = 0;
    }
    if (gDemoWork->adjustY < -ADJUST_MAX || gDemoWork->adjustY > ADJUST_MAX) {
        gDemoWork->adjustY = 0;
    }
    if (gDemoWork->brightness < 0x38 || gDemoWork->brightness > 0xA4) {
        gDemoWork->brightness = 0x80;
    }
    Title_RestoreDemoOptions();
}
#endif

/* Puts the options the options screen kept back into the game's options (d->unk2C holds the button type).
   Called when the options screen opens and when a setting is put back.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Title_RestoreDemoOptions(void) {
    DemoWork *d = gDemoWork;

    gOptions.buttonType = d->unk2C;
    gOptions.vibration = d->vibration;
    gOptions.sound = d->sound;
    gOptions.seVol = d->seVol;
    gOptions.bgmVol = d->bgmVol;
    gOptions.adjustX = d->adjustX;
    gOptions.adjustY = d->adjustY;
    gOptions.brightness = d->brightness;
#ifdef VERSION_F1_PAL
    gOptions.language = d->language;
#endif
}

s32 load_special_item_message_table(u32 addr);
void Records_RunScreen(TitleWork *w, u16 pressed, u16 any);

/* Main menu entry 3, the records screen. On its first frame it sets aside its working memory (just after the title's),
   loads the event list and the special item messages, and takes two title pictures; then it runs the screen each
   frame.
   Name: worked out from what it does.

   How the games differ: File 2 scrolls the screen's background each frame, loads other lists and four more pictures,
   the font, and the players' shooting records (hits per 100 shots, count per shot), and runs Records_RunScreenF2.

   Games: Both games.
   Versions: Japanese. */
void run_entry_three_page(TitleWork *w) {
    u16 pressed = w->pressedStick;
    u16 any = w->any;
    u32 buf;

#ifdef VERSION_F2
    /* File 2: scroll the background by its two speeds (D_00249198 across, D_002491EC down, in dots a frame), going
       round every 512 dots. */
    gMenuBgScrollX += D_00249198;
    if (gMenuBgScrollX >= 512.0f) {
        gMenuBgScrollX -= 512.0f;
    }
    gMenuBgScrollY += D_002491EC;
    if (gMenuBgScrollY >= 512.0f) {
        gMenuBgScrollY -= 512.0f;
    }
#endif
    switch (w->sub) {
    case 0:
        /* Sub 0: set the screen up. */
        gDemoWork = (DemoWork *)((u8 *)w + sizeof(TitleWork));
        memset(gDemoWork, 0, sizeof(DemoWork));
        buf = ((u32)w + sizeof(TitleWork) + sizeof(DemoWork) + 0x3F) & ~0x3F;
#ifdef VERSION_F2
        buf += load_event_list_to_addr(buf);
        load_event_list((buf + 0x3F) & ~0x3F);
#else
        buf += load_item_message_event_list(buf);
        load_special_item_message_table((buf + 0x3F) & ~0x3F);
#endif
        gDemoWork->tex2 = w->tex[2];
        gDemoWork->tex3 = w->tex[3];
#ifdef VERSION_F2
        gDemoWork->unk20 = w->tex[5];
        gDemoWork->f2_pics[0] = w->tex[6];
        gDemoWork->f2_pics[1] = w->tex[7];
        gDemoWork->f2_pics[2] = w->tex[8];
        w->sub++;
#ifdef VERSION_F2_PAL
        load_font_and_start_text_list(1);
#else
        load_font_and_start_text_list(7);
        set_text_no_shadow(1);
#endif
        /* The shooting records of player 1 and player 0 (func_350660 hits per 100 shots, func_350B80 count per shot;
           neither decoded yet). */
        gDemoWork->hits1 = func_350660(1);
        gDemoWork->perShot1 = func_350B80(1);
        gDemoWork->hits0 = func_350660(0);
        gDemoWork->perShot0 = func_350B80(0);
#else
        w->sub++;
        set_active_font_no_shadow(1);
#endif
        break;
    case 1:
        /* Sub 1: run it. */
#ifdef VERSION_F2
        Records_RunScreenF2(w, pressed, any);
#else
        Records_RunScreen(w, pressed, any);
#endif
        break;
    }
}

/* Writes text at (x, y) a word at a time. A space moves on half a line height for each letter of the word written; a
   new line starts lineH lower at the left; "<c0>" to "<c3>" change the colour: white, yellow, cyan, purple. (The font
   colour is written red, green, blue, see-through from its lowest byte up, so <c1>'s 0x80008080 is yellow and <c2>'s
   0x80808000 cyan.)
   Called every frame by the records page and other COLLECTION text pages.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_text_with_colour_tags(const char *text, s32 x, s32 y, s32 lineH) {
    char buf[256];
    char *d = buf;
    const char *str = text;
    s32 left;
    s32 len;
    s32 half;
    s32 i;
    s32 n;

    buf[0] = 0;
    left = x;
    len = strlen(text);
    i = 0;
    half = lineH / 2;
    for (; i < len; i++) {
        if (*str == '\n') {
            *d = 0;
            if (strlen(buf) != 0) {
                draw_text_at_cursor((u8 *)buf);
            }
            y += lineH;
            x = left;
            set_active_font_cursor_xy(left, y);
            buf[0] = 0;
            d = buf;
            str++;
        } else if (*str == ' ') {
            *d = 0;
            n = strlen(buf);
            if (n != 0) {
                draw_text_at_cursor((u8 *)buf);
            }
            buf[0] = 0;
            d = buf;
            str++;
            x += (n + 1) * half;
            set_active_font_cursor_xy(x, y);
        } else if (*str == '<') {
            if (str[1] == 'c' && str[3] == '>') {
                *d = 0;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
                n = strlen(buf);
                if (n != 0) {
                    draw_text_at_cursor((u8 *)buf);
                    x += (n + 1) * half;
                }
#else
                if (strlen(buf) != 0) {
                    draw_text_at_cursor((u8 *)buf);
                }
#endif
                buf[0] = 0;
                d = buf;
                switch (str[2]) {
                case '0':
                    set_active_font_packed_rgba(0x80808080);
                    break;
                case '1':
                    set_active_font_packed_rgba(0x80008080);
                    break;
                case '2':
                    set_active_font_packed_rgba(0x80808000);
                    break;
                case '3':
                    set_active_font_packed_rgba(0x80604080);
                    break;
                }
                str += 4;
            } else {
                *d = *str;
                str++;
                d++;
            }
        } else {
            *d = *str;
            str++;
            d++;
        }
    }
    *d = 0;
    if (strlen(buf) != 0) {
        draw_text_at_cursor((u8 *)buf);
    }
}

#ifdef VERSION_F2
#define NOTE_Y 0x90
#else
#define NOTE_Y 0x7C
#endif
void run_sliding_puzzle(TitleWork *w);
char **get_hdd_install_msg_group(s32 a);
char **get_hdd_status_msg_group(s32 id);

/* Writes the hard disk page's Yes and No, the chosen one in red, with the mark between them.
   Runs every frame of the hard disk install page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void DrawChoice(DemoPages *p) {
    char **msg = get_hdd_install_msg_group(3);
    s32 i;

    for (i = 0; i < 2; i++) {
        set_active_font_packed_rgba(p->choice == i ? 0x80000080 : 0x80808080);
        draw_text_at_cursor((u8 *)msg[i]);
        if (i == 0) {
            set_active_font_packed_rgba(0x80808080);
            draw_text_at_cursor((u8 *)kInstallSlash);
        }
    }
}

/* Main menu entry 5 (File 1's and File 2's hard disk install), one frame. It asks whether to install the game data on
   the PlayStation 2's hard disk, copies it with a progress percentage and the time left, lets the player cancel, and
   shows the result. While the copy runs, the player can play a sliding puzzle. In: p, the page's notes; task, the
   title's work (for the puzzle's buttons).

   Pages (p->page):
     0    check the hard disk                          -> 1, or 99 on an error
     1    "Installing makes the game more comfortable; it needs this much space. Install?"  Yes / No
     2    "Already installed: install again?" (or "Not installed correctly: install again?")  Yes / No
     3    start the copy                                (runs on into the drawing of page 4)
     4    the copy runs: percentage, time left, the puzzle; cancel -> 5
     5    "Stop the install?"  Yes / No
     10   the result: done, failed, or stopped; any button but the four directions leaves
     99   a hard disk error; the same buttons leave
     100  done: the caller closes the page
   Name: worked out from what it does.

   match: page 1's answers are written out in full, while pages 2 and 5 share DrawChoice; with DrawChoice on page 1 too,
   8 instructions differ.

   Games: Both games.
   Versions: Japanese. */
void HddInstall_RunPage(DemoPages *p, void *task) {
    char buf[256];
    s32 y;
    s32 r;
    s32 left;
    s32 i;
    char **msg;

    set_active_font_draw_order(-2);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    y = 0x70; /* where most pages' text starts, in dots from the top */
    switch (p->page) {
    case 0:
        /* Page 0: check the hard disk. Runs on into page 1. */
        r = get_install_check_result();
        switch (r) {
        case HDD_CHECK_NO_DISK:
        case HDD_CHECK_NOT_FORMATTED:
            p->page = 99;
            p->result = -r;
            return;
        }
        p->page++;
        p->choice = 1;
    case 1:
        /* Page 1: the first question. X on No leaves, X on Yes moves to No; O on No leaves, O on Yes checks the disk
           again. */
        if (p->pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(SOUND_ANSWER);
            if (p->choice == 1) {
                p->page = 100;
                break;
            }
            p->choice = 1;
        } else if (p->pressed & PAD_OK) {
            request_bank_twelve_sound_by_event(SOUND_ANSWER);
            if (p->choice == 0) {
                switch (get_install_check_result()) {
                case HDD_CHECK_INSTALLED:
                    /* Ask whether to install again. */
                    p->badInstall = 0;
                    p->page++;
                    p->choice = 1;
                    break;
                case HDD_CHECK_OUT_OF_DATE:
                    /* The same question, with the text "not installed correctly". */
                    p->badInstall = 1;
                    p->page++;
                    p->choice = 1;
                    break;
                case HDD_CHECK_NOT_INSTALLED:
                    /* Start the copy at once. */
                    p->page += 2;
                    break;
                }
                break;
            } else {
                p->page = 100;
                break;
            }
        } else if (p->pressed & (CTRL_MENU_LEFT | CTRL_MENU_RIGHT)) {
            p->choice ^= 1;
            request_bank_twelve_sound_by_event(SOUND_MOVE);
        }
        draw_message_line_list(get_hdd_install_msg_group(0), 0x48, y);
        msg = get_hdd_install_msg_group(3);
        for (i = 0; i < 2; i++) {
            set_active_font_packed_rgba(p->choice == i ? 0x80000080 : 0x80808080);
            draw_text_at_cursor((u8 *)msg[i]);
            if (i == 0) {
                set_active_font_packed_rgba(0x80808080);
                draw_text_at_cursor((u8 *)kInstallSlash);
            }
        }
        break;
    case 2:
        /* Page 2: install again? O on Yes starts the copy. */
        if (p->pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(SOUND_ANSWER);
            if (p->choice == 1) {
                p->page = 100;
                break;
            }
            p->choice = 1;
        } else if (p->pressed & PAD_OK) {
            request_bank_twelve_sound_by_event(SOUND_ANSWER);
            if (p->choice == 0) {
                p->page++;
                set_session_byte_3243CD();
                break;
            } else {
                p->page = 100;
                break;
            }
        } else if (p->pressed & (CTRL_MENU_LEFT | CTRL_MENU_RIGHT)) {
            p->choice ^= 1;
            request_bank_twelve_sound_by_event(SOUND_MOVE);
        }
        draw_message_line_list(p->badInstall == 0 ? get_hdd_install_msg_group(1) : get_hdd_install_msg_group(8), 0x48,
                               y);
        DrawChoice(p);
        break;
    case 3:
        /* Page 3: start the copy: read from the hard disk from now on, note the start time. */
        p->page++;
        switch_file_source_hdd_or_disc(0);
        init_hdd_install_job((u8 *)gOptionsWorkMemory[0] + INSTALL_JOB_OFFSET);
        p->percent = 0.0f;
        p->wait = 4;
        p->start = p->last = ps2_v_counter;
        p->elapsed = 0;
    /* Draw the progress: after a second, the time left (from the time so far and the percentage) and the percentage.
       Times are counted in TV pictures (ps2_v_counter goes up 60 times a second), so left / 3600 is the minutes and
       (left / 60) % 60 the seconds, shown as "minutes, seconds left". */
    /* match: page 4 jumps back here to draw; with a helper called from each place it is 651 instructions against
       526. */
    draw:
        if (p->percent > 0.0f && (u32)p->elapsed > 60) {
            left = (s32)((f32)(p->elapsed * 100) / p->percent - (f32)p->elapsed);
            set_active_font_cursor_xy(JP_US(0x1B0, 0x1A0), 0xF8);
            sprintf(buf, kInstallTimeLeftFormat, left / 3600, (left / 60) % 60);
            draw_text_at_cursor((u8 *)buf);
            set_active_font_cursor_xy(0x1B0, 0xE0);
            sprintf(buf, kInstallPercentFormat, (s32)p->percent);
            draw_text_at_cursor((u8 *)buf);
        }
        draw_message_line_list(get_hdd_install_msg_group(4), 0x48, 0x68);
        break;
    case 4:
        /* Page 4: the first 4 frames only draw; then one piece of the copy each frame. */
        if (p->wait > 0) {
            p->wait--;
            goto draw;
        }
        adxm_lock_counted();
        r = run_hdd_install_step(&p->percent);
        adxm_unlock_counted();
        if (p->percent > 0.0f) {
            /* match: the volatile read makes the counter load before p->last; read plainly, the two loads swap. */
            p->elapsed += *(volatile s32 *)&ps2_v_counter - p->last;
        }
        p->last = ps2_v_counter;
        /* X asks whether to stop. */
        if (p->pressed & PAD_BACK) {
            p->page++;
            p->choice = 1;
            break;
        }
        switch (r) {
        case HDD_INSTALL_RUNNING:
            run_sliding_puzzle((TitleWork *)task);
            goto draw;
        case HDD_INSTALL_DONE:
            /* Show the result, and read from the disc again. */
            request_bank_twelve_sound_by_event(SOUND_DONE);
            p->page = 10;
            p->result = INSTALL_OUTCOME_DONE;
            switch_file_source_hdd_or_disc(1);
            break;
        case HDD_INSTALL_FAILED:
            p->page = 10;
            p->result = INSTALL_OUTCOME_FAILED;
            break;
        case HDD_INSTALL_NO_ROOM:
        case HDD_INSTALL_DISK_ERROR:
            p->page = 99;
            p->result = -r;
            break;
        }
        break;
    case 5:
        /* Page 5: stop the install? Yes stops it (result 3); No goes back to the copy. */
        p->last = ps2_v_counter;
        if (p->pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(SOUND_ANSWER);
            if (p->choice == 1) {
                p->page--;
                break;
            }
            p->choice = 1;
        } else if (p->pressed & PAD_OK) {
            request_bank_twelve_sound_by_event(SOUND_ANSWER);
            if (p->choice == 0) {
                p->page = 10;
                p->result = INSTALL_OUTCOME_STOPPED;
                abort_hdd_install();
                break;
            } else {
                p->page--;
                break;
            }
        } else if (p->pressed & (CTRL_MENU_LEFT | CTRL_MENU_RIGHT)) {
            p->choice ^= 1;
            request_bank_twelve_sound_by_event(SOUND_MOVE);
        }
        set_active_font_cursor_xy(0x48, 0x68);
        draw_text_at_cursor((u8 *)get_hdd_install_msg_group(5)[2]);
        DrawChoice(p);
        break;
    case 10:
        /* Page 10: the result, until a button is pressed. */
        if (p->pressed & 0xFFF0) {     /* any button but the four directions */
            request_bank_twelve_sound_by_event(SOUND_ANSWER);
            p->page = 100;
            break;
        }
        set_active_font_cursor_xy(0x48, 0x68);
        msg = get_hdd_install_msg_group(5);
        draw_text_at_cursor((u8 *)msg[p->result]);
        set_active_font_cursor_xy(0x48, NOTE_Y);
        draw_text_at_cursor((u8 *)msg[4]);
        break;
    case 99:
        /* Page 99: the error, until a button is pressed. */
        if (p->pressed & 0xFFF0) {     /* any button but the four directions */
            request_bank_twelve_sound_by_event(SOUND_ANSWER);
            p->page = 100;
            break;
        }
        draw_message_line_list(get_hdd_status_msg_group(p->result), 0x48, y);
        y += 80;
        if (p->result == -HDD_INSTALL_NO_ROOM) { /* this message has more lines */
            y += 60;
        }
        draw_message_line_list(get_hdd_install_msg_group(2), 0x48, y);
        break;
    case 100:
        break;
    }
}

void MenuText_DrawList(void *items, s32 n, u32 color);

/* Draws the sliding puzzle the player can play during the hard disk install: its labels, the tiles of the picture (4 by
   4 tiles of 40 dots, or 5 by 5 of 32), with the hole left empty, and while a puzzle is being played the whole picture
   small in the corner as a guide.
   Runs every frame of the install's progress page, drawn by the install screen's drawing (collection_f1.c in File 1,
   lists_f2.c in File 2).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Puzzle_Draw(void) {
#if defined(VERSION_F1_US) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    /* match: the disc's code needs this order of the locals */
    Sprite2D *q;
    s32 id;
    s32 tex;
    s32 i;
    s16 u;
    s32 j;
    s32 x;
    s32 y;
    s32 size;
    s16 v;
    Sprite2D s;
#else
    Sprite2D *q;
    s32 id;
    s32 x;
    s32 i;
    s16 u;
    s32 j;
    s32 tex;
    s32 y;
    s32 size;
    s16 v;
    Sprite2D s;
#endif

    MenuText_DrawList(gPuzzleFrameItems, 0xD, -1);
    tex = gDemoWork->unk20;
    if (tex != 0) {
        set_blend_mode(4, 5);
        flSetRenderState(RS_TEX_FILTER, 0x10000);
        flSetRenderState(RS_ZWRITE, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(RS_TEXTURE, tex);
        size = 0x20;
        if (gDemoWork->five == 0) {
            size = 0x28;
        }
        s.color = -1;
        q = &s;
        y = 0xF0;
        i = 0;      /* Code note: set here, before the tile size, as in the original */
        s.w = size;
        s.h = size;
        u = gDemoWork->u;
        v = gDemoWork->v;
        /* Each tile shows its own square of the picture. */
        for (; i < gDemoWork->n; i++, y = (s16)(y + size)) {
            for (x = 0xF0, j = 0; j < gDemoWork->n; j++, x = (s16)(x + size)) {
                id = gDemoWork->grid[i][j];
                if (id != -1) {
                    q->x = x;
                    q->y = y;
                    q->u0 = u + (s16)size * (id % gDemoWork->n);
                    q->v0 = v + (s16)size * (id / gDemoWork->n);
                    q->u1 = q->u0 + (s16)size;
                    q->v1 = q->v0 + (s16)size;
                    Sprite2D_DrawTexRectScreen(q);
                }
            }
        }
        /* The guide picture in the corner (gPuzzleGuideFrame). */
        if (gDemoWork->frame != 0) {
            q->x = gPuzzleGuideFrame[0];
            q->y = gPuzzleGuideFrame[1];
            q->w = gPuzzleGuideFrame[2];
            q->h = gPuzzleGuideFrame[3];
            q->u0 = u;
            q->v0 = v;
            q->u1 = q->u0 + 0xA0;
            q->v1 = q->v0 + 0xA0;
            Sprite2D_DrawTexRectScreen(q);
        }
    }
}


/* Moves a tile of the sliding puzzle into the hole, from the side dir gives (0 below, 1 above, 2 right, 3 left). Does
   nothing at the edge. Plays the move sound when `sound` is not 0 (the shuffle passes 0).
   Runs when the player presses a direction in the puzzle, and 100 times in the shuffle.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void slide_puzzle_tile(s32 dir, s32 sound) {
    s32 row;
    s32 col;

    for (row = 0; row < gDemoWork->n; row++) {
        for (col = 0; col < gDemoWork->n; col++) {
            if (gDemoWork->grid[row][col] == -1) {
                goto found;
            }
        }
    }
found:
    switch (dir) {
    case 0:
        if (row + 1 < gDemoWork->n) {
            gDemoWork->grid[row][col] = gDemoWork->grid[row + 1][col];
            gDemoWork->grid[row + 1][col] = -1;
            if (sound) {
                request_bank_twelve_sound_by_event(2);
            }
        }
        break;
    case 1:
        if (row - 1 >= 0) {
            gDemoWork->grid[row][col] = gDemoWork->grid[row - 1][col];
            gDemoWork->grid[row - 1][col] = -1;
            if (sound) {
                request_bank_twelve_sound_by_event(2);
            }
        }
        break;
    case 2:
        if (col + 1 < gDemoWork->n) {
            gDemoWork->grid[row][col] = gDemoWork->grid[row][col + 1];
            gDemoWork->grid[row][col + 1] = -1;
            if (sound) {
                request_bank_twelve_sound_by_event(2);
            }
        }
        break;
    case 3:
        if (col - 1 >= 0) {
            gDemoWork->grid[row][col] = gDemoWork->grid[row][col - 1];
            gDemoWork->grid[row][col - 1] = -1;
            if (sound) {
                request_bank_twelve_sound_by_event(2);
            }
        }
        break;
    }
}


/* The sliding puzzle, one frame. It cuts one of nine pictures into tiles, shuffles them with 100 random moves, and the
   player slides tiles into the hole with the direction buttons. When every tile is home, a sound plays, the picture
   shows whole for 10 frames (a third of a second), and the next picture starts.

   Steps (gDemoWork->state): 0 start at picture 0, 4 by 4; 1 set up and shuffle; 2 the player plays; 3 show the picture,
   then the next one.

   Runs every frame while the game copies itself to the hard disk (page 4 of HddInstall_RunPage).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void run_sliding_puzzle(TitleWork *w) {
    s32 i;
    s32 j;
    s32 tiles;
    s32 *side;
    DemoWork *d;

    switch (gDemoWork->state) {
    case 0:
        gDemoWork->picture = 0;
        gDemoWork->five = 0;
        gDemoWork->state++;
        break;
    case 1:
        /* Step 1: the picture's corner in the texture (three across, 160 dots each), the solved grid, the hole in the
           last corner, then 100 random moves. */
        gDemoWork->u = gDemoWork->picture % 3 * 160;
        gDemoWork->v = gDemoWork->picture / 3 * 160;
        if (gDemoWork->five == 0) {
            gDemoWork->n = 4;
        } else {
            gDemoWork->n = 5;
        }
        for (tiles = 0, i = 0; i < gDemoWork->n; i++) {
            for (j = 0; j < gDemoWork->n; j++) {
                gDemoWork->home[i][j] = tiles;
                gDemoWork->grid[i][j] = tiles;
                tiles++;
            }
        }
        gDemoWork->grid[gDemoWork->n - 1][gDemoWork->n - 1] = -1;
        for (i = 0; i < 100; i++) {
            slide_puzzle_tile((s32)(random_number(3) & 0xFFFF) % 4, 0);
        }
        gDemoWork->frame = 1;
        gDemoWork->state++;
        break;
    case 2:
        /* Step 2: each direction slides the tile on that side into the hole. */
        if (w->pressedStick & CTRL_MENU_UP) {
            slide_puzzle_tile(0, 1);
        } else if (w->pressedStick & CTRL_MENU_DOWN) {
            slide_puzzle_tile(1, 2);
        } else if (w->pressedStick & CTRL_MENU_LEFT) {
            slide_puzzle_tile(2, 3);
        } else if (w->pressedStick & CTRL_MENU_RIGHT) {
            slide_puzzle_tile(3, 4);
        }
        /* Code note: the count reads the puzzle's notes and its size through these names, as the original does. */
        d = gDemoWork;
        side = &d->n;
        /* Count the tiles in their home place. */
        tiles = 0;
        for (i = 0; i < d->n; i++) {
            for (j = 0; j < *side; j++) {
                if (d->grid[i][j] == j + i * *side) {
                    tiles++;
                }
            }
        }
        /* All home but the hole: solved. Fill the hole with the last tile. */
        if (tiles == *side * *side - 1) {
            request_bank_twelve_sound_by_event(4);
            gDemoWork->state++;
            gDemoWork->grid[gDemoWork->n - 1][gDemoWork->n - 1] = gDemoWork->n * gDemoWork->n - 1;
            gDemoWork->wait = 10;
            gDemoWork->frame = 0;
        }
        break;
    case 3:
        /* Step 3: after 10 frames, the next of the nine pictures. */
        if (--gDemoWork->wait <= 0) {
            gDemoWork->picture++;
            if (gDemoWork->picture >= 9) {
                gDemoWork->picture = 0;
            }
            gDemoWork->state = 1;
        }
        break;
    }
}
