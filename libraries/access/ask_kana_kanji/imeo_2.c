/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imeo_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): which characters can begin a clause, and merging the
   candidates of a clause.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imeo.c; MH1's names stay, in the symbol lists too.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

typedef unsigned long long u64;
#include "access/ime_types.h"

extern HCHAR hchar[80];
extern int cur_len, cur_pos;
extern u16 meanbuf[152];
extern u8 outbuf[152];
extern u64 wdsbuf[128];
extern u8 kana_ustr[39];
extern int henkan_mode;
extern u8 *e_khstr;

int kouho_makedisp();
void free_khmemlist();
KH *kh_followed();
int meantosjis();
int strlen();
void strncpy();
int ask_strncmp();
KL *alloc_klmem();
void free_klmemlist();
int dic_getallnum();
int dic_getallwd();
u16 kh_priority();
KH *null_kouho();
KH *create_kouho();
KH *get_kouholist(BS *b);
void free_kouholists();
void kh_mergesort(int pos, KL *list);
KH *raw_kouho();
KH *kh_endof();
void kh_append_init(int pos, KH *k);
void kh_append(int pos, KH **head, KH **tail, KH *k);
KH *kh_merge_getone();
int exist_kouho(u8 *s, int n);

/* Says whether a character cannot begin a clause (one unit of a sentence): the long vowel mark, the small kana and
   "n", which only ever follow another kana. These are the 13 codes listed below in the engine's one-byte kana code.
   Not applied when the player has set the clause's length (the conversions HENKAN_FIRST_LEN and HENKAN_FIRST_SET,
   after the player makes the first clause longer or shorter). It runs each time the player converts. In: `c`, the
   character. Out: 1 when it cannot begin a clause, 0 when it can.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00245B50
int not_bhead(int c) {
    if (henkan_mode == HENKAN_FIRST_LEN || henkan_mode == HENKAN_FIRST_SET) {
        return 0;
    }
    switch (c & 0xFF) {
    case 0x9D:
    case 0xA1:
    case 0xA3:
    case 0xA5:
    case 0xA7:
    case 0xA9:
    case 0xC3:
    case 0xE3:
    case 0xE5:
    case 0xE7:
    case 0xEE:
    case 0xF2:
    case 0xF3:
        return 1;
    }
    return 0;
}

/* Collects every candidate (word choice) for the clause the player is working on, for the candidate list. Each clause
   record of that length brings its own dictionary words; all are merged into one list in order of rank (words used
   recently first).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00245FC0
void all_kouho(void) {
    KH *kh;
    KL *n;
    KL *head;
    KL *tail;
    HCHAR *h;
    BS *b;

    h = &hchar[cur_pos];
    b = h->bs;
    if (b != (BS *)-1) {
        head = 0;
        tail = 0;
        /* Step 1. For each possible reading of the chosen length, fetch its words and note the ranking of the first. */
        while (b != 0) {
            if (b->len == cur_len) {
                if ((n = alloc_klmem()) == 0) {
                    free_kouholists(head);
                    head = 0;
                    break;
                }
                kh = get_kouholist(b);
                n->kh = kh;
                n->bs = b;
                n->pri = (kh == 0) ? 0 : kh_priority(b, kh->recent);
                n->next = 0;
                if (head == 0) {
                    tail = n;
                    head = n;
                } else {
                    tail->next = n;
                    tail = n;
                }
            }
            b = b->next;
        }
        /* Step 2. Merge the lists into the clause's candidate list, and give back the memory of the list of lists. */
        kh_mergesort(cur_pos, head);
        free_klmemlist(head);
    }
}

/* Fetches every word for one possible reading of a clause and makes a candidate from each. In: `b`, the reading. Out:
   the candidates; the kana as typed when there is no word; 0 when memory ran out.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002460E0
KH *get_kouholist(BS *b) {
    int cnt;
    KH *out;
    KH *tl;
    PW *pw;
    KH *last;
    u8 *p;
    KH *first;

    pw = b->pw;
    /* No dictionary word: show as typed. */
    if (pw == 0 || pw->len == 0) {
none:
        return null_kouho(b->len);
    }
    /* A number is written in every way of writing numbers (see set_num); any other word is fetched from the
       dictionary with all its other kanji for the same reading. */
    if (pw->id == -1) {
        if (pw->cls != CLS_NUMBER || dic_getallnum(kana_ustr + cur_pos, pw->len, (u8 *)wdsbuf, &cnt) <= 0) {
            goto none;
        }
    } else if (dic_getallwd(pw->id, pw->cls, pw->form, (u8 *)wdsbuf, &cnt) <= 0) {
        goto none;
    }
    last = 0;
    first = 0;
    p = (u8 *)wdsbuf;
    /* Make a candidate from each fetched word and join them into one list. Fetched words lie one after another: five
       describing bytes, the text and a 0 byte, then one spare byte when needed so the next word starts at an even
       place in memory. */
    while (cnt > 0) {
        if (create_kouho(p, pw, pw->len, &out, &tl) == 0) {
            free_khmemlist(first);
            return 0;
        }
        if (first == 0) {
            first = out;
            last = tl;
        } else {
            last->next = out;
            last = tl;
        }
        p += 5;
        while (*p++ != 0) {
        }
        if ((u32)p & 1) {
            p++;
        }
        cnt--;
    }
    return first;
}

/* Replaces the candidates of the clause the player is working on with the typed characters themselves, written in a
   chosen form (written by trans_roman). The typing screen uses it for the "make this katakana" style of keys. In:
   `mode`, the form (trans_roman's modes 1 to 6).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00246590
void khmem_raw(int mode) {
    HCHAR *h;

    h = &hchar[cur_pos];
    free_khmemlist(h->kh);
    h->kh = raw_kouho(cur_pos, cur_len, mode);
}

/* Builds a clause's full candidate list: the candidates it already has, then every waiting candidate in ranking order,
   then the kana as typed. A candidate that would show the same text as one already listed is dropped. (MH1's name
   says merge sort; it takes the best waiting candidate again and again, kh_merge_getone.) In: `pos`, where the clause
   starts; `list`, the lists of waiting candidates.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002465F0
void kh_mergesort(int pos, KL *list) {
    KH *head;
    KH *tail;
    KH *k;
    HCHAR *h;

    h = &hchar[pos];
    head = h->kh;
    tail = kh_endof(head);
    kh_append_init(pos, head);
    while ((k = kh_merge_getone(list)) != 0) {
        kh_append(pos, &head, &tail, k);
    }
    if ((k = null_kouho(cur_len)) != 0) {
        kh_append(pos, &head, &tail, k);
    }
    h->kh = head;
}

/* Starts the record of texts a clause's candidates already show, used to drop repeats (kept in wdsbuf): for each
   candidate, one byte giving the text's length, then the text. In: `pos`, where the clause starts; `k`, its first
   candidate.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00246790
void kh_append_init(int pos, KH *k) {
    int n;

    e_khstr = (u8 *)wdsbuf;
    while (k != 0) {
        n = meantosjis(meanbuf, e_khstr + 1, kouho_makedisp(pos, cur_len, k, meanbuf));
        *e_khstr = n;
        e_khstr++;
        e_khstr += n;
        k = kh_followed(k);
    }
}

/* Adds a candidate to the end of a clause's list, unless the list already shows the same text; then the candidate's
   memory is given back. In: `pos`, where the clause starts; `head`, `tail`, the list's first and last records; `k`,
   the candidate.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00246840
void kh_append(int pos, KH **head, KH **tail, KH *k) {
    int n;

    /* Step 1. Work out the text the candidate shows and look for it among the texts already listed. */
    n = meantosjis(meanbuf, outbuf, kouho_makedisp(pos, cur_len, k, meanbuf));
    if (exist_kouho(outbuf, n) != 0) {
        free_khmemlist(k);
        return;
    }
    /* Step 2. Add the text to the record of listed texts, while it fits in wdsbuf's 128 eight-byte places (1,024
       bytes). */
    if (e_khstr + n + 1 <= (u8 *)(wdsbuf + 128)) {
        *e_khstr = n;
        e_khstr++;
        strncpy(e_khstr, outbuf, n);
        e_khstr += n;
    }
    /* Step 3. Link the candidate at the end. */
    if (*head == 0) {
        *tail = k;
        *head = k;
    } else {
        (*tail)->next = k;
    }
    *tail = kh_endof(k);
}

/* Says whether a text is already among those a clause's candidates show (the record kh_append_init starts). In: `s`,
   `n`, the text and its length in bytes. Out: 1 when it is, 0 when not.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00246960
int exist_kouho(u8 *s, int n) {
    u8 *p;
    int len;

    for (p = (u8 *)wdsbuf; p < e_khstr;) {
        len = *p;
        p++;
        if (len == n && ask_strncmp(p, s, len) == 0) {
            return 1;
        }
        p += len;
    }
    return 0;
}

/* Works out how wide a candidate is in the candidate window, in half-width columns (a half-width letter takes one, a
   kanji or full-width kana two): its word, plus two columns for each typed kana it leaves as typed. A candidate shown
   as typed (flag 0x80, see null_kouho) is two columns for each kana. In: `k`, the candidate. Out: the width.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00246B20
int kh_length(KH *k) {
    int n;
    int len;

    if (k->flag == 0x80) {
        return cur_len * 2;
    }
    n = (cur_len - k->len) * 2;
    while (k->flag & 1) {
        len = strlen(k->str);
        k = k->next;
        n += len;
    }
    return n + strlen(k->str);
}
