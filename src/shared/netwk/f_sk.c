/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/sk/f_sk.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define dakuten_1257 D_0023B5A8
#define handakuten_1258 D_0023B5AC
#define lpSKey D_0023C050
#define ten_moji D_0023B5A0
#define maru_moji D_0023B5A4
#define disp_plt_tbl_1413 D_005E1100
#define dakuten_ck func_00554AE0

#define softkey_setup D_005DF210
#define sk_init_mode func_00553610
#define sk_key_repeat func_00553790
#define sk_cursor_mv func_00553BB0
#define sk_moji_input func_00553F30
#define cmd_kakutei_all func_005A73C0
#ifdef VERSION_F2
#define yn_mask_char_check func_005556C0
#define lit_628_0036E5C0 D_005F16A0
#else
#define yn_mask_char_check func_00555EB0
#define lit_628_0036E5C0 D_005F2DC0
#endif
#define sk_conv_init func_005BE140
#define sk_cmd_input func_00553EA0
#define sk_henkan_sub func_005BE590
#define sk_pltchange func_00554530
#define sk_daisyo_chg func_00555BC0
#define sk_zen_han_chg func_005542C0
#ifndef VERSION_F2
#define Softkey_free_1 func_00553380
#endif
#define kbd_wait_timer D_0023C04C
#include "mh1/types.h"
#include "mh1/g_alias.h"
#include "mh1/sk_g.h"
#include "netwk_ver.h"
extern u8 *lpSKey;
#define SKB(o) (*(u8 *)(lpSKey + SKO(o)))
#define SKS8(o) (*(s8 *)(lpSKey + SKO(o)))
#define SKU16(o) (*(u16 *)(lpSKey + SKO(o)))
#define SKS16(o) (*(s16 *)(lpSKey + SKO(o)))
#define SKS32(o) (*(s32 *)(lpSKey + SKO(o)))
#define SKP(o) (*(u8 **)(lpSKey + SKO(o)))
#define F8(p, o) (*(u8 *)((u8 *)(p) + MH2_OFS(p, o)))
#define F16(p, o) (*(u16 *)((u8 *)(p) + MH2_OFS(p, o)))
#define FS16(p, o) (*(s16 *)((u8 *)(p) + MH2_OFS(p, o)))
void se_req();
void *memset(void *, int, int);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
int strlen(const char *);
int strncmp(const char *, const char *, int);
char *strncpy(char *, const char *, int);
extern u8 softkeyboard[];
extern u8 softkey_setup[][0x30];
extern s8 kbd_wait_timer;
extern u32 inp_mask_tbl[];
void SoftkeyAppInit(void);
void comkan_init(void);
void setup_rw_moji(void);
void setup_rw_sub(int);
void sk_board_ptr_replace(void);
void sk_conv_init(char *);
s8 sk_get_key_code();
void sk_kbd_act_exec(void);
void sk_kbd_act_kill();
void sk_skb_exec();
void sk_skb_kill(void);
void sk_disp_palette_set(void);
void sk_palette_cursor_set(void);
void sk_set_yn_kigou_f(void);
int sk_zenkaku_ck();
s32 sk_key_repeat(s32, s32);
void sk_init_mode(u8);
void HardKeyboard_move(void);
int Softkey_free_1(void *, void *, int);
void hk_key_f3(void *);
void hk_key_f4(void *);
void hk_key_space(int);
void kbd_reibun_input_sub(int, int, void *);
void sk_backspace(int, int, void *);
void sk_cmd_input();
void sk_cursor_mv(s32, s32);
void sk_henkan_sub(void *, int, void *);
void sk_pltchange(int);
void sk_speaking(int, int, void *);
void sk_zen_han_chg(void);
void cmd_next_bun(s16, s8, void *);
void cmd_next_kouho(s16, s8, void *);
void cmd_prev_bun(s16, s8, void *);
void cmd_prev_kouho(s16, s8, void *);
void hk_key_l_cursor(s16, s8, void *);
void hk_key_r_cursor(s16, s8, void *);
void hk_kbd_input_sub(u8 *);
void sk_moji_input(u8 *);
void sk_yn_kigou_func();
void cmd_kakutei_all(void);
int dakuten_ck(char *);
int dakuten_ck_sub(u8 *);
int kbd_insert(void *, void *, u16, u16);
int mh_char_make_check(u8 *);
int sk_yn_check(void);
int yn_mask_char_check(u8 *);
extern char lit_628_0036E5C0[];
extern char *maru_moji;
extern char *ten_moji;
void sk_set_etc_data();
extern u8 palette_set_tbl[];
extern s8 han_zen_tbl_671[];
int sk_letlenB(void *, int);
void kbd_free_set(void);
int palette_ng_sub(int, u8 *, u8 *);
void sk_henkan_sub();
extern u8 board_tbl[][0x14];
extern s32 free_rw_tbl[][3];
extern s32 reibun_rw_tbl[][3];
typedef struct RW2 { s16 a; s16 b; } RW2;
#define RWP(t, o) (*(RW2 *)((t) + (o)))
extern u8 moji_tbl_abn[], moji_tbl_abn_h[], moji_tbl_abn_s[], moji_tbl_abn_sh[], moji_tbl_free[];
extern u8 moji_tbl_hira[], moji_tbl_hira_s[], moji_tbl_illust[], moji_tbl_kata[], moji_tbl_kata_h[];
extern u8 moji_tbl_kata_s[], moji_tbl_kata_sh[], moji_tbl_mark[];
#define RW16(t, o, v0, v1) (*(s16 *)((t) + (o)) = (v0), *(s16 *)((t) + (o) + 2) = (v1))
void flps0004(void *);
typedef struct KSZ { f32 w; s16 h; s16 pad; } KSZ;
extern KSZ key_size_tbl[];
void SetBlendingMode(int);
void SoftkeyTextureSet(void);
void kbd_Disp_KouhoGun(f32);
void kbd_disp_input(f32, s16);
int hk_cursor_check();
typedef struct KM { u8 b0; u8 b1; union { u16 w; struct { u8 lo; u8 hi; } s; } v; } KM;
int key_mask_check(KM *);
extern u8 moji_size[][4];
extern char lit_1221_0036E5C8[];
void flps0008(void *);
void flfntLocate(f32, int);
void flfntSetSize(int, int);
void font_set_palette(int);
void font_print(void *, ...);
void SetFilterMode(int);
f32 flSin(f32);
extern u8 dakuten_1257[2];
extern u8 handakuten_1258[2];
s8 sk_daisyo_check(u8);
extern u8 disp_plt_tbl_1413[];
extern s8 daisyo_tbl_1423[];
int Softkey_free_0(void *, void *);
int palette_ng_sub2();
s8 sk_zen_han_check(u8);

void Pl_chat_act_req(int);
u8 *getPS2KbData(void);

int Softkey_free_0(void *a, void *b);

int Softkey_free_1(void *a, void *b, int c);

void SoftKeyboard_init(void);

void sk_init_mode(u8 mode);

s32 sk_key_repeat(s32 now, s32 hold);

s8 SoftKeyboard_move(char *out, s32 sw, s32 hold);

void sk_cursor_mv(s32 k, s32 sw);

void sk_cmd_input();

void sk_moji_input(u8 *key);

void sk_reibun_input(void);

void kbd_reibun_input_sub(int a, int b, void *c);

s8 sk_zen_han_check(u8 a);

void sk_backspace(int a, int b, void *c);

void sk_speaking(int a, int b, void *c);

void sk_pltchange(int back);

void setup_rw_sub(int n);

int dakuten_ck(char *tbl);

void Han2zen(s8 *src, s8 *dst);

void disp_keybase(f32 x, s16 y, int col);

void disp_keybase2(f32 x, s16 y, int col);

void DispSoftkeyboard(int scale);


extern u8 *D_0023C050;
int strlen();

extern s32 D_005DF450[];

/* Sets the keyboard's input mode: its allowed-page flags (inp_mask_tbl), the starting page and the fixed bits at 0x37,
   then redraws the keys. */
// src: MH1 sk/sk_nm.c sk_init_mode
void sk_init_mode(u8 mode) {
    SKB(BY_GAME(0x1D, 0x21)) = mode;
    SKS32(BY_GAME(0x20, 0x24)) = D_005DF450[mode];
    switch (mode) {
    case 0:
    case 12:
    case 13:
    case 14:
        if (sk_zenkaku_ck() == 0) {
            SKB(BY_GAME(0x1E, 0x22)) = 0;
        }
        SKB(BY_GAME(0x33, 0x37)) = 0;
        break;
#ifndef VERSION_F2
    case 1:
        SKB(BY_GAME(0x1E, 0x22)) = 0xF;
        SKB(BY_GAME(0x33, 0x37)) = 0;
        break;
#endif
    case 3:
        if (SKS32(BY_GAME(0x20, 0x24)) & (1 << SKB(BY_GAME(0x1E, 0x22)))) {
            SKB(BY_GAME(0x1E, 0x22)) = 0;
        }
        SKB(BY_GAME(0x33, 0x37)) = 0;
        break;
#ifdef VERSION_F2
    case 1:
#endif
    case 2:
    case 5:
        SKB(BY_GAME(0x1E, 0x22)) = 0xF;
        SKB(BY_GAME(0x33, 0x37)) = BY_GAME(0, 2);
        break;
    case 9:
    case 10:
        SKB(BY_GAME(0x1E, 0x22)) = 7;
        SKB(BY_GAME(0x33, 0x37)) = 0;
        break;
    case 4:
        SKB(BY_GAME(0x1E, 0x22)) = 0x10;
        SKB(BY_GAME(0x33, 0x37)) = 0x10;
        break;
    case 6:
        SKB(BY_GAME(0x1E, 0x22)) = 7;
        SKB(BY_GAME(0x33, 0x37)) = 0x4C;
        break;
    case 7:
        SKB(BY_GAME(0x1E, 0x22)) = 0x10;
        SKB(BY_GAME(0x33, 0x37)) = 0x89;
        break;
    case 8:
        SKB(BY_GAME(0x1E, 0x22)) = 0;
        /* fallthrough */
    default:
        SKB(BY_GAME(0x33, 0x37)) = 0;
        break;
    }
    sk_disp_palette_set();
    sk_palette_cursor_set();
    sk_set_yn_kigou_f();
}

/* Replaces the two bytes before the cursor with their pair in table (4-byte entries: a code, then its swap). */
// src: MH2 Kana_SwapBeforeCursor
int func_00554AE0(char *t) {
    s8 *table = (s8 *)t;
    s8 *c;
    u16 code;
    s32 i;
    s32 n;

    if (*(u16 *)(D_0023C050 + 0x30) < 2) {
        return 0;
    }
    {
        u8 *q = D_0023C050 + (*(u16 *)(D_0023C050 + 0x30) - 2);

        c = (s8 *)q + BY_GAME(0x15C, 0x160);
        code = (((s8 *)q)[BY_GAME(0x15C, 0x160)] << 8) | q[BY_GAME(0x15D, 0x161)];
    }
    n = (u32)strlen((char *)table) >> 2;
    i = 0;
    for (; i < n; i++, table += 4) {
        u16 e = (u16)(table[0] << 8) | (u8)table[1];

        if (e == code) {
            c[0] = table[2];
            c[1] = table[3];
            D_0023C050[0x2C] = 0;
            return 1;
        }
    }
    return 0;
}

typedef struct {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s32 color;
} SkQuad;
typedef struct {
    f32 width;
    s16 y;
    u16 kind;
} SkKey;
extern f32 D_005DF490[][2];
extern s16 D_005DF494[][4];
void emit_scaled_browser_solid_rectangle_packet_with_caller_depth(SkQuad *q, s32 z);

/* Draws a key's box: from x scaled by the keyboard's zoom (0x14), width and height by its kind. */
void func_00554C40(s16 y, s32 color, f32 x) {
    SkQuad q;
    u8 *w = D_0023C050;
    SkKey *k;
    s32 top = y;

    q.color = color;
    k = *(SkKey **)(w + 4);
    q.x0 = (s32)(x + k->width * *(f32 *)(w + 0x14));
    q.x1 = (s32)(x + *(f32 *)(w + 0x14) * (k->width + D_005DF490[k->kind][0]));
    q.y0 = top + k->y;
    q.y1 = top + k->y + D_005DF494[k->kind][0];
    emit_scaled_browser_solid_rectangle_packet_with_caller_depth(&q, -0x1C);
}

// src: MH1 0x00261FE0
void sk_set_etc_data() {
    sk_board_ptr_replace();
    sk_get_key_code();
}

// src: MH1 0x00262010
int dakuten_ck_sub(u8 *p) {
    u8 c = p[3];

    if (c == dakuten_1257[1] && p[2] == dakuten_1257[0]) {
        return 1;
    }
    if (c == handakuten_1258[1] && p[2] == handakuten_1258[0]) {
        return 2;
    }
    return 0;
}

// src: MH1-SYM 0x00262070
void dakuten_ck_ten(void) {
    dakuten_ck(ten_moji);
}

// src: MH1-SYM 0x00262080
void dakuten_ck_han(void) {
    dakuten_ck(maru_moji);
}

// src: MH1-SYM 0x00262090
s8 SoftKeyboard_alive_check(void) {
    return SKS8(BY_GAME(0x31, 0x35));
}

void Lb_eat_to_eat(void);
void func_001B5F90(s32);

// src: MH1-SYM 0x002620A0 (MH1's body, then two calls Outbreak added)
void SoftKeyboard_exit(void) {
    if (SoftKeyboard_alive_check() != 0) {
        sk_kbd_act_kill();
        sk_skb_kill();
        SKS8(BY_GAME(0x32, 0x36)) = -1;
        Lb_eat_to_eat();
        func_001B5F90(0);
    }
}

// src: MH1-SYM 0x002620F0
void SoftKeyboard_pos_set(f32 x, s16 y) {
    *(f32 *)(lpSKey + SKO(BY_GAME(0x40, 0x44))) = x;
    SKS16(BY_GAME(0x38, 0x3C)) = y;
}

// src: MH1-SYM 0x00262110
void sk_skb_exec(void) {
    SKS8(BY_GAME(0x30, 0x34)) = 1;
    SKS8(BY_GAME(0x26, 0x2A)) = 0;
}

// src: MH1-SYM 0x00262130
void sk_skb_kill(void) {
    SKS8(BY_GAME(0x30, 0x34)) = 0;
    SKS8(BY_GAME(0x26, 0x2A)) = 1;
}

// src: MH1-SYM 0x00262150
void sk_kbd_act_exec(void) {
    SKS8(BY_GAME(0x31, 0x35)) = 1;
}

// src: MH1-SYM 0x00262160
void sk_kbd_act_kill() {
    SKS8(BY_GAME(0x31, 0x35)) = 0;
}

int palette_ng_sub(int pal, u8 *f, u8 *e);

// src: MH1-SYM 0x00262470
void sk_disp_palette_set(void) {
    SKB(BY_GAME(0x1F, 0x23)) = disp_plt_tbl_1413[SKB(BY_GAME(0x1E, 0x22))];
}

s8 sk_daisyo_check(u8 a);

// src: MH1 0x002625B0
void sk_palette_cursor_set(void) {
    u8 f = SKB(BY_GAME(0x1F, 0x23));

#ifdef VERSION_MHG
    /* G (main 0x20BE30): the table only for 4; 5 sets the cursor to (5, 0) */
    if (f == 4) {
        SKB(BY_GAME(0x24, 0x28)) = palette_set_tbl[(u8)f * 2];
        SKB(BY_GAME(0x25, 0x29)) = palette_set_tbl[SKB(BY_GAME(0x1F, 0x23)) * 2 + 1];
    } else if (f == 5) {
        SKB(BY_GAME(0x24, 0x28)) = 5;
        SKB(BY_GAME(0x25, 0x29)) = 0;
    }
#else
    if (f != 4) {
        if (f == 5) {
            goto set;
        }
    } else {
set:
        SKB(BY_GAME(0x24, 0x28)) = palette_set_tbl[(u8)f * 2];
        SKB(BY_GAME(0x25, 0x29)) = palette_set_tbl[SKB(BY_GAME(0x1F, 0x23)) * 2 + 1];
    }
#endif
}

void kbdExecServer_flag_clear(void);

int yn_mask_char_check(u8 *p);

int key_mask_check(KM *k);

int mh_char_make_check(u8 *p);

void request_bank_twelve_sound_by_event_second_entry_candidate(int);
void func_00555BC0(void) {
    int snd = 5;
    s8 t = sk_daisyo_check(SKB(BY_GAME(0x1E, 0x22)));
    u8 x;
    u8 y;

#ifdef VERSION_MHG
    /* G: no 0x29 refresh; the sound is set in each branch */
    if (t >= 0) {
        x = SKB(BY_GAME(0x24, 0x28));
        y = SKB(BY_GAME(0x25, 0x29));
        SKB(BY_GAME(0x1E, 0x22)) = t;
        sk_disp_palette_set();
        sk_palette_cursor_set();
        sk_set_etc_data();
        sk_set_yn_kigou_f();
        SK_SE(0x16);
        SKB(BY_GAME(0x24, 0x28)) = x;
        SKB(BY_GAME(0x25, 0x29)) = y;
        sk_get_key_code();
    } else {
        SK_SE(0x15);
    }
#else
    if (t >= 0) {
        x = SKB(BY_GAME(0x24, 0x28));
        y = SKB(BY_GAME(0x25, 0x29));
        SKB(BY_GAME(0x1E, 0x22)) = t;
        sk_disp_palette_set();
        sk_palette_cursor_set();
        sk_set_etc_data();
        sk_set_yn_kigou_f();
        snd = 1;
        SKS8(BY_GAME(0x29, 0x2D)) = *(SKP(0) + 0x10) & 0x7F;
        SKB(BY_GAME(0x24, 0x28)) = x;
        SKB(BY_GAME(0x25, 0x29)) = y;
        sk_get_key_code();
    }
    request_bank_twelve_sound_by_event_second_entry_candidate(snd);
#endif
}

#ifdef VERSION_F2
/* File 2's keyboard also keeps three bytes for the USB keyboard (as MH2's Kbd_Open does): f2_D_0024B308 is set to 1
   (MH2: gKbdDelay), f2_D_0024B30C takes the key held at the open unless it is Enter, Escape or Backspace (MH2:
   gKbdReplayKey) and f2_D_0024B310 the byte 3 after it. The offsets are File 2's own (SKO keeps them as they are). */
extern u8 f2_D_0024B308, f2_D_0024B30C, f2_D_0024B310;
extern u8 f2_D_005DE100[][0x30];
void Kbd_OpenConv(void);
s32 sceUsbKbSetRepeat(s32, s32, s32);

void func_00553470(int type, u8 mode, u16 maxlen, char *init) {
    int o = type * 0x30;
    u8 key;

    SKP(0x10) = f2_D_005DE100[0] + o;
    sk_kbd_act_kill(o);
    sk_skb_kill();
    if (maxlen > 0x100) {
        maxlen = 0x100;
    }
    SKS16(0x3E) = maxlen;
    f2_D_0024B308 = 1;
    key = SKB(0x660);
    switch (key) {
    case 0x28:
    case 0x29:
    case 0x2A:
        f2_D_0024B30C = 0;
        f2_D_0024B310 = 0;
        break;
    default:
        f2_D_0024B30C = key;
        f2_D_0024B310 = SKB(0x663);
        break;
    }
    SKB(0x22) = *(SKP(0x10) + 0x1D);
    SKS8(0x38) = 0;
    SKS8(0x39) = 0;
    SKS8(0x3A) = 0;
    sk_init_mode(mode);
    sk_board_ptr_replace();
    setup_rw_sub(0);
    setup_rw_sub(8);
    setup_rw_moji();
    SKS8(0x28) = 1;
    SKS8(0x29) = 0;
    sk_get_key_code();
    SKS8(0x33) = 0;
    SKS8(0x36) = 0;
    SKS8(0x3A) = 0;
    SKS8(0x2A) = 0;
    SKS8(0x2B) = 1;
    SKS8(0x2C) = 0;
    SKS16(0x30) = 0;
    SKS32(0x40) = 0;
    if (init == 0) {
        SKS16(0x2E) = 0;
        SKS8(0x4C) = 0;
        SKS8(0x2D) = -1;
    } else {
        strcpy((char *)lpSKey + 0x4C, init);
        SKS16(0x2E) = strlen(init);
    }
    sk_key_repeat(0, 0);
    sk_skb_exec();
    sk_kbd_act_exec();
    sk_conv_init(init);
    Kbd_OpenConv();
    memset(lpSKey + 0x660, 0, 0xA);
    sceUsbKbSetRepeat(0, 0x14, 4);
}
#else
void func_00553470(int type, u8 mode, s16 maxlen, char *init) {
    int o = type * 0x30;

    SKP(0x10) = softkey_setup[0] + o;
    sk_kbd_act_kill(o);
    sk_skb_kill();
    SKS16(0x3A) = maxlen;
    kbd_wait_timer = 8;
    SKB(0x1E) = *(SKP(0x10) + 0x1D);
    SKS8(0x34) = 0;
    SKS8(0x35) = 0;
    SKS8(0x36) = 0;
    sk_init_mode(mode);
    sk_board_ptr_replace();
    setup_rw_sub(0);
    setup_rw_sub(8);
    setup_rw_moji();
    SKS8(0x24) = 1;
    SKS8(0x25) = 0;
    sk_get_key_code();
    SKS8(0x2F) = 0;
    SKS8(0x32) = 0;
    SKS8(0x36) = 0;
    SKS8(0x26) = 0;
    SKS8(0x27) = 1;
    SKS8(0x28) = 0;
    SKS16(0x2C) = 0;
    SKS32(0x3C) = 0;
    if (init == 0) {
        SKS16(0x2A) = 0;
        SKS8(0x44) = 0;
        SKS8(0x29) = -1;
    } else {
        strcpy((char *)lpSKey + SKO(0x44), init);
        SKS16(0x2A) = strlen(init);
    }
    sk_key_repeat(0, 0);
    sk_skb_exec();
    sk_kbd_act_exec();
    sk_conv_init(init);
    memset(lpSKey + SKO(0x658), 0, 0xA);
}
#endif

void func_005A7610(void);
void func_005A73C0(void);
void func_00555E50(void);
void func_005542C0(void);
void sk_set_yn_kigou_f(void);
/* The palette key was pressed: switches the keyboard to the page the key names and redraws it. */
// src: MH1 sk/f_sk.c kbd_plt1_move
void kbd_plt1_move(c) u8 *c; {
    if (palette_ng_sub2(c[3], lpSKey + SKO(BY_GAME(0x1F, 0x23)), lpSKey + SKO(BY_GAME(0x1E, 0x22))) != 0) {
        request_bank_twelve_sound_by_event_second_entry_candidate(5);
        return;
    }
    SKS8(BY_GAME(0x35, 0x39)) = 0;
    sk_set_yn_kigou_f();
    switch (c[3]) {
    case 4:
        sk_disp_palette_set();
        sk_palette_cursor_set();
        func_00555E50();
        sk_set_etc_data();
        break;
    case 3:
        sk_disp_palette_set();
        sk_palette_cursor_set();
        if (SKS8(BY_GAME(0x36, 0x3A)) != 0) {
            func_005A7610();
            sk_key_repeat(0, 0);
        }
        sk_set_etc_data();
        break;
    case 5:
        func_005A73C0();
    case 0:
        sk_disp_palette_set();
        sk_palette_cursor_set();
        sk_set_etc_data();
        break;
    case 1:
    case 2:
        sk_disp_palette_set();
        sk_palette_cursor_set();
        sk_set_etc_data();
        break;
    case 6:
    case 7:
        func_005542C0();
        break;
    case 8:
    case 9:
        func_00555BC0();
        break;
    }
    request_bank_twelve_sound_by_event_second_entry_candidate(1);
}

void sk_cursor_mv_hold(s32, s32);
void func_005A5140(void);
void func_005544F0(void);
void func_00554360(s32);
void func_005A5C10(s32);

#ifdef NON_MATCHING   /* 8 words off (register numbers: w and the sign-extended y swap t1/t2); y is an s16, a * 4 goes through its own local */
extern u8 D_005E10D1[];

/* Draws the box of the key the palette's cursor is on, unless the cursor is there already. */
void func_00554D10(s16 y, s32 color, f32 x) {
    SkQuad q;
    u8 *w;
    u8 a = palette_set_tbl[SKB(0x1F) * 2];
    u8 b = D_005E10D1[SKB(0x1F) * 2];
    SkKey *k;
    s8 idx;
    s32 ai;

    if (SKS8(0x30) == 1 && SKB(0x26) == 0 && a == SKB(0x24) && b == SKB(0x25)) {
        return;
    }
    w = lpSKey;
    ai = a * 4;
    idx = *(s8 *)(*(u8 **)(*(u8 **)w + 8) + (ai + b));
    k = (SkKey *)(*(u8 **)(*(u8 **)w + 4) + idx * 8);
    q.color = color;
    q.x0 = (s32)(x + k->width * *(f32 *)(w + 0x14));
    q.x1 = (s32)(x + *(f32 *)(w + 0x14) * (k->width + D_005DF490[k->kind][0]));
    q.y0 = y + k->y;
    q.y1 = y + k->y + D_005DF494[k->kind][0];
    emit_scaled_browser_solid_rectangle_packet_with_caller_depth(&q, -0x1C);
}
#endif

#ifdef NON_MATCHING   /* 22 words off: the original loads the keyboard pointer into v1 first, a2/a3 and the loop's temporaries shift */
/* Moves the soft keyboard's cursor for the pad bits in k (up 0x10001, down 0x20002, left 0x40004, right 0x80008):
   on the key grid, or through the candidate and clause cursors of the conversion; sw & 0x800 picks the clause ones. */
// src: MH1 main/sk/sk_nm.c sk_cursor_mv
void sk_cursor_mv(s32 k, s32 sw) {
    s8 cur = SKS8(0x2E);

    if (SKB(0x26) == 0) {
        while (1) {
            if (k & 0x40004) {
                if (SKB(0x24) <= 0) {
                    SKB(0x24) = 0x14;
                } else {
                    SKB(0x24)--;
                }
            } else if (k & 0x80008) {
                SKB(0x24)++;
                if (SKB(0x24) > 0x14) {
                    SKB(0x24) = 0;
                }
            }
            if (k & 0x10001) {
                if (SKB(0x25) == 0) {
                    SKB(0x26) = 1;
                    SKS8(0x28) = 0;
                    return;
                }
                {
                    u8 *p = &SKB(0x25);
                    *p = *p - 1;
                }
            } else if (k & 0x20002) {
                if (SKB(0x25) == 3) {
                    SKB(0x26) = 1;
                    SKS8(0x28) = 0;
                    return;
                }
                {
                    u8 *p = &SKB(0x25);
                    *p = *p + 1;
                }
            }
            sk_get_key_code();
            if (cur != SKS8(0x2E)) {
                return;
            }
        }
    } else if (SKB(0x2F) != 0) {
        if (sw & 0x800) {
            if (k & 0x40004) {
                cmd_prev_bun(k, cur, lpSKey);
            } else if (k & 0x80008) {
                cmd_next_bun(k, cur, lpSKey);
            }
        } else {
            if (k & 0x80008) {
                hk_key_r_cursor(k, cur, lpSKey);
            } else if (k & 0x40004) {
                hk_key_l_cursor(k, cur, lpSKey);
            } else if (k & 0x10001) {
                cmd_prev_kouho(k, cur, lpSKey);
            } else if (k & 0x20002) {
                cmd_next_kouho(k, cur, lpSKey);
            }
        }
    } else {
        if (k & 0x10001) {
            SKB(0x25) = 3;
            SKB(0x26) = 0;
            sk_get_key_code(k, cur, lpSKey);
        } else if (k & 0x20002) {
            SKB(0x25) = 0;
            SKB(0x26) = 0;
            sk_get_key_code(k, cur, lpSKey);
        } else if (k & 0x40004) {
            hk_key_l_cursor(k, cur, lpSKey);
        } else if (k & 0x80008) {
            hk_key_r_cursor(k, cur, lpSKey);
        }
    }
}
#endif

/* Puts the key's character into the keyboard's text: a full-width character, or one byte, or a (han)dakuten mark joined to
   the one before it, then sounds the reply. */
// src: MH1 main/sk/sk_nm.c sk_moji_input (File 2 keeps MH1's mode test; File 1 dropped it and sounds other replies)
#ifdef VERSION_F2
/* File 2's keyboard state: from 0x1D on 4 up from MH1's, from 0x44 on 8 up */
#define SKX(o) ((o) < 0x1D ? (o) : (o) < 0x44 ? (o) + 4 : (o) + 8)
#define XB(o) (*(u8 *)(lpSKey + SKX(o)))
#define XS8(o) (*(s8 *)(lpSKey + SKX(o)))
#define XU16(o) (*(u16 *)(lpSKey + SKX(o)))
#define XP(o) (*(u8 **)(lpSKey + SKX(o)))
void sk_moji_input(u8 *key) {
    char buf[4];
    s32 n;
    s32 added;
    s8 dk = 0;
    u8 m;
    u8 *a = key;

    if (sk_yn_check() != 0) {
        if (yn_mask_char_check(a) != 0) {
            request_bank_twelve_sound_by_event_second_entry_candidate(5);
            return;
        }
    } else {
        m = XB(0x1D);
        switch (m) {
        case 1:
        case 5:
        case 2:
            if (*key == 0xE3) {
                request_bank_twelve_sound_by_event_second_entry_candidate(5);
                return;
            }
        }
    }
    if (sk_zenkaku_ck() == 0) {
        strncpy(buf, (char *)key + 2, 1);
        buf[1] = 0;
        if (XB(0x158) != 0) {
            cmd_kakutei_all();
            sk_key_repeat(0, 0);
        }
ins:
        added = kbd_insert(lpSKey + SKX(0x44), buf, XU16(0x2A), XU16(0x3A));
        XU16(0x2A) = XU16(0x2A) + added;
        request_bank_twelve_sound_by_event_second_entry_candidate(6);
        goto done;
    }
    strncpy(buf, (char *)key + 2, 2);
    buf[2] = 0;
    if (strncmp(buf, lit_628_0036E5C0, 2) == 0) {
        if (XB(0x2F) == 0) {
            if (XB(0x158) == 0) {
                goto ins;
            }
            return;
        }
        goto kak;
    }
    m = XB(0x1E);
    if (m > 1U && m != 6) {
        if (XB(0x1F) == 4 && (XB(0x35) & 0xF)) {
            goto dk_;
        }
    } else {
dk_:
        n = dakuten_ck_sub(key);
        switch (n) {
        case 0:
            break;
        case 1:
            if (dakuten_ck(ten_moji) != 0) {
                dk = 1;
            }
            break;
        case 2:
            if (dakuten_ck(maru_moji) != 0) {
                dk = 1;
            }
            break;
        }
    }
    if (dk == 0) {
        if (XB(0x2F) != 0) {
kak:
            cmd_kakutei_all();
            sk_key_repeat(0, 0);
        } else {
            added = kbd_insert(lpSKey + SKX(0x158), buf, XU16(0x2C), 0x48);
            XU16(0x2C) = XU16(0x2C) + added;
        }
    }
    request_bank_twelve_sound_by_event_second_entry_candidate(6);
done:
    if (added != 0) {
        XS8(0x28) = 0;
    }
    XS8(0x29) = *(XP(0) + 0x10) & 0x7F;
}
#else
void sk_moji_input(u8 *key) {
    char buf[4];
    s32 n;
    s32 added;              /* never set on the path that applies a dakuten mark: the original reads it as it is */
    s8 dk = 0;
    u8 m;
    u8 *a = key;

    if (sk_yn_check() != 0) {
        if (yn_mask_char_check(a) != 0) {
            request_bank_twelve_sound_by_event_second_entry_candidate(5);
            return;
        }
    }
    if (sk_zenkaku_ck() == 0) {
        strncpy(buf, (char *)key + 2, 1);
        buf[1] = 0;
        if (SKB(0x158) != 0) {
            cmd_kakutei_all();
            sk_key_repeat(0, 0);
        }
ins:
        added = kbd_insert(lpSKey + SKO(0x44), buf, SKU16(0x2A), SKU16(0x3A));
        SKU16(0x2A) = SKU16(0x2A) + added;
        request_bank_one_sound_with_optional_position_and_zero_owner_candidate(0, 0x40);
        goto done;
    }
    strncpy(buf, (char *)key + 2, 2);
    buf[2] = 0;
    if (strncmp(buf, lit_628_0036E5C0, 2) == 0) {
        if (SKB(0x158) == 0) {
            goto ins;
        }
        return;
    }
    m = SKB(0x1E);
    if (m > 1U && m != 6) {
        if (SKB(0x1F) == 4 && (SKB(0x35) & 0xF)) {
            goto dk_;
        }
    } else {
dk_:
        n = dakuten_ck_sub(key);
        switch (n) {
        case 0:
            break;
        case 1:
            if (dakuten_ck(ten_moji) != 0) {
                dk = 1;
            }
            break;
        case 2:
            if (dakuten_ck(maru_moji) != 0) {
                dk = 1;
            }
            break;
        }
    }
    if (dk == 0) {
        if (SKB(0x2F) != 0) {
            cmd_kakutei_all();
            sk_key_repeat(0, 0);
        } else {
            added = kbd_insert(lpSKey + SKO(0x158), buf, SKU16(0x2C), 0x2C);
            SKU16(0x2C) = SKU16(0x2C) + added;
        }
    }
    request_bank_one_sound_with_optional_position_and_zero_owner_candidate(0, 0x40);
done:
    if (added != 0) {
        SKS8(0x28) = 0;
    }
    SKS8(0x29) = *(SKP(0) + 0x10) & 0x7F;
}
#endif

#ifdef VERSION_F2
#ifdef NON_MATCHING   /* 7 words off: the original keeps 3 in v1 and the second switch value in v0 (here a3 and v1) */
#define K2B(o) (*(u8 *)(lpSKey + (o)))
#define K2S8(o) (*(s8 *)(lpSKey + (o)))
int f2_func_00553370();
void func_005A5140();
void func_005A0BB0(s32);
void func_00552A00(void *, void *, int);
void func_00554360();
void func_001B5F90(s32);
void sceUsbKbClearRbuf(s32);
s8 SoftKeyboard_move(char *out, s32 sw, s32 hold) {
    s32 k;
    s32 f;
    u8 *c;

    *(u16 *)(lpSKey + 0x18) += 1;
    K2B(0x2C)++;
    if (*(s32 *)(lpSKey + 0x48) != 0) {
        *(s32 *)(lpSKey + 0x48) -= 1;
    }
    if (*(s8 *)&f2_D_0024B308 <= 0) {
        *(s8 *)&f2_D_0024B308 = 0;
        if (*(s8 *)&f2_D_0024B30C != 0) {
            memset(lpSKey + 0x660, 0, 10);
            K2B(0x662) = K2B(0x660) = *(s8 *)&f2_D_0024B30C;
            K2B(0x665) = K2B(0x663) = *(s8 *)&f2_D_0024B310;
            *(s8 *)&f2_D_0024B310 = 0;
            *(s8 *)&f2_D_0024B30C = 0;
        }
    } else {
        *(s8 *)&f2_D_0024B308 -= 1;
        func_001B5F90(0);
        return 0;
    }
    func_005A5140(out);
    k = func_00553790(sw, hold);
    if (k != 0 && K2S8(0x34) == 0) {
        sk_skb_exec();
        func_00553790(0, 0);
        request_bank_twelve_sound_by_event_second_entry_candidate(1);
        func_001B5F90(0);
        return 0;
    }
    if (k & 0xF000F) {
        f2_func_00553370(k, sw);
        request_bank_twelve_sound_by_event_second_entry_candidate(0);
    }
    if (k & 0x20) {
        f = K2B(0x33);
        c = *(u8 **)(lpSKey + 8);
        if (f == 0) {
            if (K2S8(0x34) == 1 && K2B(0x2A) == 1) {
                request_bank_twelve_sound_by_event_second_entry_candidate(5);
            } else if (*(u16 *)(c + 2) == 0) {
                request_bank_twelve_sound_by_event_second_entry_candidate(5);
            } else {
                u8 t = c[2];
                switch (t) {
                case 0:
                    break;
                case 1:
                    kbd_plt1_move(c);
                    break;
                case 2:
                    switch (c[3]) {
                    case 0:
                        func_00554360();
                        break;
                    case 1:
                        if (f != 0) {
                            func_00553EA0();
                        } else {
                            sk_henkan_sub(c, f, c);
                        }
                        break;
                    case 3:
                        func_005544F0();
                        request_bank_twelve_sound_by_event_second_entry_candidate(1);
                        break;
                    }
                    break;
                case 3:
                    kbd_reibun_input_sub(t, f, c);
                    break;
                case 4:
                    func_00552A00(lpSKey + 0x4C, lpSKey + 0x2E, c[3]);
                    break;
                default:
                    goto cmd;
                }
            }
        } else {
        cmd:
            func_00553EA0(c);
            K2B(0x2C) = 0;
        }
    } else {
        if (hold & 0x8000) {
            func_005544F0();
            request_bank_twelve_sound_by_event_second_entry_candidate(1);
        } else if (k & 0x10) {
            func_00554360(0);
        } else if (hold & 0x100) {
            func_005A0BB0(1);
            request_bank_twelve_sound_by_event_second_entry_candidate(0);
        } else if (hold & 0x200) {
            func_005544F0();
            request_bank_twelve_sound_by_event_second_entry_candidate(8);
        } else if (K2B(0x33) == 0) {
            if (k & 0x400) {
                func_00554530(0);
            } else if (k & 0x40) {
                func_00555BC0();
            } else if (k & 0x80) {
                func_005542C0();
            }
        }
    }
    if (K2S8(0x36) != 0) {
        if (K2S8(0x36) == 1) {
            strcpy(out, (char *)lpSKey + 0x4C);
        }
        if (K2B(0x21) == 0xB) {
            s8 *p;
            K2B(0x2C) = 0;
            *(s16 *)(lpSKey + 0x30) = 0;
            *(s32 *)(lpSKey + 0x40) = 0;
            *(s16 *)(lpSKey + 0x2E) = 0;
            K2B(0x4C) = 0;
            p = (s8 *)(lpSKey + 0x36);
            if (*p != -1) {
                *p = 0;
                K2S8(0x36) = 0;
                func_005BE140(out);
            }
        } else {
            sceUsbKbClearRbuf(0);
        }
    }
    func_001B5F90(0);
    return K2S8(0x36);
}
/* Runs the soft keyboard for one frame: moves the cursor, presses keys and returns the result (0 while open). */
// src: MH1 sk/sk_nm.c SoftKeyboard_move
#endif
#else
/* Runs the soft keyboard for one frame: moves the cursor, presses keys and returns the result (0 while open). */
// src: MH1 sk/sk_nm.c SoftKeyboard_move
s8 SoftKeyboard_move(char *out, s32 sw, s32 hold) {
    s32 k;
    u8 f;
    u8 *c;

    SKU16(0x18)++;
    SKB(BY_GAME(0x28, 0x2C))++;
    if (kbd_wait_timer <= 0) {
        kbd_wait_timer = 0;
    } else {
        kbd_wait_timer--;
        return 0;
    }
    func_005A5140();
    k = sk_key_repeat(sw, hold);
    if (k != 0 && SKS8(BY_GAME(0x30, 0x34)) == 0) {
        sk_skb_exec();
        sk_key_repeat(0, 0);
        request_bank_twelve_sound_by_event_second_entry_candidate(1);
        return 0;
    }
    if (k & 0xF000F) {
        sk_cursor_mv(k, sw);
        request_bank_twelve_sound_by_event_second_entry_candidate(0);
    }
    if (k & 0x20) {
        f = SKB(BY_GAME(0x2F, 0x33));
        c = SKP(8);
        if (f == 0) {
            if (*(u16 *)(c + 2) == 0) {
                request_bank_twelve_sound_by_event_second_entry_candidate(5);
            } else {
                u8 t = c[2];
                switch (t) {
                case 0:
                    break;
                case 1:
                    kbd_plt1_move(c, f, c);
                    break;
                case 2:
                    switch (c[3]) {
                    case 0:
                        func_00554360(1);
                        break;
                    case 1:
                        if (f != 0) {
                            sk_cmd_input(); /* match: no argument written; a0 already holds c from the branch's delay slot */
                        } else {
                            sk_henkan_sub(c, f, c);
                        }
                        break;
                    case 3:
                        func_005544F0();
                        request_bank_twelve_sound_by_event_second_entry_candidate(1);
                        break;
                    }
                    break;
                case 3:
                    kbd_reibun_input_sub(t, f, c);
                    break;
                case 4:
                    Softkey_free_1(lpSKey + SKO(BY_GAME(0x44, 0x48)), lpSKey + SKO(BY_GAME(0x2A, 0x2E)), c[3]);
                    break;
                default: /* a case value above 4 runs the else block's command input */
                    goto cmd;
                }
            }
        } else {
        cmd:
            sk_cmd_input(c);
            SKB(BY_GAME(0x28, 0x2C)) = 0;
        }
    } else {
        if (hold & 0x8000) {
            func_005544F0();
            request_bank_twelve_sound_by_event_second_entry_candidate(1);
        } else if (k & 0x10) {
            func_00554360(0);
        } else if (hold & 0x100) {
            func_005A5C10(1);
            request_bank_twelve_sound_by_event_second_entry_candidate(0);
        } else if (hold & 0x200) {
            func_005544F0();
            request_bank_one_sound_with_optional_position_and_zero_owner_candidate(0, 0x40);
        } else if (SKB(BY_GAME(0x2F, 0x33)) == 0) {
            if (k & 0x400) {
                sk_pltchange(0);
            } else if (k & 0x40) {
                sk_daisyo_chg();
            } else if (k & 0x80) {
                sk_zen_han_chg();
            }
        }
    }
    if (SKS8(BY_GAME(0x32, 0x36)) != 0) {
        if (SKS8(BY_GAME(0x32, 0x36)) == 1) {
            strcpy(out, (char *)lpSKey + SKO(BY_GAME(0x44, 0x48)));
        }
        if (SKB(BY_GAME(0x1D, 0x21)) == 0xB) {
            SKS8(BY_GAME(0x32, 0x36)) = 0;
            SKB(BY_GAME(0x28, 0x2C)) = 0;
            SKS16(BY_GAME(0x2C, 0x30)) = 0;
            SKS32(BY_GAME(0x3C, 0x40)) = 0;
            SKS16(BY_GAME(0x2A, 0x2E)) = 0;
            SKS8(BY_GAME(0x44, 0x48)) = 0;
            sk_conv_init(out);
        }
    }
    func_001B5F90(0);
    return SKS8(BY_GAME(0x32, 0x36));
}
#endif
