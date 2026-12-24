/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imex.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the requests that convert the typed text, choose
   candidates and open the dictionary.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imex.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

#define cur_len D_0023C120          /* the chosen clause's length */
#define cur_pos D_0023C124          /* and where it starts */
#define func_mode D_0023C1B0        /* 0 dictionary closed, 1 open, 3 converting */
#define gun_nkh D_0023C170          /* the candidate chosen, counted in its group */
#define gun_num D_0023C174          /* the candidates in the group */
#define kana_len D_0023C194         /* the typed characters */
#define lock_mode D_0023B7C0

typedef struct BS BS;
typedef struct KH KH;

/* 0x1C-byte typed character / clause record, hchar[80] */
typedef struct HCHAR {
    s32 x00;
    void *ch;       /* 0x04 words found here */
    BS *bs;         /* 0x08 clauses that can start here */
    KH *kh;         /* 0x0C candidate list */
    s32 x10;
    s8 x14;
    s8 x15;         /* clause length */
    s8 x16;
    s8 x17;
    s8 x18;
    s8 x19;
    s8 x1A;
    s8 x1B;
} HCHAR;

extern HCHAR hchar[80];
extern int cur_len, cur_pos, func_mode, gun_nkh, gun_num, kana_len, lock_mode;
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

/* Request: convert kana to words. It adds the given text to what is typed (if any is given), converts everything, and
   opens the candidate list on the first clause. In: `a`: a[0] the kana to add, or 0; a[1], a[2] where to put the first
   clause's text and the text after it. Out: how many candidates the first clause has; 0 when nothing is typed; -1 when
   the dictionary is not open or the text does not fit.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00249540
int api_henkan(int *a) {
    u8 *in;
    u8 *clause;
    u8 *rest;

    if (func_mode == 0) {
        return -1;
    }
    in = (u8 *)a[0];
    clause = (u8 *)a[1];
    rest = (u8 *)a[2];
    /* Step 1. Add the text. After an earlier conversion, start from an empty line first. */
    if (in != 0) {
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
    henkan(0, kana_len, 0, -1);
    cur_pos = 0;
    cur_len = bunsetu_len(0);
    init_kouho(0, 1);
    get_kouhostr(clause, rest);
    func_mode = 3;
    return kh_count(hchar[0].kh);
}

/* Copies out the two texts the game shows during conversion: the clause being worked on, and everything after it. In:
   `a`, `b`, where to put them.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00249630
void get_kouhostr(u8 *a, u8 *b) {
    strcpy(a, select_subtostr(cur_pos, cur_len));
    strcpy(b, select_subtostr(cur_pos + cur_len, kana_len - cur_pos - cur_len));
}

/* Requests 20 and 21: move to the previous or the next candidate of the clause being worked on, going round at either
   end, and copy out the texts. In: `a`: a[0], a[1] where to put the clause's text and the text after it. Out: the
   chosen candidate's number within its group, counted from 1; 0 when no conversion is in progress.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002496A0
int api_movekh(int *a) {
    u8 *clause;
    u8 *rest;
    int n;

    if (func_mode != 3) {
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

/* Requests 22 and 23: show the previous or the next group of candidates, and copy out the texts. In: `a`: a[0], a[1]
   where to put the texts. Out: how many candidates the group has; 0 when there is no group that way or no conversion
   in progress.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00249800
int api_moveblk(int *a) {
    int fail;
    u8 *clause;
    u8 *rest;

    fail = 0;
    if (func_mode != 3) {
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

/* Request: accept the whole conversion as it stands. The engine learns from the choices, hands back the finished text,
   and empties the typing line. In: `a`: a[0] where to put the text. Out: 0, or -1 when no conversion is in progress.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002498D0
int api_allfix(int *a) {
    u8 *out;

    if (func_mode != 3) {
        return -1;
    }
    out = (u8 *)a[0];
    wd_learn(0, kana_len);
    strcpy(out, select_tostr());
    init_edit0();
    func_mode = 1;
    return 0;
}

/* Request: accept one candidate for the clause being worked on, and move on to the next clause. In: `a`: a[0] the
   candidate's number in the group shown (from 1); a[1] where to put the accepted text; a[2], a[3] where to put the
   next clause's text and the text after it; a[4] where to put how many candidates the next clause has. Out: how many
   typed columns the accepted clause covered; 0 for a number out of range; -1 when no conversion is in progress.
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

    if (func_mode != 3) {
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

/* Request: open the dictionary and get ready for typing. Out: 0 (also after most failures to open or read the
   dictionary); 1 for one failure only, the dictionary file not being found (-7 from dic_open); -1 when the engine has
   not been started.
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
    func_mode = 1;
    return 0;
}

/* Request: throw away what is typed and close the dictionary. Out: 0, or -1 when the engine has not been set up.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00249B00
int api_dicclose(void) {
    if (lock_mode == 0) {
        return -1;
    }
    init_edit0();
    dic_close();
    func_mode = 0;
    return 0;
}
