/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > html tags > link_and_image_tags.c */
/* NETWK.BIN: the web browser's handlers for the tags of links and pictures (a tag is a word in angle brackets in a web
   page's HTML): <A> (a link), <IMG> (a picture), and <MAP> and <AREA> (an image map: parts of a picture that work as
   links), with their settings. The browser's page reader runs each one from its tag tables when it meets the tag or one
   of its settings. Each answers 0 (go on reading).

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z74.c, src/lobby/f/lb_s16.c, src/lobby/f/lb_z140.c, src/lobby/f/lb_s09.c,
   src/lobby/f/lb_z94.c.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_image_tags.c.

   Some names are still listed by address or under another name; a #define gives each the name used here.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */

#define gToUpper gAreaToUpper

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "html_tag_handlers.h"
#include "netwk_lobby_screens.h"
#include "link_and_image_tags_decls.h"

/* <IMG> with no settings: lays out the text before it, then the picture at once, at the standard 30 by 30 dots.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00745830
// src: MH1 0x005FE5A0
s32 start_image_tag(u8 **cur, u8 *text) {
    tagoutprintf3(text);
    reset_image_record();
    Layout_Image();
    return 0;
}

/* tagAct_103: tagAct_ stands for web page, handle HTML tag.
   The ">" of <IMG ...>: lays out the picture with the settings read.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007459B0
s32 tagAct_103(u8 **cur, u8 *text) {
    Layout_Image();
    return 0;
}

/* tagAct_700: tagAct_ stands for web page, handle HTML tag.
   NAME=... in <MAP ...>: keeps the image map's name, for the areas that follow.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FE740
s32 tagAct_700(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->mapName, HTML_ATTR_MAX);
    return 0;
}

/* tagAct_701: tagAct_ stands for web page, handle HTML tag.
   </MAP>: the image map ends; its name is cleared.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FE770
s32 tagAct_701(u8 **cur, u8 *text) {
    memset(gHtml->mapName, 0, sizeof(gHtml->mapName));
    return 0;
}

/* The ">" of <AREA ...>: when its shape is a rectangle (RECT, in any letter case), adds it to the image map as a link.
   Other shapes are left out.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00745D50
s32 Html_TagAreaEnd(u8 **cur, u8 *text) {
    s32 i;

    for (i = 0; i < 16; i++) {
        gHtml->area.shape[i] = gToUpper[(u8)gHtml->area.shape[i]];
    }
    if (strcmp(gHtml->area.shape, gHtmlShapeRect) == 0) {
        Layout_MapArea();
    }
    return 0;
}

/* tagAct_031: tagAct_ stands for web page, handle HTML tag.
   <A ...>: a link starts; lays out the text before it.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FF200
s32 tagAct_031(u8 **cur, u8 *text) {
    gHtml->link = HTML_LINK_NONE;
    tagoutprintf3(text);
    return 0;
}

/* HREF=... in <A ...>: where the link goes: a place in this page when it starts with "#", else another page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FF230
s32 read_link_href_attribute(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    if ((u8)buf[0] == '#') {
        gHtml->link = HTML_LINK_LOCAL;
        strcpy(gHtml->anchor, buf);
    } else {
        gHtml->link = HTML_LINK_URL;
        strcpy(gHtml->href, buf);
    }
    return 0;
}

/* tagAct_172: tagAct_ stands for web page, handle HTML tag.
   NAME=... in <A ...>: marks a place in the page that links can go to.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FF2B0
s32 tagAct_172(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    gHtml->link = HTML_LINK_NAME;
    Set_AnchorName(buf);
    return 0;
}

/* Clears a picture's settings before they are read: 30 by 30 dots until WIDTH and HEIGHT say otherwise, and no source,
   text or map.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00603E30
void reset_image_record(void) {
    gHtml->imgWidth = gHtml->imgHeight = 30;
    memset(gHtml->imgSrc, 0, sizeof(gHtml->imgSrc));
    memset(gHtml->imgAlt, 0, sizeof(gHtml->imgAlt));
    memset(gHtml->imgUsemap, 0, sizeof(gHtml->imgUsemap));
}

/* <IMG ...> with settings: lays out the text before it and clears the picture's settings before they are read.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 start_image_with_attributes_tag(u8 **cur, u8 *text) {
    tagoutprintf3(text);
    reset_image_record();
    return 0;
}

/* tagAct_100: tagAct_ stands for web page, handle HTML tag.
   SRC=... in <IMG ...>: keeps the picture's name.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_100(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->imgSrc, sizeof(gHtml->imgSrc));
    return 0;
}

/* tagAct_101: tagAct_ stands for web page, handle HTML tag.
   WIDTH=... in <IMG ...>: keeps the width the picture is drawn at (dots).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_101(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    gHtml->imgWidth = get_numeric_parameter2(value);
    return 0;
}

/* tagAct_102: tagAct_ stands for web page, handle HTML tag.
   HEIGHT=... in <IMG ...>: keeps the height the picture is drawn at (dots).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_102(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    gHtml->imgHeight = get_numeric_parameter2(value);
    return 0;
}

/* tagAct_106: tagAct_ stands for web page, handle HTML tag.
   USEMAP=... in <IMG ...>: keeps the name of the image map the picture uses.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_106(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->imgUsemap, sizeof(gHtml->imgUsemap));
    return 0;
}

/* tagAct_710: tagAct_ stands for web page, handle HTML tag.
   <AREA ...>: clears the area's settings before they are read.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_710(void) {
    memset(&gHtml->area, 0, sizeof(gHtml->area));
    return 0;
}

/* tagAct_711: tagAct_ stands for web page, handle HTML tag.
   SHAPE=... in <AREA ...>: keeps the shape of the area (only RECT is used).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_711(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->area.shape, sizeof(gHtml->area.shape));
    return 0;
}

/* tagAct_713: tagAct_ stands for web page, handle HTML tag.
   HREF=... in <AREA ...>: keeps the address the area leads to.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_713(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->area.href, sizeof(gHtml->area.href));
    return 0;
}
