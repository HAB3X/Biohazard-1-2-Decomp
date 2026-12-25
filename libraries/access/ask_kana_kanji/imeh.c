/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imeh.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): reading the dictionary's words and their learning
   counters.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imeh.c; MH1's names stay, in the symbol lists too.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "capcom/types_4.h"

typedef long long s64;
typedef unsigned long long u64;
#include "access/ime_types.h"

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

#define ELEN(p) (((p)[0] + ((p)[1] << 8)) & 0xFFFF)

/* Looks in a list of grammar records (SYN: a word's grammar class, which part of speech it is, and its form, which
   ending it takes) for one with the same class and form as a new record. If there is one, it keeps the higher of the
   two "recently used" values. set_synref runs it so each class is listed once. In: `p`, the list's start; `e`, the
   new record, which sits at the list's end. Out: 1 when found, 0 when not.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002409B0
int exist_synref(SYN *p, SYN *e) {
    for (; p < e; p++) {
        if (p->cls == e->cls && p->form == e->form) {
            if (p->recent < e->recent) {
                p->recent = e->recent;
            }
            return 1;
        }
    }
    return 0;
}

/* Steps over a word's text in a dictionary entry to the start of the next word. The text is two bytes a character
   (see setkbuf) and no character starts with a byte below 0x39, so the first such byte starts the next word (its
   grammar class). In: `p`, the place; `end`, the entry's end. Out: the next word's start. The engine uses it
   whenever it walks an entry's words: to fetch, learn, clear or delete them.
   Name: ACCESS's, from Monster Hunter's symbol list.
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

/* Looks a reading (the kana typed for a word) up in the main dictionary, during a conversion. In: `key`, the reading;
   `len0`, how many kana; `r`, where to put what was found (the page, the entry's place in it, the entry). Out: 1 when
   found, 0 when not.
   Name: ACCESS's, from Monster Hunter's symbol list.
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
   out if it beats the best so far. An entry holds one reading and every word (kanji) for it. In: `ent`, the entry;
   `a`, `b`, the grammar class and form wanted; `best`, the best "recently used" value so far, updated; `out`, where to
   put the word; `tag`, 0 for the main dictionary or 0x8000 for the short-term list (the words the player picked
   lately), added to the word's place so the candidate knows where it came from. dic_get1wd runs it while the engine
   builds the list of kanji choices for a clause.
   Name: ACCESS's, from Monster Hunter's symbol list.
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
    /* Walk the entry's words. Each starts with its class, its "recently used" value and, when the next byte is below
       0xC (forms run from 0 to 11), its form. */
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

/* Fills in one fetched word from a word in a dictionary entry, for create_kouho (which makes the kanji choices shown to
   the player) to make a candidate from: bytes 0 and 1, its place in the entry with `tag` added (see get1wd); 2 and 3,
   its "recently used" value; 4, a 0; from 5, its text. In: `w0`, where to write; `rec`, the word in the entry; `end`,
   the entry's end; `tag`, its place and source.
   Name: ACCESS's, from Monster Hunter's symbol list.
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
   form wanted; `cnt`, `pos`, the count and size of the list so far, updated; `buf`, the list; `tag`, 0 for the main
   dictionary or 0x8000 for the short-term list (see get1wd).
   Name: ACCESS's, from Monster Hunter's symbol list.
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
        /* A word that suits: work out the room it needs (its text, the five describing bytes and the 0 at the end,
           rounded up to an even number of bytes, as the list's words start at even places in memory), make room at
           its place in the list, and fill it in. */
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

/* Rounds a place in memory up to an even one. The fetched words in the list start at even places, so each word's
   two-byte numbers can be read in one go. ins_wds uses it each time it makes room for a word.
   Name: worked out from what it does (a small helper the compiler builds into ins_wds, so no symbol list has it).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static inline u8 *EvenAddress(u8 *p) {
    if ((u32)p & 1) {
        p++;
    }
    return p;
}

/* Makes room in the list of fetched words at the place a new word belongs, by moving the words after it along, so the
   list stays in order, most recently used first. In: `p`, the list; `rt`, where the new word's "recently used" value is
   kept (the code also reuses this name while it moves the bytes); `len`, how much room; `total`, the list's size. Out:
   the room made.
   Name: ACCESS's, from Monster Hunter's symbol list.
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
   short-term list alike, so old choices stop being preferred. dic_learn and dic_newlearn run it when the values reach
   255, and dic_learn also runs it when a number's setting is learned. In: `list`, the entries' numbers (see
   set_entid_tab); `n`, how many.
   Name: ACCESS's, from Monster Hunter's symbol list.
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
   becomes the entry's first choice. In: `p`, the entry. Out: the value (0 to 254). dic_touroku runs it when it adds a
   word to the user dictionary.
   Name: ACCESS's, from Monster Hunter's symbol list.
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
        /* Step over the form byte when there is one (below 0xC), then the text. */
        if (*w < 0xC) {
            w++;
        }
        w = next_wd(w, end);
    }
    return max;
}
