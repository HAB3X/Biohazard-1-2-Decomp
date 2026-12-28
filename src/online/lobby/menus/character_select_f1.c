// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 JP/US ONLY | online > lobby > menus > character_select_f1.c */
/* NETWK.BIN, File 1: the lobby's character screen, a smaller copy of the select screen's character step (title.c's
   run_character_step and draw_character_step), built with the select screen's compiler (3.0b38 at -O3).
   CharSelect_RunChoice is its step function: it sets the screen up, turns the carousel of eight characters, lets the
   player pick a costume, and on confirm keeps the choice in the boot information. CharSelect_Draw draws it.
   The helpers the step calls are static: the compiler then knows which registers they leave alone, and the
   original's calls rely on that. Places are in pixels on the 640-wide screen; waits are in frames.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release (it has no online play). */
#include "common.h"
#include "capcom/render_state.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "engine_maths_decls.h"
#include "online_lobby_menus_decls.h"
#include "online_lobby_types.h"
#include "shared_decls.h"
#include "end_of_netwk_short_externs.h"
#include "syssave.h"

/* Sets up picture n of the character screen when it opens: the eight marks (0 to 7) hidden at one place, the eight
   character pictures (9 to 16) shown at their slots, the two arrows (23 and 24) given their size (30 by 30 pixels), and
   the frame pictures shown.
   Runs when the character screen opens.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
static void init_sprite_layout(UiElem *e, s32 n) {
    switch (n) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        e->visible = 0;
        e->bx = D_005ED2C8[0];
        e->by = D_005ED2CA[0];
        break;
    case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
        n -= 9;
        e->visible = 1;
        e->bx = ((s16 *)D_005ED2C0)[n * 2];
        e->by = D_005ED2C2[n * 2];
        break;
    case 18:
        e->visible = 1;
        break;
    case 23: case 24:
        e->bw = 0x1E;
        e->bh = 0x1E;
        break;
    case 19: case 20: case 21: case 22:
    case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 34: case 35: case 36:
    case 37: case 38: case 39: case 40: case 41: case 42: case 43: case 44: case 45: case 46: case 47: case 48:
    case 49: case 50: case 51: case 52: case 53: case 54: case 55: case 56: case 57: case 58: case 59:
        e->visible = 1;
        break;
    default:
        e->visible = 0;
        break;
    }
}

/* Gives the eight character pictures their faces: each takes its texture place (u, v) from the characters in turn,
   starting two before the chosen one, up to the first empty entry; picture i goes in slot i. Runs once when the screen
   opens. Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
static void CharSelect_SetPortraits(NetSelectWork *w) {
    UiElem *p;
    UiDef *c;
    s32 i;
    s32 k;
    s32 n;

    p = &w->elem[9];
    k = (w->cursor - 2) & 7;
    for (i = 9; i < 17; i++) {
        /* D_005ECDD0: the table of the carousel's pictures (each one's page and its place in the picture). */
        c = &D_005ECDD0[k + 9];
        if (c->page == 0xFF) {
            break;
        }
        k = (k + 1) & 7;
        p->u0 = c->u0;
        p->v0 = c->v0;
        n = i - 9;
        /* Code note: the slot number is worked out twice, once to pick the place and once as the value stored, as
           the original does. */
        w->order[n] = i - 9;
        p++;
    }
    w->elem[18].page = D_005ECF38[0].page;
}

/* The carousel's turn (part of the screen's work): the eight character pictures' places and speeds. */
typedef struct {
    u8 unk0[0x16];
    s8 back;                        /* 0x16: sliding backwards */
    u8 wrap;                        /* 0x17: a slot goes round the end */
    u8 unk18[0x736 - 0x18];
    s16 unk736;                     /* 0x736 */
    u8 unk738[0x77E - 0x738];
    s16 unk77E;                     /* 0x77E */
    u8 unk780[0x22A4 - 0x780];
    s32 order[9];                   /* 0x22A4: each picture's slot */
    f32 from[9];                    /* 0x22C8 */
    f32 to[9];                      /* 0x22EC */
    s32 unk2310[9];                 /* 0x2310 */
    s32 unk2334[9];                 /* 0x2334 */
    f32 speed[9];                   /* 0x2358 */
} NetSlideWork;
/* One carousel picture, as far as its width. */
typedef struct { u8 unk0[0x24]; s16 width; } NetSlidePic;
/* Code note, match: the original was built at optimization level 4 for this function (the #pragma lines). */
#pragma push
#pragma optimization_level 4
/* Starts the carousel turning one place, left or right. Runs when the player presses left or right. For each of the
   eight pictures it notes where it is and where it goes (the slot places D_005ED2C0, x in pixels) and its speed; the
   picture that goes round the end also crosses its own width and the 640-pixel screen.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void init_char_carousel(NetSlideWork *w) {
    s32 i;
    s32 k;
    s32 next;
    f32 d;
    NetSlidePic *o;

    /* Each picture: its slot now and the next one (eight slots in a ring). */
    for (i = 0; i < 8; i++) {
        /* Turning forward: the picture in the last slot (7) goes off the right edge and comes in at the left. The speed
           is set so the swing covers the distance in 8 frames. */
        if (w->back == 0) {
            k = w->order[i];
            next = (k + 1) & 7;
        } else {
            /* Turning back: the picture in the first slot (0) goes off the left edge and comes in at the right. */
            k = w->order[i];
            next = (k - 1) & 7;
        }
        w->from[i] = D_005ED2C0[k].x;
        w->to[i] = D_005ED2C0[next].x;
        w->unk2310[i] = 0;
        o = (NetSlidePic *)((u8 *)w + (i + 9) * 0x48 + 0xBC);
        if (w->back == 0) {
            if (w->order[i] == 7) {
                d = ((640.0f + o->width) - w->from[i]) + (w->to[i] + o->width);
                w->wrap = 1;
            } else {
                d = w->to[i] - w->from[i];
            }
            w->speed[i] = 2.0f * (d / 8.0f);
        } else {
            if (w->order[i] == 0) {
                d = w->from[i] + ((640.0f - w->to[i]) + o->width);
                w->wrap = 1;
            } else {
                d = w->from[i] - w->to[i];
            }
            w->speed[i] = -1.0f * (2.0f * (d / 8.0f));
        }
        /* Each frame the swing turns by 0x1000 (a 16th of a full turn, 0x10000). */
        w->unk2334[i] = 0x1000;
    }
    /* Clear three of the screen's values (the per-picture unk2310 above, unk736, unk77E); what reads them is not yet
       worked out. */
    w->unk736 = 0;
    w->unk77E = 0;
}
#pragma pop

/* One picture of the carousel (0x48 bytes). */
typedef struct { u8 unk0[0x24]; s16 width; u8 unk26[0x3C - 0x26]; s16 x; u8 unk3E[0x48 - 0x3E]; } NetSwingPic;
/* The carousel's turn (part of the screen's work): the eight character pictures' places, speeds and swing. */
typedef struct {
    u8 unk0[0x16];
    s8 back;                        /* 0x16: sliding backwards */
    s8 wrap;                        /* 0x17: a slot goes round the end */
    u8 unk18[0xBC - 0x18];
    NetSwingPic pic[17];            /* 0xBC: the character pictures are from 9 on */
    u8 unk584[0x22A4 - 0xBC - 17 * 0x48];
    s32 order[9];                   /* 0x22A4: each picture's slot */
    f32 from[9];                    /* 0x22C8: where each is */
    f32 to[9];                      /* 0x22EC */
    s32 angle[9];                   /* 0x2310 */
    s32 turn[9];                    /* 0x2334 */
    f32 speed[9];                   /* 0x2358 */
} NetSwingWork;

/* Moves the carousel's eight pictures one frame along their turn. Runs every frame while the carousel turns (8 frames a
   place). Each moves by its speed times the sine of its swing (half a turn over the move, so it starts slow, speeds up
   and slows again); the picture going round the end jumps to the other edge, and each stops on its new place.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void advance_char_carousel(NetSwingWork *w) {
    s32 i;
    NetSwingPic *o;
    f32 *from;
    f32 *speed;
    s32 *turn;

    for (i = 0; i < 8; i++) {
        turn = &w->turn[i];
        o = &w->pic[i + 9];
        w->angle[i] = (w->angle[i] + *turn) & 0x7FFF;
        speed = &w->speed[i];
        from = &w->from[i];
        *from += *speed * flSin(kTwoPi * (u32)*(u16 *)&w->angle[i] / 65536.0f);
        /* Forward: past the right edge (640 pixels) the end picture comes in at the left; each stops at its place. */
        if (w->back == 0) {
            if (w->order[i] == 7 && 640.0f <= *from) {
                *from = -1.0f * o->width;
                w->wrap = 0;
            }
            if (w->wrap == 0 && !(*from < w->to[i])) {
                *from = w->to[i];
                *speed = 0.0f;
                *turn = 0;
            }
        } else {
            /* Back: past the left edge the end picture comes in at the right. */
            if (w->order[i] == 0 && !(-1.0f * o->width < *from)) {
                *from = 640.0f;
                w->wrap = 0;
            }
            if (w->wrap == 0 && *from <= w->to[i]) {
                *from = w->to[i];
                *speed = 0.0f;
                *turn = 0;
            }
        }
        o->x = *from;
    }
}

/* Puts the carousel back as the player last left it: the saved choice (D_002F88B8, the character last picked, kept
   between visits) in front, the others in order after
   it, each at its slot's place. Runs once when the screen opens.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
static void restore_char_carousel(NetSelectWork *w) {
    s32 i;
    s32 k;
    s32 first;
    s32 slot;

    w->cursor = D_002F88B8[0];
    first = w->cursor;
    for (i = 0; i < 8; i++) {
        w->order[i] = (i - first) & 7;
    }
    k = w->cursor;
    for (i = 0; i < 8; i++) {
        slot = k + 9;
        w->elem[slot].bx = D_005ED2C0[i].x;
        k = (k + 1) & 7;
    }
}

/* Makes the two arrows (pictures 0x17 and 0x18) glow: they brighten along a sine to full, stay 16 frames, fade to
   nothing and start again. Runs every frame while the player chooses. Each frame the phase moves 0x400 (a 64th of a
   full turn, 0x10000). Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void TitlePictures_Glow(UiElem *p, s32 n) {
    if (n == 0x17 || n == 0x18) {
        switch (p->anim) {
        case 0:
            /* Start: shown, dark. */
            p->visible = 1;
            p->alpha = 0;
            p->phase = 0;
            p->anim++;
            break;
        case 1:
            /* Brighten until full, then hold 16 frames. */
            p->alpha = 255.0f * flSin(kTwoPi * (u32)*(u16 *)&p->phase / 65536.0f);
            if (p->alpha >= 0xFF) {
                p->alpha = 0xFF;
                p->timer = 0x10;
                p->phase = 0x4000;
                p->anim++;
            } else {
                p->phase = (p->phase + 0x400) & 0xFFFF;
            }
            break;
        case 2:
            if (--p->timer == 0) {
                p->anim++;
            }
            break;
        case 3:
            /* Fade until dark, then brighten again. */
            p->alpha = 255.0f * flSin(kTwoPi * (u32)*(u16 *)&p->phase / 65536.0f);
            if (p->alpha <= 0) {
                p->alpha = 0;
                p->phase = 0;
                p->anim = 1;
            } else {
                p->phase = (p->phase + 0x400) & 0xFFFF;
            }
            break;
        }
        p->color = (p->alpha << 24) | 0xFFFFFF;
    }
}

/* Stops the glow of the two arrows and the eight marks and hides them. Runs when the carousel turns or the player
   makes a choice.
   Name: worked out from what it does (the lobby's copy of Title_HideArrowsAndHighlights).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void CharSelect_HideGlow(NetSelectWork *s) {
    s32 i;

    s->elem[23].anim = 0;
    s->elem[24].anim = 0;
    s->elem[23].visible = 0;
    s->elem[24].visible = 0;
    for (i = 0; i < 8; i++) {
        s->elem[i].anim = 0;
        s->elem[i].visible = 0;
    }
}

/* The choosing on the online lobby's character screen: left and right turn the carousel of eight characters, up and
   down pick a costume, cancel backs out and confirm takes the character. Runs every frame while the screen is up
   (CharSelect_Step's step 2), and draws the screen at the end. Name: worked out from what it does (the lobby's smaller
   copy of the select screen's run_character_step, title.c).
     Step map (s->sel):
     0  set up: which costumes each character has, the pictures, the carousel as last left, the costume last worn;
        fade in
     1  choose: after 20 frames, left or right turns the carousel, up or down the costume, cancel backs out, confirm
        takes the character (9000 frames without a choice confirm for the player: 5 minutes at 30 frames a second)
     2  the carousel turns for 8 frames, then back to step 1
     3  confirm: the character's voice, then after 8 frames the fade out
     4  after 20 frames stop the background movie
     5  after 10 frames keep the choice (unless the player backed out) and end the screen
   The buttons (the controller's button numbers, include/ctrl_bits.h): 4 and 8 left and right, 1 and 2 up and down
   (s->nav, with repeat); 0x10 cancel and 0x20 confirm (s->pressed).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void CharSelect_RunChoice(NetSelectWork *s) {
    s32 n;
    s32 j;
    s32 k;
    s32 v;
    s32 c;
    UiElem *e;
    s32 bits;
    s32 i;
    s32 *wp;

    /* Every frame: the blink count (0 to 31, for the frame's light), and the time without a choice. */
    s->blink--;
    if (s->blink < 0) {
        s->blink += 0x20;
    }
    s->frames++;
    s->idle++;
    if (s->idle >= 9000) {
        s->pressed |= NET_PAD_OK;
    }
    switch (s->sel) {
    case 0:
        /* Step 0: count each character's costumes: the first always, the second and third when the save has them
           (gSystemSave.costumeBits). */
        for (n = 0; n < 8; n++) {
            s->costumes[n] = 0;
            s->costume[n][0] = 1;
            bits = gSystemSave.costumeBits[n];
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
        /* Lay out the screen's 60 pictures and the carousel; take the costume the player last wore; start the fade
           in. */
        for (e = s->elem, k = 0; k < 60; k++, e++) {
            init_sprite_layout(e, k);
        }
        s->cursor = 0;
        s->subSel = 0;
        CharSelect_SetPortraits(s);
        s->result = 0;
        restore_char_carousel(s);
        s->subSel = gBootInfo.playerCostume[0];
        s->timer2 = 20;
        AreaFade_Start(8);
        s->sel++;
        s->frames = 0;
        Vram_DeleteAllTextures();
        break;
    case 1:
        /* Step 1: wait 20 frames, then read the pad. */
        if (s->timer2 != 0) {
            s->timer2--;
        } else {
            c = s->cursor;
            if (s->nav & 4) {
                c = (c + 1) & 7;
                s->sub = 0;
            } else if (s->nav & 8) {
                c = (c - 1) & 7;
                s->sub = 1;
            }
            /* Left or right: start turning the carousel (8 frames). */
            if (c != s->cursor) {
                CharSelect_HideGlow(s);
                request_bank_twelve_sound_by_event(5);
                s->unk17 = 0;
                init_char_carousel((NetSlideWork *)s);
                s->timer = 8;
                s->sel++;
                s->frames = 0;
            } else {
                /* Up or down: the next or previous costume, going round, when the character has more than one. */
                v = s->costumes[s->cursor];
                if (v != 1) {
                    if (s->nav & 1) {
                        if (s->subSel != 0) {
                            s->subSel--;
                        } else {
                            s->subSel = v - 1;
                        }
                        request_bank_twelve_sound_by_event(2);
                    }
                    if (s->nav & 2) {
                        if (s->subSel != v - 1) {
                            s->subSel++;
                        } else {
                            s->subSel = 0;
                        }
                        request_bank_twelve_sound_by_event(2);
                    }
                }
                /* Cancel: back out (result 1); fade out and turn the music down. */
                if (s->pressed & NET_PAD_BACK) {
                    CharSelect_HideGlow(s);
                    request_bank_twelve_sound_by_event(1);
                    s->result = 1;
                    s->sel = 4;
                    s->timer2 = 20;
                    AreaFade_Start(7);
                    configure_stream_channel_level_ramp(0, 0, 0x1C);
                } else if (s->pressed & NET_PAD_OK) {
                    /* Confirm: the character's voice (sound 8 and on, by character); fade out and turn the music
                       down. */
                    CharSelect_HideGlow(s);
                    request_bank_twelve_sound_by_event(s->cursor + 8);
                    s->sel = 3;
                    AreaFade_Start(4);
                    s->timer2 = 8;
                    configure_stream_channel_level_ramp(0, 0, 0x1C);
                } else if (s->sel == 1) {
                    /* Nothing pressed: the two arrows glow and the eight marks are shown. (The marks' glow calls do
                       nothing: TitlePictures_Glow acts only on pictures 0x17 and 0x18, and the marks are 0 to 7.) */
                    TitlePictures_Glow(&s->elem[23], 0x17);
                    TitlePictures_Glow(&s->elem[24], 0x18);
                    s->elem[23].visible = 1;
                    s->elem[24].visible = 1;
                    for (n = 0; n < 8; n++) {
                        TitlePictures_Glow(&s->elem[n], n);
                        s->elem[n].visible = 1;
                    }
                }
            }
        }
        break;
    case 2:
        /* Step 2: the carousel turns; when its 8 frames are up, move the choice one place. For the first five
           characters the costume choice is held to the first two. */
        if (--s->timer == 0) {
            if (s->sub == 0) {
                s->cursor = (s->cursor - 1) & 7;
                for (i = 0; i < 8; i++) {
                    wp = &s->order[i];
                    *wp = (*wp + 1) & 7;
                }
#ifdef VERSION_F1_US    /* US File 1 goes back to the first costume on every turn */
                s->subSel = 0;
#endif
            } else {
                s->cursor = (s->cursor + 1) & 7;
                for (i = 0; i < 8; i++) {
                    wp = &s->order[i];
                    *wp = (*wp - 1) & 7;
                }
#ifdef VERSION_F1_US
                s->subSel = 0;
#endif
            }
#ifndef VERSION_F1_US
            if (s->cursor < 5 && s->subSel > 1) {
                s->subSel = 1;
            }
#endif
            s->sel--;
        } else {
            advance_char_carousel((NetSwingWork *)s);
        }
        break;
    case 3:
        /* Step 3: after 8 frames, the fade out. */
        if (--s->timer2 == 0) {
            s->timer2 = 20;
            AreaFade_Start(7);
            s->sel++;
        }
        break;
    case 4:
        /* Step 4: after 20 frames stop the background movie (unless developer switch 14 is on). */
        if (--s->timer2 == 0) {
            if (disabled_feature_query_zero(0xE) != 0) {
                s->timer2 = 1;
            } else {
                Movie_Destroy();
                s->timer2 = 10;
            }
            s->sel++;
            return;
        }
        break;
    case 5:
        /* Step 5: after 10 frames keep the character and costume in the boot information (gBootInfo), unless the player
           backed out; free the screen's pictures and end. */
        if (--s->timer2 == 0) {
            Fade_ResetAll();
            if (s->result != 1) {
                gBootInfo.playerCharacter[0] = s->cursor;
                k = 0;
                for (i = 0; i < 3; i++) {
                    if (s->costume[s->cursor][i] != 0) {
                        if (k == s->subSel) {
                            break;
                        }
                        k++;
                    }
                }
                gBootInfo.playerCostume[0] = i;
                clear_saved_session_record(gBootInfo.playerCharacter[0]);
            }
            Frame_RunSystemFrames(3);
            release_char_selection_assets();
            s->state++;
            return;
        }
        return;
    }
    CharSelect_Draw(s);
}

/* Draws the character screen each frame: the character pictures (the chosen one lit, the others grey), the chosen
   character's five lines of text with a shadow, the frame pictures, and the costume's name when the character has two
   or more. Name: worked out from what it does (the lobby's copy of the select screen's drawing, title.c).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void CharSelect_Draw(NetSelectWork *s) {
    UiElem *e;
    s16 *pos;
    s32 j;
    s32 k;
    s32 i;
    s32 x;
    s32 y;
    s16 *p;
    s32 size;

    /* The five frame pictures: where they sit depends on whether the costume line shows (two tables of places,
       D_005ED2E0: without it and with it). */
    e = &s->elem[25];
    pos = s->costumes[s->cursor] < 2 ? D_005ED2E0[0] : D_005ED2E0[1];
    for (i = 0; i < 5; i++, e++, pos++) {
        if (*pos == 0) {
            e->visible = 0;
        } else {
            e->bx = *pos;
        }
    }
    e = s->elem;
    s->elem[18].page = D_005ECF38[0].page;
    s->elem[18].page += s->cursor;
    for (i = 0; i < 8; i++, e++) {
        e->visible = 0;
    }
    /* The eight character pictures: grey while turning, the chosen one lit with its mark. */
    e = &s->elem[9];
    for (i = 0; i < 8; i++, e++) {
        if (s->sel == 2) {
            e->color = 0xFF808080;
        } else if (((i - 2) & 7) == s->cursor) {
            e->color = -1;
            s->elem[s->cursor].visible = 1;
        } else {
            e->color = 0xFF808080;
        }
    }
    NetSelect_DrawPictures(s, s->elem, 54);
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    /* The five lines of text about the character, each with a dark shadow 2 pixels down and right (each line's x, y
       and size from the table D_005ECDB0). */
    for (i = 0, p = D_005ECDB0[0]; i < 5; i++) {
        x = p[0];
        y = p[1];
        size = p[2];
        p += 3;
        set_font_square_size(size);
        set_active_font_packed_rgba(0x80000000);
        set_active_font_cursor_xy(x + 2, y + 2);
        draw_text_at_cursor(D_005ECD10[i + s->cursor * 5]);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(D_005ECD10[i + s->cursor * 5]);
    }
    /* The frame pictures; picture 59 scrolls with the blink count. */
    s->elem[56].visible = 1;
    s->elem[57].visible = 1;
    s->elem[59].visible = 1;
    NetSelect_DrawPictures(s, &s->elem[56], 1);
    e = &s->elem[59];
    e->v0 = s->blink;
    NetSelect_DrawPictures(s, e, 1);
    NetSelect_DrawPictures(s, &s->elem[57], 1);
    flSetRenderState(RS_ZWRITE, 0);
    /* Not while turning: the costume's name, when the character has two or more. */
    if (s->sel != 2) {
        if (s->cursor == 8) {
        } else if (s->costumes[s->cursor] > 1) { /* Code note: written > 1 as the original; >= 2 rebuilds otherwise */
            NetSelect_DrawPictures(s, &s->elem[54], 2);
            set_active_font_cursor_xy(D_0023B8E8[0], D_0023B8E8[1]);
            set_font_square_size(18);
            k = 0;
            for (j = 0; j < 3; j++) {
                if (s->costume[s->cursor][j] != 0) {
                    if (k == s->subSel) {
                        break;
                    }
                    k++;
                }
            }
            draw_text_at_cursor(D_005ECD00[j]);
        }
    }
}
