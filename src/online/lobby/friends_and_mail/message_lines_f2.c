/* FILE 2 ONLY | online > lobby > friends and mail > message_lines_f2.c */
/* NETWK.BIN, File 2: the lobby's message boxes: drawing a message page (a list of lines whose last one is marked, from
   D_005DB930 by the box's number) centred on the 640-pixel-wide screen, and the widget task that draws a box's text
   with what each box adds (a sender's ID and handle, a blinking line, a room's name and password). Letters are 20
   pixels a full-width (two-byte) letter, so a byte is 10 pixels. Start at MsgPage_DrawCentred.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "options.h"
#include "netwk_f2.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "capcom/lbnet_proto.h"
#include "netwk_ranking.h"
#include "open_source_newlib_f2_decls.h"
#include "message_lines_f2_decls.h"

void MessageLine_SetDrawOrder(s32);
s32 measure_text_width(char *);
void MsgLine_Draw(s16 x, s16 y, char *msg);
void MsgPage_DrawCentredShifted(s32 page, s32 dy);

/* Draws message page id moved down by dy dots, for the pages that are drawn centred (the same list as
   func_005511B0's); others draw nothing here. A page is the text of one of the lobby's message boxes, by the box's
   number (0x1D, 0x23, 0x2C ...); these are the boxes whose lines are each centred on the screen. Name: worked out from
   what it does.
   Called every frame by the web browser's message box.
   Games: File 2 only.
   Versions: Japanese. */
void MsgPage_DrawShifted(s32 id, s32 dy) {
    switch ((u8)id) {
    case 0x31:
    case 0x32:
    case 0x1D:
    case 0x23:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x58:
    case 0x69:
    case 0x6C:
    case 0x6F:
    case 0x6E:
    case 0x70:
    case 0x6A:
    case 0x6B:
    case 0x2C:
    case 0x72:
    case 0x2D:
        MsgPage_DrawCentredShifted(id, dy);
        break;
    }
}

/* Sets the depth a message line's text is drawn at (set_active_font_draw_order_second_entry: what it shows in front
   of), by the line's kind (0 -0x22, 1 -0x12, 2 -2, 3 -0x1E), and turns on the font's flag that switches render
   state 0x6C on (set_active_font_render_flag). Our name says colour; what these depths change on screen is not yet
   checked.

   Code note: written in the old C style (the parameter's type on its own line), as the original was, so callers
   pass the kind as a whole number.

   Called every frame for each message line.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
void MsgLine_SetColour(kind)
u8 kind;
{
    /* @bug: any other kind passes an unset colour. */
    s32 color;

    switch (kind) {
    case 0:
        color = -0x22;
        break;
    case 1:
        color = -0x12;
        break;
    case 2:
        color = -2;
        break;
    case 3:
        color = -0x1E;
        break;
    }
    set_active_font_render_flag(1);
    set_active_font_draw_order_second_entry(color);
}

/* Draws a message line at (x, y) dots. A place mark in it (the two letters %s, D_005F1398) is replaced by a fixed
   text ("1" in the game's data, D_005F1338) drawn in another colour: the colour tag "<C3>" (f2_D_005F13A0) before
   it and "<C7>" (D_005F13A8) after it; in Japanese the text is made full-width (two-byte letters).
   Called every frame for each message line.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
void MsgLine_Draw(s16 x, s16 y, char *msg) {
    char name[16];
    char mark[16];
    char out[128];
    char line[128];
    char *p;
    char *rest;

    out[0] = 0;
    rest = line;
    strcpy(rest, msg);
    if ((p = strstr(rest, D_005F1398)) != NULL) {
        *p = 0;
        strcat(out, rest);
        strcat(out, f2_D_005F13A0);
        rest = p + 2;
        strcpy(mark, D_005F1338);
        if (gOptions.language == 0) {
            Text_WidenToDoubleByte(mark, name);
        } else {
            strcpy(name, mark);
        }
        strcat(out, name);
        strcat(out, D_005F13A8);
    }
    strcat(out, rest);
    draw_tagged_text_line(x, y, out, 0);
}

#pragma push
#pragma opt_propagation off
/* Draws the lines of a message page, each centred across the 640-pixel screen (10 pixels a byte), at its own height.
   Runs every frame while such a box is up (the message box's widget task, func_005511B0). Name: worked out from what
   it does.

   Code note, match: the original was built with a compiler tidy-up switched off (opt_propagation, the #pragma
   lines); with it on, the rebuilt code reads y again and no longer matches.

   Games: File 2 only.
   Versions: Japanese. */
void MsgPage_DrawCentred(s32 page) {
    NetListLine *l;
    s32 w;

    ui_draw_set_color(0);
    ui_draw_set_size(0x14);
    l = D_005DB930[page];
    for (;;) {
        s32 y;
        char *text;

        MsgLine_SetColour(l->align);
        text = l->text;
        y = l->y;
        w = measure_text_width(text);
        MsgLine_Draw((0x280 - w * 0xA) / 2, y, text);
        if ((s8)l->unk0 != 0) {
            break;
        }
        l++;
    }
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* As MsgPage_DrawCentred, moved down by dy dots, with MessageLine_SetDrawOrder's settings. Name: worked out from what
   it does.

   Code note, match: the original was built with a compiler tidy-up switched off (opt_propagation, the #pragma
   lines); with it on, the rebuilt code reads y again and no longer matches.

   Called every frame by MsgPage_DrawShifted.
   Games: File 2 only.
   Versions: Japanese. */
void MsgPage_DrawCentredShifted(s32 page, s32 dy) {
    NetListLine *l;
    s32 w;

    ui_draw_set_color(0);
    ui_draw_set_size(0x14);
    l = D_005DB930[page];
    for (;;) {
        s32 y;
        char *text;

        MessageLine_SetDrawOrder(l->align);
        y = l->y + dy;
        text = l->text;
        w = measure_text_width(text);
        MsgLine_Draw((0x280 - w * 0xA) / 2, y, text);
        if ((s8)l->unk0 != 0) {
            break;
        }
        l++;
    }
}
#pragma pop

/* Sets the depth a message line's text is drawn at (what it shows in front of) by the line's kind: 0 at -0x22, 1 at
   -0x12, 2 at -2; any other kind passes the kind itself as the depth. Name: worked out from what it does.
   Called every frame for each message line.
   Games: File 2 only.
   Versions: Japanese. */
void MessageLine_SetDrawOrder(s32 kind) {
    switch ((u8)kind) {
    case 0:
        kind = -0x22;
        break;
    case 1:
        kind = -0x12;
        break;
    case 2:
        kind = -2;
        break;
    }
    set_active_font_draw_order_second_entry(kind);
}

/* A widget task: a message box's text. Runs every frame while a lobby message box is up; you see the box's lines, and
   for some boxes a name, a blinking line or a room's details. The box's number is the widget's channel.
     Steps (w->step):
     0  set the blink counter (63) and show it; a box already being closed goes to step 2
     1  draw: the centred boxes through MsgPage_DrawCentred, the others line by line from their page, then what each
        box adds; when the box is closed, step 2 (a close request other than -1 also clears the lobby work's byte
        0x43E, D_0062E66E; what reads it is not yet worked out)
     2  free the widget
   The box numbers (0x3C, 0x20, 0x16, 0xA5 ...) are the lobby's predefined message boxes, as
   create_predefined_modal_text_callback takes them; the steps below say what each one adds. D_0062ECA3 and
   D_0062ECAB hold the ID and handle (display name) of the player a box is about.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void func_005511B0(NetWidget *w) {
    char buf[80];
    NetListLine *e;
    char *nm;
    s8 n;
    s16 x;
    s32 len;

    switch (w->step) {
    case 0:
        /* Step 0: start; leave at once when the box is already being closed. */
        w->step++;
        w->drawn = 1;
        D_0062E760[0] = 0x3F;
        if (Widget_ChannelMatches((u8 *)w) != 0) {
            if (gModalCloseId[0] != -1) {
                D_0062E66E[0] = 0;
            }
            w->step = 2;
        }
        break;
    case 1:
        /* Step 1: when the box is being closed, end; else draw its text. */
        if (Widget_ChannelMatches((u8 *)w) != 0) {
            if (gModalCloseId[0] != -1) {
                D_0062E66E[0] = 0;
            }
            w->step = 2;
            break;
        }
        switch (w->channel) {
        case 0x31:
            /* These boxes are drawn centred. */
        case 0x32:
        case 0x1D:
        case 0x23:
        case 0x66:
        case 0x67:
        case 0x68:
        case 0x58:
        case 0x69:
        case 0x6C:
        case 0x6F:
        case 0x6E:
        case 0x70:
        case 0x6A:
        case 0x6B:
        case 0x2C:
        case 0x72:
        case 0x2D:
            MsgPage_DrawCentred(w->channel);
            break;
        default:
            /* Every other box: its lines (but for 0x18 and 0x51, which blink), then what it adds. */
            e = D_005DB930[w->channel];
            if (w->channel != 0x18 && w->channel != 0x51) {
                while (1) {
                    ui_draw_set_color((s8)e->unk2);
                    ui_draw_set_size(e->size);
                    draw_lobby_text(e->x, e->y, e->align, e->text);
                    if ((s8)e->unk0 != 0) {
                        break;
                    }
                    e++;
                }
            }
            switch (w->channel) {
            case 0x3C:
                /* Box 0x3C: a member's ID (8 letters) and name, and the closing word after the name. */
                nm = w->unk10;
                ui_draw_set_color(0x12);
                draw_lobby_text(e[1].x, e[1].y, e[1].align, nm);
                ui_draw_set_color(0xD);
                memset(buf, 0, sizeof(buf));
                memcpy(buf, nm + 8, 0x10);
                n = strlen(buf);
                draw_lobby_text(e[2].x, e[2].y, e[2].align, buf);
                ui_draw_set_color(0);
                draw_lobby_text(e[2].x + n / 2 * 20 + 20, e[2].y, e[2].align, *D_005DCDC8[0]);
                break;
            case 0x20:
                /* The sender's ID (D_0062ECA3) and handle (D_0062ECAB), and the closing word after the handle. */
            case 0x16:
                ui_draw_set_color(0x12);
                draw_lobby_text(e[1].x, e[1].y, e[1].align, D_0062ECA3);
                n = strlen(D_0062ECAB);
                ui_draw_set_color(0x11);
                draw_lobby_text(e[2].x, e[2].y, e[2].align, D_0062ECAB);
                ui_draw_set_color(0);
                draw_lobby_text(e[2].x + n / 2 * 20 + 20, e[2].y, e[2].align, *D_005DCDC8[0]);
                break;
            case 0x15:
                /* The same, the handle only when there is one. */
            case 0x5:
            case 0x83:
            case 0xB0:
                ui_draw_set_color(0x12);
                draw_lobby_text(e[1].x, e[1].y, e[1].align, D_0062ECA3);
                n = strlen(D_0062ECAB);
                if (D_0062ECAB[0] != 0) {
                    ui_draw_set_color(0x11);
                    draw_lobby_text(e[2].x, e[2].y, e[2].align, D_0062ECAB);
                }
                ui_draw_set_color(0);
                draw_lobby_text(e[2].x + n / 2 * 20 + 20, e[2].y, e[2].align, *D_005DCDC8[0]);
                break;
            case 0x5D:
            case 0x60:
                ui_draw_set_color(0x12);
                draw_lobby_text(e[1].x, e[1].y, e[1].align, D_0062ECA3);
                n = strlen(D_0062ECAB);
                ui_draw_set_color(0x11);
                draw_lobby_text(e[2].x, e[2].y, e[2].align, D_0062ECAB);
                ui_draw_set_color(0);
                draw_lobby_text(e[2].x + n / 2 * 20 + 20, e[2].y, e[2].align, *D_005DCDC8[0]);
                break;
            case 0x5E:
            case 0x61:
                ui_draw_set_color(0x12);
                draw_lobby_text(e[1].x, e[1].y, e[1].align, D_0062ECA3);
                ui_draw_set_color(0x11);
                n = strlen(D_0062ECAB);
                draw_lobby_text(e[2].x, e[2].y, e[2].align, D_0062ECAB);
                ui_draw_set_color(0);
                draw_lobby_text(e[2].x + n / 2 * 20 + 20, e[2].y, e[2].align, *D_005DCDC8[0]);
                break;
            case 0x9E:
                /* Box 0x9E skips its first line and runs on into 0x51's blink. */
                e++;
            case 0x51:
                /* A blinking line: shown for 32 of every 64 frames. */
                ui_draw_set_size(e->size);
                if (D_0062E760[0]-- == 0) {
                    D_0062E760[0] = 0x3F;
                }
                if (D_0062E760[0] & 0x20) {
                    /* Code note: the loop's test is written as a value flipped with ^ 1, as the original works it
                       out; `!(s8)e->unk0` gives the same answer but other code. */
                    while (((s8)e->unk0 != 0) ^ 1) {
                        ui_draw_set_color((s8)e->unk2);
                        draw_lobby_text(e->x, e->y, 2, e->text);
                        e++;
                    }
                    ui_draw_set_color((s8)e->unk2);
                    draw_lobby_text(e->x, e->y, 2, e->text);
                }
                break;
            case 0x18:
                /* Two lines blinking in turn, 128 frames each. */
                if (D_0062E760[0]-- == 0) {
                    D_0062E760[0] = 0xFF;
                }
                if (!(D_0062E760[0] & 0x80)) {
                    while (1) {
                        ui_draw_set_color((s8)e->unk2);
                        draw_lobby_text(e->x, e->y, 2, e->text);
                        if ((s8)e->unk0 != 0) {
                            break;
                        }
                        e++;
                    }
                } else {
                    e++;
                    while (1) {
                        ui_draw_set_color((s8)e->unk2);
                        draw_lobby_text(e->x, e->y, 2, e->text);
                        if ((s8)e->unk0 != 0) {
                            break;
                        }
                        e++;
                    }
                }
                break;
            case 0x77:
            case 0x78:
            case 0x7B:
            case 0x1F:
                break;
            case 0xA0:
                /* A name inside two sentences, each centred. */
                nm = unused_return_zero(D_0062E2A0[0]);
                sprintf(buf, D_005F1340, nm, e[1].text);
                ui_draw_set_size(e[1].size);
                len = strlen(buf);
                x = 320 - e[1].size / 2 * len / 2;
                ui_draw_set_color(4);
                draw_lobby_text(x, e[1].y, 2, nm);
                x += (s16)(e[1].size / 2 * (s32)strlen(nm));
                ui_draw_set_color((s8)e[1].unk2);
                draw_lobby_text(x, e[1].y, 2, e[1].text);
                sprintf(buf, D_005F1340, nm, e[2].text);
                len = strlen(buf);
                x = 320 - e[2].size / 2 * len / 2;
                ui_draw_set_color(4);
                draw_lobby_text(x, e[2].y, 2, nm);
                x += (s16)(e[2].size / 2 * (s32)strlen(nm));
                ui_draw_set_color((s8)e[2].unk2);
                draw_lobby_text(x, e[2].y, 2, e[2].text);
                break;
            case 0xA5:
                /* The room's name and password (when it has one) centred on one line, then a name inside two sentences.
                   The last sentence is centred by the length of the one before (len is not worked out again). */
                ui_draw_set_size(e[1].size);
                if (D_0062ED48[0] != 0) {
                    sprintf(buf, D_005F1348, *D_005DCDE8[0], D_0062ED40, *D_005DCDEC[0], D_0062ED48);
                } else {
                    sprintf(buf, f2_D_005F1358, *D_005DCDE8[0], D_0062ED40);
                }
                len = strlen(buf);
                x = 320 - e[1].size / 2 * len / 2;
                ui_draw_set_color(0x12);
                draw_lobby_text(x, e[1].y, 2, *D_005DCDE8[0]);
                x += (s16)(e[1].size / 2 * (s32)strlen(*D_005DCDE8[0]));
                ui_draw_set_color(0x10);
                draw_lobby_text(x, e[1].y, 2, D_0062ED40);
                len = e[1].size / 2;
                x += (s16)(len * (s32)strlen(D_0062ED40) + 18);
                ui_draw_set_color(0x12);
                draw_lobby_text(x, e[1].y, 2, *D_005DCDEC[0]);
                x += (s16)(e[1].size / 2 * (s32)strlen(*D_005DCDEC[0]));
                ui_draw_set_color(0x11);
                draw_lobby_text(x, e[1].y, 2, D_0062ED48);
                x += (s16)(e[1].size / 2 * (s32)strlen(D_0062ED48));
                ui_draw_set_color(0);
                nm = unused_return_zero(D_0062E2A0[0]);
                sprintf(buf, f2_D_005F1358, nm, e[2].text);
                len = strlen(buf);
                x = 320 - e[2].size / 2 * len / 2;
                ui_draw_set_color(4);
                draw_lobby_text(x, e[2].y, 2, nm);
                ui_draw_set_color(0);
                x += (s16)(e[2].size / 2 * (s32)strlen(nm));
                draw_lobby_text(x, e[2].y, 2, e[2].text);
                sprintf(buf, f2_D_005F1358, nm, e[3].text);
                x = 320 - e[3].size / 2 * len / 2;
                ui_draw_set_color(4);
                draw_lobby_text(x, e[3].y, 2, nm);
                ui_draw_set_color(0);
                x += (s16)(e[3].size / 2 * (s32)strlen(nm));
                draw_lobby_text(x, e[3].y, 2, e[3].text);
                break;
            case 0xA6:
                /* The room's name and password (when it has one) centred on one line. */
            case 0xA7:
            case 0xA8:
            case 0xA9:
            case 0xAA:
                ui_draw_set_size(e[1].size);
                if (D_0062ED48[0] != 0) {
                    sprintf(buf, D_005F1348, *D_005DCDE8[0], D_0062ED40, *D_005DCDEC[0], D_0062ED48);
                } else {
                    sprintf(buf, f2_D_005F1358, *D_005DCDE8[0], D_0062ED40);
                }
                len = strlen(buf);
                x = 320 - e[1].size / 2 * len / 2;
                ui_draw_set_color(0x12);
                draw_lobby_text(x, e[1].y, 2, *D_005DCDE8[0]);
                x += (s16)(e[1].size / 2 * (s32)strlen(*D_005DCDE8[0]));
                ui_draw_set_color(0x10);
                draw_lobby_text(x, e[1].y, 2, D_0062ED40);
                len = e[1].size / 2;
                x += (s16)(len * (s32)strlen(D_0062ED40) + 18);
                if (D_0062ED48[0] != 0) {
                    ui_draw_set_color(0x12);
                    draw_lobby_text(x, e[1].y, 2, *D_005DCDEC[0]);
                    x += (s16)(e[1].size / 2 * (s32)strlen(*D_005DCDEC[0]));
                    ui_draw_set_color(0x11);
                    draw_lobby_text(x, e[1].y, 2, D_0062ED48);
                }
                break;
            }
            break;
        }
        break;
    case 2:
        /* Step 2: free the widget. */
        release_overlay_callback_record(w);
        break;
    }
}
