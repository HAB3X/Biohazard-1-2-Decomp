/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imes.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the points a clause gets for the one before it.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imes.c; MH1's names stay, in the symbol lists too.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

typedef unsigned long long u64;
#include "access/ime_types.h"

extern HCHAR hchar[80];

int ignore_syn();
int setu_point(BS *b, BS *n);
int ktu_match(int a, u8 c, int t, int pt);
int setu_match(int u, int t, u8 c, int pt, int kind);
int syn_match();
int josi_match(BS *b, int c, int d, int base);

/* Sets the starting scores (BS.carried) of the clauses at one typed kana: 10 for a prefix (a word part put in front
   of another word; here a word of class CLS_PLAIN with no length of its own), 0 for the rest. henkan (the conversion)
   runs it for the clause after the first in the conversion HENKAN_FIRST_SET (the player has set the first clause's
   length). In: `pos`, the kana's place.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00248050
void bs_prefix(int pos) {
    BS *b;
    PW *pw;
    HCHAR *h;

    h = &hchar[pos];
    for (b = h->bs; b != 0; b = b->next) {
        b->carried = 0;
        pw = b->pw;
        if (pw != 0 && pw->cls == CLS_PLAIN && pw->len == 0) {
            b->carried = 0xA;
        }
    }
}

/* After a clause is chosen, gives each clause that can follow it a carried-over score (BS.carried, added to its own
   score later in calc_point) for how well it follows grammatically. bs_prefer runs it. In: `b`, the chosen clause;
   `pos`, where it starts; `end`, where the text ends.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002480C0
void bs_ctd(BS *b, int pos, int end) {
    BS *n;
    int point;
    int next;
    int len;

    len = b->len;
    if (b->cls == CLS_END || (next = pos + len) >= end) {
        return;
    }
    n = hchar[next].bs;
    if (n == 0) {
        return;
    }
    while (n != 0) {
        n->carried = 0;
        if (ignore_syn(n) == 0) {
            point = setu_point(b, n);
            if (point > 0) {
                n->carried = point;
            }
        }
        n = n->next;
    }
}

/* Says whether a clause's word has the engine's class CLS_KANJI or CLS_SYMBOL (converted kanji and symbols already in
   the text, or a stand-in clause), which the scoring leaves out. In: `b`, the clause. Out: 1 when it does.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00248180
int ignore_syn(BS *b) {
    PW *pw;

    pw = b->pw;
    if (pw != 0 && (pw->cls == CLS_KANJI || pw->cls == CLS_SYMBOL)) {
        return 1;
    }
    return 0;
}

/* Works out the grammar score of a clause and the clause that follows it, from the classes of their words and endings,
   for choosing between conversions (bs_ctd and calc_point run it). It hands the pair to one of four scoring functions:
   ktu_match, setu_match (for two of the cases), syn_match or josi_match. Most cases are chosen by the first clause's
   kind and spelling; one setu_match case is chosen by the follower's kind (0x32 to 0x38). It runs each time the
   player converts. In:
   `b`, the clause; `n`, the follower, or 0. Out: the score. The numbers are the dictionary's own classes; nothing in
   the game or in MH1 names them.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 main/ime/ime_nm.c setu_point
int setu_point(BS *b, BS *n) {
    int pt;
    int a;
    u8 c;
    int u;
    int t;
    int k;
    PW *p;

    pt = 0;
    c = u = 0;
    /* Step 1. Take the first clause's ending class and form. */
    a = b->cls;
    if (a >= 0x2D && (u8)a < 0x39) {
        u = b->form;
    } else {
        c = b->form;
    }
    /* Step 2. Take the follower's word class. A follower of class CLS_KANJI (converted text) scores nothing. Three
       kinds of follower add 20 (0x14): a symbol (CLS_SYMBOL), a ready-made run of class CLS_PLAIN that has a length,
       and a number (CLS_NUMBER) that is not from the dictionary. */
    if (n == 0) {
        t = 0;
    } else if ((p = n->pw) == 0) {
        t = 0;
    } else {
        t = p->cls;
        if (t == CLS_KANJI) {
            return 0;
        }
        if ((u8)t == CLS_SYMBOL || ((u8)t == CLS_PLAIN && p->len > 0) || ((u8)t == CLS_NUMBER && p->id == -1)) {
            pt += 0x14;
        }
    }
    /* Step 3. Points for the first clause's own word class: 10 (0xA) for a prefix (CLS_PLAIN with no length, see
       bs_prefix), 3, 2 or 1 for some dictionary classes. */
    p = b->pw;
    if (p != 0) {
        k = p->cls;
        if (k == CLS_PLAIN && p->len == 0) {
            pt += 0xA;
        } else if (k == 0x1B || k == 0x1C) {
            pt += 3;
        } else if (k == 0x1A) {
            pt += 2;
        } else if (k <= 0x19 || k >= 0x1F) {
            pt += 1;
        }
    }
    /* Step 4. Pick the scoring function: ktu_match for endings with a spelling (or kind 0xD); setu_match when the first
       clause's kind is 0x2D, a joining word; setu_match again when the follower's kind is 0x32 to 0x38; syn_match for
       first-clause kinds from 0x14 to 0xBF; josi_match for small words like "wa" (0xC0 and up). */
    if ((u8)c != 0 || (u8)a == 0xD) {
        return ktu_match(a, c, t, pt);
    }
    if ((u8)a == 0x2D) {
        return setu_match(u, t, 0xFF, pt, 0);
    }
    if ((u8)t >= 0x32 && (u8)t < 0x39) {
        p = n->pw;
        if (p != 0) {
            u = p->form;
        } else {
            u = 0;
        }
        return setu_match((u8)u, a, c, pt, 2);
    }
    if ((u8)a >= 0x14 && (u8)a < 0xC0) {
        return syn_match(a, t, pt, pt);
    }
    if ((u8)a >= 0xC0) {
        return josi_match(b, a, t, pt);
    }
    return pt;
}

/* Scores a clause that ends in a particle (a small word such as "wa" or "o" that marks a noun's role; grammar classes
   0xC0 and up) against the clause that follows. setu_point runs it. In: `b`, the clause; `c`, the particle's class;
   `d`, the follower's class; `base`, the score so far. Out: the score, raised by between 3 and 30 (0x1E) for pairs
   that go well together. The numbers are the dictionary's own classes; nothing in the game or in MH1 names them.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 main/ime/ime_nm.c josi_match
int josi_match(BS *b, int c, int d, int base) {
    PW *p;
    int t;
    int kind;
    int low;
    int cls;

    /* First note whether the clause's word is of a noun-like class (0x14 to 0x19, or 0x32: classes that take
       particles) and whether exactly one particle kana follows it; some particles score higher then. */
    kind = 0;
    p = b->pw;
    if (p != 0) {
        t = p->cls;
        if ((t >= 0x14 && t <= 0x19) || t == 0x32) {
            kind++;
            if (p->len + 1 == b->len) {
                kind++;
            }
        }
    }
    /* Then one branch for each group of particles. */
    cls = c & 0xFF;
    if (cls == 0xC7) {
        low = 0;
        if ((u8)d > 0 && (u8)d < 0xE) {
            low = 1;
        }
        if (low != 0) {
            return base + 0x1E;
        }
        return base + 0x19;
    } else if (cls == 0xC8) {
        if ((u8)d == 0) {
            return base;
        }
        if (kind == 2) {
            return base + 0x14;
        }
        return base + 5;
    } else if (cls == 0xC1 || cls == 0xE1) {
        return kind == 2 ? base + 5 : base;
    } else if ((u32)(cls - 0xC4) <= 1 || (cls >= 0xCE && cls < 0xD2)) {
        if (((u8)d > 0 && (u8)d <= 0xD) || ((u8)d >= 0x16 && (u8)d < 0x18)) {
            return base + 5;
        }
        return base;
    } else if (cls == 0xC2) {
        if ((u8)d == 0) {
            return base;
        }
        if (kind == 2) {
            base += 3;
        }
        return base;
    } else if (cls >= 0xFC && cls < 0xFE && (u8)d > 0 && (u8)d < 0x18) {
        return base + 0x12;
    } else if ((cls == 0xFA || cls == 0xFE) && (u8)d >= 0x14 && (u8)d < 0x19) {
        return base + 0x12;
    }
    return base;
}
