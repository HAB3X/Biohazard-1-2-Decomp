/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imei_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): deleting a word from the dictionary.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imei.c; MH1's names stay, in the symbol lists too.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

#include "access/ime_types.h"
/* word record handed to the dictionary (learning) */

#define ELEN(p) (((p)[0] + ((p)[1] << 8)) & 0xFFFF)

extern int dic_rw, dic_fd;

void strncpy();
u8 *next_wd();
u8 *load_page();
void update_nowpage();
u8 *end_page();
void shiftpage();
void init_entid_tab();
int srch_page();
int ask_strncmp();
int delwd(u8 *p, WD *w);
void setkbuf();
int setkbuflen();

/* Removes a word from the user dictionary, when the game asks (api_touroku, request 31). In: `w`, the word and its
   reading. Out: 3 when removed; 0 when it is not there; -3 when no dictionary is open; -6 when it was opened
   read-only (open mode 0x8000: it can be read but not changed).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00241A80
int dic_delete(WD *w) {
    int c;
    int d;
    int r;
    s16 klen;
    u8 buf[0x50];
    u8 *e;
    u8 *end;
    int none;

    none = 1;
    /* Step 1. A dictionary must be open and writable. */
    if (dic_fd == -1) {
        return -3;
    }
    if (dic_rw == 0x8000) {
        return -6;
    }
    /* Step 2. Load the page for the reading and walk to its entry. */
    strncpy(buf, w->yomi, w->len);
    buf[w->len] = 0;
    e = load_page(srch_page(buf));
    end = end_page(e);
    while (e < end) {
        klen = e[2];
        c = ask_strncmp(e + 3, buf, klen);
        if (c == 0) {
            if ((s16)klen == w->len) {   /* Code note: the length is converted only to rebuild the game's exact bytes */
                none = 0;
                break;
            }
        } else if (c > 0) {
            break;
        }
        e += ELEN(e);
    }
    if (none != 0) {
        return 0;
    }
    /* Step 3. Take the word out of the entry. If it was the entry's only word, remove the whole entry; otherwise close
       the gap the word left. */
    r = delwd(e, w);
    if (r == 0) {
        return 0;
    }
    if (r == -1) {
        d = ELEN(e);
        shiftpage(e + d, end + 2, -d);
    } else {
        shiftpage(e + ELEN(e) + r, end + 2, -r);
    }
    /* Step 4. Forget remembered places of entries and mark the page as changed. */
    init_entid_tab();
    update_nowpage();
    return 3;
}

/* Takes one word out of a dictionary entry. In: `p`, the entry; `w`, the word. Out: how many bytes the word took; 0
   when it is not in the entry; -1 when it is the entry's only word (the caller then removes the entry).
   dic_delete runs it when a word is removed from the user dictionary.
   Code note: `p` moves along the words while `ent` keeps the entry's start, only to rebuild the game's exact bytes.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int delwd(u8 *p, WD *w) {
    u8 buf[0x80];
    int len;
    int n;
    int cl;
    u8 *ent;
    u8 *end;
    u8 *q;
    u8 *start;
    int tot;

    /* Step 1. Turn the word's text into the form the dictionary stores. */
    setkbuf(w->tango, buf);
    len = setkbuflen(w->tango);
    ent = p;
    buf[len] = 0;
    tot = ELEN(ent);
    end = ent + tot;
    p = ent + ent[2] + 3;
    /* Step 2. Walk the entry's words for one with the same grammar class (part of speech) and the same characters.
       Each word is its class, its "recently used" value, a form byte when the next byte is below 0xC, then its text.
       (The loop's test also notes where the word starts; that is written in one line only to rebuild the game's
       exact bytes.) */
    while ((start = p, p < end)) {
        p += 2;
        if (*p < 0xC) {
            p++;
        }
        q = p;
        p = next_wd(p, end);
        cl = p - q;
        if (*start == w->cls && cl == len && ask_strncmp(q, buf, cl) == 0) {
            break;
        }
    }
    n = p - start;
    /* Step 3. Close the gap inside the entry and write the entry's new length. */
    if (n > 0) {
        if (start == ent + ent[2] + 3 && p == end) {
            return -1;
        }
        shiftpage(p, end, -n);
        tot -= n;
        ent[0] = tot % 256;
        ent[1] = tot / 256;
    }
    return n;
}
