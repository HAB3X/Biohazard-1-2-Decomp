/* BOTH GAMES | game > game flow > room change > result_screen_draw_event_list.c */
/* Draws a page of the events list: its panels, a heading with the completion rate, and up to eight event names
   from the first one shown. */

#include "result_screen_draw_event_list_decls.h"

/* Draws a page of the events list: its panels, a heading with the completion rate, and up to eight event names from
   the first one shown.
   Both games. */
void ResultScreen_DrawEventList(void) {
    char text[64];
    s32 item;
    s32 i;
#ifdef VERSION_F2
    s32 end;
    u8 *name;
    s32 page;
#endif
    s32 x;
    s32 y;
#ifndef VERSION_F2
    s32 end;
    u8 *name;
#endif
    s16 *pos;
#ifdef VERSION_F2
    char **texts;
#else
    s32 page;
#endif

    ResultScreen_DrawFrame();
    ScreenSprites_Draw(D_006DA0B0, 1, 0xFFB712FF, 0);
    ScreenSprites_Draw(D_006DA0BC, 8, 0xFF2006C0, 0);
    ScreenSprites_Draw(D_006DA11C, 0x20, -1, 0);
    if (gResultWork->first > 0) {
        ScreenSprites_Draw(D_006DA29C, 1, -1, 0);
    }
    if (gResultWork->first + 8 < gResultWork->count) {
        ScreenSprites_Draw(D_006DA2A8, 1, -1, 0);
    }
    ResultScreen_DrawCursor();
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
#ifdef VERSION_F2
    texts = get_results_heading_group(0);
#endif
    set_font_square_size(0x14);
    set_active_font_packed_rgba(gResultTextColor[0]);
    pos = D_006DA2C0;
#ifdef VERSION_F2
    if (gOptionsLanguage[0] == 0) {
        sprintf(text, D_00752640, texts[12], Score_GetEventsFoundPercent() & 0xFF);
    } else {
        sprintf(text, D_00752650, texts[12], Score_GetEventsFoundPercent() & 0xFF);
    }
    {
        s32 left = pos[0];
        s32 top = pos[1];

        pos += 2;
        set_active_font_cursor_xy(left, top);
    }
#else
    sprintf(text, D_0070ABD0, Score_GetEventsFoundPercent() & 0xFF);
    pos += 2;
    set_active_font_cursor_xy(D_006DA2C0[0], D_006DA2C2[0]);
#endif
    draw_text_at_cursor(text);
    set_font_square_size(0x12);
    i = gResultWork->first;
    page = gResultWork->page;
    end = i + 8;
    while (i < end) {
        item = gResultWork->items[i];
        if (item == -1) {
            break;
        }
        x = pos[0];
        y = pos[1];
        pos += 2;
        name = ResultScreen_DecodeLine(page, item);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor((char *)name);
        i++;
    }
    flSetRenderState(0x6C, 1);
}
