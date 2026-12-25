// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > startcode.c */
/* CRI MPEG video decoder (MPV): searching for start codes, and B pictures that change nothing.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/startcode.c.
   Words used here: a marker is the 4 bytes that start each header of a movie: 0, 0, 1 and one byte for its kind; a
   header is the short description in front of each part of a movie (the whole movie, a group of pictures, one picture);
   user data is the movie maker's own data, stored between the headers.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mpv.h"
#include "cri/mpvbits.h"

/* The code of every macroblock_address_increment: its length, and the code from bit 8 on. */
extern short mpvsc_mbaddr_incr_vlc[];

/* Says what kind of marker stands at a place in movie picture data. Out: a code for a picture header (4), picture data
   (1, or 3 for its first strip), user data (32), the main header (64), an extension (16), the end marker (128) or a
   group of pictures (8); 0 for anything else. Runs while a movie plays, each time the decoder looks for the next
   header in the picture data.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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
    /* The kind byte: 0x00 a picture header, 0x01 the first strip of picture data, 0x02 to 0xAF the other strips,
       0xB2 user data, 0xB3 the main header, 0xB5 an extension, 0xB7 the end marker, 0xB8 a group of pictures. */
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

/* Searches backwards through movie data for the nearest marker of a wanted kind. A marker is the bytes 0, 0, 1 and a
   kind byte; going backwards they are met in the order 1, 0, 0. In: `end`, where to start (just past the data); `len`,
   how far back to look; `mask`, the kinds wanted. Runs while a movie plays, when the movie decoder steps back to an
   earlier marker (sfmpv_BsearchDelim). Out: where the marker starts, or 0 when there is none.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/startcode.c MPV_BsearchDelim
char *MPV_BsearchDelim(char *end, int len, int mask) {
    char c;
    unsigned int state = 0;
    char *p = end;
    char *start = end - len;
    while (start < p) {
        p--;
        c = *p;
        /* A four-step watch on the bytes passed: after any byte, a 1, a 0, and a second 0. A full match of a wanted
           kind ends the search; anything else starts the watch again at the right step. */
        switch (state) {
        case 0:
            state = 1;
            break;
        case 1:
            if (c == 1) {
                state = 2;
            }
            break;
        case 2:
            if (c == 0) {
                state = 3;
            } else if (c != 1) {
                state = 1;
            }
            break;
        case 3:
            if (c == 0) {
                if (mask & MPV_CheckDelim((const unsigned char *)p)) {
                    return p;
                }
                state = 0;
            } else {
                state = c != 1 ? 1 : 2;
            }
            break;
        }
    }
    return 0;
}

/* Searches forwards through movie data for the next marker of a wanted kind. A marker is the bytes 0, 0, 1 and a kind
   byte. Runs while a movie plays, each time the decoder looks for the next header. In: `buf`, `len`, the data; `mask`,
   the kinds wanted. Out: where the marker starts, or 0 when there is none.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/startcode.c MPV_SearchDelim
char *MPV_SearchDelim(char *buf, int len, int mask) {
    char *p = buf;
    char *end = buf + len;
    unsigned int state = 0;
    char c;
    char *hit;
    while (p < end) {
        c = *p++;
        /* A four-step watch on the bytes passed: a 0, a second 0 (more zeros keep the watch here), a 1, and the kind
           byte. A match of a wanted kind ends the search; anything else starts the watch again. */
        switch (state) {
        case 0:
            if (c == 0) {
                state = 1;
            }
            break;
        case 1:
            state = c != 0 ? 0 : 2;
            break;
        case 2:
            if (c == 1) {
                state = 3;
            } else if (c != 0) {
                state = 0;
            }
            break;
        case 3:
            hit = p - 4;
            if (mask & MPV_CheckDelim((const unsigned char *)hit)) {
                return hit;
            }
            state = 0;
            break;
        }
    }
    return 0;
}

/* Copies movie data, stopping just after the first marker of a wanted kind. In: `dst`; `src`, `len`, the data; `mask`,
   the kinds wanted. Nothing in the game calls it. Out: the place in the source just after what was copied (the end
   when no marker was met).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/startcode.c MPV_CopyStm
char *MPV_CopyStm(char *dst, char *src, int len, int mask) {
    char *p = src;
    char *end = src + len;
    unsigned int state = 0;
    char c;
    while (p < end) {
        c = *p++;
        *dst++ = c;
        /* The same four-step watch for a marker as MPV_SearchDelim, kept while copying. */
        switch (state) {
        case 0:
            if (c == 0) {
                state = 1;
            }
            break;
        case 1:
            state = c != 0 ? 0 : 2;
            break;
        case 2:
            if (c == 1) {
                state = 3;
            } else if (c != 0) {
                state = 0;
            }
            break;
        case 3:
            if (mask & MPV_CheckDelim((const unsigned char *)(p - 4))) {
                return p;
            }
            state = 0;
            break;
        }
    }
    return p;
}

/* Says whether a B picture (one built from the pictures before and after it) is "empty": every block simply copied,
   nothing changed. Movie makers pad with such pictures, and a player can skip decoding them. In: `buf`, `nbyte`, the
   picture's data; `nmb`, how many blocks the picture has. Runs while a movie plays, as the movie decoder decides
   which pictures to skip (sfmpv_IsEmptyBpic). Out: 1 when empty, 0 when not.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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

    /* Step 1. The data must start with the marker of the picture's first strip, with no extra header bytes. */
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
    /* Step 2. The first block must start straight away and be of a kind with no stored changes: the next 6 binary
       digits read 0x16 or 0x17 (a 5-digit code) or 0x0B (a 6-digit code), MPEG's codes for the block kinds that copy
       the picture before or after unchanged. */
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
    /* Step 3. Then one jump must carry straight to the picture's last block, skipping every block between. MPEG writes
       a long jump as a run of "add 33 blocks" codes (the 11-digit code 8), then one last short code for the rest,
       which must match the table's code for that count. */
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
    /* Step 4. The last block must again be of a kind with no stored changes. */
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
    /* Step 5. And all of that must lie within the picture's data: the bytes read so far (the reader fetches 8 bytes
       ahead, so 8 come off) must be no more than `nbyte`. */
    q = rp;
    q += (bit + 7) >> 3;
    q -= 8;
    pos = q - (char *)buf;
    if (pos > nbyte) {
        return 0;
    }
    return 1;
}
