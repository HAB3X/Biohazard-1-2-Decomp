/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imer.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the memory cells of its lists, and the points of a
   clause.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imer.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

#define henkan_mode D_0023C160

typedef unsigned long long u64;
typedef struct BS BS;
typedef struct KH KH;
typedef struct CH CH;
typedef struct PWM PWM;

typedef struct PW {
    s16 x00;
    u8 x02;         /* word class */
    u8 x03;
    s32 x04;
    u64 id;         /* 0x08 dictionary word id */
} PW;

struct KH {
    u8 flag;        /* 0x00 bit0 = continued, 0x80 = none */
    u8 str[5];      /* 0x01 */
    u8 x06;
    u8 x07;
    PW *pw;         /* 0x08 */
    u16 x0C;
    u16 x0E;
    KH *next;       /* 0x10 */
};

/* a word found at a character */
struct CH {
    s16 len;        /* 0x00 */
    u8 x02;
    u8 x03;
    s32 x04;
    u64 id;         /* 0x08 dictionary word id */
    u16 x10;
    u16 x12;
    CH *next;       /* 0x14 */
};

/* a run of particles and endings (pword_list) */
struct PWM {
    s16 len;        /* 0x00 */
    u8 x02;
    u8 x03;
    u8 x04;
    u8 x05;
    PWM *next;      /* 0x08 */
};

/* a clause that can start at a character */
struct BS {
    s16 len;        /* 0x00 */
    u8 x02;
    u8 x03;
    PW *pw;         /* 0x04 */
    u16 x08;        /* its points (bs_point) */
    s16 x0A;        /* points for following the clause before it (bs_ctd) */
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

extern HCHAR hchar[80];
extern int henkan_mode;

void *alloc_mem(void);
void free_mem(void *p);
int dic_freeentid();
int bs_point();
void bs_ctd();
int ignore_syn();
int setu_point();

/* Takes a block from the engine's memory for a clause. Out: the block, or 0 when none is free.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00247B10
BS *alloc_bsmem(void) {
    void *r;

    r = alloc_mem();
    if (r != 0) {
        return r;
    }
    return 0;
}

/* Takes a block from the engine's memory for a candidate. Out: the block, or 0 when none is free.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00247B70
KH *alloc_khmem(void) {
    void *r;

    r = alloc_mem();
    if (r != 0) {
        return r;
    }
    return 0;
}

/* Frees a list of ending chains (see pword_list).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00247BD0
void free_pwmemlist(PWM *p) {
    PWM *n;

    while (p != 0) {
        n = p->next;
        free_mem(p);
        p = n;
    }
}

/* Frees a list of words found for a typed character place, and tells the dictionary their entries are no longer
   needed. Neighbouring words that share one entry release it once.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00247C10
void free_chmemlist(CH *c) {
    CH *n;
    u64 prev;

    prev = -1;
    while (c != 0) {
        n = c->next;
        if (prev == -1 || c->id != prev) {
            if (c->id != -1) {
                dic_freeentid(c->id);
            }
        }
        prev = c->id;
        free_mem(c);
        c = n;
    }
}

/* Frees a list of clauses.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00247CB0
void free_bsmemlist(BS *b) {
    BS *n;

    while (b != 0) {
        n = b->next;
        free_mem(b);
        b = n;
    }
}

/* Frees a list of candidate records.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00247CF0
void free_khmemlist(KH *k) {
    KH *n;

    while (k != 0) {
        n = k->next;
        free_mem(k);
        k = n;
    }
}

/* Chooses the best clause to start at a typed character place, by scoring each one. In: `pos`, the place; `end`, where
   the text ends; `len`, when not negative, only clauses of this length are scored afresh (the choice in step 2 is
   still made among all the clauses there, by score). Out: the chosen clause's length; -1 when there is no clause or
   more typing is needed to decide.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00247D70
int bs_prefer(int pos, int end, int len) {
    BS *b;
    BS *best;
    BS *p;
    HCHAR *h;

    h = &hchar[pos];
    /* Step 1. Score each clause that qualifies. */
    for (b = h->bs; b != 0; b = b->next) {
        if (len < 0 || b->len == len) {
            if (bs_point(b, pos, end) == -1) {
                return -1;
            }
        }
    }
    /* Step 2. Take the highest score. */
    if (h == 0 || (best = h->bs) == 0) {
        return -1;
    } else {
        for (p = best->next; p != 0; p = p->next) {
            if (p->x08 > best->x08) {
                best = p;
            }
        }
        /* Step 3. Give the clauses that can follow the winner their scores for standing after it. */
        bs_ctd(best, pos, end);
        return best->len;
    }
}

/* Scores one clause, on its own or together with a clause that follows it. Longer is better: 16 points for each of its
   characters and 17 for each of the follower's; a clause with nothing after it gets 17 for each character and 50 more.
   Added to that are the clause's carried-over score and the grammar score of the pair. In: `pos`; `b`, the clause;
   `next`, the follower or 0. Out: the score.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00247EA0
int calc_point(int pos, BS *b, BS *next) {
    int a;
    int c;
    int f;
    u16 pri;

    if (next == 0) {
        a = b->len;
        c = 0;
        f = 1;
    } else {
        c = b->len;
        a = next->len;
        f = 0;
    }
    pri = b->x0A;
    return f * 0x32 + (pri + (c * 0x10 + a * 0x11) + setu_point(b, next));
}

/* Gives a clause its score: the best it reaches with any of the clauses that can follow it. In: `b`, the clause;
   `pos`, where it starts; `end`, where the text ends. Out: 0; -1 when the followers are not known yet and more typing
   is needed.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int bs_point(BS *b, int pos, int end) {
    BS *n;
    u16 best;
    u16 v;
    s32 p;
    s32 len;

    /* A plain clause (see ignore_syn) scores 0. */
    if (ignore_syn(b) != 0) {
        b->x08 = 0;
        return 0;
    }
    len = b->len;
    /* A clause that ends the text, or ends in punctuation, is scored alone. */
    if (b->x02 == 0xFF || (p = pos + len) >= end) {
        best = calc_point(pos, b, 0);
    } else {
        /* Otherwise try each follower and keep the best score. */
        n = hchar[p].bs;
        if (n == 0 && henkan_mode >= 3) {
            return -1;
        }
        best = 0;
        while (n != 0) {
            v = calc_point(pos, b, n);
            if (best < v) {
                best = v;
            }
            n = n->next;
        }
    }
    b->x08 = best;
    return 0;
}
