// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | menus > title screen > title_f2.c */
/* DEMO.BIN, File 2: its own title screen functions that compile from the C of File 1's in
   src/menus/title_screen/title.c,
   renamed and pointed at File 2's own callees. The declarations and notes below are that file's. */
#include "common.h"
#include "demoui.h"
#include "gamedecl.h"
#include "engine_sound_decls.h"
#include "engine_starting_up_decls.h"
#include "engine_maths_decls.h"
#include "menus_title_screen_f2_decls.h"
#include "title_f2_decls.h"
#include "shared_decls.h"

/* File 2's Menu_StartMovieIfEnabled: starts the main menu's background movie loop (Movie_StartOptionsLoop), unless
   movies are switched off (developer switch 0xE).
   Runs when the main menu opens.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Menu_StartMovieIfEnabledF2(void) {
    if (disabled_feature_query_zero(0xE) == 0) {
        Movie_StartOptionsLoop();
    }
}

/* Opens File 2's select screen (scenario, character and difficulty choices) when the player starts a game from the
   main menu (run_single_player_entry). Its step 0 clears the jobs the game runs each frame and gets the screen ready
   (func_00551840: its working memory and pictures); step 1 runs it every frame (run_select_state_machineF2). The same
   shape as File 1's load_then_run_select_screen.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Title_RunSelectTask(TitleWork *w) {
    switch (w->step) {
    case 0:
        clear_frame_callbacks();
        func_00551840(w);
        w->step++;
        break;
    case 1:
        run_select_state_machineF2(w);
        break;
    }
}

/* Opens File 2's memory card load screen from the single player menu (run_single_player_entry, choice 1): the
   player sees the card screen and loads a saved game. Step 0 clears the jobs the game runs each frame and gets the
   screen's memory ready (Title_ClearScreenWork); step 1 runs the card screen every frame (func_0055BC70).
   Games: File 2 only.
   Versions: Japanese. */
void func_00550C90(TitleWork *w) {
    switch (w->step) {
    case 0:
        clear_frame_callbacks();
        Title_ClearScreenWork(w);
        w->step++;
        break;
    case 1:
        func_0055BC70(w);
        break;
    }
}

/* The select screen, every frame: reads the pad, goes back to the title after 9000 idle frames (5 minutes at 30 a
   second), runs the step the
   screen is on (set-up, the scenario, character, partner, mode and difficulty steps, leaving) and restarts the
   background movie when it has run its length.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void run_select_state_machineF2(TitleWork *w) {
    SelectWork *s = *(SelectWork **)&D_0024B080;    /* the select screen's working memory */

    s->held = gMenuPadHeld[0];
    s->pressed = gMenuPad.pressed;
    s->nav = (u16)gMenuPadRepeat[0] | s->pressed;
    /* On the select steps, count frames without a button; 9000 of them (5 minutes) leave for the title. */
    if (s->state >= 8 && s->state < 16) {
        s->idle++;
        if (s->held != 0) {
            s->idle = 0;
        }
        if (s->idle >= 9000) {
            request_bank_twelve_sound_by_event(1);
            s->state = 20;
            s->sel = 0;
            s->sub = 0;
#ifdef VERSION_F2_PAL
            clear_frame_callbacks();
#endif
        }
    }
    switch (s->state) {
    case 0:
        /* State 0: start up; a game just loaded from the card keeps its flags. */
        Frame_RunSystemFrames(3);
        Fade_ResetAll();
        if (D_00306659[0] == 3) {
            D_00306659[0] = 0;
            if (!(gBootInfo.flags & 1)) {
                gSaveJustLoaded[0] = 0;
                gBootInfo.resume = 0;
            }
            s->state = 6;
        } else if (gBootInfo.flags & 1) {
            s->state = 6;
        } else {
            gSaveJustLoaded[0] = 0;
            AreaFade_Start(10);
            s->timer = 10;
            s->state++;
        }
        break;
    case 1:
        /* States 1 to 4 (File 1's memory card states, not used here): fade out and go on to state 5. */
    case 2:
    case 3:
    case 4:
        s->state = 5;
        s->sel = 0;
        AreaFade_Start(9);
        s->timer = 10;
        break;
    case 5:
        /* State 5: after the fade, state 6. */
        if (--s->timer == 0) {
            s->state = 6;
        }
        break;
    case 6:
        /* State 6: build the lists, put back the cursor and flags. */
        build_select_listsF2(w);
        gBootInfoTitleCursor[0] = s->titleCursor;
        gBootInfo.flags = s->bootFlags;
        load_event_list_to_addr(gOptionsWorkMemory[0] + 0x33F000);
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
        /* State 7: wait for the movie (or the timer), then on to the select steps. */
        s->timer--;
        if (Movie_GetState() == 2 || s->timer <= 0) {
            s->timer = 0;
            s->state++;
            request_stream_or_prior_transition(0, 0, 0);
        }
        AreaFade_Start(8);
        break;
    case 8:
        /* States 8 to 15: the scenario, character, partner, mode list, difficulty and the last select steps. */
        run_scenario_stepF2(w, s);
        break;
    case 9:
        run_character_stepF2(w, s);
        break;
    case 10:
        run_partner_stepF2(w, s);
        break;
    case 11:
        step_main_menu_list((ModeListTask *)w, (ModeListWork *)s);
        break;
    case 12:
        func_00558430((ModeListTask *)w, (ModeListWork *)s);
        break;
    case 13:
        func_00558970((ModeListTask *)w, (ModeListWork *)s);
        break;
    case 15:
        run_select_step_15F2(w, s);
        break;
    case 20:
        /* States 20 to 22: fade the sound and screen out, close the movie, back to the main menu. */
        s->state++;
        s->timer2 = 0x14;
        configure_stream_channel_level_ramp(0, 0, 0x14);
        AreaFade_Start(7);
        break;
    case 21:
        Movie_Destroy();
        s->timer2 = 10;
        s->state++;
        break;
    case 22:
        if (--s->timer2 == 0) {
            SelectScreen_Leave(w);
            return_to_main_menu(w);
            return;
        }
        return;
    }
    /* The background movie: after 0x1A5E0 frames (108,000: an hour at 30 a second) close it and start it again 10
       frames later. */
    if (w->launch != 1 && s->state >= 8 && s->state < 16 && s->moviePlaying != 0) {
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
}

/* Where the 0x23 shown entries go: x, y, width and height. */
s16 gWheelX[35] = {
    112, 392, 554, 716, 800, 800, 800, 800, 800, 800, 800, 800,
    800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800,
    800, 800, 800, 800, 800, 800, 800, 800, 800, -220, -66,
};
s16 gWheelY[35] = {
    80, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
    156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
    156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
};
s16 gWheelWidth[35] = {
    256, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
    154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
    154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
};
s16 gWheelHeight[35] = {
    192, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
    116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
    116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
};

static void Wheel_Layout(SelectWork *w);
/* Select step 8: choose a scenario on the wheel. File 2's twin of run_scenario_step: it draws through a render
   callback (draw_scenario_stepF2) instead of after each step, and its item list has a second page (step 6) for the
   scenarios Scenario_IsSpecial does not refuse.
   Runs every frame of File 2's scenario step.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void run_scenario_stepF2(TitleWork *w, SelectWork *s) {
    s32 i;
    s32 k;
    s32 v;
    UiElem *e;
    s32 *p;

    switch (s->sel) {
    case 0:
        /* Step 0: start the wheel at s->cur, show the scenario pictures, hide the list, fade in. */
        for (i = 0; i < 35; i++) {
            s->order[i] = i;
            s->nextOrder[i] = i;
        }
        for (i = 0; i < s->cur; i++) {
            for (k = 0; k < 35; k++) {
                p = &s->order[k];
                v = *p - 1;
                if (v < 0) {
                    v += 35;
                }
                *p = v;
                s->nextOrder[k] = v;
            }
        }
        Wheel_Layout(s);
        for (e = &s->elems[35], i = 35; i < 62; i++, e++) {
            e->visible = 1;
        }
        for (e = &s->elems[62], i = 62; i < 83; i++, e++) {
            e->visible = 0;
        }
        s->elems[99].visible = 0;
        s->elems[36].visible = 0;
        s->elems[37].visible = 0;
        s->unk24 = 0;
        s->sel++;
        s->timer2 = 0x14;
        AreaFade_Start(8);
        flush_dma_and_frames();
        register_unique_render_callback_up(draw_scenario_stepF2);
        break;
    case 1:
        /* Step 1: wait out the fade-in (timer2, 20 frames, set by step 0, or 8 after a turn), then read the buttons:
           triangle (0x200) opens the event list (not on the first entry), cancel (0x10) leaves, confirm (0x20) goes
           on, right and left turn the wheel; the arrows hide at its ends. */
        if (s->timer2 != 0) {
            s->timer2--;
        } else if ((s->pressed & PAD_THIRD) && s->cur != 0) {
            s->sel = 3;
            setup_rank_elements(s);
            request_bank_twelve_sound_by_event(2);
            break;
        } else if (s->pressed & PAD_BACK) {
            hide_scenario_wheel_arrows(s);
            request_bank_twelve_sound_by_event(1);
            s->unk24 = 1;
            s->sel = 4;
            s->timer2 = 0x14;
            AreaFade_Start(7);
            configure_stream_channel_level_ramp(0, 0, 0x14);
            break;
        } else if (s->pressed & PAD_OK) {
            hide_scenario_wheel_arrows(s);
            request_bank_twelve_sound_by_event(7);
            s->sel = 4;
            s->timer2 = 0x14;
            AreaFade_Start(7);
            break;
        } else if ((s->nav & 8) && s->cur != s->files - 1) {
            s->sub = 0;
            goto turn;
        } else if ((s->nav & 4) && s->cur != 0) {
            s->sub = 1;
            goto turn;
        }
        ScenarioWheel_FadeArrowF2(&s->elems[36], 0x24);
        ScenarioWheel_FadeArrowF2(&s->elems[37], 0x25);
        s->elems[36].visible = 1;
        s->elems[37].visible = 1;
        if (s->cur == 0) {
            s->elems[36].visible = 0;
        }
        if (s->cur == s->files - 1) {
            s->elems[37].visible = 0;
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
            for (i = 0; i < 35; i++) {
                s->order[i] = s->nextOrder[i];
            }
            Wheel_Layout(s);
            s->sel--;
        }
        break;
    case 3:
        /* Step 3: the event list: button 0x200 opens the second list (step 6; not for a special scenario), cancel goes
           back to the wheel, up and down scroll it, 12 lines at a time on screen. */
        v = func_0034B0C0(s->file[s->cur]);     /* the file's scenario number */
        if ((s->pressed & PAD_THIRD) && s->cur != 0 && Scenario_IsSpecial(v) == 0) {
            s->sel = 6;
            s->extraScroll = 0;
            Select_HideElem89(s);
            request_bank_twelve_sound_by_event(2);
        } else if (s->pressed & PAD_BACK) {
            s->sel = 1;
            Wheel_ShowEntries(s);
            request_bank_twelve_sound_by_event(1);
        } else if (s->nav & 1) {
            if (s->scroll > 0) {
                s->scroll--;
                request_bank_twelve_sound_by_event(2);
            }
        } else if (s->nav & 2) {
            if (s->scroll + 12 < s->itemCount[s->file[s->cur]]) {
                s->scroll++;
                request_bank_twelve_sound_by_event(2);
            }
        }
        break;
    case 4:
        /* Step 4: after the fade, close the movie when leaving. */
        if (--s->timer2 == 0) {
            v = 1;
            if (s->unk24 == v) {
                if (disabled_feature_query_zero(0xE) != 0) {
                    s->timer2 = 1;
                } else {
                    Movie_Destroy();
                    s->timer2 = 10;
                }
            } else {
                s->timer2 = v;
            }
            s->sel++;
            return;
        }
        break;
    case 5:
        /* Step 5: leave for the main menu, or keep the chosen scenario and go to the character step. */
        if (--s->timer2 == 0) {
            unregister_render_callback(draw_scenario_stepF2);
            if (s->unk24 == 1) {
                Title_LeaveSelectScreen(w);
                Fade_ResetAll();
                return_to_main_menu(w);
            } else {
                gBootInfo.file = s->file[s->cur];
                gBootInfo.scenario = func_0034B0C0(gBootInfo.file);
                func_00552B70(s);
            }
        }
        return;
    case 6:
        /* Step 6: the second list, as step 3 (button 0x200 goes back to the first list). */
        if ((s->pressed & PAD_THIRD) && s->cur != 0) {
            s->sel = 3;
            Select_ShowElem89(s);
            request_bank_twelve_sound_by_event(2);
        } else if (s->pressed & PAD_BACK) {
            s->sel = 1;
            Wheel_ShowEntries(s);
            request_bank_twelve_sound_by_event(1);
        } else if (s->nav & 1) {
            if (s->extraScroll > 0) {
                s->extraScroll--;
                request_bank_twelve_sound_by_event(2);
            }
        } else if (s->nav & 2) {
            if (s->extraScroll + 12 < s->extraItemCount[s->file[s->cur]]) {
                s->extraScroll++;
                request_bank_twelve_sound_by_event(2);
            }
        }
        break;
    }
    return;
turn:
    hide_scenario_wheel_arrows(s);
    request_bank_twelve_sound_by_event(6);
    s->timer2 = 8;
    start_scenario_wheel_turn(s, s->sub);
    s->sel = 2;
}

/* Lays the scenario wheel's 35 entries out from the picked one (w->cur), each in its place from the gWheelX, gWheelY,
   gWheelWidth and gWheelHeight tables: an entry wholly off the 640-dot-wide screen is hidden, the picked one is full
   bright (0xFFFFFFFF) and the others half (0xFF808080). The entry before the picked one shows too when it reaches onto
   the screen. An entry not in use stops the layout: k does not move on, so the rest of the 35 rounds test that same
   entry again and place nothing more. It runs when the wheel opens, after each turn, and when the player comes back
   from the event list (Wheel_ShowEntries).
   Name: worked out from what it does.
   Code note: static (private to this file), as the original's calls need.
   Games: File 2 only.
   Versions: Japanese. */
static void Wheel_Layout(SelectWork *w) {
    UiElem *e;
    s32 i;
    s32 k;
    s16 *x;
    s16 *y;
    s16 *wd;
    s16 *ht;

    k = w->cur;
    x = gWheelX;
    y = gWheelY;
    wd = gWheelWidth;
    ht = gWheelHeight;
    /* Each used entry from the picked one round the ring, in its place. */
    for (i = 0; i < 35; i++) {
        e = &w->elems[k];
        if (e->used != 0) {
            e->visible = 1;
            e->bx = *x++;
            e->by = *y++;
            e->bw = *wd++;
            e->bh = *ht++;
            if (e->bx < 0) {
                if (e->bx + e->bw <= 0) {
                    e->visible = 0;
                }
            } else if (e->bx >= 0x280) {
                e->visible = 0;
            }
            if (k == w->cur) {
                e->color = -1;
            } else {
                e->color = 0xFF808080;
            }
            k++;
            if (k == 0x23) {
                k = 0;
            }
        }
    }
    /* The entry before the picked one, when it shows. */
    k = w->cur - 1;
    if (k >= 0) {
        e = &w->elems[k];
        if (e->bx + e->bw > 0 && e->used == 1) {
            e->visible = 1;
            e->color = 0xFF808080;
        }
    }
}

/* Fades element 0x24 or 0x25 (the scenario wheel's arrows) in, holds it and fades it out again, over and over: the
   alpha (see-through amount, 0 to 255) follows a smooth wave: each frame moves it 1/64 of a full wave (0x400 of
   0x10000), so 16 frames in, 16 held, 16 out (about half a second each at 30 a second). It runs every frame for each
   wheel element; other elements are left alone. File 2's twin of ScenarioWheel_FadeArrow.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void ScenarioWheel_FadeArrowF2(UiElem *e, s32 n) {
    if (n == 0x24 || n == 0x25) {
        switch (e->anim) {
        case 0:
            /* Start: shown, fully clear. */
            e->visible = 1;
            e->alpha = 0;
            e->phase = 0;
            e->anim++;
            break;
        case 1:
            /* Fade in. */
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
            /* Hold 16 frames. */
            if (--e->timer == 0) {
                e->anim++;
            }
            break;
        case 3:
            /* Fade out, then in again. */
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

/* Lays the wheel out, then sets which elements show. The code's later loops overwrite its first ones, so the end is the
   same whatever w->files holds: element 35 and 38 to 61 shown; 36 and 37 (the two arrows, which fade in by themselves)
   and 62 to 99 hidden. Its only callers (run_scenario_stepF2's steps 3 and 6) run when the player closes the event
   list and goes back to the wheel; the opening step uses Wheel_Layout itself.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Wheel_ShowEntries(SelectWork *w) {
    s32 i;
    UiElem *e;

    Wheel_Layout(w);
    e = &w->elems[36];
    for (i = 0; i < w->files; i++, e++) {
        e->visible = 1;
    }
    for (; i < 35; i++, e++) {
        e->visible = 0;
    }
    for (; i < 59; i++, e++) {
        e->visible = 1;
    }
    e = &w->elems[62];
    for (i = 62; i < 99; i++, e++) {
        e->visible = 0;
    }
    w->elems[99].visible = 0;
    e = &w->elems[35];
    for (i = 35; i < 62; i++, e++) {
        e->visible = 1;
    }
    w->elems[36].visible = 0;
    w->elems[37].visible = 0;
}

/* Fades element 24 or 25 (0x18, 0x19: the character wheel's arrows) in, holds it and fades it out again, over and
   over, as ScenarioWheel_FadeArrowF2 does (16 frames in, 16 held, 16 out: about half a second each). It runs every
   frame for each wheel element on the character, partner and step-15 choices. File 2's twin of CharWheel_FadeArrow
   (whose elements are 23 and 24 in File 1).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CharWheel_FadeArrowF2(UiElem *e, s32 n) {
    if (n == 0x18 || n == 0x19) {
        switch (e->anim) {
        case 0:
            /* Start: shown, fully clear. */
            e->visible = 1;
            e->alpha = 0;
            e->phase = 0;
            e->anim++;
            break;
        case 1:
            /* Fade in. */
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
            /* Hold 16 frames. */
            if (--e->timer == 0) {
                e->anim++;
            }
            break;
        case 3:
            /* Fade out, then in again. */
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

/* Moves cursor cur back by step when up is pressed (value 1 in pad) and forward on down (2), within 0 to n - 1, and
   sounds when it moved; the same code as File 1's Title_MoveListCursor.
   Called every frame by the options screens' lists.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Title_MoveListCursorF2(u16 pad, s32 cur, s32 n, s32 step) {
    s32 old = cur;

    if ((pad & 1) && cur - step >= 0) {
        cur -= step;
    }
    if ((pad & 2) && cur + step < n) {
        cur += step;
    }
    if (cur != old) {
        request_bank_twelve_sound_by_event(2);
    }
    return cur;
}

/* Moves cursor cur back by step when left is pressed (value 4 in pad) and forward on right (8), within 0 to n - 1,
   and sounds when it moved. File 1
   has no such function (its Title_MoveListCursorWrap wraps round at the ends).
   Called every frame by the options screens' left-and-right settings.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Cursor_MoveClamped(u16 pad, s32 cur, s32 n, s32 step) {
    s32 old = cur;

    if ((pad & 4) && cur - step >= 0) {
        cur -= step;
    }
    if ((pad & 8) && cur + step < n) {
        cur += step;
    }
    if (cur != old) {
        request_bank_twelve_sound_by_event(2);
    }
    return cur;
}
