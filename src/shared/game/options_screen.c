/* GAME.BIN: the options screen, its drawing and its per-frame control. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "ctrl.h"
#include "options.h"
#include "enemy.h"

/* One 2D UI sprite (12 bytes): a picture of the UI atlas, or (kind not 0) a plain box. */
typedef struct {
    s16 id; /* 0x0: in the UI atlas; negative ends a list */
    s8 kind; /* 0x2: 0 a picture, else a box */
    s8 flip; /* 0x3: mirrored */
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} UiSprite;

/* The options screen's state at D_00720BE0. */
typedef struct {
    u8 step;            /* 0x0: 0 set-up, 1 running */
    u8 row;             /* 0x1: 0 to 7 settings, 8 reset to defaults, 9 the quit question, 10 leave, 11 closing */
    u8 phase;           /* 0x2: 0 browsing, 1 answering the quit question, else the closing countdown */
    u8 choice;          /* 0x3: the quit answer under the cursor, 0 leave and 1 stay */
} OptionsMenu;

/* One player's record. */
typedef struct {
#ifdef VERSION_F2
    u8 pad0[0x1100];
#else
    u8 pad0[0x10E0];
#endif
} PlayerRec;

/* An array so that the compiler addresses it as ordinary data, not as small data. */
extern OptionsMenu D_00720BE0[];
extern Ctrl D_003063E0;
extern s32 D_0048C020[];
extern u8 D_0048C024[];
extern u8 D_0048C006[];
extern u8 D_0048C007[];
extern u8 D_00306659[];
extern u8 D_0048BF7D[];
extern PlayerRec D_00476DD0[];

void reset_ui_aux_flags_and_callback(void);
void enable_shared_ui_render_callback_once(void);
void request_bank_zero_sound_event_zero(void);
void request_bank_zero_sound_event_one(void);
void request_bank_zero_sound_event_two(void);
void request_port0_vibration_gated(s32 arg);
s32 get_session_mode_byte(void);
void func_006AE930(void);
void func_006AB4E0(s32 a);
#ifdef VERSION_F2
void func_0063DA40(void *player);
s32 func_1B3820(s32 a);
#else
void func_00637ED0(void *player);
#endif
void copy_saved_settings(void);
void apply_stereo_mono_option(s32 sound);
void apply_se_volume(s32 vol);
void apply_bgm_volume(s32 vol);
void tail_adapter_to_198C60(s32 x, s32 y);

void set_active_font_draw_order_word78(s32 order);
void set_font_line_and_advance_size(s32 size);
void set_active_font_palette_index_word(s32 index);
void set_active_font_packed_rgba(u32 rgba);
void set_active_font_cursor_xy(s32 x, s32 y);
void func_001B43C0(char *text);
void draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(UiSprite *list, s32 count, u32 color);
void draw_four_sixteen_pixel_ui_border_rectangles_candidate(void);
void flSetRenderState(s32 cmd, u32 arg);
void publish_combined_render_mode(s32 a, s32 b);
char *strcpy(char *dst, const char *src);
s32 sprintf(char *dst, const char *fmt, ...);

#ifdef VERSION_F2
extern UiSprite D_00740000[]; /* the screen's frame sprites */
extern UiSprite D_00740160[]; /* the same frame in the layout used when the session mode is 1 */
extern s16 D_007402C0[][2]; /* where each of the seven row labels is drawn */
extern s16 D_007402E0[]; /* positions of the controller layout lines and the vibration value */
extern s16 D_007402E2[]; /* its second entry */
extern s16 D_00740300[]; /* positions of the values of the other rows */
extern s16 D_00740302[]; /* its second entry */
extern u8 D_00740320[][3]; /* the three button names of each controller layout */
extern char D_0070DDB0[];
extern char D_00755260[]; /* a plain number */
extern char D_00755268[]; /* brightness at its default */
extern char D_00755270[]; /* brightness above the default */
extern char D_00755278[]; /* screen X offset at zero */
extern char D_00755280[]; /* screen X offset to the right */
extern char D_00755288[]; /* screen X offset to the left */
extern char D_00755290[]; /* screen Y offset at zero */
extern char D_00755298[]; /* screen Y offset down */
extern char D_007552A0[]; /* screen Y offset up */
char **func_1C1D40(void); /* the quit question's lines */
char **func_1C1D60(void); /* the button names */
char **func_1C1D80(void); /* the row labels and setting names */
char *get_plain_yes_no_label_unchecked(s32 n);
#else
extern UiSprite D_006FF1F0[]; /* the screen's frame sprites */
extern UiSprite D_006FF350[]; /* the same frame in the layout used when the session mode is 1 */
extern s16 D_006FF4B0[][2]; /* where each of the seven row labels is drawn */
extern char *D_006FF4D0[]; /* the row labels */
extern s16 D_006FF4F0[]; /* positions of the controller layout lines and the vibration value */
extern s16 D_006FF4F2[]; /* its second entry */
extern s16 D_006FF510[]; /* positions of the values of the other rows */
extern s16 D_006FF512[]; /* its second entry */
extern char *D_006FF530[]; /* the button names */
extern u8 D_006FF540[][3]; /* the three button names of each controller layout */
extern char *D_006FFE90[]; /* the five lines of the quit question */
extern char D_0070DEA0[]; /* the layout line, its letter filled in at index 5 */
extern char D_0070DEA8[]; /* the vibration label */
extern char D_0070DEB8[]; /* vibration on */
extern char D_0070DEC0[]; /* vibration off */
extern char D_0070DEC8[]; /* sound: stereo */
extern char D_0070DED0[]; /* sound: mono */
extern char D_0070DEE0[]; /* the music volume label */
extern char D_0070DEF0[]; /* a plain number */
extern char D_0070DEF8[]; /* the sound effects volume label */
extern char D_0070DF08[]; /* brightness at its default */
extern char D_0070DF10[]; /* brightness above the default */
extern char D_0070DF18[]; /* screen X offset at zero */
extern char D_0070DF20[]; /* screen X offset to the right */
extern char D_0070DF28[]; /* screen X offset to the left */
extern char D_0070DF30[]; /* screen Y offset at zero */
extern char D_0070DF38[]; /* screen Y offset down */
extern char D_0070DF40[]; /* screen Y offset up */

#endif

/* How many sprites there are in the list (it ends with a negative id). Static and defined before its caller:
   the original keeps the caller's sprite list in a2 across the call. */
static s32 count_cbyte_ui_descriptors(UiSprite *s) {
    s32 n = 0;

    while (s->id >= 0) {
        n++;
        s++;
    }
    return n;
}

#ifdef VERSION_F2
/* Draws the options screen: the frame, the row labels and each setting's value, the row under the cursor in
   bright colours. While the quit question is up (or the screen is closing) it draws the question's lines instead. */
void draw_options_screen(void) {
    char text[0x88];
    char letter[8]; /* match: the buffer's size sets where it sits in the frame */
    u8 *buttons;
    s32 line;
    s32 label;
    s32 x;
    s32 y;
    s32 lit;
    s16 *labelPos;
    s16 *layoutPos;
    s16 *valuePos;
    s32 row;
    UiSprite *frame;
    s32 value;

    set_active_font_draw_order_word78(-2);
    set_font_line_and_advance_size(0x14);
    set_active_font_palette_index_word(0);
    if ((D_00720BE0->row == 9 && D_00720BE0->phase != 0) || D_00720BE0->row == 0xB) {
        if (get_session_mode_byte() == 1) {
            frame = D_00740160;
        } else {
            frame = D_00740000;
        }
        draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(frame, count_cbyte_ui_descriptors(frame) - 3, -1);
        draw_four_sixteen_pixel_ui_border_rectangles_candidate();
        set_active_font_packed_rgba(0x80808080);
        y = 0xB4;
        /* match: the loop counter is set before the loop, not in its head */
        line = 0;
        for (; line < 5; line++) {
            if (line == 0 && get_session_mode_byte() == 1) {
                continue;
            }
            if (line == 1 && get_session_mode_byte() == 0) {
                continue;
            }
            if (line >= 3 && D_00306590.unk1A == 0x14) {
                y += 0x14;
                continue;
            }
            if (line == 2) {
                set_active_font_cursor_xy(0x136, y);
                if (D_00720BE0->choice != 0) {
                    set_active_font_packed_rgba(0x80808080);
                    func_001B43C0(get_plain_yes_no_label_unchecked(0));
                    func_001B43C0(D_0070DDB0);
                    set_active_font_packed_rgba(0x80000080);
                    func_001B43C0(get_plain_yes_no_label_unchecked(1));
                } else {
                    set_active_font_packed_rgba(0x80000080);
                    func_001B43C0(get_plain_yes_no_label_unchecked(0));
                    set_active_font_packed_rgba(0x80808080);
                    func_001B43C0(D_0070DDB0);
                    func_001B43C0(get_plain_yes_no_label_unchecked(1));
                }
            } else {
                if (line >= 3) {
                    set_active_font_packed_rgba(0x80008080);
                }
                set_active_font_cursor_xy(0x96, y);
                func_001B43C0(func_1C1D40()[line]);
                set_active_font_packed_rgba(0x80808080);
            }
            y += 0x14;
        }
        return;
    }
    if (get_session_mode_byte() == 1) {
        frame = D_00740160;
    } else {
        frame = D_00740000;
    }
    draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(frame, count_cbyte_ui_descriptors(frame), -1);
    draw_four_sixteen_pixel_ui_border_rectangles_candidate();
    labelPos = D_007402C0[0];
    /* match: the row counter is set before the label index, outside the loop head, and the position goes through x and y */
    row = 0;
    label = 0;
    for (; row < 7; row++) {
        x = labelPos[0];
        y = labelPos[1];
        labelPos += 2;
        set_active_font_cursor_xy(x, y);
        lit = 0;
        switch (row) {
        case 0:
            if (D_00720BE0->row < 2) {
                lit = 1;
            }
            break;
        case 1:
            if (D_00720BE0->row >= 2 && D_00720BE0->row < 5) {
                lit = 1;
            }
            break;
        case 2:
            if (D_00720BE0->row == 5) {
                lit = 1;
            }
            break;
        case 3:
            if (D_00720BE0->row >= 6 && D_00720BE0->row < 8) {
                lit = 1;
            }
            break;
        case 4:
            if (D_00720BE0->row == 8) {
                lit = 1;
            }
            break;
        case 5:
            if (D_00720BE0->row == 9) {
                lit = 1;
            }
            if (get_session_mode_byte() == 1) {
                label++;
            }
            break;
        case 6:
            label = 7;
            if (D_00720BE0->row == 0xA) {
                lit = 1;
            }
            break;
        }
        if (lit == 1) {
            set_active_font_packed_rgba(0x80008000);
        } else {
            set_active_font_packed_rgba(0x80404040);
        }
        func_001B43C0(func_1C1D80()[label]);
        label++;
    }
    layoutPos = D_007402E0;
    set_active_font_cursor_xy(D_007402E0[0], D_007402E2[0]);
    if (D_00720BE0->row == 0) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    strcpy(text, func_1C1D80()[8]);
    letter[0] = ' ';
    letter[2] = 0;
    letter[1] = (s8)D_00306590.unk2C + 0x41;
    func_001B43C0(text);
    func_001B43C0(letter);
    buttons = D_00740320[D_00306590.unk2C];
    set_active_font_cursor_xy(layoutPos[2], layoutPos[3]);
    func_001B43C0(func_1C1D60()[buttons[0]]);
    set_active_font_cursor_xy(layoutPos[4], layoutPos[5]);
    func_001B43C0(func_1C1D60()[buttons[1]]);
    set_active_font_cursor_xy(layoutPos[6], layoutPos[7]);
    func_001B43C0(func_1C1D60()[buttons[2]]);
    set_active_font_cursor_xy(layoutPos[8], layoutPos[9]);
    if (D_00720BE0->row == 1) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    func_001B43C0(func_1C1D80()[15]);
    set_active_font_cursor_xy(layoutPos[10], layoutPos[11]);
    if (D_00306590.vibration != 0) {
        func_001B43C0(func_1C1D80()[9]);
    } else {
        func_001B43C0(func_1C1D80()[10]);
    }
    valuePos = D_00740300;
    set_active_font_cursor_xy(D_00740300[0], D_00740302[0]);
    if (D_00720BE0->row == 3) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    func_001B43C0(func_1C1D80()[13]);
    set_active_font_cursor_xy(valuePos[2], valuePos[3]);
    sprintf(text, D_00755260, D_00306590.bgmVol);
    func_001B43C0(text);
    set_active_font_cursor_xy(valuePos[4], valuePos[5]);
    if (D_00720BE0->row == 4) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    func_001B43C0(func_1C1D80()[14]);
    set_active_font_cursor_xy(valuePos[6], valuePos[7]);
    sprintf(text, D_00755260, D_00306590.seVol);
    func_001B43C0(text);
    if (D_00720BE0->row == 5) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    set_active_font_cursor_xy(valuePos[8], valuePos[9]);
    value = D_00306590.brightness - 0x80;
    if (value == 0) {
        sprintf(text, D_00755268, value);
    } else if (value > 0) {
        sprintf(text, D_00755270, value);
    } else {
        sprintf(text, D_00755260, value / 2);
    }
    func_001B43C0(text);
    if (D_00720BE0->row == 6) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    set_active_font_cursor_xy(valuePos[10], valuePos[11]);
    if (D_00306590.adjustX == 0) {
        sprintf(text, D_00755278, D_00306590.adjustX);
    } else if (D_00306590.adjustX > 0) {
        sprintf(text, D_00755280, D_00306590.adjustX);
    } else {
        sprintf(text, D_00755288, D_00306590.adjustX);
    }
    func_001B43C0(text);
    if (D_00720BE0->row == 7) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    set_active_font_cursor_xy(valuePos[12], valuePos[13]);
    value = D_00306590.adjustY / 2;
    if (value == 0) {
        sprintf(text, D_00755290, value);
    } else if (value > 0) {
        sprintf(text, D_00755298, value);
    } else {
        sprintf(text, D_007552A0, value);
    }
    func_001B43C0(text);
    flSetRenderState(0x6C, 1);
    publish_combined_render_mode(4, 5);
}
#else
/* Draws the options screen: the frame, the row labels and each setting's value, the row under the cursor in
   bright colours. While the quit question is up (or the screen is closing) it draws the question's lines instead. */
void draw_options_screen(void) {
    /* match: the order of the locals' declarations decides the saved registers */
    char text[0x80];
    u8 *buttons;
    s32 line;
    s32 label;
    s32 x;
    s32 y;
    char *split5;
    char *split4;
    s32 lit;
    s16 *labelPos;
    s16 *layoutPos;
    s16 *valuePos;
    s32 row;
    UiSprite *frame;
    s32 value;

    set_active_font_draw_order_word78(-2);
    set_font_line_and_advance_size(0x14);
    set_active_font_palette_index_word(0);
    if ((D_00720BE0->row == 9 && D_00720BE0->phase != 0) || D_00720BE0->row == 0xB) {
        if (get_session_mode_byte() == 1) {
            frame = D_006FF350;
        } else {
            frame = D_006FF1F0;
        }
        draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(frame, count_cbyte_ui_descriptors(frame) - 3, -1);
        draw_four_sixteen_pixel_ui_border_rectangles_candidate();
        set_active_font_packed_rgba(0x80808080);
        x = 0x96;
        y = 0xB4;
        /* match: the cut points are held in registers across the loop, set up after the loop counter */
        line = 0;
        split5 = &text[5];
        split4 = &text[4];
        for (; line < 5; line++) {
            if (line == 1 && get_session_mode_byte() == 1) {
                continue;
            }
            if (line == 2 && get_session_mode_byte() == 0) {
                continue;
            }
            if (line == 4) {
                x += 0xA0;
                set_active_font_cursor_xy(x, y);
                if (D_00720BE0->choice != 0) {
                    set_active_font_packed_rgba(0x80808080);
                    strcpy(text, D_006FFE90[line]);
                    *split5 = 0;
                    func_001B43C0(text);
                    set_active_font_packed_rgba(0x80000080);
                    strcpy(text, D_006FFE90[line] + 5);
                    func_001B43C0(text);
                } else {
                    set_active_font_packed_rgba(0x80000080);
                    strcpy(text, D_006FFE90[line]);
                    *split4 = 0;
                    func_001B43C0(text);
                    set_active_font_packed_rgba(0x80808080);
                    strcpy(text, D_006FFE90[line] + 4);
                    func_001B43C0(text);
                }
            } else {
                set_active_font_cursor_xy(x, y);
                func_001B43C0(D_006FFE90[line]);
            }
            y += 0x14;
        }
        return;
    }
    if (get_session_mode_byte() == 1) {
        frame = D_006FF350;
    } else {
        frame = D_006FF1F0;
    }
    draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(frame, count_cbyte_ui_descriptors(frame), -1);
    draw_four_sixteen_pixel_ui_border_rectangles_candidate();
    labelPos = D_006FF4B0[0];
    /* match: the row counter is set before the label index, outside the loop head, and the position goes through x and y */
    row = 0;
    label = 0;
    for (; row < 7; row++) {
        x = labelPos[0];
        y = labelPos[1];
        labelPos += 2;
        set_active_font_cursor_xy(x, y);
        lit = 0;
        switch (row) {
        case 0:
            if (D_00720BE0->row < 2) {
                lit = 1;
            }
            break;
        case 1:
            if (D_00720BE0->row >= 2 && D_00720BE0->row < 5) {
                lit = 1;
            }
            break;
        case 2:
            if (D_00720BE0->row == 5) {
                lit = 1;
            }
            break;
        case 3:
            if (D_00720BE0->row >= 6 && D_00720BE0->row < 8) {
                lit = 1;
            }
            break;
        case 4:
            if (D_00720BE0->row == 8) {
                lit = 1;
            }
            break;
        case 5:
            if (D_00720BE0->row == 9) {
                lit = 1;
            }
            if (get_session_mode_byte() == 1) {
                label++;
            }
            break;
        case 6:
            label = 7;
            if (D_00720BE0->row == 0xA) {
                lit = 1;
            }
            break;
        }
        if (lit == 1) {
            set_active_font_packed_rgba(0x80008000);
        } else {
            set_active_font_packed_rgba(0x80404040);
        }
        func_001B43C0(D_006FF4D0[label]);
        label++;
    }
    layoutPos = D_006FF4F0;
    set_active_font_cursor_xy(D_006FF4F0[0], D_006FF4F2[0]);
    if (D_00720BE0->row == 0) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    strcpy(text, D_0070DEA0);
    text[6] = 0;
    text[5] = (s8)D_00306590.unk2C + 0x41;
    func_001B43C0(text);
    buttons = D_006FF540[D_00306590.unk2C];
    set_active_font_cursor_xy(layoutPos[2], layoutPos[3]);
    func_001B43C0(D_006FF530[buttons[0]]);
    set_active_font_cursor_xy(layoutPos[4], layoutPos[5]);
    func_001B43C0(D_006FF530[buttons[1]]);
    set_active_font_cursor_xy(layoutPos[6], layoutPos[7]);
    func_001B43C0(D_006FF530[buttons[2]]);
    set_active_font_cursor_xy(layoutPos[8], layoutPos[9]);
    if (D_00720BE0->row == 1) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    func_001B43C0(D_0070DEA8);
    set_active_font_cursor_xy(layoutPos[10], layoutPos[11]);
    if (D_00306590.vibration != 0) {
        func_001B43C0(D_0070DEB8);
    } else {
        func_001B43C0(D_0070DEC0);
    }
    valuePos = D_006FF510;
    set_active_font_cursor_xy(D_006FF510[0], D_006FF512[0]);
    if (D_00720BE0->row == 2) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    if (D_00306590.sound == 0) {
        func_001B43C0(D_0070DEC8);
    } else {
        func_001B43C0(D_0070DED0);
    }
    set_active_font_cursor_xy(valuePos[2], valuePos[3]);
    if (D_00720BE0->row == 3) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    func_001B43C0(D_0070DEE0);
    set_active_font_cursor_xy(valuePos[4], valuePos[5]);
    sprintf(text, D_0070DEF0, D_00306590.bgmVol);
    func_001B43C0(text);
    set_active_font_cursor_xy(valuePos[6], valuePos[7]);
    if (D_00720BE0->row == 4) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    func_001B43C0(D_0070DEF8);
    set_active_font_cursor_xy(valuePos[8], valuePos[9]);
    sprintf(text, D_0070DEF0, D_00306590.seVol);
    func_001B43C0(text);
    if (D_00720BE0->row == 5) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    set_active_font_cursor_xy(valuePos[10], valuePos[11]);
    value = D_00306590.brightness - 0x80;
    if (value == 0) {
        sprintf(text, D_0070DF08, value);
    } else if (value > 0) {
        sprintf(text, D_0070DF10, value);
    } else {
        sprintf(text, D_0070DEF0, value / 2);
    }
    func_001B43C0(text);
    if (D_00720BE0->row == 6) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    set_active_font_cursor_xy(valuePos[12], valuePos[13]);
    if (D_00306590.adjustX == 0) {
        sprintf(text, D_0070DF18, D_00306590.adjustX);
    } else if (D_00306590.adjustX > 0) {
        sprintf(text, D_0070DF20, D_00306590.adjustX);
    } else {
        sprintf(text, D_0070DF28, D_00306590.adjustX);
    }
    func_001B43C0(text);
    if (D_00720BE0->row == 7) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    set_active_font_cursor_xy(valuePos[14], valuePos[15]);
    value = D_00306590.adjustY / 2;
    if (value == 0) {
        sprintf(text, D_0070DF30, value);
    } else if (value > 0) {
        sprintf(text, D_0070DF38, value);
    } else {
        sprintf(text, D_0070DF40, value);
    }
    func_001B43C0(text);
    flSetRenderState(0x6C, 1);
    publish_combined_render_mode(4, 5);
}
#endif

/* Runs one frame of the options screen: moves between rows, changes the selected setting, resets all
   settings to their defaults, and handles the quit question and the closing countdown. */
void tick_original_options_edit_defaults_quit(void) {
    OptionsMenu *menu;
    u16 pressed;
    u16 buttons;
    u16 action;
    s32 fromDefault;
    s32 value;
    s32 phase;
    s32 before;

    menu = D_00720BE0;
    /* match: buttons is built before pressed is read into its own variable. */
    buttons = (u16)D_003063E0.repeat | (u16)D_003063E0.pressed;
    pressed = D_003063E0.pressed;
    action = D_0048C020[0];
    switch (D_00720BE0->step) {
    case 0:
        reset_ui_aux_flags_and_callback();
        menu->step++;
        menu->row = 10;
        menu->phase = 0;
        enable_shared_ui_render_callback_once();
        break;
    case 1:
        if (get_session_mode_byte() == 1 && (pressed & 0x4000)) {
            func_006AE930();
            D_0048C024[0] = 0;
            func_006AB4E0(0);
            return;
        }
        phase = menu->phase;
        if (phase == 0) {
            if (buttons & 1) {
                if (menu->row == 0) {
                    menu->row = 10;
                } else {
                    menu->row--;
                }
#ifdef VERSION_F2
                if (menu->row == 2) {
                    menu->row = 1;
                }
#endif
                request_bank_zero_sound_event_two();
                return;
            }
            if (buttons & 2) {
                if (menu->row == 10) {
                    menu->row = 0;
                } else {
                    menu->row++;
                }
#ifdef VERSION_F2
                if (menu->row == 2) {
                    menu->row = 3;
                }
#endif
                request_bank_zero_sound_event_two();
                return;
            }
        }
        switch (menu->row) {
        case 0:
            if (buttons & 8) {
                if (D_00306590.unk2C == 5) {
                    D_00306590.unk2C = 0;
                } else {
                    D_00306590.unk2C++;
                }
                request_bank_zero_sound_event_two();
            } else if (buttons & 4) {
                if (D_00306590.unk2C == 0) {
                    D_00306590.unk2C = 5;
                } else {
                    D_00306590.unk2C--;
                }
                request_bank_zero_sound_event_two();
            }
            break;
        case 1:
            before = D_00306590.vibration;
            if (buttons & 8) {
                D_00306590.vibration = (before + 1) & 1;
                request_bank_zero_sound_event_two();
            } else if (buttons & 4) {
                D_00306590.vibration = (before - 1) & 1;
                request_bank_zero_sound_event_two();
            }
            if (before != D_00306590.vibration && D_00306590.vibration == 1) {
                request_port0_vibration_gated(2);
            }
            break;
        case 2:
            if (buttons & 8) {
                D_00306590.sound = (D_00306590.sound + 1) & 1;
                apply_stereo_mono_option(D_00306590.sound);
                request_bank_zero_sound_event_two();
            } else if (buttons & 4) {
                D_00306590.sound = (D_00306590.sound - 1) & 1;
                apply_stereo_mono_option(D_00306590.sound);
                request_bank_zero_sound_event_two();
            }
            break;
        case 3:
            if ((buttons & 8) && D_00306590.bgmVol != 7) {
                D_00306590.bgmVol++;
                apply_bgm_volume(D_00306590.bgmVol);
                request_bank_zero_sound_event_two();
            } else if ((buttons & 4) && D_00306590.bgmVol != 0) {
                D_00306590.bgmVol--;
                apply_bgm_volume(D_00306590.bgmVol);
                request_bank_zero_sound_event_two();
            }
            break;
        case 4:
            if ((buttons & 8) && D_00306590.seVol != 7) {
                D_00306590.seVol++;
                apply_se_volume(D_00306590.seVol);
                request_bank_zero_sound_event_two();
            } else if ((buttons & 4) && D_00306590.seVol != 0) {
                D_00306590.seVol--;
                apply_se_volume(D_00306590.seVol);
                request_bank_zero_sound_event_two();
            }
            break;
        case 5:
            if (buttons & 8) {
                value = D_00306590.brightness;
                fromDefault = value - 0x80;
                if (fromDefault == 0) {
                    value++;
                    D_00306590.brightness = value;
                } else if (fromDefault > 0) {
                    value++;
                    if (value < 0xA4) {
                        D_00306590.brightness = value;
                    }
                } else {
                    value += 2;
                    if (value < 0xA4) {
                        D_00306590.brightness = value;
                    }
                }
                if (fromDefault != D_00306590.brightness - 0x80) {
                    request_bank_zero_sound_event_two();
                }
            } else if (buttons & 4) {
                value = D_00306590.brightness;
                fromDefault = value - 0x80;
                if (fromDefault == 0) {
                    value -= 2;
                    D_00306590.brightness = value;
                } else if (fromDefault > 0) {
                    value--;
                    if (value > 0x38) {
                        D_00306590.brightness = value;
                    }
                } else {
                    value -= 2;
                    if (value > 0x38) {
                        D_00306590.brightness = value;
                    }
                }
                if (fromDefault != D_00306590.brightness - 0x80) {
                    request_bank_zero_sound_event_two();
                }
            }
            break;
        case 6:
            if ((buttons & 8) && D_00306590.adjustX < 10) {
                D_00306590.adjustX++;
                tail_adapter_to_198C60(D_00306590.adjustX, D_00306590.adjustY);
                request_bank_zero_sound_event_two();
            } else if ((buttons & 4) && D_00306590.adjustX > -10) {
                D_00306590.adjustX--;
                tail_adapter_to_198C60(D_00306590.adjustX, D_00306590.adjustY);
                request_bank_zero_sound_event_two();
            }
            break;
        case 7:
            if ((buttons & 8) && D_00306590.adjustY < 10) {
                D_00306590.adjustY += 2;
                tail_adapter_to_198C60(D_00306590.adjustX, D_00306590.adjustY);
                request_bank_zero_sound_event_two();
            } else if ((buttons & 4) && D_00306590.adjustY > -10) {
                D_00306590.adjustY -= 2;
                tail_adapter_to_198C60(D_00306590.adjustX, D_00306590.adjustY);
                request_bank_zero_sound_event_two();
            }
            break;
        case 8:
            if (action & 0x20) {
                D_00306590.unk2C = 0;
                D_00306590.vibration = 1;
                D_00306590.sound = 0;
                D_00306590.bgmVol = 7;
                D_00306590.brightness = 0x80;
                D_00306590.seVol = 7;
                D_00306590.adjustX = 0;
                D_00306590.adjustY = 0;
                apply_stereo_mono_option(D_00306590.sound);
                apply_bgm_volume(D_00306590.bgmVol);
                apply_se_volume(D_00306590.seVol);
                tail_adapter_to_198C60(D_00306590.adjustX, D_00306590.adjustY);
                request_bank_zero_sound_event_zero();
            }
            break;
        case 9:
            switch ((u8)phase) {
            case 0:
                if (action & 0x20) {
                    D_0048C020[0] &= ~0x20;
                    request_bank_zero_sound_event_zero();
                    menu->phase++;
                    menu->choice = 1;
                }
                break;
            case 1:
                if (buttons & 8) {
                    if (menu->choice == 0) {
                        menu->choice = 1;
                        request_bank_zero_sound_event_two();
                    }
                } else if (buttons & 4) {
                    if (menu->choice == 1) {
                        menu->choice = 0;
                        request_bank_zero_sound_event_two();
                    }
                } else if (action & 0x20) {
                    D_0048C020[0] &= ~0x20;
                    request_bank_zero_sound_event_zero();
                    if (menu->choice == 0) {
                        menu->phase = 10;
                        menu->row = 11;
                    } else {
                        menu->phase = 0;
                    }
                } else if (buttons & 0x10) {
                    request_bank_zero_sound_event_one();
                    menu->phase = 0;
                }
                break;
            }
            break;
        case 10:
            if (action & 0x20) {
                D_0048C020[0] &= ~0x20;
                request_bank_zero_sound_event_zero();
                func_006AE930();
                D_0048C024[0] = 0;
                func_006AB4E0(0);
            }
            break;
        case 11:
            if (--menu->phase == 0) {
#ifdef VERSION_F2
                func_0063DA40(&D_00476DD0[D_0048BF7D[0]]);
#else
                func_00637ED0(&D_00476DD0[D_0048BF7D[0]]);
#endif
                D_0048C007[0] = 1;
                D_0048C006[0] = 1;
#ifdef VERSION_F2
                *(u8 *)0x4912CA = 1;
#endif
                func_006AE930();
                if (get_session_mode_byte() == 0) {
                    D_00306659[0] = 1;
                }
            }
            break;
#ifdef VERSION_F2
        case 12:
            if ((u8)phase == 0) {
                if (action & 0x20) {
                    menu->phase = 1;
                }
            } else if (func_1B3820(menu->phase) != 0) {
                menu->phase = 0;
            }
            break;
#endif
        }
        copy_saved_settings();
        break;
    }
}
