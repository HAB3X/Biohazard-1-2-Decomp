// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/startcode.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/cri/mpv.h"
#include "dw4/cri/mpvbits.h"

extern short mpvsc_mbaddr_incr_vlc[];


/* macroblock_address_increment codes: (length | code << 8) per increment */
// src: DW4 src/cri/startcode.c MPV_CheckDelim
int MPV_CheckDelim(const unsigned char *p) {
    unsigned int code = p[0];
    int type;
    code <<= 8;
    code |= p[1];
    code <<= 8;
    code |= p[2];
    code <<= 8;
    code |= p[3];
    if (code == 0x100) {
        type = 4;
    } else if (code == 0x101) {
        type = 3;
    } else if (code - 0x102 < 0xAE) {
        type = 1;
    } else if (code == 0x1B2) {
        type = 32;
    } else if (code == 0x1B3) {
        type = 64;
    } else if (code == 0x1B5) {
        type = 16;
    } else if (code == 0x1B7) {
        type = 128;
    } else if (code == 0x1B8) {
        type = 8;
    } else {
        type = 0;
    }
    return type;
}


// src: DW4 src/cri/startcode.c MPV_BsearchDelim
char *MPV_BsearchDelim(char *end, int len, int mask) {
    char c;
    unsigned int state = 0;
    char *p = end;
    char *start = end - len;
    while (start < p) {
        p--;
        c = *p;
        switch (state) {
        case 0:
            state = 1;
            break;
        case 1:
            if (c == 1)
                state = 2;
            break;
        case 2:
            if (c == 0)
                state = 3;
            else if (c != 1)
                state = 1;
            break;
        case 3:
            if (c == 0) {
                if (mask & MPV_CheckDelim((const unsigned char *)p))
                    return p;
                state = 0;
            } else
                state = c != 1 ? 1 : 2;
            break;
        }
    }
    return 0;
}


// src: DW4 src/cri/startcode.c MPV_SearchDelim
char *MPV_SearchDelim(char *buf, int len, int mask) {
    char *p = buf;
    char *end = buf + len;
    unsigned int state = 0;
    char c;
    char *hit;
    while (p < end) {
        c = *p++;
        switch (state) {
        case 0:
            if (c == 0)
                state = 1;
            break;
        case 1:
            state = c != 0 ? 0 : 2;
            break;
        case 2:
            if (c == 1)
                state = 3;
            else if (c != 0)
                state = 0;
            break;
        case 3:
            hit = p - 4;
            if (mask & MPV_CheckDelim((const unsigned char *)hit))
                return hit;
            state = 0;
            break;
        }
    }
    return 0;
}


// src: DW4 src/cri/startcode.c MPV_CopyStm
char *MPV_CopyStm(char *dst, char *src, int len, int mask) {
    char *p = src;
    char *end = src + len;
    unsigned int state = 0;
    char c;
    while (p < end) {
        c = *p++;
        *dst++ = c;
        switch (state) {
        case 0:
            if (c == 0)
                state = 1;
            break;
        case 1:
            state = c != 0 ? 0 : 2;
            break;
        case 2:
            if (c == 1)
                state = 3;
            else if (c != 0)
                state = 0;
            break;
        case 3:
            if (mask & MPV_CheckDelim((const unsigned char *)(p - 4)))
                return p;
            state = 0;
            break;
        }
    }
    return p;
}


/* Whether the B picture whose first slice is at buf (nbyte bytes, nmb macroblocks) codes nothing: one slice
 * whose first and last macroblocks are skipped-style interpolated blocks with no coded data. */
// src: DW4 src/cri/startcode.c MPV_IsEmptyBpic
int MPV_IsEmptyBpic(unsigned char *buf, int nbyte, int nmb) {
    int bit;
    char *rp;
    unsigned int cur, nxt;
    int cnt;
    unsigned int val;
    int code;
    int len;
    int pos;
    char *q;

    BITS_INIT(buf, cur, nxt, bit, rp);
    BITS_GET32(val, cur, nxt, bit, rp);
    if (val != 0x101) {
        return 0;
    }
    BITS_GET(val, 5, cur, nxt, bit, rp);
    BITS_GET1(val, cur, nxt, bit, rp);
    if (val != 0) {
        return 0;
    }
    BITS_GET1(val, cur, nxt, bit, rp);
    if (val == 0) {
        return 0;
    }
    BITS_PEEK(val, 6, cur, nxt, bit);
    switch (val) {
    case 0x16:
    case 0x17:
        BITS_SKIP(5, cur, nxt, bit, rp);
        break;
    case 0x0B:
        BITS_SKIP(6, cur, nxt, bit, rp);
        break;
    default:
        return 0;
    }
    cnt = nmb - 1;
    for (;;) {
        BITS_PEEK(val, 11, cur, nxt, bit);
        if (val != 8) {
            break;
        }
        BITS_SKIP(11, cur, nxt, bit, rp);
        cnt -= 33;
        if (cnt <= 33) {
            break;
        }
    }
    if (cnt <= 0 || cnt > 33) {
        return 0;
    }
    code = mpvsc_mbaddr_incr_vlc[cnt];
    len = code & 0xFF;
    BITS_GET(val, len, cur, nxt, bit, rp);
    if (val != code >> 8) {
        return 0;
    }
    BITS_PEEK(val, 6, cur, nxt, bit);
    switch (val) {
    case 0x16:
    case 0x17:
        BITS_SKIP(5, cur, nxt, bit, rp);
        break;
    case 0x0B:
        BITS_SKIP(6, cur, nxt, bit, rp);
        break;
    default:
        return 0;
    }
    q = rp;
    q += (bit + 7) >> 3;
    q -= 8;
    pos = q - (char *)buf;
    if (pos > nbyte) {
        return 0;
    }
    return 1;
}

int MPV_IsEmptyPpic(unsigned char *buf, int nbyte, int nmb);
