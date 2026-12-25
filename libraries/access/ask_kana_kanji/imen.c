/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imen.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the clauses that can start at a character.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imen.c; MH1's names stay, in the symbol lists too.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

typedef unsigned long long u64;
#include "access/ime_types.h"

extern HCHAR hchar[80];
extern u8 kana_ustr[39];

void free_mem();
BS *alloc_bsmem();
PWM *pword_list();
int not_bhead();
void free_pwmemlist();
int setu_end();

/* Makes the clauses (units of the sentence) one word can start: the word with each chain of endings (particles and
   verb endings, see pword_list) that can follow it, and the word alone when it may end a clause. bs_check runs it for
   each word found at a typed kana. In: `pos`, where the word starts; `end`, where the typed text ends; `ch`, the word.
   Out: the list of clauses; 0 for none; -1 (a mark, not a real list) when more typing is needed to decide. It runs
   each time the player converts.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00245340
BS *make_bsmem(int pos, int end, CH *ch) {
    int p;
    s16 clen;
    PWM *l;
    PWM *list;
    BS *first;
    BS *prev;
    BS *b;

    first = 0;
    clen = ch->len;
    prev = 0;
    p = pos + clen;
    /* Step 1. List the chains of endings that can follow the word. */
    l = pword_list(p, end, ch->cls, ch->form);
    if (l == (PWM *)-1) {
        return (BS *)-1;
    }
    list = l;
    /* Step 2. Make one clause for each chain: the word's length plus the chain's, with the grammar class and form of
       the chain's last ending (a grammar class is which part of speech a word part is). Scores start at 0. */
    while (l != 0) {
        b = alloc_bsmem();
        if (b == 0) {
            break;
        }
        if (first == 0) {
            first = b;
        }
        b->len = clen + l->len;
        b->cls = l->last_cls;
        b->form = l->last_form;
        b->pw = (PW *)ch;
        b->score = 0;
        b->carried = 0;
        b->next = 0;
        if (prev != 0) {
            prev->next = b;
        }
        l = l->next;
        prev = b;
    }
    free_pwmemlist(list);
    /* Step 3. If the word may end a clause, and the next character can begin one, add the word alone as a clause. */
    if (clen > 0 && setu_end(ch->cls, ch->form) != 0) {
        if (p >= end || not_bhead(kana_ustr[p]) == 0) {
            b = alloc_bsmem();
            if (b != 0) {
                if (first == 0) {
                    first = b;
                }
                b->len = clen;
                b->cls = ch->cls;
                b->form = ch->form;
                b->pw = (PW *)ch;
                b->score = 0;
                b->carried = 0;
                b->next = 0;
                if (prev != 0) {
                    prev->next = b;
                }
            }
        }
    }
    return first;
}

/* Keeps only the clauses of one length at a typed kana and gives the others' memory back, once henkan (the conversion
   of typed kana into kanji) has chosen that length. In: `pos`, the kana's place; `len`, the chosen length.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002455C0
void unify_bsmem(int pos, int len) {
    BS **pp;
    BS *b;

    pp = &hchar[pos].bs;
    b = *pp;
    while (b != 0) {
        if (b->len == len) {
            pp = &b->next;
        } else {
            *pp = b->next;
            free_mem(b);
        }
        b = *pp;
    }
}

/* Remembers the length the engine first gave a clause (HCHAR.first_len), the first time it is asked and only once the
   clause is final (HCHAR.settled), so that a later change of length by the player can be learned (wd_learn). In:
   `pos`, where the clause starts.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002456C0
void save_fst_bslen(int pos) {
    HCHAR *h;

    h = &hchar[pos];
    if (h->first_len == 0 && h->settled != 0) {
        h->first_len = h->clause_len;
    }
}
