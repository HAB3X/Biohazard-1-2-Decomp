/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > html tags > text_tags.c */
/* NETWK.BIN: the web browser's handlers for the tags that change how text looks (a tag is a word in angle brackets in a
   web page's HTML, such as <B> for bold): <B>, <U>, <STRIKE>, <FONT>, <BIG>, <SMALL> and <H1> to <H6>. The browser's
   page reader runs each one from its tag tables when it meets the tag; most first lay out the text read before the tag
   (tagoutprintf3). Each answers 0 (go on reading).

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_s01.c, src/lobby/f/lb_z86.c, src/lobby/f/lb_z87.c, src/lobby/f/lb_dr2.c,
   src/lobby/f/lb_z129.c.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_text_tags.c, src/lobby/html_link_font_select_tags.c.

   Some names are still listed by address or under another name; a #define gives each the name used here.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "html_tag_handlers.h"
#include "netwk_lobby_screens.h"
#include "text_tags_decls.h"

u8 *strstr(const void *s, const void *sub);

/* <B> and <STRONG>: text is bold from here, in the open table cell or on the page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FDE10
s32 start_bold_tag(u8 **cur, u8 *text) {
    tagoutprintf3(text);
    if (gHtml->tableDepth != 0) {
        gHtml->cells[gHtml->curCell].bold = 1;
    } else {
        gHtml->bold = 1;
    }
    DispFontSize(1);
    return 0;
}

/* </B> and </STRONG>: text is no longer bold (a table's heading cell, <TH>, stays bold).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007450D0
s32 Html_TagEndB(u8 **cur, u8 *text) {
    u16 i;

    tagoutprintf3(text);
    if (gHtml->tableDepth != 0) {
        i = gHtml->curCell;
        if (gHtml->cells[i].kind == HTML_CELL_TH) {
            return 0;
        }
        gHtml->cells[i].bold = 0;
    } else {
        gHtml->bold = 0;
    }
    DispFontSize(0);
    return 0;
}

/* tagAct_042: tagAct_ stands for web page, handle HTML tag.
   <H1> to <H6>: a heading. Sets the font size for the heading's number (the digit of the tag's name, the letter just
   before the reader's place, looked up in gHeadingSizes), skips to the tag's ">" (lit_155_006676E0 holds ">") and
   starts a new line.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FE140
s32 tagAct_042(u8 **cur, u8 *text) {
    font_data_clear();
    gHtml->fontAttr.size[0] = gHeadingSizes[(u8)((*cur)[-1] - '0')] + '0';
    gHtml->fontAttr.size[1] = 0;
    *cur = strstr(*cur, lit_155_006676E0) + 1;
    tagoutprintf4(text);
    font_data_set();
    return 0;
}

/* tagAct_193: tagAct_ stands for web page, handle HTML tag.
   <FONT> with nothing in it: back to the normal font size, 3 (the text "3", lit_1389_006677C0).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FF510
s32 tagAct_193(u8 **cur, u8 *text) {
    font_data_clear();
    strcpy(gHtml->fontAttr.size, lit_1389_006677C0);
    font_data_set();
    return 0;
}

/* <FONT ...> with settings: lays out the text before it and starts a new font; its settings (colour, size) are read
   next.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007468A0
// src: MH1 0x005FF550
s32 start_font_with_attributes_tag(u8 **cur, u8 *text) {
    font_data_clear();
    tagoutprintf3(text);
    return 0;
}

/* The ">" that ends <FONT ...>: takes the colour and size just read into use.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FF5E0
s32 finish_font_tag(u8 **cur, u8 *text) {
    font_data_set();
    return 0;
}

/* tagAct_033: tagAct_ stands for web page, handle HTML tag.
   </FONT>, </SMALL> and </BIG>: back to the font used before.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00746950
// src: MH1-SYM lobby 0x005FF600
s32 tagAct_033(u8 **cur, u8 *text) {
    tagoutprintf3(text);
    Html_PopFont();
    return 0;
}

/* tagAct_602: tagAct_ stands for web page, handle HTML tag.
   <SMALL>: the font one size smaller (1 at the least).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FFCB0
s32 tagAct_602(u8 **cur, u8 *text) {
    u8 size;

    font_data_clear();
    tagoutprintf3(text);
    size = gHtml->fontSize[gHtml->fontDepth];
    if (size > 1) {
        size--;
    }
    gHtml->fontAttr.size[0] = size + '0';
    gHtml->fontAttr.size[1] = 0;
    font_data_set();
    return 0;
}

/* tagAct_603: tagAct_ stands for web page, handle HTML tag.
   <BIG>: the font one size bigger (7 at the most).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FFD20
s32 tagAct_603(u8 **cur, u8 *text) {
    u8 size;

    font_data_clear();
    tagoutprintf3(text);
    size = gHtml->fontSize[gHtml->fontDepth];
    if (size < HTML_FONT_SIZE_MAX) {
        size++;
    }
    gHtml->fontAttr.size[0] = size + '0';
    gHtml->fontAttr.size[1] = 0;
    font_data_set();
    return 0;
}

/* tagAct_028: tagAct_ stands for web page, handle HTML tag.
   <U>: what follows is underlined.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_028(u8 **cur, u8 *text) {
    tagoutprintf3(text);
    gHtml->underline = 1;
    return 0;
}

/* tagAct_029: tagAct_ stands for web page, handle HTML tag.
   </U>: stops underlining.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_029(u8 **cur, u8 *text) {
    tagoutprintf3(text);
    gHtml->underline = 0;
    return 0;
}

/* tagAct_038: tagAct_ stands for web page, handle HTML tag.
   <STRIKE>: what follows is struck out (a line through it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_038(u8 **cur, u8 *text) {
    tagoutprintf3(text);
    gHtml->strike = 1;
    return 0;
}

/* tagAct_039: tagAct_ stands for web page, handle HTML tag.
   </STRIKE>: stops striking out.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_039(u8 **cur, u8 *text) {
    tagoutprintf3(text);
    gHtml->strike = 0;
    return 0;
}

/* </H1> to </H6>: lays out the heading, ends its line and goes back to the font used before it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 end_heading_tag(u8 **cur, u8 *text) {
    tagoutprintf4(text);
    Html_PopFont();
    return 0;
}

/* tagAct_192: tagAct_ stands for web page, handle HTML tag.
   SIZE=... inside <FONT ...>: keeps the size's text, used when the tag ends.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_192(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->fontAttr.size, sizeof(gHtml->fontAttr.size));
    return 0;
}
