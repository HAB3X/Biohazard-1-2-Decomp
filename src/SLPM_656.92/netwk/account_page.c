/* NETWK.BIN, File 2: the account page of the lobby entry picked (File 1's func_005BDAC0 in the shared
   online_results_and_rankings_small.c draws a page of the mail folders). */
#include "common.h"
#include "mh1/types.h"

typedef struct { u8 unk0[0x18]; s32 unk18; } NetLobbySel2;
extern NetLobbySel2 D_0062EB00[];
extern char D_008B5BB0[];
extern char D_0068BA70[];
extern char **D_005DCE80[], **D_005DCE84[], **D_005DCD7C[];
extern char f2_D_005F9290[], f2_D_005F9298[];
extern u8 D_0023C0C0;
void draw_tagged_text_with_default_font_and_line_spacing(f32, f32, f32, u8 *);
int sprintf(char *, const char *, ...);
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
void func_00542BF0(s32, s32, s8, void *);
u32 strlen(const char *);

/* Draws the page for the entry byte 7 of D_0062EB00 picks: its two long texts, its name centred at the top, two address
   fields with their labels and the page's number. */
void func_005BDAC0(void) {
    char buf[0x20];
    char *rec;
    s32 n;
    s32 len;
    s8 *sel;
    char *name;

    sel = (s8 *)D_0062EB00;
    n = sel[7];
    draw_tagged_text_with_default_font_and_line_spacing(120.0f, 312.0f, 0.0f, (u8 *)D_008B5BB0 + n * 0x101 + 0x100D);
    draw_tagged_text_with_default_font_and_line_spacing(120.0f, 334.0f, 0.0f, (u8 *)D_008B5BB0 + n * 0x101 + 0x1A17);
    ui_draw_set_color(0);
    ui_draw_set_size(0x14);
    name = (char *)D_0068BA70 + n * 0x104 + 0xD;
    func_00542BF0(0x140 - (s32)(strlen(name) >> 1) * 0x14 / 2, 0x48, 0, name);
    ui_draw_set_color(0);
    ui_draw_set_size(0x10);
    func_00542BF0(0x158, 0xE8, 0, D_005DCE80[0][0]);
    rec = D_008B5BB0 + n * 0x21;
    sprintf(buf, f2_D_005F9290, rec + 0x2522, D_005DCD7C[0][0]);
    func_00542BF0(0x198, 0xF8, 0, buf);
    func_00542BF0(0x168, 0xC0, 0, D_005DCE84[0][0]);
    sprintf(buf, f2_D_005F9290, rec + 0x266C, D_005DCD7C[0][0]);
    func_00542BF0(0x198, 0xD0, 0, buf);
    ui_draw_set_size(0x10);
    ui_draw_set_color(0);
    sprintf(buf, f2_D_005F9298, sel[7] + 1, D_0023C0C0);
    len = (strlen(buf) >> 1) * 0x14;
    func_00542BF0(0x140 - len / 2, 0x120, 0, buf);
}
