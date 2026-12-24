/* FILE 2 ONLY | engine > starting up > boot_f2.c */
/* The main program, File 2: the boot sequence's step. File 1's run_boot_sequence (boottask.c) has other states; File 2
   first asks check_first_pad_ready for the first screen and waits in state 11 when no DualShock 2 is in the first port.
   File 2's run_boot_step reaches this through Boot_RunStep (not_sorted_yet/stubs_f2.c). */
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

/* Boot_DrawNotice: draws the notice that is up while the game starts.

   What the player sees: after switching the console on, a few full-screen notices appear one after the other. This
   draws the one that is up now: its picture and, for the violence warning, its lines of text centred on the screen.
   When the game runs it: once a frame (one picture the game draws, 60 a second) from the first start-up step until
   the title screen takes over. Boot_SequenceStep, below, chooses the notice by writing its number to
   gBootNoticeScreen:
     0  nothing
     1  the first notice picture, about 2 seconds
     2  the second notice picture, about 2 seconds
     3  the violence warning: a picture with the warning's text on top
     4  the plain panel behind the memory card check
   In: nothing. Out: nothing.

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
    /* Notices 1 to 3: find the picture that was loaded for this notice. Draw nothing if it is not loaded yet. */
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
    /* Make sure the picture is in video memory, choose it, and draw it with the usual see-through blend. */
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
        /* Each line starts 48 dots below the one before.
           match: the line step goes through a float, converted at run time as in the original. */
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

/* Steps the boot sequence through its screens and fades.
   File 2 only. */
void Boot_SequenceStep(Task *t) {
    s8 r;

    switch (t->sub) {
    case 0:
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
        if (run_hdd_check_screen(t) == 0) {
            t->sub++;
            t->count = 0x14;
            AreaFade_Start(8);
            gBootNoticeScreen[0] = 4;
        }
        break;
    case 2:
        if (t->count != 0) {
            t->count--;
        } else {
            Card_SetUpScreenF2(0, 0);
            t->sub = 3;
        }
        break;
    case 3:
        if (SaveScreen_RunF2(t) == 0) {
            t->count = 0x14;
            AreaFade_Start(7);
            t->sub++;
        }
        break;
    case 4:
        if (t->count != 0) {
            t->count--;
        } else {
            t->sub++;
        }
        break;
    case 5:
        DataCheck_Reset();
        D_0024ADC0 = 0;
        t->sub++;
        gBootNoticeScreen[0] = 3;
        AreaFade_Start(8);
        break;
    case 6:
        if (func_001DBDC0(t) == 0) {
            t->sub++;
        }
        AreaFade_Start(8);
        t->count = 0x80;
        break;
    case 7:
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
    if (t->sub >= 7 && t->sub < 10) {
        build_update_patch_buffers_once();
    }
}
