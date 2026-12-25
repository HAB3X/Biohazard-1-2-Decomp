/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > html tags > form_tags.c */
/* NETWK.BIN: the tags of forms (the boxes, lists and buttons a web page asks the player to fill in): <FORM>, <INPUT>,
   <SELECT> and <OPTION>. The lobby's page reader runs each handler when it meets that tag (or one of its attributes,
   such as SIZE=) while it lays out a web page from the server; a page is read twice, once to measure and once to draw.
   tagAct_N is Capcom's name for the handler of tag number N in its table. From Monster Hunter's decomp (mh1-xbox, MIT
   licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; LICENSES/borrowed-mh1.txt):
   src/lobby/f/lb_z112.c, src/lobby/f/lb_s02.c, src/lobby/f/lb_s10.c, src/lobby/f/lb_aq.c, src/lobby/f/lb_z95.c,
   src/lobby/f/lb_z113.c, src/lobby/f/lb_z88.c, src/lobby/f/lb_z73.c, src/lobby/f/lb_z74.c, src/lobby/f/lb_z65.c. From
   Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_link_font_select_tags.c. Some names are still listed by
   address or under another name; a #define gives each the name used here.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "html_tag_handlers.h"
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
#include "online_lobby_web_pages_drawing_decls.h"
#include "form_tags_decls.h"

void reset_input_record(void);

/* </FORM>: ends the line, as </DL> does (inside a table only when the innermost part open is a cell). Runs when the
   page reader meets </FORM>.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FE260
s32 end_form_tag(u8 **cur, u8 *text) {
    u8 depth;
    u8 kind;

    tagoutprintf6(text);
    depth = gHtml->tableDepth;
    if (depth != 0) {
        kind = gHtml->cells[gHtml->cellStack[depth]].kind;
        if (kind == HTML_CELL_TH || kind == HTML_CELL_TD) {
            if (gHtml->lines[gHtml->lineNo - 1].w != 0) {
                tagoutprintf4(text);
            }
        }
    } else if (gHtml->lines[gHtml->lineNo - 1].w != 0) {
        tagoutprintf4(text);
    }
    return 0;
}

/* The ">" that ends <FORM ...>: on the drawing pass, outside a web-page frame, starts the form with its address and its
   way of sending (stockActionURL). Runs when the page reader reaches it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FED80
s32 finish_form_tag(u8 **cur, u8 *text) {
    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        stockActionURL((u8 *)gHtml->form.action, gHtml->form.post);
    }
    return 0;
}

/* tagAct_034: tagAct_ stands for web page, handle HTML tag.
   <INPUT ...>: ends the text before it and clears the field's attributes, ready for the ones that follow.
   Runs when the lobby's web browser reads that tag in a page.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FE1D0 (an address MH1's symbols also give start_image_with_attributes_tag; that one clears a picture
// tagAct_034: tagAct_ stands for web page, handle HTML tag.
// record, this one an input record)
// Games: Both games.
// Versions: Japanese; not in File 1's PAL release.
s32 tagAct_034(u8 **cur, u8 *text) {
    tagoutprintf3(text);
    reset_input_record();
    return 0;
}

/* tagAct_144: tagAct_ stands for web page, handle HTML tag.
   <INPUT SIZE=n>: the field's width in letters; 16 when n is 0.
   Runs when the lobby's web browser reads that tag in a page.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FEEB0
s32 tagAct_144(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    gHtml->input.size = get_numeric_parameter2(buf);
    if (gHtml->input.size == 0) {
        gHtml->input.size = 16;
    }
    return 0;
}

/* <INPUT MAXLENGTH=n>: the most letters the field takes; 256 when n is missing, 0 or more than 256.
   Runs when the lobby's web browser reads that tag in a page.
   Name: worked out from what it does.

   Code note: n is cut back to a number from 0 to 65,535 once more before the comparison, as the original does.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FEF00
s32 read_input_maxlength_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];
    u16 *maxLength;
    u16 n;

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    gHtml->input.maxLength = get_numeric_parameter2(value);
    maxLength = &gHtml->input.maxLength;
    n = gHtml->input.maxLength;
    if (n != 0) {
        if ((n & 0xFFFF) > 0x100) {
            *maxLength = 0x100;
        }
    } else {
        *maxLength = 0x100;
    }
    return 0;
}

/* Ends the <OPTION> that is open, if any: its text becomes an entry of the list. The option tags run it first.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FF0A0
void Option_tag_close_check(u8 *text) {
    if (gHtml->select.inOption != 0) {
        add_dropdown_option_text(text);
        gHtml->select.inOption = 0;
    }
}

/* <OPTION>: ends the one before it and opens a new entry without a value.
   Runs when the lobby's web browser reads that tag in a page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FF0E0
s32 start_option_tag(u8 **cur, u8 *text) {
    Option_tag_close_check(text);
    gHtml->select.inOption = 1;
    memset(&gHtml->option, 0, sizeof(gHtml->option));
    gHtml->textLen = 0;
    *text = 0;
    return 0;
}

/* <OPTION ...>: ends the one before it and opens a new entry, ready for its attributes.
   Runs when the lobby's web browser reads that tag in a page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FF140
s32 start_option_with_attributes_tag(u8 **cur, u8 *text) {
    Option_tag_close_check(text);
    gHtml->select.inOption = 1;
    memset(&gHtml->option, 0, sizeof(gHtml->option));
    return 0;
}

/* <OPTION SELECTED>: marks the entry as the one the list starts on.
   Runs when the lobby's web browser reads that tag in a page.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007464E0
s32 Html_AttrOptionSelected(u8 **cur, u8 *text) {
    gHtml->option.selected = 1;
    return 0;
}

/* tagAct_202: tagAct_ stands for web page, handle HTML tag.
   </OPTION>: the entry's text becomes an entry of the list.
   Runs when the lobby's web browser reads that tag in a page.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FF1D0
s32 tagAct_202(u8 **cur, u8 *text) {
    add_dropdown_option_text(text);
    gHtml->select.inOption = 0;
    return 0;
}

/* tagAct_203: tagAct_ stands for web page, handle HTML tag.
   <SELECT>: ends the text before it and starts a drop-down list without a name.
   Runs when the lobby's web browser reads that tag in a page.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FF630
s32 tagAct_203(u8 **cur, u8 *text) {
    tagoutprintf3(text);
    memset(&gHtml->select, 0, sizeof(gHtml->select));
    Disp_Start_PullDown();
    return 0;
}

/* tagAct_037: tagAct_ stands for web page, handle HTML tag.
   <SELECT ...>: ends the text before it and clears the list's attributes.
   Runs when the lobby's web browser reads that tag in a page.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FF670
s32 tagAct_037(u8 **cur, u8 *text) {
    tagoutprintf3(text);
    memset(&gHtml->select, 0, sizeof(gHtml->select));
    return 0;
}

/* tagAct_200: tagAct_ stands for web page, handle HTML tag.
   The ">" that ends <SELECT ...>: starts the drop-down list.
   Runs when the browser reads the end of a <SELECT ...> tag; the player sees a drop-down list on the page.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_200(void) {
    Disp_Start_PullDown();
    return 0;
}

/* tagAct_201: tagAct_ stands for web page, handle HTML tag.
   </SELECT>: ends the last entry and the list.
   Runs when the lobby's web browser reads that tag in a page.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FF700
s32 tagAct_201(u8 **cur, u8 *text) {
    Option_tag_close_check(text);
    Disp_End_PullDown();
    gHtml->textLen = 0;
    *text = 0;
    return 0;
}

/* Clears <INPUT>'s attributes to their starting values: 256 letters at the most, 30 by 30 dots. tagAct_034 runs it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00604990
void reset_input_record(void) {
    memset(&gHtml->input, 0, sizeof(gHtml->input));
    gHtml->input.maxLength = 256;
    gHtml->input.width = gHtml->input.height = 30;
}

/* tagAct_133: tagAct_ stands for web page, handle HTML tag.
   <FORM ...>: ends the line before the form and clears the form's attributes.
   Runs when the lobby's web browser reads that tag in a page.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_133(u8 **cur, u8 *text) {
    tagoutprintf6(text);
    memset(&gHtml->form, 0, sizeof(gHtml->form));
    return 0;
}

/* tagAct_130: tagAct_ stands for web page, handle HTML tag.
   <FORM ACTION=...>: keeps the address the form is sent to.
   Runs when the lobby's web browser reads that tag in a page.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_130(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->form.action, sizeof(gHtml->form.action));
    return 0;
}

/* <FORM METHOD=...>: the form sends its fields by POST (inside the request, not in its address) when the value starts
   with POST.
   Runs when the lobby's web browser reads that tag in a page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 read_form_method_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter2(cur, value, HTML_ATTR_MAX);
    if (strncmp(value, &gHtmlPostWord, 4) == 0) {
        gHtml->form.post = 1;
    }
    return 0;
}

/* tagAct_141: tagAct_ stands for web page, handle HTML tag.
   <INPUT TYPE=...>: looks the kind of field up in the table of 72 kinds (text, password, button, radio and so on).
   Runs when the lobby's web browser reads that tag in a page.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_141(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    gHtml->input.type = Html_LookupKeyword(value, input_type_dat, 72);
    return 0;
}

/* tagAct_142: tagAct_ stands for web page, handle HTML tag.
   <INPUT NAME=...>: keeps the field's name, which is sent with its value.
   Runs when the lobby's web browser reads that tag in a page.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_142(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->input.name, sizeof(gHtml->input.name));
    return 0;
}

/* tagAct_1401: tagAct_ stands for web page, handle HTML tag.
   <INPUT SRC=...>: keeps the name of an image button's picture.
   Runs when the lobby's web browser reads that tag in a page.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_1401(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->input.src, sizeof(gHtml->input.src));
    return 0;
}

/* tagAct_1402: tagAct_ stands for web page, handle HTML tag.
   <INPUT WIDTH=...>: keeps an image button's width in dots.
   Runs when the lobby's web browser reads that tag in a page.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_1402(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    gHtml->input.width = get_numeric_parameter2(value);
    return 0;
}

/* tagAct_1403: tagAct_ stands for web page, handle HTML tag.
   <INPUT HEIGHT=...>: keeps an image button's height in dots.
   Runs when the lobby's web browser reads that tag in a page.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_1403(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    gHtml->input.height = get_numeric_parameter2(value);
    return 0;
}

/* tagAct_160: tagAct_ stands for web page, handle HTML tag.
   <OPTION VALUE=...>: keeps the value the entry sends.
   Runs when the lobby's web browser reads that tag in a page.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_160(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->option.value, sizeof(gHtml->option.value));
    return 0;
}

/* tagAct_150: tagAct_ stands for web page, handle HTML tag.
   <SELECT NAME=...>: keeps the drop-down list's name.
   Runs when the lobby's web browser reads that tag in a page.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_150(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->select.name, sizeof(gHtml->select.name));
    return 0;
}

/* <INPUT VALUE=...>: keeps the field's starting value, with its entities (such as &amp;) turned into letters.
   Runs when the lobby's web browser reads that tag in a page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 read_input_value_attribute(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->input.value, sizeof(gHtml->input.value));
    check_special_character(gHtml->input.value);
    return 0;
}

/* <INPUT ALT=...>: keeps an image button's stand-in text, with its entities turned into letters.
   Runs when the lobby's web browser reads that tag in a page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 read_input_alt_attribute(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->input.alt, sizeof(gHtml->input.alt));
    check_special_character(gHtml->input.alt);
    return 0;
}
