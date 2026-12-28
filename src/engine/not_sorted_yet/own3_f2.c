/* FILE 2 ONLY | engine > not sorted yet > own3_f2.c */
/* More of File 2's own engine functions (no File 1 twin): the save screen's questions and its yes/no line, the
   screen-wide fades and the brightness option, a sound table player and a list of timed messages. The symbol list marks
   the names that are guesses; a function whose role is unknown keeps its address name. The save screen's message
   numbers are those of File 2's save screen text table (get_save_screen_text). Places are in pixels on the 640 by 448
   screen; waits in frames.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/render_state.h"
#include "mcjob.h"
#include "model.h"
#include "options.h"
#include "sprite2d.h"
#include "src/engine/memory_cards/save_work.h"
#include "actor_step.h"
#include "game_setup.h"
#include "gamedecl.h"
#include "engine_memory_cards_decls.h"
#include "engine_not_sorted_yet_decls.h"
#include "engine_sound_decls.h"
#include "engine_types.h"
#include "capcom/draw_helpers.h"
#include "engine_drawing_decls.h"
#include "own3_f2_decls.h"


/* An entry of a sound table: how to play it, and the sound or stream. */
typedef struct {
    s16 kind;
    s16 id;
} SoundTableEntry;

/* A full-screen fade with a float level, as fade.c's LevelFade. */

/* fade.c's FadeArea and AlphaFade: the members used here. */
typedef struct {
    u8 unk0[4];
    s16 x;              /* 0x04 */
    s16 y;
    s16 w;
    s16 h;
} FadeArea;

typedef struct {
    u8 unk0[4];
    s16 active;         /* 0x04 */
    u8 unk6[0xC - 0x6];
    u32 color;          /* 0x0C */
    u8 unk10[4];
    FadeArea *target;   /* 0x14 */
} AlphaFade;

typedef struct F2MenuEntry {
    s32 unk0;
    s32 unk4;
#ifdef VERSION_F2_PAL
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} F2MenuEntry;
#else
    s32 unk8;
    s32 unkC;
} F2MenuEntry;
#endif

typedef struct F2MenuText {
    s32 unk0;
    s32 unk4;
    s32 *unk8;
    F2MenuEntry *unkC;
    s32 unk10;
    s32 unk14;
    char unk18[0x100];
#ifdef VERSION_F2_PAL
    char unk118[0x100];
    char thirdLine[0x100];     /* a third line */
    s32 unk218;
    s32 unk21C;
    s32 unk220;
#else
    char unk118[0x100];
    s32 unk218;
    s32 unk21C;
#endif
} F2MenuText;

extern SoundTableEntry *D_564900[];
extern AlphaFade gAlphaFade;

void f2_func_001AD420(s32 a, s32 b, s32 c);
s32 Sprite2D_DrawRectScreen(Rect2D *r);
void decode_ff_xor_message_string(s32 src, char *dst);

/* Draws the lines of save screen text 0x48 ("saving writes over the scenario's save data") one under the other, 20
   pixels apart, 80 pixels below the save screen's own text. Runs every frame while card_confirm_msg47_with_list asks
   its question offline. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_list_entries_in_column(void) {
    SaveScreenWork *w = gSaveScreenWorkF2;
    s32 x;
    s32 y;
    char **line;

    set_font_square_size(0x14);
    set_active_font_packed_rgba(0x80808080);
    y = w->y + 0x50;
    x = w->x;
    line = get_save_screen_text(0x48);
    while (*line != NULL) {
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(*line);
        y += 0x14;
        line++;
    }
}

/* Stops all sound and the three music streams, then plays what entry b of sound table a says: a sound from sound bank
   12 (a bank is a set of short sounds loaded together; kind 1), a stream (music or speech played straight from the
   disc as it goes; kind 3), or a voice (kinds 4 to 11), first loading the voices of voice file kind - 4 (a member of
   the voice archive) when they are not the ones loaded. A table below 0 only stops the sound. Out: always 0. Name:
   worked out from what it does.
   Runs when the player plays a sound in the shop's sound player (Shop_SoundPlayerStep).
   Games: File 2 only.
   Versions: Japanese. */
s32 play_sound_table_entry(s32 a, s32 b) {
    SoundTableEntry *entry;
    s16 kind;
    u8 cur;

    if (a < 0) {
        flSndAllStop();
        stop_three_stream_channels();
        return 0;
    }
    entry = &D_564900[a][b];
    flSndAllStop();
    stop_three_stream_channels();
    kind = entry->kind;
    /* By the entry's kind: a bank 12 sound, a stream, or a voice. */
    switch (kind) {
    case 1:
        request_bank_twelve_sound_by_event(entry->id);
        break;
    case 3:
        f2_func_001AD420(0, entry->id, 0);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        /* The byte at 0x491341: which member's voices are loaded (0 none), as this code reads it. */
        cur = *(u8 *)0x491341;
        if (cur == 0 || cur != kind - 3) {
            request_voice_member(0, kind - 4);
        }
        f2_func_001AD420(1, entry->id, 5);
        break;
    }
    return 0;
}

/* Points the memory card job at extra file n of its save layout (entry n + 4): its path and size. It also turns on, in
   the job's list of files (its mask: one on/off switch a file), every other extra file, and leaves this one off;
   what the card code does with those marks is not shown here. With clear set, the job's buffer is wiped first. Runs
   before the card writes one of the extra files. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void McAct_PickExtraFile(s32 n, s32 clear) {
    SaveDesc *d;
    s32 idx = n + 4;
    McJob *m = &MemcardWork;
    s32 i;

    d = mc_file_tbl[MemcardWork.layout];
    sprintf(MemcardWork.path, gCardPathFmt, MemcardWork.dir, d->files[idx].name);
    MemcardWork.size = d->files[idx].size;
    MemcardWork.mask = 0;
    for (i = 4; i < SAVE_FILES; i++) {
        if (idx != i) {
            m->mask |= 1 << i;
        }
    }
    if (clear != 0) {
        /* Code note: the cast makes the size load before the buffer, as in the original */
        memset((void *)m->buf, 0, (u32)m->size);
    }
}

/* Draws the full-screen fade (gLevelFade) in its colour, with its level (0.0 to 1.0) as the see-through amount, when it
   is up and not 0. Runs every frame. Developer switch 0x58 turns it off. Name: worked out from what it does. (File 1's
   LevelFade_Draw.)
   Games: File 2 only.
   Versions: Japanese. */
void draw_fade_overlay(void) {
    LevelFade *f = &gLevelFade;
    u32 a;

    if (disabled_feature_query_zero(0x58) == 0 && gLevelFade.wait != 0) {
        a = (u32)(255.0f * f->level);
        if (a != 0) {
            flSetRenderState(RS_ZWRITE, 0);
            flSetRenderState(RS_BLEND_OP, 0);
            flSetRenderState(RS_ALPHA_TEST, 5);
            flSetRenderState(RS_ALPHA_REF, 0);
            f->rect.color = (f->color & 0xFFFFFF) | ((a & 0xFF) << 24);
            set_blend_mode(4, 5);
            Sprite2D_DrawRectScreen(&gLevelFade.rect);
        }
    }
}

/* Draws the brightness option over the whole screen each frame. The level runs around 128 (0x80), the normal
   brightness: 128 draws nothing; above 128 it adds white (strength: level less 128), below it darkens with black
   (strength: 128 less level, times 2). Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_brightness_overlay(void) {
    Rect2D r;
    u32 v = gOptions.brightness;
    s32 c;

    if (v != 0x80) {
        /* Brighter: white, added to the picture. */
        if (v > 0x80) {
            set_blend_mode(4, 1);
            v -= 0x80;
            c = 0xFF;
        } else {
            /* Darker: black over the picture. */
            set_blend_mode(4, 5);
            c = 0;
            v = 0x80 - v;
            v *= 2;
        }
        r.x1 = 640;
        r.y0 = 0;
        r.y1 = 448;
        r.x0 = 0;
        r.color = c | ((c << 8) | ((v << 24) | (c << 16)));
        flSetRenderState(RS_BLEND_OP, 0);
        flSetRenderState(RS_ALPHA_TEST, 5);
        flSetRenderState(RS_ALPHA_REF, 0);
        flSetRenderState(RS_ZWRITE, 0);
        set_blend_mode(4, 5);
        Sprite2D_DrawRectScreen(&r);
    }
}

/* Draws the frame's screen effects each frame. Steps: set the blend setting (set_alpha_render_state_two), let the
   loading screen ask for its next piece (Loading_Request), set the see-through test and blend mode, clear the screen
   to black once, draw the full-screen fade to black when not in a game (gOptions.inGame 0), then the coloured fade
   over its area, or a clear full-screen box when no area fade runs (debug switch 0x58 leaves this last part out).
   Name: worked out from what it does. (File 1's Fade_DrawFullAndArea.)
   Games: File 2 only.
   Versions: Japanese. */
void draw_screen_effects_f2(void) {
    Rect2D r;
    AlphaFade *f = &gAlphaFade;

    D_0024AD78 = 0;
    set_alpha_render_state_two();
    Loading_Request();
    flSetRenderState(RS_BLEND_OP, 0);
    flSetRenderState(RS_ALPHA_TEST, 5);
    flSetRenderState(RS_ALPHA_REF, 0);
    set_blend_mode(4, 5);
    /* Clear the screen to black, once a frame (D_0024AD78 is cleared at the top). */
    if (D_0024AD78 == 0) {
        Render_ApplyState(0x6C, 1);
        Sprite2D_FillScreenRect(0, 0);
        Render_ApplyState(0x6C, 0);
        D_0024AD78 = 1;
    }
    if (gOptions.inGame == 0) {
        draw_fullscreen_fade_rect();
    }
    /* Unless developer switch 0x58 is on: the area fade, or a full-screen box with no colour. */
    if (disabled_feature_query_zero(0x58) == 0) {
        if (f->active == 0) {
            r.x0 = 0;
            r.x1 = 640;
            r.y0 = 0;
            r.y1 = 448;
            r.color = 0;
        } else {
            r.x0 = f->target->x;
            r.y0 = f->target->y;
            r.x1 = r.x0 + f->target->w;
            r.y1 = r.y0 + f->target->h;
            r.color = f->color;
        }
        Sprite2D_DrawRectScreen(&r);
    }
}

/* Draws the save screen's yes/no line, the chosen answer in red: the line's start (one of two short texts, D_00243830
   when the option gOptions.unk3 is 2, else D_00243838; which option that is and what the two texts are is not known
   yet), then YES, "/" and NO (save screen text 1, lines 4 to 6). Runs every frame while a question is up.
   Name: worked out from what it does. (File 1's draw_yes_no_choice.)
   Games: File 2 only.
   Versions: Japanese. */
void draw_save_yes_no_choice(void) {
    SaveScreenWork *w = gSaveScreenWorkF2;
    char **text;

    if (w->yesNo != 0) {
        text = get_save_screen_text(1);
        set_font_square_size(0x14);
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        if (w->mode == 4) {
            draw_save_yes_no_choice_no_shadow(text, w);
            return;
        }
#endif
        if (gOptions.unk3 == 2) {
            draw_text_at_cursor(D_00243830);
        } else {
            draw_text_at_cursor(D_00243838);
        }
        if (w->cursor == 0) {
            set_active_font_packed_rgba(0x80000080);
        } else {
            set_active_font_packed_rgba(0x80808080);
        }
        draw_text_at_cursor(text[4]);
        set_active_font_packed_rgba(0x80808080);
        draw_text_at_cursor(text[6]);
        if (w->cursor == 1) {
            set_active_font_packed_rgba(0x80000080);
        } else {
            set_active_font_packed_rgba(0x80808080);
        }
        draw_text_at_cursor(text[5]);
    }
}

/* Loads the next entry of a timed message list: its start and end frames, and up to two of its message texts (decoded
   from the list's strings). With one text it sits at y 374; with two the second is 24 pixels below. Name: worked out
   from what it does.
   Called while timed texts run, for example a character's spoken line.
   Games: File 2 only.
   Versions: Japanese. */
void load_next_timed_text(F2MenuText *m) {
    s32 n;

    m->unk10 = m->unkC->unk0;
    m->unk14 = m->unkC->unk4;
    m->unk18[0] = 0;
    m->unk118[0] = 0;
#ifdef VERSION_F2_PAL
    m->thirdLine[0] = 0;
#endif
    n = 0;
    if (m->unkC->unk8 != -1) {
        decode_ff_xor_message_string(m->unk8[m->unkC->unk8], m->unk18);
        n++;
    }
#ifdef VERSION_F2_PAL
    if (m->unkC->unkA != -1) {
        decode_ff_xor_message_string(m->unk8[m->unkC->unkA], m->unk118);
        n++;
    }
    if (m->unkC->unkC != -1) {
        decode_ff_xor_message_string(m->unk8[m->unkC->unkC], m->thirdLine);
        n++;
    }
#else
    if (m->unkC->unkC != -1) {
        decode_ff_xor_message_string(m->unk8[m->unkC->unkC], m->unk118);
        n++;
    }
#endif
    m->unkC++;
    /* Where the lines go: none, one at y 374, or two (the second 24 pixels lower). */
    switch (n) {
    case 0:
#ifdef VERSION_F2_PAL
        m->unk220 = 0;
#endif
        m->unk21C = 0;
        m->unk218 = 0;
        break;
    case 1:
        m->unk218 = 0x176;
        m->unk21C = 0;
#ifdef VERSION_F2_PAL
        m->unk220 = 0;
#endif
        break;
    case 2:
        m->unk218 = 0x176;
        m->unk21C = m->unk218 + 0x18;
#ifdef VERSION_F2_PAL
        m->unk220 = 0;
        break;
    case 3:
        m->unk218 = 0x16A;
        m->unk21C = m->unk218 + 0x18;
        m->unk220 = m->unk21C + 0x18;
#endif
        break;
    }
}

extern F2MenuText D_003160B0;
void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 c, s32 d, void *s);

/* Runs the timed message list one frame: waits for the entry's start frame, shows its lines until its end frame, then
   loads the next one; an entry below 0 ends the list. Runs every frame while a timed message list plays. Name: worked
   out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void TimedText_Update(void) {
    F2MenuText *m = &D_003160B0;

    switch (m->unk0) {
    case 0:
        /* Step 0: no list running. */
        break;
    case 1:
        /* Step 1: wait for the entry's start frame; then it runs on into step 2. */
    wait:
        if (m->unk4 < m->unk10) {
            break;
        }
        m->unk0++;
    case 2:
        /* Step 2: at the end frame, load the next entry (or stop); until then show the lines. */
        if (m->unk4 >= m->unk14) {
            if (m->unkC->unk0 < 0) {
                m->unk0 = 0;
                break;
            }
            load_next_timed_text(m);
            m->unk0 = 1;
            goto wait;
        }
        if (m->unk18[0] != 0 && m->unk218 != 0) {
            create_text_message_unless_suppressed(1, 0, m->unk218, 1, 0x18, m->unk18);
        }
        if (m->unk118[0] != 0 && m->unk21C != 0) {
            create_text_message_unless_suppressed(1, 0, m->unk21C, 1, 0x18, m->unk118);
        }
#ifdef VERSION_F2_PAL
        if (m->thirdLine[0] != 0 && m->unk220 != 0) {
            create_text_message_unless_suppressed(1, 0, m->unk220, 1, 0x18, m->thirdLine);
        }
#endif
        break;
    }
    /* While a list runs, count the frames. */
    if (m->unk0 != 0) {
        m->unk4++;
    }
}

/* The save screen's question "quit without saving the main data?" (text 0x37, or 0x35 "quit the game without saving" in
   a game). Runs every frame while it is up. The cursor starts on NO; left and right move it (5 frames apart). Confirm
   on NO goes back to the save screen (Card_SetUpScreenF2, kind 1: save); on YES it answers 0 (quit unsaved). Out: 0 for
   YES, else 1. Name: worked out from what it does. (File 1's SaveScreen_AskQuitUnsaved.)
   Games: File 2 only.
   Versions: Japanese. */
s32 card_confirm_msg37(SaveScreenWork *w) {
    u16 pressed;

    switch (w->step) {
    case 0:
        /* Step 0: put the question up, cursor on NO. Runs on into step 1. */
        if (gOptions.inGame == 0) {
            w->msg = 0x37;
        } else {
            w->msg = 0x35;
        }
        w->yesNo = 1;
        w->cursor = 1;
        w->wait = 5;
        w->step++;
        /* fallthrough */
    case 1:
        /* Step 1: confirm takes the answer; left (4) and right (8) move the cursor. */
        pressed = w->pressed;
        if (pressed & PAD_OK) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 1) {
                Card_SetUpScreenF2(w->mode, 1);
                return 1;
            }
            return 0;
        }
        if (w->wait != 0) {
            w->wait--;
        } else if (((pressed & 8) && w->cursor == 0) || ((pressed & 4) && w->cursor == 1)) {
            Sound_PlayCursor();
            w->cursor ^= 1;
            w->wait = 5;
        }
    }
    return 1;
}

/* The same question as card_confirm_msg37 (save screen state 8), for state 12: the one the save screens move to after
   a save is written over (SaveScreen_Rewrite) while the work's switch wide is on (not identified yet). The same
   code. Out: 0 for YES, else 1.
   Name: worked out from what it does.
   Runs every frame while the question is up.
   Games: File 2 only.
   Versions: Japanese. */
s32 card_confirm_msg37_twin(SaveScreenWork *w) {
    u16 pressed;

    switch (w->step) {
    case 0:
        if (gOptions.inGame == 0) {
            w->msg = 0x37;
        } else {
            w->msg = 0x35;
        }
        w->yesNo = 1;
        w->cursor = 1;
        w->wait = 5;
        w->step++;
        /* fallthrough */
    case 1:
        pressed = w->pressed;
        if (pressed & 0x20) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 1) {
                Card_SetUpScreenF2(w->mode, 1);
                return 1;
            }
            return 0;
        }
        if (w->wait != 0) {
            w->wait--;
        } else if (((pressed & 8) && w->cursor == 0) || ((pressed & 4) && w->cursor == 1)) {
            Sound_PlayCursor();
            w->cursor ^= 1;
            w->wait = 5;
        }
    }
    return 1;
}

/* The save screen's question "quit without loading the main data?" (text 0x38). The cursor starts on NO. Confirm on NO
   goes back to the load screen (Card_SetUpScreenF2, kind 2: load); on YES it answers 0 (quit without loading). Out: 0
   for YES, else 1. Name: worked out from what it does. (File 1's SaveScreen_AskQuitUnloaded.)
   Runs every frame while the question is up.
   Games: File 2 only.
   Versions: Japanese. */
s32 card_confirm_msg38(SaveScreenWork *w) {
    u16 pressed;

    switch (w->step) {
    case 0:
        /* Step 0: put the question up, cursor on NO. Runs on into step 1. */
        w->msg = 0x38;
        w->yesNo = 1;
        w->cursor = 1;
        w->wait = 5;
        w->step++;
        /* fallthrough */
    case 1:
        /* Step 1: confirm takes the answer; left (4) and right (8) move the cursor. */
        pressed = w->pressed;
        if (pressed & PAD_OK) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 1) {
                Card_SetUpScreenF2(w->mode, 2);
                return 1;
            }
            return 0;
        }
        if (w->wait != 0) {
            w->wait--;
        } else if (((pressed & 8) && w->cursor == 0) || ((pressed & 4) && w->cursor == 1)) {
            Sound_PlayCursor();
            w->cursor ^= 1;
            w->wait = 5;
        }
    }
    return 1;
}

/* The same question as card_confirm_msg38 (save screen state 9), for state 13: the one the save screens move to after
   a save's unlocks are loaded (SaveScreen_LoadFlags) while the work's switch wide is on (not identified yet). The
   same code. Out: 0 for YES, else 1.
   Name: worked out from what it does.
   Runs every frame while the question is up.
   Games: File 2 only.
   Versions: Japanese. */
s32 card_confirm_msg38_twin(SaveScreenWork *w) {
    u16 pressed;

    switch (w->step) {
    case 0:
        w->msg = 0x38;
        w->yesNo = 1;
        w->cursor = 1;
        w->wait = 5;
        w->step++;
        /* fallthrough */
    case 1:
        pressed = w->pressed;
        if (pressed & 0x20) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 1) {
                Card_SetUpScreenF2(w->mode, 2);
                return 1;
            }
            return 0;
        }
        if (w->wait != 0) {
            w->wait--;
        } else if (((pressed & 8) && w->cursor == 0) || ((pressed & 4) && w->cursor == 1)) {
            Sound_PlayCursor();
            w->cursor ^= 1;
            w->wait = 5;
        }
    }
    return 1;
}

/* The question "save your play so far?" (text 0x47), with text 0x48's warning below it when offline. Runs every frame
   while it is up. The cursor starts on NO. Confirm on YES opens the save screen (Card_SetUpScreenF2, kind 1); on NO it
   answers 0. Out: 0 for NO, else 1. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 card_confirm_msg47_with_list(SaveScreenWork *w) {
    u16 pressed;

    switch (w->step) {
    case 0:
        /* Step 0: put the question up, cursor on NO, and the warning when offline. Runs on into step 1. */
        w->msg = 0x47;
        w->yesNo = 1;
        w->cursor = 1;
        w->wait = 5;
        if (get_session_mode_byte() == 0) {
            register_unique_render_callback_up(draw_list_entries_in_column);
        }
        w->step++;
        /* fallthrough */
    case 1:
        /* Step 1: confirm takes the answer (and takes the warning down); left (4) and right (8) move the cursor. */
        pressed = w->pressed;
        if (pressed & PAD_OK) {
            w->msg = 0;
            request_card_confirm_sound();
            if (get_session_mode_byte() == 0) {
                unregister_render_callback(draw_list_entries_in_column);
            }
            w->yesNo = 0;
            if (w->cursor == 0) {
                Card_SetUpScreenF2(w->mode, 1);
                return 1;
            }
            return 0;
        }
        if (w->wait != 0) {
            w->wait--;
        } else if (((pressed & 8) && w->cursor == 0) || ((pressed & 4) && w->cursor == 1)) {
            Sound_PlayCursor();
            w->cursor ^= 1;
            w->wait = 5;
        }
    }
    return 1;
}
