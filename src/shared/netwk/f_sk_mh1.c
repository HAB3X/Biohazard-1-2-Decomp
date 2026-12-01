/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/sk/f_sk.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define lpSKey D_0023C050

#include "mh1/types.h"
#include "mh1/g_alias.h"
#include "mh1/sk_g.h"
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
s16 sk_key_repeat(s16, s16);
void sk_init_mode(u8);
void HardKeyboard_move(void);
int Softkey_free_1(void *, void *, int);
void hk_key_f3(void *);
void hk_key_f4(void *);
void hk_key_space(int);
void kbd_plt1_move(u8 *, int, void *);
void kbd_reibun_input_sub(int, int, void *);
void sk_backspace(int, int, void *);
void sk_cmd_input(u8 *);
void sk_cursor_mv(s16, s16);
void sk_daisyo_chg(void);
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

s8 sk_get_key_code();

void SoftKeyboard_init(void);

void SoftKeyboard_set(int type, u8 mode, s16 maxlen, char *init);

void sk_init_mode(u8 mode);

s16 sk_key_repeat(s16 now, s16 hold);

s8 SoftKeyboard_move(char *out, s16 sw, s16 hold);

void sk_cursor_mv(s16 k, s16 sw);

void sk_cmd_input(u8 *key);

void sk_moji_input(u8 *key);

void sk_reibun_input(void);


// src: MH1 0x00260AF0
void kbd_reibun_input_sub(int a, int b, void *c) {
    u8 v = SKB(0x25);

    if (v != palette_set_tbl[0xB]) {
        sk_set_etc_data(v);
        sk_reibun_input();
    }
}


// src: MH1 0x00260B30
s8 sk_zen_han_check(u8 a) {
    int t = han_zen_tbl_671[a];
    s8 u = t;

    if (t >= 0 && !(SKS32(0x20) & (1 << u))) {
        return t;
    }
    return -1;
}

void sk_zen_han_chg(void);

void sk_backspace(int a, int b, void *c);

void sk_speaking(int a, int b, void *c);

void sk_pltchange(int back);

void setup_rw_sub(int n);

void setup_rw_moji(void);

int dakuten_ck(char *tbl);

void Han2zen(s8 *src, s8 *dst);

void disp_keybase(f32 x, s16 y, int col);

void disp_keybase2(f32 x, s16 y, int col);

void DispSoftkeyboard(int scale);

void kbd_plt1_move(u8 *c, int a, void *b);

void sk_set_etc_data();

int dakuten_ck_sub(u8 *p);

void dakuten_ck_ten(void);

void dakuten_ck_han(void);

s8 SoftKeyboard_alive_check(void);

void SoftKeyboard_exit(void);

void SoftKeyboard_pos_set(f32 x, s16 y);

void sk_skb_exec(void);

void sk_skb_kill(void);

void sk_kbd_act_exec(void);

void sk_kbd_act_kill();

int palette_ng_sub(int pal, u8 *f, u8 *e);


// src: MH1 0x00262350
int palette_ng_sub2(p, f, e)
int p;
u8 *f;
u8 *e; {
    u8 cur;
    u8 q = p;

    if (q < 6) {
        return palette_ng_sub(p, f, e);
    }
    if (e == 0) {
        cur = SKB(0x1E);
    } else {
        cur = *e;
    }
    switch (q) {
    case 6:
    case 7:
        if (sk_zen_han_check(cur) >= 0) {
            return 0;
        }
        break;
    case 8:
        if (sk_daisyo_check(cur) >= 0 && !(SKB(0x1E) & 8)) {
            return 0;
        }
        break;
    case 9:
        if (sk_daisyo_check(cur) >= 0 && (SKB(0x1E) & 8)) {
            return 0;
        }
        break;
    }
    return 1;
}

void sk_disp_palette_set(void);


// src: MH1 0x00262490
s8 sk_daisyo_check(u8 a) {
    int t = daisyo_tbl_1423[a];
    s8 u = t;

    if (t >= 0 && !(SKS32(0x20) & (1 << u))) {
        return t;
    }
    return -1;
}

void sk_daisyo_chg(void);

void sk_palette_cursor_set(void);


// src: MH1 0x00262620
void sk_board_ptr_replace(void) {
    u8 m = SKB(0x1D);
    u8 e;

    switch (m) {
    case 7:
        *(u8 **)lpSKey = board_tbl[0] + 0x154;
        break;
    case 8:
    case 9:
    case 10:
        e = SKB(0x1E);
        switch (e) {
        case 2:
            *(u8 **)lpSKey = board_tbl[0] + 0x168;
            break;
        case 10:
            *(u8 **)lpSKey = board_tbl[0] + 0x17C;
            break;
        case 7:
            *(u8 **)lpSKey = board_tbl[0] + 0x190;
            break;
        case 15:
            *(u8 **)lpSKey = board_tbl[0] + 0x1A4;
            break;
        case 3:
            SKB(0x1E) = 0xB;
        case 11:
            *(u8 **)lpSKey = board_tbl[0] + 0x1B8;
            break;
        default:
            *(u8 **)lpSKey = board_tbl[e];
            break;
        }
        break;
    case 6:
        *(u8 **)lpSKey = board_tbl[0] + 0x1CC;
        break;
    default:
        *(u8 **)lpSKey = board_tbl[SKB(0x1E)];
        break;
    }
    if (SKB(0x1F) == 4 && (SKB(0x35) & 0xF)) {
        *(u8 **)lpSKey = board_tbl[0];
    }
}

void kbd_free_set(void);

void kbdExecServer_flag_clear(void);

int yn_mask_char_check(u8 *p);

int key_mask_check(KM *k);

int mh_char_make_check(u8 *p);

