/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imed.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the word collected for learning and the requests the
   keyboard sends.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imed.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

typedef struct KH KH;
typedef struct PW PW;

struct KH {
    u8 flag;        /* 0x00 bit0 = continued, 0x80 = none */
    u8 str[5];      /* 0x01 */
    u8 x06;
    u8 x07;
    PW *pw;         /* 0x08 */
    u16 x0C;
    u16 x0E;
    KH *next;       /* 0x10 */
};

/* word record handed to the dictionary (learning) */
typedef struct WD {
    u8 *yomi;       /* 0x00 */
    s16 len;        /* 0x04 */
    s8 x06;
    u8 x07;
    u8 x08;
    u8 *tango;      /* 0x0C */
} WD;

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

/* Empties the word being collected from confirmed clauses.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023ED70
void clear_prevwd(void) {
    prev_yomi[0] = 0;
}

/* Adds a clause to the word being collected from confirmed clauses: its reading and its displayed text. In: `pos`,
   `len`, the clause; `kh`, its candidate; `cont`, 0 to add after what is there, otherwise to start afresh. A reading
   that is not all kana empties the collection.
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
        len = kh->x06;
    }
    strncpy(yomi, kana_ustr + pos, len);
    yomi[len] = 0;
    if (len != strlen(yomi)) {
        clear_prevwd();
        return;
    }
    meantosjis(meanbuf, tango, kouho_makedisp(pos, len, kh, meanbuf));
}

/* Makes a word record from a clause the dictionary does not know: the kana typed as the reading, and the text the
   candidate shows as the word, with grammar class 0x19. In: `pos`, `len`, the clause; `kh`, its candidate. Out: the
   record (one fixed record, reused each time).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023EE70
WD *raw_newwd(int pos, int len, KH *kh) {
    strncpy(yomi_buf, kana_ustr + pos, len);
    yomi_buf[len] = 0;
    meantosjis(meanbuf, tango_buf, kouho_makedisp(pos, len, kh, meanbuf));
    newwd_219.len = len;
    newwd_219.yomi = yomi_buf;
    newwd_219.x07 = 0x19;
    newwd_219.tango = tango_buf;
    newwd_219.x06 = 0;
    newwd_219.x08 = 0;
    return &newwd_219;
}

/* Asks the typing engine to convert the typed kana to words. It packs request number 0x13 and its values into a list
   and hands the list to the engine's one entry point. The game's typing screen calls it when the player presses the
   matching key.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023EF50
void apiask_19_Henkan(int a, int b, int c) {
    int req[4];

    req[1] = a;
    req[2] = b;
    req[3] = c;
    req[0] = 0x13;
    api_funcent(req);
}

/* Asks the typing engine to show the previous candidate for the chosen clause. It packs request number 0x14 and its
   values into a list and hands the list to the engine's one entry point. The game's typing screen calls it when the
   player presses the matching key.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023EF80
void apiask_20_PrevKouho(int a, int b) {
    int req[3];

    req[1] = a;
    req[2] = b;
    req[0] = 0x14;
    api_funcent(req);
}

/* Asks the typing engine to show the next candidate for the chosen clause. It packs request number 0x15 and its values
   into a list and hands the list to the engine's one entry point. The game's typing screen calls it when the player
   presses the matching key.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023EFB0
void apiask_21_NextKouho(int a, int b) {
    int req[3];

    req[1] = a;
    req[2] = b;
    req[0] = 0x15;
    api_funcent(req);
}

/* Asks the typing engine to accept the whole conversion as it stands. It packs request number 0x18 and its values into
   a list and hands the list to the engine's one entry point. The game's typing screen calls it when the player presses
   the matching key.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023EFE0
void apiask_24_AllKakutei(int a) {
    int req[2];

    req[1] = a;
    req[0] = 0x18;
    api_funcent(req);
}

/* Asks the typing engine to accept the first clause only. It packs request number 0x19 and its values into a list and
   hands the list to the engine's one entry point. The game's typing screen calls it when the player presses the
   matching key.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023F010
void apiask_25_FirstKakutei(int a, int b, int c, int d, int e) {
    int req[6];

    req[1] = a;
    req[2] = b;
    req[3] = c;
    req[0] = 0x19;
    req[4] = d;
    req[5] = e;
    api_funcent(req);
}

/* Asks the typing engine to open the dictionary. It packs request number 0x1C and its values into a list and hands the
   list to the engine's one entry point. The game's typing screen calls it when the player presses the matching key.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023F050
void apiask_28_OpenDic(void) {
    int req[1];

    req[0] = 0x1C;
    api_funcent(req);
}

/* Asks the typing engine to make the chosen clause one character longer. It packs request number 0x21 and its values
   into a list and hands the list to the engine's one entry point. The game's typing screen calls it when the player
   presses the matching key.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023F080
void apiask_33_LongerKouho(int a, int b) {
    int req[3];

    req[1] = a;
    req[2] = b;
    req[0] = 0x21;
    api_funcent(req);
}

/* Asks the typing engine to make the chosen clause one character shorter. It packs request number 0x22 and its values
   into a list and hands the list to the engine's one entry point. The game's typing screen calls it when the player
   presses the matching key.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023F0B0
void apiask_34_ShorterKouho(int a, int b) {
    int req[3];

    req[1] = a;
    req[2] = b;
    req[0] = 0x22;
    api_funcent(req);
}

/* Asks the typing engine to move to the clause before. It packs request number 0x23 and its values into a list and
   hands the list to the engine's one entry point. The game's typing screen calls it when the player presses the
   matching key.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023F0E0
void apiask_35_PrevBunsetu(int a, int b) {
    int req[3];

    req[1] = a;
    req[2] = b;
    req[0] = 0x23;
    api_funcent(req);
}

/* Asks the typing engine to move to the clause after. It packs request number 0x24 and its values into a list and
   hands the list to the engine's one entry point. The game's typing screen calls it when the player presses the
   matching key.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023F110
void apiask_36_NextBunsetu(int a, int b) {
    int req[3];

    req[1] = a;
    req[2] = b;
    req[0] = 0x24;
    api_funcent(req);
}

/* Asks the typing engine to turn the first clause into katakana. It packs request number 0x25 and its values into a
   list and hands the list to the engine's one entry point. The game's typing screen calls it when the player presses
   the matching key.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023F140
void apiask_37_FirstHenkanToKata(int a, int b) {
    int req[3];

    req[1] = a;
    req[2] = b;
    req[0] = 0x25;
    api_funcent(req);
}

/* Asks the typing engine to turn the first clause into hiragana. It packs request number 0x26 and its values into a
   list and hands the list to the engine's one entry point. The game's typing screen calls it when the player presses
   the matching key.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023F170
void apiask_38_FirstHenkanToHira(int a, int b) {
    int req[3];

    req[1] = a;
    req[2] = b;
    req[0] = 0x26;
    api_funcent(req);
}

/* Clears everything typed: the typing areas, the word and clause lists of all 80 character places, and the word being
   collected.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023F200
void init_edit0(void) {
    init_roman();
    free_hchar(0, 0x50, 0);
    clear_prevwd();
}
