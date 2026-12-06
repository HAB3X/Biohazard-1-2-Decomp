// cc: mwcps2-3.0b52-030722 -O4,p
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

void kbd_reibun_input_sub(int a, int b, void *c);

s8 sk_zen_han_check(u8 a);

void sk_zen_han_chg(void);

void sk_backspace(int a, int b, void *c);

void sk_speaking(int a, int b, void *c);

void sk_pltchange(int back);

void setup_rw_sub(int n);


// src: MH1 sk_nm.c setup_rw_sub
void setup_rw_sub(int n) {
    s32 *a = (s32 *)board_tbl[n + 4];

    a[1] = free_rw_tbl[*(s32 *)(SKP(0x10) + 0x20)][0];
    a[2] = free_rw_tbl[*(s32 *)(SKP(0x10) + 0x20)][1];
    a[3] = *(s32 *)(SKP(0x10) + 0x24);
    /* match: board_tbl[n + 5] is spelled out for each store instead of kept in a pointer */
    ((s32 *)board_tbl[n + 5])[1] = reibun_rw_tbl[*(s32 *)(SKP(0x10) + 0x28)][0];
    ((s32 *)board_tbl[n + 5])[2] = reibun_rw_tbl[*(s32 *)(SKP(0x10) + 0x28)][1];
    ((s32 *)board_tbl[n + 5])[3] = *(s32 *)(SKP(0x10) + 0x2C);
}

// src: MH1 0x00261110
void setup_rw_moji(void) {
    char *k = (char *)lpSKey;
    RW2 *f = (RW2 *)((u8 *)&free_rw_tbl[0][2] + *(s32 *)(*(u8 **)((u8 *)k + 0x10) + 0x20) * 0xC);
    RW2 *r;

    RWP(moji_tbl_hira, 0x10) = RWP(moji_tbl_hira_s, 0x10) = RWP(moji_tbl_kata, 0x10) = RWP(moji_tbl_kata_s, 0x10)
        = RWP(moji_tbl_kata_h, 0x10) = RWP(moji_tbl_kata_sh, 0x10) = RWP(moji_tbl_abn, 0x10) = RWP(moji_tbl_abn_s, 0x10)
        = RWP(moji_tbl_abn_h, 0x10) = RWP(moji_tbl_abn_sh, 0x10) = RWP(moji_tbl_mark, 0x10) = RWP(moji_tbl_illust, 0x10) = *f;
    r = (RW2 *)((u8 *)&reibun_rw_tbl[0][2] + *(s32 *)(*(u8 **)((u8 *)k + 0x10) + 0x28) * 0xC);
    RWP(moji_tbl_hira, 0x14) = RWP(moji_tbl_hira_s, 0x14) = RWP(moji_tbl_kata, 0x14) = RWP(moji_tbl_kata_h, 0x14)
        = RWP(moji_tbl_kata_s, 0x14) = RWP(moji_tbl_kata_sh, 0x14) = RWP(moji_tbl_abn, 0x14) = RWP(moji_tbl_abn_s, 0x14)
        = RWP(moji_tbl_abn_h, 0x14) = RWP(moji_tbl_abn_sh, 0x14) = RWP(moji_tbl_mark, 0x14) = RWP(moji_tbl_free, 0x14) = *r;
}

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

int palette_ng_sub2();

void sk_disp_palette_set(void);

s8 sk_daisyo_check(u8 a);

void sk_daisyo_chg(void);

void sk_palette_cursor_set(void);

void sk_board_ptr_replace(void);

void kbd_free_set(void);

void kbdExecServer_flag_clear(void);

int yn_mask_char_check(u8 *p);

int key_mask_check(KM *k);

int mh_char_make_check(u8 *p);

