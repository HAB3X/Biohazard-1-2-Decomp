/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/hk/f_hk.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */

#include "mh1/g_alias.h"
#include "mh1/types.h"
#include "mh1/sk_g.h"

extern u8 *lpSKey;
#define SKB(o) (*(u8 *)(lpSKey + SKO(o)))
#define SKS8(o) (*(s8 *)(lpSKey + SKO(o)))
#define SKU16(o) (*(u16 *)(lpSKey + SKO(o)))
#define SKS16(o) (*(s16 *)(lpSKey + SKO(o)))
#define SKS32(o) (*(s32 *)(lpSKey + SKO(o)))
#define SKP(o) (*(u8 **)(lpSKey + SKO(o)))

void se_req();
void *memset(void *, int, int);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
u32 strlen(const char *);
int strncmp(const char *, const char *, int);
char *strncpy(char *, const char *, int);
char *strchr(const char *, int);

void hk_kbd_input();
void hk_kbd_input_sub(u8 *);
void hk_key_esc(void);
void hk_key_space(int);
void hk_key_backspace(void);
void hk_key_dakuten(void);
void hk_key_handakuten(void);
void hk_key_han_zen(void);
void hk_key_eisuu(void);
void hk_key_f1(void);
void hk_key_f2(void);
void hk_key_f3(void *);
void hk_key_f4(void *);
void hk_key_f6(void);
void hk_key_f7(void);
void hk_key_home(void);
void hk_key_delete(void);
void hk_key_end(void);
void hk_key_r_cursor(void);
void hk_key_l_cursor(void);
void hk_key_d_cursor(void);
void hk_key_u_cursor(void);
void hk_key_kata_hira(void);
void hk_key_henkan(void);
void hk_key_muhenkan(void);
int hk_cursor_check(void);
void hk_kanainp_clr(void);
int hk_shift_key_ck(void);
int hk_ctrl_key_ck(void);
int hk_alt_key_ck(void);
u8 hk_kanainp_ck(void);
void cmd_delete(void);
void hk_kanainp_chg(void);
void cmd_kakutei_all(void);
void Softkey_free_1(void *, void *, int);
void kbd_plt1_move(void *, void *);
void kbd_reibun_input_sub(void *, void *);
void sk_cmd_input(u8 *);
int sk_letlenU(void *, int, ...);
int sk_letlenB(void *, int);
void sk_skb_kill(int);
void sk_speaking(void);
void sk_yn_kigou_func(u8 *);
int sk_yn_check();
int sk_zenkaku_ck();
int kbd_insert();
int hk_roma_ck(int);
int hk_yn_hardkeyboard_check(void *);
void sk_backspace(int);
void sk_pltchange(int);
void sk_henkan_sub();
void sk_zen_han_chg(void);
void sk_disp_palette_set(void);
void sk_palette_cursor_set(void);
void sk_set_etc_data();
void sk_set_yn_kigou_f(void);
void kbd_free_set(void);
int palette_ng_sub(int, u8 *, u8 *);
void cmd_henkan();
void cmd_dakuten(void);
void cmd_handakuten(void);
void cmd_muhenkan(void);
void cmd_next_kouho();
void cmd_prev_kouho();
void cmd_next_bun(void);
void cmd_prev_bun(void);
void Set_KouhoTable(void);
int apiask_21_NextKouho(void *, void *);
int apiask_33_LongerKouho(void *, void *);
int apiask_34_ShorterKouho(void *, void *);
void apiask_37_FirstHenkanToKata(void *, void *);
void apiask_38_FirstHenkanToHira(void *, void *);
void apiask_24_AllKakutei(void *);
void kata_kouho_set(void);
int get_kouho_suu(void);
void sk_get_key_code(void *);
void kbd_yn_kigou_kakutei(void);
void Han2zen(char *, char *);
int backspace_all(char *, int);
void delete_all(char *, int);

void HardKeyboard_move(int a);

void hk_kbd_input(void);

extern u8 plt_index_tbl[];
extern char *kbd_han_moji[];
extern char *kbd_zen_dat[];
extern char lit_1286_00370680[];
extern char lit_1287_00370688[];
extern char num_tbl[];

void hk_kbd_input_sub(u8 *key);

int hk_alt_key_ck(void);

int hk_shift_key_ck(void);

int hk_ctrl_key_ck(void);

u8 hk_kanainp_ck(void);

void hk_kanainp_chg(void);

void hk_kanainp_clr(void);

void hk_key_esc(void);

void hk_key_space(int a);

void hk_key_backspace(void);

void hk_key_dakuten(void);

void hk_key_handakuten(void);

void hk_key_eisuu(void);

void hk_key_f1(void);

void hk_key_f2(void);

void hk_key_f3(void *a);

void hk_key_f4(void *a);

void hk_key_f6(void);

void hk_key_f7(void);

void hk_key_home(void);

void hk_key_delete(void);

void delete_all(char *s, int n);

void hk_key_end(void);

void hk_cursor_mv(s16 dir);

int hk_cursor_check(void);

void hk_key_r_cursor(void);

void hk_key_l_cursor(void);

void hk_key_u_cursor(void);

void hk_key_d_cursor(void);

void hk_key_kata_hira(void);

void hk_key_henkan(void);

void hk_key_muhenkan(void);

void cmd_delete(void);

void hk_key_han_zen(void);

int backspace_all(char *s, int n);

extern char lit_350_0036F0F0[];
extern char lit_351_0036F0F8[];
extern char lit_352_0036F100[];
extern char *roma_tbl[][4];
extern char *nn_tbl[];

int roma_ck_sub(int mode, char *src);

int hk_roma_ck(int mode);

extern char yn_spell_tbl_2236[][2];


// src: MH1 0x00266250 (the code of MH1's cmd_delete; calls Sjis_CharSizeAt)
void func_005A6DB0(void) {
    char *p;
    char *s;
    int n;
    int pos;

    if (SKB(0x2F) == 0) {
        s = (char *)lpSKey + SKO(0x158);
        if (SKB(0x158) != 0) {
            pos = SKU16(0x2C);
            n = 2;
        } else {
            pos = SKU16(0x2A);
            s = (char *)lpSKey + SKO(0x44);
            n = Sjis_CharSizeAt(s, pos);
        }
#ifdef VERSION_MH2
        if ((int)strlen(s) <= pos) {
            SK_SE(0x15);
            return;
        }
        if (n != 0) {
            p = s + pos;
            *p = 0;
            strcat(p, p + n);
            SKS8(0x28) = 0;
        }
#else
        if (pos < (int)strlen(s)) {
            if (n != 0) {
                p = s + pos;
                *p = 0;
                strcat(p, p + n);
                SKS8(0x28) = 0;
            }
        }
#endif
    }
}

// src: MH1 0x002667E0
int hk_yn_hardkeyboard_check(void *p) {
    u8 *k = p;
    u32 i;

    if (k[1] == 0x20) {
        if (k[0] == 0x2C) {
            return 0;
        }
        if (k[0] >= 0x20 && k[0] < 0x7F) {
            return 1;
        }
        return 0;
    }
    for (i = 0; i < 0x108; i++) {
        if (strncmp(yn_spell_tbl_2236[i], (char *)p, 2) == 0) {
            return 1;
        }
    }
    return 0;
}

void cmd_kakutei_all(void);


// src: MH1 0x002669B0
int kbd_insert(char *d, char *s, int pos, int max) {
    char tail[0x100];
    int cur = strlen(d);
    int v;

    if (max < cur + (int)strlen(s)) {
        v = (max - cur) / 2;
        s[v * 2] = 0;
    }
    strcpy(tail, d + pos);
    d[pos] = 0;
    strcat(d, s);
    strcat(d, tail);
    return strlen(s);
}

int sk_yn_check(void);

void sk_set_yn_kigou_f(void);

void sk_yn_kigou_func(u8 *key);

void flfntLocate(f32, int);
void flfntSetSize(int, int);
void font_print(void *, ...);
void font_set_palette(int);
extern char lit_2586[];
extern char lit_2587[];

void kbd_disp_input(f32 x, s16 y);

