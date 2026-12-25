/* BOTH GAMES | engine > text > tagged_text.c */
/* Tagged text: lines of text with <tags> in them ("<C3>" switches to colour 3), drawn letter by letter, and the lookups
   of the message lines the memory card screens (the save-data screens, SaveScreenWork, one step a frame) and the hard
   disk install show. Letters are Shift-JIS: a Japanese letter takes two bytes.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "sce.h"
#include "options.h"
#include "cri.h"
#include "mcjob.h"
#include "src/engine/memory_cards/save_work.h"
#include "collection_f2.h"
#include "shared_types.h"
#include "actor_steps_f2.h"
#include "engine_drawing_decls.h"
#include "tagged_text_decls.h"




s32 classify_font_char_span(char *s);

#ifdef VERSION_F2
#define SAVE_KB 0x480
#else
#define SAVE_KB 0x400
#endif

#ifdef VERSION_F2   /* File 2 keeps the save's directory name in the job */
#define SAVE_DIR_NAME mc->dir
#else
#define SAVE_DIR_NAME d->files[0].name
#endif

char *copy_angle_tag_contents(char *s, char *tag);
char *copy_font_char_run(char *s, char *out);
void apply_color_tag_palette(u8 *tag);

/* Shows the lines of entry id of the message pack gMsgPack (a file of numbered entries, each a list of text lines) as
   on-screen messages, one under another from (80, 380) in screen pixels, 28 pixels apart, at size 24. Each line is
   shown for 1 frame only, so the caller calls it every frame it wants the text on screen. Answers the entry's list of
   lines. Runs while the item use question shows its text (item_use_prompt.c).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 *create_resource_message_lines(s32 id) {
    u8 *pack = gMsgPack[0];
    /* The entry list starts 4 bytes into the pack; each entry is 8 bytes. Code note: written as whole-number sums, as
       in the original. */
    PackEntry *e = (PackEntry *)((s32)(pack + 4) + id * 8);
    s32 *lines = (s32 *)(pack + e->offset);
    s32 i = 0;
    s32 n = e->count;

    for (; i < n; i++) {
        create_text_message_unless_suppressed(0, 0x50, 0x17C + i * 28, 1, 0x18, pack + lines[i]);
    }
    return lines;
}

/* Answers one of the two texts that say why an item cannot be used here (gItemUseRejectionTexts): 0 "no need to use it
   now", 1 "no more can be put in this room". Any other number reads past the list (it is not checked).
   Item_CopyRejectionText calls it when the player tries such an item; you see the text in the message box.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 get_item_use_rejection_text_unchecked(s32 i) {
    return gItemUseRejectionTexts[i];
}

/* Answers the group of message lines with this id for the memory card screens (save_screens.c): the lines they show
   while loading, saving or asking a question. The card screens call it each frame they draw a message.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
char **get_card_message_group(s32 id) {
    return gCardMessages[id];
}

#ifdef VERSION_F2

/* Answers the hard disk status message lines with this id ("finished", "no hard disk drive connected", "not formatted",
   "not enough free space" and more), in the language the player chose. File 2's table is named gCardMessagesByLanguage,
   but it holds these same hard disk messages. The hard disk install page (HddInstall_RunPage) shows them.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
u32 *get_hdd_status_msg_group(s32 id) {
    return gCardMessagesByLanguage[gOptionsLanguage[0]][id];
}
#else
/* Answers the hard disk status message lines with this id ("finished", "no hard disk drive connected", "not formatted",
   "not enough free space" and more). The hard disk install page (HddInstall_RunPage) shows them.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
u32 *get_hdd_status_msg_group(s32 id) {
    return gHddStatusMessages[id];
}
#endif

/* Draws a line of tagged text at (x, y), following its colour tags; with max above 0 only its first max letters, one at
   a time. Answers how many letters it drew when it stopped at max, else 0. The memory card screens use it every frame.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 draw_color_tagged_text(s32 x, s32 y, char *s, s32 max) {
    char text[140];
    char one[4];
    s32 i;
    s32 n;
    char *p;
    s32 count;
    char *q;

    count = 0;
    set_active_font_cursor_xy(x, y);
    while (*s != 0) {
        /* Plain text up to the next tag: all of it at once, or letter by letter up to max. */
        if ((p = copy_angle_tag_contents(s, text)) == NULL) {
            s = copy_font_char_run(s, text);
            if (max == 0) {
                draw_text_at_cursor(text);
            } else {
                /* Letter by letter (one letter is one to three bytes), stopping after max letters. */
                p = text;
                q = one;
                while ((u8)*p != 0) {
                    n = classify_font_char_span(p) & 3;
                    for (i = 0; i < n; i++) {
                        *q++ = *p++;
                    }
                    *q = 0;
                    draw_text_at_cursor(one);
                    count++;
                    q = one;
                    if (count >= max) {
                        return count;
                    }
                }
            }
        } else {
            /* A tag: switch colour. */
            apply_color_tag_palette((u8 *)text);
            s = p;
        }
    }
    return 0;
}

/* As draw_color_tagged_text, but at draw order -2 (the main text list's starting depth) and without the shadow. The
   memory card screens use it for their messages in their message mode 4 (draw_card_message, draw_card_screen_message).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 draw_tagged_text_front(s32 x, s32 y, char *s, s32 max) {
    char text[140];
    char one[4];
    s32 i;
    s32 n;
    char *p;
    s32 count;
    char *q;

    count = 0;
    set_active_font_draw_order(-2);
    set_active_font_cursor_xy(x, y);
    while (*s != 0) {
        /* Plain text up to the next tag: all of it at once, or letter by letter up to max. */
        if ((p = copy_angle_tag_contents(s, text)) == NULL) {
            s = copy_font_char_run(s, text);
            if (max == 0) {
                draw_text_no_shadow(text);
            } else {
                /* Letter by letter (one letter is one to three bytes), stopping after max letters. */
                p = text;
                q = one;
                while ((u8)*p != 0) {
                    n = classify_font_char_span(p) & 3;
                    for (i = 0; i < n; i++) {
                        *q++ = *p++;
                    }
                    *q = 0;
                    draw_text_no_shadow(one);
                    count++;
                    q = one;
                    if (count >= max) {
                        return count;
                    }
                }
            }
        } else {
            /* A tag: switch colour. */
            apply_color_tag_palette((u8 *)text);
            s = p;
        }
    }
    return 0;
}

/* When s starts with a tag ("<C3>"), copies the name inside it (C3) to tag and answers where the text goes on after the
   ">". It answers nothing (NULL, no place) when s does not start with "<" or the tag is not closed. The tagged text
   drawers use it as they step through a line.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
char *copy_angle_tag_contents(char *s, char *tag) {
    u8 c;

    if (*s != '<') {
        return NULL;
    }
    s++;
    for (;;) {
        c = *s++;
        if (c == 0) {
            return NULL;
        }
        if (c == '>') {
            break;
        }
        *tag++ = c;
    }
    *tag = 0;
    return s;
}

/* Copies text up to the next tag into out, whole letters at a time (one to three bytes each, as classify_font_char_span
   counts them), and answers where it stopped. The tagged text drawers use it as they step through a line.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
char *copy_font_char_run(char *s, char *out) {
    s32 n, i;
    u8 c;

    while (*s != 0) {
        c = *s;
        n = classify_font_char_span(s) & 3;
        if (n == 1 && c == '<') {
            break;
        }
        for (i = 0; i < n; i++) {
            *out++ = *s++;
        }
    }
    *out = 0;
    return s;
}

/* Reads a colour tag (C and a digit 0 to 7) and switches the font to that colour of the tag colour list (gTagColours, 8
   colours), at full brightness; other tags change nothing. The tagged text drawers use it when they reach a tag.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void apply_color_tag_palette(u8 *tag) {
    s32 i;

    switch (*tag++) {
    case 'C':
        if (*tag != 0) {
            i = (u8)(*tag - '0');
            if (i < 8) {
                set_active_font_packed_rgba(gTagColours[i] | 0x80000000);
            }
        }
        break;
    }
}

/* Writes n (0 to 999) as three full-width digits (two bytes each), with leading zeros. It writes no end mark after
   them; the caller adds one. The memory card screens use it to show numbers.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void copy_three_digit_glyphs(char *buf, s32 n) {
    s32 i;
    s32 div;

    i = 0;
    div = 1000;
    do {
        n %= div;
        div /= 10;
        strncpy(buf, &gFullWidthDigits[(n / div) * 2], 2);
        i++;
        buf += 2;
    } while (i < 3);
}

/* Draws the lines of a message at (x, y), 20 pixels apart, at size 20: "%a" becomes the save's size (SAVE_KB, in KB:
   1,024 in File 1, 1,152 in File 2) in colour 2, in full-width digits when gOptions.unk3 is 0 (start_session_options
   sets it to 0; the code treats 0 as Japanese text); a line ends at "%r" (the rest is dropped). The title screen and
   the hard disk install (hdd_install.c) use it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void draw_message_line_list(char **line, s32 x, s32 y) {
    char digits[16];
    char out[80];
    char src[80];
    char num[48];
    char *q;
    char *p;
    Options *opt = &gOptions;
    char *s;

    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    while ((s = *line++) != NULL) {
        p = src;
        out[0] = 0;
        strcpy(p, s);
        /* Replace each "%a" with the number; cut at "%r". */
        for (;;) {
            if ((q = strstr(p, gTagSaveSize)) != NULL) {
                *q = 0;
                strcat(out, p);
                strcat(out, gTagColour2);
                p = q + 2;
                if (opt->unk3 == 0) {
                    sprintf(num, gNumberFmt, SAVE_KB);
                    Text_WidenToDoubleByte(num, digits);
                } else {
                    sprintf(digits, gNumberFmt, SAVE_KB);
                }
                strcat(out, digits);
                strcat(out, gTagColour7);
            } else if ((q = strstr(p, gTagRetry)) != NULL) {
                *q = 0;
            } else {
                break;
            }
        }
        strcat(out, p);
        draw_color_tagged_text(x, y, out, 0);
        y += 0x14;
    }
}
