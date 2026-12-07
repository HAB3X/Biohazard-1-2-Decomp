/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/hk/f_hk.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define lpSKey D_0023C050

#include "mh1/g_alias.h"
#include "mh1/types.h"
#include "mh1/sk_g.h"
#include "netwk_ver.h"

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
void sk_get_key_code();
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

void hk_key_space(int a);

void hk_key_f3(void *a);

void hk_key_f4(void *a);

s32 func_005A5B10(void);
void request_bank_twelve_sound_by_event_second_entry_candidate(s32);
extern u8 *D_0023C050;

/* The keyboard's other-kana button: swaps the page between its two halves (page ^ 8) where flag word 0x24 allows,
   or picks the first allowed one. */
void func_005A5DE0(void) {
    s32 flags;

    switch (D_0023C050[0x22]) {
    case 2:
    case 7:
        if (D_0023C050[0x37] & 1) {
            return;
        }
        if (!func_005A5B10()) {
            return;
        }
        if (*(s32 *)(D_0023C050 + 0x24) & (1 << (D_0023C050[0x22] + 8))) {
            return;
        }
        D_0023C050[0x22] |= 8;
        break;
    case 10:
    case 15:
        if (D_0023C050[0x37] & 1) {
            return;
        }
        if (!func_005A5B10()) {
            return;
        }
        if (*(s32 *)(D_0023C050 + 0x24) & (1 << (D_0023C050[0x22] - 8))) {
            return;
        }
        D_0023C050[0x22] ^= 8;
        break;
    case 0:
    case 1:
    case 6:
    case 8:
    case 9:
    case 14:
        if (!func_005A5B10()) {
            flags = *(s32 *)(D_0023C050 + 0x24);
            if (!(flags & 4)) {
                D_0023C050[0x22] = 2;
            } else if (!(flags & 0x400)) {
                D_0023C050[0x22] = 0xA;
            } else if (!(flags & 0x80)) {
                D_0023C050[0x22] = 7;
            } else if (!(flags & 0x8000)) {
                D_0023C050[0x22] = 0xF;
            } else {
                return;
            }
        }
        break;
    default:
        return;
    }
    sk_disp_palette_set();
    sk_palette_cursor_set();
    sk_set_etc_data();
    request_bank_twelve_sound_by_event_second_entry_candidate(1);
}

s32 sk_yn_check(void);
s32 sk_zenkaku_ck(void);
void func_005A6D40(void);
void func_005BE590(void);
void func_005BE3D0(void);
void func_005BE190(void);
s32 func_005BE2A0(void);
void func_005BEA10(void);
s32 apiask_33_LongerKouho(void *, void *);

s32 apiask_21_NextKouho(void *, void *);
/* Converts the clause to hiragana, or while it is a single candidate steps to the next. */
static inline void ConvertHira(void) {
    if (*(s32 *)(D_0023C050 + BY_GAME(0x154, 0x158)) > 1) {
        apiask_38_FirstHenkanToHira(D_0023C050 + BY_GAME(0x45C, 0x460), D_0023C050 + BY_GAME(0x55C, 0x560));
        func_005BE190();
        *(s32 *)(D_0023C050 + BY_GAME(0x154, 0x158)) = func_005BE2A0();
        func_005BEA10();
    } else {
        *(s32 *)(D_0023C050 + BY_GAME(0x150, 0x154)) = apiask_21_NextKouho(D_0023C050 + BY_GAME(0x45C, 0x460), D_0023C050 + BY_GAME(0x55C, 0x560));
        *(s32 *)(D_0023C050 + BY_GAME(0x154, 0x158)) = func_005BE2A0();
        func_005BEA10();
    }
}

/* The keyboard's hiragana button. */
void func_005A6180(void) {
    s32 se = 5;
    s32 n;

    if (sk_yn_check() == 1) {
        if ((s8)D_0023C050[0x3A] == 0) {
            func_005A6D40();
            goto sound;
        }
    } else if (!sk_zenkaku_ck() || D_0023C050[BY_GAME(0x15C, 0x160)] == 0) {
        goto sound;
    }
    if (D_0023C050[0x33] == 0) {
        if ((s8)D_0023C050[0x3A] != 0) {
            func_005BE590();
            return;
        }
        func_005BE3D0();
        while ((n = apiask_33_LongerKouho(D_0023C050 + BY_GAME(0x45C, 0x460), D_0023C050 + BY_GAME(0x55C, 0x560))) != 0) {
            *(s32 *)(D_0023C050 + BY_GAME(0x154, 0x158)) = n;
        }
        ConvertHira();
        se = 0;
    } else if ((s8)D_0023C050[0x3A] == 0) {
        ConvertHira();
        se = 0;
    }
sound:
    request_bank_twelve_sound_by_event_second_entry_candidate(se);
}

/* Turns what is being typed into katakana: at full width, first takes in the longer candidates. */
void func_005A6340(void) {
    s32 se = 5;
    s32 n;

    if (sk_yn_check() == 1) {
        if ((s8)D_0023C050[0x3A] == 0) {
            func_005A6D40();
            goto sound;
        }
    } else if (!sk_zenkaku_ck() || D_0023C050[BY_GAME(0x15C, 0x160)] == 0) {
        goto sound;
    }
    if (D_0023C050[0x33] == 0) {
        if ((s8)D_0023C050[0x3A] != 0) {
            func_005BE590();
            return;
        }
        func_005BE3D0();
        while ((n = apiask_33_LongerKouho(D_0023C050 + BY_GAME(0x45C, 0x460), D_0023C050 + BY_GAME(0x55C, 0x560))) != 0) {
            *(s32 *)(D_0023C050 + BY_GAME(0x154, 0x158)) = n;
        }
    }
    if ((s8)D_0023C050[0x3A] == 0) {
        apiask_37_FirstHenkanToKata(D_0023C050 + BY_GAME(0x45C, 0x460), D_0023C050 + BY_GAME(0x55C, 0x560));
        func_005BE190();
        *(s32 *)(D_0023C050 + BY_GAME(0x154, 0x158)) = func_005BE2A0();
        func_005BEA10();
        se = 0;
    }
sound:
    request_bank_twelve_sound_by_event_second_entry_candidate(se);
}

// src: MH1 0x00265880
void delete_all(char *s, int n) {
    if (n < (int)strlen(s)) {
        s[n] = 0;
        SKS8(BY_GAME(0x28, 0x2C)) = 0;
    }
}

void hk_cursor_mv(s16 dir);

s32 func_005A66F0(void);
void func_005A65E0(s16);
void func_005BEBA0(void);
void request_bank_twelve_sound_by_event_second_entry_candidate(s32);
extern u8 *D_0023C050;

void func_005A6570(void) {
    s32 se = 5;

    if (D_0023C050[0x33] == 0 && D_0023C050[0x15C] != 0) {
        s32 len = strlen((char *)D_0023C050 + 0x48);
        u16 *cursor = (u16 *)(D_0023C050 + 0x2E);

        if (*cursor != len) {
            *cursor = len;
            se = 1;
            D_0023C050[0x2C] = 0;
        }
    }
    request_bank_twelve_sound_by_event_second_entry_candidate(se);
}

/* Moves the soft keyboard's page (dir 0 and 1: the byte at 0x28, 1 to 0x14, wrapping) or row (dir 2 and 3: the
   byte at 0x29, 0 to 3, stopping) until the key code at 0x32 changes, then plays sound 0. */
void func_005A65E0(s16 dir) {
    s8 old = D_0023C050[0x32];

    do {
        if (dir == 0) {
            if (D_0023C050[0x28] < 2) {
                D_0023C050[0x28] = 0x14;
            } else {
                D_0023C050[0x28]--;
            }
        } else if (dir == 1) {
            D_0023C050[0x28]++;
            if (D_0023C050[0x28] > 0x14) {
                D_0023C050[0x28] = 1;
            }
        }
        if (dir == 2) {
            if (D_0023C050[0x29] <= 0) {
                D_0023C050[0x29] = 0;
                break;
            }
            D_0023C050[0x29]--;
        } else if (dir == 3) {
            if (D_0023C050[0x29] == 3) {
                break;
            }
            D_0023C050[0x29]++;
        }
        sk_get_key_code();
    } while (old == (s8)D_0023C050[0x32]);
    request_bank_twelve_sound_by_event_second_entry_candidate(0);
}

/* 1 when the keyboard takes hardware input: not while unk34 or unk33 are set, and only for kind 5, or kind 4 with
   the low four flags of unk39 clear. */
s32 func_005A66F0(void) {
    u8 *k = D_0023C050;
    s32 kind;

    if ((s8)k[0x34] == 0) {
        if (k[0x33] != 0) {
            return 0;
        }
        kind = k[0x23];
        if (kind == 4 && (k[0x39] & 0xF) == 0) {
            return 1;
        }
        if (kind == 5) {
            return 1;
        }
    }
    return 0;
}

s32 func_005A5B20(void);
void func_005BEF30(void);
void func_005BEE50(void);
s32 apiask_34_ShorterKouho(void *, void *);
s32 Sjis_CharSizeAt(u8 *, u16);
s32 Sjis_PrevCharSize(u8 *, u16);
static inline s32 CursorBefore(u16 pos, u8 *text) {
    return pos < strlen((char *)text);
}

/* The keyboard's cursor right: moves along the text, or while converting lengthens the clause. */
void func_005A6760(void) {
    s32 n;

    if (func_005A66F0() == 1) {
        func_005A65E0(1);
        return;
    }
    if (D_0023C050[0x33] == 0) {
        if (D_0023C050[BY_GAME(0x15C, 0x160)] != 0) {
            if (CursorBefore(*(u16 *)(D_0023C050 + 0x30), D_0023C050 + BY_GAME(0x15C, 0x160))) {
                if (!func_005A5B20()) {
                    *(u16 *)(D_0023C050 + 0x30) += 2;
                } else {
                    *(u16 *)(D_0023C050 + 0x30) = strlen((char *)D_0023C050 + BY_GAME(0x15C, 0x160));
                }
                D_0023C050[0x2C] = 0;
                request_bank_twelve_sound_by_event_second_entry_candidate(0);
            }
        } else if (*(u16 *)(D_0023C050 + 0x2E) < (u16)strlen((char *)D_0023C050 + BY_GAME(0x48, 0x4C))) {
            if (!func_005A5B20()) {
                u16 *cursor = (u16 *)(D_0023C050 + 0x2E);

                *cursor = *cursor + Sjis_CharSizeAt(D_0023C050 + BY_GAME(0x48, 0x4C), *cursor);
            } else {
                *(u16 *)(D_0023C050 + 0x2E) = strlen((char *)D_0023C050 + BY_GAME(0x48, 0x4C));
            }
            D_0023C050[0x2C] = 0;
            request_bank_twelve_sound_by_event_second_entry_candidate(0);
        }
    } else if ((s8)D_0023C050[0x34] == 0 && !func_005A5B10()) {
        func_005BEF30();
        request_bank_twelve_sound_by_event_second_entry_candidate(0);
    } else {
        n = apiask_33_LongerKouho(D_0023C050 + BY_GAME(0x45C, 0x460), D_0023C050 + BY_GAME(0x55C, 0x560));
        if (n > 0) {
            *(s32 *)(D_0023C050 + BY_GAME(0x154, 0x158)) = n;
            func_005BE190();
            *(s32 *)(D_0023C050 + BY_GAME(0x154, 0x158)) = func_005BE2A0();
            func_005BEA10();
            request_bank_twelve_sound_by_event_second_entry_candidate(0);
        }
    }
}

/* The keyboard's cursor left: moves back along the text, or while converting shortens the clause. */
void func_005A6910(void) {
    s32 n;

    if (func_005A66F0() == 1) {
        func_005A65E0(0);
        return;
    }
    if (D_0023C050[0x33] == 0) {
        if (D_0023C050[BY_GAME(0x15C, 0x160)] != 0) {
            if (*(u16 *)(D_0023C050 + 0x30) != 0) {
                if (!func_005A5B20()) {
                    *(u16 *)(D_0023C050 + 0x30) -= 2;
                } else {
                    *(u16 *)(D_0023C050 + 0x30) = 0;
                }
                D_0023C050[0x2C] = 0;
                request_bank_twelve_sound_by_event_second_entry_candidate(0);
            }
        } else if (*(u16 *)(D_0023C050 + 0x2E) != 0) {
            if (!func_005A5B20()) {
                u16 *cursor = (u16 *)(D_0023C050 + 0x2E);

                *cursor = *cursor - Sjis_PrevCharSize(D_0023C050 + BY_GAME(0x48, 0x4C), *cursor);
            } else {
                *(u16 *)(D_0023C050 + 0x2E) = 0;
            }
            D_0023C050[0x2C] = 0;
            request_bank_twelve_sound_by_event_second_entry_candidate(0);
        }
    } else if ((s8)D_0023C050[0x34] == 0 && !func_005A5B10()) {
        func_005BEE50();
        request_bank_twelve_sound_by_event_second_entry_candidate(0);
    } else {
        n = apiask_34_ShorterKouho(D_0023C050 + BY_GAME(0x45C, 0x460), D_0023C050 + BY_GAME(0x55C, 0x560));
        if (n > 0) {
            *(s32 *)(D_0023C050 + BY_GAME(0x154, 0x158)) = n;
            func_005BE190();
            *(s32 *)(D_0023C050 + BY_GAME(0x154, 0x158)) = func_005BE2A0();
            func_005BEA10();
            request_bank_twelve_sound_by_event_second_entry_candidate(0);
        }
    }
}

void func_005A6A90(void) {
    if (func_005A66F0() == 1) {
        func_005A65E0(2);
    } else if (D_0023C050[0x33] != 0) {
        func_005BEBA0();
        request_bank_twelve_sound_by_event_second_entry_candidate(0);
    }
}

void func_005BED10(void);

void func_005A6AF0(void) {
    if (func_005A66F0() == 1) {
        func_005A65E0(3);
    } else if (D_0023C050[0x33] != 0) {
        func_005BED10();
        request_bank_twelve_sound_by_event_second_entry_candidate(0);
    }
}

s32 sk_zenkaku_ck(void);
void func_005A73C0(void);
void func_005BE500(void);

s32 sk_yn_check(void);
void func_005A6D40(void);
void func_005BE590(void);
void func_005BE3D0(void);
s32 func_005BE2A0(void);
void func_005BEA10(void);
void func_005BEBA0(void);
void func_005BED10(void);

s32 func_005A5B10(void);
void func_005A5B40(void);
void sk_disp_palette_set(void);
void sk_palette_cursor_set(void);
void sk_set_etc_data(void);
void sk_set_yn_kigou_f(void);

/* The keyboard's page switch: with func_005A5B00 runs func_005A5B40; else, unless on page 6 or flagged (0x24 bits 1
   and 2), goes to page 1 while func_005A5B10, back to page 0 otherwise. */
void func_005A6B50(void) {
    if (func_005A5B00()) {
        func_005A5B40();
        request_bank_twelve_sound_by_event_second_entry_candidate(1);
        return;
    }
    if (D_0023C050[0x22] == 6) {
        return;
    }
    {
        s32 flags = *(s32 *)(D_0023C050 + 0x24);

        if ((flags & 2) || (flags & 1) != 0) {
            return;
        }
    }
        if (func_005A5B10() && D_0023C050[0x22] != 1) {
            D_0023C050[0x22] = 1;
            sk_disp_palette_set();
            sk_palette_cursor_set();
            sk_set_etc_data();
            sk_set_yn_kigou_f();
        } else if (D_0023C050[0x22] != 0) {
            D_0023C050[0x22] = 0;
            sk_disp_palette_set();
            sk_palette_cursor_set();
            sk_set_etc_data();
            sk_set_yn_kigou_f();
        }
        request_bank_twelve_sound_by_event_second_entry_candidate(1);
}

/* The keyboard's decide button. */
void func_005A6C60(void) {
    if (sk_yn_check() == 1 && (s8)D_0023C050[0x3A] == 0) {
        func_005A6D40();
        return;
    }
    if (D_0023C050[0x33] == 0) {
        if ((s8)D_0023C050[0x3A] != 0) {
            func_005BE590();
            return;
        }
        if (D_0023C050[BY_GAME(0x15C, 0x160)] != 0) {
            func_005BE3D0();
            *(s32 *)(D_0023C050 + BY_GAME(0x154, 0x158)) = func_005BE2A0();
            func_005BEA10();
            request_bank_twelve_sound_by_event_second_entry_candidate(0);
        }
    } else {
        request_bank_twelve_sound_by_event_second_entry_candidate(0);
        if (func_005A5B10()) {
            func_005BEBA0();
        } else {
            func_005BED10();
        }
    }
}

void func_005A6D40(void) {
    if (sk_zenkaku_ck() != 0 && D_0023C050[BY_GAME(0x15C, 0x160)] != 0) {
        request_bank_twelve_sound_by_event_second_entry_candidate(1);
        if (D_0023C050[0x33] == 0) {
            func_005A73C0();
        } else {
            func_005BE500();
        }
    }
}

// src: MH1 0x00266300
int backspace_all(char *s, int n) {
    if (n == 0) {
        return 0;
    }
    *s = 0;
    strcat(s, s + n);
    SKS8(BY_GAME(0x28, 0x2C)) = 0;
    return n;
}

extern char lit_350_0036F0F0[];
extern char lit_351_0036F0F8[];
extern char lit_352_0036F100[];
extern char *roma_tbl[][4];
extern char *nn_tbl[];

int roma_ck_sub(int mode, char *src);

int hk_roma_ck(int mode);

extern char yn_spell_tbl_2236[][2];

int hk_yn_hardkeyboard_check(void *p);

int kbd_insert(char *d, char *s, int pos, int max);

extern char *D_005E9CB8[];
typedef struct { u8 unk_0x0[BY_GAME(0x15C, 0x160)]; char text[1]; } SkText;
s32 func_005A6EB0(s32 n, char *s);
char *strncpy(char *, const char *, int);
void *memset(void *, int, int);

/* Replaces the last two characters typed with row n of D_005E9CB8 when the last four read as "..Ny" would not: none
   of the three pairs matches the row, the second starts with N and the third does not start with Y. */
#ifdef NON_MATCHING   /* 11 instructions: the spelling pointer and the table offset swap registers, as do two at the end */
/* A romaji spelling and the kana it stands for in each of the three modes. */
typedef struct { char *spell; char *kana[3]; } RomaEntry;
extern RomaEntry D_005E8480[];
extern char D_005F8B60[], D_005F8B68[], D_005F8B70[];
/* The keyboard work as the romaji converter sees it. */
typedef struct {
    u8 unk0[0x30];
    u16 cursor;                     /* 0x30: in the typed text */
    u8 unk32[BY_GAME(0x15C, 0x160) - 0x32];
    u8 text[0x100];                 /* 0x15C: the text being typed */
} SKeyText;
#define SKT ((SKeyText *)D_0023C050)
static inline s32 IsRomaLead(u8 c) {
    return (c >= 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0x100);
}

/* likely: roma_ck_sub (high; the code of mh1-xbox's non-matching roma_ck_sub) */
// src: MH1 hk/hk_nm.c roma_ck_sub
/* Takes the romaji typed just before the cursor (full-width letters in src) and, when it spells a syllable, replaces
   it in the keyboard's text with the mode's kana. A doubled consonant leaves a small tsu (or, mode 2, one byte). */
s32 func_005A6EB0(s32 mode, char *src) {
    char buf[8];
    s32 i;
    s32 len;
    s32 blen;
    s32 j;
    SKeyText *sk;
    s32 n;
    char *d;
    char *a;
    char *e;

    len = strlen(src);
    if (len == 0) {
        return 0;
    }
    d = buf;
    a = src;
    while (*a != 0) {
        if (IsRomaLead(*(u8 *)a)) {
            return 0;
        }
        *d = *a;
        if (*d >= 0x41 && *d < 0x5B) {
            *d = *d + 0x20;
        }
        d++;
        a += 2;
    }
    *d = 0;
    blen = strlen(buf);
    for (i = 0; i < 0xEE; i++) {
        char *t = D_005E8480[i].spell;

        if (strlen(t) == blen && strncmp(buf, t, blen) == 0) {
            *(D_0023C050 + (SKT->cursor - len) + BY_GAME(0x15C, 0x160)) = 0;
            e = D_005E8480[i].kana[mode];
            for (j = 0x7F; (sk = SKT)->cursor < j; j--) {
                sk->text[j] = sk->text[j - 1];
            }
            strcat((char *)SKT->text, e);
            strcat((char *)SKT->text, (char *)&SKT->text[SKT->cursor + 1]);
            if (strncmp(src, src - 2, 2) == 0) {
                switch (mode) {
                case 0:
                    strncpy((char *)&SKT->text[SKT->cursor - len - 2], D_005F8B60, 2);
                    break;
                case 1:
                    strncpy((char *)&SKT->text[SKT->cursor - len - 2], D_005F8B68, 2);
                    break;
                case 2:
                    strncpy((char *)&SKT->text[SKT->cursor - len - 2], D_005F8B70, 1);
                    *(D_0023C050 + (SKT->cursor - len) + BY_GAME(0x15B, 0x15F)) = 0;
                    j = SKT->cursor - len;
                    strcat((char *)&SKT->text[j - 1], (char *)&SKT->text[j]);
                    break;
                }
            }
            n = len - strlen(e);
            sk = SKT;
            sk->cursor = sk->cursor - n;
            return 1;
        }
    }
    return 0;
}
#endif

s32 func_005A71B0(s32 n) {
    char buf[10];
    u16 len;
    s32 pad;
    s32 count;

    memset(buf, 0, 10);
    len = *(u16 *)(D_0023C050 + 0x30);
    pad = 8 - len;
    if (pad < 0) {
        pad = 0;
    }
    count = 8 - pad;
    strncpy(buf + pad, (char *)D_0023C050 + (len - count) + BY_GAME(0x15C, 0x160), count);
    if (func_005A6EB0(n, buf + 2)) {
        return 1;
    }
    if (func_005A6EB0(n, buf + 4)) {
        return 1;
    }
    if (func_005A6EB0(n, buf + 6)) {
        return 1;
    }
    if (buf[4] != 'N' && buf[4] != 'n') {
        return 0;
    }
    if (buf[6] == 'Y' || buf[6] == 'y') {
        return 0;
    }
    strncpy(((SkText *)(D_0023C050 + (*(u16 *)(D_0023C050 + 0x30) - 4)))->text, D_005E9CB8[n], 2);
    return 1;
}

// src: MH1 0x00266A70
int sk_yn_check(void) {
    u8 m = SKB(BY_GAME(0x1D, 0x21));

    if (m >= 8 && m < 0xB) {
        return 1;
    }
    return 0;
}

// src: MH1 0x00266AB0
void sk_set_yn_kigou_f(void) {
    s8 v = 0;
    u8 e;

    if (sk_yn_check() == 1) {
        e = SKB(BY_GAME(0x1E, 0x22));
        switch (e) {
        case 0xB:
        case 3:
            v = 5;
            break;
        }
    }
    SKS8(BY_GAME(0x36, 0x3A)) = v;
}

void sk_yn_kigou_func(u8 *key);

void flfntLocate(f32, int);
void flfntSetSize(int, int);
void font_print(void *, ...);
void font_set_palette(int);
extern char lit_2586[];
extern char lit_2587[];

void kbd_disp_input(f32 x, s16 y);

void sk_set_etc_data(void);
void func_005BE590(void);
void func_005BE610(void);

void func_005A7610(void) {
    if (D_0023C050[0x33] == 0) {
        sk_set_etc_data();
        func_005BE590();
    } else {
        func_005BE610();
        request_bank_twelve_sound_by_event_second_entry_candidate(0);
    }
}

void func_005A5B60();
void func_005A5B70();
void func_005A5CA0();
void func_005A5D40();
void func_005A5D90();
void func_005A6E50();
void func_005A5FC0();
void func_005A6000();
void func_005A6040();
void func_005A60E0();
void func_005A6340();
void func_005A6450();
void func_005A6490();
void func_005A6570();
void func_005A6760();
void func_005A6910();
void func_005A6AF0();
void func_005A6B50();
void func_005A6C60();
void func_005A6D40();
void func_005A5C10();
void func_00553380(void *, void *, int);
void func_00553EA0(u8 *);
void func_005544F0(void);
void func_00555560(u8 *, u8 *);
void request_bank_one_sound_with_optional_position_and_zero_owner_candidate(s32, s32);
void request_bank_twelve_sound_by_event_second_entry_candidate(s32);

#ifdef NON_MATCHING   /* register numbers only (about 69 words off): the original keeps lpSKey in v1 and numbers the range-test temporaries and case constants from a1 */
/* A key of the hard (USB) keyboard was typed: the keys that edit or move go to their own handler (MH1's hk_kbd_input), the
   enter key presses the key under the soft keyboard's cursor, any other key is typed. */
// src: MH1 hk/hk_nm.c hk_kbd_input
void func_005A51C0(void) {
    s32 moved = 0;
    u8 code;
    u8 *c;
    u8 *k;

    SKS8(BY_GAME(0x26, 0x2A)) = 1;
    if (SKS8(BY_GAME(0x30, 0x34)) != 0) {
        sk_skb_kill(1);
        func_005A5B60();
    }
    k = lpSKey;
    code = k[SKO(BY_GAME(0x660, 0x664))];
    if (code < 4 || (code >= 0x41 && code < 0x49) || (code >= 0x53 && code < 0x87) || code >= 0x8C) {
        return;
    }
    switch (code) {
    case 0x3E:
    case 0x49:
    case 0x4B:
    case 0x4E:
        return;
    case 0x28:
        if ((s8)k[SKO(BY_GAME(0x36, 0x3A))] != 0) {
            func_005A7610();
            moved = 1;
        } else if (func_005A66F0() == 1) {
            c = SKP(8);
            if (c[2] == 1) {
                func_00555560(c, lpSKey);
                moved = 1;
            } else if (SKB(BY_GAME(0x1F, 0x23)) == 4) {
                func_00553380(lpSKey + SKO(BY_GAME(0x44, 0x48)), lpSKey + SKO(BY_GAME(0x2A, 0x2E)), c[3]);
            } else {
                kbd_reibun_input_sub(c, lpSKey);
            }
        } else {
            func_005544F0();
        }
        if (moved == 0) {
            if (SKS8(BY_GAME(0x32, 0x36)) != 0) {
                request_bank_one_sound_with_optional_position_and_zero_owner_candidate(0, 0x40);
                return;
            }
            request_bank_twelve_sound_by_event_second_entry_candidate(1);
            return;
        }
        return;
    case 0x29: func_005A5B70(code, 0x29); return;
    case 0x2A: func_005A5CA0(code, 0x2A); return;
    case 0x2C: func_005A5C10(0, 0x2C); return;
    case 0x2F: func_005A5D40(code, 0x2F); return;
    case 0x30: func_005A5D90(code, 0x30); return;
    case 0x35: func_005A6E50(code, 0x35); return;
    case 0x39: ((void (*)(u8, s32))func_005A5DE0)(code, 0x39); return;
    case 0x3A: func_005A5FC0(code, 0x3A); return;
    case 0x3B: func_005A6000(code, 0x3B); return;
    case 0x3C: func_005A6040(code, 0x3C); return;
    case 0x3D: func_005A60E0(code, 0x3D); return;
    case 0x3F: ((void (*)(u8, s32))func_005A6180)(code, 0x3F); return;
    case 0x40: ((void (*)(u8, s32))func_005A6340)(code, 0x40); return;
    case 0x4A: func_005A6450(code, 0x4A); return;
    case 0x4C: func_005A6490(code, 0x4C); return;
    case 0x4D: ((void (*)(u8, s32))func_005A6570)(code, 0x4D); return;
    case 0x4F: ((void (*)(u8, s32))func_005A6760)(code, 0x4F); return;
    case 0x50: ((void (*)(u8, s32))func_005A6910)(code, 0x50); return;
    case 0x51: ((void (*)(u8, s32))func_005A6AF0)(code, 0x51); return;
    case 0x52: ((void (*)(u8, s32))func_005A6A90)(code, 0x52); return;
    case 0x88: ((void (*)(u8, s32))func_005A6B50)(code, 0x88); return;
    case 0x8A: ((void (*)(u8, s32))func_005A6C60)(code, 0x8A); return;
    case 0x8B: ((void (*)(u8, s32))func_005A6D40)(code, 0x8B); return;
    default:
        func_00553EA0(*(u8 **)(k + 8));
        break;
    }
}
#endif
