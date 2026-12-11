/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z68.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_f.h"
extern u8 * bsw;


// src: MH1 0x005FDF20
s32 tagAct_028(int arg0, int arg1) {
    tagoutprintf3(arg1);
    F(s8, bsw, 0x17E) = 1;
    return 0;
}


// src: MH1 0x005FDF50
s32 tagAct_029(int arg0, int arg1) {
    tagoutprintf3(arg1);
    F(s8, bsw, 0x17E) = 0;
    return 0;
}


// src: MH1 0x005FDF80
s32 tagAct_038(int arg0, int arg1) {
    tagoutprintf3(arg1);
    F(s8, bsw, 0x17D) = 1;
    return 0;
}


// src: MH1 0x005FDFB0
s32 tagAct_039(int arg0, int arg1) {
    tagoutprintf3(arg1);
    F(s8, bsw, 0x17D) = 0;
    return 0;
}


extern u8 *D_0023C08C;
extern u8 *D_0023C094;
extern u8 *D_0023C050;
void func_0058D430(void);

// Moves the cursor at D_0023C094[2] up or down from the pad state, clamps it to 1..arg0, and calls func_0058D430 when it changed.
void func_0056CB70(u8 arg0);
#ifdef NON_MATCHING   /* 1 extra instruction and different registers: the second range test (a1 > 0 && a1 < 8) uses a nop delay slot and a separate compare register instead of slti into at; the pad base, cursor pointer and flag land in other registers */
void func_0056CB70(u8 arg0) {
    u8 flag;
    int key;
    u8 old;
    u16 pad;
    u8 *cur;
    u8 *p;
    u8 *base;

    base = D_0023C08C;
    p = D_0023C094;
    pad = *(u16 *)(base + 0x4F8A4);
    cur = p + 2;
    old = p[2];


    if ((pad & 4) || (pad & 1) || ((flag = base[0x4F8AA]) && base[0x4F8A9] >= 8 && base[0x4F8A9] < 16) || (key = D_0023C050[0x65C]) == 0x50 || key == 0x52) {
        (*cur)--;
    } else if ((pad & 8) || (pad & 2) || (flag && base[0x4F8A9] > 0 && base[0x4F8A9] < 8) || key == 0x4F || key == 0x51) {
        (*cur)++;
    }
    cur = D_0023C094 + 2;
    if (*cur <= 0) {
        *cur = 1;
    } else if (arg0 < *cur) {
        *cur = arg0;
    }
    if (old != D_0023C094[2]) {
        func_0058D430();
    }
}
#endif

typedef struct ListName {
    char name[0xD];
    char text[0xF7];
} ListName;

typedef struct ListState {
    s32 state;
    u8 _pad04[0x100];
} ListState;

extern ListName D_0068BA70[];
extern ListState D_0068BB70[];
extern u8 D_005E3EA0[];
void parse_list_entry_fields(u8 n, u8 *src);
#ifdef NON_MATCHING   /* 23 of 92 words differ, all in the first 12: the setup order of the two table addresses and the offset, and which registers hold them; the loops and the state switch match */
void parse_list_entry_fields(u8 n, u8 *src) {
    int i = 0;
    int off = n * 0x104;
    ListName *e = (ListName *)((u8 *)D_0068BA70 + off);
    ListState *st = (ListState *)((u8 *)D_0068BB70 + off);
    int j;
    u8 c;

    st->state = 0;
    while (i < 0xC) {
        c = src[i];
        if (c == ',') {
            break;
        }
        if (c == 0) {
            return;
        }
        e->name[i] = c;
        i++;
    }
    if (src[i] != ',') {
        while (i < 0x100) {
            c = src[i];
            if (c == ',') {
                break;
            }
            if (c == 0) {
                return;
            }
            i++;
        }
    }
    i++;
    j = 0;
    while (i < 0x100 && j < 0xF4) {
        c = src[i];
        if (D_005E3EA0[c] & 1) {
            e->text[j] = c;
            e->text[j + 1] = src[i + 1];
            i += 2;
            j += 2;
        } else if (c == 0) {
            return;
        } else if (c == ',') {
            break;
        } else {
            e->text[j] = c;
            i++;
            j++;
        }
    }
    i++;
    c = src[i];
    if (c == '0') {
        st->state = 3;
    } else if (c == '1') {
        st->state = 1;
    } else if (c == '2') {
        st->state = 2;
    } else {
        st->state = 0;
    }
}
#endif
