/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_aq.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_f.h"
extern u8 *bsw;
void tagoutprintf3();
void tagoutprintf6();
void set_align_data();
void get_tag_in_parameter();
int get_numeric_parameter2();

// src: MH1 0x005FF9C0
s32 tagAct_604(int arg0, s32 arg1) {
    (bsw + bsw[0xE96C])[0xE96D] = 0;
    bsw[0xE96C]++;
    tagoutprintf3(arg1);
    return 0;
}

// src: MH1 0x005FDFE0
s32 tagAct_043(int arg0, s32 arg1) {
    u8 *t;
    u8 *c;
    u8 *d;
    u8 a1;
    u8 v;
    tagoutprintf6(arg1);
    t = bsw;
    if (t[0xD892] != 0) {
        c = t + *(u16 *)(t + 0xD894) * 0x5C;
        a1 = c[0x2531];
        d = c + 0x24E0;
        v = a1 & 0xF;
        if (v != 0xF) {
            v += 1;
            d[0x51] = (a1 & 0xF0) | v;
        }
        set_align_data(d, a1);
    } else {
        a1 = t[0x14];
        v = a1 & 0xF;
        if (v != 0xF) {
            v += 1;
            t[0x14] = (a1 & 0xF0) | v;
        }
    }
    return 0;
}

// src: MH1 0x005FE0A0
s32 tagAct_044(int arg0, s32 arg1) {
    u8 *t;
    u8 *c;
    u8 *d;
    u8 a1;
    u8 v;
    tagoutprintf6(arg1);
    t = bsw;
    if (t[0xD892] != 0) {
        c = t + *(u16 *)(t + 0xD894) * 0x5C;
        a1 = c[0x2531];
        d = c + 0x24E0;
        v = a1 & 0xF;
        if (v != 0) {
            v -= 1;
            d[0x51] = (a1 & 0xF0) | v;
        }
    } else {
        a1 = t[0x14];
        v = a1 & 0xF;
        if (v != 0) {
            v -= 1;
            t[0x14] = (a1 & 0xF0) | v;
        }
    }
    return 0;
}

// src: MH1 0x005FEF00
s32 tagAct_145(s32 arg0) {
    u8 sp10[0x108];
    u16 *p;
    u16 v;
    get_tag_in_parameter(arg0, sp10, 0x100);
    *(u16 *)(bsw + 0x4E8) = get_numeric_parameter2(sp10);
    p = (u16 *)(bsw + 0x4E8);
    v = *(u16 *)(bsw + 0x4E8);
    if (v != 0) {
        if ((v & 0xFFFF) > 0x100) {
            *p = 0x100;
        }
    } else {
        *p = 0x100;
    }
    return 0;
}
void tagoutprintf2();

// src: MH1 0x005FFD90
s32 tagAct_500(int arg0, char *buf) {
    int c;
    if (*(s32 *)(bsw + 4) > 0x7D) {
        tagoutprintf2(bsw + 0xD8E4);
    }
    buf[(*(s32 *)(bsw + 4))++] = 60;
    buf[*(s32 *)(bsw + 4)] = 0;
    return 0;
}

// src: MH1 0x005FFE00
s32 tagAct_501(int arg0, char *buf) {
    int c;
    if (*(s32 *)(bsw + 4) > 0x7D) {
        tagoutprintf2(bsw + 0xD8E4);
    }
    buf[(*(s32 *)(bsw + 4))++] = 62;
    buf[*(s32 *)(bsw + 4)] = 0;
    return 0;
}

// src: MH1 0x005FFE70
s32 tagAct_502(int arg0, char *buf) {
    int c;
    if (*(s32 *)(bsw + 4) > 0x7D) {
        tagoutprintf2(bsw + 0xD8E4);
    }
    buf[(*(s32 *)(bsw + 4))++] = 34;
    buf[*(s32 *)(bsw + 4)] = 0;
    return 0;
}

// src: MH1 0x005FFEE0
s32 tagAct_503(int arg0, char *buf) {
    int c;
    if (*(s32 *)(bsw + 4) > 0x7D) {
        tagoutprintf2(bsw + 0xD8E4);
    }
    buf[(*(s32 *)(bsw + 4))++] = 38;
    buf[*(s32 *)(bsw + 4)] = 0;
    return 0;
}

// src: MH1 0x005FFF50
s32 tagAct_504(int arg0, char *buf) {
    int c;
    if (*(s32 *)(bsw + 4) > 0x7D) {
        tagoutprintf2(bsw + 0xD8E4);
    }
    buf[(*(s32 *)(bsw + 4))++] = 7;
    buf[*(s32 *)(bsw + 4)] = 0;
    return 0;
}
