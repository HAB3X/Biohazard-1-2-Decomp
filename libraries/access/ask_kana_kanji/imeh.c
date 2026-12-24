/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imeh.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): reading the dictionary's words and their learning
   counters.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imeh.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "capcom/types_4.h"

typedef long long s64;
typedef unsigned long long u64;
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

typedef struct WD {
    u8 *yomi;       /* 0x00 */
    s16 len;        /* 0x04 */
    s8 x06;
    u8 x07;
    u8 x08;
    u8 *tango;      /* 0x0C */
} WD;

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

typedef struct KANA {
    u16 ch;         /* 0x00 */
    u16 pad;
    s32 n;          /* 0x04 number of input chars */
} KANA;

typedef struct CNTAB {
    s16 a;
    s16 b;
} CNTAB;

typedef struct ASKROM {
    s64 rest;       /* 0x00 bytes left */
    u8 *cur;        /* 0x08 */
} ASKROM;

int dic_learn();
int main_getsyn();
int exist_synref();
u8 *next_wd();
int get_entid_tab();
u8 *load_page();
u8 *load_temp();
void get1wd();
void getallwd();
void set_wds();
u8 *ins_wds();
int getkbuflen();
void getkbuf();
void clear_allrtime();
void clear_rtime();
void update_nowtmp();
void update_nowpage();
int max_rtime();
int srch_page();
int ask_strncmp();
int chk_entry2();
int dic_get1wd();
int dic_getallwd();

typedef struct PAGE PAGE;
extern struct PAGE {
    s32 id;          
    s32 dirty;       
    PAGE *next;      
    u8 data[0x400];  
};

typedef struct ENTID {
    u8 cnt;         /* 0x00 */
    u8 rtime;       /* 0x01 */
    u16 a;          /* 0x02 */
    s16 b;          /* 0x04 */
    s16 c;          /* 0x06 */
} ENTID;

extern struct NODE {
    u8 *rec;         
    NODE *next;      
};

#define ELEN(p) (((p)[0] + ((p)[1] << 8)) & 0xFFFF)

typedef struct SYN {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 x03;
    u16 x04;
} SYN;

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

typedef struct SRCH {
    s16 page;       /* 0x00 */
    s16 off;        /* 0x02 */
    s16 x04;
    s16 x06;
    s32 x08;
    u8 *ent;        /* 0x0C */
} SRCH;

/* Looks in a list of grammar entries for one with the same class and form as a new entry. If there is one, it keeps
   the higher of the two "recently used" values. In: `p`, the list's start; `e`, the new entry, which sits at the
   list's end. Out: 1 when found, 0 when not.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002409B0
int exist_synref(SYN *p, SYN *e) {
    for (; p < e; p++) {
        if (p->x00 == e->x00 && p->x01 == e->x01) {
            if (p->x04 < e->x04) {
                p->x04 = e->x04;
            }
            return 1;
        }
    }
    return 0;
}

/* Steps through a dictionary entry to the start of its next word. A word's characters are two bytes each with a first
   byte above 0x38; the next word starts at a byte that is not. In: `p`, the place; `end`, the entry's end. Out: the
   next word's start.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
u8 *next_wd(u8 *p, u8 *end) {
    while (p < end) {
        if (*p <= 0x38) {
            break;
        }
        p += 2;
    }
    return p;
}

/* Looks a reading up in the main dictionary. In: `key`, `len0`, the reading; `r`, where to put what was found. Out: 1
   when found, 0 when not.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00240BC0
int main_getsyn(u8 *key, int len0, SRCH *r) {
    s16 len;
    int page;
    s16 klen;
    u8 *base;
    u8 *e;
    int c;

    len = len0;
    /* A reading of one or two kana is first checked against a quick index of the short readings there are. */
    if (len < 3 && chk_entry2() != 0) {
        r->off = -1;
        return 0;
    }
    /* Find the page that would hold the reading, load it, and walk its entries (kept in order) to an entry with the
       same letters and length. */
    page = srch_page(key);
    e = base = load_page(page);
    while (ELEN(e) != 0) {
        klen = e[2];
        c = ask_strncmp(e + 3, key, klen);
        if (c == 0) {
            if ((s16)klen == len) {
                break;
            }
        } else if (c > 0) {
            r->off = -1;
            return 0;
        }
        e += ELEN(e);
    }
    if (ELEN(e) == 0) {
        r->off = -1;
        return 0;
    }
    /* Report the page, the entry's place in it, and the entry. */
    r->page = page;
    r->off = e - base;
    r->ent = e;
    return 1;
}

int dic_get1wd(s64 id, int a, int b, u8 *out);

/* Picks from a dictionary entry the one word that suits the grammar wanted and was used most recently, and copies it
   out if it beats the best so far. In: `ent`, the entry; `a`, `b`, the grammar class and form wanted; `best`, the best
   "recently used" value so far, updated; `out`, where to put the word; `tag`, a mark for which dictionary the entry is
   from.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00240E60
void get1wd(u8 *ent, int a, int b, int *best, int out, int tag) {
    u8 *p;
    u8 *rec;
    u8 *end;
    u8 *hit;
    int k;
    int rt;
    int old;

    old = *best;
    end = ent + ELEN(ent);
    p = ent + ent[2] + 3;
    hit = 0;
    /* Walk the entry's words. Each starts with its class, its "recently used" value and sometimes a form. */
    while (p < end) {
        rt = p[1];
        rec = p;
        p += 2;
        k = p[0];
        if (k < 0xC) {
            p++;
        } else {
            k = 0;
        }
        if (a == rec[0] && b == k && *best < rt) {
            *best = rt;
            hit = rec;
        }
        p = next_wd(p, end);
    }
    /* A better word was found: copy it out, tagged with its place in the entry. */
    if (old < *best) {
        set_wds(out, hit, end, tag | (hit - ent));
    }
}

/* Fills in one candidate word from a dictionary record: its tag, its "recently used" value and its characters. In:
   `w0`, the candidate; `rec`, the record; `end`, the entry's end; `tag`.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00240FB0
void set_wds(w0, rec, end, tag)
void *w0;
u8 *rec;
u8 *end;
int tag; {
    s16 *w = w0;

    w[0] = tag;
    w[1] = rec[1];
    rec += 2;
    ((u8 *)w)[4] = 0;
    if (rec[0] < 0xC) {
        rec++;
    }
    getkbuf((u8 *)w + 5, rec);
}

int dic_getallwd(s64 id, int a, int b, int buf, int *out);

/* Collects every word in a dictionary entry that suits the grammar wanted: the list of choices the player steps
   through. The list is kept in order, most recently used first. In: `ent`, the entry; `a`, `b`, the grammar class and
   form wanted; `cnt`, `pos`, the count and size of the list so far, updated; `buf`, the list; `tag`.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00241100
void getallwd(u8 *ent, int a, int b, int *cnt, int *pos, int buf, int tag) {
    u8 *p;
    u8 *end;
    u8 *rec;
    int rt;
    int k;
    int len;

    end = ent + ELEN(ent);
    p = ent + ent[2] + 3;
    /* Walk the entry's words. */
    while (p < end) {
        rt = p[1];
        rec = p;
        p += 2;
        k = p[0];
        if (k < 0xC) {
            p++;
        } else {
            k = 0;
        }
        /* A word that suits: work out the room it needs (an even number of bytes), open a gap at its place in the
           list, and fill it in. */
        if (a == rec[0] && b == k) {
            len = getkbuflen(p, end) + 6;
            if (len & 1) {
                len++;
            }
            set_wds(ins_wds(buf, rt, len, *pos), rec, end, tag | (rec - ent));
            *pos += len;
            (*cnt)++;
        }
        p = next_wd(p, end);
    }
}

u8 *ins_wds(u8 *p, u8 *rt, int len, int total);

/* Rounds an address up to an even one. Records in the candidate list start on even addresses.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static inline u8 *EvenAddress(u8 *p) {
    if ((u32)p & 1) {
        p++;
    }
    return p;
}

/* Opens a gap in the candidate list at the place a new candidate belongs, so the list stays in order, most recently
   used first. In: `p`, the list; `rt`, the new candidate's "recently used" value; `len`, the gap's size; `total`, the
   list's size. Out: the gap.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002415A0
u8 *ins_wds(u8 *p, u8 *rt, int len, int total)
{
    u8 *end;

    end = p + total;
    /* Step past every candidate used at least as recently. */
    while (p < end) {
        if (*(u16 *)(p + 2) < (int)rt) {
            break;
        }
        p += 5;
        while (*p++ != 0) {
        }
        p = EvenAddress(p);
    }
    /* Move the rest of the list up by the gap's size. */
    if (p < end) {
        rt = end - 1;
        while (rt >= p) {
            rt[len] = *rt;
            rt--;
        }
    }
    return p;
}

int dic_learn(u64 id, int code, u64 *list, int n);

void clear_rtime(u8 *ent);

/* Clears the "recently used" marks of the words in a list of dictionary entries, in the main dictionary and the
   short-term list alike, so old choices stop being preferred. In: `list`, `n`, the entries' numbers.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00241630
void clear_allrtime(u64 *list, int n) {
    int off;
    int tmp;
    int unused;
    int page;
    int i;
    int r;

    for (i = 0; i < n; i++) {
        page = r = get_entid_tab(list[i], &off, &tmp, &unused);
        if (r != -1) {
            if (off != -1) {
                clear_rtime(load_page(page, -1) + off);
                update_nowpage();
            }
            if (tmp != -1) {
                clear_rtime(load_temp(tmp));
                update_nowtmp();
            }
        }
    }
}

int max_rtime(u8 *ent);

u8 *next_wd(u8 *, u8 *);

/* Gives the highest "recently used" value among the words of a dictionary entry. A word given a higher value than this
   becomes the entry's first choice. In: `p`, the entry.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 max_rtime(u8 *p) {
    s32 max = 0;
    u8 *end = p + (u16)(p[0] + (p[1] << 8));
    u8 *w = p + p[2] + 3;

    while (w < end) {
        if (max < w[1]) {
            max = w[1];
        }
        w += 2;
        if (*w < 0xC) {
            w++;
        }
        w = next_wd(w, end);
    }
    return max;
}
