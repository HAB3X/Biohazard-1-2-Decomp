// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | menus > inventory map and files > map_screen_draw.c */
/* GAME.BIN: draws the map screen (page 2 of the in-game menu). The screen is 640 by 448 pixels; map places are turned
   into screen places by the map's zoom (magnify) around the screen's middle (320, 224).
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "capcom/render_state.h"
#include "ver.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "system.h"
#include "sprite2d.h"
#include "vu0.h"
#include "map_floor_draw.h"
#include "map_doors_draw.h"
#include "map_screen_draw.h"

/* Used by the US and PAL code below only. */
extern s16 gMapLegendPictureW[];        /* 0x6F3050: how much of the texture each word takes */
extern s16 gMapLegendW[];               /* 0x6F3010: the five legend words' width in each language */
extern s16 gMapLegendX[];               /* 0x6F2F90: the ten legend pieces' x in each language */

/* Sets the drawing state the map's sprites need.
   File 2 only. */
#define SET_UP_SPRITES()          \
    set_alpha_render_state_two();   \
    Loading_Request();              \
    flSetRenderState(RS_BLEND_OP, 0);       \
    flSetRenderState(RS_ALPHA_TEST, 5);      \
    flSetRenderState(RS_ALPHA_REF, 0);      \
    set_blend_mode(4, 5);           \
    flSetRenderState(RS_ZWRITE, 0)

/* Makes a sprite show an icon.
   Both games. */
#define SET_ICON(s, e)          \
    (s).w = (e)->w;             \
    (s).h = (e)->h;             \
    (s).u0 = (e)->u;            \
    (s).v0 = (e)->v;            \
    (s).u1 = (s).u0 + (s).w;    \
    (s).v1 = (s).v0 + (s).h

/* Makes a sprite larger or smaller.
   Both games. */
#define SCALE_ICON(s, by)       \
    (s).w = (s).w * (by);       \
    (s).h = (s).h * (by)

/* Puts a sprite with its middle on a place of the map.
   Both games. */
#define PLACE_ICON(s, at)                           \
    (at)[0] *= gMapDefinition->magnify;             \
    (at)[1] *= gMapDefinition->magnify;             \
    (s).x = (s16)(at)[0] + (s16)x;                  \
    (s).y = (s16)(at)[1] + (s16)y;                  \
    (s).x -= (s16)((s).w / 2);                      \
    (s).y -= (s16)((s).h / 2)

/* Draws a sprite when some of it is on the screen.
   Both games. */
#define DRAW_IF_ON_SCREEN(s)                                                                \
    if ((s).x < 640 && (s).x + (s).w > 0 && (s).y < 448 && (s).y + (s).h > 0) {             \
        Sprite2D_DrawTexRectScreen(&(s));                                                   \
    }

/* Draws the icons of the position records in the rooms drawn.
   Both games. */
#define DRAW_RECORD_ICONS(s, icon)                                                                \
    for (i = 0; i < 64; i++) {                                                              \
        n = gMapDefinition->records[i];                                                     \
        if (n == 0xFF) {                                                                    \
            break;                                                                          \
        }                                                                                   \
        rec = &gPositionRecords[n];                                                         \
        if (rec->flags & 0x80) {                                                            \
            icon = &gMenuIcons[gRecordIcons[rec->flags & 0x7F]];                            \
            set_blend_mode(4, 5);                                                           \
            flReloadTexture(1, &gMenu.tex[icon->page]);                                \
            flSetRenderState(RS_TEXTURE, gMenu.tex[icon->page]);                                \
            SET_ICON(s, icon);                                                              \
            if (gMapDefinition->sizeStep == 2) {                                                \
                SCALE_ICON(s, zoom);                                                        \
            }                                                                               \
            (s).color = -1;                                                                 \
            if (project_integer_world_xz(gMapDefinition, rec->b, rec->c, at) == 1) {        \
                PLACE_ICON(s, at);                                                          \
                DRAW_IF_ON_SCREEN(s);                                                       \
            }                                                                               \
        }                                                                                   \
    }
#define MAP_NAME_WIDTH 208

/* Draws the map screen, every frame while it is up: the red cross lines through its middle, the floor shown with its
   doors, the position records' icons, the player's arrow (turned the way the character faces) when they are on that
   floor, the other players' marks, the buttons, and the names of the area, the floor and the room in the middle.
   Steps: the cross lines; the floor and its doors; the record icons; the player's arrow; the other players' marks;
   the button pictures (and the floor buttons and floor name when the map has more than one floor); the record icons
     again on top; the area and room names; the border.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Map_DrawScreen(void) {
    UiSprite ui;
    f32 at[3];
    Rect2D line;
    Sprite2D under;
    TexTri2D arrow;
    Sprite2D mark[4];
    u32 markTex[4];
    Sprite2D over;
    f32 turn;
    f32 sx;
    f32 zoom;
    s32 x;
    s32 y;
    s32 j;
    s32 py;
    s16 *out;
    s32 i;
    s32 px;
    AtlasEntry *last;
    s16 *in;
    UiSprite *list;
    PositionRecord *rec;
    AtlasEntry *icon;
    s32 p;
    s32 k;
    s32 n;
    AtlasEntry *e;
    AtlasEntry *f;
#ifdef VERSION_F1_PAL
    s16 *legendX;
    s16 *legendW;
    AtlasEntry *word;
    s32 wide;
    s32 col;
#endif

#ifdef VERSION_F2
    SET_UP_SPRITES();
#endif
    /* Icons grow with the zoom, never below 1. */
    zoom = gMapDefinition->magnify;
    if (zoom < 1.0f) {
        zoom = 1.0f;
    }
    /* The cross lines through the middle of the screen (red, see-through). */
    line.x0 = 0;
    line.y0 = 224;
    line.x1 = flPs2State.width;
    line.y1 = 224;
    line.color = 0xA0C00000;
    Sprite2D_DrawRectGame(&line);
    line.x0 = flPs2State.width / 2;
    line.y0 = 0;
    line.x1 = flPs2State.width / 2;
    line.y1 = 448;
    Sprite2D_DrawRectGame(&line);
    gMapDefinition->areaName[0] = 0;
    gMapDefinition->roomName[0] = 0;
    /* Where the map's origin goes on screen, so the place looked at is in the middle; then the floor and its doors. */
    x = 320 - (s32)(gMapDefinition->panX * gMapDefinition->magnify) -
        (s32)(gMapDefinition->centreX * gMapDefinition->magnify);
    y = 224 - (s32)(gMapDefinition->panY * gMapDefinition->magnify) -
        (s32)(gMapDefinition->centreY * gMapDefinition->magnify);
    Map_DrawFloor(gMapDefinition->floor, x, y, gMapDefinition->zoom,
                  gMapDefinition->floorScale * gMapDefinition->magnify);
    send_item_icon_packets();
#ifndef VERSION_F2
    flSetRenderState(RS_TEX_FILTER, 0x10000);
    flSetRenderState(RS_ZWRITE, 0);
    set_blend_mode(4, 5);
#endif
    Map_DrawDoors(gMapDefinition->floor, x, y, gMapDefinition->zoom,
                  gMapDefinition->floorScale * gMapDefinition->magnify);
#ifdef VERSION_F2
    SET_UP_SPRITES();
#endif
    /* The position records' icons in the rooms drawn. */
    DRAW_RECORD_ICONS(under, icon);
    /* On the player's floor: the arrow, its two triangles turned to the character's facing (0x10000 is one full
       turn). */
    if (gMapDefinition->floor == gMapDefinition->here) {
        sx = flPs2State.width / 640.0f;
        turn = 6.2831855f * ((gPlayers[gGame.playerNo].rot[1] + 0x4000) & 0xFFFF) / 65536.0f;
        flReloadTexture(1, &D_00723EB4[1]);
        flSetRenderState(RS_TEXTURE, D_00723EB4[1]);
        px = x + (s32)(gMapDefinition->centreX * gMapDefinition->magnify);
        py = (s16)(y + (s32)(gMapDefinition->centreY * gMapDefinition->magnify));
        for (i = 0; i < 2; i++) {
            arrow = gMapArrow[i];
            in = &arrow.x0;
            if (gMapDefinition->sizeStep == 2) {
                arrow.x0 = arrow.x0 * zoom;
                arrow.y0 = arrow.y0 * zoom;
                arrow.x1 = arrow.x1 * zoom;
                arrow.y1 = arrow.y1 * zoom;
                arrow.x2 = arrow.x2 * zoom;
                arrow.y2 = arrow.y2 * zoom;
            }
            for (j = 0, out = in; j < 3; j++) {
                at[0] = in[0];
                at[1] = in[1];
                at[2] = 0.0f;
                in += 2;
                flvecRotZ(at, turn);
                flvecRotX(at, 3.1415927f);
                out[0] = sx * (px + at[0]);
                out[1] = py + (s16)at[1];
                out += 2;
            }
            /* Off screen (with a 20-pixel edge): stop. */
            if (arrow.x0 < -20 || arrow.x0 > 660 || arrow.y0 < -20 || arrow.y0 > 470) {
                break;
            }
            Sprite2D_DrawTexTriGame(&arrow);
        }
    }
    set_blend_mode(4, 5);
    /* The four player marks: 0 a player in a room drawn, 1 another state, 2 that one blinking, 3 a blinking mark for a
       player elsewhere (the blinking ones change picture every 4 frames). */
    e = &gMenuIcons[((gMapDefinition->blink & 0xC) >> 2) + 62];
    markTex[3] = D_00723EB4[e->page];
    SET_ICON(mark[3], e);
    mark[3].color = -1;
    f = &gMenuIcons[((gMapDefinition->blink & 0xC) >> 2) + 66];
    markTex[2] = D_00723EB4[f->page];
    SET_ICON(mark[2], f);
    mark[2].color = -1;
    f = &gMenuIcons[66];
    markTex[1] = D_00723EB4[f->page];
    SET_ICON(mark[1], f);
    mark[1].color = -1;
    f = &gMenuIcons[61];
    markTex[0] = D_00723EB4[f->page];
    SET_ICON(mark[0], f);
    mark[0].color = -1;
    if (gMapDefinition->sizeStep == 2) {
        SCALE_ICON(mark[0], zoom);
        SCALE_ICON(mark[1], zoom);
        SCALE_ICON(mark[2], zoom);
        SCALE_ICON(mark[3], zoom);
    }
    /* Each other player: a blinking mark when they are not in a room drawn but have a mark shown; else their mark at
       their place. */
    for (p = 0; p < 4; p++) {
        if (p != gGame.playerNo) {
            if (gMapDefinition->playerAt[p] == 0xFF) {
                if (gMapDefinition->markShown[p] != 0 && MapView_ProjectPlayer(gMapDefinition, p, at) == 1) {
                    PLACE_ICON(mark[3], at);
                    flReloadTexture(1, &markTex[3]);
                    flSetRenderState(RS_TEXTURE, markTex[3]);
                    DRAW_IF_ON_SCREEN(mark[3]);
                }
            } else if (MapView_ProjectPlayer(gMapDefinition, p, at) == 1) {
                k = gMapDefinition->playerAt[p] - 1;
                if (k == 1 && gMapDefinition->markShown[p] != 0) {
                    k = 2;
                }
                at[0] *= gMapDefinition->magnify;
                at[1] *= gMapDefinition->magnify;
                flReloadTexture(1, &markTex[k]);
                flSetRenderState(RS_TEXTURE, markTex[k]);
                mark[k].x = (s16)at[0] + (s16)x;
                mark[k].y = (s16)at[1] + (s16)y;
                mark[k].x -= (s16)(mark[k].w / 2);
                mark[k].y -= (s16)(mark[k].h / 2);
                DRAW_IF_ON_SCREEN(mark[k]);
            }
        }
    }
    /* The button pictures, with the button style the player chose. */
    list = gMapSprites;
#ifdef VERSION_F1_PAL
    /* SLES_515.89 places the last ten pieces, the legend, by language: all ten get their x, and the second five,
       the words, their width and the width of their picture, which must not pass the texture's edge. */
    n = count_sprites(gMapSprites) - 10;
#else
    n = count_sprites(gMapSprites);
#endif
    for (i = 0; i < n; i++, list++) {
        ui = *list;
        if (ui.id == 24) {
            ui.id = gMapButtonIcons[gOptions.buttonType];
        }
        draw_ui_sprites(&ui, 1, -1);
    }
#ifdef VERSION_F1_PAL
    legendX = &ui.x;
    legendW = &ui.w;
    for (; i < n + 10; i++) {
        ui = *list;
        *legendX = gMapLegendX[gOptions.language * 10 + (i - n)];
        list++;
        if (i >= n + 5) {
            col = i - (n + 5);
            *legendW = gMapLegendW[gOptions.language * 5 + col];
            wide = gMapLegendPictureW[gOptions.language * 5 + col];
            word = &gMenuIcons[ui.id];
            if (wide + word->u > 0x80) {
                wide = 0x80 - word->u;
            }
            word->w = wide;
        }
        draw_ui_sprites(&ui, 1, -1);
    }
#endif
    /* More than one floor: the floor buttons and the floor's name (File 2 not while Jim is in the underbelly's room
       4). */
    if (gMapDefinition->nused > 1) {
#ifdef VERSION_F2
        if (is_jim_in_underbelly_room_4() == 0)
#endif
        {
            list = gMapFloorSprites;
            n = count_sprites(gMapFloorSprites);
            for (i = 0; i < n; i++, list++) {
                ui = *list;
                if (ui.id == 23) {
                    ui.id = gMapFloorButtonIcons[gOptions.buttonType];
                }
                draw_ui_sprites(&ui, 1, -1);
            }
            set_active_font_draw_order(-2);
            set_font_square_size(18);
            set_active_font_palette_index(0);
            set_active_font_packed_rgba(0x80808080);
            n = strlen(gMapDefinition->floorName);
            if (n != 0) {
                set_active_font_cursor_xy((MAP_NAME_WIDTH - n * 9) / 2 + 260, 372);
                draw_text_at_cursor((char *)gMapDefinition->floorName);
            }
        }
    }
    /* The record icons again, on top. */
    DRAW_RECORD_ICONS(over, last);
    /* The area's name at the top, then the room's name under it, then the border. */
    set_active_font_draw_order(-2);
    set_font_square_size(24);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80508080);
    n = strlen(gMapDefinition->areaName);
    if (n != 0) {
        set_active_font_cursor_xy((352 - n * 12) / 2 + 144, 30);
        draw_text_at_cursor((char *)gMapDefinition->areaName);
    }
    set_font_square_size(20);
    set_active_font_packed_rgba(0x80808080);
    n = strlen(gMapDefinition->roomName);
    if (n != 0) {
        set_active_font_cursor_xy((212 - n * 10) / 2 + 214, 67);
        draw_text_at_cursor((char *)gMapDefinition->roomName);
    }
    draw_menu_border();
    flSetRenderState(RS_ZWRITE, 1);
    set_blend_mode(4, 5);
}
