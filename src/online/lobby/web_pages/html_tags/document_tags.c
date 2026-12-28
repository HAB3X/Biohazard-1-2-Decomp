/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > html tags > document_tags.c */
/* NETWK.BIN: the web browser's handlers for the tags of the page itself (a tag is a word in angle brackets in a web
   page's HTML): <HTML>, <HEAD>, <TITLE>, <BASE>, <META> and <BODY>, with their settings. The browser's page reader runs
   each one from its tag tables when it meets the tag or one of its settings. The reader goes over a page twice, once to
   measure it and once to draw it (the drawing pass); some handlers act only on the drawing pass. Each answers 0 (go on
   reading).

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z67.c, src/lobby/f/lb_z71.c, src/lobby/f/lb_z37.c, src/lobby/f/lb_s08.c,
   src/lobby/f/lb_z122.c, src/lobby/f/lb_z115.c, src/lobby/f/lb_s17.c, src/lobby/f/lb_z125.c.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_text_tags.c.

   Some names are still listed by address or under another name; a #define gives each the name used here.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "html_tag_handlers.h"
#include "document_tags_decls.h"

char *strcpy(char *dst, const char *src);
s32 tagAct_120(u8 **cur, u8 *text);
void apply_body_settings(void);
void stockBgImage(char *name);

/* Does nothing: the handler for tags the browser skips (<!-- comments, <HTML ...>, <MAP ...> and some ends).
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH2 0x00744E80
s32 tagAct_000(u8 **cur, u8 *text) {
    return 0;
}

/* <HTML>, or the ">" of <HTML ...>: starts the page at its top left, with no text yet, black text ("#000000",
   lit_457_006677A0) and blue links ("#0000FF", lit_458_006677A8).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FDC70
s32 start_html_tag(u8 **cur, u8 *text) {
    gHtml->textLen = 0;
    *text = 0;
    gHtml->pen.left = 0;
    gHtml->pen.h = 0;
    gHtml->pen.x = 0;
    gHtml->pen.runX = 0;
    gHtml->pen.y = 0;
    gHtml->pen.runY = 0;
    gHtml->pen.lineUsed = 0;
    gHtml->lineLen = 0;
    strcpy(gHtml->textColor, lit_457_006677A0);
    strcpy(gHtml->linkColor, lit_458_006677A8);
    return 0;
}

/* tagAct_040: tagAct_ stands for web page, handle HTML tag.
   </HTML> and </BODY>: lays out the text still waiting.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FE580 (an address MH1's symbols also give tagAct_210 and tagAct_047; this one calls tagoutprintf4)
s32 tagAct_040(u8 **cur, u8 *text) {
    tagoutprintf4(text);
    return 0;
}

/* <HEAD>, </HEAD>, <TITLE>, <BASE>, <BODY ...>, and the ends of <SCRIPT>, <STYLE>, <DIV ...> and <OPTION ...>: drops
   the text read so far, so it is not shown.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 discard_text_read(u8 **cur, u8 *text) {
    gHtml->textLen = 0;
    *text = 0;
    return 0;
}

/* tagAct_210: tagAct_ stands for web page, handle HTML tag.
   </TITLE>: shows the text read as the page's title (in the browser's title line), through Disp_Title.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FE580 (an address MH1's symbols also give tagAct_040 and tagAct_047; this one calls Disp_Title)
s32 tagAct_210(u8 **cur, u8 *text) {
    Disp_Title(text);
    return 0;
}

/* <BASE HREF=...>: on the drawing pass, outside a web-page frame, keeps the address the page's links start from.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FDDC0
s32 read_base_href_attribute(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        stockBaseURL(buf);
    }
    return 0;
}

/* tagAct_125: tagAct_ stands for web page, handle HTML tag.
   <BODY>: drops the text read so far and sets the page's normal font and colours.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FEBB0
s32 tagAct_125(u8 **cur, u8 *text) {
    gHtml->textLen = 0;
    *text = 0;
    tagAct_120(cur, text);
    return 0;
}

/* tagAct_120: tagAct_ stands for web page, handle HTML tag.
   The ">" of <BODY ...>: sets the page's font and the colours its settings gave.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FECA0
s32 tagAct_120(u8 **cur, u8 *text) {
    apply_body_settings();
    return 0;
}

/* CONTENT=... in <META ...>, when the tag is a refresh: the seconds to wait before the next page loads.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FF7C0
s32 read_meta_content_attribute(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    if (gHtml->meta.refresh != 0) {
        get_tag_in_parameter3(cur, buf, HTML_ATTR_MAX);
        gHtml->meta.seconds = get_numeric_parameter2(buf);
    }
    return 0;
}

/* tagAct_304: tagAct_ stands for web page, handle HTML tag.
   URL=... in <META ...>, when the tag is a refresh: the next page's address.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FF800
s32 tagAct_304(u8 **cur, u8 *text) {
    if (gHtml->meta.refresh != 0) {
        get_tag_in_parameter(cur, gHtml->meta.url, HTML_ATTR_MAX);
    }
    return 0;
}

/* The ">" of <META ...>: when the tag is a refresh outside a web-page frame, asks for the next page after its wait.
   That is on the drawing pass, or on either pass when the wait is 0 seconds.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FF830
s32 finish_meta_tag(u8 **cur, u8 *text) {
    if (gHtml->meta.refresh != 0 && gHtml->inFrame == 0) {
        if (gHtml->measure == HTML_PASS_DRAW) {
            stockMetaRefresh(gHtml->meta.seconds, gHtml->meta.url);
        } else if (gHtml->meta.seconds == 0) {
            stockMetaRefresh(gHtml->meta.seconds, gHtml->meta.url);
        }
    }
    return 0;
}

/* Sets the page's font (normal size, bold as before) and the colours of its text, background and links, from what
   <BODY> gave (a colour that cannot be read keeps the one before). On the drawing pass, outside a web-page frame, it
   also sets the page's background colour and picture.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00604BD0
void apply_body_settings(void) {
    u8 bold;
    s32 color;

    bold = gHtml->bold;
    gHtml->fontDepth = 0;
    gHtml->fontSize[gHtml->fontDepth] = HTML_FONT_SIZE_BASE;
    color = get_numeric_parameter5(gHtml->textColor);
    if (color >= 0) {
        gHtml->fontColor[gHtml->fontDepth] = color;
    }
    color = get_numeric_parameter5(gHtml->bgColor);
    if (color >= 0) {
        gHtml->bgColorValue = color;
    }
    color = get_numeric_parameter5(gHtml->linkColor);
    if (color >= 0) {
        gHtml->linkColorValue = color;
    }
    DispFontSize(bold);
    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        stockBgColor(gHtml->bgColorValue);
        stockBgImage(gHtml->background);
    }
}

/* tagAct_121: tagAct_ stands for web page, handle HTML tag.
   BGCOLOR=... in <BODY ...>: keeps the page's background colour (as text) for the tag's end.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_121(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->bgColor, sizeof(gHtml->bgColor));
    return 0;
}

/* tagAct_122: tagAct_ stands for web page, handle HTML tag.
   BACKGROUND=... in <BODY ...>: keeps the name of the page's background picture.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_122(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->background, sizeof(gHtml->background));
    return 0;
}

/* tagAct_123: tagAct_ stands for web page, handle HTML tag.
   TEXT=... in <BODY ...>: keeps the colour of the page's text (as text).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_123(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->textColor, sizeof(gHtml->textColor));
    return 0;
}

/* tagAct_124: tagAct_ stands for web page, handle HTML tag.
   LINK=... in <BODY ...>: keeps the colour of the page's links (as text).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_124(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->linkColor, sizeof(gHtml->linkColor));
    return 0;
}

/* tagAct_300: tagAct_ stands for web page, handle HTML tag.
   <META ...>: clears the refresh settings before its settings are read.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_300(void) {
    memset(&gHtml->meta, 0, sizeof(gHtml->meta));
    return 0;
}

/* HTTP-EQUIV=... in <META ...>: marks the tag as a refresh when the value starts with REFRESH.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 read_meta_http_equiv_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter2(cur, value, HTML_ATTR_MAX);
    if (strncmp(value, &gHtmlRefreshWord, 7) == 0) {
        gHtml->meta.refresh = 1;
    }
    return 0;
}

/* A text this file uses. */
char gHtmlRefreshWord[] = "REFRESH";
