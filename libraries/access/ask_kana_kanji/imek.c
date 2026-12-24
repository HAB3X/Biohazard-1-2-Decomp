/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imek.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the dictionary's text coding, the typed characters
   and the words found at each of them.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imek.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

typedef long long s64;
typedef unsigned long long u64;
typedef struct BS BS;
typedef struct KH KH;
typedef struct PW PW;
typedef struct CH CH;

struct CH {
    s16 len;        /* 0x00 */
    u8 x02;
    u8 x03;
    s32 x04;
    u64 id;         /* 0x08 */
    u16 x10;
    u16 x12;
    CH *next;       /* 0x14 */
};

/* a clause that can start at a character */
struct BS {
    s16 len;        /* 0x00 */
    u8 x02;
    u8 x03;
    PW *pw;         /* 0x04 */
    u16 x08;
    s16 x0A;
    BS *next;       /* 0x0C */
};

/* 0x1C-byte typed character / clause record, hchar[80] */
typedef struct HCHAR {
    s32 x00;
    void *ch;       /* 0x04 words found here */
    BS *bs;         /* 0x08 clauses that can start here */
    KH *kh;         /* 0x0C candidate list */
    s32 x10;
    s8 x14;
    s8 x15;         /* clause length */
    s8 x16;
    s8 x17;
    s8 x18;
    s8 x19;
    s8 x1A;
    s8 x1B;
} HCHAR;

typedef struct SYN {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 x03;
    u16 x04;
} SYN;

/* an entry found by its reading, with its words' classes */
typedef struct SYNR {
    s16 x00;
    s16 x02;
    s16 x04;
    s16 x06;
    s64 id;         /* 0x08 */
    s16 x10;
    s16 x12;
    s16 x14;
    SYN syn[32];    /* 0x16 */
} SYNR;

extern HCHAR hchar[80];
extern u8 kana_ustr[39];

void free_khmemlist();
int iskanji(u8 c);
void clear_hchar(HCHAR *h);
void free_hchar_one(HCHAR *h, int keep);
void free_chmemlist();
void free_bsmemlist();
int not_bhead();
CH *alloc_base_from_comp_pool();

/* Works out how many bytes a text takes in the dictionary's packed form, which gives every character two bytes. In:
   `p`, the text in Shift-JIS.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002440E0
int setkbuflen(u8 *p) {
    int n;

    n = 0;
    while (*p != 0) {
        if (iskanji(*p) != 0) {
            p += 2;
        } else {
            p += 1;
        }
        n += 2;
    }
    return n;
}

/* Packs a text for the dictionary: a two-byte character is copied as it is; a one-byte character gets a 0xFF byte in
   front, so that every character takes two bytes. In: `src`, the text in Shift-JIS; `dst`, where to write.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00244150
void setkbuf(u8 *src, u8 *dst) {
    while (*src != 0) {
        if (iskanji(*src) != 0) {
            *dst = *src;
            src++;
            dst++;
        } else {
            *dst = 0xFF;
            dst++;
        }
        *dst = *src;
        src++;
        dst++;
    }
}

/* Works out how long a word's packed text in the dictionary becomes when unpacked. The text ends at the entry's end or
   at a byte under 0x39, which starts the next word. In: `p`, the packed text; `end`, the entry's end.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002441E0
int getkbuflen(u8 *p, u8 *end) {
    int n;

    n = 0;
    while (p < end && *p >= 0x39) {
        if (*p == 0xFF) {
            n++;
        } else {
            n += 2;
        }
        p += 2;
    }
    return n;
}

/* Unpacks a word's text from the dictionary into ordinary Shift-JIS, dropping the 0xFF filler bytes, and ends it with
   a 0. In: `dst`, where to write; `src`, the packed text; `end`, the entry's end.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00244240
void getkbuf(u8 *dst, u8 *src, u8 *end) {
    while (src < end && *src >= 0x39) {
        if (*src == 0xFF) {
            src++;
        } else {
            *dst = *src;
            src++;
            dst++;
        }
        *dst = *src;
        src++;
        dst++;
    }
    *dst = 0;
}

/* Says whether a byte is the first byte of a two-byte Shift-JIS character. Out: 1 when it is.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int iskanji(u8 c) {
    if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC)) {
        return 1;
    }
    return 0;
}

/* Empties the records of all 80 typed character places, without freeing their lists.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002442F0
void init_hchar(void) {
    HCHAR *h;

    for (h = hchar; h < hchar + 80; h++) {
        clear_hchar(h);
    }
}

/* Empties one typed character place's record: no words, clauses or candidates, and "not looked up yet" in the fields
   that note look-ups.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00244350
void clear_hchar(HCHAR *h) {
    h->x00 = -1;
    h->ch = 0;
    h->bs = 0;
    h->kh = 0;
    h->x10 = 0;
    h->x14 = 0;
    h->x15 = 0;
    h->x16 = 0;
    h->x17 = -1;
    h->x18 = -1;
    h->x19 = -1;
}

/* Frees the lists of a stretch of typed character places. In: `from`, `to`, the stretch; `keep`, non-zero to keep the
   words found there (see free_hchar_one).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00244390
void free_hchar(int from, int to, int keep) {
    HCHAR *h;
    HCHAR *end;

    end = hchar + to;
    for (h = hchar + from; h < end; h++) {
        free_hchar_one(h, keep);
    }
}

/* Frees one typed character place's clauses and candidates. In: `h`, the place; `keep`, 0 to also free the words found
   there and forget the look-ups.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00244420
void free_hchar_one(HCHAR *h, int keep) {
    if (keep == 0) {
        h->x00 = -1;
        h->x18 = -1;
        if (h->ch != (void *)-1) {
            free_chmemlist(h->ch);
        }
        h->ch = 0;
        h->x17 = -1;
        h->x19 = -1;
        h->x16 = 0;
    }
    if (h->bs != 0 && h->bs != (BS *)-1) {
        free_bsmemlist(h->bs);
    }
    h->bs = 0;
    if (h->kh != 0) {
        free_khmemlist(h->kh);
    }
    h->kh = 0;
    h->x10 = 0;
    h->x14 = 0;
    h->x15 = 0;
}

/* Works out how long a plain clause starting at `start` should be: up to the next character that can begin a clause,
   or to `end`. Out: the length.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0059FC90(s32 start, s32 end) {
    s32 i;

    for (i = start + 1; i < end; i++) {
        if (not_bhead(kana_ustr[i]) == 0) {
            break;
        }
    }
    return i - start;
}

/* Adds a list of words to the end of the words already found at one typed character place. In: `i`, the place; `c`,
   the words.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void append_base_chain_to_slot_word4(s32 i, CH *c) {
    CH **p = (CH **)&hchar[i].ch;

    while (*p != 0) {
        p = &(*p)->next;
    }
    *p = c;
}

/* Adds a ready-made word that is not from the dictionary (a run of digits, letters and the like) to the words found at
   a typed character place. In: `pos`, the place; `len`, the word's length; `kind`, its grammar class.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void append_literal_base_with_all_ones_key(s32 pos, s32 len, u8 kind) {
    CH *c;

    if ((c = alloc_base_from_comp_pool()) != 0) {
        c->len = len;
        c->x02 = kind;
        c->x03 = 0;
        c->id = -1;
        c->x10 = 0;
        c->next = 0;
        hchar[pos].x17 = len + 1;
        append_base_chain_to_slot_word4(pos, c);
    }
}

/* Makes the list of words for a dictionary entry just found: one word record for each grammar class the entry's words
   have. In: `pos`, the typed character place; `r`, the look-up's result. Out: the first record; the list is shorter,
   or 0, when memory runs out.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
CH *build_base_chain(s32 pos, SYNR *r) {
    s16 len = r->x00;
    u64 id = r->id;
    s32 n = r->x14;
    CH *c;
    SYN *s = r->syn;
    CH *first = 0;
    CH *prev = 0;

    while (n-- != 0) {
        c = alloc_base_from_comp_pool();
        if (c == 0) {
            break;
        }
        if (first == 0) {
            first = c;
        }
        c->len = len;
        c->x02 = s->x00;
        c->x03 = s->x01;
        c->id = id;
        c->x10 = s->x04;
        c->next = 0;
        if (prev != 0) {
            prev->next = c;
        }
        prev = c;
        s++;
    }
    return first;
}

/* Scores how well a clause's ending suits the clause that follows it, for choosing between possible conversions. In:
   `code`, the ending's grammar class; `cls`, `range`, the kind and class of what follows; `rank`, the score so far.
   Out: the score, raised by 3, 10 or 15 for pairs that go well together. The class numbers come from the dictionary
   and are not explained here.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ktu_match(u8 code, u8 cls, u8 range, int rank) {
    if (code == 0xD && cls == 0) {
        if (range > 0 && range < 0x18) {
            return rank + 3;
        }
    } else if (cls >= 4 && cls < 7 && range > 0 && range < 0x18) {
        if (code == 0x8D || (code == 0x8E && cls == 6)) {
            return rank + 0xA;
        }
        if (code < 0x8D) {
            return rank + 3;
        }
    } else if (cls == 8 && range >= 0x14 && range < 0x19) {
        if ((code >= 0x80 && code <= 0x8E) || code == 0x92 || code == 0x94 || code == 0xA0 || code == 0xA2 ||
            (u32)(code - 0xAE) <= 1 || code == 0xB1 || code == 1 || (code >= 0xA && code < 0xD)) {
            return rank + 0xF;
        }
        return rank + 3;
    }
    return rank;
}

/* Scores how well two neighbouring words go together by their grammar classes. In: `a`, `b`, the two classes; `x`, the
   score so far. Out: the score, raised by 3, 5, 15 or 20 for pairs that go well together (two numbers, for one). The
   class numbers come from the dictionary and are not explained here.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 adjust_rank_midrange_class_pairs(u8 a, u8 b, s32 x) {
    if (a >= 0x14 && a < 0x19) {
        if (b >= 0x14 && b < 0x19) {
            return x + 3;
        }
        return x;
    }
    if (a == 0x1F && b == 0x1F) {
        return x + 0xF;
    }
    if (a == 0x21 || a == 0x26 || a == 0x27) {
        return x + 0x14;
    }
    if (a == 0x20 || a == 0x22) {
        return x + 0xF;
    }
    if (a == 0x1B && b == 0x1C) {
        return x + 0x14;
    }
    if (a == 0x1A && b == 0x1A) {
        return x + 5;
    }
    return x;
}
