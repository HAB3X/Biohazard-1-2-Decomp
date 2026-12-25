/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imeo.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): making a clause's candidates and drawing their window.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imeo.c; MH1's names stay, in the symbol lists too.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

#define lit_485_0036E088 D_005F81A8

typedef unsigned long long u64;
#include "access/ime_types.h"

extern HCHAR hchar[80];
extern int cur_len, cur_pos, func_mode, gun_nkh;
extern KH *top_kh;
extern u16 meanbuf[152];
extern u64 wdsbuf[128];
extern u8 kana_ustr[39];
extern int kwin_len, gun_num;
extern u8 kouho_head[5];
extern u8 kouho_rest[11];
extern u8 lit_485_0036E088[];

void change_kind();
int kouho_makedisp();
void free_khmemlist();
void free_mem();
KH *kh_followed(KH *k);
KH *kh_skip(KH *k);
int strlen();
int is_kanji();
KH *alloc_khmem();
int dic_get1num();
int dic_get1wd();
u16 kh_priority();
KH *null_kouho(int len);
KH *create_kouho(u8 *buf, PW *pw, int len, KH **out, KH **tail);
void all_kouho();
void disp_kouho();
int inc_gun();
int kstrncpy(u8 *dst, u8 *src, int n);
int kwin_length(int offset, int pos);
void kouho_set_num();
int sstrtom();
void trans_roman();

/* Says whether a character is punctuation: space, "!", ",", ".", ":", ";", "?" and three Japanese marks. Out: 1 when
   it is.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00245C20
int is_kuten(int c) {
    c = c & 0xFF;
    if (c >= 0xA0) {
        return 0;
    }
    switch (c) {
    case 0x20:
    case 0x21:
    case 0x2C:
    case 0x2E:
    case 0x3A:
    case 0x3B:
    case 0x3F:
    case 0x98:
    case 0x9B:
    case 0x9C:
        return 1;
    default:
        return 0;
    }
}

/* Gives a clause (one unit of the sentence) its first candidate, the word choice shown straight after conversion, if
   it has none yet. henkan runs it for each clause it settles. Several clause records (BS) can start at the same place
   with the same length, one for each dictionary word that fits; the first candidate is the word that ranks highest
   among them (kh_priority: words used recently rank first). A clause with no dictionary word is shown as typed. In:
   `pos`, `len`, where the clause starts and its length.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00245CC0
void first_kouho(int pos, int len) {
    HCHAR *h;
    BS *b;
    BS *best;
    PW *pw;
    int pri;
    u16 p;
    KH *kh;
    KH *out;
    KH *tl;

    best = 0;
    pri = 0;
    h = &hchar[pos];
    if (h->kh == 0) {
        /* Step 1. No clause data: show the kana as typed. */
        b = h->bs;
        if (b == (BS *)-1) {
none:
            h->kh = null_kouho(len);
        } else {
            /* Step 2. Among the possible readings of this length, pick the one whose word ranks highest. */
            while (b != 0) {
                if (b->len == len) {
                    if (b->pw == 0) {
                        p = 0;
                    } else {
                        /* Code note: the extra & 0xFFFF only rebuilds the game's exact bytes. */
                        p = kh_priority(b, ((CH *)b->pw)->recent) & 0xFFFF;
                    }
                    if (p > (pri & 0xFFFF) || best == 0) {
                        pri = p;
                        best = b;
                    }
                }
                b = b->next;
            }
            if (best == 0) {
                goto none;
            }
            /* Step 3. No word behind it: show as typed. A number is written in the player's chosen way of writing
               numbers (see set_num); any other word is fetched from the dictionary. */
            pw = best->pw;
            if (pw == 0 || pw->len == 0) {
                goto none;
            }
            if (pw->id == -1) {
                if (pw->cls != CLS_NUMBER || dic_get1num(kana_ustr + pos, pw->len, (u8 *)wdsbuf) <= 0) {
                    goto none;
                }
            } else if (dic_get1wd(pw->id, pw->cls, pw->form, (u8 *)wdsbuf) <= 0) {
                goto none;
            }
            /* Step 4. Make the candidate from the fetched word. */
            kh = create_kouho((u8 *)wdsbuf, pw, pw->len, &out, &tl);
            h->kh = kh;
        }
    }
}

/* Opens the candidate list on the clause the player is working on, at a given candidate. The list is shown a group at
   a time, as many candidates as fit the window. In: `idx`, which candidate to start on; `flag`, 1 to first collect
   every candidate and, when no dictionary is open (func_mode, what the engine is doing, is FUNC_CLOSED), draw the
   window; 0 just to move. It runs whenever the player converts, picks a word, steps through the list or moves to
   another clause.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00245E70
void init_kouho(int idx, int flag) {
    KH *k;
    int n;

    if (flag == 1) {
        all_kouho();
    }
    k = hchar[cur_pos].kh;
    /* Step 1. The window's width in half-width characters: 80 while func_mode is above 0 (FUNC_CLOSED, 0, is no
       dictionary open; above it, a dictionary is open or a conversion is going on), otherwise 72 (kwin_length). */
    if (func_mode > 0) {
        kwin_len = 0x50;
    } else {
        /* The two values (how far into the table of typed kana the clause's record sits, at 28 bytes a kana, and the
           clause's place) are passed as in the original; kwin_length does not use them. */
        kwin_len = kwin_length(cur_pos * 0x1C, cur_pos);
    }
    /* Step 2. Step through the groups to the one that holds candidate `idx`. Past the last group: start again at the
       first. */
    n = inc_gun(k);
    while (idx >= n) {
        idx -= n;
        while (n-- != 0) {
            k = kh_followed(k);
        }
        if ((n = inc_gun(k)) == 0) {
            init_kouho(0, 0);
            goto done;
        }
    }
    /* Step 3. Note the group's first candidate, the chosen one's place in the group, and the group's size. */
    top_kh = k;
    gun_nkh = idx;
    gun_num = n;
done:
    if (flag == 1 && func_mode == FUNC_CLOSED) {
        disp_kouho();
    }
}

/* Gives back the memory of the candidates held by each entry of a list of candidate lists (KL), once the candidates
   are collected. In: `l`, the list.
   @bug: only the first record of each candidate list goes back (free_khmemlist would give back the whole list), so
   the other records stay taken until the engine's memory is reset.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00246280
void free_kouholists(KL *l) {
    while (l != 0) {
        free_mem(l->kh);
        l = l->next;
    }
}

/* Makes the candidate that shows the typed characters as they are, with no dictionary word: its flag is set to 0x80
   (the mark for "as typed") and its place to 0xFFFF (the mark for "no word behind it"). first_kouho and get_kouholist
   run it for a clause no dictionary word fits. In: `len`, how many typed kana it covers. Out: the candidate, or 0 when
   memory ran out.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002462D0
KH *null_kouho(int len) {
    KH *k;

    k = alloc_khmem();
    if (k != 0) {
        k->flag = 0x80;
        k->str[0] = 0;
        k->len = len;
        k->x07 = 0;
        k->pw = 0;
        k->place = 0xFFFF;
        k->next = 0;
    }
    return k;
}

/* Makes a candidate (a word the player can pick) from a word fetched from the dictionary. A candidate record (KH)
   holds only a few bytes of text, so a long word runs on into more records, each pointing to the next. In: `buf`, the
   fetched word: five bytes that describe it (its place in its entry, its "recently used" value, a byte always 0), then
   its text; `pw`, the dictionary word it came from; `len`, how many typed kana it covers; `out`, `tail`, where to put
   the first and last record. Out: the first record, or 0 when memory ran out.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00246320
KH *create_kouho(u8 *buf, PW *pw, int len, KH **out, KH **tail) {
    u8 *s;
    int n;
    int m;
    KH *k;
    KH *k2;

    s = buf + 5;
    n = strlen(s);
    /* Step 1. The first record: up to 4 bytes of text, the length covered, and the word's place and "recently used"
       value. */
    if ((k = alloc_khmem()) == 0) {
        return 0;
    }
    k->flag = 0;
    m = kstrncpy(k->str, s, 4);
    k->len = len;
    n -= m;
    s += m;
    k->x07 = buf[4];
    k->pw = pw;
    k->place = *(u16 *)buf;
    k->recent = *(u16 *)(buf + 2);
    k->next = 0;
    *out = k;
    /* Step 2. While text is left, add another record holding up to 14 more bytes of text. In flag, 1 marks a record
       whose text runs on into the next; 2 marks a record that carries on the one before. */
    while (n > 0) {
        if ((k2 = alloc_khmem()) == 0) {
            free_khmemlist(*out);
            return 0;
        }
        k->flag |= 1;
        k2->flag = 2;
        m = kstrncpy(k2->str, s, 0xE);   /* a carried-on record's text fills the record up to its link to the next */
        k2->next = 0;
        n -= m;
        k->next = k2;
        s += m;
        k = k2;
    }
    *tail = k;
    return *out;
}

/* Copies up to `n` bytes of text without cutting a kanji or other two-byte character in half, and puts a 0 byte at
   the end (where the text stops). Out: how many bytes were copied.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00246460
int kstrncpy(u8 *dst, u8 *src, int n) {
    int total;
    int c;

    total = n;
    while ((c = *src) && n > 0) {
        if (is_kanji(c) != 0) {
            if (n <= 1) {
                break;
            }
            n--;
            *dst++ = *src++;
        }
        n--;
        *dst++ = *src++;
    }
    *dst = 0;
    return total - n;
}

/* Makes a candidate from the typed characters themselves, written in a chosen form (hiragana, katakana, half-width and
   so on, written by trans_roman). Its describing bytes are 0xFFFF (no word), 0 and 0. In: `pos`, `len`, the
   characters; `mode`, the form.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00246520
KH *raw_kouho(int pos, int len, int mode) {
    KH *out;
    KH *tail;
    u8 *w;

    w = (u8 *)wdsbuf;
    *(u16 *)w = 0xFFFF;
    ((u16 *)w)[1] = 0;
    w[4] = 0;
    trans_roman(w + 5, pos, len, mode);
    return create_kouho(w, 0, len, &out, &tail);
}

/* Takes the best candidate still waiting on any of several lists: it compares the first candidate of each list and
   takes the one ranked highest. Run again and again, it hands out every candidate of all the lists in order of rank.
   In: `list`, the lists. Out: the candidate, or 0 when all are empty.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002466C0
KH *kh_merge_getone(KL *list) {
    int best;
    KH *r;
    KL *sel;
    KL *l;

    best = 0;
    sel = 0;
    for (l = list; l != 0; l = l->next) {
        if (l->kh != 0 && (sel == 0 || l->pri > (u16)best)) {
            best = l->pri;
            sel = l;
        }
    }
    if (sel == 0) {
        return 0;
    }
    r = sel->kh;
    sel->kh = kh_skip(r);
    sel->pri = (sel->kh == 0) ? 0 : kh_priority(sel->bs, sel->kh->recent);
    return r;
}

/* Takes one candidate off the front of its list, with the records its text runs on into (see create_kouho). In: `k`,
   the candidate. Out: the candidate that came after it.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00246A10
KH *kh_skip(KH *k) {
    KH *r;

    while (k->flag & 1) {
        k = k->next;
    }
    r = k->next;
    k->next = 0;
    return r;
}

/* Gives the candidate after candidate `k`, stepping over the records `k`'s text runs on into (see create_kouho).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00246A50
KH *kh_followed(KH *k) {
    while (k->flag & 1) {
        k = k->next;
    }
    return k->next;
}

/* Gives the last record of a candidate list (the one with no next), or 0 for an empty list, so more can be added
   after it.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00246A90
KH *kh_endof(KH *k) {
    KH *n;

    if (k == 0) {
        return 0;
    }
    for (;;) {
        n = k->next;
        if (n == 0) {
            break;
        }
        k = n;
    }
    return k;
}

/* Counts the candidates in a list; a candidate whose text runs on into more records counts once.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00246AD0
int kh_count(KH *k) {
    int n;

    n = 0;
    while (k != 0) {
        k = kh_followed(k);
        n++;
    }
    return n;
}

/* Gives the candidate `n` places after candidate `k` in a list.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00246BB0
KH *take_kouho(KH *k, int n) {
    while (n-- != 0) {
        k = kh_followed(k);
    }
    return k;
}

/* Builds the display codes (the numbers from 0 to 0xFFFF that the typing screen draws from, see setmean) for the
   candidate window, each time init_kouho opens it or the player steps to another group (next_gun, back_gun):
   how many candidates are still to come, then each candidate of the current group with its number (1, 2, 3 ...), the
   chosen one highlighted. The rest of the line is filled with spaces.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00246C10
void disp_kouho() {
    int i;
    KH *k;
    int pos;
    int len;
    u16 *q;

    kouho_set_num(kh_count(top_kh) - gun_nkh - 1, kouho_rest + 5);
    sstrtom(meanbuf, kouho_rest, 0);
    /* The count takes the first 10 places; each candidate's number is written as "1" (0x31) plus its place. */
    pos = 0xA;
    k = top_kh;
    for (i = 0; i < gun_num; i++) {
        kouho_head[2] = i + 0x31;
        pos += sstrtom(meanbuf + pos, kouho_head, 0);
        q = meanbuf + pos;
        len = kouho_makedisp(cur_pos, cur_len, k, q);
        if (i == gun_nkh) {
            change_kind(q, len, 7);
        } else {
            change_kind(q, len, 0);
        }
        pos += len;
        if ((k = kh_followed(k)) == 0) {
            break;
        }
    }
    /* Fill the rest of the window with spaces (lit_485_0036E088, MH1's name for the text " ", a single space). */
    while (pos < kwin_len) {
        sstrtom(meanbuf + pos, lit_485_0036E088, 0);
        pos++;
    }
}
