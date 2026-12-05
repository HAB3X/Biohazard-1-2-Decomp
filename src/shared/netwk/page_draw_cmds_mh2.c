/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/page_draw_cmds.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gBrowserState D_0023C090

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

/* Starts a new page (Page_New). */
// src: MH2 0x0072AC00
void Html_NewPage(void) {
    Page_New();
}

void Html_Refresh(s32 sec, char *url);

void Html_SetBgColor(u32 rgb);

void Html_SetBase(char *url);

void Draw_Title(u8 *text);

void Draw_Text(u16 x, u16 y, s32 color, u8 size, u16 right, u16 bottom, u8 *text, u8 bold);

void Draw_LinkText(u16 x, u16 y, s32 color, u8 size, u16 right, u16 bottom, u8 *href, u8 *text, u8 bold);

void Draw_Submit(u16 x, u16 y, u16 right, u16 bottom, u8 *src);

void Draw_Reset(u16 x, u16 y, u16 right, u16 bottom, u8 *src);

void Draw_InputImage(u16 x, u16 y, u16 right, u16 bottom, u8 *name, u8 *src, u8 *alt);

void Draw_PageButton(u16 x, u16 y, u16 right, u16 bottom, u8 *label);

void Draw_TextInput(u16 x, u16 y, u16 right, u16 bottom, u8 *name, u8 *value, u16 maxlen, u8 key);

void Draw_PasswordInput(u16 x, u16 y, u16 right, u16 bottom, u8 *name, u8 *value, u16 maxlen, u8 key);

void Draw_SelectBegin(u8 *action);

void Draw_Option(u8 *name, char *value, u8 selected);

void Draw_SelectEnd(u16 x, u16 y, u16 right, u16 bottom);

void Draw_Rule(u16 x, u16 y, u16 right, u16 bottom);

void Draw_Radio(u16 x, u16 y, u8 checked, u8 *name, u8 *value, u8 key);

void Draw_Checkbox(u16 x, u16 y, u8 checked, u8 *name, u8 *value, u8 key);

void Draw_BodyBackground(u8 *name);

void Draw_Image(u16 x, u16 y, u16 right, u16 bottom, u8 *src, u8 *alt);

void Draw_ImageMap(u16 x, u16 y, u16 right, u16 bottom, u8 *src, u8 *href, u8 *alt, u8 key);

extern const char gAnchorNameFormat[8];

void Draw_Anchor(u16 x, u16 y, u8 *name);

void Draw_Cell(u16 x, u16 y, u16 right, u16 bottom, u8 size, s32 color, u8 border, s32 bcolor, u8 *background);

void Draw_Table(u16 x, u16 y, u16 right, u16 bottom, u8 size, u32 color, u8 border, u8 *background);

void Draw_StruckText(u16 x, u16 y, s32 color, u8 size, u16 right, u16 bottom, u8 *text, u8 *href, u8 bold);

void Draw_UnderlinedText(u16 x, u16 y, s32 color, u8 size, u16 right, u16 bottom, u8 *text, u8 *href, u8 bold);

void Draw_FormBegin(u8 *action, u8 post);

void Draw_Hidden(u8 *name, u8 *value);

void Page_SetDataMode(u8 mode);

void Mmbb_SetField(s8 which, u8 idx, char *value);

/* Sets the page's style flags (PAGE_STYLE_*), its message and its mode,
 * then its margins (Page_SetMargins); no reload for 30 frames. */
void *memset(void *, int, unsigned int);
char *strcpy(char *, const char *);

void stockMetaRefresh(s32 secs, char *url) {
    memset(D_0023C090->url, 0, 0x100);
    strcpy(D_0023C090->url, url);
    if (secs == 0) {
        *(s32 *)((u8 *)D_0023C08C + 0x69014) = 0x1E;
    } else {
        *(s32 *)((u8 *)D_0023C08C + 0x69014) = secs * 30;
    }
}

void stockBgColor(u32 color) {
    if (((u8 *)D_0023C090)[0x34] != 0) {
        *(u32 *)((u8 *)D_0023C090 + 0x14) = 0xFF000000;
    } else {
        *(u32 *)((u8 *)D_0023C090 + 0x14) = color | 0xFF000000;
    }
}

// src: MH2 0x0072C630
void Page_SetStyle(u16 flags, char *msg, u8 mode, s32 marginMode) {
    gBrowserState->style = flags;
    if (gBrowserState->forceStyle8 != 0) {
        if (((gBrowserState->style & PAGE_STYLE_BACK) >> 3) == 0) {
            gBrowserState->style += PAGE_STYLE_BACK;
        }
    }
    strcpy(gBrowserState->msg, msg);
    gBrowserState->styleMode = mode;
    gBrowserState->styleWait = 30;
    gBrowserState->styled = 1;
    Page_SetMargins(mode, marginMode, 30);
}

void Page_ExtendU16(u16 x, u16 y);

void Form_SetLoginId(u8 *id);

void Browser_OpenDialog(s8 kind, s8 arg);

#pragma optimization_level 4

void Page_SetKind(s8 kind);

#pragma optimization_level reset

void Page_Extend(s32 x, s32 y);

s32 Page_IsDataPage(void);

void Page_SetMargins(u8 unused0, s32 unused1, s32 unused2);
