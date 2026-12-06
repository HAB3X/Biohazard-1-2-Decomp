/* NETWK.BIN: the input method's conversion API and keyboard keys.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/ime/imey.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#define cur_len D_0023C120
#define cur_pos D_0023C124
#define func_mode D_0023C1B0
#define kana_len D_0023C194
#define lpSKey D_0023C050

#include "common.h"
#include "mh1/types.h"
#include "mh1/sk_g.h"
#include "netwk_ver.h"

typedef struct NODE NODE;
typedef struct BS BS;
typedef struct KH KH;

typedef struct PW {
    s16 x00;
    u8 x02;
    u8 x03;
    s32 x04;
    u64 id;         /* 0x08 dictionary word id */
} PW;

extern struct KH {
    u8 flag;
    u8 str[5];
    u8 x06;
    u8 x07;
    PW *pw;
    u16 x0C;
    u16 x0E;
    KH *next;
};

typedef struct CH CH;
extern struct CH {
    s16 len;
    u8 x02;
    u8 x03;
    s32 x04;
    u64 id;
    u16 x10;
    u16 x12;
    CH *next;
};

typedef struct PWM PWM;
extern struct PWM {
    s16 len;
    u8 x02;
    u8 x03;
    u8 x04;
    u8 x05;
    PWM *next;
};

typedef struct KL KL;
extern struct KL {
    BS *bs;
    u16 pri;
    KH *kh;
    KL *next;
};

extern struct BS {
    s16 len;
    u8 x02;
    u8 x03;
    PW *pw;
    u16 x08;
    s16 x0A;
    BS *next;
};

typedef struct HCHAR {
    s32 x00;
    void *ch;       /* 0x04 chmem list */
    BS *bs;         /* 0x08 bsmem list */
    KH *kh;         /* 0x0C candidate list */
    s32 x10;
    s8 x14;
    s8 x15;         /* bunsetu length */
    s8 x16;
    s8 x17;
    s8 x18;
    s8 x19;
    s8 x1A;
    s8 x1B;
} HCHAR;

extern HCHAR hchar[80];
extern int cur_len, cur_pos, func_mode, gun_nkh, sel_job, im_state, learn_on;

extern int kana_len, kana_buf_size;

int bunsetu_len();
void free_hchar();
void khmem_raw();
int kh_count();
int get_kouhostr();
void init_kouho();

typedef struct PAGE PAGE;
extern struct PAGE {
    s32 id;
    s32 dirty;
    PAGE *next;
    u8 data[0x400];
};

extern struct NODE {
    u8 *rec;
    NODE *next;
};

// src: MH1 0x00249D90
int api_khlong(int *a) {
    u8 *p;
    u8 *q;

    if (func_mode != 3) {
        return -1;
    }
    p = (u8 *)a[0];
    q = (u8 *)a[1];
    if (cur_pos + cur_len >= kana_len) {
        return 0;
    }
    save_fst_bslen(cur_pos);
    free_hchar(cur_pos, kana_len, 1);
    cur_len++;
    henkan(cur_pos, kana_len, 1, cur_len);
    init_kouho(0, 1);
    get_kouhostr(p, q);
    return kh_count(hchar[cur_pos].kh);
}

// src: MH1 0x00249E80
int api_khshort(int *a) {
    u8 *p;
    u8 *q;

    if (func_mode != 3) {
        return -1;
    }
    p = (u8 *)a[0];
    q = (u8 *)a[1];
    if (cur_len < 2) {
        return 0;
    }
    save_fst_bslen(cur_pos);
    free_hchar(cur_pos, kana_len, 1);
    cur_len--;
    henkan(cur_pos, kana_len, 1, cur_len);
    init_kouho(0, 1);
    get_kouhostr(p, q);
    return kh_count(hchar[cur_pos].kh);
}

// src: MH1 0x00249F60
int api_backbunsetu(int *a) {
    u8 *p;
    u8 *q;
    int pos;
    int len;

    len = 0;
    if (func_mode != 3) {
        return -1;
    }
    p = (u8 *)a[0];
    q = (u8 *)a[1];
    if (cur_pos == 0) {
        return 0;
    }
    unify_khmem(cur_pos, 0);
    pos = 0;
    while (pos < cur_pos) {
        len = bunsetu_len(pos);
        if (pos + len >= cur_pos) {
            break;
        }
        pos += len;
    }
    cur_pos = pos;
    cur_len = len;
    init_kouho(0, 1);
    get_kouhostr(p, q);
    return kh_count(hchar[cur_pos].kh);
}

// src: MH1 0x0024A060
int api_nextbunsetu(int *a) {
    u8 *p;
    u8 *q;

    if (func_mode != 3) {
        return -1;
    }
    p = (u8 *)a[0];
    q = (u8 *)a[1];
    if (cur_pos + cur_len >= kana_len) {
        return 0;
    }
    unify_khmem(cur_pos, 0);
    cur_pos += cur_len;
    cur_len = bunsetu_len(cur_pos);
    init_kouho(0, 1);
    get_kouhostr(p, q);
    return kh_count(hchar[cur_pos].kh);
}

// src: MH1 0x0024A130
int api_khhenkan(int *a) {
    int mode;
    u8 *p;
    u8 *q;

    if (func_mode != 3) {
        return -1;
    }
    p = (u8 *)a[0];
    q = (u8 *)a[1];
    switch (a[-1]) {
    case 37:
        mode = 2;
        break;
    case 38:
        mode = 1;
        break;
    case 39:
        mode = 3;
        break;
    case 40:
        mode = 4;
        break;
    default:
        mode = 4;
        break;
    }
    khmem_raw(mode);
    if (hchar[cur_pos].kh == 0) {
        return -1;
    }
    init_kouho(0, 1);
    get_kouhostr(p, q);
    return 0;
}

// src: MH1 0x0024A230
int api_none(void) {
    return -1;
}

u8 *func_001D80A0(void);
extern u8 *lpSKey;
#define SKB(o) (*(u8 *)(lpSKey + SKO(o)))

// src: MH1 0x0020DBC0 (the code of kbdExecServer; calls func_001D80A0)
void StageObj_FreeUnkept(void) {
    s8 *f = (s8 *)(lpSKey + SKO(BY_GAME(0x37, 0x3B)));
    u8 *k;

    if (*f == 0) {
        *f = 1;
        SKB(BY_GAME(0x659, 0x661)) = SKB(BY_GAME(0x658, 0x660));
        SKB(BY_GAME(0x65C, 0x664)) = SKB(BY_GAME(0x65B, 0x663));
        SKB(BY_GAME(0x65B, 0x663)) = 0;
        SKB(BY_GAME(0x658, 0x660)) = 0;
        SKB(BY_GAME(0x65A, 0x662)) = 0;
        k = func_001D80A0();
        if (k != 0) {
            SKB(BY_GAME(0x65B, 0x663)) = k[0];
            SKB(BY_GAME(0x658, 0x660)) = k[2];
            if (SKB(BY_GAME(0x658, 0x660)) != 0 && SKB(BY_GAME(0x658, 0x660)) != SKB(BY_GAME(0x659, 0x661))) {
                SKB(BY_GAME(0x65A, 0x662)) = SKB(BY_GAME(0x658, 0x660));
            }
            SKB(BY_GAME(0x65D, 0x665)) = SKB(BY_GAME(0x65B, 0x663)) & ~SKB(BY_GAME(0x65C, 0x664));
        }
    }
}

#define SKP(o) (*(u8 **)(lpSKey + (o)))
void func_00553EA0(u8 *);
u8 func_005A5B30(void);
void func_005BF540(void);

extern u8 *D_0023C050;

void func_005A50F0(u8 *d) {
    d[0] = D_0023C050[BY_GAME(0x65C, 0x660)];
    d[1] = D_0023C050[BY_GAME(0x65D, 0x661)];
    d[2] = D_0023C050[BY_GAME(0x65E, 0x662)];
    d[3] = D_0023C050[BY_GAME(0x65F, 0x663)];
    d[4] = D_0023C050[BY_GAME(0x660, 0x664)];
    d[5] = D_0023C050[BY_GAME(0x661, 0x665)];
}

void func_005A51C0(s32 a);

/* Keeps the last two key bytes (0x664, 0x665) from 0x65C and repeats the key as 0x9E when it changes. */
void func_005A5140(s32 a) {
    u8 *p;

    D_0023C050[BY_GAME(0x665, 0x669)] = D_0023C050[BY_GAME(0x664, 0x668)];
    D_0023C050[BY_GAME(0x664, 0x668)] = D_0023C050[BY_GAME(0x65C, 0x660)];
    p = D_0023C050 + BY_GAME(0x663, 0x667);
    if (*p & 0x80) {
        goto clear;
    }
check:
    if (D_0023C050[BY_GAME(0x664, 0x668)] != 0 && D_0023C050[BY_GAME(0x664, 0x668)] != D_0023C050[BY_GAME(0x665, 0x669)]) {
        D_0023C050[BY_GAME(0x663, 0x667)] = 0x9E;
        func_005A51C0(a);
    }
    return;
clear:
    *p = 0;
    goto check;
}

s32 func_005A5B00(void) {
    return D_0023C050[BY_GAME(0x65F, 0x663)] & 0x44;
}

s32 func_005A5B10(void) {
    return D_0023C050[BY_GAME(0x65F, 0x663)] & 0x22;
}

s32 func_005A5B20(void) {
    return D_0023C050[BY_GAME(0x65F, 0x663)] & 0x11;
}

u8 func_005A5B30(void) {
    return D_0023C050[BY_GAME(0x662, 0x666)];
}

void func_005A5B40(void) {
    D_0023C050[BY_GAME(0x662, 0x666)] ^= 1;
}

void func_005A5B60(void) {
    D_0023C050[BY_GAME(0x662, 0x666)] = 0;
}

void *memset(void *, int, unsigned int);
void request_bank_twelve_sound_by_event_second_entry_candidate(s32);

void func_005A5B70(void) {
    u8 *p = &D_0023C050[0x33];

    if (*p != 0) {
        *p = 0;
        D_0023C050[0x2C] = 0;
        D_0023C050[0x2A] = 0;
        if (*(s8 *)(D_0023C050 + 0x3A) != 0) {
            *(u16 *)(D_0023C050 + 0x30) = 0;
            D_0023C050[BY_GAME(0x15C, 0x160)] = 0;
        }
    } else if (D_0023C050[BY_GAME(0x15C, 0x160)] != 0) {
        D_0023C050[0x2C] = 0;
        *(u16 *)(D_0023C050 + 0x30) = 0;
        memset(D_0023C050 + BY_GAME(0x15C, 0x160), 0, 4);
    } else {
        *(s8 *)(D_0023C050 + 0x36) = -1;
    }
    request_bank_twelve_sound_by_event_second_entry_candidate(2);
}

void func_005BE590(void);
s32 func_005A5B10(void);
void func_005BEBA0(void);
void func_005BED10(void);

void func_005A5C10(s32 which) {
    if (D_0023C050[0x33] == 0) {
        if (D_0023C050[0x15C] == 0) {
            if (which == 0) {
                func_00553EA0(*(u8 **)(D_0023C050 + 8));
                request_bank_twelve_sound_by_event_second_entry_candidate(1);
            }
        } else {
            func_005BE590();
        }
    } else {
        request_bank_twelve_sound_by_event_second_entry_candidate(0);
        if (func_005A5B10() != 0) {
            func_005BEBA0();
        } else {
            func_005BED10();
        }
    }
}

s32 func_005A5B20(void);
void func_00554360(s32);
int backspace_all(char *, int);

void func_005A5CA0(void) {
    u16 *n;
    char *buf;

    if (D_0023C050[0x33] != 0 || func_005A5B20() == 0) {
        func_00554360(1);
        return;
    }
    buf = (char *)D_0023C050 + BY_GAME(0x15C, 0x160);
    if (*(u8 *)buf != 0) {
        n = (u16 *)(D_0023C050 + 0x30);
        *n = *n - backspace_all(buf, *n);
    } else {
        n = (u16 *)(D_0023C050 + 0x2E);
        *n = *n - backspace_all((char *)D_0023C050 + BY_GAME(0x48, 0x4C), *n);
    }
    request_bank_twelve_sound_by_event_second_entry_candidate(1);
}

// src: MH1 0x00265000 (the code of hk_key_dakuten; calls func_00553EA0, func_005A5B30, func_005BF540)
void func_005A5D40(void) {
    if (SKB(BY_GAME(0x2F, 0x33)) == 0) {
        if (func_005A5B30()) {
            func_005BF540();
            return;
        }
        func_00553EA0(SKP(8));
    }
}

void func_005BF5D0(void);

// src: MH1 0x00265000 (the code of hk_key_dakuten; calls func_00553EA0, func_005A5B30, func_005BF5D0)
void func_005A5D90(void) {
    if (SKB(BY_GAME(0x2F, 0x33)) == 0) {
        if (func_005A5B30()) {
            func_005BF5D0();
            return;
        }
        func_00553EA0(SKP(8));
    }
}

void func_00554530(s32);

void func_005A5FC0(void) {
    if (D_0023C050[0x33] == 0) {
        func_00554530(0);
    } else {
        request_bank_twelve_sound_by_event_second_entry_candidate(5);
    }
}

void func_005A6000(void) {
    if (D_0023C050[0x33] == 0) {
        func_00554530(1);
    } else {
        request_bank_twelve_sound_by_event_second_entry_candidate(5);
    }
}

void func_005A6DB0(void);
void delete_all(void *, u16);

s32 palette_ng_sub(s32, u8 *, u8 *);
void func_00555E50(void);
void sk_disp_palette_set(void);
void sk_palette_cursor_set(void);
void sk_set_etc_data(void);
void sk_set_yn_kigou_f(void);

void func_005A6040(void) {
    s32 se = 5;

    if (D_0023C050[0x33] == 0 && *(s32 *)(*(u8 **)(D_0023C050 + 0x10) + 0x20) != 0) {
        if (palette_ng_sub(4, D_0023C050 + 0x23, D_0023C050 + 0x22) == 0) {
            func_00555E50();
            sk_disp_palette_set();
            sk_palette_cursor_set();
            sk_set_etc_data();
            sk_set_yn_kigou_f();
            se = 1;
        } else {
            D_0023C050[0x39] = 0;
        }
    }
    request_bank_twelve_sound_by_event_second_entry_candidate(se);
}

void func_005A73C0(void);

void func_005A60E0(void) {
    s32 se = 5;

    if (D_0023C050[0x33] == 0 && *(s32 *)(*(u8 **)(D_0023C050 + 0x10) + 0x28) != 0) {
        if (palette_ng_sub(se, D_0023C050 + 0x23, D_0023C050 + 0x22) == 0) {
            func_005A73C0();
            D_0023C050[0x39] = 0;
            sk_disp_palette_set();
            sk_palette_cursor_set();
            sk_set_etc_data();
            sk_set_yn_kigou_f();
            se = 1;
        } else {
            D_0023C050[0x39] = 0;
        }
    }
    request_bank_twelve_sound_by_event_second_entry_candidate(se);
}

/* If the keyboard is not busy and has a pending halfword at 0x2E while 0x15C is set, drops it and plays sound 1;
   else 5. */
void func_005A6450(void) {
    u8 *w = D_0023C050;
    s32 n = 5;

    if (w[0x33] == 0 && w[0x15C] != 0) {
        u16 *p = (u16 *)(w + 0x2E);

        if (*p != 0) {
            *p = 0;
            n = 1;
            D_0023C050[0x2C] = 0;
        }
    }
    request_bank_twelve_sound_by_event_second_entry_candidate(n);
}

void func_005A6490(void) {
    s32 se = 5;

    if (D_0023C050[0x33] == 0) {
        se = 1;
        if (func_005A5B20() == 0) {
            func_005A6DB0();
        } else if (D_0023C050[BY_GAME(0x15C, 0x160)] != 0) {
            delete_all(D_0023C050 + BY_GAME(0x15C, 0x160), *(u16 *)(D_0023C050 + 0x30));
        } else {
            delete_all(D_0023C050 + BY_GAME(0x48, 0x4C), *(u16 *)(D_0023C050 + 0x2E));
        }
    }
    request_bank_twelve_sound_by_event_second_entry_candidate(se);
}
