/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > html tags > line_and_paragraph_tags.c */
/* NETWK.BIN: the tags that start, indent or centre lines: <BR>, <P>, <HR>, <DL>, <DT>, <DD>, <PRE>, <CENTER> and <DIV>.
   The online lobby shows web pages from Capcom's server in its own small browser; a page is HTML text, and a tag (a
   word in angle brackets) says how the text after it is laid out. Each handler here runs when the browser's page
   builder reads its tag; cur points into the page's text after the tag's name (for its settings, the attributes),
   text is the text read before it. Each answers 0. Centring is counted: each <CENTER> or <DIV ALIGN=CENTER> adds one,
   each closing tag takes one back, in the table cell the text is in or on the page.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z67.c, src/lobby/f/lb_s02.c, src/lobby/f/lb_s03.c, src/lobby/f/lb_z109.c,
   src/lobby/f/lb_z75.c, src/lobby/f/lb_s11.c, src/lobby/f/lb_aq.c.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_table_tags.c.

   Some names are still listed by address or under another name; a #define gives each the name used here.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "html_tag_handlers.h"
#include "line_and_paragraph_tags_decls.h"

/* tagAct_047: web page, handle HTML tag 047.
   <BR>: ends the line.
   Runs when the browser reads <BR> in a lobby web page; the player sees the text go on at the next line.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FE580 (an address MH1's symbols also give tagAct_040 and tagAct_210; this one calls tagoutprintf4,
// tagAct_047: tagAct_ stands for web page, handle HTML tag.
// which ends the line; lay_out_text_for_tag's tagoutprintf3 does not)
// Games: Both games.
// Versions: Japanese; not in File 1's PAL release.
s32 tagAct_047(u8 **cur, u8 *text) {
    tagoutprintf4(text);
    return 0;
}

/* <CENTER>: lays out the text so far and centres what follows, in the table cell or on the page.
   Runs when the browser reads <CENTER>; the player sees the text after it centred.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FDFE0
s32 start_center_tag(u8 **cur, u8 *text) {
    HtmlState *html;
    HtmlCell *cell;
    u8 center;
    u8 depth;

    tagoutprintf6(text);
    html = gHtml;
    if (html->tableDepth != 0) {
        cell = &html->cells[html->curCell];
        center = cell->center;
        depth = center & 0xF;
        if (depth != 0xF) {
            depth += 1;
            cell->center = (center & 0xF0) | depth;
        }
        set_align_data(cell);
    } else {
        center = html->center;
        depth = center & 0xF;
        if (depth != 0xF) {
            depth += 1;
            html->center = (center & 0xF0) | depth;
        }
    }
    return 0;
}

/* tagAct_044: web page, handle HTML tag 044.
   </CENTER>: lays out the text so far and takes one <CENTER> back.
   Runs when the lobby's web browser reads that tag in a page.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FE0A0
s32 tagAct_044(u8 **cur, u8 *text) {
    HtmlState *html;
    HtmlCell *cell;
    u8 center;
    u8 depth;

    tagoutprintf6(text);
    html = gHtml;
    if (html->tableDepth != 0) {
        cell = &html->cells[html->curCell];
        center = cell->center;
        depth = center & 0xF;
        if (depth != 0) {
            depth -= 1;
            cell->center = (center & 0xF0) | depth;
        }
    } else {
        center = html->center;
        depth = center & 0xF;
        if (depth != 0) {
            depth -= 1;
            html->center = (center & 0xF0) | depth;
        }
    }
    return 0;
}

/* <DL>: ends the text before it, with an empty line unless the line above is one.
   Runs when the lobby's web browser reads that tag in a page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FE200
s32 start_definition_list_tag(u8 **cur, u8 *text) {
    tagoutprintf6(text);
    if (gHtml->lines[gHtml->lineNo - 1].w != 0) {
        tagoutprintf4(text);
    }
    return 0;
}

/* <P>: as <DL>, unless a paragraph is open; opens one.
   Runs when the lobby's web browser reads that tag in a page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FE340
s32 start_paragraph_tag(u8 **cur, u8 *text) {
    tagoutprintf6(text);
    if (gHtml->paragraph == 0) {
        if (gHtml->lines[gHtml->lineNo - 1].w != 0) {
            tagoutprintf4(text);
        }
        gHtml->paragraph = 1;
    }
    return 0;
}

/* </P>: closes the paragraph, then as <DL>.
   Runs when the lobby's web browser reads that tag in a page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FE3B0
s32 end_paragraph_tag(u8 **cur, u8 *text) {
    gHtml->paragraph = 0;
    tagoutprintf6(text);
    if (gHtml->lines[gHtml->lineNo - 1].w != 0) {
        tagoutprintf4(text);
    }
    return 0;
}

/* </DL>: ends the text before it and the indent of <DD>.
   Runs when the lobby's web browser reads that tag in a page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FE410
s32 end_definition_list_tag(u8 **cur, u8 *text) {
    tagoutprintf4(text);
    if (gHtml->tableDepth != 0) {
        gHtml->cells[gHtml->curCell].indent = 0;
    } else {
        gHtml->indent = 0;
    }
    return 0;
}

/* <DD>: ends the text before it and indents what follows by 60 dots.
   Runs when the lobby's web browser reads that tag in a page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FE480
s32 start_definition_tag(u8 **cur, u8 *text) {
    HtmlCell *cell;

    tagoutprintf4(text);
    if (gHtml->tableDepth != 0) {
        cell = &gHtml->cells[gHtml->curCell];
        set_align_data(cell);
        cell->indent = 60;
    } else {
        gHtml->indent = 60;
    }
    return 0;
}

/* <DT>: ends the indent of <DD> and the text before it.
   Runs when the lobby's web browser reads that tag in a page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FE510
s32 start_term_tag(u8 **cur, u8 *text) {
    if (gHtml->tableDepth != 0) {
        gHtml->cells[gHtml->curCell].indent = 0;
    } else {
        gHtml->indent = 0;
    }
    tagoutprintf6(text);
    return 0;
}

/* <HR>: a rule 4 dots thick across the page.
   Runs when the browser reads <HR> in a lobby web page; the player sees a line drawn across the page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FF380
s32 start_rule_tag(u8 **cur, u8 *text) {
    tagoutprintf6(text);
    gHtml->hrSize = 4;
    gHtml->hrWidth = 0;
    DISP_HR_LINE(0);
    return 0;
}

/* <HR ...>: the same thickness and width until its attributes say otherwise.
   Runs when the lobby's web browser reads that tag in a page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FF3C0
s32 start_rule_with_attributes_tag(u8 **cur, u8 *text) {
    tagoutprintf6(text);
    gHtml->hrSize = 4;
    gHtml->hrWidth = 0;
    return 0;
}

/* <HR ...>'s ">": draws the rule, centred when a WIDTH was given.
   Runs when the browser reads the end of an <HR ...> tag; the player sees the line drawn across the page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FF400
s32 finish_rule_tag(u8 **cur, u8 *text) {
    tagoutprintf6(text);
    if (gHtml->hrWidth != 0) {
        DISP_HR_LINE(1);
    } else {
        DISP_HR_LINE(0);
    }
    return 0;
}

/* <HR SIZE=...>: 4 dots at the least.
   Runs when the lobby's web browser reads that tag in a page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FF450
s32 read_rule_size_attribute(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    gHtml->hrSize = get_numeric_parameter2(buf);
    if (gHtml->hrSize < 4) {
        gHtml->hrSize = 4;
    }
    return 0;
}

/* tagAct_182: web page, handle HTML tag 182.
   <HR WIDTH=...>: 2 dots at the least.
   Runs when the lobby's web browser reads that tag in a page.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FF4B0
s32 tagAct_182(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    gHtml->hrWidth = Html_ParseLength(buf, 0);
    if (gHtml->hrWidth < 2) {
        gHtml->hrWidth = 2;
    }
    return 0;
}

/* <PRE>: starts pre-formatted text, shown exactly as written in the page (its spaces and line ends kept, not folded
   into one space). It lays out the text before the tag and ends the line, marks the table cell (or the page) as
   pre-formatted, then ends the line a second time, now in pre-formatted mode.
   Runs when the lobby's web browser reads that tag in a page.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00746C30
s32 Html_TagPre(u8 **cur, u8 *text) {
    tagoutprintf4(text);
    if (gHtml->tableDepth != 0) {
        gHtml->cells[gHtml->curCell].flags |= HTML_FLAG_PRE;
    } else {
        gHtml->flags |= HTML_FLAG_PRE;
    }
    gHtml->pre = 1;
    tagoutprintf4(text);
    return 0;
}

/* </PRE>: ends pre-formatted text. It lays out the text so far and ends the line; from here spaces and line ends are
   folded again, as in normal text.
   Runs when the lobby's web browser reads that tag in a page.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00746CE0
s32 Html_TagEndPre(u8 **cur, u8 *text) {
    tagoutprintf4(text);
    if (gHtml->tableDepth != 0) {
        gHtml->cells[gHtml->curCell].flags &= ~HTML_FLAG_PRE;
    } else {
        gHtml->flags &= ~HTML_FLAG_PRE;
    }
    gHtml->pre = 0;
    return 0;
}

/* tagAct_604: web page, handle HTML tag 604.
   <DIV>: one deeper, with no ALIGN yet; the text so far is laid out.
   Runs when the lobby's web browser reads that tag in a page.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FF9C0
s32 tagAct_604(u8 **cur, u8 *text) {
    gHtml->divAlign[gHtml->divDepth] = 0;
    gHtml->divDepth++;
    tagoutprintf3(text);
    return 0;
}

/* The ALIGN setting of <DIV>: keeps the division's alignment (up to 16 divisions inside each other),
   and for CENTER adds one to the centring count of the table cell or the page. Name: from Monster Hunter 2's decomp.
   Runs when the lobby's web browser reads that tag in a page.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00746DE0
s32 Html_AttrDivAlign(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];
    HtmlState *html;
    HtmlCell *cell;
    u8 packed;
    u8 depth;

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    html = gHtml;
    if (html->divDepth <= HTML_DIV_DEPTH_MAX) {
        html->divAlign[html->divDepth - 1] = Html_LookupKeyword(buf, tr_align_dat, sizeof(tr_align_dat));
        if (gHtml->divAlign[gHtml->divDepth - 1] == HTML_ALIGN_CENTER) {
            if (gHtml->tableDepth != 0) {
                cell = &gHtml->cells[gHtml->curCell];
                packed = cell->center;
                depth = packed & HTML_DIV_CENTER_DEPTH;
                if (depth != HTML_DIV_CENTER_DEPTH) {
                    depth += HTML_DIV_CENTER_STEP;
                    cell->center = (packed & HTML_CENTER_DEPTH) | depth;
                }
                set_align_data(cell);
            } else {
                HtmlState *state = gHtml;
                packed = state->center;
                depth = packed & HTML_DIV_CENTER_DEPTH;
                if (depth != HTML_DIV_CENTER_DEPTH) {
                    depth += HTML_DIV_CENTER_STEP;
                    state->center = (packed & HTML_CENTER_DEPTH) | depth;
                }
            }
        }
    }
    return 0;
}

/* </DIV>: closes the innermost division; when it was centred, takes one off the centring count of the table cell or
   the page. A </DIV> with no division open clears the division part of the count. Name: from Monster Hunter 2's
   decomp.
   Runs when the lobby's web browser reads that tag in a page.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00746F30
s32 Html_TagEndDiv(u8 **cur, u8 *text) {
    HtmlCell *cell;
    u8 packed;
    u8 depth;
    u8 divLevel;

    if (gHtml->divDepth > 0) {
        gHtml->divDepth--;
        divLevel = gHtml->divDepth;
        if (divLevel < HTML_DIV_DEPTH_MAX && gHtml->divAlign[divLevel] == HTML_ALIGN_CENTER) {
            if (gHtml->tableDepth != 0) {
                cell = &gHtml->cells[gHtml->curCell];
                packed = cell->center;
                depth = packed & HTML_DIV_CENTER_DEPTH;
                if (depth != 0) {
                    depth -= HTML_DIV_CENTER_STEP;
                    cell->center = (packed & HTML_CENTER_DEPTH) | depth;
                }
            } else {
                HtmlState *html = gHtml;
                packed = html->center;
                depth = packed & HTML_DIV_CENTER_DEPTH;
                if (depth != 0) {
                    depth -= HTML_DIV_CENTER_STEP;
                    html->center = (packed & HTML_CENTER_DEPTH) | depth;
                }
            }
        }
    } else if (gHtml->tableDepth != 0) {
        cell = &gHtml->cells[gHtml->curCell];
        cell->center &= HTML_CENTER_DEPTH;
    } else {
        gHtml->center &= HTML_CENTER_DEPTH;
    }
    return 0;
}

/* </DT>, </DD>, <SCRIPT> and <STYLE>: lays out the text read so far, without ending the line.
   Runs when the lobby's web browser reads that tag in a page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 lay_out_text_for_tag(u8 **cur, u8 *text) {
    tagoutprintf3(text);
    return 0;
}
