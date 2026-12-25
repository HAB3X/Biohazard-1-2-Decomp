/* FILE 2 ONLY | online > lobby > menus > menu_cursor_f2.c */
/* NETWK.BIN, File 2: widgets (the pictures on screen, each run by its own small task every frame) for the plaza list:
   the cursor over the chosen area, each row's highlight, which fades in and out as the cursor moves, and the scrolling
   backdrop. Also the two backdrop widgets of the online screens and their scrolling picture.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#include "collection_f2.h"
#include "online_lobby_menus_f2_decls.h"
#include "menu_cursor_f2_decls.h"

/* a widget as the row highlight tasks use it (NetWidget's layout, with the fade fields after it) */
typedef struct {
    u8 unk0[3];
    s8 unk3;                        /* 0x3: the row */
    u8 unk4;
    s8 mode;                        /* 0x5: fading in (1) or out (0) next */
    s8 sub;                         /* 0x6 */
    u8 unk7;
    s8 frames;                      /* 0x8 */
    u8 unk9[0x2C - 0x9];
    u32 color;                      /* 0x2C */
    u8 unk30[0x4C - 0x30];
    f32 step;                       /* 0x4C */
    f32 alpha;                      /* 0x50 */
} F2FadeWidget;

typedef struct { u16 pos[10][2]; } F2RowPos;

extern F2RowPos D_005D41F0, D_005D4100;

void Widget_AlphaFadeOut(F2FadeWidget *w);
void Widget_AlphaFadeIn(F2FadeWidget *w);

/* Each frame: the cursor over the area row the player has chosen (gLobbySelection). Widget 0 is a shine whose picture
   slides along once every 32 frames (about 1 second); widget 1 is the cursor itself, a different picture for the left
   and right columns (rows 0 to 4, 5 to 9; pictures 0x133 and 0x134 of the lobby's picture set, the shine 0x137).
   PlazaList_Build makes both when the plaza list (the list of the lobby's areas) opens; they run every frame it is
   up.
   Games: File 2 only.
   Versions: Japanese. */
void func_00546CA0(NetWidget *w) {
    F2RowPos at = D_005D4100;

    switch (w->step) {
    case 0:
        /* The first frame: the shine gets its picture, colour and speed. Runs on into the drawing (no break). */
        if (w->index == 0) {
            w->flags |= 0x400;
            w->fadeSpeed = 2;
            w->colour = 0x1EC86400;
            w->pic = 0x137;
        }
        w->step++;
    case 1:
        /* The shine slides 2 steps a frame round its 64; the cursor picks its column's picture. */
        if (w->index == 0) {
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->fade = w->fade - w->fadeSpeed;
            w->fade &= 0x3F;
        } else {
            if (gLobbySelection.m.unk7 < 5) {
                w->pic = 0x133;
            } else {
                w->pic = 0x134;
            }
        }
        /* Put it on the chosen row. Code note: the row is read once each way, as in the original. */
        w->x = at.pos[gLobbySelection.b[7]][0];
        w->y = at.pos[gLobbySelection.m.unk7][1];
        break;
    }
}

/* Widget_CbRowHighlight: Cb stands for callback, a job the lobby runs by itself every frame for an on-screen piece.
   Each frame: one area row's highlight in the plaza list, bright on the chosen row. The first frame places it and
   starts it bright (the chosen row) or clear (the others); after that it fades out when the cursor leaves its row and
   in when the cursor comes to it. PlazaList_Build makes one per row.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
void Widget_CbRowHighlight(NetWidget *w) {
    F2RowPos at = D_005D41F0;

    switch (w->step) {
    case 0:
        /* The first frame: bright on the chosen row, clear on the others, and put at its row's place. */
        w->step++;
        w->unk5[1] = 0;
        w->flags |= 0x80;
        if (w->index == gLobbySelection.m.unk7) {
            w->colour = -1;
            w->unk5[0] = 0;
        } else {
            w->colour = 0xFFFFFF;
            w->unk5[0] = 1;
        }
        w->x = at.pos[w->index][0];
        w->y = at.pos[w->index][1];
        break;
    case 1:
        /* Then each frame: wait to fade out (when bright) or in (when clear). */
        if (((s8 *)w->unk5)[0] == 0) {
            Widget_AlphaFadeOut((F2FadeWidget *)w);
        } else {
            Widget_AlphaFadeIn((F2FadeWidget *)w);
        }
        break;
    }
}

/* Once the cursor leaves the highlight's row, fades it out over 16 frames (half a second), from fully seen to clear;
   then it waits to fade in again.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
void Widget_AlphaFadeOut(F2FadeWidget *f) {
    switch (f->sub) {
    case 0:
        /* Wait for the cursor to leave the row. */
        if (f->unk3 != gLobbySelection.m.unk7) {
            f->sub++;
            f->alpha = 255.0f;
            f->step = 16.0f;
            f->frames = 0x10;
        }
        break;
    case 1:
        /* Each frame, a little more see-through; at the end, clear and ready to fade in. */
        if (--f->frames <= 0) {
            f->color = 0xFFFFFF;
            f->mode = 1;
            f->sub = 0;
        } else {
            f->alpha -= f->step;
            f->color = (((u32)f->alpha & 0xFF) << 24) | 0xFFFFFF;
        }
        break;
    }
}

/* Once the cursor comes to the highlight's row, fades it in over 16 frames (half a second), from clear to fully seen;
   then it waits to fade out again.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
void Widget_AlphaFadeIn(F2FadeWidget *f) {
    switch (f->sub) {
    case 0:
        /* Wait for the cursor to come to the row. */
        if (f->unk3 == gLobbySelection.m.unk7) {
            f->sub++;
            f->alpha = 0.0f;
            f->step = 16.0f;
            f->frames = 0x10;
        }
        break;
    case 1:
        /* Each frame, a little less see-through; at the end, fully seen and ready to fade out. */
        if (--f->frames <= 0) {
            f->color = -1;
            f->mode = 0;
            f->sub = 0;
        } else {
            f->alpha += f->step;
            f->color = (((u32)f->alpha & 0xFF) << 24) | 0xFFFFFF;
        }
        break;
    }
}

/* Each frame: the plaza list's backdrop picture (512 by 352 dots, a little see-through), which scrolls up one line a
   frame and starts again after 512 lines (about 17 seconds). PlazaList_Build makes it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Backdrop_Scroll(NetWidget *w) {
    switch (w->step) {
    case 0:
        /* The first frame: its picture, colour and scrolling. Runs on into the scroll (no break). */
        w->step++;
        w->flags |= 0x400;
        w->flags |= 0x80;
        w->fade = 0;
        w->unk8 = 1;
        w->pic = 0x12F;
        w->colour = 0xD0FFFFFF;
    case 1:
        /* Each frame: scroll one line, round within 512. */
        w->unk42 = 0;
        w->unk44 = 0x200;
        w->unk46 = 0x160;
        if (--w->unk8 <= 0) {
            w->unk8 = 1;
            w->fade--;
            w->fade &= 0x1FF;
        }
        break;
    }
}

/* Clears the two moving backdrop pictures behind File 2's online screens and gives them their numbers (0 and 1), full
   colour and their drawing depth (-0x4A, -74: how far back they sit, so the other pieces draw over them). Runs when the
   online screens start or start again (FrontEnd_Setup, FrontEnd_Restart).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Menu_SetUpBackdropWidgets(void) {
    memset(D_006357F0, 0, sizeof(D_006357F0));
    D_006357F0[0].w.index = 0;
    D_006357F0[0].w.unk34 = -0x4A;
    D_006357F0[1].w.unk34 = -0x4A;
    D_006357F0[0].w.colour = -1;
    D_006357F0[1].w.index = 1;
    D_006357F0[1].w.colour = -1;
    D_006357F0[0].w.pic = 0;
    D_006357F0[1].w.pic = 0;
}

/* Each frame: scrolls one of the two backdrop pictures by its own speed (from a small table, by its number), in
   texture steps a frame, starting again after 512 steps. The backdrop drawing (draw_two_overlay_chains) runs it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Widget_ScrollTexture(NetWidget *w) {
    F2FadeWidget *f = (F2FadeWidget *)w;

    switch (w->step) {
    case 0:
        /* The first frame: its speed and size, scrolling from 0. Runs on into the scroll (no break). */
        f->step = D_0024A630[w->index];
        w->step++;
        f->alpha = w->fade = 0;
        w->unk42 = 0;
        w->unk44 = 0x200;
        w->unk46 = 0x200;
        w->flags |= 0x400;
    case 1:
        /* Each frame: scroll on by its speed; past 0x1FF back to 0. */
        f->alpha += f->step;
        w->fade = (s16)f->alpha;
        if (w->fade > 0x1FF) {
            w->fade = 0;
            f->alpha = 0.0f;
        }
        break;
    }
}
