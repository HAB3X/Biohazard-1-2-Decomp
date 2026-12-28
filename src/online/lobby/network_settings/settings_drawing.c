// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > network settings > settings_drawing.c */
/* Drawing the network settings screens, where the player sets up how the console goes online (the connection, the
   address, the user ID and password, the memory card to save on): the title, each screen's fields and lines, the yes/no
   dialogs and their buttons, the on-screen keyboard and the pictures. Then putting the chosen settings into the
   start-up code's work, and starting the disc's guide to the network settings. The yn_ names are Capcom's (from Monster
   Hunter's symbols); gNetSettingsWork holds the screens' work.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */

#include "common.h"
#include "menu_ver.h"
#include "capcom/render_state.h"
#include "capcom/types_4.h"
#include "netwk_yn.h"
#include "capcom/common_9.h"
#include "capcom/yn.h"
#include "netwk_ver.h"
#include "kernel.h"
#include "engine_maths_decls.h"
#include "engine_memory_cards_decls.h"
#include "online_connection_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "online_lobby_network_settings_types.h"
#include "capcom/lobby_a.h"
#include "engine_text_decls.h"
#include "sdk/libmc2.h"
#include "shared_decls.h"
#include "netwk_f2_screens.h"
#include "settings_drawing_externs.h"

void yn_adname_font_sub(u8 *text, char *label, s16 x, s16 y, s32 w);
void yn_message_font_sub(void);
void yn_hard_more_font_sub(void);
void yn_memcard_font_sub(void);
void yn_prname_font_sub(u8 *src, s32 n, s16 x, s16 y, s32 len);
void yn_connect_font_sub(void);
void yn_hard_font_sub(void);
void Yn_UseridFontSub(void);
void yn_ipadrs_font_sub(u8 *ip, s16 x, s16 y);
void yn_port_font_sub(u16 *port, s16 x, s16 y);

/* File 2 prints the screens' own lines with Yn_PrintSlotLine, which also puts the card slot's number in them. */
#ifdef VERSION_F2
#define Yn_PrintLine Yn_PrintSlotLine
#else
#define Yn_PrintLine yn_printf
#endif

void Yn_PrintLine(s16 x, s16 y, char *text);
s16 yn_center_x(char *str, s32 w);
char *strcpy();


char D_005FDD80[] = "[ ----- USER ID ------ ]";   /* shown when no user ID is set */
char D_005FDDA0[] = "[ ----- PASSWORD ----- ]";   /* shown when no password is set */
void Yn_CopyForPrint(char *dst, u8 *src, s32 max);
void yn_sprite_draw_sub(s32 part, s32 x, s32 y);
void yn_set_z();
void yn_dialog_font_without_yesno(void);
void yn_dialog_font_once(s32 line);
void yn_dialog_font_setting(void);
void print_message_lines(void);
void yn_dialog_font_memcard(s32 sel);

/* File 2 prints the dialogs' own lines with Yn_PrintSlotLine, which also puts the card slot's number in them. */
#ifdef VERSION_F2
#define yn_print_line Yn_PrintSlotLine
#else
#define yn_print_line yn_printf
#endif

s16 yn_center_x(char *str, s32 w);
void yn_print_line(s16 x, s16 y, char *text);
typedef struct { u8 unk00[0x18]; s32 unk18; } ObUnk18;
char D_005FE0E8[] = "%d : %s\n";       /* "%d : %s" */
s32 SoftKeyboard_move(u8 *, s32, s32);
void to_half_width(u8 *src, u8 *dst);
u8 D_005ECAF0[120] = {
    0x20, 0x20, 0x20, 0x2C, 0x2E, 0x20, 0x3A, 0x3B, 0x3F, 0x21, 0x20, 0x20, 0x20, 0x20, 0x20, 0x5E,
    0x20, 0x5F, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x2F, 0x5C,
    0x7E, 0x20, 0x7C, 0x20, 0x20, 0x60, 0x27, 0x20, 0x22, 0x28, 0x29, 0x20, 0x20, 0x5B, 0x5D, 0x7B,
    0x7D, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x2B, 0x2D, 0x20, 0x20, 0x20,
    0x20, 0x3D, 0x20, 0x3C, 0x3E, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x5C,
    0x24, 0x20, 0x20, 0x25, 0x23, 0x26, 0x2A, 0x40, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50, 0x73, 0x49, 0x49, 0x6E, 0x65, 0x74, 0x63,
    0x6E, 0x66, 0x69, 0x66, 0x32, 0x38, 0x31, 0x30,
};
void func_005CD370(void);
void set_yn_state(s32 z);
void yn_sprite_draw_sub(s32 part, s32 x, s32 y);
void yn_dialog_draw(void);

/* One sprite: where it goes and which picture it takes. */
typedef struct YnSprite {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s16 picture;        /* the index into D_005EB1E0 */
    s16 flip;           /* 1 mirrors it left to right, 2 top to bottom, 3 both */
} YnSprite;

/* One screen part: its sprites and the ones that pulse over them. */

YnSprite D_005EB380[193] = {
    { 264, 400, 20, 20, 46, 0 },
    { 220, 400, 20, 20, 46, 0 },
    { 352, 400, 20, 20, 47, 0 },
    { 152, 400, 20, 20, 46, 0 },
    { 264, 400, 20, 20, 47, 0 },
    { 376, 400, 20, 20, 48, 0 },
    { 264, 400, 20, 20, 47, 0 },
    { 177, 400, 20, 20, 47, 0 },
    { 288, 400, 20, 20, 48, 0 },
    { 441, 400, 20, 20, 49, 0 },
    { 150, 28, 16, 28, 20, 0 },
    { 166, 28, 308, 28, 21, 0 },
    { 474, 28, 16, 28, 20, 1 },
    { 17, 78, 22, 32, 4, 0 },
    { 39, 78, 242, 32, 5, 0 },
    { 281, 78, 22, 32, 4, 1 },
    { 337, 78, 22, 32, 42, 0 },
    { 359, 78, 242, 32, 43, 0 },
    { 601, 78, 22, 32, 42, 1 },
    { 288, 78, 32, 32, 9, 1 },
    { 24, 126, 16, 16, 10, 0 },
    { 24, 276, 16, 16, 11, 0 },
    { 600, 276, 16, 16, 12, 0 },
    { 600, 126, 16, 16, 13, 0 },
    { 40, 126, 560, 16, 14, 0 },
    { 24, 142, 592, 134, 14, 0 },
    { 40, 276, 560, 16, 14, 0 },
    { 32, 135, 16, 16, 15, 0 },
    { 32, 177, 16, 16, 16, 0 },
    { 560, 177, 16, 16, 17, 0 },
    { 560, 135, 16, 16, 18, 0 },
    { 48, 135, 512, 16, 19, 0 },
    { 32, 151, 544, 26, 19, 0 },
    { 48, 177, 512, 16, 19, 0 },
    { 32, 198, 16, 16, 15, 0 },
    { 32, 244, 16, 16, 16, 0 },
    { 560, 244, 16, 16, 17, 0 },
    { 560, 198, 16, 16, 18, 0 },
    { 48, 198, 512, 16, 19, 0 },
    { 32, 214, 544, 30, 19, 0 },
    { 48, 244, 512, 16, 19, 0 },
    { 582, 135, 26, 26, 33, 0 },
    { 582, 234, 26, 26, 33, 2 },
    { 581, 234, 26, 26, 8, 2 },
    { 581, 135, 26, 26, 8, 0 },
    { 17, 305, 32, 43, 2, 0 },
    { 17, 348, 32, 43, 2, 2 },
    { 49, 305, 542, 43, 3, 0 },
    { 49, 348, 542, 43, 3, 2 },
    { 591, 305, 32, 43, 2, 1 },
    { 591, 348, 32, 43, 2, 3 },
    { 0, 396, 640, 28, 21, 0 },
    { 32, 135, 32, 32, 31, 0 },
    { 64, 135, 480, 32, 32, 0 },
    { 544, 135, 32, 32, 31, 1 },
    { 30, 133, 32, 36, 6, 0 },
    { 62, 133, 484, 36, 7, 0 },
    { 546, 133, 32, 36, 6, 1 },
    { 201, 103, 30, 30, 31, 0 },
    { 231, 103, 178, 30, 32, 0 },
    { 409, 103, 30, 30, 31, 1 },
    { 192, 102, 32, 32, 6, 0 },
    { 224, 102, 192, 32, 7, 0 },
    { 416, 102, 32, 32, 6, 1 },
    { 194, 191, 30, 30, 31, 0 },
    { 224, 191, 202, 30, 32, 0 },
    { 426, 191, 30, 30, 31, 1 },
    { 185, 190, 32, 32, 6, 0 },
    { 217, 190, 216, 32, 7, 0 },
    { 433, 190, 32, 32, 6, 1 },
    { 80, 72, 32, 43, 2, 0 },
    { 80, 115, 32, 43, 2, 2 },
    { 112, 72, 408, 43, 3, 0 },
    { 112, 115, 408, 43, 3, 2 },
    { 520, 72, 32, 43, 2, 1 },
    { 520, 115, 32, 43, 2, 3 },
    { 20, 174, 64, 58, 0, 0 },
    { 20, 232, 64, 58, 0, 2 },
    { 84, 174, 472, 58, 1, 0 },
    { 84, 232, 472, 58, 1, 2 },
    { 556, 174, 64, 58, 0, 1 },
    { 556, 232, 64, 58, 0, 3 },
    { 23, 216, 32, 32, 9, 1 },
    { 585, 216, 32, 32, 9, 0 },
    { 307, 160, 26, 26, 8, 0 },
    { 307, 278, 26, 26, 8, 2 },
    { 88, 191, 30, 30, 31, 0 },
    { 118, 191, 406, 30, 32, 0 },
    { 524, 191, 30, 30, 31, 1 },
    { 79, 190, 32, 32, 6, 0 },
    { 111, 190, 420, 32, 7, 0 },
    { 531, 190, 32, 32, 6, 1 },
    { 227, 191, 30, 30, 31, 0 },
    { 257, 191, 126, 30, 32, 0 },
    { 383, 191, 30, 30, 31, 1 },
    { 218, 190, 32, 32, 6, 0 },
    { 250, 190, 140, 32, 7, 0 },
    { 390, 190, 32, 32, 6, 1 },
    { 217, 191, 30, 30, 31, 0 },
    { 247, 191, 146, 30, 32, 0 },
    { 393, 191, 30, 30, 31, 1 },
    { 208, 190, 32, 32, 6, 0 },
    { 240, 190, 160, 32, 7, 0 },
    { 400, 190, 32, 32, 6, 1 },
    { 336, 191, 30, 30, 31, 0 },
    { 361, 191, 30, 30, 31, 1 },
    { 327, 190, 32, 32, 6, 0 },
    { 359, 190, 9, 32, 7, 0 },
    { 368, 190, 32, 32, 6, 1 },
    { 358, 183, 11, 11, 34, 0 },
    { 358, 218, 11, 11, 34, 2 },
    { 267, 191, 30, 30, 31, 0 },
    { 297, 191, 46, 30, 32, 0 },
    { 343, 191, 30, 30, 31, 1 },
    { 258, 190, 32, 32, 6, 0 },
    { 290, 190, 60, 32, 7, 0 },
    { 350, 190, 32, 32, 6, 1 },
    { 270, 326, 32, 32, 6, 0 },
    { 302, 326, 36, 32, 7, 0 },
    { 338, 326, 32, 32, 6, 1 },
    { 29, 68, 24, 24, 22, 0 },
    { 29, 356, 24, 24, 23, 0 },
    { 587, 356, 24, 24, 24, 0 },
    { 587, 68, 24, 24, 25, 0 },
    { 53, 68, 534, 24, 27, 0 },
    { 29, 92, 24, 264, 28, 0 },
    { 53, 356, 534, 24, 29, 0 },
    { 587, 92, 24, 264, 30, 0 },
    { 53, 92, 534, 264, 26, 0 },
    { 369, 202, 32, 36, 37, 0 },
    { 401, 202, 38, 36, 38, 0 },
    { 439, 202, 32, 36, 37, 1 },
    { 371, 204, 32, 32, 6, 0 },
    { 403, 204, 34, 32, 7, 0 },
    { 437, 204, 32, 32, 6, 1 },
    { 414, 197, 11, 11, 34, 0 },
    { 414, 232, 11, 11, 34, 2 },
    { 580, 133, 30, 30, 39, 0 },
    { 580, 232, 30, 30, 39, 2 },
    { 30, 133, 32, 36, 37, 0 },
    { 62, 133, 484, 36, 38, 0 },
    { 546, 133, 32, 36, 37, 1 },
    { 268, 324, 32, 36, 37, 0 },
    { 300, 324, 40, 36, 38, 0 },
    { 340, 324, 32, 36, 37, 1 },
    { 190, 100, 32, 36, 37, 0 },
    { 222, 100, 196, 36, 38, 0 },
    { 418, 100, 32, 36, 37, 1 },
    { 183, 188, 32, 36, 37, 0 },
    { 215, 188, 220, 36, 38, 0 },
    { 435, 188, 32, 36, 37, 1 },
    { 77, 188, 32, 36, 37, 0 },
    { 109, 188, 424, 36, 38, 0 },
    { 533, 188, 32, 36, 37, 1 },
    { 21, 214, 36, 36, 36, 1 },
    { 583, 214, 36, 36, 36, 0 },
    { 305, 158, 30, 30, 39, 0 },
    { 305, 276, 30, 30, 39, 2 },
    { 216, 188, 32, 36, 37, 0 },
    { 248, 188, 144, 36, 38, 0 },
    { 392, 188, 32, 36, 37, 1 },
    { 206, 188, 32, 36, 37, 0 },
    { 238, 188, 164, 36, 38, 0 },
    { 402, 188, 32, 36, 37, 1 },
    { 325, 188, 32, 36, 37, 0 },
    { 357, 188, 13, 36, 38, 0 },
    { 370, 188, 32, 36, 37, 1 },
    { 256, 188, 32, 36, 37, 0 },
    { 288, 188, 64, 36, 38, 0 },
    { 352, 188, 32, 36, 37, 1 },
    { 380, 205, 30, 30, 37, 0 },
    { 410, 205, 20, 30, 38, 0 },
    { 430, 205, 30, 30, 37, 1 },
    { 110, 259, 30, 30, 31, 0 },
    { 140, 259, 361, 30, 32, 0 },
    { 501, 259, 29, 30, 31, 1 },
    { 101, 258, 32, 32, 6, 0 },
    { 133, 258, 374, 32, 7, 0 },
    { 507, 258, 32, 32, 6, 1 },
    { 99, 256, 32, 36, 37, 0 },
    { 131, 256, 378, 36, 38, 0 },
    { 509, 256, 32, 36, 37, 1 },
    { 0, 0, 640, 512, 50, 0 },
    { 120, 78, 10, 104, 44, 0 },
    { 120, 182, 10, 104, 44, 2 },
    { 130, 78, 22, 104, 45, 0 },
    { 130, 182, 22, 104, 45, 2 },
    { 152, 78, 336, 104, 1, 0 },
    { 152, 182, 336, 104, 1, 2 },
    { 488, 78, 22, 104, 45, 1 },
    { 488, 182, 22, 104, 45, 3 },
    { 510, 78, 10, 104, 44, 1 },
    { 510, 182, 10, 104, 44, 3 },
};
void draw_sprites(YnSprite *sprite, s32 count, s32 x, s32 y, s32 colour);

typedef struct YnRect {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s32 colour;
    s16 u0;
    s16 v0;
    s16 u1;
    s16 v1;
} YnRect;

s16 D_005EB1E0[208] = {
    1, 1, 64, 58, 49, 1, 16, 58,
    67, 1, 32, 43, 83, 1, 16, 43,
    67, 46, 22, 32, 81, 46, 8, 32,
    1, 61, 32, 32, 17, 61, 16, 32,
    127, 1, 32, 32, 127, 35, 32, 32,
    1, 95, 16, 16, 1, 111, 16, 16,
    17, 111, 16, 16, 17, 95, 16, 16,
    15, 108, 1, 1, 35, 89, 16, 16,
    35, 105, 16, 16, 51, 105, 16, 16,
    51, 89, 16, 16, 49, 102, 1, 1,
    101, 1, 16, 28, 114, 1, 4, 28,
    101, 31, 24, 24, 101, 55, 24, 24,
    95, 81, 24, 24, 69, 81, 24, 24,
    118, 50, 1, 1, 121, 31, 4, 24,
    101, 53, 24, 4, 121, 55, 4, 24,
    95, 81, 24, 4, 127, 69, 30, 30,
    141, 69, 16, 30, 127, 101, 26, 26,
    35, 61, 11, 11, 161, 1, 36, 36,
    161, 39, 36, 36, 199, 1, 32, 36,
    223, 1, 8, 36, 199, 39, 30, 30,
    240, 0, 16, 16, 240, 16, 16, 16,
    233, 39, 22, 32, 244, 39, 8, 32,
    1, 1, 10, 58, 41, 1, 22, 58,
    1, 129, 20, 20, 23, 129, 20, 20,
    45, 129, 20, 20, 67, 129, 20, 20,
    0, 0, 511, 447, 0, 0, 0, 0,
};
void emit_scaled_sprite_with_depth(YnRect *rect, s32 arg);

/* The proxy settings, kept at 0xED0 in the network settings work area. */
typedef struct ObProxy {
    s32 use;            /* 1: go through a proxy */
    u16 port;
    u16 securePort;
    char host[0x100];
    u8 secureHost[0x100];
} ObProxy;

char D_005FE140[] = "cdrom0:\\NTGUI2\\YN_FILEJ.BIN;1";       /* "cdrom0:\\NTGUI2\\YN_FILEJ.BIN;1" */

/* The name the card's setting n was read under (its interface name). Code note: a plain sum, to rebuild the
   original's order of adds. */
#define SETTING_NAME(n) ((char *)gNetSettingsWork + (n) * 0x1340 + 0xAF00)

/* Two of the screens' proxy settings: the secure (HTTPS) proxy's port and address. Code note: reached by their place
   in the settings work to rebuild the original's instructions. */
#define PROXY_HTTPS_PORT ((u16 *)((u8 *)gNetSettingsWork + 0xED6))
#define PROXY_HTTPS_NAME ((u8 *)gNetSettingsWork + 0xFD8)

/* Prints the names of the buttons the screen shows.
   The network settings screens (run_settings_screens) draw it every frame: the player sees the button names along the
   bottom (one to three of them, 400 dots down, at 290, 246 and 378, or 178, 290 and 402 dots across, by the screen's
   button set).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 yn_button_font
void yn_button_font(void) {
    char **tbl = D_005EBD30;

    switch (gNetSettingsWork->buttonSet) {
    case 1:
        yn_printf(0x122, 0x190, tbl[0]);
        break;
    case 2:
        yn_printf(0xF6, 0x190, tbl[0]);
        yn_printf(0x17A, 0x190, tbl[1]);
        break;
    case 3:
        yn_printf(0xB2, 0x190, tbl[0]);
        yn_printf(0x122, 0x190, tbl[1]);
        yn_printf(0x192, 0x190, tbl[2]);
        break;
    case 4:
        yn_printf(0xB2, 0x190, tbl[0]);
        yn_printf(0x122, 0x190, tbl[1]);
        yn_printf(0x192, 0x190, tbl[3]);
        break;
    case 5:
        yn_printf(0x122, 0x190, tbl[4]);
        break;
    case 0:
    default:
        break;
    }
}

/* Draws the current screen's title, centred at the top in the title colour.
   The network settings screens draw it every frame: the player sees the screen's name at the top, in yellow
   (0x80008080), then the colour goes back to white.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_title_font(void) {
    char *s;

    yn_set_pal(0x80008080);
    s = D_005EBD70[*(s8 *)((u8 *)gNetSettingsWork + 0x4C)];
    yn_printf(yn_center_x(s, 0x16), 0x20, s);
    yn_set_pal(0x80808080);
}

/* Draws the current screen's fields, chosen by the screen's text number (gNetSettingsWork->screen), then that
   screen's own lines.
   The network settings screens draw it every frame. The text screens by what they draw: 1 the list of saved settings; 3
   to 6 and 21 the memory card slots; 7 the network devices; 9 the user ID and password; 11 the console's address,
   netmask and router; 13 the two name servers; 14 and 15 a name typed in (shown with a stand-in text when empty); 16 to
   18 the saved settings' names; 23 the proxy's addresses and ports; 24 the kinds of connection; the others only their
   lines.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_message_font(void) {
    s32 n;
    s32 i;

    /* Each screen's own fields, by its number; then its lines. */
    switch (gNetSettingsWork->screen) {
    case 1:
        yn_connect_font_sub();
        yn_message_font_sub();
        break;
    case 3: case 4: case 5: case 6: case 21:
        yn_memcard_font_sub();
        yn_message_font_sub();
        break;
    case 7:
        yn_message_font_sub();
        yn_hard_font_sub();
        break;
    case 9:
        yn_message_font_sub();
        Yn_UseridFontSub();
        break;
    case 11:
        yn_ipadrs_font_sub(&gNetSettingsWork->addrs[0], 0x157, 0xC4);
        yn_ipadrs_font_sub(&gNetSettingsWork->addrs[4], 0x157, 0xE0);
        yn_ipadrs_font_sub(&gNetSettingsWork->addrs[8], 0x157, 0xFC);
        yn_message_font_sub();
        break;
    case 13:
        yn_ipadrs_font_sub(&gNetSettingsWork->addrs[12], 0x157, 0xC4);
        yn_ipadrs_font_sub(&gNetSettingsWork->addrs[16], 0x157, 0xFC);
        yn_message_font_sub();
        break;
    case 14:
        yn_adname_font_sub((u8 *)gNetSettingsWork + 0x8BC, D_005FDC50, 0x115, 0xE0, 0x18);
        yn_message_font_sub();
        break;
    case 15:
        yn_adname_font_sub(&gNetSettingsWork->unkAD0, D_005FDC70, 0x115, 0xE0, 0x18);
        yn_message_font_sub();
        break;
    case 16: case 17: case 18:
        for (i = 0; i < 3; i++) {
            n = gNetSettingsWork->unk1E + i;
            if (n < gNetSettingsWork->entryCount) {
                yn_prname_font_sub((u8 *)yn_netcnf_search_usr_name((YnNetcnf *)gNetSettingsWork->unk1180,
                                                              SETTING_NAME(n)),
                              n, 0x65, i * 0x1C + 0xC4, 0x26);
            }
        }
        yn_message_font_sub();
        break;
    case 23:
        yn_adname_font_sub(&gNetSettingsWork->proxyHttp, D_005FDC90, 0x157, 0xBA, 0x12);
        yn_adname_font_sub(PROXY_HTTPS_NAME, D_005FDCB0, 0x157, 0xEA, 0x12);
        yn_port_font_sub(&gNetSettingsWork->proxyHttpPort, 0x157, 0xD2);
        yn_port_font_sub(PROXY_HTTPS_PORT, 0x157, 0x102);
        yn_message_font_sub();
        break;
    case 24:
        yn_hard_more_font_sub();
        yn_message_font_sub();
        break;
    default:
    case 2: case 8: case 10: case 12: case 19: case 20: case 22:
        yn_message_font_sub();
        break;
    case 0:
        break;
    }
}

/* Prints the current screen's lines.
   yn_message_font calls it every frame for the screen on show: the player reads the screen's fixed lines, each centred
   when its x is -1.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_message_font_sub(void) {
    YnLine *l;
    s8 n;
    s8 i;

    l = D_005EC000[gNetSettingsWork->screen];
    n = D_005EC070[gNetSettingsWork->screen];
    for (i = 0; i < n; i++, l++) {
        s16 x = l->x;

        if (x == -1) {
            x = yn_center_x(l->text, 0x16);
        }
        Yn_PrintLine(x, l->y, l->text);
    }
}


/* NOT USED BY FILE 2: its own is in online/lobby/network_settings/settings_drawing_f2.c. */
/* Draws two rows of the saved connection settings list, each "number. name", then the line for the entry under the
   cursor. The player sees the settings list; yn_message_font draws it every frame on text screen 1.
   Colours: plain white (0x80808080); red (0x80000080) for an empty entry. An entry the list marks as not usable, or
   whose name is not found on the card, is drawn in red with "cannot be used" in place of its name (dark grey,
   0x80404040, is set first for it, but the red always replaces it before anything is drawn). Names are shortened to
   fit and turned from UTF-8 (how Sony's file stores text) into Shift-JIS (how this game's font reads it).
   Last, once the list is set up (its detail level is 2 from the list's first step), the entry under the cursor:
   its adapter's name and maker, or a stand-in line when the entry is empty.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 yn_connect_font_sub
void yn_connect_font_sub(void) {
    char name[256];
    char text[256];
    char *found;
    s32 i;

    yn_set_pal(0x80808080);
    /* Two rows, 26 dots apart from 204 down: the colour by the entry's state, then its name. */
    for (i = 0; i < 2; i++) {
        if (gNetSettingsWork->unk1E + i >= gNetSettingsWork->entryCount) {
            break;
        }
        if (gNetSettingsWork->entries[gNetSettingsWork->listTop + i].id == -1) {
            yn_set_pal(0x80000080);
        } else if (gNetSettingsWork->entries[gNetSettingsWork->listTop + i].state == 2) {
            yn_set_pal(0x80404040);
        }
        /* The name the player gave the setting, or "cannot be used" in red. */
        found = yn_netcnf_search_usr_name((YnNetcnf *)gNetSettingsWork->unk1180,
                                          SETTING_NAME(gNetSettingsWork->listTop + i));
        if (found == 0 || gNetSettingsWork->entries[gNetSettingsWork->listTop + i].state == 2) {
            yn_set_pal(0x80000080);
            strcpy(name, D_005FDD38);
        } else {
#ifdef VERSION_F1_US    /* US File 1 prints the name as it is stored */
            Yn_CopyForPrint(name, (u8 *)found, 0x2C);
#else
            Yn_CopyForPrint(text, (u8 *)found, 0x2C);
            yn_utf8_to_sjis(name, text);
#endif
        }
        sprintf(text, D_005FDD48, (i + 1) + gNetSettingsWork->listTop, name);
        yn_printf(0x2C, i * 0x1A + 0xCC, text);
        yn_set_pal(0x80808080);
    }
    /* The entry under the cursor, at 265 down. */
    if (gNetSettingsWork->listDetail >= 2) {
        if (gNetSettingsWork->entries[gNetSettingsWork->cursor].state == 0) {
            strcpy(name, D_005FDD50);
        } else {
            sprintf(name, D_005FDD68, gNetSettingsWork->entries[gNetSettingsWork->cursor].name,
                    gNetSettingsWork->entries[gNetSettingsWork->cursor].vendor);
        }
        yn_printf(0x2C, 0x109, name);
    }
}

/* Prints the network devices from the first one shown, the ones that are ready.
   yn_message_font draws it every frame on the devices screen (text screen 7). It looks through all 35 places of the
   attached-devices list and prints the ready ones ("maker product"), 28 dots apart from the first one shown.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 yn_hard_font_sub
void yn_hard_font_sub(void) {
    char text[256];
    s32 i;
    s32 line = 0;
    s32 ready = 0;
    DEVW *d;

    yn_set_pal(0x80808080);
    for (i = 0; i < 35; i++) {
        d = &DeviceWork[i];
        if (d->state != -1) {
            if (US_F1(d->unk08, d->state) == 1) {
                yn_set_pal(0x80808080);
            } else {
                yn_set_pal(0x80404040);
            }
            if (d->state == 1 && ready >= gNetSettingsWork->unk1D) {
                sprintf(text, D_005FDD78, d->vendor, d->product);
                yn_printf(0x65, line * 0x1C + 0xC4, text);
                line++;
            }
            ready++;
        }
    }
    yn_set_pal(0x80808080);
}

/* match: the next two functions were built with the compiler's optimisation level 4, as the original was. */
#pragma push
#pragma optimization_level 4
/* Prints the three kinds of connection the list shows.
   yn_message_font draws it every frame on text screen 24: three rows, 28 dots apart.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_hard_more_font_sub(void) {
    s8 i;

    for (i = 0; i < 3; i++) {
        yn_printf(0x65, i * 0x1C + 0xC4, D_005EBD50[gNetSettingsWork->unk1C + i]);
    }
}

/* Prints the two memory card slots, dark when no card is in them.
   yn_message_font draws it every frame on the memory card screens (text screens 3 to 6 and 21): the slots are 56 dots
   apart; a slot with no card is dark grey (0x80404040).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_memcard_font_sub(void) {
    s8 i;

    for (i = 0; i < 2; i++) {
        if (gNetSettingsWork->cardSlots & (1 << i)) {
            yn_set_pal(0x80808080);
        } else {
            yn_set_pal(0x80404040);
        }
        yn_printf(JP_US(0xCF, 0xDB), i * 0x38 + 0xC4, D_005EBD18[i + 1]);
    }
    yn_set_pal(0x80808080);
}

#pragma pop

/* Prints the user ID and the password, one under the other (196 and 252 down). The user ID is cut to fit 24 letters
   (Yn_CopyForPrint ends a cut one with dots); the password is shown as stars, and one over 24 letters as 22 stars and
   two dots. When either is not set, its stand-in line shows instead: "[ ----- USER ID ------ ]" or
   "[ ----- PASSWORD ----- ]".
   yn_message_font draws it every frame on the user ID and password screen (text screen 9).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 Yn_UseridFontSub
void Yn_UseridFontSub(void) {
    char shown[64];
    char name[64];
    s32 i;
    s32 n;

    if (gNetSettingsWork->unk4BC == 0) {
        yn_printf(0x115, 0xC4, D_005FDD80);
    } else {
        sceNetcnfifConvAuthname((char *)&gNetSettingsWork->unk4BC, name, 0x20);
        Yn_CopyForPrint(shown, (u8 *)name, 0x18);
        yn_printf(0x115, 0xC4, shown);
    }
    if (gNetSettingsWork->unk6BC == 0) {
        yn_printf(0x115, 0xFC, D_005FDDA0);
    } else {
        n = Yn_Strlen((char *)&gNetSettingsWork->unk6BC);
        if (n > 0x18) {
            for (i = 21; i >= 0; i--) {
                shown[i] = '*';
            }
            shown[0x18] = 0;
            shown[0x16] = '.';
            shown[0x17] = '.';
        } else {
            for (i = 0; i < n; i++) {
                shown[i] = '*';
            }
            shown[i] = 0;
        }
        yn_printf(0x115, 0xFC, shown);
    }
}

/* The four numbers of an address, each in three columns with leading blanks, separated by dots.
   yn_message_font draws it every frame for each address on the address screens (text screens 11 and 13).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 yn_ipadrs_font_sub
void yn_ipadrs_font_sub(u8 *ip, s16 x, s16 y) {
    char text[64];
    s32 i;
    char *p = text;
    s32 v;
    u8 hundreds;
    u8 tens;
    u8 ones;

    for (i = 0; i < 4; i++) {
        v = *ip++;
        tens = v / 10 % 10;
        ones = v % 10;
        hundreds = v / 100;
        if (hundreds == 0) {
            *p++ = ' ';
            if (tens == 0) {
                *p++ = ' ';
            } else {
                *p++ = tens + '0';
            }
        } else {
            *p++ = hundreds + '0';
            *p++ = tens + '0';
        }
        p[0] = ones + '0';
        p[1] = '.';
        p[2] = ' ';
        p += 3;
    }
    p[-2] = 0;
    yn_printf(x, y, text);
}

/* Prints a port number: right-aligned, or all five digits while it is being edited.
   yn_message_font draws it every frame for the two proxy ports (text screen 23).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 yn_port_font_sub
void yn_port_font_sub(u16 *port, s16 x, s16 y) {
    s8 d[8];
    char text[72];
    s32 i;
    s32 div;
    s32 started;
    s32 count;
    s32 j;
    s32 n;

    started = 0;
    div = 10000;
    for (i = 0, count = 0; i < 5; i++) {
        d[i] = (*port / div) % 10;
        div = div / 10;
        if (d[i] != 0) {
            started = 1;
        }
        if (started != 0) {
            count++;
        }
    }
    if (count == 0) {
        count++;
    }
    if (gNetSettingsWork->numEditing == 0 || gNetSettingsWork->numTarget != port) {
        n = 0x12 - count;
        for (i = 0; i < n; i++) {
            text[i] = ' ';
        }
        sprintf(text + n, D_005FDDC0, *port);
    } else {
        for (i = 12; i >= 0; i--) {
            text[i] = ' ';
        }
        n = 13;
        for (j = 0; j < 5; j++) {
            text[n++] = d[j] + '0';
        }
        text[n] = 0;
    }
    yn_printf(x, y, text);
}

/* Prints row n of the settings list: its number and name (cut to len bytes), or that it is not set.
   yn_message_font draws it every frame for each row of the saved settings' names (text screens 16 to 18); an entry with
   no name is drawn in red as "not set".
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_prname_font_sub(u8 *src, s32 n, s16 x, s16 y, s32 len) {
    char text[256];
    char line[256];

    if (src == NULL) {
        yn_set_pal(0x80000080);
        strcpy(text, D_005FDDC8);
        sprintf(line, D_005FDD48, n + 1, text);
        yn_printf(x, y, line);
        yn_set_pal(0x80808080);
    } else {
#if defined(VERSION_F1_US) || (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))
        Yn_CopyForPrint(text, src, len);     /* no conversion on US File 1 and File 2's US and PAL discs */
#else
        Yn_CopyForPrint(line, src, len);
        yn_utf8_to_sjis(text, line);
#endif
        sprintf(line, D_005FDD48, n + 1, text);
        yn_printf(x, y, line);
    }
}

/* Prints text at (x, y) cut to w bytes, or label when text is empty.
   yn_message_font draws it every frame for a typed name or address (text screens 14, 15 and 23).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00ACCB70
// src: MH1 0x00539140
void yn_adname_font_sub(u8 *text, char *label, s16 x, s16 y, s32 w) {
    char buf[64];

    if (*text == 0) {
        yn_printf(x, y, label);
        return;
    }
    Yn_CopyForPrint(buf, text, w);
    yn_printf(x, y, buf);
}


/* Draws the current dialog's box and, where it has a choice, the cursor on it.
   draw_screen_pictures draws it every frame: the player sees the message box (picture part 0x1B, the box), and for a
   message with a choice the cursor on it (part 0x1A, 30 dots a row); message 35 shows part 0x1E instead, 36 dots lower.
   Messages are numbered; their words sit in the game's message table.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 yn_dialog_draw
void yn_dialog_draw(void) {
    switch ((u8)gNetSettingsWork->msg) {
    case 2: case 5: case 6: case 7: case 8: case 9: case 11: case 12: case 13: case 14: case 15: case 19: case 20:
    case 21: case 22: case 23: case 25: case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 34:
    case 36: case 42: case 43: case 44: case 45: case 46: case 47: case 50: case 51: case 52: case 54: case 56:
        yn_sprite_draw_sub(0x1B, 0, 0);
        break;
    case 1: case 3: case 4: case 10: case 24: case 26: case 48: case 49: case 53: case 55:
        yn_sprite_draw_sub(0x1B, 0, 0);
        yn_sprite_draw_sub(0x1A, 0, (s16)(-gNetSettingsWork->answer * 30));
        break;
    case 16: case 17: case 18: case 37: case 38: case 39: case 40: case 41:
        yn_sprite_draw_sub(0x1B, 0, 0);
        if (gNetSettingsWork->unk23 != 3) {
            yn_sprite_draw_sub(0x1A, 0, (s16)(-gNetSettingsWork->answer * 30));
        }
        break;
    case 35:
        yn_sprite_draw_sub(0x1B, 0, 0);
        yn_sprite_draw_sub(0x1E, 0, 0x24);
        break;
    case 0:
        break;
    }
}

/* Prints the current dialog's text; yn_dialog_font_memcard gets the line that names the memory card slot.
   The network settings screens (run_settings_screens) draw it every frame while a message is up: the player reads the
   message's lines.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 yn_dialog_font_sub
void yn_dialog_font_sub(void) {
    yn_set_z(-0x10);
    switch ((u8)gNetSettingsWork->msg) {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 12: case 13: case 14: case 15: case 19: case 20:
    case 21: case 22: case 23: case 24: case 26: case 27: case 30: case 35: case 43: case 44: case 45: case 47:
    case 48: case 49: case 50: case 53: case 54: case 55: case 56:
        print_message_lines();
        break;
    case 8: case 31: case 46:
        yn_dialog_font_memcard(F1_US(F2_WEST(2, 3), 4));
        break;
    case 9: case 10:
        yn_dialog_font_memcard(F1_US(0, 1));
        break;
    case 11:
        yn_dialog_font_memcard(F1_US(F2_WEST(1, 2), 3));
        break;
    /* These messages each have their own case, as the original does (Code note: one shared case would not rebuild
       it). */
    case 28: case 51:
        yn_dialog_font_memcard(F1_US(F2_WEST(0, 1), 2));
        break;
    case 29:
        yn_dialog_font_memcard(US_F1(2, 0));
        break;
    case 32:
        yn_dialog_font_memcard(F1_US(F2_WEST(0, 1), 2));
        break;
    case 33:
        yn_dialog_font_memcard(F1_US(F2_WEST(0, 1), 2));
        break;
    case 34:
        yn_dialog_font_memcard(US_F1(1, 0));
        break;
    case 52:
        yn_dialog_font_memcard(US_F1(2, 0));
        break;
    case 16: case 17: case 18: case 37: case 38: case 39: case 40: case 41:
        if (gNetSettingsWork->unk23 == 3) {
            yn_dialog_font_without_yesno();
        } else {
            print_message_lines();
        }
        break;
    case 25:
        print_message_lines();
        yn_dialog_font_setting();
        break;
    case 36: case 42:
        /* Messages 36 and 42: two lines, and a third that blinks: shown for 32 frames, hidden for 32 (about a
           second each), by the screens' frame count. */
        yn_dialog_font_once(0);
        yn_dialog_font_once(1);
        if (gNetSettingsWork->timer & 0x20) {
            yn_dialog_font_once(2);
        }
        break;
    case 0:
        break;
    }
    yn_set_z(-0x20);
}

/* Prints the current message's lines.
   yn_dialog_font_sub draws it every frame for most messages: the player reads the message's lines, each centred when
   its x is -1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void print_message_lines(void) {
    YnLine *l;
    s8 n;
    s8 i;

    l = gNetSettingsMsgLines[(u8)gNetSettingsWork->msg];
    n = gNetSettingsMsgLineCounts[(u8)gNetSettingsWork->msg];
    for (i = 0; i < n; i++, l++) {
        s16 x = l->x;

        if (x == -1) {
            x = yn_center_x(l->text, 0x16);
        }
        Yn_PrintLine(x, l->y, l->text);
    }
}


/* Prints the dialog's lines without the last three, its buttons.
   yn_dialog_font_sub draws it every frame for the messages that ask a question, when that question is shown without its
   answers.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 yn_dialog_font_without_yesno
void yn_dialog_font_without_yesno(void) {
    YnLine *l = gNetSettingsMsgLines[(u8)gNetSettingsWork->msg];
    s8 n = gNetSettingsMsgLineCounts[(u8)gNetSettingsWork->msg] - 3;
    s8 i;
    s16 x;

    for (i = 0; i < n; i++, l++) {
        x = l->x;
        if (x == -1) {
            x = yn_center_x(l->text, 0x16);
        }
        yn_print_line(x, l->y, l->text);
    }
}

/* Prints one line of the dialog.
   yn_dialog_font_sub draws it every frame for messages 36 and 42, one line at a time.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 yn_dialog_font_once
void yn_dialog_font_once(s32 line) {
    YnLine *l = gNetSettingsMsgLines[(u8)gNetSettingsWork->msg];
    s16 x;

    l += line;
    x = l->x;
    if (x == -1) {
        x = yn_center_x(l->text, 0x16);
    }
    yn_print_line(x, l->y, l->text);
}

/* Prints the current message's lines; File 1 puts the memory card slot's number (1 or 2) in line sel.
   yn_dialog_font_sub draws it every frame for the memory card messages, so the player reads which slot (1 or 2) the
   message is about.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_dialog_font_memcard(s32 sel) {
#ifndef VERSION_F2
    char buf[256];
#endif
    s8 count;
    YnLine *l;
    s8 i;
    s16 x;

    l = gNetSettingsMsgLines[(u8)gNetSettingsWork->msg];
    count = gNetSettingsMsgLineCounts[(u8)gNetSettingsWork->msg];
    for (i = 0; i < count; i++, l++) {
        x = l->x;
        if (x == -1) {
            x = yn_center_x(l->text, 0x16);
        }
#ifndef VERSION_F2
        if (i == sel) {
            sprintf(buf, l->text, yn_mc_get_current((YnCardCheck *)((u8 *)gNetSettingsWork + 0x10D8)) + 1);
            yn_printf(x, l->y, buf);
            continue;
        }
#endif
        Yn_PrintLine(x, l->y, l->text);
    }
}


/* NOT USED BY FILE 2: its own is in online/lobby/network_settings/settings_drawing_f2.c. */
/* Draws the summary of the chosen connection setting, one line under another 25 dots apart from 130 down:
   - the adapter (name and maker), or "cannot be used" in red;
   - the kind of connection;
   - for a PPPoE setting (the kind where the provider asks for a login): the login name; for a DHCP setting (the
     kind where the provider hands the console its address): the console's host name; else the fixed addresses:
     the console's address, the netmask (which addresses count as the home network) and the router's address;
   - the two name servers (the computers that turn site names into addresses). An empty first one, or an empty host
     name, shows a stand-in text; an empty second one shows the same stand-in when the first is empty too, else the
     "not set" text.
   yn_dialog_font_sub draws it every frame for message 25, the summary of one setting.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 yn_dialog_font_setting
void yn_dialog_font_setting(void) {
    char raw[512];
    char text[512];
    YnEntry *e;
    NetcnfData *config;
    s32 kind;
    s32 y;

    y = 0x82;
    e = &gNetSettingsWork->entries[gNetSettingsWork->cursor];
    config = (NetcnfData *)e->config;
    /* The adapter line, or "cannot be used" in red; then back to white. */
    if (e->state == 1) {
        sprintf(raw, D_005FDFB0, e->name, e->vendor);
        Yn_CopyForPrint(text, (u8 *)raw, 0x2E);
    } else {
        yn_set_pal(0x80000080);
        strcpy(text, D_005FDFD0);
    }
    yn_set_pal(0x80808080);
    yn_printf(0x44, y, text);
    y += 0x19;
    if (config != 0 && e->state == 1) {
        /* The kind of connection (the file's numbers 1, 2, 3, 5 and 6 are the list's 0 to 4). */
        switch (config->phyConfig) {
        case 1:
            kind = 0;
            break;
        case 2:
            kind = 1;
            break;
        case 3:
            kind = 2;
            break;
        case 5:
            kind = 3;
            break;
        case 6:
            kind = 4;
            break;
        }
        sprintf(raw, D_005FDFF0, D_005EBD50[kind]);
        Yn_CopyForPrint(text, (u8 *)raw, 0x2C);
        yn_printf(0x44, y, text);
        y += 0x19;
        /* PPPoE: the login name; DHCP: the host name; else the three fixed addresses. */
        if (config->pppoe == 1) {
            Yn_CopyForPrint(raw, (u8 *)config->authName, 0x1C);
            sceNetcnfifConvAuthname(raw, text, 0x100);
            sprintf(raw, D_005FE010, text);
            yn_printf(0x44, y, raw);
            y += 0x19;
        } else if (config->dhcp == 1) {
            if (config->dhcpHostname[0] == 0) {
                strcpy(raw, D_005FB9F0);
            } else {
                Yn_CopyForPrint(raw, (u8 *)config->dhcpHostname, 0x1C);
            }
            sprintf(text, D_005FE030, raw);
            yn_printf(0x44, y, text);
            y += 0x19;
        } else if (config->address[0] != 0) {
            yn_dialog_font_ip_sub((u8 *)text, (u8 *)config->address);
            sprintf(raw, D_005FE050, text);
            yn_printf(0x44, y, raw);
            y += 0x19;
            yn_dialog_font_ip_sub((u8 *)text, (u8 *)config->netmask);
            sprintf(raw, D_005FE070, text);
            yn_printf(0x44, y, raw);
            y += 0x19;
            yn_dialog_font_ip_sub((u8 *)text, (u8 *)config->gateway);
            sprintf(raw, D_005FE090, text);
            yn_printf(0x44, y, raw);
            y += 0x19;
        }
        /* The two name servers. */
        if (config->dns1Address[0] == 0) {
            strcpy(raw, D_005FB9F0);
        } else {
            yn_dialog_font_ip_sub((u8 *)raw, (u8 *)config->dns1Address);
        }
        sprintf(text, D_005FE0B0, raw);
        yn_printf(0x44, y, text);
        if (config->dns2Address[0] == 0) {
            if (config->dns1Address[0] == 0) {
                strcpy(raw, D_005FB9F0);
            } else {
                strcpy(raw, D_005FDDC8);
            }
        } else {
            yn_dialog_font_ip_sub((u8 *)raw, (u8 *)config->dns2Address);
        }
        sprintf(text, D_005FE0D0, raw);
        yn_printf(0x44, y + 0x19, text);
    }
}

/* Copies the dotted address src to dst with each of its four numbers right-aligned in three characters.
   Both games' setting summaries (yn_dialog_font_setting) call it for each address, so the numbers line up in columns.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00ACD840
// src: MH1 0x00539B60
void yn_dialog_font_ip_sub(u8 *dst, u8 *src) {
    u8 num[4];
    s32 i;
    s32 n;
    s32 j;

    for (i = 0; i < 4; i++) {
        n = 0;
        while (*src != '.' && *src != 0) {
            num[n++] = *src++;
        }
        for (j = n; j < 3; j++) {
            *dst++ = ' ';
        }
        for (j = 0; j < n; j++) {
            *dst++ = num[j];
        }
        *dst++ = *src++;
    }
    *dst = 0;
}

/* Prints the current help text's lines.
   The network settings screens draw it every frame: the player reads the help lines at the bottom for the row under the
   cursor.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_help_font(void) {
    YnLine *l;
    s8 n;
    s8 i;

    l = D_005ECA20[(s8)gNetSettingsWork->help + (s8)gNetSettingsWork->helpVariant];
    n = D_005ECAC0[(s8)gNetSettingsWork->help + (s8)gNetSettingsWork->helpVariant];
    for (i = 0; i < n; i++, l++) {
        s16 x = l->x;

        if (x == -1) {
            x = yn_center_x(l->text, 0x16);
        }
        yn_printf(x, l->y, l->text);
    }
}



/* Sets the width and height, in dots, of the letters printed after it.
   The network settings screens call it before they draw their text.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_set_size(s16 a, s16 b) {
    set_font_glyph_sizes(a, b);
}

/* Sets the depth of the text printed after it, which decides what it is drawn in front of.
   The settings screens call it with -16 while they draw a message box's text and -32 after it; draw_screen_pictures
   uses -48 for the screen's pictures and -24 for the box, so the box covers the pictures and its text covers the box.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_set_z(s32 z) {
    set_active_font_draw_order_second_entry(z);
}

/* Takes a letter-width setting and ignores it: it only runs a font routine that does nothing. (Half-width letters are
   the narrow ones, as wide as half a Japanese letter.)
   The network settings screens call it before they draw their text.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_set_halftype(s32 type) {
    Font_SetHalfType();
}

/* Always 1: the letter-width setting (half-width, the narrow letters) the text routines ask for.
   The network settings screens ask it before they draw their text.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 yn_get_halftype(void) {
    return 1;
}

/* The x that centres the text str on the 640-dot screen. The text is in Shift-JIS, the way this game stores Japanese:
   a Japanese letter takes two bytes and counts w dots wide, a plain letter one byte and w / 2 dots.
   The settings screens' text drawing calls it for every line marked to be centred.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s16 yn_center_x(char *str, s32 w) {
    u8 *text;
    s32 i;
    s32 half;
    s32 full;

    text = (u8 *)str;
    half = 0;
    full = 0;
    for (i = 0; i < 256; i++) {
        if (*text == 0) {
            break;
        }
        if (*text >= 128) {
            text++;
            full++;
        } else {
            half++;
        }
        text++;
    }
    return (640 - w * full - w * half / 2) / 2;
}


/* The number of bytes in the text s (a Japanese letter counts as two).
   Yn_UseridFontSub calls it to count the password's letters before it shows them as stars.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 Yn_Strlen(char *s) {
    return strlen(s);
}

/* Copies src to dst for printing: doubles each % sign, keeps two-byte characters whole and, when src is over max
   bytes, cuts it near max - 3 and ends it with dots: File 1 fills up to max, File 2 (as in MH2) puts two. No src
   (0) gives an empty dst.
   The settings screens call it for every name or address they show that may be too long for its place.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00ACDBF0
void Yn_CopyForPrint(char *dst, u8 *src, s32 max) {
    s32 cut;
    s32 n;
    s32 ch;
#ifdef VERSION_F2
    s32 i;
#endif

    if (src != NULL) {
        cut = 0;
        if ((u32)strlen((char *)src) > max) {
            cut = 1;
        }
        n = 0;
        while ((ch = *src) != 0) {
            if (ch >= 128) {
                dst[0] = ch;
                n += 2;
                dst[1] = src[1];
                src += 2;
                dst += 2;
            } else {
                if (ch == '%') {
                    *dst++ = '%';
                }
                n++;
                *dst++ = *src++;
            }
            if (cut != 0 && n > max - 3) {
#ifdef VERSION_F2
                for (i = 0; i < 2; i++) {
                    *dst++ = '.';
                }
#else
                while (n < max) {
                    *dst++ = '.';
                    n++;
                }
#endif
                *dst = 0;
                return;
            }
        }
    }
    *dst = 0;
}

/* Copies the text src to dst; with no src (0), dst is left empty.
   The settings list (Yn_NetcnfMenuMove) calls it to copy a setting's name, which may be missing.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00ACDD00
// src: MH1 0x0053A100
void yn_strcpy(char *dst, char *src) {
    if (src == NULL) {
        *dst = 0;
        return;
    }
    strcpy(dst, src);
}


/* Starts editing a port number: notes where the number is kept and a copy of its value (to put back on cancel),
   with the cursor on its last digit, the ones (the right-hand one).
   The proxy page (Yn_NetcnfMenuMove) calls it when the player starts typing a port number.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_port_init(u16 *value) {
    gNetSettingsWork->numTarget = value;
    gNetSettingsWork->numBackup = *value;
    gNetSettingsWork->numStep = 1;
    gNetSettingsWork->numDigitPos = 0;
}

/* Keeps this frame's repeating button presses (buttons held long enough to repeat, like a key on a keyboard) in the
   settings screens' work.
   The network settings screens call it every frame; the number editor (Yn_NetcnfMenuMove's step 12) uses these presses
   to keep changing a digit while up or down is held.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Yn_KeepRepeat(ObUnk18 *p) {
    gNetSettingsWork->unk30 = p->unk18;
}

/* Opens the on-screen keyboard on a copy of text; kind picks which letters it offers (0, 1 or 2: keyboard layouts 8,
   9 and 10). Two debug prints (left from development, shown on no screen) give the text's length before and after.
   The settings list (Yn_NetcnfMenuMove) calls it when the player picks a text to type (a name, a login, a proxy's
   address); the player sees the on-screen keyboard open 64 dots in from the left and 300 down.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_keyboard_init(s32 kind, char *text) {
    char *copy = (char *)gNetSettingsWork + 0x58;

    memset(copy, 0, 0x200);
    *(char **)((u8 *)gNetSettingsWork + 0x54) = text;
    strcpy(copy, text);
    printf(D_005FE0E8, strlen(text), text);
    printf(D_005FE0E8, strlen(copy), copy);
    SoftKeyboard_pos_set(64.0f, 0x12C);
    switch (kind) {
    case 0:
        SoftKeyboard_set(0, 8, 0xFF, text);
        break;
    case 1:
        SoftKeyboard_set(0, 9, 0xFF, text);
        break;
    case 2:
        SoftKeyboard_set(0, 0xA, 0xFF, text);
        break;
    }
}

/* One frame of the on-screen keyboard over the settings screens. Returns 1 once it is closed, writing what was typed
   back in narrow (half-width) letters when it was entered, and 0 while it is up. While it is up it marks the
   keyboard as shown, so it is drawn.
   The settings list (Yn_NetcnfMenuMove) runs it every frame while the player types.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 run_soft_keyboard(void) {
    switch ((s8)SoftKeyboard_move((u8 *)gNetSettingsWork + 0x58, gMenuPadHeld[0], (s16)(gMenuPad.pressed % 0xFFFF))) {
    case 0:
        gKeyboardShown = 1;
        break;
    case 1:
        SoftKeyboard_exit();
#ifdef VERSION_F1_US    /* US File 1 passes the two the other way round */
        to_half_width(*(u8 **)((u8 *)gNetSettingsWork + 0x54), (u8 *)gNetSettingsWork + 0x58);
#else
        to_half_width((u8 *)gNetSettingsWork + 0x58, *(u8 **)((u8 *)gNetSettingsWork + 0x54));
#endif
        return 1;
    case -1:
        SoftKeyboard_exit();
        return 1;
    }
    return 0;
}

/* Marks the on-screen keyboard as not up, so that it is not drawn this frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void clear_keyboard_shown(void) {
    gKeyboardShown = 0;
}

/* Copies src to dst, with wide (full-width, as wide as a Japanese letter) symbols, digits and letters turned into
   their narrow (half-width) forms; the long-vowel dash and others stay.
   run_soft_keyboard calls it when the player finishes typing, so what they typed is stored in the plain narrow letters
   the network settings need.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void to_half_width(u8 *src, u8 *dst) {
    u8 c2;
    s32 c;

    while ((c = *src) != 0) {
        if (c >= 0x80) {
            c2 = src[1];
            src += 2;
            if (c == 0x81) {
                if (c2 == 0x5B) {
                    dst[0] = c;
                    dst[1] = c2;
                    dst += 2;
                } else if (c2 >= 0x40 && c2 < 0xA0) {
                    *dst++ = D_005ECAF0[c2 - 0x40];
                }
            } else if (c == 0x82) {
                if (c2 >= 0x4F && c2 < 0x59) {
                    *dst++ = c2 - 0x1F;
                } else if (c2 >= 0x60 && c2 < 0x7A) {
                    *dst++ = c2 - 0x1F;
                } else if (c2 >= 0x81 && c2 < 0x9B) {
                    *dst++ = c2 - 0x20;
                } else {
                    dst[0] = c;
                    dst[1] = c2;
                    dst += 2;
                }
            } else {
                dst[0] = c;
                dst[1] = c2;
                dst += 2;
            }
        } else {
            *dst = c;
            src++;
            dst++;
        }
    }
    *dst = 0;
}

/* Draws the current screen's picture parts: the backdrop (File 1), the parts and buttons, and the dialog over them.
   The network settings screens (run_settings_screens) draw it every frame: the player sees the screen's windows,
   buttons and message box.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_screen_pictures(void) {
    /* How the pictures are drawn: mixed with what is behind them by their see-through value, parts that are almost
       fully see-through skipped (the alpha test), smoothed when stretched in File 1 only (the filter), and with
       their depth written so nearer things cover them. */
    flSetRenderState(RS_BLEND_ON, 0x01000000);
    flSetRenderState(RS_BLEND, 0x32);
    flSetRenderState(RS_ALPHA_TEST, 5);
    flSetRenderState(RS_ALPHA_REF, 0);
    flSetRenderState(RS_TEX_FILTER, BY_GAME(0x10000, 0));
    flSetRenderState(RS_ZWRITE, 1);
    func_005CD370();
    set_yn_state(-0x30);
#ifndef VERSION_F2
    flReloadTexture(1, &gNetSettingsWork->unkC);
    flSetRenderState(RS_TEXTURE, gNetSettingsWork->unkC);
    yn_sprite_draw_sub(0x20, 0, -0x20);
#endif
    flReloadTexture(1, &gNetSettingsWork->unk8);
    flSetRenderState(RS_TEXTURE, gNetSettingsWork->unk8);
    draw_settings_screen();
    draw_step_part();
    set_yn_state(-0x18);
    yn_dialog_draw();
    yn_set_z(-0x10);
}

/* Sets the depth the next pictures are drawn at (draw_sprites passes it on): the member's name, state, is MH2's.
   draw_screen_pictures sets it twice a frame: -48 for the screen's pictures, -24 for the message box, so the box is
   drawn in front.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void set_yn_state(s32 state) {
    gNetSettingsWork->state = state;
}

/* Does nothing: an empty function the sprite step calls.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_005CD370(void) {
}

/* Draws one numbered part of the settings screens: its pictures, then its glowing ones, which fade in and out with
   the screens' frame count (brightness 128 plus 127 times the sine of pi times the frame over 32, so one fade in and
   out takes 64 frames, about 2 seconds).
   The settings screens' drawing calls it for every picture part on screen.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_sprite_draw_sub(s32 part, s32 x, s32 y) {
    YnSprite *sprite;
    u32 frame;
    s32 count;
    f32 level;

    count = D_005EBC90[part].count;
    draw_sprites(&D_005EB380[D_005EBC90[part].first], count, x, y, -1);
    count = D_005EBC90[part].pulseCount;
    if (count != 0) {
        flSetRenderState(RS_BLEND, 0x12);
        sprite = &D_005EB380[D_005EBC90[part].pulseFirst];
        frame = gNetSettingsWork->timer;
        level = 128.0f + 127.0f * flSin(D_00239EB0 * (f32)frame / 2.0f / 16.0f);
        draw_sprites(sprite, count, x, y, ((u8)(u32)level << 24) | 0xFFFFFF);
        flSetRenderState(RS_BLEND, 0x32);
    }
}

/* Draws count pictures (sprites: flat pictures drawn on screen) moved by x and y dots, in one colour (-1: as they
   are), mirroring each one left to right, upside down or both as its flip asks.
   yn_sprite_draw_sub calls it for each part's pictures every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_sprites(YnSprite *sprite, s32 count, s32 x, s32 y, s32 colour) {
    YnRect rect;
    s32 i;
    s16 *picture;
    s16 left;
    s16 top;
    s16 width;
    s16 height;
    s16 right;
    s16 bottom;

    for (i = 0; i < count; i++) {
        picture = &D_005EB1E0[(s16)(sprite->picture * 4)];
        left = picture[0];
        top = picture[1];
        width = picture[2];
        height = picture[3];
        switch (sprite->flip) {
        case 0:
            right = left + width - 1;
            bottom = top + height - 1;
            break;
        case 1:
            right = left;
            left = right + width - 1;
            bottom = top + height - 1;
            break;
        case 2:
            right = left + width - 1;
            bottom = top;
            top = bottom + height - 1;
            break;
        case 3:
            right = left;
            bottom = top;
            left = right + width - 1;
            top = bottom + height - 1;
            break;
        }
        rect.x = sprite->x + (s16)x;
        rect.y = sprite->y + (s16)y;
        rect.w = sprite->w;
        rect.h = sprite->h;
        rect.u0 = left;
        rect.v0 = top;
        rect.u1 = right;
        rect.v1 = bottom;
        rect.colour = colour;
        emit_scaled_sprite_with_depth(&rect, gNetSettingsWork->state);
        sprite++;
    }
}

/* Clears the settings the connection code reads when it brings the network up, then copies the chosen setting into
   them: how the console gets its address (DHCP with a host name, PPPoE with a login, or fixed addresses), the name
   servers, the kind of connection, and the proxy's addresses when one is used (a mark notes 1 for a web proxy, and
   adds 2 when a secure one is set too). PppRecognize is set to 3 (a setting of the connection code; what 3 picks is
   not known yet). offer_stored_settings and the settings list call it once the player's setting is chosen.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_setup_allwork(NetcnfData *config) {
    ObProxy *proxy = (ObProxy *)((u8 *)gNetSettingsWork + 0xED0);

    SrvType = 0;
    /* Clear the start-up's settings. */
    memset(SrvDomain, 0, 0x100);
    SrvIPAddress = 0;
    SrvPort = 0;
    memset(MyDomain, 0, 0x100);
    memset(MyUserName, 0, 0x100);
    memset(MyPassword, 0, 0x100);
    MyIPAddr = 0;
    MyNetmask = 0;
    MyGateway = 0;
    MyDns1 = 0;
    MyDns2 = 0;
    memset(MyDialNumber, 0, 0xF0);
    memset(MyDialOutline, 0, 0x10);
    MyDialType = 0;
    PppRecognize = 3;
    /* How the address is got: by DHCP with a host name, by PPPoE with a login, or fixed addresses. */
    if (config->dhcp == 1) {
        MyEtherInitMode = 1;
        strcpy(MyDomain, config->dhcpHostname);
    } else if (config->pppoe == 1) {
        MyEtherInitMode = 2;
        strcpy(MyUserName, config->authName);
        strcpy(MyPassword, config->authKey);
    } else {
        MyEtherInitMode = 0;
        MyIPAddr = parse_ipv4_string(config->address);
        MyNetmask = parse_ipv4_string(config->netmask);
        MyGateway = parse_ipv4_string(config->gateway);
    }
    /* The name servers, then the kind of connection. */
    if (config->dns1Address[0] != 0) {
        MyDns1 = parse_ipv4_string(config->dns1Address);
    }
    if (config->dns2Address[0] != 0) {
        MyDns2 = parse_ipv4_string(config->dns2Address);
    }
    switch (config->phyConfig) {
    default:
    case 1:
        NdgNegoMode = 0;
        break;
    case 2:
        NdgNegoMode = 1;
        break;
    case 3:
        NdgNegoMode = 0;
        break;
    case 5:
        NdgNegoMode = 3;
        break;
    case 6:
        NdgNegoMode = 4;
        break;
    }
    D_0023C0B8 = 0;
    /* The proxy's addresses, when one is used. */
    memset(BsProxyUrlstr, 0, 0x100);
    memset(BsProxyUrlstr_S, 0, 0x100);
    if (proxy->use == 1) {
        D_0023C0B8 = 1;
        sprintf(BsProxyUrlstr, D_005FE0F8, proxy->host, proxy->port);
        if (proxy->secureHost[0] != 0) {
            D_0023C0B8 |= 2;
            sprintf(BsProxyUrlstr_S, D_005FE108, proxy->secureHost, proxy->securePort);
        }
    }
}

/* Keeps a copy of the chosen settings, with their proxy settings, as "last time's settings"; next time the settings
   screens open, offer_stored_settings compares the card's settings with this copy to find the one used before.
   offer_stored_settings and the settings list call it once the player's setting is chosen.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_backup_allwork(NetcnfData *data) {
    char err[4];

    err[0] = 0;
    yn_netcnf_ifc_to_work((YnConfig *)D_0035EF00, data, err);
    yn_netcnf_dev_to_work((YnConfig *)D_0035EF00, data);
    D_0035F920[0] = *(NetYnProxy *)((u8 *)gNetSettingsWork + 0xED0);
}

/* Copies the saved proxy settings into the settings screens' work.
   The settings screens' start and the settings list call it before the proxy pages open, so they show the proxy
   settings kept from last time.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_proxy_wk_load(void) {
    *(NetYnProxy2 *)((u8 *)gNetSettingsWork + 0xED0) = D_0035EBE4[0];
}

/* Copies the screens' proxy settings back into the saved ones.
   The settings list (Yn_NetcnfMenuMove) calls it when the player saves the proxy pages.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_proxy_wk_save(void) {
    D_0035EBE4[0] = *(NetYnProxy2 *)((u8 *)gNetSettingsWork + 0xED0);
}

/* Shuts the game down and starts the disc's guide to the network settings (a separate program on the disc). It stops
   the sound, the controllers, the memory card connections, the hardware signals the game listens to (interrupts),
   the movies and the link to the second processor (the IOP), then hands the console to the guide. The settings list
   calls it when the player asks for the setup guide (run_settings_screens, and File 2's quit screen).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_scecom_reboot(void) {
    stop_three_stream_channels();
    func_001A83F0();
    flPS2DmaWait();
    sceGsSyncPath(0, 0);
    close_card_sockets();
    flPADDestroy();
    end_power_off_thread();
    DIntr();
    DisableDmac(flPs2VIF1Control[0]);
    RemoveDmacHandler(flPs2VIF1Control[0], flPs2VIF1Control[2]);
    DisableIntc(0);
    RemoveIntcHandler(0, D_0023BA70);
    EIntr();
    end_movie_playback();
    sceGsSyncVCallback(0);
    sceCdInit(5);
    sceSifExitCmd();
    LoadExecPS2(D_005FE140, 2, D_0023B8E0);
}

/* Texts this file uses.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
#ifndef VERSION_F2
char D_005FE0F8[] = "http://%s:%d";
/* Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
char D_005FE108[] = "https://%s:%d";
#endif

#ifdef VERSION_F2
/* Games: File 2 only.
   Versions: Japanese. */
char D_005FDD78[] = "%s/%s";
#endif
