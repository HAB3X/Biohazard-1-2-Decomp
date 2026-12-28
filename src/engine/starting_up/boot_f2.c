/* FILE 2 ONLY | engine > starting up > boot_f2.c */
/* The main program, File 2: the start-up sequence (the notices and checks the player sees after switching on) and the
   drawing of its notices. File 1's run_boot_sequence (boottask.c) has other states; File 2 first asks
   check_first_pad_ready for the first screen and waits in state 11 when no DualShock 2 is in the first port. File 2's
   run_boot_step reaches it through Boot_RunStep (not_sorted_yet/stubs_f2.c).
   Games: File 2 only.
   Versions: Japanese. */
#include "task.h"
#include "capcom/render_state.h"
#include "actor_step.h"
#include "prompt_wait_step.h"
#include "engine_controllers_and_keyboard_decls.h"
#include "engine_decls.h"
#include "engine_files_and_disc_decls.h"
#include "engine_memory_cards_decls.h"
#include "engine_starting_up_decls.h"
#include "collection_f2.h"
#include "src/engine/memory_cards/save_work.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "engine_drawing_decls.h"
#include "menus_collection_f2_decls.h"

/* The notices shown one after another, by their picture's number, and the state of the last one. US File 2 has two
   more. */
#ifdef VERSION_F2_US
#define FIRST_NOTICE 1
#define SECOND_NOTICE 2
#define THIRD_NOTICE 5
#define LAST_NOTICE 11
#define BOOT_CONTINUE 0x10
#else
#define FIRST_NOTICE 3
#define SECOND_NOTICE 1
#define THIRD_NOTICE 2
#define LAST_NOTICE 9
#define BOOT_CONTINUE 0x20
#endif

void clear_four_option_pairs(void);
void Boot_DrawNotice(void);
void draw_text_list_fixed_lines(void);
void DataCheck_Reset(void);
void build_update_patch_buffers_once(void);
s32 check_first_pad_ready(Task *t);
s32 pad0_is_dualshock2(void);
s32 SaveScreen_RunF2(Task *t);

s32 flReloadTexture(s32 n, s32 *handles);
char **get_violence_warning_text(void);
s32 measure_text_width(char *text);

/* Draws the notice that is up while the game starts.

   What the player sees: after switching the console on, a few full-screen notices appear one after the other. This
   draws the one that is up now: its picture and, for the violence warning, its lines of text centred on the screen.
   When the game runs it: once a frame (one picture the game draws, 30 a second) from the first start-up step until
   the title screen takes over. Boot_SequenceStep, below, chooses the notice by writing its number to
   gBootNoticeScreen:
     0  nothing
     1  the first notice picture, about 4 seconds (128 frames)
     2  the second notice picture, about 4 seconds
     3  the violence warning: a picture with the warning's text on top
     4  the plain panel behind the memory card check
   In: nothing. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Boot_DrawNotice(void) {
    s32 tex;    /* the notice's picture, as a number the drawing code knows it by (a "texture handle") */
    s32 screen = gBootNoticeScreen[0];
    s32 second; /* which of the two picture shapes to use: 0 for notice 1, 1 for notices 2 and 3 */
    char **line;
    s32 n;
    s32 y;
    s32 step;
    s32 width;
    f32 height;

    /* Notice 0: nothing to draw. */
    if (screen == 0) {
        return;
    }
    /* Notice 4: only the plain panel. */
    if (screen == 4) {
        draw_transition_panel_10();
        return;
    }
    /* Notices 1 to 3: find the picture that was loaded for this notice; the notice's number is also its picture's
       number in the loaded-picture list (rescache_lookup_current). Draw nothing if it is not loaded yet. */
    second = screen >= 2;
    tex = rescache_lookup_current(screen);
    if (tex == 0) {
        return;
    }
    /* Set up the drawing for a flat picture over the whole screen: plain adding blend, fully see-through dots left
       out, smooth scaling, and no writing to the depth buffer (the memory that says what is in front of what). */
    begin_render_pass_once();
    flSetRenderState(RS_BLEND_OP, 0);
    flSetRenderState(RS_ALPHA_TEST, RS_CMP_NOTEQUAL);
    flSetRenderState(RS_ALPHA_REF, 0);
    flSetRenderState(RS_TEX_FILTER, 0);
    flSetRenderState(RS_ZWRITE, 0);
    /* Make sure the picture is in video memory, choose it, and draw it with the usual see-through blend (choices 4
       and 5 of set_blend_mode's two tables). */
    flReloadTexture(1, &tex);
    flSetRenderState(RS_TEXTURE, tex);
    set_blend_mode(4, 5);
    Sprite2D_DrawTexRectScreen(gBootNoticeSprites[second]);
    if (screen == 3) {
        /* The violence warning. Count its lines of text (the list ends with an empty entry). */
        n = 0;
        for (line = get_violence_warning_text(); *line != NULL; line++) {
            n++;
        }
        /* A gap as tall as a line goes between every two lines, so n lines take the room of 2n - 1. */
        n += n - 1;
        /* Letters 32 dots (pixels) square, in the first colour set, at normal brightness. */
        set_font_square_size(32);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        /* Start height: centre the block of text on the 448-dot-tall screen, then half a line lower. */
        y = (448 - n * 32) / 2;
        y += 16;
        line = get_violence_warning_text();
        /* Each line starts 48 dots below the one before. Code note: the step goes through a decimal number, turned
           into a whole one as the program runs, as in the original. */
        height = 48.0f;
        step = height;
        for (; *line != NULL; line++, y += step) {
            /* measure_text_width counts letters; each is 16 dots wide here. Centre the line on the 640-dot-wide
               screen. */
            width = measure_text_width(*line);
            width <<= 4;
            set_active_font_cursor_xy((640 - width) / 2, y);
            draw_text_at_cursor(*line);
        }
    }
}

/* File 2's start-up sequence, one step a frame (30 a second): the pad check, the hard disk check, the memory card
   check, the violence warning, the two notice pictures (128 frames each, about 4 seconds, with a fade out 20 frames,
   about two thirds of a second, before the end), then the front end. Boot_RunStep runs it every frame from power-on
   until the title starts.
   Step map (t->sub): 0 the pad check; 11 waiting for a DualShock 2; 1 the hard disk check; 2 a 20-frame pause; 3 the
   memory card check; 4 a 20-frame pause; 5 the warning; 6 the data check; 7 to 9 the notices; 10 hand over to the
   front end.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Boot_SequenceStep(Task *t) {
    s8 r;

    switch (t->sub) {
    case 0:
        /* Step 0: is a pad ready in the first port? Not a DualShock 2 (-2): wait in step 11 with a text; else start the
           vibration task and the notice drawing. */
        r = (s8)check_first_pad_ready(t);
        if (r != -1) {
            if (r == -2) {
                t->sub = 0xB;
                t->count = 0;
                register_unique_render_callback_up(draw_text_list_fixed_lines);
            } else {
                Tsk_Execute(run_vibration_task, 0xE);
                t->sub++;
                init_transition_frontend();
                clear_four_option_pairs();
                register_unique_render_callback_up(Boot_DrawNotice);
                register_unique_render_callback_up(Backdrop_DrawBarsAndFade);
            }
        }
        break;
    case 1:
        /* Step 1: the hard disk check screen; then fade and show the plain panel. */
        if (run_hdd_check_screen(t) == 0) {
            t->sub++;
            t->count = 0x14;
            AreaFade_Start(8);
            gBootNoticeScreen[0] = 4;
        }
        break;
    case 2:
        /* Step 2: wait 20 frames, then set the memory card screen up. */
        if (t->count != 0) {
            t->count--;
        } else {
            Card_SetUpScreenF2(0, 0);
            t->sub = 3;
        }
        break;
    case 3:
        /* Step 3: the memory card check (SaveScreen_RunF2); then a 20-frame fade. */
        if (SaveScreen_RunF2(t) == 0) {
            t->count = 0x14;
            AreaFade_Start(7);
            t->sub++;
        }
        break;
    case 4:
        /* Step 4: wait the 20 frames of the fade, then go on to the warning. */
        if (t->count != 0) {
            t->count--;
        } else {
            t->sub++;
        }
        break;
    case 5:
        /* Step 5: reset the data check, mark the update buffers as not built yet (D_0024ADC0 = 0) and show the
           violence warning. */
        DataCheck_Reset();
        D_0024ADC0 = 0;
        t->sub++;
        gBootNoticeScreen[0] = 3;
        AreaFade_Start(8);
        break;
    case 6:
        /* Step 6: the data check (func_001DBDC0, which answers 0 when it is done); the warning stays up 128 frames
           (about 4 seconds) after it. */
        if (func_001DBDC0(t) == 0) {
            t->sub++;
        }
        AreaFade_Start(8);
        t->count = 0x80;
        break;
    case 7:
        /* Step 7: the warning's time; then the first notice picture. */
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
        } else {
            t->sub++;
            t->count = 0x80;
            AreaFade_Start(8);
            gBootNoticeScreen[0] = 1;
        }
        break;
    case 8:
        /* Step 8: the first notice's time; then the second. */
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
        } else {
            t->sub++;
            t->count = 0x80;
            AreaFade_Start(8);
            gBootNoticeScreen[0] = 2;
        }
        break;
    case 9:
        /* Step 9: the second notice's time; then nothing. */
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
        } else {
            t->sub++;
            gBootNoticeScreen[0] = 0;
        }
        break;
    case 10:
        /* Step 10: once the update buffers are built (D_0024ADC0 not 0), stop the notice drawing and start the front
           end. */
        if (D_0024ADC0 == 0) {
            build_update_patch_buffers_once();
            return;
        }
        unregister_render_callback(Boot_DrawNotice);
        unregister_render_callback(Backdrop_DrawBarsAndFade);
        start_session_options();
        Fade_ResetAll();
        start_front_end_task();
        remove_resident_callback_slot(0);
        break;
    case 11:
        /* Step 11: wait until the first port holds a DualShock 2 and its confirm button (CTRL_CONFIRM, 0x20) is
           pressed, then go on as step 0 would. */
        if (t->count == 0) {
            if (pad0_is_dualshock2() != 0) {
                t->count = 1;
            }
        } else if (gCtrl[0] & 0x20) {
            Tsk_Execute(run_vibration_task, 0xE);
            t->sub = 1;
            t->count = 0;
            clear_four_option_pairs();
            init_transition_frontend();
            unregister_render_callback(draw_text_list_fixed_lines);
            register_unique_render_callback_up(Boot_DrawNotice);
            register_unique_render_callback_up(Backdrop_DrawBarsAndFade);
        } else if (pad0_is_dualshock2() == 0) {
            t->count = 0;
        }
        break;
    }
    /* While the notices show, build the update buffers (once). */
    if (t->sub >= 7 && t->sub < 10) {
        build_update_patch_buffers_once();
    }
}
