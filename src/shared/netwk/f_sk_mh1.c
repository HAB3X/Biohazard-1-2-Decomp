/* NETWK.BIN: the software keyboard's checks and set-up.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/sk/f_sk.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#define lpSKey D_0023C050

#include "common.h"
#include "mh1/types.h"
#include "mh1/g_alias.h"
#include "mh1/sk_g.h"
#include "netwk_ver.h"
extern u8 *lpSKey;
#define SKB(o) (*(u8 *)(lpSKey + SKO(o)))
#define SKS32(o) (*(s32 *)(lpSKey + SKO(o)))
void sk_set_etc_data();
extern u8 palette_set_tbl[];
extern s8 han_zen_tbl_671[];
int palette_ng_sub(int, u8 *, u8 *);
extern u8 board_tbl[][0x14];
s8 sk_daisyo_check(u8);
extern s8 daisyo_tbl_1423[];

void sk_reibun_input(void);

// src: MH1 0x00260AF0
void kbd_reibun_input_sub(int a, int b, void *c) {
    u8 v = SKB(BY_GAME(0x25, 0x29));

    if (v != palette_set_tbl[0xB]) {
        sk_set_etc_data(v);
        sk_reibun_input();
    }
}

// src: MH1 0x00260B30
/* static: func_005542C0 relies on knowing which registers this leaves alone */
static s8 sk_zen_han_check(u8 a) {
    int t = han_zen_tbl_671[a];
    s8 u = t;

    if (t >= 0 && !(SKS32(BY_GAME(0x20, 0x24)) & (1 << u))) {
        return t;
    }
    return -1;
}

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
        cur = SKB(BY_GAME(0x1E, 0x22));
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
        if (sk_daisyo_check(cur) >= 0 && !(SKB(BY_GAME(0x1E, 0x22)) & 8)) {
            return 0;
        }
        break;
    case 9:
        if (sk_daisyo_check(cur) >= 0 && (SKB(BY_GAME(0x1E, 0x22)) & 8)) {
            return 0;
        }
        break;
    }
    return 1;
}

extern u8 *D_0023C050;
void func_005A73C0(void);

#ifdef VERSION_F2
void func_001B6F00(s32);
void func_005544F0(void) {
    u8 *w = D_0023C050;
    s32 *wait;

    if (w[0x160] != 0) {
        func_005A73C0();
        func_001B6F00(1);
        return;
    }
    wait = (s32 *)(w + 0x48);
    if (*wait != 0) {
        if (*wait < 0) {
            *wait = 0;
        } else {
            func_001B6F00(5);
            return;
        }
    }
    D_0023C050[0x36] = 1;
    func_001B6F00(1);
}
#else
void func_005544F0(void) {
    u8 *w = D_0023C050;

    if (w[0x15C] != 0) {
        func_005A73C0();
    } else {
        w[0x36] = 1;
    }
}
#endif

void sk_disp_palette_set();
void sk_palette_cursor_set();
void sk_set_yn_kigou_f();
void func_001B6F00(s32);
/* Switches the soft keyboard to the other half/full width palette, keeping the cursor; sounds 5 if there is none. */
void func_005542C0(void) {
    s32 se = 5;
    s8 pal = sk_zen_han_check(D_0023C050[0x22]);

    if (pal >= 0) {
        u8 x = D_0023C050[0x28];
        u8 y = D_0023C050[0x29];

        D_0023C050[0x22] = pal;
        sk_disp_palette_set();
        sk_palette_cursor_set();
        func_005A73C0();
        sk_set_etc_data();
        sk_set_yn_kigou_f();
        D_0023C050[0x28] = x;
        D_0023C050[0x29] = y;
        se = 1;
    }
    func_001B6F00(se);
}

// src: MH1 0x00262490
s8 sk_daisyo_check(u8 a) {
    int t = daisyo_tbl_1423[a];
    s8 u = t;

    if (t >= 0 && !(SKS32(BY_GAME(0x20, 0x24)) & (1 << u))) {
        return t;
    }
    return -1;
}

// src: MH1 0x00262620
void sk_board_ptr_replace(void) {
    u8 m = SKB(BY_GAME(0x1D, 0x21));
    u8 e;

    switch (m) {
    case 7:
        *(u8 **)lpSKey = board_tbl[0] + 0x154;
        break;
    case 8:
    case 9:
    case 10:
        e = SKB(BY_GAME(0x1E, 0x22));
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
            SKB(BY_GAME(0x1E, 0x22)) = 0xB;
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
        *(u8 **)lpSKey = board_tbl[SKB(BY_GAME(0x1E, 0x22))];
        break;
    }
    if (SKB(BY_GAME(0x1F, 0x23)) == 4 && (SKB(BY_GAME(0x35, 0x39)) & 0xF)) {
        *(u8 **)lpSKey = board_tbl[0];
    }
}

int func_00553370(void *, void *);

// src: MH1 0x0020C070 (the code of kbd_free_set; calls func_00553370, func_005A73C0)
void func_00555E50(void) {
    func_005A73C0();
    if (func_00553370(lpSKey + SKO(BY_GAME(0x44, 0x4C)), lpSKey + SKO(BY_GAME(0x2A, 0x2E))) < 0) {
        SKB(BY_GAME(0x35, 0x39)) |= 0xF;
    }
}
