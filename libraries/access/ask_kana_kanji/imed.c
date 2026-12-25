/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imed.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the word collected for learning and the requests the
   keyboard sends.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imed.c; MH1's names stay, in the symbol lists too.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

#include "access/ime_types.h"

extern u16 meanbuf[152];
extern u8 prev_yomi[80];
extern u8 prev_tango[80];
extern u8 yomi_buf[80];
extern u8 tango_buf[80];
extern u8 kana_ustr[39];
extern WD newwd_219;

int kouho_makedisp();
int meantosjis();
int strlen();
void strncpy();
int api_funcent();
void free_hchar();
void init_roman();

/* Empties the word being collected from confirmed clauses. (A clause is one unit of a sentence that is converted on
   its own, such as a word and the particles after it.) The engine collects the clauses the player accepts so it can
   learn them as one word.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023ED70
void clear_prevwd(void) {
    prev_yomi[0] = 0;
}

/* Adds a clause to the word being collected from confirmed clauses: its reading (the kana typed) and its text as shown
   (the kanji chosen). In: `pos`, `len`, where the clause starts in the typed text and its length; `kh`, the candidate
   (word choice) the player accepted; `cont`, 0 to add after what is there, using the candidate's own length in place
   of `len`; any other value to start afresh with `len`. A reading that is not all kana empties the collection.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023ED80
void add_prevwd(int pos, int len, KH *kh, int cont) {
    u8 *yomi;
    u8 *tango;

    yomi = prev_yomi;
    tango = prev_tango;
    if (cont == 0) {
        yomi += strlen(yomi);
        tango += strlen(tango);
        len = kh->len;
    }
    strncpy(yomi, kana_ustr + pos, len);
    yomi[len] = 0;
    if (len != strlen(yomi)) {
        clear_prevwd();
        return;
    }
    meantosjis(meanbuf, tango, kouho_makedisp(pos, len, kh, meanbuf));
}

/* Makes a word record (WD: a reading, a word and its grammar) from a clause the dictionary does not know, so the
   engine can learn it: the kana typed as the reading, and the text the candidate shows as the word, with the engine's
   class CLS_PLAIN. In: `pos`, `len`, where the clause starts and its length; `kh`, its candidate. Out: the record
   (newwd_219, one fixed record in memory, reused each time). kh_learn runs it when the player confirms a clause the
   dictionary does not know.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023EE70
WD *raw_newwd(int pos, int len, KH *kh) {
    strncpy(yomi_buf, kana_ustr + pos, len);
    yomi_buf[len] = 0;
    meantosjis(meanbuf, tango_buf, kouho_makedisp(pos, len, kh, meanbuf));
    newwd_219.len = len;
    newwd_219.yomi = yomi_buf;
    newwd_219.cls = CLS_PLAIN;
    newwd_219.tango = tango_buf;
    newwd_219.x06 = 0;
    newwd_219.form = 0;
    return &newwd_219;
}

/* Request 19 (0x13), convert: adds `kana` to the typed text (0 adds nothing), converts it all and opens the
   candidate list on the first clause. The engine writes the clause's text into `clause` and the text after it into
   `clauseAfter` (api_henkan does the work). The lobby's typing screen runs it. Every apiask_ function
   packs its request number and values into a list (req) and hands the list to api_funcent, the one function every
   request to the engine goes through. It gives no answer of its own; the lobby reads api_funcent's answer, which is
   still in place when it returns.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023EF50
void apiask_19_Henkan(int kana, int clause, int clauseAfter) {
    int req[4];

    req[1] = kana;
    req[2] = clause;
    req[3] = clauseAfter;
    req[0] = 0x13;
    api_funcent(req);
}

/* Request 20 (0x14): shows the previous candidate (word choice) for the clause at the cursor and writes the texts
   into `clause` and `clauseAfter` (api_movekh). The lobby's typing screen sends it as the player steps back through the
   list of kanji choices. (Packed and handed on as in apiask_19_Henkan.)
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023EF80
void apiask_20_PrevKouho(int clause, int clauseAfter) {
    int req[3];

    req[1] = clause;
    req[2] = clauseAfter;
    req[0] = 0x14;
    api_funcent(req);
}

/* Request 21 (0x15): shows the next candidate for the clause at the cursor and writes the texts into `clause` and
   `clauseAfter` (api_movekh). The lobby's typing screen sends it as the player steps forward through the list of
   kanji choices, or presses convert again. (Packed and handed on as in apiask_19_Henkan.)
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023EFB0
void apiask_21_NextKouho(int clause, int clauseAfter) {
    int req[3];

    req[1] = clause;
    req[2] = clauseAfter;
    req[0] = 0x15;
    api_funcent(req);
}

/* Request 24 (0x18), accept all (kakutei is Japanese for settle): accepts the whole conversion as it stands and
   writes the finished text into `out` (api_allfix). The lobby's keyboard sends it when the player accepts the line
   while choosing kanji. (Packed and handed on as in apiask_19_Henkan.)
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023EFE0
void apiask_24_AllKakutei(int out) {
    int req[2];

    req[1] = out;
    req[0] = 0x18;
    api_funcent(req);
}

/* Request 25 (0x19): accepts candidate number `value` for the clause at the cursor and moves on. The engine writes
   the accepted text into `settled`, the next clause's text and the text after it into `clause` and `clauseAfter`,
   and how many candidates the next clause has into `outCount` (api_select). The lobby's typing screen sends it when the
   player moves to the clause before or after (left or right with the clause button held). (Packed and handed on as in
   apiask_19_Henkan.)
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023F010
void apiask_25_FirstKakutei(int value, int settled, int clause, int clauseAfter, int outCount) {
    int req[6];

    req[1] = value;
    req[2] = settled;
    req[3] = clause;
    req[0] = 0x19;
    req[4] = clauseAfter;
    req[5] = outCount;
    api_funcent(req);
}

/* Request 28 (0x1C): opens the dictionary and gets the engine ready for typing (api_dicopen). The lobby's keyboard
   code (kbd.c) runs it. (Packed and handed on as in apiask_19_Henkan.)
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023F050
void apiask_28_OpenDic(void) {
    int req[1];

    req[0] = 0x1C;
    api_funcent(req);
}

/* Request 33 (0x21): makes the clause at the cursor one kana longer, converts again and writes the texts into
   `clause` and `clauseAfter` (api_khlong). The lobby's keyboard sends it when the player presses right with the
   cursor on the clause, and for the F6 and F7 keys. (Packed and handed on as in apiask_19_Henkan.)
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023F080
void apiask_33_LongerKouho(int clause, int clauseAfter) {
    int req[3];

    req[1] = clause;
    req[2] = clauseAfter;
    req[0] = 0x21;
    api_funcent(req);
}

/* Request 34 (0x22): makes the clause at the cursor one kana shorter, converts again and writes the texts into
   `clause` and `clauseAfter` (api_khshort). The lobby's keyboard sends it when the player presses left with the
   cursor on the clause. (Packed and handed on as in apiask_19_Henkan.)
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023F0B0
void apiask_34_ShorterKouho(int clause, int clauseAfter) {
    int req[3];

    req[1] = clause;
    req[2] = clauseAfter;
    req[0] = 0x22;
    api_funcent(req);
}

/* Request 35 (0x23): moves the cursor to the clause before (bunsetu is Japanese for clause) and writes the texts
   into `clause` and `clauseAfter` (api_backbunsetu). The lobby's typing screen sends it when the player moves to
   the clause before or after (left or right with the clause button held). (Packed and handed on as in
   apiask_19_Henkan.)
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023F0E0
void apiask_35_PrevBunsetu(int clause, int clauseAfter) {
    int req[3];

    req[1] = clause;
    req[2] = clauseAfter;
    req[0] = 0x23;
    api_funcent(req);
}

/* Request 36 (0x24): moves the cursor to the clause after and writes the texts into `clause` and `clauseAfter`
   (api_nextbunsetu). The lobby's typing screen sends it when the player moves to the clause after (right with the
   clause button held). (Packed and handed on as in apiask_19_Henkan.)
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023F110
void apiask_36_NextBunsetu(int clause, int clauseAfter) {
    int req[3];

    req[1] = clause;
    req[2] = clauseAfter;
    req[0] = 0x24;
    api_funcent(req);
}

/* Request 37 (0x25): writes the clause at the cursor in katakana (the angular kana used for foreign words) and the
   texts into `clause` and `clauseAfter`. The lobby's keyboard sends it for the F7 key and when it lists the katakana
   choice. (Packed and handed on as in apiask_19_Henkan.)
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023F140
void apiask_37_FirstHenkanToKata(int clause, int clauseAfter) {
    int req[3];

    req[1] = clause;
    req[2] = clauseAfter;
    req[0] = 0x25;
    api_funcent(req);
}

/* Request 38 (0x26): writes the clause at the cursor in hiragana (the rounded kana of everyday Japanese) and the
   texts into `clause` and `clauseAfter`. The lobby's keyboard sends it when the player presses the no-conversion
   key or asks for hiragana. (Packed and handed on as in apiask_19_Henkan.)
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023F170
void apiask_38_FirstHenkanToHira(int clause, int clauseAfter) {
    int req[3];

    req[1] = clause;
    req[2] = clauseAfter;
    req[0] = 0x26;
    api_funcent(req);
}

/* Clears everything typed: the typing areas, the word and clause lists kept for each of the 80 typed kana (hchar), and
   the word being collected. The engine runs it before a new line of typing, after the line is accepted and when the
   dictionary closes.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023F200
void init_edit0(void) {
    init_roman();
    free_hchar(0, 0x50, 0);
    clear_prevwd();
}
