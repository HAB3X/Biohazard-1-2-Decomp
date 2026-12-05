/* NETWK.BIN: the hardware keyboard.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/hk/f_hk.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */

#include "common.h"
#include "mh1/g_alias.h"
#include "mh1/types.h"
#include "mh1/sk_g.h"
#include "netwk_ver.h"
#define lpSKey D_0023C050

extern u8 *lpSKey;
#define SKB(o) (*(u8 *)(lpSKey + SKO(o)))
#define SKS8(o) (*(s8 *)(lpSKey + SKO(o)))
#define SKU16(o) (*(u16 *)(lpSKey + SKO(o)))
#define SKS16(o) (*(s16 *)(lpSKey + SKO(o)))

void *memset(void *, int, int);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
u32 strlen(const char *);
int strncmp(const char *, const char *, int);
char *strncpy(char *, const char *, int);

int kbd_insert();
void apiask_24_AllKakutei(void *);
void Han2zen(char *, char *);

extern char yn_spell_tbl_2236[][2];

// src: MH1 0x00266250 (the code of MH1's cmd_delete; calls Sjis_CharSizeAt)
void func_005A6DB0(void) {
    char *p;
    char *s;
    int n;
    int pos;

    if (SKB(BY_GAME(0x2F, 0x33)) == 0) {
        s = (char *)lpSKey + SKO(BY_GAME(0x158, 0x160));
        if (SKB(BY_GAME(0x158, 0x160)) != 0) {
            pos = SKU16(BY_GAME(0x2C, 0x30));
            n = 2;
        } else {
            pos = SKU16(BY_GAME(0x2A, 0x2E));
            s = (char *)lpSKey + SKO(BY_GAME(0x44, 0x4C));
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
            SKS8(BY_GAME(0x28, 0x2C)) = 0;
        }
#else
        if (pos < (int)strlen(s)) {
            if (n != 0) {
                p = s + pos;
                *p = 0;
                strcat(p, p + n);
                SKS8(BY_GAME(0x28, 0x2C)) = 0;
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

char *strncat(char *, const char *, int);

// src: MH1 0x00210A30 (the code of cmd_kakutei_all)
void func_005A73C0(void) {
    char buf[0x100];
    int n;

    if (SKB(BY_GAME(0x158, 0x160)) != 0) {
        Han2zen((char *)lpSKey + SKO(BY_GAME(0x158, 0x160)), (char *)lpSKey + SKO(BY_GAME(0x258, 0x260)));
        if (SKB(BY_GAME(0x2F, 0x33)) != 0) {
            apiask_24_AllKakutei(lpSKey + SKO(BY_GAME(0x258, 0x260)));
            SKB(BY_GAME(0x2F, 0x33)) = 0;
#ifdef VERSION_MHG
            if (SKS8(0x30) == 1) {
                SKS8(BY_GAME(0x26, 0x2A)) = 0;
            }
            memset(buf, 0, 0x100);
            strncpy(buf, (char *)lpSKey + SKO(BY_GAME(0x358, 0x360)), 0xFF);
            strncat(buf, (char *)lpSKey + SKO(BY_GAME(0x458, 0x460)), 0xFF);
            strncat(buf, (char *)lpSKey + SKO(BY_GAME(0x558, 0x560)), 0xFF);
#else
            SKS8(BY_GAME(0x26, 0x2A)) = 0;
            memset(buf, 0, 0x100);
            strcpy(buf, (char *)lpSKey + SKO(BY_GAME(0x358, 0x360)));
            strcat(buf, (char *)lpSKey + SKO(BY_GAME(0x458, 0x460)));
            strcat(buf, (char *)lpSKey + SKO(BY_GAME(0x558, 0x560)));
#endif
            Han2zen(buf, (char *)lpSKey + SKO(BY_GAME(0x258, 0x260)));
        }
        n = kbd_insert(lpSKey + SKO(BY_GAME(0x44, 0x4C)), lpSKey + SKO(BY_GAME(0x258, 0x260)), SKU16(BY_GAME(0x2A, 0x2E)), SKU16(BY_GAME(0x3A, 0x3E)));
        memset(lpSKey + SKO(BY_GAME(0x158, 0x160)), 0, 0x100);
        SKU16(BY_GAME(0x2A, 0x2E)) = SKU16(BY_GAME(0x2A, 0x2E)) + n;
        SKS16(BY_GAME(0x2C, 0x30)) = 0;
        SKS8(BY_GAME(0x28, 0x2C)) = 0;
    }
}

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
