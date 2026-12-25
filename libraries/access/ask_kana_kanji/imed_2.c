/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imed_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the edit window's width and the typing buffers.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imed.c; MH1's names stay, in the symbol lists too.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

#include "access/ime_types.h"
extern u8 kana_ustr[39];
extern KANA kana_buf[39];
extern u16 inpc_buf[100];
extern u16 *einpc_buf, *cinpc_buf, *qinpc_buf, *pinpc_buf;
extern KANA *ekana_buf, *pkana_buf;
extern u8 *e_ustr, *p_ustr;
extern int kana_len;

/* Gives the width of the typing line: 72 (0x48) half-width characters (the narrow forms; a kanji takes two).
   into_editing asks for it when the engine gets ready for a new text.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023F1B0
int nwin_length() {
    return 0x48;
}

/* Empties the typing areas: the area of letters typed (inpc_buf) and the area of kana formed from them (kana_buf).
   init_edit0 runs it when the engine gets ready for a new text, accepts a line, converts, or closes the dictionary.
   Each area has markers for where typing is, where the cursor is and where it ends; every marker goes back to the
   area's start.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023F1C0
void init_roman(void) {
    kana_len = 0;
    einpc_buf = inpc_buf;
    cinpc_buf = inpc_buf;
    qinpc_buf = inpc_buf;
    pinpc_buf = inpc_buf;
    ekana_buf = kana_buf;
    pkana_buf = kana_buf;
    e_ustr = kana_ustr;
    p_ustr = kana_ustr;
}
