/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imeh_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): looking words up in the dictionary and learning the
   one chosen.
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
#define ELEN(p) (((p)[0] + ((p)[1] << 8)) & 0xFFFF)

extern int dic_fd;
extern int gaku_mode, suji_mode;

void strncpy();
int main_getsyn();
int tmp_getsyn();
int set_entid_tab();
int set_synref();
u8 *next_wd();
int get_entid_tab();
u8 *load_page();
u8 *load_temp();
void get1wd();
void getallwd();
void clear_allrtime();
int get_maxtime();
void shift_temp();
void update_nowtmp();
void update_nowpage();
int update_entid_rtime();

/* Looks a reading (the kana typed for a word) up in the main dictionary and the short-term word list (the words the
   player picked lately) together, and lists the grammar classes of the words found (a grammar class is which part of
   speech a word is). ch_check runs it during a conversion. In: `key`, `len`, the reading; `r`, where to put the
   result. Out: 1 when found; 0 when not; -3 when no dictionary is open.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00240A60
int dic_getsyn(u8 *key, int len, SYNR *r) {
    int n;
    int m;
    int cnt;
    u64 id;
    u8 buf[0x50];
    SRCH a;
    SRCH b;

    if (dic_fd == -1) {
        return -3;
    }
    /* Step 1. Copy the reading and look it up in both places. */
    strncpy(buf, key, (s16)len);
    buf[(int)(s16)len] = 0;   /* Code note: the length is converted twice only to rebuild the game's exact bytes */
    n = main_getsyn(buf, len, &a);
    m = tmp_getsyn(buf, len, &b);
    if (n == 0 && m == 0) {
        return 0;
    }
    /* Step 2. Fill in the result: the word covers the whole reading (len, and the same as its partial length), and
       collect the grammar classes from whichever entries were found. x12 is set to 1 (its use is not known yet). */
    r->len = len;
    r->partial = len;
    r->x12 = 1;
    r->count = 0;
    cnt = 0;
    if (n == 1) {
        r->count = set_synref(a.ent, r->syn, 0, &cnt);
    }
    if (m == 1) {
        r->count = set_synref(b.ent, r->syn, r->count, &cnt);
    }
    /* Step 3. Remember where the entries are under one number, which later calls use to fetch the words. */
    id = set_entid_tab(a.page, a.off, b.off, cnt);
    r->id = id;
    if (id == -1) {
        return 0;
    }
    return 1;
}

/* Fetches the best word of a given grammar class from an entry found earlier: the one used most recently, looking in
   both the main dictionary and the short-term list. In: `id`, the entry's number from dic_getsyn; `a`, `b`, the class
   and form (which ending it takes) wanted; `out`, where to put the word. Out: 1 when there is one; 0 when not; -3 when
   no dictionary is open. first_kouho runs it to find the first kanji choice the player sees for a clause.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00240D50
int dic_get1wd(s64 id, int a, int b, u8 *out) {
    int off;
    int tmp;
    int rtime;
    int best;
    int page;

    if (dic_fd == -1) {
        return -3;
    }
    page = get_entid_tab(id, &off, &tmp, &rtime);
    if (page == -1) {
        return 0;
    }
    best = -1;
    if (off != -1) {
        get1wd(load_page(page) + off, a & 0xFF, b & 0xFF, &best, out, 0);
    }
    if (tmp != -1) {
        get1wd(load_temp(tmp), a & 0xFF, b & 0xFF, &best, out, PLACE_SHORT_TERM);
    }
    if (best == -1) {
        return 0;
    }
    return 1;
}

/* Fetches every word of a given grammar class from an entry found earlier, from both the main dictionary and the
   short-term list: the choices the player steps through. In: `id`, the entry's number from dic_getsyn; `a`, `b`, the
   class and form wanted; `buf`, where to put the list; `out`, where to put how many. Out: 1 when there is at least one;
   0 when none; -3 when no dictionary is open.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00240FE0
int dic_getallwd(s64 id, int a, int b, u8 *buf, int *out) {
    int off;
    int tmp;
    int cnt;
    int pos;
    int page;

    if (dic_fd == -1) {
        return -3;
    }
    page = get_entid_tab(id, &off, &tmp, &cnt);
    if (page == -1) {
        return 0;
    }
    cnt = 0;
    pos = 0;
    if (off != -1) {
        getallwd(load_page(page) + off, a & 0xFF, b & 0xFF, &cnt, &pos, buf, 0);
    }
    if (tmp != -1) {
        getallwd(load_temp(tmp), a & 0xFF, b & 0xFF, &cnt, &pos, buf, PLACE_SHORT_TERM);
    }
    if ((*out = cnt) == 0) {   /* Code note: written as one step only to rebuild the game's exact bytes */
        return 0;
    }
    return 1;
}

/* Records that the player chose one word, so it comes first next time. The word's "recently used" value is set one
   above the highest among the words that were on offer. kh_learn runs it when the player accepts a clause. In: `id`,
   the entry's number (see set_entid_tab); `code`, the word's place in its entry, with PLACE_SHORT_TERM added for the
   short-term list; `list`, `n`, the entries that were on offer. Out: 3 when done (also when learning is off); 0 when
   the entry or word is gone; -3 when no dictionary is open.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00241390
int dic_learn(u64 id, int code, u64 *list, int n) {
    int off;
    int tmp;
    int rt;
    int page;
    int c;
    u8 *base;
    u8 *p;

    /* Step 1. Learning must be on (gaku_mode, the engine's learning switch; "gaku" is from the Japanese word for
       learning) and a dictionary open. */
    if (gaku_mode == 0) {
        return 3;
    }
    if (dic_fd == -1) {
        return -3;
    }
    /* A number has no dictionary entry (id -1); its candidate's place holds the way it was written (0 to 3, see
       set_num). That way is remembered as the setting for next time, and the "recently used" marks of the offered
       words are cleared. */
    if (id == -1) {
        c = code & 0xFFFF;
        if (c >= 0 && c < 4) {
            suji_mode = c;
            clear_allrtime(list, n);
            update_entid_rtime(list, n, 0);
            return 3;
        }
    }
    /* Step 2. Find the word: in the short-term list or in the main dictionary's page. */
    page = get_entid_tab(id, &off, &tmp, &rt);
    if (page == -1) {
        return 0;
    }
    c = code & 0xFFFF;
    code = c & PLACE_SHORT_TERM;
    if (code != 0) {
        if (tmp == -1) {
            return 0;
        }
        base = load_temp(tmp);
    } else {
        if (off == -1) {
            return 0;
        }
        base = load_page(page) + off;
    }
    /* Step 3. Already the most recent: the word's own mark needs no change. A word from the short-term list is still
       moved into the page being filled (shift_temp), so it is kept longest. */
    rt = get_maxtime(list, n);
    p = base + (c & ~PLACE_SHORT_TERM) + 1;
    if (*p != 0 && (*p & 0xFF) == rt) {   /* Code note: the extra & 0xFF only rebuilds the game's exact bytes */
        if (code != 0) {
            shift_temp(tmp);
            update_nowtmp();
        }
        return 3;
    }
    /* Step 4. Give it the next higher value. When the values reach 255, clear them all and start again at 1. */
    if (++rt == 0xFF) {
        clear_allrtime(list, n);
        rt = 1;
    }
    *p = rt;
    /* Step 5. Mark the page as changed, and note the new highest value for the offered entries. */
    if (code != 0) {
        shift_temp(tmp);
        update_nowtmp();
    } else {
        update_nowpage();
    }
    update_entid_rtime(list, n, rt);
    return 3;
}

/* Sets the "recently used" value of every word of a dictionary entry back to 0. In: `p`, the entry. Each word is its
   class, its value, a form byte when the next byte is below 0xC, then its text (next_wd steps over it). clear_allrtime
   runs it for each entry it clears.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void clear_rtime(u8 *p) {
    u8 *end = p + ELEN(p);
    u8 *w = p + p[2] + 3;

    while (w < end) {
        w[1] = 0;
        w += 2;
        if (*w < 0xC) {
            w++;
        }
        w = next_wd(w, end);
    }
}
