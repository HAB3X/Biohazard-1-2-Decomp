/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imex.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the requests that convert the typed text, choose
   candidates and open the dictionary.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imex.c; MH1's names stay, in the symbol lists too.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

#include "access/ime_types.h"

extern HCHAR hchar[80];
extern int cur_len;   /* the chosen clause's length */
extern int cur_pos;   /* and where it starts */
extern int func_mode; /* 0 dictionary closed, 1 open, 3 converting */
extern int gun_nkh;   /* the candidate chosen, counted in its group */
extern int gun_num;   /* the candidates in the group */
extern int kana_len;  /* the typed characters */
extern int lock_mode;
extern u8 dic_name[128];

int strcpy();
void init_edit0();
int add_kana_buf();
int henkan();
int bunsetu_len();
void init_kouho();
int kh_count();
void get_kouhostr();
int next_gun();
int back_gun();
void wd_learn();
u8 *select_tostr();
u8 *select_subtostr();
void unify_khmem();
int count_byte_kana_buf();
int dic_open();
int dic_close();
int into_editing();

/* Request 19, convert kana to words (sent by apiask_19_Henkan). It adds the given text to what is typed (if any is
   given), converts everything, and opens the candidate list (the word choices) on the first clause. In: `a`, the
   request's values: first the kana to add, or 0; then where to put the first clause's text, and where to put the text
   after it. Out: how many candidates the first clause has; 0 when nothing is typed; -1 when no dictionary is open
   (FUNC_CLOSED) or the text does not fit.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00249540
int api_henkan(int *a) {
    u8 *in;
    u8 *clause;
    u8 *rest;

    if (func_mode == FUNC_CLOSED) {
        return -1;
    }
    in = (u8 *)a[0];
    clause = (u8 *)a[1];
    rest = (u8 *)a[2];
    /* Step 1. Add the text. After an earlier conversion, start from an empty line first. */
    if (in != 0) {
        /* An earlier conversion still showing (FUNC_CONVERTING): start from an empty line. */
        if (func_mode >= 2) {
            init_edit0();
        }
        if (add_kana_buf(in) < 0) {
            return -1;
        }
    }
    /* Step 2. Nothing typed: hand back empty texts. */
    if (kana_len <= 0) {
        *clause = 0;
        *rest = 0;
        return 0;
    }
    /* Step 3. Convert the whole line, choose the first clause, collect its candidates, and copy out the texts. */
    henkan(0, kana_len, HENKAN_ALL, -1);
    cur_pos = 0;
    cur_len = bunsetu_len(0);
    init_kouho(0, 1);
    get_kouhostr(clause, rest);
    func_mode = FUNC_CONVERTING;
    return kh_count(hchar[0].kh);
}

/* Copies out the two texts the game shows during conversion: the clause being worked on, and everything after it. In:
   `a`, where to put the clause's text; `b`, where to put the text after it.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00249630
void get_kouhostr(u8 *a, u8 *b) {
    strcpy(a, select_subtostr(cur_pos, cur_len));
    strcpy(b, select_subtostr(cur_pos + cur_len, kana_len - cur_pos - cur_len));
}

/* Requests 20 and 21 (sent by apiask_20_PrevKouho and apiask_21_NextKouho): move to the previous or the next
   candidate of the clause being worked on, going round at either end, and copy out the texts. In: `a`, the request's
   values: where to put the clause's text, and where to put the text after it. The request's number sits just before
   them in memory (api_funcent hands over the list after its first number), and the code reads it from there. Out: the
   chosen candidate's number within its group, counted from 1; 0 when no conversion is in progress.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002496A0
int api_movekh(int *a) {
    u8 *clause;
    u8 *rest;
    int n;

    if (func_mode != FUNC_CONVERTING) {
        return 0;
    }
    clause = (u8 *)a[0];
    rest = (u8 *)a[1];
    switch (a[-1]) {
    /* Previous: step back within the group; at the group's start, go to the last candidate of the group before; at the
       very first candidate, go to the very last. */
    case 20:
        if (gun_nkh > 0) {
            gun_nkh--;
        } else if (back_gun(0, 0) == 0) {
            init_kouho(0, 1);
            n = gun_num;
            while (next_gun(0, 0) != 0) {
                n += gun_num;
            }
            init_kouho(n - 1, 1);
        } else {
            gun_nkh = gun_num - 1;
        }
        break;
    /* Next: step on within the group; at the group's end, go to the next group; after the last, back to the first. */
    case 21:
        if (gun_nkh < gun_num - 1) {
            gun_nkh++;
        } else if (next_gun(0, 0) == 0) {
            init_kouho(0, 1);
        }
        break;
    }
    get_kouhostr(clause, rest);
    return gun_nkh + 1;
}

/* Requests 22 and 23 (none of the game's request helpers sends them, so the game never runs this): show the previous
   or the next group of candidates (the ones that fit the window at once), and
   copy out the texts. In: `a`, the request's values: where to put the clause's text, and where to put the text after
   it; the request's number sits just before them (see api_movekh). Out: how many candidates the group has; 0
   when there is no group that way or no conversion in progress.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00249800
int api_moveblk(int *a) {
    int fail;
    u8 *clause;
    u8 *rest;

    fail = 0;
    if (func_mode != FUNC_CONVERTING) {
        return 0;
    }
    clause = (u8 *)a[0];
    rest = (u8 *)a[1];
    switch (a[-1]) {
    case 22:
        if (back_gun(0, 0) == 0) {
            fail = 1;
        }
        break;
    case 23:
        if (next_gun(0, 0) == 0) {
            fail = 1;
        }
        break;
    }
    get_kouhostr(clause, rest);
    if (fail != 0) {
        return 0;
    }
    return gun_num;
}

/* Request 24, accept the whole conversion as it stands (sent by apiask_24_AllKakutei). The engine learns from the
   choices, hands back the finished text, and empties the typing line. In: `a`, the request's value: where to put the
   text. Out: 0, or -1 when no conversion is in progress.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002498D0
int api_allfix(int *a) {
    u8 *out;

    if (func_mode != FUNC_CONVERTING) {
        return -1;
    }
    out = (u8 *)a[0];
    wd_learn(0, kana_len);
    strcpy(out, select_tostr());
    init_edit0();
    func_mode = FUNC_OPEN;
    return 0;
}

/* Request 25, accept one candidate for the clause being worked on and move on to the next clause (sent by
   apiask_25_FirstKakutei). In: `a`, the request's values in order: the candidate's number in the group shown (from
   1); where to put the accepted text; where to put the next clause's text; where to put the text after it; where to
   put how many candidates the next clause has. Out: how many bytes of typed text the accepted clause covered; 0 for a
   number out of range; -1 when no conversion is in progress.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00249940
int api_select(int *a) {
    u8 *clause;
    u8 *rest;
    s16 *cnt;
    u8 *out;
    int bytes;
    int n;

    if (func_mode != FUNC_CONVERTING) {
        return -1;
    }
    n = a[0];
    if (n <= 0 || gun_num < n) {
        return 0;
    }
    out = (u8 *)a[1];
    clause = (u8 *)a[2];
    rest = (u8 *)a[3];
    cnt = (s16 *)a[4];
    /* Step 1. Choose the candidate, copy its text out, and drop the clause's other candidates. */
    gun_nkh = n - 1;
    strcpy(out, select_subtostr(cur_pos, cur_len));
    unify_khmem(cur_pos, 1);
    /* Step 2. Move past the clause. At the end of the line there is no next clause. */
    bytes = count_byte_kana_buf(cur_pos, cur_len);
    cur_pos += cur_len;
    if (cur_pos >= kana_len) {
        *clause = 0;
        *rest = 0;
        *cnt = 0;
        return bytes;
    }
    /* Step 3. Open the candidate list on the next clause and copy out its texts. */
    cur_len = bunsetu_len(cur_pos);
    init_kouho(0, 1);
    get_kouhostr(clause, rest);
    *cnt = kh_count(hchar[cur_pos].kh);
    return bytes;
}

/* Request 28, open the dictionary and get ready for typing (sent by apiask_28_OpenDic). Out: 0, also after most
   failures to open or read the dictionary; 1 for one failure only, the dictionary not being found (-7 from dic_open);
   -1 when the engine is locked (lock_mode, the engine's started mark, is 0: not started; reset_typing_engine sets it
   to 1).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00249A90
int api_dicopen(void) {
    if (lock_mode == 0) {
        return -1;
    }
    if (dic_open((char *)dic_name) == -7) {
        return 1;
    }
    into_editing(0);
    func_mode = FUNC_OPEN;
    return 0;
}

/* Request 29: throw away what is typed and close the dictionary. None of the game's request helpers sends it, so the
   game never runs this. Out: 0, or -1 when the engine is locked (lock_mode, the engine's started mark, is 0: not
   started).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00249B00
int api_dicclose(void) {
    if (lock_mode == 0) {
        return -1;
    }
    init_edit0();
    dic_close();
    func_mode = FUNC_CLOSED;
    return 0;
}
