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

#ifdef NON_MATCHING   /* about 80 words off: the original keeps the switch value (andi v1) apart from the default value (andi t2); MH1 keeps this function as raw bytes too */
/* The software keyboard's palette check (MH1 keeps this one as raw bytes): palette pal may be entered when the
   allowed-palettes word (lpSKey + 0x24) has its bit and the bits of the palettes tied to it (pal | 8, pal + 5,
   pal + 13, or the same one); *f gets pal and *e the first palette in the chain that is not allowed. */
int palette_ng_sub(int pal, u8 *f, u8 *e) {
    u8 dummy;
    u8 a;
    u8 b;
    u8 c;
    u8 d;
    s32 mask;

    if (f == 0) {
        f = &dummy;
    } else if ((u8)pal == *f) {
        return 0;
    }
    if (e == 0) {
        e = &dummy;
    }
    c = pal;
    switch ((u8)pal) {
    case 0:
        d = b = c = (u8)pal;
        a = (u8)pal | 8;
        break;
    case 1:
        a = (u8)pal | 8;
        d = b = (u8)pal + 5;
        c = (u8)pal + 13;
        break;
    case 2:
        b = (u8)pal + 5;
        d = 0x10;
        a = (u8)pal | 8;
        c = (u8)pal + 13;
        break;
    case 3:
        a = c = (u8)pal;
        d = b = (u8)pal + 8;
        break;
    case 4:
        if (*(s32 *)(*(u8 **)(lpSKey + 0x10) + 0x20) == 0) {
            return 1;
        }
        goto plain;
    case 5:
        if (*(s32 *)(*(u8 **)(lpSKey + 0x10) + 0x28) == 0) {
            return 1;
        }
    plain:
        c = pal;
    default:
        a = d = b = c;
        break;
    }
    mask = *(s32 *)(lpSKey + 0x24);
    if (!(mask & (1 << (u8)pal))) {
        *f = pal;
        *e = pal;
        return 0;
    }
    if (!(mask & (1 << a))) {
        *f = pal;
        *e = a;
        return 0;
    }
    if (!(mask & (1 << b))) {
        *f = pal;
        *e = b;
        return 0;
    }
    if (!(mask & (1 << c))) {
        *f = pal;
        *e = c;
        return 0;
    }
    if (!(mask & (1 << d))) {
        *f = pal;
        *e = d;
        return 0;
    }
    return 1;
}
#endif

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
void request_bank_twelve_sound_by_event_second_entry_candidate(s32);
void func_005544F0(void) {
    u8 *w = D_0023C050;
    s32 *wait;

    if (w[0x160] != 0) {
        func_005A73C0();
        request_bank_twelve_sound_by_event_second_entry_candidate(1);
        return;
    }
    wait = (s32 *)(w + 0x48);
    if (*wait != 0) {
        if (*wait < 0) {
            *wait = 0;
        } else {
            request_bank_twelve_sound_by_event_second_entry_candidate(5);
            return;
        }
    }
    D_0023C050[0x36] = 1;
    request_bank_twelve_sound_by_event_second_entry_candidate(1);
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
void request_bank_twelve_sound_by_event_second_entry_candidate(s32);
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
    request_bank_twelve_sound_by_event_second_entry_candidate(se);
}

void request_bank_twelve_sound_by_event_second_entry_candidate(s32);
s32 Sjis_PrevCharSize(u8 *, s32);
void func_00553790(s32, s32);
char *strcat(char *, const char *);
/* The keyboard's delete-back key: while converting, cancels the conversion; else removes the character before the
   cursor, of the romaji being typed or of the text. With both empty, closes the keyboard unless in mode 12 or 13. */
// src: MH1 sk/sk_nm.c sk_backspace
/* match: -O4 for this function (the second branch keeps lpSKey's buffer in the original's registers); n is an int and
   Sjis_PrevCharSize takes an int, so the call and the sum use n unmasked. */
#pragma push
#pragma optimization_level 4
void func_00554360(void) {
    s32 n;
    s32 len;
    u8 *s;
    u8 *t;

    if (SKB(BY_GAME(0x1D, 0x21)) != 0xC && SKB(BY_GAME(0x1D, 0x21)) != 0xD && SKB(BY_GAME(0x158, 0x160)) == 0
        && SKB(BY_GAME(0x44, 0x4C)) == 0) {
        SKB(BY_GAME(0x32, 0x36)) = 1;
        request_bank_twelve_sound_by_event_second_entry_candidate(2);
        return;
    }
    if (SKB(BY_GAME(0x2F, 0x33)) == 0) {
        s = lpSKey + SKO(BY_GAME(0x158, 0x160));
        if (SKB(BY_GAME(0x158, 0x160)) != 0) {
            n = *(u16 *)(lpSKey + SKO(BY_GAME(0x2C, 0x30)));
            if (n != 0) {
                t = s + n;
                t[-2] = 0;
                strcat((char *)s, (char *)t);
                *(u16 *)(lpSKey + SKO(BY_GAME(0x2C, 0x30))) -= 2;
                if (*(u16 *)(lpSKey + SKO(BY_GAME(0x2C, 0x30))) == 0) {
                    func_00553790(0, 0);
                }
                goto done;
            }
        } else {
            n = *(u16 *)(lpSKey + SKO(BY_GAME(0x2A, 0x2E)));
            s = lpSKey + SKO(BY_GAME(0x44, 0x4C));
            if (n != 0) {
                len = Sjis_PrevCharSize(s, n);
                t = s + n;
                t[-len] = 0;
                strcat((char *)s, (char *)t);
                *(u16 *)(lpSKey + SKO(BY_GAME(0x2A, 0x2E))) = *(u16 *)(lpSKey + SKO(BY_GAME(0x2A, 0x2E))) - len;
                if (*(u16 *)(lpSKey + SKO(BY_GAME(0x2A, 0x2E))) == 0) {
                    func_00553790(0, 0);
                }
            done:
                SKB(BY_GAME(0x28, 0x2C)) = 0;
                request_bank_twelve_sound_by_event_second_entry_candidate(0);
            }
        }
    } else {
        SKB(BY_GAME(0x2F, 0x33)) = 0;
        SKB(BY_GAME(0x28, 0x2C)) = 0;
        SKB(BY_GAME(0x26, 0x2A)) = 0;
        if (*(s8 *)(lpSKey + SKO(BY_GAME(0x36, 0x3A))) != 0) {
            *(u16 *)(lpSKey + SKO(BY_GAME(0x2C, 0x30))) = 0;
            SKB(BY_GAME(0x158, 0x160)) = 0;
        }
        request_bank_twelve_sound_by_event_second_entry_candidate(0);
    }
}
#pragma pop

s32 palette_ng_sub(s32, u8 *, u8 *);
void func_00555E50(void);
void sk_disp_palette_set(void);
void sk_palette_cursor_set(void);
void sk_set_etc_data(void);
void sk_set_yn_kigou_f(void);
void func_005BE590(void);
void func_00553790(s32, s32);

/* Steps the keyboard's palette board forward or back (of four) to the next allowed one; sounds 5 if none is. */
// src: MH1 sk/sk_nm.c sk_pltchange
void func_00554530(s32 back) {
    s32 tries = 0;
    s32 ok = 0;
    u8 e;
    s8 p;
    u8 f;

    f = SKB(BY_GAME(0x1F, 0x23));
    p = f;
    e = SKB(BY_GAME(0x1E, 0x22));

    while (tries < 4) {
        if (back != 0) {
            p--;
        } else {
            p++;
        }
        p = (p + 4) % 4;
        if (palette_ng_sub((u8)p, &SKB(BY_GAME(0x1F, 0x23)), &SKB(BY_GAME(0x1E, 0x22))) == 0) {
            ok = 1;
            break;
        }
        tries++;
    }
    if (ok == 0) {
        SKB(BY_GAME(0x1E, 0x22)) = e;
        SKB(BY_GAME(0x1F, 0x23)) = f;
        request_bank_twelve_sound_by_event_second_entry_candidate(5);
    } else {
        SKB(BY_GAME(0x35, 0x39)) = 0;
        request_bank_twelve_sound_by_event_second_entry_candidate(1);
    }
    if (SKB(BY_GAME(0x1E, 0x22)) == 4) {
        func_00555E50();
    }
    sk_disp_palette_set();
    sk_palette_cursor_set();
    sk_set_etc_data();
    sk_set_yn_kigou_f();
    if (*(s8 *)(lpSKey + SKO(BY_GAME(0x36, 0x3A))) != 0) {
        func_005BE590();
        func_00553790(0, 0);
    }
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
