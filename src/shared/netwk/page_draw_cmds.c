/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/page_draw_cmds.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Draw_Cell stockTableOutline
#define Draw_Cmd AppendWork
#define Draw_Checkbox stockCheckBox
#define Draw_FormBegin stockActionURL
#define Draw_Hidden stockHiddenField
#define Draw_Option stockMiddlePulldown
#define Draw_PageButton stockSpButton
#define Draw_PasswordInput stockPassField
#define Draw_Radio stockRadioButton
#define Draw_Reset stockResetButton
#define Draw_SelectBegin stockStartPulldown
#define Draw_Submit stockSendButton
#define Draw_TextInput stockTextField
#define Draw_Title stockTitle
#define Page_Extend UpdateEndpoint

#include "mh2/common.h"
#include "mh2/browser.h"
#include "mh2/html.h"
#include "netwk_browser.h"

#define PAGE_TITLE_MAX 60

void *memset(void *dst, s32 c, u32 n);
void *memcpy(void *dst, const void *src, u32 n);
u32 strlen(const void *s);
char *strcpy(char *dst, const char *src);
s32 strcmp(const void *a, const void *b);
s32 sprintf(char *dst, const char *fmt, ...);
void Page_SetMargins(u8 a0, s32 a1, s32 a2);

void Html_NewPage(void);

void Html_Refresh(s32 sec, char *url);

void Html_SetBgColor(u32 rgb);

void Html_SetBase(char *url);

/* The page's title, at the bottom left, cut to PAGE_TITLE_MAX characters
 * (its end replaced by " ..."). */
extern char D_005F3488[];
// src: MH2 0x0072AD50
// src: MH1 0x005E1100
void Draw_Title(u8 *text) {
    if (strlen(text) > PAGE_TITLE_MAX) {
        text[PAGE_TITLE_MAX - 4] = ' ';
        text[PAGE_TITLE_MAX - 3] = '.';
        text[PAGE_TITLE_MAX - 2] = '.';
        text[PAGE_TITLE_MAX - 1] = '.';
        text[PAGE_TITLE_MAX] = 0;
    }
    Draw_Cmd(PAGE_OBJ_TITLE, 1, 16, 428, 0, 0, BROWSER_BLACK, 20, 0, 0, (u8 *) text, (u8 *) (D_005F3488 /* "" */), (u8 *) (D_005F3488 /* "" */));
}

/* A run of text in the given colour and size (nothing for a lone space,
 * single- or double-byte). */
extern char D_005F3490[];
extern char D_005F3498[];
// src: MH2 0x0072ADE0
// src: MH1 0x005E1190
void Draw_Text(u16 x, u16 y, s32 color, u8 size, u16 right, u16 bottom, u8 *text, u8 bold) {
    if (strcmp(text, D_005F3490 /* " " */) == 0 || strcmp(text, D_005F3498 /* "\x81\x40" */) == 0) {
        return;
    }
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_TEXT, 1, x, y, right, bottom, color, size, bold, 0, (u8 *) text, (u8 *) (D_005F3488 /* "" */), (u8 *) (D_005F3488 /* "" */));
}

/* A link: its text, and href, where it goes. */
// src: MH2 0x0072AEE0
// src: MH1 0x005E1290
void Draw_LinkText(u16 x, u16 y, s32 color, u8 size, u16 right, u16 bottom, u8 *href, u8 *text, u8 bold) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_LINK, 1, x, y, right, bottom, color, size, bold, 0, (u8 *) text, (u8 *) href, (u8 *) (D_005F3488 /* "" */));
}

/* A form's submit button, with its label. */
// src: MH2 0x0072AFB0
// src: MH1 0x005E1360
void Draw_Submit(u16 x, u16 y, u16 right, u16 bottom, u8 *src) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_SUBMIT, 1, x, y, right, bottom, BROWSER_BLACK, 16, 0, 0, (u8 *) src, (u8 *) (D_005F3488 /* "" */), (u8 *) (D_005F3488 /* "" */));
}

/* A form's reset button, with its label. */
// src: MH2 0x0072B050
// src: MH1 0x005E1400
void Draw_Reset(u16 x, u16 y, u16 right, u16 bottom, u8 *src) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_RESET, 1, x, y, right, bottom, BROWSER_BLACK, 16, 0, 0, (u8 *) src, (u8 *) (D_005F3488 /* "" */), (u8 *) (D_005F3488 /* "" */));
}

/* A form's image button (name, image src, alt text); nothing for an
 * empty box or a hidden page. */
// src: MH2 0x0072B0F0
void Draw_InputImage(u16 x, u16 y, u16 right, u16 bottom, u8 *name, u8 *src, u8 *alt) {
    if (right - x <= 0 || bottom - y <= 0) {
        return;
    }
    if (Page_IsDataPage() == 0) {
        Page_Extend(right, bottom);
        Draw_Cmd(PAGE_OBJ_IMAGE, PAGE_IMG_INPUT, x, y, right, bottom, BROWSER_BLACK, 16, 0, 0, name, src, alt);
    }
}

/* A page button, with its label. */
// src: MH2 0x0072B1E0
// src: MH1 0x005E1590
void Draw_PageButton(u16 x, u16 y, u16 right, u16 bottom, u8 *label) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_BUTTON, 1, x, y, right, bottom, BROWSER_BLACK, 16, 0, 0, (u8 *) label, (u8 *) (D_005F3488 /* "" */), (u8 *) (D_005F3488 /* "" */));
}

/*
 * A text box: name, value and maxlen. key is its access key code, which
 * also marks the login fields (1 to 3: at most 16 characters); a value
 * longer than maxlen is dropped, and maxlen is at most 255.
 */
// src: MH2 0x0072B280
// src: MH1 0x005E1630
void Draw_TextInput(u16 x, u16 y, u16 right, u16 bottom, u8 *name, u8 *value, u16 maxlen, u8 key) {
    Page_Extend(right, bottom);
    if (key > 0 && key < 4 && maxlen > 16) {
        maxlen = 16;
    }
    if (maxlen < strlen(value)) {
        value = (u8 *)D_005F3488 /* "" */;
    }
    if (maxlen > 255) {
        maxlen = 255;
    }
    Draw_Cmd(PAGE_OBJ_TEXT_INPUT, 1, x, y, right, bottom, BROWSER_BLACK, 16, key, maxlen, (u8 *) name, (u8 *) value, (u8 *) (D_005F3488 /* "" */));
}

/* A password box, as the text box above. */
// src: MH2 0x0072B3B0
// src: MH1 0x005E1760
void Draw_PasswordInput(u16 x, u16 y, u16 right, u16 bottom, u8 *name, u8 *value, u16 maxlen, u8 key) {
    Page_Extend(right, bottom);
    if (key > 0 && key < 4 && maxlen > 16) {
        maxlen = 16;
    }
    if (maxlen < strlen(value)) {
        value = (u8 *)D_005F3488 /* "" */;
    }
    if (maxlen > 255) {
        maxlen = 255;
    }
    Draw_Cmd(PAGE_OBJ_PASSWORD, 1, x, y, right, bottom, BROWSER_BLACK, 16, key, maxlen, (u8 *) name, (u8 *) value, (u8 *) (D_005F3488 /* "" */));
}

/* A drop-down list's start (its name). */
// src: MH2 0x0072B4E0
// src: MH1 0x005E1890
void Draw_SelectBegin(u8 *action) {
    Draw_Cmd(PAGE_OBJ_SELECT, PAGE_SELECT_BEGIN, 0, 0, 0, 0, BROWSER_BLACK, 16, 0, 0, (u8 *) (D_005F3488 /* "" */), (u8 *) action, (u8 *) (D_005F3488 /* "" */));
}

/* One option of the list: its text, its value and whether it is selected. */
// src: MH2 0x0072B540
// src: MH1 0x005E18F0
void Draw_Option(u8 *name, char *value, u8 selected) {
    Draw_Cmd(PAGE_OBJ_SELECT, PAGE_SELECT_OPTION, 0, 0, 0, 0, BROWSER_BLACK, 16, 0, selected, (u8 *) name, (u8 *) value, (u8 *) (D_005F3488 /* "" */));
}

/* The list's end: its box on the page. */
// src: MH2 0x0072B5A0
// src: MH1 0x005E1950
void Draw_SelectEnd(u16 x, u16 y, u16 right, u16 bottom) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_SELECT, PAGE_SELECT_END, x, y, right, bottom, BROWSER_BLACK, 16, 0, 0, (u8 *) (D_005F3488 /* "" */), (u8 *) (D_005F3488 /* "" */), (u8 *) (D_005F3488 /* "" */));
}

/* A horizontal rule. */
// src: MH2 0x0072B640
// src: MH1 0x005E19F0
void Draw_Rule(u16 x, u16 y, u16 right, u16 bottom) {
    Draw_Cmd(PAGE_OBJ_RULE, 1, x, y, right, bottom, BROWSER_BLACK, 0, 0, 0, (u8 *) (D_005F3488 /* "" */), (u8 *) (D_005F3488 /* "" */), (u8 *) (D_005F3488 /* "" */));
}

/* A radio button, 20 by 20 pixels: checked, name, value, access key. */
// src: MH2 0x0072B6A0
// src: MH1 0x005E1A50
void Draw_Radio(u16 x, u16 y, u8 checked, u8 *name, u8 *value, u8 key) {
    Page_Extend(x + 20, y + 20);
    Draw_Cmd(PAGE_OBJ_RADIO, 1, x, y, x + 20, y + 20, BROWSER_BLACK, 0, key, checked, (u8 *) name, (u8 *) value, (u8 *) (D_005F3488 /* "" */));
}

/* A check box, 20 by 20 pixels: checked, name, value, access key. */
// src: MH2 0x0072B770
// src: MH1 0x005E1B20
void Draw_Checkbox(u16 x, u16 y, u8 checked, u8 *name, u8 *value, u8 key) {
    Page_Extend(x + 20, y + 20);
    Draw_Cmd(PAGE_OBJ_CHECKBOX, 1, x, y, x + 20, y + 20, BROWSER_BLACK, 0, key, checked, (u8 *) name, (u8 *) value, (u8 *) (D_005F3488 /* "" */));
}

void Draw_BodyBackground(u8 *name);

/* An image (src, alt text); nothing for an empty box or a hidden page. */
s32 Page_IsDataPage(void);

void stockBgImage(u8 *name) {
    if (Page_IsDataPage() == 0) {
        if (*name == 0) {
            D_0023C08C->unk68E7E = 3;
        } else {
            D_0023C08C->unk68E7E = 1;
            Draw_Cmd(0xD, 1, 0, 0, 0, 0, 0xFF000001, 0x10, 0, 0, (u8 *)D_005F3488, name, (u8 *)D_005F3488);
        }
    }
}

// src: MH2 0x0072B8F0
void Draw_Image(u16 x, u16 y, u16 right, u16 bottom, u8 *src, u8 *alt) {
    if (right - x <= 0 || bottom - y <= 0) {
        return;
    }
    if (Page_IsDataPage() == 0) {
        Page_Extend(right, bottom);
        Draw_Cmd(PAGE_OBJ_IMAGE, PAGE_IMG_IMAGE, x, y, right, bottom, BROWSER_BLACK, 16, 0, 0, (u8 *) (D_005F3488 /* "" */), (u8 *) src, (u8 *) alt);
    }
}

/* An image map, or one area of it (src, href, alt text; key is the access
 * key code, with the bit 0x80 for a map's area). */
// src: MH2 0x0072B9E0
void Draw_ImageMap(u16 x, u16 y, u16 right, u16 bottom, u8 *src, u8 *href, u8 *alt, u8 key) {
    if (right - x <= 0 || bottom - y <= 0) {
        return;
    }
    if (Page_IsDataPage() == 0) {
        Page_Extend(right, bottom);
        Draw_Cmd(PAGE_OBJ_IMAGE, PAGE_IMG_MAP, x, y, right, bottom, BROWSER_BLACK, 16, key, 0, href, src, alt);
    }
}

extern const char gAnchorNameFormat[8];

/* A named place in the page, kept as "#name". */
// src: MH2 0x0072BAE0
// src: MH1 0x005E1E70
void Draw_Anchor(u16 x, u16 y, u8 *name) {
    char buf[256];

    memset(buf, 0, sizeof(buf));
    sprintf(buf, gAnchorNameFormat, name);
    Draw_Cmd(PAGE_OBJ_ANCHOR, 1, x, y, 0, 0, BROWSER_BLACK, 0, 0, 0, (u8 *) buf, (u8 *) (D_005F3488 /* "" */), (u8 *) (D_005F3488 /* "" */));
}

/* A table cell: its background image, then its fill inside the border and
 * the border itself (bcolor). */
// src: MH2 0x0072BB90
// src: MH1-SYM lobby 0x005E1F20
void Draw_Cell(u16 x, u16 y, u16 right, u16 bottom, u8 size, s32 color, u8 border, s32 bcolor, u8 *background) {
    Page_Extend(right, bottom);
    if (*background != 0) {
        Draw_Cmd(PAGE_OBJ_IMAGE, PAGE_IMG_CELL_BACK, x, y, right, bottom, BROWSER_BLACK, size, 0, 0, (u8 *) (D_005F3488 /* "" */), (u8 *) background, (u8 *) (D_005F3488 /* "" */));
    }
    Draw_Cmd(PAGE_OBJ_CELL, 1, x + border, y + border, right - border, bottom - border, color, size, border, PAGE_CELL_FILL, (u8 *) (D_005F3488 /* "" */), (u8 *) (D_005F3488 /* "" */),
                  (u8 *) (D_005F3488 /* "" */));
    Draw_Cmd(PAGE_OBJ_CELL, 1, x, y, right, bottom, bcolor, size, border, PAGE_CELL_BORDER, (u8 *) (D_005F3488 /* "" */), (u8 *) (D_005F3488 /* "" */), (u8 *) (D_005F3488 /* "" */));
}

/* A table: its background image, then the table itself. */
// src: MH2 0x0072BD20
// src: MH1 0x005E20B0
void Draw_Table(u16 x, u16 y, u16 right, u16 bottom, u8 size, u32 color, u8 border, u8 *background) {
    Page_Extend(right, bottom);
    if (*background != 0) {
        Draw_Cmd(PAGE_OBJ_IMAGE, PAGE_IMG_CELL_BACK, x, y, right, bottom, BROWSER_BLACK, size, 0, 0, (u8 *) (D_005F3488 /* "" */), (u8 *) background, (u8 *) (D_005F3488 /* "" */));
    }
    Draw_Cmd(PAGE_OBJ_TABLE, 1, x, y, right, bottom, color, size, border, 0, (u8 *) (D_005F3488 /* "" */), (u8 *) (D_005F3488 /* "" */), (u8 *) (D_005F3488 /* "" */));
}

/* Struck-out text (with href when it is a link). */
// src: MH2 0x0072BE40
// src: MH1 0x005E21D0
void Draw_StruckText(u16 x, u16 y, s32 color, u8 size, u16 right, u16 bottom, u8 *text, u8 *href, u8 bold) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_STRUCK, 1, x, y, right, bottom, color, size, bold, 0, (u8 *) href, (u8 *) text, (u8 *) (D_005F3488 /* "" */));
}

/* Underlined text (with href when it is a link). */
// src: MH2 0x0072BF10
// src: MH1 0x005E22A0
void Draw_UnderlinedText(u16 x, u16 y, s32 color, u8 size, u16 right, u16 bottom, u8 *text, u8 *href, u8 bold) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_UNDERLINED, 1, x, y, right, bottom, color, size, bold, 0, (u8 *) href, (u8 *) text, (u8 *) (D_005F3488 /* "" */));
}

/* A form's start: its action and whether it posts. */
// src: MH2 0x0072BFE0
// src: MH1 0x005E2370
void Draw_FormBegin(u8 *action, u8 post) {
    Draw_Cmd(PAGE_OBJ_FORM, 1, 0, 0, 0, 0, BROWSER_BLACK, 16, 0, post, (u8 *) action, (u8 *) (D_005F3488 /* "" */), (u8 *) (D_005F3488 /* "" */));
}

/* A form's hidden value (name, value). */
// src: MH2 0x0072C040
// src: MH1 0x005E23D0
void Draw_Hidden(u8 *name, u8 *value) {
    Draw_Cmd(PAGE_OBJ_HIDDEN, 1, 0, 0, 0, 0, BROWSER_BLACK, 16, 0, 0, (u8 *) name, (u8 *) value, (u8 *) (D_005F3488 /* "" */));
}

void Page_SetDataMode(u8 mode);

void Mmbb_SetField(s8 which, u8 idx, char *value);

void Page_SetStyle(u16 flags, char *msg, u8 mode, s32 marginMode);

void Page_ExtendU16(u16 x, u16 y);

void Form_SetLoginId(u8 *id);

void Browser_OpenDialog(s8 kind, s8 arg);

#pragma optimization_level 4

void Page_SetKind(s8 kind);

#pragma optimization_level reset

void Page_Extend(s32 x, s32 y);

void Page_SetMargins(u8 unused0, s32 unused1, s32 unused2);

extern u8 *D_0023C090;

void func_005708F0(u8 state) {
    switch (state) {
    case 1:
    case 2:
    case 4:
    case 5:
        D_0023C090[0x34] = 1;
        break;
    case 0:
    case 3:
    case 6:
    case 7:
    default:
        D_0023C090[0x34] = 0;
        break;
    }
    D_0023C090[0x2F] = D_0023C090[0x30];
    D_0023C090[0x30] = state;
}
