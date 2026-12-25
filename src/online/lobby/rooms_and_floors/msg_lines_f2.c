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

/* MsgText_DrawLine: writes one line of a lobby message at a place on screen. If the line holds the gap mark "%s"
   (D_005F1ED0), the gap is filled with "1" (D_005F1EE0) in colour 3, then the colour goes back to 7: the colour tags
   "<C3>" and "<C7>" go round it. In the Japanese text (language 0) the 1 is first widened to a full-width letter.
   In: x and y, the place; msg, the line.
   Name: worked out from what it does.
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
        /* The part before the gap, the colour tag, then (past the two letters of "%s") the 1 and the tag back. */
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
   lines, the list of lines (the list ends where there is no line, NULL); y, how far down the first goes. A line with
   no text in it is not drawn but keeps its space. The letters are 20 dots, in the plain grey-white colour
   (0x80808080), each line centred on the 640-dot screen (0x280) at 10 dots a letter.
   Name: worked out from what it does.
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
