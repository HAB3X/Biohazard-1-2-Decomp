/* FILE 2 ONLY | online > lobby > rooms and floors > msg_lines_f2.c */
/* NETWK.BIN, File 2: a centred list of message lines in which a mark stands for the converted text D_005F1EE0.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "options.h"
#include "netwk_lobby_screens.h"
#include "engine_drawing_decls.h"
#include "online_lobby_friends_and_mail_decls.h"
#include "msg_lines_f2_decls.h"

void Font_SetHalfType(s32);
s32 measure_text_width(char *);

/* MsgText_DrawLine: writes one line of a lobby message at a place on screen. If the line has the marker D_005F1ED0
   in it, the marker is replaced by the fixed word D_005F1EE0 wrapped between two short texts (in Japanese the word
   is first widened to full-width letters). In: x and y, the place; msg, the line.
   Games: File 2 only.
   Versions: Japanese. */
void MsgText_DrawLine(s16 x, s16 y, char *msg) {
    char name[16];
    char word[16];
    char out[128];
    char line[128];
    char *p;
    char *rest;

    out[0] = 0;
    rest = line;
    strcpy(rest, msg);
    if ((p = strstr(rest, D_005F1ED0)) != NULL) {
        *p = 0;
        strcat(out, rest);
        strcat(out, D_005F1ED8);
        rest = p + 2;
        strcpy(word, D_005F1EE0);
        if (gOptions.language == 0) {
            Text_WidenToDoubleByte(word, name);
        } else {
            strcpy(name, word);
        }
        strcat(out, name);
        strcat(out, D_005F1EE8);
    }
    strcat(out, rest);
    draw_tagged_text_line(x, y, out, 0);
}

/* MsgText_DrawCentred: writes several lines of a lobby message, each centred on the screen, 20 dots apart. In:
   lines, the list of lines (an empty entry ends it); y, how far down the first goes. Empty lines are skipped but
   keep their space.
   Games: File 2 only.
   Versions: Japanese. */
void MsgText_DrawCentred(char **lines, s32 y) {
    s32 w;
    s32 x;

    Font_DoNothing();
    Font_SetHalfType(1);
    set_font_glyph_sizes(0x14, 0x14);
    set_second_font_clut(0);
    set_second_font_color(0x80808080);
    for (; *lines != NULL; y += 0x14, lines++) {
        w = measure_text_width(*lines);
        x = (0x280 - w * 0xA) / 2;
        if (w != 0) {
            MsgText_DrawLine(x, y, *lines);
        }
    }
    Font_EndText();
}
