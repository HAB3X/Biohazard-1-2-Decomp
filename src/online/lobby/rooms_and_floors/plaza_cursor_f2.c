/* FILE 2 ONLY | online > lobby > rooms and floors > plaza_cursor_f2.c */
/* NETWK.BIN (the online program), File 2: the plaza list's highlight bar and its two cursor lines (a plaza is the lobby
   server's top level; File 2's screens call plazas "areas"). Each is a widget (one moving picture on the screen) whose
   task runs every frame and follows the row the player has chosen (gLobbySelection.m.unk7). Frames are at 30 a second.
   Colours are written 0xAABBGGRR: how solid first (0x80 is fully solid), then blue, green and red.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#include "plaza_cursor_f2_decls.h"

/* NetWidget with the slide fields after it */
typedef struct {
    NetWidget w;
    u8 unk48[4];
    f32 step;                       /* 0x4C */
    f32 at;                         /* 0x50 */
} F2SlideWidget;

/* The bar behind the chosen row of the plaza list. When the player moves to another row, the bar slides there over 8
   frames (about a quarter of a second) and flashes once: it brightens over 8 frames, stays bright for 15, then dims
   over 8 back to its usual faint white. Runs every frame while the plaza list is on screen.

   Step map (w->step): 0 set up (picture 0x130, faint white: 0x4C solid, about 60% of fully solid), runs on into 1; 1
   wait for a move; 2 brighten; 3 stay bright; 4 dim, then back to 1. A move during 2, 3 or 4 starts again from 1.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void PlazaList_DrawBar(NetWidget *w) {
    F2BarRows rows = D_005D40E0;
    F2SlideWidget *f = (F2SlideWidget *)w;

    switch (w->step) {
    case 0:
        /* Step 0: picture 0x130, faint white, on the chosen row; runs on into step 1. Flag 0x80 makes the drawing
           use the colour's see-through part (without it the bar is drawn fully solid). */
        w->pic = 0x130;
        w->flags |= 0x80;
        w->colour = 0x4CFFFFFF;
        w->step++;
        w->y = rows.y[gLobbySelection.m.unk7];
    case 1:
        /* Step 1: the row changed: slide an eighth of the way each frame for 8 frames, and brighten next. */
        if ((u8)w->unk38 != gLobbySelection.m.unk7) {
            f->step = (w->y - (f32)rows.y[gLobbySelection.m.unk7]) / 8.0f;
            /* Code note: reading the row again through .b keeps the code the same as the original's. */
            w->unk38 = gLobbySelection.b[7];
            w->step++;
            w->unk9 = 8;
            w->unkA = 8;
            w->fadeSpeed = 0x16;
        }
        break;
    case 2:
        /* Step 2: grow more solid by 0x16 each frame (about a sixth of fully solid) for 8 frames; then full white,
           held for 15 frames (half a second). */
        if ((u8)w->unk38 != gLobbySelection.m.unk7) {
            w->unk38 = gLobbySelection.m.unk7;
            w->colour = 0x4CFFFFFF;
            w->step = 1;
            f->step = (w->y - (f32)rows.y[gLobbySelection.b[7]]) / 8.0f;
            w->unkA = 8;
        } else if (--w->unk9 <= 0) {
            w->step++;
            w->colour = -1;
            w->unk8 = 0xE;
            w->unk9 = 8;
            *(u16 *)&w->fadeSpeed = 0xFFEA;
        } else {
            u32 c = (w->colour & 0xFF000000) >> 24;

            c += (u16)w->fadeSpeed;
            w->colour = ((c & 0xFF) << 24) | 0xFFFFFF;
        }
        break;
    case 3:
        /* Step 3: stay bright. */
        if ((u8)w->unk38 != gLobbySelection.m.unk7) {
            w->unk38 = gLobbySelection.m.unk7;
            w->colour = 0x4CFFFFFF;
            w->step = 1;
            f->step = (w->y - (f32)rows.y[gLobbySelection.b[7]]) / 8.0f;
            w->unkA = 8;
        } else if (--w->unk8 < 0) {
            w->step++;
        }
        break;
    case 4:
        /* Step 4: grow fainter by 0x16 each frame (fadeSpeed is now -0x16) for 8 frames, then back to step 1. */
        if ((u8)w->unk38 != gLobbySelection.m.unk7) {
            w->unk38 = gLobbySelection.m.unk7;
            w->colour = 0x4CFFFFFF;
            w->step = 1;
            f->step = (w->y - (f32)rows.y[gLobbySelection.b[7]]) / 8.0f;
            w->unkA = 8;
        } else if (--w->unk9 <= 0) {
            w->step = 1;
            w->colour = 0x4CFFFFFF;
        } else {
            u32 c = (w->colour & 0xFF000000) >> 24;

            c += w->fadeSpeed;
            w->colour = ((c & 0xFF) << 24) | 0xFFFFFF;
        }
        break;
    }
    /* The slide: while frames are left, move up or down a step; on the last frame, land exactly on the row. */
    if (*(s8 *)&w->unkA != 0) {
        (*(s8 *)&w->unkA)--;
        w->y = w->y - f->step;
        if (*(s8 *)&w->unkA == 0) {
            w->y = rows.y[gLobbySelection.m.unk7];
        }
    }
}

/* One of the plaza list's two cursor lines: widget 0 a line across that follows the chosen row's y, widget 1 a line
   down that follows its x. When the row changes the line glides towards it (widget 0 after 5 frames) a sixteenth of the
   way each frame for 8 frames, then jumps the rest. Runs every frame while the plaza list is on screen.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaList_DrawCursorLine(NetWidget *w) {
    F2CursorRows rows = D_005D41C0;
    F2SlideWidget *f = (F2SlideWidget *)w;

    switch (w->step) {
    case 0:
        /* Step 0: picture 0x138 (the line across) or 0x139 (the line down), solid blue (0x80FF0000), on the chosen
           row; runs on into step 1. */
        w->pic = w->index + 0x138;
        w->step++;
        if (w->index == 0) {
            w->x = 0;
            w->y = rows.pos[gLobbySelection.m.unk7][1];
        } else {
            w->x = rows.pos[gLobbySelection.m.unk7][0];
            w->y = 0;
        }
        w->colour = 0x80FF0000;
        /* Code note: the row is read again through .b, as the original does. */
        w->unk38 = gLobbySelection.b[7];
    case 1:
        /* Step 1: the row changed: note where the line starts and the step it moves each frame. */
    check:
        if ((u8)w->unk38 != gLobbySelection.m.unk7) {
            w->unk38 = gLobbySelection.m.unk7;
            w->step++;
            if (w->index == 0) {
                w->unk8 = 5;
                w->unk9 = 8;
                f->at = w->y;
                f->step = ((f32)(u32)rows.pos[(u8)w->unk38][1] - w->y) / 16.0f;
            } else {
                w->unk8 = 0;
                w->unk9 = 8;
                f->at = w->x;
                f->step = ((f32)(u32)rows.pos[(u8)w->unk38][0] - w->x) / 16.0f;
            }
        }
        break;
    case 2:
        /* Step 2: the glide. When the row changed again, jump to it and start a new glide as in step 1. */
        if ((u8)w->unk38 != gLobbySelection.m.unk7) {
            if (w->index == 0) {
                w->y = rows.pos[gLobbySelection.m.unk7][1];
            } else {
                w->x = rows.pos[gLobbySelection.m.unk7][0];
            }
            w->step = 1;
            /* Code note: the row is read again through .b, and step 2 jumps back to step 1's test (goto check)
               rather than repeating it, as the original does. */
            w->unk38 = gLobbySelection.b[7];
            goto check;
        } else if (w->unk8 != 0) {
            /* Widget 0 waits its 5 frames first. */
            w->unk8--;
        } else if (--w->unk9 <= 0) {
            /* After 8 frames: jump to the row and wait for the next move. */
            if (w->index == 0) {
                w->y = rows.pos[(u8)w->unk38][1];
            } else {
                w->x = rows.pos[(u8)w->unk38][0];
            }
            w->step = 1;
        } else {
            f->at += f->step;
            if (w->index == 0) {
                w->y = f->at;
            } else {
                w->x = f->at;
            }
        }
        break;
    }
}
