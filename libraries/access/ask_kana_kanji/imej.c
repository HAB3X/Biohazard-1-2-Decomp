/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imej.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): dictionary entries, their handles and learning
   counters, and the temporary pages.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imej.c; MH1's names stay, in the symbol lists too.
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
extern ENTID entid_tab[128];
extern NODE *hash_tab[80];
extern u8 temp_pages[8][0x400];
extern u8 *temp_top, *temp_end;
extern int temp_page;
extern u8 mainindex[0x1000];

void strncpy();
int prefix(u8 *a, u8 *b, int n);
int free_entid_tab(u32 id);
int d_read();
int seek_dic();
void setkbuf();
int setkbuflen();
NODE *alloc_node();

/* Gives back an entry number: the number the engine hands out when a dictionary look-up finds an entry, so it can
   fetch the entry again later (see set_entid_tab). The engine runs it when a word found is not used. In: `id`, the
   number. Out: 3 (done).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00241FE0
int dic_freeentid(int id) {
    free_entid_tab(id);
    return 3;
}

/* Compares two readings (each a row of kana codes, one byte a kana), up to `n` kana or the end of the first. The
   dictionary keeps its entries in this order. Out: 0 when the same; below 0 when `a` sorts first; above 0 when `b`
   does. The engine uses it for every dictionary search and change.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002423A0
int ask_strncmp(u8 *a, u8 *b, int n) {
    int d;
    s8 c;

    while (n-- != 0) {
        c = *a;
        d = (u8)c - *b;
        if (d != 0) {
            return d;
        }
        if (c == 0) {
            return 0;
        }
        a++;
        b++;
    }
    return 0;
}

/* Says whether the typed kana are enough to be sure which dictionary page they belong to. The dictionary is cut into
   pages of readings in order, and the index keeps the first four kana of each page's first reading (4 bytes an
   entry). The typed kana must go on past the part they share with the next page's first reading. In: `page`; `key`,
   the kana. Out: 1 when sure, 0 when more typing is needed.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00242A80
int page_fix(int page, u8 *key) {
    return key[prefix(mainindex + (page + 1) * 4, key, 4)] != 0;
}

/* Says how many characters of the typed kana are needed to tell them from the first reading of a dictionary page: the
   number they share, plus one more when the kana go on past that point (not when they end there); never more than 4.
   In: `page`, the page; `key`, the typed kana. Out: the count. main_snssyn runs it while it searches the main
   dictionary.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00242AD0
int calc_pulen(int page, u8 *key) {
    int n;

    n = prefix(mainindex + page * 4, key, 4);
    if (n >= 4) {
        return n;
    }
    if (key[n] == 0) {
        return n;
    }
    return n + 1;
}

/* Counts how many kana two readings share at their start, looking at no more than `n`. In: `a`, `b`, the two readings;
   `n`, the most to look at. Out: the count. The dictionary searches use it to find the longest partial match.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00242B40
int prefix(u8 *a, u8 *b, int n) {
    int i;

    i = 0;
    while (i < n) {
        if (*a != *b || *a == 0) {
            break;
        }
        i++;
        a++;
        b++;
    }
    return i;
}

/* Looks up where an entry found earlier is kept, by the entry number it was given (set_entid_tab). In: `id`, its
   number (0 to 127); `b`, where to put its place within its page of the main dictionary; `c`, where to put its place
   in the short-term list (the words picked lately); `rt`, where to put its "recently used" value. Out: its page of the
   main dictionary, or -1 when the number is not in use.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00242FA0
int get_entid_tab(u64 id, int *b, int *c, int *rt) {
    ENTID *e;

    if (id >= 0x80) {
        return -1;
    }
    e = &entid_tab[id];
    if (e->cnt == 0) {
        return -1;
    }
    *b = e->b;
    *c = e->c;
    *rt = e->rtime;
    return e->a;
}

/* Gives the highest "recently used" value among a list of entries found earlier, so a new choice can be given the next
   value up. In: `ids`, the entries' numbers; `n`, how many. Out: the highest value, 0 for none.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00243010
int get_maxtime(u64 *ids, int n) {
    int i;
    int m;
    int id;

    m = 0;
    for (i = 0; i < n; i++) {
        id = ids[i];
        if (id >= 0 && id < 0x80) {
            if (entid_tab[id].cnt > 0) {
                if (m < entid_tab[id].rtime) {
                    m = entid_tab[id].rtime;
                }
            }
        }
    }
    return m;
}

/* Sets the remembered "recently used" value of each entry in a list, after the player picks one of them. In: `ids`,
   the entries' numbers; `n`, how many; `rt`, the value. Out: always 0.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00243080
int update_entid_rtime(u64 *ids, int n, int rt) {
    int i;
    int id;

    for (i = 0; i < n; i++) {
        id = ids[i];
        if (id >= 0 && id < 0x80) {
            if (entid_tab[id].cnt > 0) {
                entid_tab[id].rtime = rt;
            }
        }
    }
    return 0;
}

/* Lowers the count of users of an entry number by one; the number is free again when the count reaches 0. In: `id`,
   the number. Out: 0, or -1 when the number is not in use.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002430E0
int free_entid_tab(u32 id) {
    ENTID *e;

    if (id >= 0x80) {
        return -1;
    }
    e = &entid_tab[(s64)(int)id];   /* Code note: id is converted twice only to rebuild the game's exact bytes */
    if (e->cnt == 0) {
        return -1;
    }
    e->cnt--;
    return 0;
}

/* Makes every remembered entry forget its place in one page of the short-term list, because that page is about to be
   reused. In: `pg`, the page (0 to 7). A place number is its page times 4,096 plus its place in the page (see
   tmpoffset).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00243140
void clear_entid_tmpall(int pg) {
    int i;

    for (i = 0; i < 128; i++) {
        if (pg == (s16)(entid_tab[i].c >> 12)) {
            entid_tab[i].c = -1;
        }
    }
}

/* Makes every remembered entry forget one place in the short-term list, because the entry there has moved. In: `v`,
   the place number (see tmpoffset).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00243190
void clear_entid_tmp(int v) {
    int i;

    for (i = 0; i < 128; i++) {
        if (v == entid_tab[i].c) {
            entid_tab[i].c = -1;
        }
    }
}

/* Picks which of the short-term list's 80 short lists (slots) a reading is kept in: one for each first kana (kana codes
   run from 0xA0 to 0xEF), slot 0 for anything else. Splitting the list this way keeps each search short. In: `key`,
   the reading. Out: the slot, 0 to 79.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00243400
int hashfunc(u8 *key) {
    if (key[0] >= 0xA0 && key[0] < 0xF0) {
        return key[0] - 0xA0;
    }
    return 0;
}

/* Looks for a reading in the short-term word list. The list is kept as chains of links: each link is a small record
   holding one entry and pointing to the next link. In: `key`, `len`, the reading; `found`, where to put its link, or
   the link it would go in front of (0 at the end). Out: where in memory the link to change sits (the "pointer", a
   stored memory place) when a new link goes at that place.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002434F0
NODE **srch_node(u8 *key, int len, NODE **found) {
    NODE *n;
    NODE *prev;
    u8 *e;
    int c;
    int klen;
    int h;

    prev = 0;
    h = hashfunc(key);
    n = hash_tab[h];
    while (n != 0) {
        e = n->rec;
        klen = (s16)e[2];
        c = ask_strncmp(e + 3, key, klen);
        if (c == 0) {
            if ((s16)len == (s16)klen) {
                break;
            }
        } else if (c > 0) {
            break;
        }
        prev = n;
        n = n->next;
    }
    *found = n;
    if (prev == 0) {
        return &hash_tab[(u32)h];   /* Code note: the conversion only rebuilds the game's exact bytes */
    }
    return &prev->next;
}

/* Turns where an entry of the short-term list sits in memory into a short place number that stays right when the list
   is saved and read back: its page (0 to 7, each 1,024 bytes) times 4,096, plus its place within the page. In: `p`,
   the entry. Out: the place number.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00243740
int tmpoffset(u8 *p) {
    int d;

    d = p - temp_pages[0];
    return ((d / 1024) << 12) | (d % 1024);
}

/* Turns a place number made by tmpoffset (page times 4,096 plus the place in the page) back into where the entry sits
   in memory. In: `off`, the place number. Out: the entry.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00243780
u8 *load_temp(int off) {
    return temp_pages[(s16)(off >> 12)] + (s16)(off & 0xFFF);
}

/* Loads the short-term word list (the words the player picked lately) from the dictionary file: eight pages of 1,024
   bytes, 0x1400 bytes from the file's start. Then it puts every entry into the list's index (80 short lists, picked
   by each reading's first kana: see hashfunc). It runs when the typing engine starts. Out: 0, or -1 when the file
   cannot be read.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002437B0
int read_temp(void) {
    NODE *nd;
    NODE **link;
    NODE *n;
    u8 *p;
    int i;
    u8 *pg;
    s16 klen;
    u8 key[0x50];

    /* Step 1. Read the eight pages. */
    if (seek_dic(0x1400) == -1) {
        return -1;
    }
    if (d_read(dic_fd, temp_pages, 0x2000) != 0x2000) {
        return -1;
    }
    /* Step 2. Walk each page's entries. Each one with a reading gets a link (a small record pointing to the entry and
       to the next link), put in its index list at its sorted place. */
    for (i = 0; i < 8; i++) {
        pg = temp_pages[i];
        p = pg;
        while (ELEN(p) != 0) {
            klen = p[2];
            if (klen != 0) {
                /* Code note: klen is converted each time only to rebuild the game's exact bytes. */
                strncpy(key, p + 3, (int)klen);
                key[(s16)klen] = 0;
                link = srch_node(key, (int)klen, &nd);
                n = alloc_node();
                n->rec = p;
                n->next = nd;
                *link = n;
            }
            p += ELEN(p);
        }
        /* Step 3. In the page currently being filled, note where the free space starts and ends. */
        if (temp_page == i) {
            temp_top = p;
            temp_end = pg + 0x400;
        }
    }
    return 0;
}

/* Works out how much room (in bytes) a new dictionary entry for a word needs. An entry is: three bytes that describe
   it (its size, then its reading's length), the reading, then for each word its grammar class, its "recently used"
   value, a form byte when it has a form or its class is 0x2D (CLS_FIRST_WITH_FORM) or above, and its text. In: `w`, the
   word. Out: the size.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00243980
int newwdlen(WD *w) {
    int extra;

    if (w->form != 0 || w->cls >= CLS_FIRST_WITH_FORM) {
        extra = 3;
    } else {
        extra = 2;
    }
    return w->len + 3 + extra + setkbuflen(w->tango);
}

/* Works out how much room a word adds to a dictionary entry that already exists: the class, the "recently used" value,
   the form byte when needed and the text (newwdlen without the three describing bytes and the reading). In: `w`, the
   word. Out: the size.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002439F0
int updwdlen(WD *w) {
    int extra;

    if (w->form != 0 || w->cls >= CLS_FIRST_WITH_FORM) {
        extra = 3;
    } else {
        extra = 2;
    }
    return extra + setkbuflen(w->tango);
}

/* Writes a new dictionary entry holding one word. In: `r`, where to write; `len`, the entry's size; `w`, the word;
   `rt`, its "recently used" value. dic_touroku and tmp_touroku run it when they add a word with a new reading.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 (mh1-xbox src/main/ime/ime_nm.c)
void set_record(u8 *r, int len, WD *w, int rt) {
    /* The three describing bytes: the entry's size (low byte first), then the reading's length. */
    r[0] = len % 256;
    r[1] = len / 256;
    r[2] = w->len;
    r += 3;
    /* The reading. */
    strncpy(r, w->yomi, w->len);
    r += w->len;
    /* The word: grammar class, "recently used" value, a form byte for the words that need one, and the text in the
       dictionary's own short coding (setkbuf). */
    r[0] = w->cls;
    r[1] = rt;
    r += 2;
    if (w->form != 0 || w->cls >= CLS_FIRST_WITH_FORM) {
        *r++ = w->form;
    }
    setkbuf(w->tango, r);
}

/* Adds a word to the end of a dictionary entry that already exists and writes the entry's new size. The entry has
   the same reading; the word is another kanji for it. In: `r`, the entry; `add`, how much room the word needs
   (updwdlen); `w`, the word; `rt`, its "recently used" value. dic_touroku runs it when it adds a word to a reading
   already in the user dictionary.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00243B20
void upd_record(u8 *r, int add, WD *w, int rt) {
    int old;

    old = ELEN(r);
    add += old;
    r[0] = add % 256;
    r[1] = add / 256;
    r += old;
    r[0] = w->cls;
    r[1] = rt;
    r += 2;
    if (w->form != 0 || w->cls >= CLS_FIRST_WITH_FORM) {
        *r = w->form;
        r++;
    }
    setkbuf(w->tango, r);
}
