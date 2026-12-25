/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imey_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the requests that make a clause longer or shorter and
   move between clauses.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imey.c; MH1's names stay, in the symbol lists too.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_ver.h"

#include "access/ime_types.h"

extern HCHAR hchar[80];
extern int cur_len;   /* the chosen clause's length */
extern int cur_pos;   /* and where it starts */
extern int func_mode; /* 0 dictionary closed, 1 open, 3 converting */
extern int kana_len;  /* the typed characters */

void save_fst_bslen();
void free_hchar();
int henkan();
void init_kouho();
void get_kouhostr();
int kh_count();
void unify_khmem();
int bunsetu_len();
void khmem_raw();

/* Request 33: make the clause being worked on one character longer, convert again from there, and copy out the texts.
   The player uses it when the engine cut a word in the wrong place. In: `a`, the request's values: where to put the clause's text, and where to put the text after it. Out:
   how many candidates the clause now has; 0 when it already reaches the end; -1 when no conversion is in progress.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00249D90
int api_khlong(int *a) {
    u8 *clause;
    u8 *rest;

    if (func_mode != FUNC_CONVERTING) {
        return -1;
    }
    clause = (u8 *)a[0];
    rest = (u8 *)a[1];
    if (cur_pos + cur_len >= kana_len) {
        return 0;
    }
    /* Remember the clause's first length (for learning), throw away the clauses from here on, and convert again with
       the new length fixed. */
    save_fst_bslen(cur_pos);
    free_hchar(cur_pos, kana_len, 1);
    cur_len++;
    henkan(cur_pos, kana_len, HENKAN_FIRST_LEN, cur_len);
    init_kouho(0, 1);
    get_kouhostr(clause, rest);
    return kh_count(hchar[cur_pos].kh);
}

/* Request 34: make the clause being worked on one character shorter, convert again from there, and copy out the texts.
   In: `a`, the request's values: where to put the clause's text, and where to put the text after it. Out: how many candidates the clause now has; 0 when it is only one
   character long; -1 when no conversion is in progress.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00249E80
int api_khshort(int *a) {
    u8 *clause;
    u8 *rest;

    if (func_mode != FUNC_CONVERTING) {
        return -1;
    }
    clause = (u8 *)a[0];
    rest = (u8 *)a[1];
    if (cur_len < 2) {
        return 0;
    }
    /* Remember the clause's first length (for learning), throw away the clauses from here on, and convert again with
       the new length fixed. */
    save_fst_bslen(cur_pos);
    free_hchar(cur_pos, kana_len, 1);
    cur_len--;
    henkan(cur_pos, kana_len, HENKAN_FIRST_LEN, cur_len);
    init_kouho(0, 1);
    get_kouhostr(clause, rest);
    return kh_count(hchar[cur_pos].kh);
}

/* Request 35: move to the clause before the one being worked on, and copy out the texts. In: `a`, the request's values: where to
   put the clause's text, and where to put the text after it. Out: how many candidates that clause has; 0 at the start of the line; -1 when no conversion is in
   progress.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00249F60
int api_backbunsetu(int *a) {
    u8 *clause;
    u8 *rest;
    int pos;
    int len;

    len = 0;
    if (func_mode != FUNC_CONVERTING) {
        return -1;
    }
    clause = (u8 *)a[0];
    rest = (u8 *)a[1];
    if (cur_pos == 0) {
        return 0;
    }
    /* Settle the present clause on its first candidate. */
    unify_khmem(cur_pos, 0);
    /* Clauses can only be walked forwards, so walk from the start of the line to the clause that ends where this one
       begins. */
    pos = 0;
    while (pos < cur_pos) {
        len = bunsetu_len(pos);
        if (pos + len >= cur_pos) {
            break;
        }
        pos += len;
    }
    cur_pos = pos;
    cur_len = len;
    init_kouho(0, 1);
    get_kouhostr(clause, rest);
    return kh_count(hchar[cur_pos].kh);
}

/* Request 36: move to the clause after the one being worked on, and copy out the texts. In: `a`, the request's values: where to
   put the clause's text, and where to put the text after it. Out: how many candidates that clause has; 0 at the end of the line; -1 when no conversion is in
   progress.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0024A060
int api_nextbunsetu(int *a) {
    u8 *clause;
    u8 *rest;

    if (func_mode != FUNC_CONVERTING) {
        return -1;
    }
    clause = (u8 *)a[0];
    rest = (u8 *)a[1];
    if (cur_pos + cur_len >= kana_len) {
        return 0;
    }
    unify_khmem(cur_pos, 0);
    cur_pos += cur_len;
    cur_len = bunsetu_len(cur_pos);
    init_kouho(0, 1);
    get_kouhostr(clause, rest);
    return kh_count(hchar[cur_pos].kh);
}

/* Requests 37 to 40: show the clause being worked on as it was typed, in a chosen form: katakana (37), hiragana (38),
   half-width (39: the narrow forms) or full-width (40: the square forms). In: `a`, the request's values: where to put the clause's text, and where to put the text after it. Out: 0, or -1 when no conversion is
   in progress or memory ran out.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0024A130
int api_khhenkan(int *a) {
    int mode;
    u8 *clause;
    u8 *rest;

    if (func_mode != FUNC_CONVERTING) {
        return -1;
    }
    clause = (u8 *)a[0];
    rest = (u8 *)a[1];
    switch (a[-1]) {
    case 37:
        mode = 2;
        break;
    case 38:
        mode = 1;
        break;
    case 39:
        mode = 3;
        break;
    case 40:
        mode = 4;
        break;
    default:
        mode = 4;
        break;
    }
    khmem_raw(mode);
    if (hchar[cur_pos].kh == 0) {
        return -1;
    }
    init_kouho(0, 1);
    get_kouhostr(clause, rest);
    return 0;
}

/* Answers a request number the engine does not have: api_funcent's table points every unused number here. Out: -1
   (no such request).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0024A230
int api_none(void) {
    return -1;
}
