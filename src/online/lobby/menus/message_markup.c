/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > menus > message_markup.c */
/* NETWK.BIN (the online program): reading the markup tags in the lobby's texts (words in angle brackets, such as <BR>,
   that change how the text after them is shown). The tags, in the order they are tested: DUMMY, BODY, SIZE (a size
   digit), COLOR (a colour digit), BR (a line break), CENTER, LEFT, RIGHT, END, LF (a number of lines to feed) and C (a
   short colour tag). File 1 still links its own copies of the first two functions, in lobby_events_f1.c.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "collection_f2.h"
#include "sce.h"
#include "message_markup_decls.h"

typedef struct {
    char *str;      /* 0x0 */
    u32 flags;      /* 0x4 tag bits; 0x188 = END, BR, LF */
    u8 color;       /* 0x8 */
    u8 size;        /* 0x9 */
    u8 lf;          /* 0xA lines to feed */
} NetHtmlRun;

void apply_markup_tag(NetHtmlRun *);
void copy_markup_tag(void);

/* Answers 1 when c is the first byte of a two-byte Japanese (Shift JIS) character (0x80 to 0x9F, 0xE0 to 0xFF), else 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
static inline int is_kanji_lead(u8 c) {
    return (c >= 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0x100);
}

/* Reads the tags that follow one another at the text cursor (D_0064AF7C) and notes what each asks for in run, stopping
   after a tag that ends a line (BR, LF) or the text (END). Text that does not start with a tag is left alone. Runs when
   the lobby splits a text into pieces to draw and when it draws a pop-up menu's help.
   Name: worked out from what it does.

   match: the return in the taken arm leaves the branch delay slots empty

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void read_markup_tags(NetHtmlRun *run) {
    if (*D_0064AF7C[0] != '\\' && *D_0064AF7C[0] == '<') {
        /* Stop at a Japanese character or at anything that is not a tag's opening bracket. */
        do {
            u8 c = *D_0064AF7C[0];

            if (is_kanji_lead(c) || c != '<') {
                break;
            }
            D_0064AF7C[0]++;
            copy_markup_tag();
            apply_markup_tag(run);
        } while (!(run->flags & 0x188));
        return;
    }
}

/* Copies the tag's text up to its closing bracket (>) into D_0064A9E0 and moves the text cursor past the bracket. A tag
   with no closing bracket within 25 (0x19) letters, or with a Japanese character in it, is read as END and notes error
   2 (D_0064AF81). read_markup_tags runs it for each tag.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void copy_markup_tag(void) {
    char *dst = D_0064A9E0;
    u16 n;
    s8 c;

    memset(D_0064A9E0, 0, 0x1E);
    n = 0;
    while (1) {
        c = *D_0064AF7C[0];
        *dst = c;
        /* Not the closing bracket yet: copy it on; too long or a Japanese character: treat the tag as END. */
        if (c != 0x3E) {
            D_0064AF7C[0]++;
            n++;
            dst++;
            if (n < 0x19) {
                if (is_kanji_lead(*D_0064AF7C[0]) == 0) {
                    continue;
                }
            }
            memset(D_0064A9E0, 0, 0x1E);
            strcpy(D_0064A9E0, D_005F2A38);
            D_0064AF81[0] = 2;
        } else {
            D_0064AF7C[0]++;
        }
        break;
    }
}

/* the value of a hexadecimal digit */
#define TAG_DIGIT(to, c)                        \
    if ((c) >= '0' && (c) <= '9') {             \
        (to) = (c) - '0';                       \
    } else if ((c) >= 'a' && (c) <= 'f') {      \
        (to) = (c) - 'a' + 10;                  \
    } else {                                    \
        (to) = (c) - 'A' + 10;                  \
    }

/* Works out which tag the text in D_0064A9E0 is (the first name of the list at the top of this file found in it) and
   notes it in run: its bit in run->flags and its size, colour or line count. A digit out of range gives size 5, colour
   7, or at most 9 lines. Notes the tag's number in D_0064AF82. read_markup_tags runs it for each tag.

   The bits: 1 BODY, 2 SIZE, 4 COLOR or C, 8 BR, 0x10 CENTER, 0x20 LEFT, 0x40 RIGHT, 0x80 END, 0x100 LF.
   Name: worked out from what it does (Monster Hunter 1's decomp calls its copy Analysis_TagCode).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 lobby/f/lb_cli.c Analysis_TagCode
void apply_markup_tag(NetHtmlRun *run) {
    char spare[8];      /* cleared for a colour tag and never read */
    s32 i;

    for (i = 0; i < 11; i++) {
        if (strstr(D_0064A9E0, D_005DE530[i]) != 0) {
            break;
        }
    }
    switch (i) {
    case 1:
        run->flags |= 1;
        D_0064AF80[0] = 1;
        break;
    case 4:
        run->flags |= 8;
        D_0064AF80[0] = 2;
        break;
    case 5:
        run->flags |= 0x10;
        break;
    case 6:
        run->flags |= 0x20;
        break;
    case 7:
        run->flags |= 0x40;
        break;
    case 8:
        run->flags |= 0x80;
        break;
    case 2:
        /* SIZE: the size is the hexadecimal digit at letter 5 (0 to 15). */
        run->flags |= 2;
        TAG_DIGIT(run->size, D_0064A9E0[5]);
        if (run->size > 15) {
            run->size = 5;
        }
        break;
    case 3:
        /* COLOR: the colour is the digit at letter 6. */
        memset(spare, 0, 8);
        run->flags |= 4;
        TAG_DIGIT(run->color, D_0064A9E0[6]);
        if (run->color > 15) {
            run->color = 7;
        }
        break;
    case 10:
        /* C: the colour is the digit at letter 2. */
        memset(spare, 0, 8);
        run->flags |= 4;
        TAG_DIGIT(run->color, D_0064A9E0[2]);
        if (run->color > 15) {
            run->color = 7;
        }
        break;
    case 9:
        /* LF: feed the number of lines at letter 3, up to 9. */
        run->flags |= 0x100;
        run->lf = D_0064A9E0[3] - '0';
        if (run->lf > 9) {
            run->lf = 9;
        }
        D_0064AF80[0] = 2;
        break;
    }
    D_0064AF82[0] = i;
}
