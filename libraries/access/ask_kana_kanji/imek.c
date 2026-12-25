/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imek.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the dictionary's text coding, the typed characters
   and the words found at each of them.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imek.c; MH1's names stay, in the symbol lists too.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

typedef long long s64;
typedef unsigned long long u64;
#include "access/ime_types.h"

extern HCHAR hchar[80];
extern u8 kana_ustr[39];

void free_khmemlist();
int iskanji(u8 c);
void clear_hchar(HCHAR *h);
void free_hchar_one(HCHAR *h, int keep);
void free_chmemlist();
void free_bsmemlist();
int not_bhead();
CH *alloc_chmem();

/* Works out how much room a word's text takes in the dictionary, where every character is stored in two bytes (see
   setkbuf). In: `p`, the text in the game's Shift-JIS code, where a Latin letter or a half-width kana takes one byte
   and a kanji or a full-width kana two. Out: the size in bytes.
   Name: ACCESS's, from Monster Hunter's symbol list.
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

/* Stores a word's text the dictionary's way, when the engine learns a word: a two-byte character (a kanji or a
   full-width kana) is copied as it is; a one-byte character (a letter or a half-width kana) gets 0xFF in front, so
   every character takes two bytes. In: `src`, the text in the game's Shift-JIS code; `dst`, where to write.
   Name: ACCESS's, from Monster Hunter's symbol list.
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

/* Works out how long a word's text from the dictionary (two bytes a character, see setkbuf) becomes in the game's
   Shift-JIS code. The text ends at the entry's end or at a byte below 0x39: no stored character starts that low, so
   such a byte is the start of the next word. In: `p`, the stored text; `end`, the entry's end. Out: the length in
   bytes.
   Name: ACCESS's, from Monster Hunter's symbol list.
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

/* Turns a word's text from the dictionary back into the game's Shift-JIS code, to show it as a candidate: it drops the
   0xFF put in front of each one-byte character (see setkbuf) and puts a 0 byte at the end. In: `dst`, where to write;
   `src`, the stored text; `end`, the entry's end.
   Name: ACCESS's, from Monster Hunter's symbol list.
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

/* Says whether a byte starts a two-byte character in the game's Shift-JIS code (a kanji, a full-width kana or a
   full-width sign; MH1's name says kanji). Those start with 0x80 to 0x9F or 0xE0 to 0xFC. Out: 1 when it does.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int iskanji(u8 c) {
    if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC)) {
        return 1;
    }
    return 0;
}

/* Empties what the engine knows about each of the 80 typed kana (hchar: the words, clauses and candidates found at
   each one), without giving their lists' memory back. into_editing runs it each time a new text begins.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002442F0
void init_hchar(void) {
    HCHAR *h;

    for (h = hchar; h < hchar + 80; h++) {
        clear_hchar(h);
    }
}

/* Empties what the engine knows about one typed kana: no words, clauses or candidates, and 0 in its counts and marks
   (x10 among them, its use not known yet). The parts that note look-ups get -1 ("not looked up yet"): the endings
   found there, how far they reach, the partial length, and x19 (its use not known yet). init_hchar runs it for each
   kana.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00244350
void clear_hchar(HCHAR *h) {
    h->endings = -1;
    h->ch = 0;
    h->bs = 0;
    h->kh = 0;
    h->x10 = 0;
    h->settled = 0;
    h->clause_len = 0;
    h->first_len = 0;
    h->partial = -1;
    h->ending_reach = -1;
    h->x19 = -1;
}

/* Gives back the memory of the lists kept for a stretch of the typed kana, when that text is converted again or
   cleared. In: `from`, `to`, the stretch; `keep`, 1 to keep the words found there, 0 to drop them too (see
   free_hchar_one).
   Name: ACCESS's, from Monster Hunter's symbol list.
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

/* Gives back the memory of one typed kana's clauses and candidates. In: `h`, the kana's record; `keep`, 0 to drop the
   words found there too and mark it "not looked up yet" (-1), so the next conversion looks it up again.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00244420
void free_hchar_one(HCHAR *h, int keep) {
    if (keep == 0) {
        h->endings = -1;
        h->ending_reach = -1;
        if (h->ch != (void *)-1) {
            free_chmemlist(h->ch);
        }
        h->ch = 0;
        h->partial = -1;
        h->x19 = -1;
        h->first_len = 0;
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
    h->settled = 0;
    h->clause_len = 0;
}

/* Works out how long a stand-in clause (one no word fits, left as typed: muhenkan is Japanese for "no conversion")
   starting at `start` should be: up to the next kana that can begin a clause, or to `end`. In: `start`, `end`, where
   it starts and where the typed text ends. Out: the length.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 muhenkan(s32 start, s32 end) {
    s32 i;

    for (i = start + 1; i < end; i++) {
        if (not_bhead(kana_ustr[i]) == 0) {
            break;
        }
    }
    return i - start;
}

/* Adds a list of words (CH records) to the end of the words already found at one typed kana. MH1's name: "hchar" is
   the per-kana record, "chmem" a word record. In: `i`, the kana's place in the typed text; `c`, the words.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void hchar_addchmem(s32 i, CH *c) {
    CH **p = (CH **)&hchar[i].ch;

    while (*p != 0) {
        p = &(*p)->next;
    }
    *p = c;
}

/* Adds a ready-made word that is not from the dictionary (a run of digits, letters and the like) to the words found at
   one typed kana. It has no dictionary number (id -1). It also sets that kana's "partial" length (HCHAR.partial) to one
   more than the word's. In: `pos`, the kana's place; `len`, the word's length; `kind`, its word kind (CLS_NUMBER for
   digits, CLS_PLAIN for letters and the like, CLS_SYMBOL for a symbol, CLS_KANJI for converted text ending in a kanji).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void add_dummy_chmem(s32 pos, s32 len, u8 kind) {
    CH *c;

    if ((c = alloc_chmem()) != 0) {
        c->len = len;
        c->cls = kind;
        c->form = 0;
        c->id = -1;
        c->recent = 0;
        c->next = 0;
        hchar[pos].partial = len + 1;
        hchar_addchmem(pos, c);
    }
}

/* Makes the list of words for a dictionary entry just found: one word record (CH) for each grammar class the entry's
   words have. In: `pos`, the typed kana's place; `r`, what the dictionary look-up found (SYNR). Out: the first record;
   when memory runs out the list stops early, and is 0 when not even one record could be made.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
CH *make_chmem(s32 pos, SYNR *r) {
    s16 len = r->len;
    u64 id = r->id;
    s32 n = r->count;
    CH *c;
    SYN *s = r->syn;
    CH *first = 0;
    CH *prev = 0;

    while (n-- != 0) {
        c = alloc_chmem();
        if (c == 0) {
            break;
        }
        if (first == 0) {
            first = c;
        }
        c->len = len;
        c->cls = s->cls;
        c->form = s->form;
        c->id = id;
        c->recent = s->recent;
        c->next = 0;
        if (prev != 0) {
            prev->next = c;
        }
        prev = c;
        s++;
    }
    return first;
}

/* Scores how well a clause that ends in a word with a form (a verb or similar ending) suits the clause that follows
   it, for choosing between possible conversions. setu_point runs it. In: `cls`, `form`, the first clause's grammar
   class and form; `next_cls`, the following clause's class; `rank`, the score so far. Out: the score, raised by 3, 10
   or 15 (0xA and 0xF below) for pairs that go well together. The numbers are the dictionary's own classes; nothing in
   the game or in MH1 names them.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ktu_match(u8 cls, u8 form, u8 next_cls, int rank) {
    if (cls == 0xD && form == 0) {
        if (next_cls > 0 && next_cls < 0x18) {
            return rank + 3;
        }
    } else if (form >= 4 && form < 7 && next_cls > 0 && next_cls < 0x18) {
        if (cls == 0x8D || (cls == 0x8E && form == 6)) {
            return rank + 0xA;
        }
        if (cls < 0x8D) {
            return rank + 3;
        }
    } else if (form == 8 && next_cls >= 0x14 && next_cls < 0x19) {
        if ((cls >= 0x80 && cls <= 0x8E) || cls == 0x92 || cls == 0x94 || cls == 0xA0 || cls == 0xA2 ||
            (u32)(cls - 0xAE) <= 1 || cls == 0xB1 || cls == 1 || (cls >= 0xA && cls < 0xD)) {
            return rank + 0xF;
        }
        return rank + 3;
    }
    return rank;
}

/* Scores how well two neighbouring clauses go together by their grammar classes alone. setu_point runs it. In: `a`,
   the first clause's class; `b`, the next one's; `x`, the score so far. Out: the score, raised by 3, 5, 15 or 20 (0xF
   and 0x14 below) for pairs that go well together; two numbers in a row (CLS_NUMBER) get 15. The numbers are the
   dictionary's own classes; nothing in the game or in MH1 names them.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 syn_match(u8 a, u8 b, s32 x) {
    if (a >= 0x14 && a < 0x19) {
        if (b >= 0x14 && b < 0x19) {
            return x + 3;
        }
        return x;
    }
    if (a == CLS_NUMBER && b == CLS_NUMBER) {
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
